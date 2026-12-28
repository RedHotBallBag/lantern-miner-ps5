/*
 * The classic caverns play the 1983 way, included by lm_engine.c. Everything happens in steps of CLASSIC_TICK on a
 * grid of old pixels (eight to a tile): half a tile a step downwards, a quarter across, a jump that always follows
 * the same arc, no steering in the air, and one touch costs a life.
 *
 * Copyright (C) 2026 RedHotBallBag
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#define CL_W 10 /* the miner, in old pixels */
#define CL_H 16
#define CL_CRUMBLE_STEPS 8 /* steps of standing before a block is gone */
#define CL_FATAL_FALL 10   /* a fall counter this high on landing: more than four tiles */

/* the height gained or lost at each step of a jump: up two and a half tiles and back */
static int const k_cl_jump[] = {-4, -4, -3, -3, -2, -2, -1, -1, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4};
#define CL_JUMP_STEPS ((int)(sizeof(k_cl_jump) / sizeof(k_cl_jump[0])))

/* The tile holding an old pixel. Old row 0 is our row 1. */
static enum lm_tile
cl_tile(struct lm_game const *g, int x, int y)
{
    return get_tile(g, x >> 3, (y >> 3) + 1);
}

/* Whether the miner's body at (x, y) overlaps a tile of this kind. */
static bool
cl_touches(struct lm_game const *g, int x, int y, enum lm_tile kind)
{
    for (int py = y & ~7; py < y + CL_H; py += 8)
        for (int px = x & ~7; px < x + CL_W; px += 8)
            if (cl_tile(g, px, py) == kind)
                return true;
    return false;
}

static bool
cl_stands_on(struct lm_game const *g, int col, int row)
{
    enum lm_tile t = get_tile(g, col, row);
    if (t == T_CRUMBLE)
        return g->crumble[row][col].state != CR_BROKEN;
    return t == T_SOLID || t == T_ONE_WAY || t == T_CONVEYOR_LEFT || t == T_CONVEYOR_RIGHT;
}

static void
cl_sync(struct lm_game *g)
{
    struct lm_player *p = &g->player;
    p->x = g->cm.x * CLASSIC_PX;
    p->y = g->cm.y * CLASSIC_PX + TILE_SIZE;
    p->facing = g->cm.face;
}

static void
cl_reset(struct lm_game *g)
{
    struct lm_player *p = &g->player;
    memset(&g->cm, 0, sizeof(g->cm));
    g->cm.x = (int)(g->cavern.spawn.x / CLASSIC_PX) & ~7;
    g->cm.y = (int)((g->cavern.spawn.y + 26 - TILE_SIZE) / CLASSIC_PX) - CL_H;
    g->cm.face = g->cavern.spawn.x > CANVAS_W * 0.5 ? -1 : 1;
    p->width = CL_W * CLASSIC_PX;
    p->height = CL_H * CLASSIC_PX;
    p->grounded = true;
    p->invuln = 0;
    cl_sync(g);
}

static void
cl_die(struct lm_game *g, bool fell)
{
    g->hearts = 0;
    g->shake_intensity = 8;
    g->hit_flash = 1;
    lose_life(g, false);
    if (fell && g->respawn_timer > 0)
        snprintf(g->banner.title, sizeof(g->banner.title), "Too Far to Fall!");
}

static void
cl_walk(struct lm_game *g, int dir)
{
    struct lm_classic *m = &g->cm;
    if (m->face != dir) { /* turning round takes a step */
        m->face = dir;
        return;
    }
    m->jump_dir = dir;
    if (!cl_touches(g, m->x + dir * 2, m->y, T_SOLID)) {
        m->x += dir * 2;
        g->player.walk_phase += 1.0 / 12;
    }
}

