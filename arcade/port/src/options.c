/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* options.c - what the arcade version does of its own with the options (settings.c has them, for the two versions) */
#include <stdio.h>
#include <string.h>
#include "system.h"
#include "gfx.h"
#include "window.h"
#include "options.h"
#include "shots.h"
#include "trial.h"
#include "net.h"
#include "text.h"
#include "united.h"

/* ---- the buttons of the fight ---- of the two versions: shots.h */
/* 1: CUSTOM in the console's version, and only its save says how, for it was before 0.4.1: until it is changed here kofxi.ini does not say it */
static int not_known[2];
void buttons_changed(void)
{
    int p;
    for (p = 0; p < 2; p++) if (!not_known[p] || !shots_plain(p) || shot_type(p)) options.layout[p] = shot_type(p), not_known[p] = 0;
}
void buttons_set(int p, int type) { shot_set_type(p, type), not_known[p] = 0, buttons_changed(); }


void options_ready(void)
{
    options.language_said = 0;
    not_known[0] = not_known[1] = 0;
#ifdef KOFXI_UNITED
    united->saved();
#endif
}
int options_line(const char *name, const char *value) { return (void)name, (void)value, 0; }
void options_first(int buttons, const SHOTS_OWN *own)
{
    int i;
    for (i = 0; i < 2 && !buttons; i++) {
        not_known[i] = options.layout[i] == 2;
        if (options.layout[i] < 2) shot_set_type(i, options.layout[i]);
        if (shots_plain(i)) shots_adopt(i, &own[i]);
    }
    buttons_changed();
}

int options_kept(void) { return !trial_on && !net_on(); }
void options_put(const char *all)
{
#ifdef KOFXI_UNITED
    united->save(all);
#else
    FILE *f = fopen("kofxi.ini", "w");
    if (f) fputs(all, f), fclose(f);
#endif
}
int options_shots(void) { return !not_known[0] || !not_known[1]; }
const char *options_head(void) { return "; The King of Fighters XI - options (also in the game's menu: Esc)\n"; }

/* ---- the picture while the ROM set is read ---- */
#define WHITE 0xFFFFFFUL
#define GREY 0x9098A8UL
#define YELLOW 0xFFD040UL

static void text(int x, int y, const char *s, unsigned long colour)
{
    int i, j;

    for (; *s; s++, x += 12) {
        int c = *s >= 'a' && *s <= 'z' ? *s - 32 : *s;
        if (c < 32 || c > 95 || x < 0 || x > 626) continue;
        for (j = 0; j < 14; j++)
            for (i = 0; i < 10; i++)
                if (font[c - 32][j / 2] >> (4 - i / 2) & 1) {
                    gfx_screen[y + j + 2][x + i + 2] = 0xFF000000UL;
                    gfx_screen[y + j][x + i] = 0xFF000000UL | colour;
                }
    }
}

static void centred(int y, const char *s, unsigned long colour) { text(320 - (int)strlen(s) * 6, y, s, colour); }

void options_progress(const char *what, int percent)
{
    int x, y;

    gfx_waiting = 0;
    for (y = 0; y < 480; y++) for (x = 0; x < 640; x++) gfx_screen[y][x] = 0xFF000000UL;
    centred(176, "THE KING OF FIGHTERS XI", YELLOW);
    centred(224, what, WHITE);
    for (y = 260; y < 272; y++) for (x = 120; x < 520; x++) gfx_screen[y][x] = x < 120 + percent * 4 ? 0xFFFFD040UL : 0xFF303848UL;
    centred(300, "ONLY THE FIRST TIME", GREY);
    window_show();
    window_input();
}
