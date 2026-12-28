/*
 * Cavern Select, included by lm_app.c: start any cavern for testing. Shown only when LM_TEST_MENU is set.
 * Nothing played from here is saved or scored.
 *
 * Copyright (C) 2026 RedHotBallBag
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#define LEVELS_PER_COLUMN 15

static void
update_levels(struct app *a, struct app_input const *in)
{
    uint32_t p = in->pressed;
    int n = lm_level_count(), sel = a->level_sel;
    if (p & PAD_UP) sel = (sel + n - 1) % n;
    if (p & PAD_DOWN) sel = (sel + 1) % n;
    if (p & PAD_LEFT) sel = sel >= LEVELS_PER_COLUMN ? sel - LEVELS_PER_COLUMN : sel;
    if (p & PAD_RIGHT) sel = sel + LEVELS_PER_COLUMN < n ? sel + LEVELS_PER_COLUMN : n - 1;
    /* shoulders jump a world at a time */
    if (p & PAD_L1) sel = sel >= WORLD_SIZE ? sel - WORLD_SIZE : 0;
    if (p & PAD_R1) sel = sel + WORLD_SIZE < n ? sel + WORLD_SIZE : n - 1;
    if (sel != a->level_sel) {
        a->level_sel = sel;
        lm_audio_ui_move();
    }
    if (p & PAD_SQUARE) {
        a->level_stocked = !a->level_stocked;
        lm_audio_ui_move();
    }
    if (p & (PAD_CIRCLE | PAD_OPTIONS)) {
        lm_audio_ui_back();
        a->title_sel = 0;
        go(a, SC_TITLE);
        return;
    }
    if (p & PAD_CROSS) {
        lm_audio_ui_select();
        lm_start_practice(&a->g, sel + 1, a->level_stocked);
        a->run_active = true;
        a->over_pending = false;
        a->jump_lock = true;
        a->run_t0 = a->now - 100;
        go(a, SC_PLAY);
    }
}

static void
draw_levels(struct app *a, struct vkr *r)
{
    static char names[64][96];
    static int named;
    int n = lm_level_count() < 64 ? lm_level_count() : 64;
    char b[160];
    if (!named) {
        static struct lm_cavern cv;
        for (int i = 0; i < n; i++) {
            lm_generate_cavern("LIST", i + 1, &cv);
            snprintf(names[i], sizeof(names[i]), "%s", cv.name);
        }
        named = 1;
    }
    draw_cover(a, r, IMG_CAMP, HEX(0x55555f));
    ui_text_c(r, VKR_DISPLAY, 62, 960, 30, HEX(C_CREAM), "Cavern Select");
    ui_text_c(r, VKR_SANS, 26, 960, 112, HEX(C_MUTED), "For testing. Nothing here is saved or scored. Dimmed names are old maps.");
    for (int i = 0; i < n; i++) {
        bool on = i == a->level_sel;
        float x = 60 + (i / LEVELS_PER_COLUMN) * 606, y = 156 + (i % LEVELS_PER_COLUMN) * 52;
        vkr_rrect(r, x, y, 590, 47, 10, on ? HEX(C_AMBER) : HEXA(C_PANEL, 0.92));
        int w = lm_world_of(i + 1);
        uint32_t world = w == 1 ? HEX(C_YELLOW) : w == 2 ? HEX(C_CYAN) : w == 3 ? HEX(0x9eeaff) : w == 4 ? HEX(0x7fe0c8) : HEX(C_MUTED);
        snprintf(b, sizeof(b), "%02d", i + 1);
        ui_text(r, VKR_MONO_BOLD, 26, x + 16, y + 9, on ? HEX(C_INK) : world, b);
        float size = 25, wide = ui_text_w(r, VKR_DISPLAY_SEMI, size, names[i]);
        if (wide > 500)
            size *= 500 / wide;
        ui_text(r, VKR_DISPLAY_SEMI, size, x + 66, y + 8, on ? HEX(C_INK) : w > 4 ? HEX(C_DIM) : HEX(C_CREAM), names[i]);
    }
    snprintf(b, sizeof(b), a->level_stocked ? "Stocked up: every power, 3 teas, 20,000 points" : "Empty pockets, as a new miner");
    ui_text_c(r, VKR_MONO_BOLD, 26, 960, 950, HEX(a->level_stocked ? C_GREEN : C_MUTED), b);
    static int const gl[5] = {G_CROSS, G_SQUARE, G_L1, G_R1, G_CIRCLE};
    static char const *const lb[5] = {"Play", "Stock Up", "Back a World", "On a World", "Title"};
    hintbar(r, 5, gl, lb);
}