/* One step of the miner. */
static void
cl_move(struct lm_game *g)
{
    struct lm_classic *m = &g->cm;
    bool left = g->in_left && !g->in_right, right = g->in_right && !g->in_left;
    bool jump = g->in_jump || g->player.jump_buffer > 0;
    g->player.jump_buffer = 0;

    if (m->jump == CL_JUMP_STEPS) { /* the arc is done: from here it is a fall */
        m->jump = m->jump_dir = 0;
        m->fall = 5;
    }

    /* what is underfoot, which only counts when not on the way up */
    bool standing = false;
    int belt = 0;
    if (!(m->jump && k_cl_jump[m->jump] < 0) && (m->y + CL_H) % 8 == 0) {
        int row = (m->y + CL_H) / 8 + 1;
        for (int col = m->x >> 3; col <= (m->x + CL_W - 1) >> 3; col++) {
            if (!cl_stands_on(g, col, row))
                continue;
            standing = true;
            enum lm_tile t = get_tile(g, col, row);
            if (t == T_CONVEYOR_LEFT)
                belt = -1;
            else if (t == T_CONVEYOR_RIGHT)
                belt = 1;
            else if (t == T_CRUMBLE) {
                struct lm_crumble *w = &g->crumble[row][col];
                int steps = w->state == CR_SHAKING ? (int)lm_round(w->timer * CL_CRUMBLE_STEPS) : CL_CRUMBLE_STEPS;
                w->state = CR_SHAKING;
                w->max_shake = 1;
                w->timer = (double)--steps / CL_CRUMBLE_STEPS;
                if (steps <= 0) {
                    w->state = CR_BROKEN;
                    lm_audio_crumble();
                }
            }
        }
    }
    if (!belt)
        m->forced = 0;

    if (m->fall) {
        if (standing) {
            if (m->fall >= CL_FATAL_FALL) {
                cl_die(g, true);
                return;
            }
            m->fall = 0;
            lm_audio_land(0.3);
        } else {
            m->y += 4;
            m->fall++;
        }
    } else if (!m->jump && !standing) {
        m->fall = 1;
    }

    if (m->jump && k_cl_jump[m->jump] >= 0 && standing) { /* landed part way down the arc */
        if (belt == m->jump_dir)
            m->forced = belt;
        m->jump = m->jump_dir = 0;
    }
    if (m->jump > 0) {
        if (!cl_touches(g, m->x, m->y + k_cl_jump[m->jump], T_SOLID)) {
            m->y += k_cl_jump[m->jump++];
        } else { /* bumped: straight down */
            m->jump = m->jump_dir = 0;
            m->fall = 1;
        }
    }

    /* a conveyor takes over unless the miner is already walking against it */
    if (belt == 1 && !left)
        m->forced = 1;
    if (belt == -1 && !right)
        m->forced = -1;

    int dir = 0;
    bool free = !m->jump && !m->fall && !m->forced;
    if ((right && free && (!belt || (belt == -1 && m->prev_dir == 1))) || (m->jump && m->jump_dir == 1) || m->forced == 1) {
        dir = 1;
        cl_walk(g, 1);
    }
    if ((left && free && (!belt || (belt == 1 && m->prev_dir == -1))) || (m->jump && m->jump_dir == -1) || m->forced == -1) {
        dir = -1;
        cl_walk(g, -1);
    }
    m->prev_dir = dir;

    if (!m->jump && !m->fall && jump && !cl_touches(g, m->x, m->y + k_cl_jump[0], T_SOLID)) {
        m->jump = 1;
        m->y += k_cl_jump[0];
        lm_audio_jump(false);
    }
    if (!m->jump)
        m->jump_dir = 0;
    g->player.grounded = !m->jump && !m->fall;
    g->player.vx = dir && g->player.grounded ? dir * 100 : 0;
}

