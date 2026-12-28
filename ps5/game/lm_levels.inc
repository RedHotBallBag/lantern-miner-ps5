/*
 * The hand-built caverns, included by lm_gen.c. The table at the bottom is the playing order.
 *
 * The grid is 32 x 18 tiles, with the walls, ceiling and floor added for you. Columns 1..30, rows 1..16.
 * Things you stand on are given by the row they occupy; items, foes, start and exit by the row they are
 * IN (one above the ledge). A jump climbs 3 rows (so 4 rows apart needs a ladder or lift) and clears
 * about 5 tiles (8 or more needs a moving platform). Foes are listed most basic first, and early caverns
 * only use the first few. Run tools/check-levels.sh after changing a map.
 *
 * Copyright (C) 2026 RedHotBallBag
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#define BLOCK(c0, r0, c1, r1) {OP_FILL, T_SOLID, c0, r0, c1, r1}
#define LEDGE(r, c0, c1) {OP_FILL, T_ONE_WAY, c0, r, c1, r}
#define BELT_L(r, c0, c1) {OP_FILL, T_CONVEYOR_LEFT, c0, r, c1, r}
#define BELT_R(r, c0, c1) {OP_FILL, T_CONVEYOR_RIGHT, c0, r, c1, r}
#define CRUMBLE(r, c0, c1) {OP_FILL, T_CRUMBLE, c0, r, c1, r}
#define SPIKES(r, c0, c1) {OP_FILL, T_BRAMBLE, c0, r, c1, r}
#define PIT(c0, c1) {OP_FILL, T_PIT, c0, 16, c1, 16}
#define LADDER(c, top, bottom) {OP_LADDER, 0, c, top, c, bottom}
#define SLIDER(r, left0, left1, w) {OP_MOVER, w, left0, r, left1, r}   /* left edge travels left0..left1 */
#define LIFT(c, top, bottom, w) {OP_MOVER, w, c, top, c, bottom}       /* surface travels top..bottom */
#define START(c, r) {OP_START, 0, c, r, 0, 0}
#define EXIT(c, r) {OP_EXIT, 0, c, r, 0, 0} /* two tiles wide, c is the left one */
#define KEY(c, r) {OP_KEY, 0, c, r, 0, 0}
#define GEM(c, r) {OP_GEM, 0, c, r, 0, 0}
#define CHEST(c, r) {OP_CHEST, 0, c, r, 0, 0}
#define AIR(c, r) {OP_AIR, 0, c, r, 0, 0} /* a map with none turns its furthest gem into one */
#define FOE(kind, c, r) {OP_FOE, kind, c, r, 0, 0}
/* water. A surface at row r leaves things stood on rows r and above dry. Row 17 is a dry floor. */
#define TIDE(low, high, low_secs, high_secs) {OP_TIDE, low_secs, low, high, high_secs, 0}
#define FLOOD(r) TIDE(r, r, 1, 1)                            /* still water, until a plug is pulled */
#define RAFT(r, left0, left1, w) {OP_RAFT, w, left0, r, left1, r} /* drifts if left0 != left1 */
#define PLUG(c, r, to_row) {OP_PLUG, to_row, c, r, 0, 0}
/* ice. THIN is frozen water: put its row where FLOOD's surface is. DRIP hangs from whatever is above its row. */
#define ICE(r, c0, c1) {OP_FILL, T_ICE, c0, r, c1, r}
#define MELT(r, c0, c1) {OP_FILL, T_MELT, c0, r, c1, r}
#define THIN(r, c0, c1) {OP_FILL, T_THIN, c0, r, c1, r}
#define ICEWALL(c0, r0, c1, r1) {OP_FILL, T_ICEWALL, c0, r0, c1, r1}
#define DRIP(c, r) {OP_ICICLE, 0, c, r, 0, 0}
#define ICYSLIDER(r, left0, left1, w) {OP_ICYMOVER, w, left0, r, left1, r}
#define ICYLIFT(c, top, bottom, w) {OP_ICYMOVER, w, c, top, c, bottom}
#define VALVE(c, r) {OP_VALVE, 0, c, r, 0, 0}
/* wind. It waits `calm` seconds, warns, then blows for `blow`. Updrafts fill a box of tiles. */
#define WIND_RIGHT(calm, blow) {OP_WIND, calm, 0, 0, blow, 0}
#define WIND_LEFT(calm, blow) {OP_WIND, calm, 1, 0, blow, 0}
#define UPDRAFT(c0, r0, c1, r1) {OP_UPDRAFT, 0, c0, r0, c1, r1}
#define UPGUST(c0, r0, c1, r1) {OP_UPDRAFT, 1, c0, r0, c1, r1} /* only while the wind blows */
#define SHRINE(c, r) {OP_SHRINE, 0, c, r, 0, 0} /* centred on the left edge of column c, standing on row r */
#define WASHING(c, r) {OP_SHRINE, 1, c, r, 0, 0}  /* a washing line, scenery only */
#define BALLOON(c, r) {OP_SHRINE, 2, c, r, 0, 0}  /* skin and ropes for the big balloon */
#define VANE(c, r) {OP_VANE, 0, c, r, 0, 0}       /* touch it and the wind turns round */

/* ------------------------------------------------------------- tier 1: learn one thing at a time */

static struct op const lv_hearth[] = {
    LEDGE(14, 10, 15), LEDGE(11, 17, 23), LEDGE(8, 24, 29), LEDGE(12, 2, 8), LEDGE(7, 3, 9),
    LADDER(5, 12, 16), LADDER(8, 7, 11), SLIDER(7, 11, 18, 3),
    START(3, 16), EXIT(27, 7),
    KEY(3, 11), KEY(4, 6), KEY(20, 10), KEY(27, 16),
    GEM(14, 13), GEM(15, 5), GEM(22, 16), CHEST(11, 13),
    FOE(EN_BEETLE, 20, 16), FOE(EN_GLOW_BAT, 16, 4), FOE(EN_BEETLE, 20, 10), FOE(EN_BOUNCER, 13, 13),
};

static struct op const lv_crossing[] = {
    BLOCK(1, 13, 8, 16), BLOCK(23, 13, 30, 16), PIT(9, 22),
    SLIDER(13, 9, 20, 3), LEDGE(10, 3, 7), LEDGE(10, 24, 28),
    START(2, 12), EXIT(27, 12),
    KEY(5, 9), KEY(15, 10), KEY(26, 9), KEY(30, 12),
    GEM(12, 11), GEM(19, 11), GEM(3, 9), CHEST(7, 9),
    FOE(EN_BEETLE, 24, 12), FOE(EN_GLOW_BAT, 16, 6), FOE(EN_BEETLE, 25, 9), FOE(EN_GLOW_BAT, 13, 4), FOE(EN_WISP, 16, 7),
};

static struct op const lv_loft[] = {
    LEDGE(13, 3, 14), LEDGE(13, 18, 28), LEDGE(9, 2, 10), LEDGE(9, 14, 29), LEDGE(5, 4, 20), LEDGE(5, 24, 29),
    LADDER(12, 13, 16), LADDER(26, 13, 16), LADDER(5, 9, 12), LADDER(20, 9, 12), LADDER(16, 5, 8), LADDER(27, 5, 8),
    START(3, 16), EXIT(24, 4),
    KEY(8, 12), KEY(28, 8), KEY(6, 4), KEY(2, 8), KEY(22, 16),
    GEM(23, 12), GEM(12, 4), GEM(16, 16), CHEST(4, 12),
    FOE(EN_BEETLE, 20, 16), FOE(EN_BEETLE, 21, 12), FOE(EN_BEETLE, 23, 8), FOE(EN_GLOW_BAT, 12, 7), FOE(EN_BEETLE, 11, 4),
    FOE(EN_CHARGER, 8, 8),
};

static struct op const lv_stones[] = {
    BLOCK(1, 15, 5, 16), PIT(6, 30),
    LEDGE(14, 8, 10), LEDGE(12, 13, 15), LEDGE(14, 18, 20), LEDGE(12, 23, 25), LEDGE(10, 27, 30),
    LEDGE(8, 21, 23), LEDGE(7, 15, 17), LEDGE(8, 9, 11), LEDGE(6, 3, 6),
    START(2, 14), EXIT(3, 5),
    KEY(14, 11), KEY(29, 9), KEY(22, 7), KEY(10, 7), KEY(19, 13),
    GEM(24, 11), GEM(16, 6), GEM(9, 13), CHEST(15, 6),
    FOE(EN_GLOW_BAT, 17, 10), FOE(EN_GLOW_BAT, 13, 4), FOE(EN_BEETLE, 28, 9), FOE(EN_WISP, 24, 5), FOE(EN_PISTON, 21, 11),
    FOE(EN_GLOW_BAT, 22, 3),
};

