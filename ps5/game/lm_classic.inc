/*
 * The classic caverns: the 1983 layouts rebuilt from our own parts, included by lm_gen.c after lm_levels.inc.
 * The original screen is 32 x 16, so its row 0 is row 1 here and its floor is row 16. How they play is in
 * lm_classic_engine.inc.
 *
 * Copyright (C) 2026 RedHotBallBag
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#define ICICLE(c, r) {OP_FILL, T_ICICLE, c, r, c, r} /* hangs from whatever is above */
#define OPS(a) a, (int)(sizeof(a) / sizeof(a[0]))

static struct op const cl_central[] = {
    BLOCK(1, 16, 30, 16),
    LEDGE(6, 1, 13), CRUMBLE(6, 14, 17), LEDGE(6, 18, 18), CRUMBLE(6, 19, 22), LEDGE(6, 23, 30),
    LEDGE(8, 1, 3), BLOCK(17, 9, 19, 9),
    LEDGE(10, 1, 4), BELT_L(10, 8, 27),
    LEDGE(11, 29, 30),
    BLOCK(20, 13, 22, 13), CRUMBLE(13, 23, 27), LEDGE(13, 28, 30),
    LEDGE(14, 5, 19),
    ICICLE(11, 1), ICICLE(16, 1), SPIKES(5, 23, 23), SPIKES(5, 27, 27), SPIKES(9, 21, 21), SPIKES(13, 12, 12),
    START(2, 15), EXIT(29, 15),
    KEY(9, 1), KEY(16, 2), KEY(29, 1), KEY(24, 5), KEY(30, 7),
};

static struct op const cl_cold[] = {
    BLOCK(1, 16, 30, 16), BLOCK(19, 1, 30, 1), ICICLE(30, 2),
    CRUMBLE(4, 21, 23), LEDGE(4, 24, 24),
    LEDGE(6, 1, 19),
    BLOCK(28, 6, 28, 13), BLOCK(25, 7, 25, 13),
    LEDGE(7, 21, 24), CRUMBLE(7, 26, 27),
    LEDGE(8, 1, 1), CRUMBLE(8, 2, 6),
    CRUMBLE(9, 26, 27),
    LEDGE(10, 9, 15), CRUMBLE(10, 26, 27),
    CRUMBLE(11, 19, 22), CRUMBLE(11, 26, 27),
    BELT_R(12, 3, 6), CRUMBLE(12, 26, 27),
    LEDGE(13, 14, 17), CRUMBLE(13, 26, 27),
    CRUMBLE(14, 8, 11),
    START(2, 15), EXIT(29, 15),
    KEY(7, 2), KEY(24, 2), KEY(26, 8), KEY(3, 10), KEY(19, 13),
};

static struct op const cl_menagerie[] = {
    BLOCK(1, 16, 30, 16),
    LEDGE(6, 1, 4), CRUMBLE(6, 5, 30),
    LEDGE(8, 1, 6), LEDGE(8, 27, 30),
    BELT_L(10, 6, 11),
    LEDGE(11, 25, 30),
    LEDGE(12, 14, 18),
    LEDGE(13, 5, 10),
    LEDGE(14, 21, 30),
    SPIKES(1, 10, 10), SPIKES(1, 27, 27), SPIKES(2, 18, 18), SPIKES(12, 1, 1), /* spiders; their threads are only drawn */
    START(2, 15), EXIT(29, 13),
    KEY(6, 1), KEY(15, 1), KEY(23, 1), KEY(30, 7), KEY(21, 7),
};

/* Guardians, in old pixels as the original measures them: the row their heads are on and the ends of the beat. */
struct classic_guard { uint8_t kind; uint8_t y, left, right, start; int8_t dir; };

static struct classic_guard const cg_central[] = {{EN_BEETLE, 56, 64, 126, 64, 1}};
static struct classic_guard const cg_cold[] = {{EN_PENGUIN, 24, 8, 150, 150, -1}, {EN_PENGUIN, 104, 96, 238, 238, -1}};

static struct classic_guard const cg_menagerie[] = {
    {EN_OSTRICH, 104, 8, 158, 152, -1}, {EN_OSTRICH, 24, 8, 134, 128, -1}, {EN_OSTRICH, 24, 144, 238, 144, 1}};

static struct level const k_classic[] = {
    {"Central Cavern", "Gather 5 Keys", BIOME_TIMBER_HEARTH, 60, OPS(cl_central)},
    {"The Cold Room", "Mind the penguins", BIOME_FROST_LANTERN, 60, OPS(cl_cold)},
    {"The Menagerie", "Do not feed the birds", BIOME_TIMBER_HEARTH, 60, OPS(cl_menagerie)},
};

static struct { struct classic_guard const *g; int n; } const k_classic_guards[] = {{OPS(cg_central)}, {OPS(cg_cold)}, {OPS(cg_menagerie)}};