/* Guardians pace two pixels a step and take a step to turn. */
static void
cl_guardians(struct lm_game *g)
{
    for (int i = 0; i < g->n_enemies; i++) {
        struct lm_enemy *e = &g->enemies[i];
        struct lm_enemy_spawn *s = &e->s;
        e->telegraph = 0;
        if (s->kind == EN_EUGENE) { /* up and down, until the keys are gone and he sits by the door */
            if (g->portal_unlocked)
                s->direction = 1;
            else if ((s->direction > 0 && s->y >= s->max_y - 0.1) || (s->direction < 0 && s->y <= s->min_y + 0.1))
                s->direction = -s->direction;
            s->y = lm_clamp(s->y + s->direction * CLASSIC_PX, s->min_y, s->max_y);
            continue;
        }
        if ((s->direction > 0 && s->x >= s->max_x - 0.1) || (s->direction < 0 && s->x <= s->min_x + 0.1)) {
            s->direction = -s->direction;
            e->telegraph = CLASSIC_TICK;
        } else {
            s->x += s->direction * 2 * CLASSIC_PX;
        }
    }
}

static void
cl_check(struct lm_game *g)
{
    struct lm_classic const *m = &g->cm;
    struct lm_player const *p = &g->player;

    /* keys */
    for (int i = 0; i < g->cavern.n_collect; i++) {
        struct lm_collectable *item = &g->cavern.collect[i];
        int kx = (int)(item->x / TILE_SIZE) * 8, ky = ((int)(item->base_y / TILE_SIZE) - 1) * 8;
        if (item->collected || m->x + CL_W <= kx || m->x >= kx + 8 || m->y + CL_H <= ky || m->y >= ky + 8)
            continue;
        item->collected = true;
        g->keys_collected += 1;
        g->score += 100;
        lm_audio_key(g->keys_collected - 1);
        spawn_burst(g, item->x, item->y, 10, 0xffe347, 105);
        if (g->keys_collected >= g->cavern.keys_total) {
            g->portal_unlocked = true;
            lm_audio_portal_open();
        }
    }

    /* anything nasty touched or stood on, or a guardian: a pixel of grace all round */
    bool hit = cl_touches(g, m->x, m->y, T_BRAMBLE) || cl_touches(g, m->x, m->y, T_ICICLE) ||
               ((m->y + CL_H) % 8 == 0 && (cl_tile(g, m->x, m->y + CL_H) == T_BRAMBLE ||
                                           cl_tile(g, m->x + CL_W - 1, m->y + CL_H) == T_BRAMBLE));
    for (int i = 0; i < g->n_enemies && !hit; i++) {
        struct lm_enemy const *e = &g->enemies[i];
        double grace = 1.5 * CLASSIC_PX;
        hit = p->x + grace < e->s.x + e->width - grace && p->x + p->width - grace > e->s.x + grace &&
              p->y + grace < e->s.y + e->height - grace && p->y + p->height - grace > e->s.y + grace;
    }
    if (hit) {
        cl_die(g, false);
        return;
    }

    /* the way out, once every key is in */
    int px = g->cavern.portal.col * 8, py = (g->cavern.portal.row - 2) * 8;
    if (g->portal_unlocked && m->x + CL_W > px + 8 && m->x < px + 8 && m->y + CL_H > py + 8 && m->y < py + 8) {
        char t[128];
        g->transition_locked = true;
        g->score += (int)lm_round(g->air) * 10;
        lm_audio_portal_enter();
        snprintf(t, sizeof(t), "%s Cleared!", g->cavern.name);
        g->pending_advance = 2.4;
        set_banner(g, t, "Just like 1983, only warmer", 2.4);
    }
}

static void
cl_step(struct lm_game *g, double dt)
{
    if (g->transition_locked)
        return;
    g->player.jump_buffer = lm_max(0, g->player.jump_buffer - dt);
    g->cm.clock += dt;
    if (g->cm.clock >= CLASSIC_TICK) {
        g->cm.clock -= CLASSIC_TICK;
        cl_move(g);
        cl_sync(g);
        if (g->respawn_timer > 0 || g->down || (g->events & EV_GAME_OVER))
            return;
        cl_guardians(g);
        cl_check(g);
    }
    update_scarf(g, &g->player, dt);
}