static struct op const lv_dumbwaiter[] = {
    LEDGE(8, 5, 11), LEDGE(8, 22, 26), LEDGE(4, 12, 17),
    LIFT(2, 8, 16, 2), LIFT(28, 8, 16, 2), LIFT(19, 4, 8, 2),
    START(8, 16), EXIT(13, 3),
    KEY(6, 7), KEY(25, 7), KEY(16, 3), KEY(15, 16), KEY(30, 16),
    GEM(10, 7), GEM(23, 16), GEM(20, 2), CHEST(23, 7),
    FOE(EN_BEETLE, 20, 16), FOE(EN_BEETLE, 24, 7), FOE(EN_SPIDER, 13, 6), FOE(EN_BEETLE, 9, 7), FOE(EN_WISP, 13, 11),
    FOE(EN_PISTON, 25, 12), FOE(EN_GLOW_BAT, 8, 3),
};

/* ------------------------------------------------------------- tier 2: bigger ideas */

static struct op const lv_zigzag[] = {
    LEDGE(13, 1, 30), LEDGE(9, 1, 30), LEDGE(5, 1, 30),
    LADDER(28, 13, 16), LADDER(3, 9, 12), LADDER(28, 5, 8),
    SPIKES(16, 13, 13), SPIKES(12, 16, 16), SPIKES(8, 20, 20),
    START(3, 16), EXIT(2, 4),
    KEY(18, 16), KEY(24, 12), KEY(8, 12), KEY(13, 8), KEY(23, 4),
    GEM(9, 16), GEM(30, 8), GEM(12, 4), CHEST(1, 12),
    FOE(EN_BEETLE, 20, 16), FOE(EN_BEETLE, 10, 12), FOE(EN_CHARGER, 12, 8), FOE(EN_BEETLE, 18, 4),
    FOE(EN_BOUNCER, 22, 12), FOE(EN_BEETLE, 25, 8), FOE(EN_CHARGER, 10, 4), FOE(EN_BOUNCER, 24, 16),
};

static struct op const lv_works[] = {
    BELT_R(14, 3, 13), BELT_L(14, 18, 28), BELT_L(11, 8, 23), BELT_R(8, 2, 12), BELT_L(8, 19, 29), BELT_R(5, 9, 22),
    SPIKES(16, 14, 17), BLOCK(15, 14, 16, 14),
    START(2, 16), EXIT(18, 4),
    KEY(6, 13), KEY(26, 13), KEY(12, 10), KEY(3, 7), KEY(28, 7),
    GEM(15, 13), GEM(15, 7), GEM(20, 10), CHEST(10, 4),
    FOE(EN_BEETLE, 22, 16), FOE(EN_BEETLE, 18, 10), FOE(EN_BOUNCER, 8, 7), FOE(EN_PISTON, 16, 8),
    FOE(EN_CHARGER, 23, 7), FOE(EN_BEETLE, 23, 13), FOE(EN_GLOW_BAT, 8, 3), FOE(EN_SPITTER, 29, 7),
};

/* ------------------------------------------------------------- tier 3: hard */

static struct op const lv_towers[] = {
    BLOCK(15, 7, 16, 16), LEDGE(14, 2, 6), LEDGE(11, 8, 13), LEDGE(7, 12, 14), LEDGE(7, 17, 19),
    LEDGE(11, 18, 23), LEDGE(14, 25, 29), LEDGE(4, 3, 9), LEDGE(4, 22, 28),
    LADDER(12, 7, 10), LADDER(19, 7, 10),
    START(2, 16), EXIT(25, 3),
    KEY(4, 3), KEY(15, 6), KEY(9, 10), KEY(27, 13), KEY(28, 16), KEY(11, 16),
    GEM(2, 13), GEM(20, 16), GEM(16, 3), CHEST(8, 3),
    FOE(EN_BEETLE, 22, 16), FOE(EN_BEETLE, 11, 10), FOE(EN_CHARGER, 22, 10), FOE(EN_SPIDER, 10, 5),
    FOE(EN_SPITTER, 29, 13), FOE(EN_BOUNCER, 5, 3), FOE(EN_PISTON, 24, 9), FOE(EN_WISP, 7, 8), FOE(EN_SPIDER, 27, 7),
};


/* ------------------------------------------------------------- tier 4: everything at once */


static struct op const lv_gauntlet[] = {
    BLOCK(1, 13, 24, 13), BLOCK(7, 9, 30, 9), BLOCK(1, 5, 24, 5),
    LEDGE(13, 25, 30), LEDGE(9, 1, 6), LEDGE(5, 25, 30),
    LADDER(28, 13, 16), LADDER(3, 9, 12), LADDER(28, 5, 8),
    SPIKES(16, 13, 13), SPIKES(12, 17, 17), SPIKES(8, 14, 14),
    START(3, 16), EXIT(2, 4),
    KEY(20, 16), KEY(8, 12), KEY(22, 8), KEY(14, 4), KEY(30, 4),
    GEM(10, 16), GEM(11, 8), GEM(20, 4), CHEST(30, 12),
    FOE(EN_BEETLE, 18, 16), FOE(EN_CHARGER, 12, 12), FOE(EN_CHARGER, 20, 8), FOE(EN_BEETLE, 10, 4),
    FOE(EN_SPITTER, 1, 12), FOE(EN_BOUNCER, 23, 16), FOE(EN_CHARGER, 18, 4), FOE(EN_BEETLE, 23, 12), FOE(EN_SPITTER, 30, 8),
    FOE(EN_SPIDER, 12, 1),
};

static struct op const lv_heart[] = {
    BLOCK(1, 15, 3, 16), BLOCK(28, 15, 30, 16), PIT(4, 27), BLOCK(14, 8, 17, 11),
    BELT_R(14, 6, 11), BELT_L(14, 20, 25), LEDGE(11, 2, 6), LEDGE(11, 25, 29),
    BELT_L(8, 5, 9), BELT_R(8, 22, 26), SLIDER(5, 6, 23, 3), SLIDER(15, 12, 17, 3),
    START(2, 14), EXIT(15, 7),
    KEY(2, 10), KEY(29, 10), KEY(7, 7), KEY(24, 7), KEY(15, 3),
    GEM(15, 14), GEM(8, 13), GEM(23, 13), CHEST(30, 14),
    FOE(EN_BEETLE, 22, 13), FOE(EN_GLOW_BAT, 10, 3), FOE(EN_BEETLE, 27, 10), FOE(EN_PISTON, 12, 10),
    FOE(EN_PISTON, 19, 10), FOE(EN_SPITTER, 29, 14), FOE(EN_WISP, 16, 13), FOE(EN_CHARGER, 22, 7), FOE(EN_SPIDER, 13, 1),
};


static struct op const lv_abyss[] = {
    BLOCK(1, 14, 4, 16), BLOCK(27, 14, 30, 16), PIT(5, 26),
    SLIDER(14, 5, 12, 3), LEDGE(14, 16, 19), SLIDER(14, 21, 24, 3), LADDER(18, 10, 13), LEDGE(10, 16, 21),
    SLIDER(10, 8, 12, 3), LEDGE(10, 4, 6), LIFT(1, 5, 10, 2), LEDGE(5, 4, 10), SLIDER(5, 12, 21, 3), LEDGE(5, 25, 29),
    START(2, 13), EXIT(27, 4),
    KEY(29, 13), KEY(10, 8), KEY(1, 3), KEY(17, 3), KEY(21, 9),
    GEM(13, 12), GEM(23, 12), GEM(23, 3), CHEST(5, 4),
    FOE(EN_BEETLE, 28, 13), FOE(EN_GLOW_BAT, 10, 12), FOE(EN_BEETLE, 20, 9), FOE(EN_CHARGER, 8, 4),
    FOE(EN_SPITTER, 29, 4), FOE(EN_WISP, 23, 8), FOE(EN_PISTON, 14, 7), FOE(EN_GLOW_BAT, 20, 2), FOE(EN_WISP, 8, 15),
    FOE(EN_SPIDER, 15, 1),
};

/* ------------------------------------------------------------- World 1 additions */

static struct op const lv_stair[] = {
    BLOCK(8, 14, 11, 16), BLOCK(12, 11, 15, 16), BLOCK(16, 8, 19, 16), BLOCK(20, 11, 23, 16), BLOCK(24, 14, 26, 16),
    LEDGE(5, 2, 12), LEDGE(5, 22, 28), LADDER(12, 5, 10), LADDER(22, 5, 10), SPIKES(16, 28, 28),
    START(2, 16), EXIT(3, 4),
    KEY(5, 16), KEY(14, 10), KEY(18, 7), KEY(27, 4), KEY(30, 16), KEY(9, 4),
    GEM(10, 13), GEM(21, 10), GEM(17, 3), CHEST(25, 4),
    FOE(EN_BEETLE, 25, 13), FOE(EN_GLOW_BAT, 17, 2), FOE(EN_BEETLE, 26, 4), FOE(EN_SPIDER, 6, 7),
    FOE(EN_BEETLE, 7, 4), FOE(EN_BOUNCER, 29, 16), FOE(EN_WISP, 24, 8),
};

