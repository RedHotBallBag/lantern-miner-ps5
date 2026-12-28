/*
 * Plays every classic cavern with the game's own rules, guardians and crumbling floor included, to prove it can be
 * finished and to time the quickest route found.
 *   wsl -d Ubuntu -- bash tools/check-levels.sh classic
 *
 * Copyright (C) 2026 RedHotBallBag
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "../ps5/game/lm_engine.c" /* for the step functions themselves */

#include <stdlib.h>

#define MAX_STATES 4000000
#define SEEN (1u << 23)
#define MAX_WORN 32

struct snap {
    struct lm_classic m;
    struct { double x, y; int dir; } e[4];
    uint8_t wear[MAX_WORN]; /* steps left on each crumbling block */
    int tick;
    unsigned got; /* keys taken on the way, in this search */
};

static struct lm_game g, fresh;
static struct snap *queue;
static uint64_t *seen;
static int worn_at[MAX_WORN][2], n_worn;

static void
grab(struct snap *s, int tick)
{
    memset(s, 0, sizeof(*s));
    s->m = g.cm;
    s->tick = tick;
    for (int i = 0; i < g.n_enemies; i++) {
        s->e[i].x = g.enemies[i].s.x;
        s->e[i].y = g.enemies[i].s.y;
        s->e[i].dir = g.enemies[i].s.direction;
    }
    for (int i = 0; i < n_worn; i++) {
        struct lm_crumble const *w = &g.crumble[worn_at[i][1]][worn_at[i][0]];
        s->wear[i] = w->state == CR_BROKEN ? 0 : w->state == CR_SHAKING ? (uint8_t)lm_round(w->timer * CL_CRUMBLE_STEPS)
                                                                       : CL_CRUMBLE_STEPS;
    }
}

static void
restore(struct snap const *s)
{
    g = fresh;
    g.cm = s->m;
    for (int i = 0; i < g.n_enemies; i++) {
        g.enemies[i].s.x = s->e[i].x;
        g.enemies[i].s.y = s->e[i].y;
        g.enemies[i].s.direction = s->e[i].dir;
    }
    for (int i = 0; i < n_worn; i++) {
        struct lm_crumble *w = &g.crumble[worn_at[i][1]][worn_at[i][0]];
        if (s->wear[i] == CL_CRUMBLE_STEPS)
            continue;
        w->state = s->wear[i] ? CR_SHAKING : CR_BROKEN;
        w->timer = (double)s->wear[i] / CL_CRUMBLE_STEPS;
        w->max_shake = 1;
    }
    cl_sync(&g);
}

static uint64_t
key_of(struct snap const *s)
{
    uint64_t h = 0xcbf29ce484222325ull;
#define MIX(v) h = (h ^ (uint64_t)(int64_t)(v)) * 0x100000001b3ull
    MIX(s->got); MIX(s->m.x); MIX(s->m.y); MIX(s->m.jump); MIX(s->m.jump_dir); MIX(s->m.fall);
    MIX(s->m.forced); MIX(s->m.prev_dir); MIX(s->m.face);
    for (int i = 0; i < 4; i++) { MIX(s->e[i].x * 4); MIX(s->e[i].dir); if (i < fresh.n_enemies && fresh.enemies[i].s.kind == EN_EUGENE) MIX(s->e[i].y * 4); }
    for (int i = 0; i < n_worn; i++) MIX(!s->wear[i]); /* only whether it is still there, or there are too many places */
    return h | 1;
}

static bool
visit(uint64_t k)
{
    uint32_t i = (uint32_t)(k >> 20) & (SEEN - 1);
    while (seen[i]) {
        if (seen[i] == k)
            return false;
        i = (i + 1) & (SEEN - 1);
    }
    seen[i] = k;
    return true;
}

static size_t most; /* states held by the last search */

/* the states still to be tried, nearest the goal first */
static struct { float score; int at; } heap[MAX_STATES];
static int n_heap;

static void
push(float score, int at)
{
    int i = n_heap++;
    for (; i && heap[(i - 1) / 2].score > score; i = (i - 1) / 2)
        heap[i] = heap[(i - 1) / 2];
    heap[i].score = score;
    heap[i].at = at;
}

static int
pop(void)
{
    int top = heap[0].at, i = 0;
    float score = heap[--n_heap].score;
    int at = heap[n_heap].at;
    for (;;) {
        int c = 2 * i + 1;
        if (c >= n_heap)
            break;
        if (c + 1 < n_heap && heap[c + 1].score < heap[c].score)
            c++;
        if (heap[c].score >= score)
            break;
        heap[i] = heap[c];
        i = c;
    }
    heap[i].score = score;
    heap[i].at = at;
    return top;
}

