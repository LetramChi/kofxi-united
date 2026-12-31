/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* leave.c - see leave.h, and the arcade version's. There the game reads only START, so the button that goes back is free. In the main menu it is mainmenu.c's */
#include <stdio.h>
#include <string.h>
#include "port.h"
#include "game.h"
#include "options.h"
#include "window.h"
#include "menu.h"
#include "netplay.h"
#include "over.h"
#include "hd.h"
#include "keys.h"
#include "pen.h"
#include "leave.h"

#define QUIET 60                        /* frames since these screens came: who was still pressing for the game does not ask */
#define ALONE 600                       /* calls without an answer: it is no */
static int quiet, asks, yes, left;

static int nobody(void)
{
    int scene = *(volatile u16 *)0x9BDAB0;
    return scene >= 0x100 && scene < 0x202 && !netplay_on();
}
int leave_here(void) { return nobody() && quiet >= QUIET; }
int leave_asks(void) { return asks; }
void leave_no(void) { asks = 0; }

int leave_frame(int key, unsigned long fresh)
{
    int circle = !options.confirm, ok, back;

    key = key_means(key, circle);
    ok = fresh & (circle ? PAD_B : PAD_A) || key == KEY_ENTER, back = fresh & (circle ? PAD_A : PAD_B) || key == KEY_ESC;
    if (!nobody()) { quiet = asks = 0; return 0; }
    if (!asks) {
        if (quiet < QUIET) { quiet++; return 0; }
        if (!back || fresh & PAD_START) return 0;
        yes = 0, left = ALONE;
        return asks = 1;
    }
    if (key == KEY_LEFT || fresh & PAD_LEFT) yes = 0, left = ALONE;
    if (key == KEY_RIGHT || fresh & PAD_RIGHT) yes = 1, left = ALONE;
    if (ok && yes) window_quit();
    if (ok || back || fresh & PAD_START || !--left) asks = 0;
    return 1;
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
    now.x = x, now.y = y, now.w = w, now.h = h, now.says = asks ? 1 + yes : leave_here() && *(volatile u16 *)0x9BDAB0 >= 0x200 ? 3 : 0;
    if (!memcmp(&before, &now, sizeof now)) return;
    before = now;
    if (!now.says) { if (l->dots) over_none(l); return; }
    pen_font(WRITE_ARCHIVO);
    if (now.says == 3) {
        char s[32];
        snprintf(s, sizeof s, "ESC / %s : EXIT GAME", !options.confirm ? "A" : "B");
        if (pen_part(l, x, y, h, 280, 548, 680, 592)) text_mid(480, 570, s, 19, WHITE, 0xFF000000u);
        return;
    }
    if (!pen_on(l, x, y, w, h)) return;
    over_box(l, 0, 0, l->w, l->h, 0xB4000000UL);
    text_mid(480, 382, "EXIT GAME", 72, WHITE, 0);
    button(86, "NO", !yes);
    button(494, "YES", yes);
}