static struct op const lv_pulley[] = {
    BLOCK(1, 15, 4, 16), PIT(5, 30),
    LIFT(6, 9, 15, 2), LEDGE(9, 9, 13), LADDER(11, 5, 8), LEDGE(5, 10, 16), LIFT(18, 5, 12, 2),
    LEDGE(12, 21, 25), LADDER(24, 8, 11), LEDGE(8, 22, 28), LIFT(29, 4, 8, 2), LEDGE(4, 22, 26),
    START(2, 14), EXIT(22, 3),
    KEY(12, 8), KEY(15, 4), KEY(22, 11), KEY(27, 7), KEY(30, 2),
    GEM(7, 7), GEM(18, 3), GEM(25, 3), CHEST(10, 4),
    FOE(EN_GLOW_BAT, 14, 12), FOE(EN_GLOW_BAT, 23, 15), FOE(EN_BEETLE, 14, 4), FOE(EN_WISP, 17, 10),
    FOE(EN_BEETLE, 25, 7), FOE(EN_GLOW_BAT, 8, 2), FOE(EN_PISTON, 27, 12),
};

static struct op const lv_greathearth[] = {
    BLOCK(14, 10, 17, 16), PIT(18, 30),
    LEDGE(13, 3, 11), LEDGE(9, 2, 7), LEDGE(5, 4, 11), LADDER(5, 13, 16), LADDER(3, 9, 12), LADDER(6, 5, 8),
    SLIDER(5, 13, 19, 3), LEDGE(5, 24, 29), SLIDER(13, 19, 25, 3), LEDGE(13, 29, 30), LEDGE(9, 22, 26),
    START(2, 16), EXIT(26, 4),
    KEY(10, 12), KEY(2, 8), KEY(15, 9), KEY(30, 12), KEY(24, 8), KEY(17, 3),
    GEM(10, 16), GEM(21, 11), GEM(13, 2), CHEST(9, 4),
    FOE(EN_BEETLE, 11, 16), FOE(EN_BEETLE, 22, 8), FOE(EN_GLOW_BAT, 11, 7), FOE(EN_BOUNCER, 9, 12),
    FOE(EN_BEETLE, 11, 4), FOE(EN_SPIDER, 22, 2), FOE(EN_WISP, 19, 11), FOE(EN_CHARGER, 28, 4),
};

/* ------------------------------------------------------------- World 2: the Flooded Hollow */

/* 11: meet the tide, with somewhere dry always a hop away */
static struct op const lv_paddling[] = {
    TIDE(17, 13, 4, 3),
    BLOCK(1, 13, 4, 16),
    LEDGE(14, 7, 9), LEDGE(11, 10, 12), LEDGE(14, 15, 17), LEDGE(11, 19, 21), LEDGE(14, 23, 25), LEDGE(11, 26, 29),
    LEDGE(8, 22, 24), LEDGE(5, 15, 20), LEDGE(5, 2, 11),
    START(2, 12), EXIT(2, 4),
    KEY(8, 16), KEY(16, 16), KEY(24, 16), KEY(28, 10), KEY(18, 4),
    GEM(11, 10), GEM(23, 7), GEM(12, 16), CHEST(26, 10),
    FOE(EN_BEETLE, 20, 16), FOE(EN_GLOW_BAT, 13, 7), FOE(EN_FISH, 13, 12), FOE(EN_BEETLE, 20, 10),
    FOE(EN_FISH, 22, 12), FOE(EN_WISP, 7, 8), FOE(EN_GLOW_BAT, 26, 3),
};

/* 12: meet rafts */
static struct op const lv_sinking[] = {
    BLOCK(1, 14, 4, 16), BLOCK(14, 14, 17, 16), BLOCK(27, 14, 30, 16), PIT(5, 26),
    RAFT(16, 6, 6, 3), RAFT(16, 11, 11, 2), RAFT(16, 19, 19, 2), RAFT(16, 23, 23, 3),
    LEDGE(11, 3, 6), LEDGE(11, 14, 17), LEDGE(11, 26, 29), LEDGE(8, 8, 11), LEDGE(8, 20, 23), LEDGE(5, 24, 29),
    START(2, 13), EXIT(27, 4),
    KEY(7, 15), KEY(12, 15), KEY(15, 10), KEY(24, 15), KEY(9, 7),
    GEM(20, 15), GEM(4, 10), GEM(15, 13), CHEST(29, 10),
    FOE(EN_FISH, 9, 12), FOE(EN_GLOW_BAT, 15, 6), FOE(EN_FISH, 22, 12), FOE(EN_BEETLE, 22, 7),
    FOE(EN_GLOW_BAT, 12, 3), FOE(EN_BEETLE, 28, 10), FOE(EN_WISP, 18, 5), FOE(EN_GLOW_BAT, 5, 6),
};

/* 13: ride the water up on a raft */
static struct op const lv_chasm[] = {
    TIDE(16, 13, 3, 4),
    BLOCK(1, 12, 5, 16), BLOCK(14, 12, 17, 16), BLOCK(26, 12, 30, 16), PIT(6, 13), PIT(18, 25),
    RAFT(16, 8, 8, 3), SLIDER(12, 18, 23, 3), SLIDER(7, 7, 21, 3),
    LEDGE(9, 15, 16), LEDGE(9, 2, 4), LEDGE(4, 25, 29),
    START(2, 11), EXIT(28, 11),
    KEY(3, 8), KEY(16, 8), KEY(9, 12), KEY(22, 10), KEY(26, 3),
    GEM(14, 11), GEM(12, 5), GEM(19, 5), CHEST(29, 3),
    FOE(EN_SPIDER, 14, 2), FOE(EN_BEETLE, 16, 11), FOE(EN_FISH, 12, 10), FOE(EN_BEETLE, 27, 11),
    FOE(EN_WISP, 21, 4), FOE(EN_FISH, 21, 10), FOE(EN_SPITTER, 28, 3), FOE(EN_GLOW_BAT, 10, 4),
};

/* 14: crumbling bridges, and the water comes over them */
static struct op const lv_bridges[] = {
    TIDE(16, 12, 4, 3),
    BLOCK(1, 11, 4, 16), BLOCK(27, 11, 30, 16), PIT(5, 26),
    CRUMBLE(13, 6, 12), LEDGE(13, 14, 17), CRUMBLE(13, 19, 25),
    LEDGE(10, 9, 11), LEDGE(10, 20, 22), CRUMBLE(8, 13, 18), LEDGE(6, 6, 9), LEDGE(6, 22, 25),
    START(2, 10), EXIT(28, 10),
    KEY(15, 12), KEY(16, 7), KEY(7, 5), KEY(24, 5), KEY(10, 9),
    GEM(8, 12), GEM(23, 12), GEM(14, 5), CHEST(21, 9),
    FOE(EN_FISH, 13, 9), FOE(EN_GLOW_BAT, 10, 3), FOE(EN_BEETLE, 16, 12), FOE(EN_FISH, 18, 9),
    FOE(EN_GLOW_BAT, 20, 3), FOE(EN_WISP, 9, 8), FOE(EN_SPITTER, 23, 5), FOE(EN_SPIDER, 14, 2),
};

/* 15: lifts that dip into the tide */
static struct op const lv_lifthall[] = {
    TIDE(16, 12, 4, 3),
    BLOCK(1, 12, 4, 16), PIT(5, 30),
    BLOCK(9, 12, 10, 16), BLOCK(15, 8, 16, 16), BLOCK(21, 5, 22, 16), LEDGE(12, 28, 30),
    LIFT(6, 12, 15, 2), LIFT(12, 8, 12, 2), LIFT(18, 5, 8, 2), LIFT(25, 5, 13, 2),
    START(2, 11), EXIT(29, 11),
    KEY(9, 11), KEY(15, 7), KEY(21, 4), KEY(13, 5), KEY(28, 8),
    GEM(7, 14), GEM(19, 3), GEM(26, 3), CHEST(22, 4),
    FOE(EN_GLOW_BAT, 12, 4), FOE(EN_FISH, 14, 8), FOE(EN_WISP, 19, 12), FOE(EN_PISTON, 24, 8),
    FOE(EN_SPITTER, 16, 7), FOE(EN_FISH, 23, 8), FOE(EN_PISTON, 14, 5), FOE(EN_SPIDER, 7, 2), FOE(EN_GLOW_BAT, 17, 2),
};

