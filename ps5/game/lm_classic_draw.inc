/*
 * The classic caverns' own scenery: flat blocks on black in the old eight colours, included by lm_render.c.
 * The pixel art here is ours. The miner and guardians are the usual ones, drawn larger.
 *
 * Copyright (C) 2026 RedHotBallBag
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#define ZX_BLACK 0x000000
#define ZX_BLUE 0x0000d7
#define ZX_RED 0xd70000
#define ZX_MAGENTA 0xd700d7
#define ZX_GREEN 0x00d700
#define ZX_CYAN 0x00d7d7
#define ZX_YELLOW 0xd7d700
#define ZX_WHITE 0xd7d7d7

/* Rows of pixels, '#' lit. Runs are drawn as one rectangle so no seams show between neighbours. */
static void
bitmap(struct wc const *c, double x, double y, double pw, double ph, char const *const *rows, int n, bool flip,
       uint32_t col)
{
    for (int r = 0; r < n; r++) {
        int w = (int)strlen(rows[r]);
        for (int i = 0; i < w;) {
            if (rows[r][flip ? w - 1 - i : i] != '#') {
                i++;
                continue;
            }
            int j = i + 1;
            while (j < w && rows[r][flip ? w - 1 - j : j] == '#')
                j++;
            fr(c, x + i * pw, y + r * ph, (j - i) * pw, ph, col);
            i = j;
        }
    }
}

static void
tile_art(struct wc const *c, int col, int row, char const *const *rows, int n, uint32_t colour)
{
    bitmap(c, col * TILE_SIZE, row * TILE_SIZE, TILE_SIZE / 8.0, TILE_SIZE / 8.0, rows, n, false, colour);
}

static char const *const k_zx_floor[] = {"########", "########", "##.###.#", "#.#.#.#.", "..#...#."};
static char const *const k_zx_crumble[] = {"########", "#.##.##.", "..#..#..", ".#..#..#", "#..#..#."};
static char const *const k_zx_mortar[] = {"########", "..#.....", "..#.....", "########", "......#.", "......#.",
                                          "########", "..#....."};
static char const *const k_zx_plant[] = {"...#....", ".#.#..#.", ".##.#.#.", "..#.###.", "#..###..", "##.##..#",
                                         ".#####.#", "...####."};
static char const *const k_zx_icicle[] = {"########", ".######.", ".######.", "..####..", "..###...", "...##...",
                                          "...#....", "...#...."};
static char const *const k_zx_key[] = {".###....", "#...#...", "#...#...", ".###....", "...#....", "....#.#.",
                                       ".....#..", "......#."};

static char const *const k_zx_check[] = {"########", "########", "#.#.#.#.", ".#.#.#.#", "#.#.#.#.", "########"};
static char const *const k_zx_lattice[] = {"##....##", "###..###", ".##..##.", "...##...", "...##...", ".##..##.",
                                           "###..###", "##....##"};
static char const *const k_zx_spider[] = {"...##...", "##.##.##", "..####..", "##.##.##", "..####..", ".#.##.#.",
                                          "##....##", "..#..#.."};

static char const *const k_zx_star[] = {"...#....", "...#....", "...#....", ".#.#.#..", "..###...", "##.#.##.",
                                        "..###...", ".#.#.#.."};

/* The landlord of the last room: flat cap, spectacles, a moustache of real consequence. All our own. */
static char const *const k_zx_landlord[] = {
    "....########....", "...##########...", "..############..", "##############..", "...#........#...",
    "..#.###..###.#..", "..#.#.####.#.#..", "..#.###..###.#..", "..#....##....#..", "..##..####..##..",
    "..############..", "..##.######.##..", "...#........#...", "...##..##..##...", "....########....",
    "......####......"};

/*
 * Each cavern's colours: paper, floors, brick and its mortar, conveyor, plants and the door. A cavern may also have
 * its own floor, wall and nasty, a second colour for the crumbling floor, and threads to hang things from.
 */
