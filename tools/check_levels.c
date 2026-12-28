/*
 * Checks that every cavern and its mirror can be finished, and in the air allowed, by searching
 * button presses with the real engine. Most of it leaves the foes out and tests the layout. A map that
 * places its own air bottles is also played with every foe in, without taking a hit, fetching keys and
 * bottles in the order the map lists them.
 * Run it with tools/check-levels.sh.
 *
 * Copyright (C) 2026 RedHotBallBag
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lm.h"

#define MAX_NODES 600000
#define HZ 120

#define MAX_WORN 128 /* crumbling, melting and frozen tiles in one cavern */
#define MAX_SHOTS 16
struct snap {
    struct lm_player p;
    struct lm_mover m[LM_MAX_MOVERS];
    double t, tide, wind, water, drain_y, drain_to;
    bool thawed;
    int wind_dir;
    struct lm_enemy e[LM_MAX_ENEMIES];
    struct lm_projectile shot[MAX_SHOTS];
    int n_shot;
    struct { uint8_t state; float timer, max; } worn[MAX_WORN];
};
struct node { struct snap s; float score; };

static struct lm_game g;
static struct node *nodes;
static int *heap, n_nodes, n_heap;
static uint8_t *seen;
static bool foes_in, weighted; /* weighted: play with the Lead Weights on */
static struct { uint8_t r, c; } worn_at[MAX_WORN];
static int n_worn;
static int wind_at_first; /* a vane works once, so a turned wind means it is spent */
#define SEEN_BITS (1u << 24)