/* 16: one long slow flood, and the only way is up */
static struct op const lv_honeycomb[] = {
    TIDE(17, 6, 10, 3),
    LEDGE(14, 4, 6), LEDGE(14, 10, 12), LEDGE(14, 16, 18), LEDGE(14, 22, 24), LEDGE(14, 27, 29),
    LEDGE(11, 7, 9), LEDGE(11, 13, 15), LEDGE(11, 19, 21), LEDGE(11, 25, 27),
    LEDGE(8, 4, 6), LEDGE(8, 10, 12), LEDGE(8, 16, 18), LEDGE(8, 22, 24), LEDGE(8, 28, 30),
    LEDGE(5, 7, 9), LEDGE(5, 13, 15), LEDGE(5, 19, 21), LEDGE(5, 25, 27),
    START(2, 16), EXIT(25, 4),
    KEY(11, 13), KEY(28, 13), KEY(4, 7), KEY(20, 10), KEY(14, 4), KEY(29, 7),
    GEM(17, 13), GEM(10, 7), GEM(19, 4), CHEST(7, 4),
    FOE(EN_GLOW_BAT, 13, 13), FOE(EN_GLOW_BAT, 19, 7), FOE(EN_WISP, 9, 5), FOE(EN_FISH, 15, 7),
    FOE(EN_PISTON, 24, 10), FOE(EN_FISH, 8, 7), FOE(EN_GLOW_BAT, 11, 2), FOE(EN_SPIDER, 23, 2), FOE(EN_WISP, 22, 11),
};

/* 17: stepping from raft to raft, and no waiting about */
static struct op const lv_ferries[] = {
    BLOCK(1, 15, 4, 16), PIT(5, 30),
    RAFT(16, 6, 6, 2), RAFT(16, 10, 14, 3), RAFT(16, 19, 19, 2), RAFT(16, 23, 23, 2),
    LEDGE(14, 26, 27), LEDGE(12, 28, 30), SLIDER(10, 15, 22, 4), LEDGE(10, 7, 10),
    LEDGE(8, 1, 4), SLIDER(6, 8, 14, 3), LEDGE(6, 18, 22), LEDGE(4, 27, 30),
    START(2, 14), EXIT(28, 3),
    KEY(12, 15), KEY(29, 11), KEY(9, 9), KEY(2, 7), KEY(20, 5),
    GEM(24, 15), GEM(17, 9), GEM(10, 4), CHEST(4, 7),
    FOE(EN_FISH, 8, 11), FOE(EN_GLOW_BAT, 18, 8), FOE(EN_FISH, 17, 12), FOE(EN_WISP, 9, 6),
    FOE(EN_SPITTER, 30, 11), FOE(EN_FISH, 25, 11), FOE(EN_GLOW_BAT, 18, 3), FOE(EN_BEETLE, 21, 5), FOE(EN_SPIDER, 14, 2),
};

/* 18: belts and crumbling ledges over a flood */
static struct op const lv_plumber[] = {
    TIDE(17, 13, 5, 3),
    BLOCK(1, 11, 3, 16),
    BELT_R(14, 6, 11), CRUMBLE(14, 15, 19), BELT_L(14, 23, 28),
    BELT_L(11, 7, 13), CRUMBLE(11, 17, 20), BELT_R(11, 24, 28),
    BELT_R(8, 10, 15), LEDGE(8, 21, 25),
    LEDGE(5, 4, 10), CRUMBLE(5, 15, 19), LEDGE(5, 23, 29),
    START(2, 10), EXIT(5, 4),
    KEY(9, 16), KEY(21, 16), KEY(26, 13), KEY(14, 7), KEY(28, 4),
    GEM(17, 13), GEM(12, 10), GEM(5, 16), CHEST(24, 4),
    FOE(EN_FISH, 13, 11), FOE(EN_BEETLE, 27, 10), FOE(EN_FISH, 22, 9), FOE(EN_PISTON, 22, 12),
    FOE(EN_CHARGER, 27, 4), FOE(EN_SPIDER, 12, 2), FOE(EN_GLOW_BAT, 17, 2), FOE(EN_BEETLE, 23, 7), FOE(EN_BOUNCER, 20, 16),
};

/* 19: the twist. It is flooded to the rafters until the plugs come out */
static struct op const lv_plug[] = {
    FLOOD(7),
    LEDGE(7, 1, 6), LEDGE(7, 10, 13), LEDGE(5, 17, 21), LEDGE(7, 25, 30),
    LEDGE(12, 2, 5), LEDGE(10, 8, 12), LEDGE(12, 15, 19), LEDGE(10, 22, 27),
    LEDGE(14, 8, 11), LEDGE(14, 13, 15), LEDGE(14, 23, 25),
    PLUG(29, 6, 12), PLUG(3, 11, 17),
    START(2, 6), EXIT(18, 4),
    KEY(12, 6), KEY(24, 9), KEY(17, 11), KEY(10, 16), KEY(27, 16),
    GEM(21, 4), GEM(10, 9), GEM(18, 16), CHEST(4, 16),
    FOE(EN_FISH, 8, 4), FOE(EN_GLOW_BAT, 14, 3), FOE(EN_FISH, 23, 4), FOE(EN_BEETLE, 25, 9),
    FOE(EN_BEETLE, 20, 16), FOE(EN_WISP, 8, 3), FOE(EN_BOUNCER, 16, 11), FOE(EN_SPIDER, 26, 2),
};

/* 20: tide, rafts, fish and one plug */
static struct op const lv_reservoir[] = {
    TIDE(16, 9, 5, 3),
    BLOCK(1, 9, 3, 16), BLOCK(14, 12, 17, 16), PIT(4, 13), PIT(18, 30),
    RAFT(16, 5, 5, 3), RAFT(16, 24, 24, 3),
    LEDGE(14, 9, 11), LEDGE(11, 9, 11), LEDGE(14, 20, 22), LEDGE(11, 20, 22),
    LEDGE(9, 7, 11), LEDGE(9, 20, 24), LEDGE(6, 12, 19), LEDGE(6, 26, 29), LEDGE(5, 2, 6),
    PLUG(15, 5, 13),
    START(2, 8), EXIT(2, 4),
    KEY(6, 15), KEY(15, 11), KEY(25, 15), KEY(10, 13), KEY(28, 5), KEY(21, 13),
    GEM(10, 8), GEM(23, 8), GEM(13, 5), CHEST(29, 5),
    FOE(EN_FISH, 13, 7), FOE(EN_GLOW_BAT, 22, 3), FOE(EN_FISH, 19, 7), FOE(EN_BEETLE, 21, 8),
    FOE(EN_SPIDER, 9, 2), FOE(EN_WISP, 24, 12), FOE(EN_SPITTER, 29, 5), FOE(EN_FISH, 28, 9),
    FOE(EN_CHARGER, 18, 5), FOE(EN_PISTON, 7, 12), FOE(EN_GLOW_BAT, 8, 5), FOE(EN_SPIDER, 25, 2),
};

/* ------------------------------------------------------------- World 3: the Frost Vault */

/* The player knows the game by now, so each cavern brings its new thing in at once and mixes it with what came
   before. Keys and bottles are listed in the order the cavern was designed to be done in: the level checker walks
   it that way, with every foe in, and the air is set from the time it takes. */

/* 21: ice, a few icicles and one snowman, round the great frozen monument. Room to find your feet */
static struct op const lv_slip[] = {
    ICE(17, 1, 30), SPIKES(16, 8, 8), SPIKES(16, 23, 23),
    ICE(14, 3, 7), ICE(14, 24, 28),
    LEDGE(11, 1, 3), ICE(11, 6, 10), ICE(11, 21, 25), LEDGE(11, 28, 30),
    ICE(8, 3, 8), ICE(8, 12, 19), ICE(8, 23, 28),
    LEDGE(5, 1, 4), ICE(5, 9, 13), ICE(5, 18, 22), LEDGE(5, 26, 30),
    SHRINE(16, 17),
    DRIP(9, 12), DRIP(22, 12), DRIP(11, 6),
    START(2, 16), EXIT(28, 4),
    KEY(29, 16), KEY(29, 10), KEY(20, 4), KEY(15, 7), AIR(11, 4), KEY(2, 4), KEY(2, 10),
    GEM(5, 13), GEM(26, 13), GEM(7, 7), CHEST(1, 10),
    FOE(EN_BEETLE, 27, 16), FOE(EN_BEETLE, 23, 10), FOE(EN_GLOW_BAT, 15, 3), FOE(EN_SNOWMAN, 21, 4),
    FOE(EN_GLOW_BAT, 6, 6),
};

/* 22: the chandeliers, and frozen water straight away */
static struct op const lv_chandelier[] = {
    FLOOD(15),
    BLOCK(1, 14, 6, 16), BLOCK(14, 14, 17, 16), BLOCK(25, 14, 30, 16),
    THIN(15, 7, 13), THIN(15, 18, 24),
    LEDGE(11, 3, 8), ICE(11, 12, 19), LEDGE(11, 23, 28),
    ICE(8, 1, 5), ICE(8, 8, 13), ICE(8, 18, 23), ICE(8, 26, 30),
    LEDGE(5, 1, 9), ICE(5, 11, 14), ICE(5, 17, 20), LEDGE(5, 23, 29),
    BLOCK(15, 1, 16, 9),
    DRIP(7, 12), DRIP(18, 12), DRIP(24, 12),
    DRIP(11, 9), DRIP(20, 9),
    START(2, 13), EXIT(1, 4),
    KEY(10, 14), KEY(15, 13), KEY(21, 14), KEY(28, 10), AIR(29, 7), KEY(28, 4), KEY(18, 4), KEY(13, 4), AIR(9, 7), KEY(21, 7),
    KEY(4, 10), KEY(2, 7),
    GEM(13, 10), GEM(5, 4), GEM(12, 7), CHEST(15, 10),
    FOE(EN_FISH, 10, 12), FOE(EN_BEETLE, 27, 13), FOE(EN_BEETLE, 16, 10), FOE(EN_FISH, 21, 12),
    FOE(EN_CHARGER, 19, 7), FOE(EN_SPIDER, 6, 6), FOE(EN_GLOW_BAT, 12, 3),
};