struct zx_thread { int8_t col, top, bottom; };
struct zx_room {
    uint32_t paper, floor, brick, mortar, belt, plant, door, bars, crumble;
    char const *const *floor_art, *const *wall_art, *const *plant_art;
    struct zx_thread thread[2];
    uint32_t drip; /* icicles, where they are not cyan */
};
static struct zx_room const k_zx_rooms[] = {
    {ZX_BLACK, ZX_RED, ZX_RED, ZX_YELLOW, ZX_GREEN, ZX_GREEN, ZX_BLUE, ZX_YELLOW, ZX_RED, /* Central Cavern */
     NULL, NULL, NULL, {{0, 0, 0}}},
    {ZX_BLUE, ZX_MAGENTA, ZX_RED, ZX_YELLOW, ZX_YELLOW, ZX_GREEN, ZX_RED, ZX_MAGENTA, ZX_MAGENTA, /* The Cold Room */
     NULL, NULL, NULL, {{0, 0, 0}}},
    {ZX_BLACK, 0x00ffff, ZX_BLUE, ZX_CYAN, ZX_RED, ZX_MAGENTA, ZX_BLUE, ZX_YELLOW, 0x00a8a8, /* The Menagerie */
     k_zx_check, k_zx_lattice, k_zx_spider, {{18, 1, 1}, {1, 9, 11}}},
    {ZX_BLACK, ZX_YELLOW, ZX_BLUE, ZX_CYAN, ZX_MAGENTA, ZX_CYAN, ZX_BLUE, ZX_YELLOW, 0xa8a800, /* Uranium Workings */
     NULL, NULL, k_zx_star, {{0, 0, 0}}},
    {ZX_RED, ZX_CYAN, ZX_YELLOW, ZX_CYAN, ZX_YELLOW, ZX_YELLOW, ZX_RED, ZX_WHITE, ZX_GREEN, /* Eugene's Lair */
     NULL, NULL, NULL, {{0, 0, 0}}, ZX_MAGENTA},
};

static struct zx_room const *
zx_room(struct lm_game const *g)
{
    int n = (int)(sizeof(k_zx_rooms) / sizeof(k_zx_rooms[0]));
    return &k_zx_rooms[(g->classic - 1) % n];
}