static void
push(int id)
{
    int i = n_heap++;
    while (i > 0 && nodes[heap[(i - 1) / 2]].score > nodes[id].score) {
        heap[i] = heap[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    heap[i] = id;
}

static int
pop(void)
{
    int top = heap[0], last = heap[--n_heap], i = 0;
    for (;;) {
        int k = i * 2 + 1;
        if (k >= n_heap) break;
        if (k + 1 < n_heap && nodes[heap[k + 1]].score < nodes[heap[k]].score) k++;
        if (nodes[heap[k]].score >= nodes[last].score) break;
        heap[i] = heap[k];
        i = k;
    }
    heap[i] = last;
    return top;
}

static void
grab(struct snap *s)
{
    s->p = g.player;
    memcpy(s->m, g.movers, sizeof(s->m));
    s->t = g.elapsed;
    s->tide = g.tide_clock;
    s->wind = g.wind_clock;
    s->water = g.water_y;
    s->drain_y = g.drain_y;
    s->drain_to = g.drain_to;
    s->thawed = g.thawed;
    s->wind_dir = g.cavern.wind.dir;
    memcpy(s->e, g.enemies, sizeof(s->e));
    s->n_shot = g.n_proj < MAX_SHOTS ? g.n_proj : MAX_SHOTS;
    memcpy(s->shot, g.proj, (size_t)s->n_shot * sizeof(s->shot[0]));
    for (int i = 0; i < n_worn; i++) {
        struct lm_crumble const *c = &g.crumble[worn_at[i].r][worn_at[i].c];
        s->worn[i].state = c->state;
        s->worn[i].timer = (float)c->timer;
        s->worn[i].max = (float)c->max_shake;
    }
}

static void
restore(struct snap const *s)
{
    g.player = s->p;
    memcpy(g.movers, s->m, sizeof(s->m));
    g.elapsed = s->t;
    g.tide_clock = s->tide;
    g.wind_clock = s->wind;
    g.wind_vx = lm_wind_at(&g.cavern.wind, s->wind, &g.wind_phase);
    g.water_y = s->water;
    g.drain_y = s->drain_y;
    g.drain_to = s->drain_to;
    g.thawed = s->thawed;
    g.cavern.wind.dir = s->wind_dir;
    for (int i = 0; i < g.cavern.n_collect; i++)
        g.cavern.collect[i].collected = g.cavern.collect[i].kind == COL_VANE && s->wind_dir != wind_at_first;
    memcpy(g.enemies, s->e, sizeof(s->e));
    g.n_proj = s->n_shot;
    memcpy(g.proj, s->shot, (size_t)s->n_shot * sizeof(s->shot[0]));
    for (int i = 0; i < n_worn; i++) {
        struct lm_crumble *c = &g.crumble[worn_at[i].r][worn_at[i].c];
        c->state = s->worn[i].state;
        c->timer = s->worn[i].timer;
        c->max_shake = s->worn[i].max;
    }
    g.prev_jump = g.in_jump = false;
    /* nothing the search does may finish the cavern or end the run */
    g.keys_collected = 0;
    g.portal_unlocked = g.transition_locked = g.paused = false;
    g.pending_advance = g.respawn_timer = 0;
    g.events = 0;
    g.lives = 5;
    g.down = false;
    g.n_particles = g.n_floats = 0;
}

/* dir -1/0/1, vert -1 up / 1 down; the jump is held from the start, the direction begins after `delay` seconds */
struct act { int dir, vert; bool jump; double secs, delay; };
static struct act const acts[] = {
    {-1, 0, 0, 0.08, 0}, {1, 0, 0, 0.08, 0}, {-1, 0, 0, 0.25, 0}, {1, 0, 0, 0.25, 0}, {0, 0, 0, 0.35, 0},
    {0, -1, 0, 0.2, 0}, {0, 1, 0, 0.2, 0},
    {-1, 0, 1, 0.9, 0}, {1, 0, 1, 0.9, 0}, {0, 0, 1, 0.7, 0}, {-1, 0, 1, 0.9, 0.22}, {1, 0, 1, 0.9, 0.22},
    {-1, 0, 1, 0.45, 0}, {1, 0, 1, 0.45, 0}, {0, 0, 0, 0.12, 0},
};

/* Plays one action. Returns false if it hurt or froze; *hit is set when the target was touched. */
static bool
play(struct act const *a, int target, bool *hit)
{
    int steps = (int)(a->secs * HZ), delay = (int)(a->delay * HZ);
    g.player.invuln = 0;
    g.hearts = g.max_hearts = 5;
    for (int i = 0; i < steps + HZ; i++) {
        bool over = i >= steps;
        if (over && (g.player.grounded || g.player.climbing))
            break;
        int dir = i >= delay ? a->dir : 0;
        lm_set_input(&g, dir < 0, dir > 0, !over && a->vert < 0, !over && a->vert > 0, a->jump && !over);
        g.air = 100;
        g.hitstop = 0;
        g.banner.active = false;
        lm_step(&g, 1.0 / HZ);
        if (g.player.invuln > 0 || g.player.frozen > 0 || g.respawn_timer > 0)
            return false;
        if (target >= 0) {
            if (g.cavern.collect[target].collected)
                *hit = true; /* only counts if the miner then lands safely */
        } else if (target == -1) {
            double px = g.player.x + g.player.width * 0.5, py = g.player.y + g.player.height * 0.5;
            if (lm_fabs(px - (g.cavern.portal.x + TILE_SIZE)) < 24 && lm_fabs(py - (g.cavern.portal.y + TILE_SIZE)) < 28) {
                *hit = true; /* walking into the portal ends the cavern there and then */
                return true;
            }
        }
    }
    if (*hit && !(g.player.grounded || g.player.climbing))
        return false;
    return true;
}

/* anything that moves on a clock of its own (a moored raft only follows the water) */
static bool
moving(void)
{
    for (int i = 0; i < g.n_movers; i++)
        if (g.movers[i].speed > 0)
            return true;
    return false;
}

/* where the tide is in its cycle, in half seconds */
static int
tide_step(void)
{
    struct lm_tide const *t = &g.cavern.tide;
    if (!t->on || t->low_y <= t->high_y)
        return 0;
    double period = t->low_secs + TIDE_WARNING + (t->low_y - t->high_y) / TIDE_SPEED * 2 + t->high_secs;
    return (int)(lm_fmod(g.tide_clock, period) * 2) & 255;
}

/* where the gusts are in their cycle, in quarter seconds: any coarser and a short wait looks like no wait */
static int
wind_step(void)
{
    struct lm_wind const *w = &g.cavern.wind;
    if (!w->on)
        return 0;
    return (int)(lm_fmod(g.wind_clock, w->calm_secs + WIND_WARNING + w->blow_secs) * 4) & 63;
}

/* Is there still a safe way on from here, `moves` actions ahead? A skid that ends in brambles does not count as
   having arrived. */
static bool
survives(struct snap const *s, int moves)
{
    for (unsigned k = 0; k < sizeof(acts) / sizeof(acts[0]); k++) {
        bool hit = false;
        restore(s);
        if (!play(&acts[k], -2, &hit))
            continue;
        if (moves <= 1)
            return true;
        struct snap next;
        grab(&next);
        if (survives(&next, moves - 1))
            return true;
    }
    return false;
}

/* Searches from `from` to the target collectable (or the portal when target < 0); on success `from` moves there. */
static bool
search(struct snap *from, int target)
{
    double tx = target >= 0 ? g.cavern.collect[target].x : g.cavern.portal.x + TILE_SIZE;
    double ty = target >= 0 ? g.cavern.collect[target].y : g.cavern.portal.y + TILE_SIZE;
    if (target >= 0 && g.cavern.collect[target].kind == COL_VANE && from->wind_dir != wind_at_first)
        return true; /* brushed past on the way to something else */
    memset(seen, 0, SEEN_BITS / 8);
    n_nodes = n_heap = 0;
    nodes[0].s = *from;
    double began = from->t;
    nodes[0].score = 0;
    n_nodes = 1;
    push(0);
    while (n_heap) {
        int id = pop();
        for (unsigned k = 0; k < sizeof(acts) / sizeof(acts[0]); k++) {
            bool hit = false;
            restore(&nodes[id].s);
            if (!play(&acts[k], target, &hit))
                continue;
            if (hit) {
                struct snap there;
                grab(&there);
                if (target >= 0 && !survives(&there, 3))
                    continue;
                *from = there;
                return true;
            }
            struct lm_player const *p = &g.player;
            uint64_t key = (uint64_t)(p->x / 8) | (uint64_t)(p->y / 8) << 8 | (uint64_t)(p->rider + 1) << 16 |
                           (uint64_t)p->climbing << 20 | (uint64_t)p->grounded << 21 |
                           (uint64_t)(moving() || foes_in ? ((long)(g.elapsed / 0.5)) % 64 : 0) << 22 |
                           (uint64_t)(p->vx > 60 ? 1 : p->vx < -60 ? 2 : 0) << 28 | /* a run-up changes what a jump reaches */
                           (uint64_t)tide_step() << 30 |
                           (uint64_t)(p->rider >= 0 ? (int)(g.movers[p->rider].sink * 2.9) : 0) << 38 |
                           (uint64_t)(g.drain_to / TILE_SIZE) << 41 |
                           (uint64_t)g.thawed << 47 |
                           (uint64_t)wind_step() << 54 |
                           (uint64_t)(g.cavern.wind.dir < 0) << 60 |
                           (uint64_t)(p->on_ice ? (int)(p->vx / 45) + 8 : 0) << 48; /* speed matters more on ice */
            for (int i = 0; i < n_worn; i++) /* so does which ledges have given way */
                if (g.crumble[worn_at[i].r][worn_at[i].c].state == CR_BROKEN)
                    key = (key ^ (uint64_t)(i + 1)) * 0x100000001b3ull;
            uint32_t h = (uint32_t)((key * 0x9e3779b97f4a7c15ull) >> 40) & (SEEN_BITS - 1);
            if (seen[h / 8] & (1 << (h % 8)))
                continue;
            seen[h / 8] |= (uint8_t)(1 << (h % 8));
            if (n_nodes >= MAX_NODES)
                return false;
            grab(&nodes[n_nodes].s);
            nodes[n_nodes].score = (float)(lm_hypot(p->x + 10 - tx, p->y + 13 - ty) + (g.elapsed - began) * 90 + n_nodes * 0.002);
            push(n_nodes++);
        }
    }
    return false;
}

static void
set_up(int level, bool mirror, int depth, bool with_foes)
{
    lm_init(&g, 1);
    lm_start_run(&g, "CHECK-100");
    g.depth = depth;
    lm_build_level(level, mirror, "CHECK-100", depth, &g.cavern);
    wind_at_first = g.cavern.wind.dir;
    g.n_movers = g.cavern.n_movers;
    memcpy(g.movers, g.cavern.movers, sizeof(g.movers));
    lm_reset_water(&g);
    memset(g.crumble, 0, sizeof(g.crumble));
    g.thawed = false;
    g.n_proj = 0;
    g.elapsed = 0;
    g.player.x = g.cavern.spawn.x - 10;
    g.player.y = g.cavern.spawn.y;
    g.player.fall_top = g.player.y;
    g.player.rider = -1;
    foes_in = with_foes;
    if (!with_foes)
        g.cavern.n_enemies = 0;
    lm_reset_foes(&g);
    n_worn = 0;
    for (int r = 0; r < GRID_ROWS; r++)
        for (int c = 0; c < GRID_COLS; c++) {
            int t = g.cavern.tiles[r][c];
            if ((t == T_CRUMBLE || t == T_MELT || t == T_THIN) && n_worn < MAX_WORN) {
                worn_at[n_worn].r = (uint8_t)r;
                worn_at[n_worn++].c = (uint8_t)c;
            }
        }
}

static char const *
kind_name(int kind)
{
    return kind == COL_KEY ? "key" : kind == COL_CHEST ? "chest" : kind == COL_AIR ? "air bottle" :
           kind == COL_PLUG ? "plug" : kind == COL_VALVE ? "valve" : kind == COL_VANE ? "vane" : "gem";
}

static void
cannot(int i, char const *name, bool mirror, int depth)
{
    printf("  %s%s depth %d%s: cannot reach %s at column %d row %d\n", name, mirror ? " (mirrored)" : "", depth,
           foes_in ? " with foes" : "", kind_name(g.cavern.collect[i].kind), (int)(g.cavern.collect[i].x / TILE_SIZE),
           (int)(g.cavern.collect[i].y / TILE_SIZE));
}

/* Fetches everything wanted: plugs first, in map order, then whatever is nearest and can be got to. An item that is
   under water for now is simply left until later. */
static bool
gather(struct snap *at, bool everything, char const *name, bool mirror, int depth)
{
    bool done[LM_MAX_COLLECT] = {0}, ok = true;
    for (int i = 0; i < g.cavern.n_collect; i++)
        if (g.cavern.collect[i].kind == COL_PLUG) {
            done[i] = true;
            if (!search(at, i)) {
                cannot(i, name, mirror, depth);
                return false;
            }
        }
    for (;;) {
        bool tried[LM_MAX_COLLECT] = {0}, got = false;
        for (;;) {
            int best = -1;
            double bd = 1e18;
            for (int i = 0; i < g.cavern.n_collect; i++) {
                int kind = g.cavern.collect[i].kind;
                double d = lm_hypot(g.cavern.collect[i].x - at->p.x, g.cavern.collect[i].y - at->p.y);
                if (!done[i] && !tried[i] && kind != COL_VALVE && kind != COL_VANE && (everything || kind == COL_KEY || kind == COL_AIR) && d < bd) {
                    bd = d;
                    best = i;
                }
            }
            /* a boiler valve is left until there is nothing else to be had, as it takes the ice away */
            for (int i = 0; best < 0 && i < g.cavern.n_collect; i++)
                if ((g.cavern.collect[i].kind == COL_VALVE || g.cavern.collect[i].kind == COL_VANE) && !done[i] && !tried[i])
                    best = i;
            if (best < 0)
                break;
            tried[best] = true;
            if (search(at, best)) {
                done[best] = got = true;
                break;
            }
        }
        if (got)
            continue;
        for (int i = 0; i < g.cavern.n_collect; i++)
            if (tried[i]) {
                cannot(i, name, mirror, depth);
                ok = false;
            }
        return ok;
    }
}

/* The run a map was designed around: keys, bottles and valves in the order listed, then the door, keeping count of
   the air on the way. */
static bool
designed_run(int level, bool mirror, int depth, bool with_foes)
{
    set_up(level, mirror, depth, with_foes);
    g.perks[PERK_LEAD_WEIGHTS] = weighted;
    struct snap at;
    grab(&at);
    double air = MAX_AIR, then = 0, low = MAX_AIR;
    int bottles = 0;
    for (int i = 0; i <= g.cavern.n_collect; i++) {
        bool door = i == g.cavern.n_collect;
        int kind = door ? -1 : g.cavern.collect[i].kind;
        if (!door && kind != COL_KEY && kind != COL_AIR && kind != COL_VALVE && kind != COL_VANE && kind != COL_PLUG)
            continue;
        if (!search(&at, door ? -1 : i)) {
            if (door)
                printf("  %s%s depth %d%s: cannot reach the portal\n", g.cavern.name, mirror ? " (mirrored)" : "", depth,
                       with_foes ? " with foes" : "");
            else
                cannot(i, g.cavern.name, mirror, depth);
            return false;
        }
        air -= (at.t - then) * MAX_AIR / g.cavern.air_secs;
        then = at.t;
        low = lm_min(low, air);
        if (kind == COL_AIR) {
            air = lm_min(MAX_AIR, lm_max(0, air) + AIR_BOTTLE);
            bottles++;
        }
    }
    double most = g.cavern.air_secs * (1 + bottles * AIR_BOTTLE / MAX_AIR);
    printf("  %s%s%s: route %.1f s, tank %.0f s, %d bottles, %.0f s in all (x%.2f), lowest %.0f%%, left %.0f%%\n",
           g.cavern.name, mirror ? " (mirrored)" : "", with_foes ? " with foes" : "", at.t, g.cavern.air_secs, bottles, most,
           most / at.t, low, air);
    if (low <= 0) {
        printf("  not enough air on the way round\n");
        return false;
    }
    return true;
}

/* does the map place its own bottles? (a turned gem keeps its teacup variant, so count more than one) */
static bool
designed(int level)
{
    set_up(level, false, level + 1, false);
    return g.cavern.biome == BIOME_FROST_LANTERN || g.cavern.biome == BIOME_HEIGHTS;
}

static bool
solve(int level, bool mirror, int depth)
{
    set_up(level, mirror, depth, false);
    struct snap at;
    grab(&at);
    /* chests too: any chest that can appear must be reachable */
    bool ok = gather(&at, true, g.cavern.name, mirror, depth);
    if (!search(&at, -1)) {
        printf("  %s%s depth %d: cannot reach the portal\n", g.cavern.name, mirror ? " (mirrored)" : "", depth);
        ok = false;
    }
    if (designed(level)) {
        /* foes and all, at the speed it is really played at */
        if (depth == level + 1 && !designed_run(level, mirror, depth, true))
            ok = false;
        set_up(level, mirror, depth, false);
        if (depth == level + 1 && g.cavern.wind.on) { /* the shop's weights must never shut a cavern */
            weighted = true;
            if (!designed_run(level, mirror, depth, false))
                ok = false;
            weighted = false;
        }
    } else if (depth != 50) {
        /* again from the start, taking only the keys and the air bottle */
        set_up(level, mirror, depth, false);
        grab(&at);
        if (!gather(&at, false, g.cavern.name, mirror, depth))
            ok = false;
        if (!search(&at, -1))
            ok = false;
        double most = g.cavern.air_secs * (1 + AIR_BOTTLE / MAX_AIR);
        printf("  %s%s: keys and door %.0f s, air %.0f s (%.0f s with the bottle)\n", g.cavern.name,
               mirror ? " (mirrored)" : "", at.t, g.cavern.air_secs, most);
        if (at.t > most * 0.95) {
            printf("  not enough air, needs a tank of %.0f\n", at.t / 0.95 / (1 + AIR_BOTTLE / MAX_AIR) + 1);
            ok = false;
        }
    }
    /* standing at the start for a few seconds must be safe, even with every foe present */
    set_up(level, mirror, depth, true);
    g.player.invuln = 0.9;
    for (int i = 0; i < 4 * HZ; i++) {
        g.banner.active = false;
        lm_step(&g, 1.0 / HZ);
        if (g.hearts < g.max_hearts || g.player.frozen > 0) {
            printf("  %s%s depth %d: hurt after %.1f s just standing at the start\n", g.cavern.name, mirror ? " (mirrored)" : "",
                   depth, i / (double)HZ);
            ok = false;
            break;
        }
    }
    return ok;
}

int
main(int argc, char **argv)
{
    int first = argc > 1 ? atoi(argv[1]) : 0, last = argc > 2 ? atoi(argv[2]) : lm_level_count() - 1;
    int bad = 0, total = 0;
    nodes = malloc(MAX_NODES * sizeof(*nodes));
    heap = malloc(MAX_NODES * sizeof(*heap));
    seen = malloc(SEEN_BITS / 8);
    setvbuf(stdout, NULL, _IOLBF, 0);
    for (int i = first; i <= last; i++) {
        /* the depth it first turns up at, and a deep lap (faster platforms, quicker crumbling) */
        int depths[2] = {i + 1, 50}; /* its place in the campaign, and a late-game speed */
        for (int d = 0; d < 2; d++)
            for (int m = 0; m < 2; m++, total++)
                if (!solve(i, m, depths[d]))
                    bad++;
        printf("map %2d checked\n", i);
    }
    printf("%d of %d cavern variants can be finished\n", total - bad, total);
    return bad != 0;
}