/* 23: a long skid with brambles in it, and the first Assistant Managers */
static struct op const lv_gallery[] = {
    SPIKES(16, 6, 7), SPIKES(16, 13, 13), SPIKES(16, 19, 19), SPIKES(16, 25, 25),
    LEDGE(14, 2, 4), ICE(14, 9, 11), ICE(14, 15, 17), ICE(14, 22, 23), LEDGE(14, 28, 30),
    ICE(11, 4, 26), SPIKES(10, 9, 9), SPIKES(10, 15, 15), SPIKES(10, 22, 22),
    ICE(8, 1, 7), ICE(8, 11, 20), SPIKES(7, 18, 18), ICE(8, 24, 30),
    ICE(5, 4, 14), ICE(5, 17, 28), SPIKES(4, 10, 10), SPIKES(4, 22, 22), BLOCK(15, 1, 16, 5),
    DRIP(5, 12), DRIP(19, 12), DRIP(13, 9), DRIP(8, 6), DRIP(24, 6),
    START(2, 16), EXIT(5, 4),
    KEY(10, 13), KEY(16, 16), KEY(22, 13), KEY(29, 16), KEY(25, 10), AIR(29, 7), KEY(27, 4), KEY(18, 4), KEY(6, 10), KEY(2, 7),
    AIR(12, 7), KEY(13, 4),
    GEM(10, 16), GEM(20, 7), GEM(20, 3), CHEST(26, 4),
    FOE(EN_BEETLE, 10, 16), FOE(EN_BEETLE, 28, 16), FOE(EN_PENGUIN, 4, 7), FOE(EN_CHARGER, 12, 10),
    FOE(EN_BEETLE, 19, 10), FOE(EN_PENGUIN, 19, 4), FOE(EN_GLOW_BAT, 12, 12), FOE(EN_WISP, 21, 13),
    FOE(EN_GLOW_BAT, 8, 2),
};

/* 24: melting ledges over the water, with pistons in the gaps */
static struct op const lv_defrost[] = {
    BLOCK(1, 15, 4, 16), PIT(5, 30),
    MELT(14, 6, 11), MELT(14, 15, 18), MELT(14, 22, 27),
    MELT(11, 2, 6), MELT(11, 10, 15), LEDGE(11, 19, 20), MELT(11, 24, 29),
    LEDGE(8, 1, 2), MELT(8, 5, 11), MELT(8, 15, 21), MELT(8, 24, 26), LEDGE(8, 29, 30),
    LEDGE(5, 1, 3), MELT(5, 7, 10), MELT(5, 13, 17), LEDGE(5, 21, 22), MELT(5, 25, 29),
    DRIP(8, 1), DRIP(23, 1), DRIP(16, 6), BLOCK(19, 1, 19, 5),
    START(2, 14), EXIT(1, 4),
    KEY(9, 13), KEY(16, 13), KEY(24, 13), KEY(28, 10), AIR(30, 7), KEY(27, 4), KEY(22, 4), AIR(19, 10), KEY(12, 10),
    KEY(4, 10), KEY(7, 7), KEY(17, 7), KEY(15, 4), KEY(8, 4),
    GEM(25, 10), GEM(2, 7), GEM(21, 4), CHEST(13, 10),
    FOE(EN_FISH, 13, 12), FOE(EN_GLOW_BAT, 8, 12), FOE(EN_PISTON, 22, 9), FOE(EN_FISH, 20, 12),
    FOE(EN_PISTON, 11, 5), FOE(EN_SPIDER, 11, 2), FOE(EN_WISP, 24, 6), FOE(EN_GLOW_BAT, 18, 3),
    FOE(EN_SPITTER, 1, 7), FOE(EN_BEETLE, 21, 4), FOE(EN_PISTON, 6, 6),
};

/* 25: the duck pond, and a second one upstairs */
static struct op const lv_pond[] = {
    FLOOD(15),
    BLOCK(1, 14, 3, 16), BLOCK(15, 14, 16, 16), BLOCK(28, 14, 30, 16),
    THIN(15, 4, 14), THIN(15, 17, 27),
    LEDGE(11, 5, 7), ICE(11, 11, 13), ICE(11, 18, 20), LEDGE(11, 24, 26),
    LEDGE(8, 1, 3), THIN(8, 8, 23), LEDGE(8, 28, 30),
    LEDGE(5, 4, 8), ICE(5, 11, 14), ICE(5, 17, 20), LEDGE(5, 23, 27),
    BLOCK(15, 1, 16, 4),
    DRIP(6, 12), DRIP(19, 12), DRIP(12, 12), DRIP(25, 12), DRIP(6, 6), DRIP(17, 6), DRIP(10, 1), DRIP(21, 1),
    START(2, 13), EXIT(28, 13),
    KEY(9, 14), KEY(22, 14), KEY(25, 10), AIR(29, 7), KEY(24, 4), KEY(18, 4), KEY(13, 7), KEY(13, 4),
    KEY(5, 4), AIR(2, 7), KEY(6, 10),
    GEM(12, 10), GEM(20, 7), GEM(27, 14), CHEST(25, 4),
    FOE(EN_FISH, 7, 12), FOE(EN_FISH, 19, 12), FOE(EN_FISH, 25, 12), FOE(EN_GLOW_BAT, 21, 10),
    FOE(EN_WISP, 9, 12), FOE(EN_BOUNCER, 14, 4), FOE(EN_SNOWMAN, 27, 4), FOE(EN_SPIDER, 11, 2),
    FOE(EN_GLOW_BAT, 10, 6), FOE(EN_BEETLE, 19, 10),
};

/* 26: snowmen on every floor, and belts that walk you into the line of fire */
static struct op const lv_complaint[] = {
    BLOCK(15, 12, 16, 16), BLOCK(15, 1, 16, 5), SPIKES(16, 19, 20),
    LEDGE(14, 5, 10), BELT_L(14, 20, 25),
    BELT_R(11, 2, 5), LEDGE(11, 8, 14), LEDGE(11, 18, 23), BELT_L(11, 27, 30),
    LEDGE(8, 4, 9), BELT_L(8, 12, 19), LEDGE(8, 23, 28),
    LEDGE(5, 1, 3), LEDGE(5, 7, 13), BELT_R(5, 17, 22), LEDGE(5, 25, 30),
    DRIP(8, 12), DRIP(21, 12), DRIP(11, 6), DRIP(19, 6),
    START(2, 16), EXIT(28, 4),
    KEY(13, 16), KEY(7, 13), KEY(3, 10), KEY(2, 4), AIR(10, 4), KEY(13, 7), KEY(20, 10), KEY(23, 13), KEY(28, 16), AIR(27, 7),
    KEY(18, 4),
    GEM(8, 13), GEM(15, 7), GEM(30, 10), CHEST(8, 7),
    FOE(EN_SNOWMAN, 29, 16), FOE(EN_SNOWMAN, 13, 10), FOE(EN_SNOWMAN, 4, 7), FOE(EN_SNOWMAN, 26, 4),
    FOE(EN_BEETLE, 11, 16), FOE(EN_CHARGER, 24, 16), FOE(EN_GLOW_BAT, 20, 2), FOE(EN_PISTON, 25, 11),
    FOE(EN_BOUNCER, 21, 13),
};

/* 27: management everywhere, and nothing between them holds your weight for long */
static struct op const lv_manager[] = {
    ICE(14, 4, 13), CRUMBLE(14, 15, 17), ICE(14, 19, 28),
    CRUMBLE(11, 1, 3), ICE(11, 6, 15), ICE(11, 19, 26), CRUMBLE(11, 29, 30),
    ICE(8, 3, 12), CRUMBLE(8, 14, 17), ICE(8, 19, 27),
    LEDGE(5, 1, 3), ICE(5, 6, 13), CRUMBLE(5, 16, 17), ICE(5, 20, 26), LEDGE(5, 29, 30),
    SPIKES(16, 9, 9), SPIKES(16, 22, 22),
    DRIP(8, 12), DRIP(24, 12), DRIP(22, 9), DRIP(10, 6), DRIP(28, 1), BLOCK(18, 1, 18, 5),
    START(2, 16), EXIT(29, 4),
    KEY(20, 16), KEY(26, 13), KEY(30, 10), AIR(16, 13), KEY(2, 10), KEY(4, 7), KEY(12, 4), KEY(2, 4),
    AIR(15, 7), KEY(24, 7), KEY(23, 4),
    GEM(15, 16), GEM(16, 7), GEM(16, 4), CHEST(8, 4),
    FOE(EN_PENGUIN, 10, 13), FOE(EN_PENGUIN, 23, 13), FOE(EN_PENGUIN, 11, 10), FOE(EN_PENGUIN, 22, 10),
    FOE(EN_PENGUIN, 8, 7), FOE(EN_PENGUIN, 23, 7), FOE(EN_BEETLE, 16, 16),
    FOE(EN_GLOW_BAT, 17, 12), FOE(EN_WISP, 17, 2), FOE(EN_CHARGER, 28, 16),
};

