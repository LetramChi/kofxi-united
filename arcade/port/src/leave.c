/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* leave.c - see leave.h. While nobody plays the game reads only START and the coins, so the button that goes back is free. The question looks
 * as EXIT GAME's in the PS2 version, and it is that one if the program was started with --arcade: there is no main menu to go to. The credits that were put in stay: the board keeps them (board_save). */
#include <stdio.h>
#include <string.h>
#include "system.h"
#include "united.h"
#include "options.h"
#include "window.h"
#include "replay.h"
#include "hd.h"
#include "pen.h"
#include "leave.h"

#define QUIET 60                        /* frames since these screens came: who was still pressing for the game does not ask */
#define ALONE 600                       /* calls without an answer: it is no */
extern unsigned short g_scene_number;
static int quiet, asks, yes, left;

/* 0x100 to 0x104 and 0x200: the opening, the demonstration, the ranking, PRESS START. 2, 4, 7 and 8 come between them; 5 and 6 are errors of the board */
static int nobody(void)
{
    int n = g_scene_number;
#ifdef KOFXI_UNITED
    return (united->people || united->alone) && n < 0x300 && n > 1 && n != 5 && n != 6 && !board_testing() && !replay_playing();
#else
    (void)n;
    return 0;
#endif
}
int leave_here(void) { return nobody() && quiet >= QUIET; }
int leave_asks(void) { return asks; }
void leave_no(void) { asks = 0; }

static int is_key(int key, int d) { return key && (key == options.key[0][d] || key == options.key[1][d]); }

int leave_frame(int key, unsigned long fresh)
{
#ifdef KOFXI_UNITED
    int circle = !options.confirm, start = fresh & PAD_START || is_key(key, DO_START);
    int ok = fresh & (circle ? PAD_B : PAD_A) || is_key(key, circle ? DO_D : DO_B), back = fresh & (circle ? PAD_A : PAD_B) || is_key(key, circle ? DO_B : DO_D) || key == KEY_ESC;

    if (!nobody()) { quiet = asks = 0; return LEAVE_NOT; }
    if (!asks) {
        if (quiet < QUIET) { quiet++; return LEAVE_NOT; }
        if (!back || start) return LEAVE_NOT;
        asks = 1, yes = 0, left = ALONE;
        return LEAVE_WAITS;
    }
    if (start) { asks = 0; return LEAVE_PLAYS; }
    if (key == KEY_LEFT || fresh & PAD_LEFT || is_key(key, DO_LEFT)) yes = 0, left = ALONE;
    if (key == KEY_RIGHT || fresh & PAD_RIGHT || is_key(key, DO_RIGHT)) yes = 1, left = ALONE;
    if (ok || key == KEY_ENTER) { asks = 0; return yes ? LEAVE_GOES : LEAVE_NOT; }
    if (back || !--left) { asks = 0; return LEAVE_NOT; }
    return LEAVE_WAITS;
#else
    return LEAVE_NOT;
#endif
}

static const char *where(void)
{
#ifdef KOFXI_UNITED
    if (united->alone) return "EXIT GAME";
#endif
    return "MAIN MENU";
}

static void button(float x, const char *s, int chosen)
{
    shape(x, 460, x + 380, 500, 20, chosen ? LIGHT : 0xFF6B6B6Bu, DARK, 3, 0, 960);
    text_mid(x + 190, 480, s, 32, WHITE, 0);
}

void leave_over(int x, int y, int w, int h)
{
    static struct { int x, y, w, h, says; } before, now;
    LAYER *l = &over[OVER_LEAVE];

    /* 1 + the answer: the question. 3: which button asks, under PRESS START in the title */
    now.x = x, now.y = y, now.w = w, now.h = h, now.says = asks ? 1 + yes : leave_here() && (g_scene_number & 0xFF00) == 0x200 ? 3 : 0;
    if (!memcmp(&before, &now, sizeof now)) return;
    before = now;
    if (!now.says) { if (l->dots) over_none(l); return; }
    pen_font(WRITE_ARCHIVO);
    if (now.says == 3) {
#ifdef KOFXI_UNITED
        char s[32];
        snprintf(s, sizeof s, "ESC / %s : %s", !options.confirm ? "A" : "B", where());
        if (pen_part(l, x, y, h, 280, 548, 680, 592)) text_mid(480, 570, s, 19, WHITE, 0xFF000000u);
#endif
        return;
    }
    if (!pen_on(l, x, y, w, h)) return;
    over_box(l, 0, 0, l->w, l->h, 0xB4000000UL);
    text_mid(480, 382, where(), 72, WHITE, 0);
    button(86, "NO", !yes);
    button(494, "YES", yes);
}