static void
draw_classic_tiles(struct wc const *c, struct lm_game const *g, double time)
{
    struct zx_room const *room = zx_room(g);
    int step = (int)(time * 12) % 4;
    for (int row = 1; row < GRID_ROWS - 1; row++) {
        for (int col = 0; col < GRID_COLS; col++) {
            double x = col * TILE_SIZE, y = row * TILE_SIZE, u = TILE_SIZE / 8.0;
            enum lm_tile t = g->cavern.tiles[row][col];
            bool side = col == 0 || col == GRID_COLS - 1;
            if (t == T_ONE_WAY || (t == T_SOLID && row == GRID_ROWS - 2 && !side)) {
                if (room->floor_art)
                    tile_art(c, col, row, room->floor_art, 6, RGB(room->floor));
                else
                    tile_art(c, col, row, k_zx_floor, 5, RGB(room->floor));
            } else if (t == T_SOLID) {
                fr(c, x, y, TILE_SIZE, TILE_SIZE, RGB(room->brick));
                tile_art(c, col, row, room->wall_art ? room->wall_art : k_zx_mortar, 8, RGB(room->mortar));
            } else if (t == T_CRUMBLE) {
                struct lm_crumble const *w = &g->crumble[row][col];
                if (w->state == CR_BROKEN)
                    continue;
                /* wears away from underneath, so the boots stay on it to the last */
                int left = 5;
                if (w->state == CR_SHAKING && w->max_shake > 0)
                    left = 1 + (int)(4.99 * lm_clamp(w->timer / w->max_shake, 0.0, 1.0)) % 5;
                tile_art(c, col, row, k_zx_crumble, left, RGB(room->crumble));
            } else if (t == T_CONVEYOR_LEFT || t == T_CONVEYOR_RIGHT) {
                int shift = t == T_CONVEYOR_LEFT ? step : 3 - step;
                for (int i = 0; i < 2; i++) {
                    int px = (i * 4 + 4 - shift) % 8;
                    fr(c, x + px * u, y, u * 2 > (8 - px) * u ? (8 - px) * u : u * 2, u * 3, RGB(room->belt));
                }
                fr(c, x, y + u, TILE_SIZE, u, RGB(room->belt));
                fr(c, x, y + u * 4, TILE_SIZE, u, RGB(room->belt));
            } else if (t == T_BRAMBLE) {
                tile_art(c, col, row, room->plant_art ? room->plant_art : k_zx_plant, 8, RGB(room->plant));
            } else if (t == T_ICICLE) {
                tile_art(c, col, row, k_zx_icicle, 8, RGB(room->drip ? room->drip : ZX_CYAN));
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        struct zx_thread const *h = &room->thread[i];
        if (h->col)
            fr(c, (h->col + 0.375) * TILE_SIZE, h->top * TILE_SIZE, TILE_SIZE / 8.0,
               (h->bottom - h->top + 1) * TILE_SIZE, RGB(room->plant));
    }
}

static void
draw_classic_key(struct wc const *c, struct lm_collectable const *it, double time)
{
    static uint32_t const ink[4] = {ZX_MAGENTA, ZX_YELLOW, ZX_CYAN, ZX_GREEN};
    int col = (int)lm_floor(it->x / TILE_SIZE), row = (int)lm_floor(it->base_y / TILE_SIZE);
    tile_art(c, col, row, k_zx_key, 8, RGB(ink[((int)(time * 6) + col) % 4]));
}

static void
draw_classic_portal(struct wc const *c, struct lm_game const *g, double time)
{
    double x = g->cavern.portal.x, y = g->cavern.portal.y, s = TILE_SIZE * 2, u = s / 16.0;
    bool lit = g->portal_unlocked && (int)(time * 6) % 2;
    struct zx_room const *room = zx_room(g);
    fr(c, x, y, s, s, RGB(lit ? room->bars : room->door));
    uint32_t bar = RGB(lit ? room->door : room->bars);
    for (int i = 0; i <= 15; i += 5) {
        fr(c, x + i * u, y, u, s, bar);
        fr(c, x, y + i * u, s, u, bar);
    }
}

static void
draw_classic_cavern(struct wc const *c, struct lm_game const *g)
{
    double time = g->elapsed;
    fr(c, 0, 0, CANVAS_W, CANVAS_H, RGB(ZX_BLACK));
    fr(c, 0, TILE_SIZE, CANVAS_W, CANVAS_H - 2 * TILE_SIZE, RGB(zx_room(g)->paper));
    draw_classic_tiles(c, g, time);
    draw_classic_portal(c, g, time);
    for (int i = 0; i < g->cavern.n_collect; i++)
        if (!g->cavern.collect[i].collected)
            draw_classic_key(c, &g->cavern.collect[i], time);
    for (int i = 0; i < g->n_enemies; i++) {
        struct lm_enemy const *e = &g->enemies[i];
        if (e->s.kind != EN_EUGENE) {
            draw_big_enemy(c, e, time);
            continue;
        }
        /* with the keys gone he turns every colour going */
        static uint32_t const cross[4] = {ZX_MAGENTA, ZX_YELLOW, ZX_CYAN, ZX_GREEN};
        double u = e->width / 16.0;
        bitmap(c, e->s.x, e->s.y, u, u, k_zx_landlord, 16, false,
               RGB(g->portal_unlocked ? cross[(int)(time * 8) % 4] : ZX_WHITE));
    }
    draw_big_player(c, &g->player, time, RGB(lm_biomes[g->cavern.biome].lantern_glow));
}