/* 28: icy lifts over frozen water, with snowmen at both ends */
static struct op const lv_icylifts[] = {
    FLOOD(15),
    BLOCK(1, 14, 3, 16), BLOCK(15, 14, 16, 16), BLOCK(28, 14, 30, 16),
    THIN(15, 4, 12), THIN(15, 19, 25),
    ICYLIFT(5, 8, 12, 3), ICYSLIDER(11, 10, 19, 3), ICYLIFT(25, 8, 12, 2),
    LEDGE(8, 9, 11), LEDGE(8, 20, 22), LEDGE(8, 28, 30),
    LEDGE(5, 1, 3), ICYSLIDER(5, 5, 10, 3), LEDGE(5, 14, 17), ICYSLIDER(5, 19, 23, 3), LEDGE(5, 28, 30),
    DRIP(10, 9), DRIP(21, 9), DRIP(15, 1), DRIP(8, 1), DRIP(24, 1), BLOCK(18, 1, 18, 5),
    START(2, 13), EXIT(1, 4),
    KEY(9, 14), KEY(15, 13), KEY(21, 14), AIR(29, 13), KEY(29, 7), KEY(29, 4), KEY(20, 4), KEY(21, 7), KEY(14, 10),
    KEY(10, 7), KEY(2, 4), AIR(15, 4), KEY(7, 4),
    GEM(13, 14), GEM(26, 14), GEM(14, 9), CHEST(2, 10),
    FOE(EN_SNOWMAN, 30, 13), FOE(EN_SNOWMAN, 16, 13), FOE(EN_SNOWMAN, 3, 4), FOE(EN_FISH, 10, 12),
    FOE(EN_FISH, 22, 12), FOE(EN_GLOW_BAT, 13, 3), FOE(EN_GLOW_BAT, 18, 9), FOE(EN_WISP, 8, 10),
    FOE(EN_SPIDER, 26, 2),
};

/* 29: the twist. Strip the old side of what the ice holds up, open the valve, then get out the way you can */
static struct op const lv_immersion[] = {
    FLOOD(15),
    BLOCK(1, 14, 3, 16), BLOCK(9, 14, 10, 16), BLOCK(18, 14, 30, 16),
    ICEWALL(20, 1, 20, 13),
    THIN(15, 4, 8), THIN(15, 11, 17),
    MELT(11, 4, 7), LEDGE(11, 10, 12), MELT(11, 14, 18),
    ICE(8, 3, 5), MELT(8, 7, 11), LEDGE(8, 15, 17),
    LEDGE(5, 1, 2), MELT(5, 4, 7), MELT(5, 10, 13), LEDGE(5, 17, 19), LADDER(2, 5, 13),
    LEDGE(11, 23, 26), CRUMBLE(8, 27, 30), LEDGE(5, 22, 24), LEDGE(5, 27, 30),
    DRIP(5, 6), DRIP(16, 1), DRIP(23, 6), DRIP(25, 12),
    START(2, 13), EXIT(28, 4),
    KEY(6, 14), KEY(13, 14), AIR(9, 13), KEY(16, 10), KEY(9, 7), KEY(12, 4), VALVE(1, 4), AIR(16, 7),
    KEY(29, 13), KEY(21, 13), AIR(24, 10), KEY(29, 7), KEY(23, 4),
    GEM(17, 13), GEM(5, 4), GEM(18, 4), CHEST(30, 13),
    FOE(EN_SNOWMAN, 12, 10), FOE(EN_FISH, 11, 12), FOE(EN_FISH, 16, 12), FOE(EN_CHARGER, 25, 13),
    FOE(EN_BEETLE, 26, 10), FOE(EN_GLOW_BAT, 13, 2), FOE(EN_WISP, 7, 9), FOE(EN_PISTON, 26, 6),
    FOE(EN_SPITTER, 30, 4),
};

/* 30: the finale. A tide, rafts, and everything the vault has */
static struct op const lv_glacier[] = {
    TIDE(16, 13, 4, 3),
    BLOCK(1, 12, 3, 16), BLOCK(14, 12, 17, 16), BLOCK(28, 12, 30, 16), PIT(4, 13), PIT(18, 27),
    RAFT(16, 5, 10, 3), RAFT(16, 19, 24, 3),
    ICE(9, 6, 11), MELT(9, 20, 24),
    LEDGE(6, 1, 3), ICE(6, 12, 19), LEDGE(6, 27, 30),
    ICE(3, 4, 9), MELT(3, 13, 17), ICE(3, 21, 26),
    DRIP(22, 10), DRIP(18, 7), DRIP(5, 4), DRIP(24, 4), DRIP(19, 1), BLOCK(11, 1, 11, 4),
    START(2, 11), EXIT(1, 5),
    KEY(8, 15), KEY(15, 11), KEY(22, 15), AIR(29, 11), KEY(22, 8), KEY(29, 5), AIR(25, 2), KEY(15, 2),
    KEY(16, 5),    KEY(13, 5), KEY(9, 8), AIR(6, 2), KEY(9, 2),
    GEM(16, 11), GEM(22, 2), GEM(11, 8), CHEST(8, 2),
    FOE(EN_FISH, 7, 10), FOE(EN_FISH, 19, 9), FOE(EN_PENGUIN, 17, 5), FOE(EN_SNOWMAN, 30, 5),
    FOE(EN_CHARGER, 16, 11), FOE(EN_SNOWMAN, 4, 2), FOE(EN_GLOW_BAT, 10, 4), FOE(EN_GLOW_BAT, 22, 6),
    FOE(EN_WISP, 25, 9), FOE(EN_SPIDER, 11, 5), FOE(EN_BEETLE, 7, 8), FOE(EN_PENGUIN, 23, 2),
};