/* quicker routes and nearer places first */
static float
worth(struct snap const *s, int target)
{
    double tx, ty;
    if (target < 0) {
        tx = fresh.cavern.portal.col * 8;
        ty = (fresh.cavern.portal.row - 2) * 8;
    } else {
        tx = fresh.cavern.collect[target].x / CLASSIC_PX;
        ty = fresh.cavern.collect[target].base_y / CLASSIC_PX - 16;
    }
    return (float)(lm_fabs(s->m.x - tx) + lm_fabs(s->m.y - ty) + s->tick * 0.4);
}

/* Searches from `from` to key `target`, or to the door when target is -1. Keys in `have` are already in. */
static bool
search(struct snap *from, unsigned have, int target)
{
    int tail = 0;
    most = 0;
    n_heap = 0;
    memset(seen, 0, SEEN * sizeof(*seen));
    queue[tail++] = *from;
    push(0, 0);
    visit(key_of(from));
    while (n_heap) {
        struct snap s = queue[pop()];
        for (int in = 0; in < 6; in++) {
            restore(&s);
            for (int i = 0; i < g.cavern.n_collect; i++)
                g.cavern.collect[i].collected = (have | s.got) >> i & 1;
            g.keys_collected = __builtin_popcount(have | s.got);
            g.portal_unlocked = g.keys_collected == g.cavern.keys_total;
            g.in_left = in % 3 == 1;
            g.in_right = in % 3 == 2;
            g.in_jump = in >= 3;
            cl_move(&g);
            cl_sync(&g);
            if (g.respawn_timer > 0)
                continue;
            cl_guardians(&g);
            cl_check(&g);
            if (g.respawn_timer > 0 || (g.events & EV_GAME_OVER))
                continue;
            struct snap n;
            grab(&n, s.tick + 1);
            for (int i = 0; i < g.cavern.n_collect; i++)
                if (g.cavern.collect[i].collected && !(have >> i & 1))
                    n.got |= 1u << i;
            /* a key only counts once the miner is back on his feet and alive */
            if (target < 0 ? g.pending_advance > 0 : (n.got >> target & 1) && !n.m.jump && !n.m.fall) {
                *from = n;
                return true;
            }
            if (tail < MAX_STATES && visit(key_of(&n))) {
                push(worth(&n, target), tail);
                queue[tail++] = n;
                most = (size_t)tail;
            }
        }
    }
    return false;
}

static int best;

/* Tries the keys in turn, backing out of any order that leads nowhere, and stops at the first way through. */
static bool
orders(struct snap const *at, unsigned have)
{
    if (__builtin_popcount(have) == fresh.cavern.keys_total) {
        struct snap s = *at;
        if (!search(&s, have, -1))
            return false;
        best = s.tick;
        return true;
    }
    for (int i = 0; i < fresh.cavern.n_collect; i++) {
        if (have >> i & 1)
            continue;
        struct snap s = *at;
        bool ok = search(&s, have, i);
        if (!ok)
            continue;
        unsigned now = have | s.got; /* picks up any collected on the way */
        s.got = 0;
        if (orders(&s, now))
            return true;
    }
    return false;
}

int
main(int argc, char **argv)
{
    int only = argc > 1 ? atoi(argv[1]) : 0;
    queue = malloc(MAX_STATES * sizeof(*queue));
    seen = malloc(SEEN * sizeof(*seen));
    setvbuf(stdout, NULL, _IOLBF, 0);
    int bad = 0;
    int total = 0;
    for (int level = 1; level <= lm_classic_count(); level++) {
        if (only && level != only)
            continue;
        total++;
        lm_init(&g, 1);
        lm_start_classic(&g, level);
        g.lives = 99;
        fresh = g;
        n_worn = 0;
        for (int r = 0; r < GRID_ROWS; r++)
            for (int c = 0; c < GRID_COLS; c++)
                if (g.cavern.tiles[r][c] == T_CRUMBLE && n_worn < MAX_WORN) {
                    worn_at[n_worn][0] = c;
                    worn_at[n_worn++][1] = r;
                }
        struct snap start;
        grab(&start, 0);
        best = 1 << 30;
        orders(&start, 0);
        double air = fresh.cavern.air_secs, took = best * CLASSIC_TICK;
        if (best == 1 << 30) {
            printf("  %s: NO WAY THROUGH\n", fresh.cavern.name);
            bad++;
        } else {
            printf("  %s: keys and door %.0f s, air %.0f s%s\n", fresh.cavern.name, took, air,
                   took < air ? "" : "  NOT ENOUGH AIR");
            bad += took >= air;
        }
    }
    printf("%d of %d classic caverns can be finished\n", total - bad, total);
    return bad != 0;
}
