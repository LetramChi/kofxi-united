/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* buttons.c - see buttons.h */
#include <stdio.h>
#include <string.h>
#include "options.h"
#include "shots.h"
#include "window.h"
#include "over.h"
#include "pen.h"
#include "hd.h"
#include "check.h"
#include "keys.h"
#include "net.h"
#include "buttons.h"

static enum { CLOSED, OPEN, DONE, RESTS } is;       /* DONE: the board is told; RESTS: until all is let go, that it is not a choice in the page behind */
static int fresh;
static float mouse_x = -1, mouse_y;                 /* of 960 x 720; -1: it has not moved */
static int at_x, at_y, high;                        /* the game's picture, in the window */
int buttons_test;

const char page_back[] = "BACK TO THE MATCH";
void page_head(const char *s) { text_mid(700, 122, s, 30, WHITE, ORANGE); }
void page_foot(const char *s)
{
    shape(84, 603, 876, 638, 17, EXITS, 0, 0, 0, 960);
    text_mid(480, 620.5f, s, 20, WHITE, 0);
}
int page_mouse(float x, float y, float w, float h) { return mouse_x >= x && mouse_x < x + w && mouse_y >= y && mouse_y < y + h; }
void page_sound(int sound) { (void)sound; }         /* the board's sounds are of the match, that is the same in the two PCs */
void page_keeps(void) { net_keeps_buttons(); }

int buttons_open(void) { return is == OPEN || is == DONE; }
unsigned long buttons_of(unsigned long pad)
{
    if (is == OPEN) return 0;
    if (is == DONE) return 0x8000;
    if (is == RESTS && !(pad | shots_got(0))) is = CLOSED;
    return is == RESTS ? 0 : pad;
}

void buttons_frame(void)
{
    static unsigned long held;
    int asked = buttons_test || (net_plays() && event_checks(net_side())), i, key, r;
    unsigned long pads = 0, now;
    MOUSE m = { 0 };

    if (is == CLOSED && asked) is = OPEN, fresh = 1, held = ~0ul, check_open();
    if (is == DONE && !asked) is = RESTS;
    if (is != OPEN) return;
    if (!asked) { check_shuts(); is = RESTS; return; }      /* there is no more time, or no more match */
    for (i = 0; i < 4; i++) pads |= window_pad(i);
    now = pads & ~held, held = pads;
    window_mouse(&m);
    mouse_x = -1;
    if ((m.moved || m.left) && high) mouse_x = (m.x - at_x) * 720.0f / high, mouse_y = (m.y - at_y) * 720.0f / high;
    key = window_key();
    r = check_frame(key, pads_mean(now), m.left, m.right);
    if (r == 1) is = DONE;
    if (r == 2) fresh = 1;
}

void buttons_over(int gx, int gy, int gw, int gh)
{
    static int seen, left_was, was[4];
    int left = event_checks_left(), place[4] = { gx, gy, gw, gh }, all;
    char s[40];

    at_x = gx, at_y = gy, high = gh;
    if (is != OPEN) {
        if (seen) over_none(&over[OVER_CHECK]), over_none(&over[OVER_CHECK_PANEL]), seen = 0;
        return;
    }
    if (left > 15) left = 0;
    all = !seen || fresh || left != left_was || memcmp(place, was, sizeof was);
    if (!all && !check_moves()) return;
    pen_font(WRITE_ARCHIVO);
    if (all) {
        if (!pen_on(&over[OVER_CHECK], gx, gy, gw, gh)) return;
        shape(0, 0, 960, 720, 0, 0xF0181A20u, 0, 0, 0, 960);
        shape(66, 90, 894, 652, 20, 0xFF6B6B6Bu, CHOSEN, 3, 0, 960);
        check_draw();
        if (left) snprintf(s, sizeof s, "%d SECONDS LEFT", left), text(110, 122, s, 22, WHITE, DARK);
    }
    if (pen_part(&over[OVER_CHECK_PANEL], gx, gy, gh, CHECK_PART)) check_panel();
    seen = 1, fresh = 0, left_was = left;
    memcpy(was, place, sizeof was);
}