/* `air` is how many seconds a full tank lasts, set from the route times tools/check-levels.sh prints. */
/* 31: three washing lines. Gusts carry you; the first long jump has ground under it */
static struct op const lv_washing[] = {
    WIND_RIGHT(3, 3), WASHING(14, 2),
    BLOCK(1, 16, 17, 16), BLOCK(1, 12, 1, 13),
    LEDGE(14, 1, 5), LEDGE(14, 13, 17), LEDGE(12, 20, 25), LEDGE(10, 27, 30),
    LEDGE(10, 19, 21), LEDGE(8, 14, 18), LEDGE(8, 7, 11), LEDGE(8, 1, 4),
    LEDGE(6, 1, 4), LEDGE(6, 12, 15), LEDGE(6, 23, 30),
    START(2, 13), EXIT(28, 5),
    AIR(2, 15), KEY(16, 13), KEY(23, 11), KEY(29, 9), KEY(16, 7), AIR(9, 7), KEY(2, 7), KEY(13, 5), KEY(24, 5),
    GEM(22, 11), GEM(13, 13), GEM(30, 5), CHEST(2, 5),
    FOE(EN_GULL, 9, 2), FOE(EN_GULL, 20, 2), FOE(EN_BEETLE, 12, 15), FOE(EN_WISP, 8, 11), FOE(EN_GLOW_BAT, 24, 15),
};
/* 32: a comb. Out into the wind over the teeth, back with it, then out again behind shelter */
static struct op const lv_toupee[] = {
    WIND_LEFT(3, 3),
    BLOCK(1, 16, 5, 16), PIT(6, 30),
    BLOCK(8, 14, 9, 16), BLOCK(13, 13, 14, 16), BLOCK(18, 13, 19, 16), BLOCK(23, 12, 24, 16), BLOCK(28, 11, 30, 16),
    LEDGE(9, 27, 30), LEDGE(9, 16, 19), LEDGE(9, 6, 8), LEDGE(7, 1, 3),
    LEDGE(5, 2, 11), LEDGE(5, 14, 30), BLOCK(9, 3, 9, 4), BLOCK(16, 3, 16, 4), BLOCK(23, 3, 23, 4),
    START(2, 15), EXIT(28, 4),
    KEY(13, 12), KEY(18, 12), AIR(23, 11), KEY(29, 10), KEY(19, 8), KEY(8, 8), AIR(2, 6), KEY(6, 4), KEY(25, 4),
    GEM(14, 12), GEM(28, 8), GEM(30, 4), CHEST(11, 4),
    FOE(EN_GLOW_BAT, 11, 14), FOE(EN_BARREL, 20, 4), FOE(EN_GULL, 14, 1), FOE(EN_WISP, 14, 7),
    FOE(EN_GLOW_BAT, 21, 15),
};
/* 33: three chimneys, and no other way up. The middle one only draws while it blows */
static struct op const lv_updraught[] = {
    WIND_RIGHT(3, 3),
    BLOCK(1, 16, 30, 16), PIT(13, 14), PIT(23, 24),
    BLOCK(7, 4, 7, 13), BLOCK(10, 4, 10, 13), BLOCK(16, 4, 16, 13), BLOCK(19, 4, 19, 13),
    UPDRAFT(8, 3, 9, 16), UPGUST(17, 3, 18, 16), UPDRAFT(26, 3, 27, 16),
    LEDGE(14, 1, 3), LEDGE(12, 4, 6), LEDGE(5, 3, 6),
    LEDGE(14, 12, 15), LEDGE(12, 11, 12), LEDGE(8, 13, 15), LEDGE(5, 11, 13),
    LEDGE(14, 20, 22), LEDGE(11, 22, 24), LEDGE(7, 20, 22), LEDGE(5, 22, 24),
    LEDGE(9, 28, 30), LEDGE(4, 28, 30),
    BLOCK(1, 14, 1, 15), START(2, 15), EXIT(28, 3),
    KEY(2, 13), KEY(5, 11), KEY(4, 4), KEY(12, 11), KEY(13, 7), AIR(12, 4), KEY(23, 10), KEY(21, 6), AIR(23, 4),
    KEY(29, 8), KEY(17, 8),
    GEM(14, 13), GEM(21, 13), GEM(5, 4), CHEST(30, 8),
    FOE(EN_GULL, 13, 2), FOE(EN_GULL, 16, 2), FOE(EN_BARREL, 20, 15), FOE(EN_GLOW_BAT, 29, 12),
    FOE(EN_SPIDER, 15, 1),
};
/* 34: a steeple up the middle, rotten boards out to the sides */
static struct op const lv_vicar[] = {
    WIND_LEFT(3, 3),
    BLOCK(1, 16, 30, 16), PIT(8, 10), PIT(20, 28),
    BLOCK(14, 13, 17, 16), LEDGE(14, 11, 13), LADDER(15, 7, 12), LEDGE(7, 13, 18), LADDER(16, 3, 6),
    LEDGE(3, 14, 17),
    LEDGE(7, 3, 5), LEDGE(11, 3, 8), CRUMBLE(12, 6, 9),
    LEDGE(7, 20, 22), CRUMBLE(5, 24, 26), LEDGE(5, 29, 30), LEDGE(9, 27, 30), CRUMBLE(11, 23, 25),
    START(2, 15), EXIT(15, 2),
    KEY(4, 6), KEY(4, 10), KEY(8, 11), AIR(18, 15), KEY(17, 6), AIR(21, 6), KEY(25, 4), KEY(30, 4), KEY(28, 8),
    KEY(24, 10),
    GEM(12, 13), GEM(14, 6), GEM(7, 10), CHEST(30, 8),
    FOE(EN_GULL, 6, 2), FOE(EN_GULL, 24, 1), FOE(EN_WISP, 11, 9), FOE(EN_GLOW_BAT, 26, 14), DRIP(20, 1),
};
/* 35: islands over nothing at all. Long jumps with the wind, short ones against it */
static struct op const lv_deckchair[] = {
    WIND_RIGHT(3, 3),
    PIT(1, 30), BLOCK(1, 12, 4, 13), BLOCK(1, 10, 1, 11),
    LEDGE(12, 12, 15), LEDGE(12, 23, 26), LEDGE(10, 28, 30), SLIDER(14, 5, 17, 3),
    LEDGE(10, 18, 20), LEDGE(8, 13, 16), LEDGE(8, 9, 12), LEDGE(8, 3, 6),
    LEDGE(6, 1, 4), LEDGE(6, 12, 15), LEDGE(6, 23, 26), LEDGE(4, 27, 30),
    START(2, 11), EXIT(28, 3),
    KEY(13, 11), KEY(24, 11), KEY(29, 9), KEY(16, 7), AIR(11, 7), KEY(4, 7), AIR(2, 5), KEY(12, 5), KEY(23, 5),
    GEM(9, 7), GEM(3, 5), GEM(14, 5), CHEST(1, 5),
    FOE(EN_GULL, 8, 2), FOE(EN_GULL, 19, 2), FOE(EN_GULL, 18, 9), FOE(EN_WISP, 27, 6),
};
/* 36: a pyramid of boards that will not wait */
static struct op const lv_bishop[] = {
    WIND_LEFT(3, 3),
    BLOCK(1, 16, 30, 16), PIT(8, 11), PIT(20, 23),
    CRUMBLE(14, 3, 6), CRUMBLE(14, 25, 28), LEDGE(12, 7, 10), CRUMBLE(12, 21, 24), CRUMBLE(10, 11, 13),
    CRUMBLE(10, 18, 20), LEDGE(8, 14, 17), CRUMBLE(6, 10, 12), CRUMBLE(6, 19, 21), CRUMBLE(4, 14, 17),
    LEDGE(8, 3, 6), LEDGE(6, 25, 28),
    BLOCK(17, 14, 17, 15), START(16, 15), EXIT(15, 3),
    KEY(4, 13), KEY(27, 13), KEY(8, 11), KEY(23, 11), AIR(19, 9), KEY(4, 7), AIR(15, 7), KEY(27, 5), KEY(11, 5),
    GEM(26, 13), GEM(12, 9), GEM(20, 5), CHEST(3, 7),
    FOE(EN_GULL, 6, 2), FOE(EN_GULL, 24, 2), FOE(EN_BARREL, 27, 15), FOE(EN_WISP, 16, 11), FOE(EN_GLOW_BAT, 2, 5),
};
/* 37: three railway lines and nothing under any of them */
static struct op const lv_rails[] = {
    WIND_RIGHT(3, 3),
    PIT(1, 30), BLOCK(1, 12, 1, 13),
    LEDGE(14, 1, 4), SLIDER(14, 6, 12, 3), LEDGE(14, 15, 17), SLIDER(14, 19, 25, 3), LEDGE(14, 28, 30),
    LEDGE(12, 28, 30), LEDGE(10, 26, 30), SLIDER(10, 18, 23, 3), LEDGE(10, 14, 16), SLIDER(10, 6, 11, 3),
    LEDGE(10, 1, 4), LEDGE(8, 1, 3), LEDGE(6, 1, 4), SLIDER(6, 6, 11, 3), LEDGE(6, 14, 16), LEDGE(6, 24, 27),
    LEDGE(4, 28, 30),
    START(2, 13), EXIT(28, 3),
    KEY(16, 13), KEY(29, 13), AIR(29, 9), KEY(15, 9), KEY(9, 9), KEY(2, 9), AIR(2, 7), KEY(15, 5), KEY(25, 5),
    GEM(27, 9), GEM(3, 5), GEM(14, 5), CHEST(30, 3),
    FOE(EN_GULL, 9, 2), FOE(EN_GULL, 20, 2), FOE(EN_GULL, 21, 7), FOE(EN_WISP, 22, 12),
};
/* 38: out with the wind, turn it at the vane, and ride it home one floor up */
static struct op const lv_weathercock[] = {
    WIND_RIGHT(3, 3),
    BLOCK(1, 16, 30, 16),
    LEDGE(14, 1, 8), LEDGE(14, 16, 19), LEDGE(14, 27, 30), LEDGE(12, 28, 30),
    LEDGE(10, 24, 28), LEDGE(10, 13, 16), LEDGE(10, 2, 5), LEDGE(8, 1, 3),
    LEDGE(6, 6, 10), LEDGE(6, 13, 17), LEDGE(4, 19, 23),
    BLOCK(1, 12, 1, 13), START(2, 13), EXIT(20, 3),
    KEY(7, 13), KEY(17, 13), KEY(27, 13), VANE(29, 11), KEY(26, 9), KEY(15, 9), KEY(4, 9), AIR(2, 7), KEY(8, 5),
    KEY(15, 5), AIR(22, 15),
    GEM(18, 13), GEM(3, 9), GEM(9, 5), CHEST(23, 3),
    FOE(EN_GULL, 11, 2), FOE(EN_GULL, 23, 6), FOE(EN_GULL, 13, 11), FOE(EN_BEETLE, 12, 15), FOE(EN_WISP, 21, 8),
};
/* 39: an icy funnel over a hole, then home along the top */
static struct op const lv_sleet[] = {
    WIND_LEFT(3, 3),
    PIT(1, 30),
    BLOCK(1, 8, 3, 9), ICE(10, 4, 6), ICE(12, 7, 9), ICE(14, 10, 12), ICE(14, 14, 16), ICE(14, 19, 21),
    ICE(12, 22, 24), ICE(10, 25, 27), BLOCK(28, 8, 30, 9),
    LEDGE(8, 19, 22), LEDGE(8, 9, 11), LEDGE(6, 3, 6), LEDGE(4, 8, 11), LEDGE(4, 14, 18),
    START(2, 7), EXIT(15, 3),
    KEY(11, 13), KEY(15, 13), KEY(20, 13), AIR(23, 11), KEY(29, 7), KEY(21, 7), KEY(10, 7), AIR(8, 11), KEY(4, 5),
    KEY(9, 3),
    GEM(10, 13), GEM(19, 7), GEM(3, 5), CHEST(18, 3),
    FOE(EN_PENGUIN, 5, 9), FOE(EN_SNOWMAN, 26, 9), FOE(EN_GULL, 9, 1), FOE(EN_GULL, 23, 3),
    FOE(EN_GLOW_BAT, 16, 10), DRIP(17, 1),
};
/* 40: all the way round the balloon and into the basket */
static struct op const lv_balloon[] = {
    WIND_RIGHT(3, 3), BALLOON(16, 7),
    PIT(1, 30),
    BLOCK(13, 4, 18, 4), BLOCK(12, 5, 19, 9), BLOCK(13, 10, 18, 10), BLOCK(14, 13, 17, 13), BLOCK(1, 13, 1, 14),
    LEDGE(15, 1, 5), LEDGE(15, 13, 16), LEDGE(15, 24, 30), UPDRAFT(29, 3, 30, 14),
    LEDGE(11, 24, 27), LEDGE(7, 23, 26), LEDGE(4, 23, 27), LEDGE(4, 20, 21),
    LEDGE(4, 8, 10), LEDGE(6, 2, 5), LEDGE(8, 6, 9), LEDGE(10, 1, 4), LEDGE(12, 6, 9),
    START(2, 14), EXIT(15, 12),
    KEY(15, 14), KEY(27, 14), KEY(25, 10), KEY(24, 6), AIR(25, 3), KEY(15, 3), KEY(3, 5), AIR(8, 7), KEY(2, 9),
    KEY(7, 11),
    GEM(28, 14), GEM(9, 3), GEM(21, 3), CHEST(17, 12),
    FOE(EN_GULL, 7, 2), FOE(EN_GULL, 24, 1), FOE(EN_GULL, 24, 12), FOE(EN_GULL, 6, 13), FOE(EN_WISP, 11, 7),
};

#define LV(map, title, hint, biome, air) {title, hint, biome, air, map, (int)(sizeof(map) / sizeof(map[0]))}

/* The campaign, in order: ten caverns to a world. Worlds 1 to 3 are finished; the caverns after them are earlier
   maps waiting to be reworked into their own worlds. */
static struct level const k_levels[] = {
    LV(lv_hearth, "The Vestibule of Mild Peril", "Grab the keys. Bottles top up air", BIOME_TIMBER_HEARTH, 42),
    LV(lv_loft, "Up the Ladder to Mrs Nuttall's", "Climb with Up and Down", BIOME_TIMBER_HEARTH, 37),
    LV(lv_crossing, "Is This the Bus to Wigan?", "Ride across the gap", BIOME_TIMBER_HEARTH, 30),
    LV(lv_stones, "Stepping Stones of the Lesser Gentry", "Mind the drop", BIOME_TIMBER_HEARTH, 30),
    LV(lv_dumbwaiter, "The Dumbwaiter Wants a Word", "Only the lifts go up", BIOME_TIMBER_HEARTH, 50),
    LV(lv_zigzag, "Left a Bit, Right a Bit, Left a Bit", "There and back again", BIOME_TIMBER_HEARTH, 56),
    LV(lv_stair, "Eighty-Six Steps and No Biscuit", "Up, over and down", BIOME_TIMBER_HEARTH, 30),
    LV(lv_towers, "Twinned With Another Tower", "Over the great wall", BIOME_TIMBER_HEARTH, 34),
    LV(lv_pulley, "Pulley Inspector Found in Marmalade", "Lifts, ladders, long drop", BIOME_TIMBER_HEARTH, 37),
    LV(lv_greathearth, "Tea With the Mayor's Spare Head", "Everything you've learned", BIOME_TIMBER_HEARTH, 53),

    LV(lv_paddling, "The Municipal Paddling Incident", "The water comes and goes", BIOME_FLOODED, 55),
    LV(lv_sinking, "Mrs Nuttall's Sinking Feeling", "Don't linger on a raft", BIOME_FLOODED, 45),
    LV(lv_chasm, "A Frankly Unnecessary Chasm", "Let the water lift you", BIOME_FLOODED, 62),
    LV(lv_bridges, "Bridge Awaiting Repair Since 1974", "Beat the tide across", BIOME_FLOODED, 48),
    LV(lv_lifthall, "Ministry of Going Up and Down", "Lifts dip when it floods", BIOME_FLOODED, 50),
    LV(lv_honeycomb, "The Bees Have Since Resigned", "Climb, and don't dawdle", BIOME_FLOODED, 50),
    LV(lv_ferries, "The 4.15 to Nowhere in Particular", "Raft to raft", BIOME_FLOODED, 82),
    LV(lv_plumber, "Plumber Last Seen in 1962", "Nothing holds still", BIOME_FLOODED, 48),
    LV(lv_plug, "Do Not Pull the Archbishop's Plug", "Pull it anyway", BIOME_FLOODED, 55),
    LV(lv_reservoir, "The Reservoir of Considerable Regret", "Everything, and wet", BIOME_FLOODED, 65),

    LV(lv_slip, "The Annual Parish Slip-Up", "Mind how you go", BIOME_FROST_LANTERN, 45),
    LV(lv_chandelier, "Mind the Chandelier, Beryl", "Chimes mean move", BIOME_FROST_LANTERN, 38),
    LV(lv_gallery, "Prickly Exhibition (Do Not Lick)", "Slippery, and spiky", BIOME_FROST_LANTERN, 30),
    LV(lv_defrost, "Defrosting Instructions Unclear", "Don't stand about", BIOME_FROST_LANTERN, 22),
    LV(lv_pond, "Kindly Keep Off the Duck Pond", "Never stop on the pond", BIOME_FROST_LANTERN, 24),
    LV(lv_complaint, "The Snowman Has Lodged a Complaint", "Jump the frost", BIOME_FROST_LANTERN, 26),
    LV(lv_manager, "Assistant Manager Is a Penguin", "Jump when it flaps", BIOME_FROST_LANTERN, 27),
    LV(lv_icylifts, "Lifts Closed Owing to Weather", "Slippery decks", BIOME_FROST_LANTERN, 28),
    LV(lv_immersion, "Who Left the Immersion On?", "Keys first, then the valve", BIOME_FROST_LANTERN, 24),
    LV(lv_glacier, "Great Aunt Edna's Glacier", "Everything, and frozen", BIOME_FROST_LANTERN, 29),

    LV(lv_washing, "Washing Day at Altitude", "Jump when it blows", BIOME_HEIGHTS, 34),
    LV(lv_toupee, "Mr Pemberton's Unsecured Toupee", "Shelter, then leap", BIOME_HEIGHTS, 40),
    LV(lv_updraught, "Kindly Do Not Feed the Updraught", "Only the draught goes up", BIOME_HEIGHTS, 44),
    LV(lv_vicar, "Ladders Condemned by the Vicar", "Do not linger", BIOME_HEIGHTS, 42),
    LV(lv_deckchair, "Deckchair Last Seen Over Skegness", "Mind the drop", BIOME_HEIGHTS, 36),
    LV(lv_bishop, "The Bishop's Crumbly Bit", "Up before it gives way", BIOME_HEIGHTS, 44),
    LV(lv_rails, "Rail Replacement Bus Not Provided", "No solid ground", BIOME_HEIGHTS, 40),
    LV(lv_weathercock, "The Weathercock Has Views", "Turn the wind round", BIOME_HEIGHTS, 46),
    LV(lv_sleet, "Sleet, and Then Some Bees", "Ice, and a big hole", BIOME_HEIGHTS, 34),
    LV(lv_balloon, "The Lord Mayor's Runaway Balloon", "Round and round and in", BIOME_HEIGHTS, 42),
    LV(lv_works, "Sausage Rethinking Plant No. 2", "Nothing stands still", BIOME_CLOCKWORK_CELLAR, 30),
    LV(lv_heart, "Local Man Marries Cuckoo Clock", "Keep time or fall", BIOME_CLOCKWORK_CELLAR, 32),
    LV(lv_gauntlet, "Attack of the Livid Teasmades", "No room to hide", BIOME_CLOCKWORK_CELLAR, 54),
    LV(lv_abyss, "The Last Abyss Before Swindon", "The last of the deep", BIOME_CLOCKWORK_CELLAR, 61),
};
