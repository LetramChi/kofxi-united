/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* bar.c - over a replay: where it is, and what each button does (replay.c). At the size of the window, and drawn only when something of it changes. */
#include <stdio.h>
#include <string.h>
#include "over.h"
#include "hd.h"
#include "replay.h"

#define WIDE 560                        /* in the game's dots: 640 x 480 */
#define HIGH 62
#define LEFT 40
#define TOP 356                         /* over the power gauges */
#define PLATE  0xE014161CUL
#define LIGHT  0xFFF4F4F4UL
#define DULL   0xFFA8ACB8UL
#define ORANGE 0xFFFEAF3FUL
#define RAIL   0xFF4A4E5AUL
#define P1     0xFFFF4060UL
#define P2     0xFF3C78FFUL
static LAYER *l;
static float dot;

static void put(int x, int y, float a, unsigned long c)         /* a: how much of that dot */
{
    unsigned long *d = &l->dots[y * l->w + x], r = 0xFF000000UL;
    int i;
    if (*d >> 24 < 255) { if (a > 0.5f) *d = c; return; }
    for (i = 0; i < 24; i += 8) r |= (unsigned long)((*d >> i & 255) + ((float)(c >> i & 255) - (float)(*d >> i & 255)) * a) << i;
    *d = r;
}
/* a box with round corners, its edges smooth; and for a gamepad's direction, a triangle. way: 0 the box, 1 left, 2 right, 3 up, 4 down */
static void piece(float x0, float y0, float x1, float y1, float r, unsigned long c, int way)
{
    int x, y, i;
    x0 *= dot, y0 *= dot, x1 *= dot, y1 *= dot, r *= dot;
    for (y = (int)y0; y < y1 && y < l->h; y++) for (x = (int)x0; x < x1 && x < l->w; x++) {
        int in = 0;
        for (i = 0; i < 16; i++) {
            float px = x + (i % 4 + 0.5f) / 4, py = y + (i / 4 + 0.5f) / 4, dx, dy, u = (px - x0) / (x1 - x0), v = (py - y0) / (y1 - y0);
            if (u < 0 || v < 0 || u > 1 || v > 1) continue;
            if (way) {
                float along = way == 1 ? u : way == 2 ? 1 - u : way == 3 ? v : 1 - v, across = way < 3 ? v : u;
                in += (across < 0.5f ? 0.5f - across : across - 0.5f) * 2 <= along;
                continue;
            }
            dx = px < x0 + r ? x0 + r - px : px > x1 - r ? px - x1 + r : 0;
            dy = py < y0 + r ? y0 + r - py : py > y1 - r ? py - y1 + r : 0;
            in += dx * dx + dy * dy <= r * r;
        }
        if (in) put(x, y, in / 16.0f, c);
    }
}
static float wide(float cap, const char *s) { return hd_write(0, 0, 0, WRITE_ARCHIVO, s, 0, 0, cap * dot, 0, 0, 0) / dot; }
static float word(float x, float middle, float cap, const char *s, unsigned long c)
{
    return hd_write((unsigned *)l->dots, l->w, l->h, WRITE_ARCHIVO, s, x * dot, (middle + cap / 2) * dot, cap * dot, c, 0, 0) / dot;
}

/* a button, and what it does. way: a direction; else its name. Where the next one goes */
static float does(float x, float middle, int way, const char *button, unsigned long c, const char *what)
{
    float w = way ? 16 : wide(7, button) + 10;
    if (w < 16) w = 16;
    piece(x, middle - 8, x + w, middle + 8, way ? 4 : 8, c, 0);
    if (way) piece(x + 4.5f, middle - 4, x + 11.5f, middle + 4, 0, 0xFF14161CUL, way);
    else word(x + (w - wide(7, button)) / 2, middle, 7, button, 0xFF14161CUL);
    x += w + 5;
    word(x, middle, 7, what, LIGHT);
    return x + wide(7, what) + 12;
}

void bar_over(int gx, int gy, int gw, int gh)
{
    static struct { int w, h, x, y; REPLAY_IS is; } before, now;
    const REPLAY_IS *is = &now.is;
    char s[60];
    float x;
    int i;

    l = &over[OVER_REPLAY];
    memset(&now, 0, sizeof now);
    now.w = gw, now.h = gh, now.x = gx, now.y = gy;
    if (!replay_is(&now.is)) { if (l->dots) over_none(l); memset(&before, 0, sizeof before); return; }
    if (l->dots && !memcmp(&before, &now, sizeof now)) return;
    before = now;
    dot = gh / 480.0f;
    l->times = 1;
    l->x = gx + (int)(LEFT * dot), l->y = gy + (int)((is->says == IS_READY ? 200 : TOP) * dot);
    if (!over_size(l, (int)(WIDE * dot), (int)(HIGH * dot))) return;
    if (is->says == IS_READY) piece(WIDE / 2 - 100, 0, WIDE / 2 + 100, HIGH, 10, PLATE, 0); else piece(0, 0, WIDE, HIGH, 10, PLATE, 0);
    for (i = 0; i < l->w * l->h; i++) if (l->dots[i]) l->dots[i] |= 0xFF000000UL;       /* solid while it is drawn, for the edges */
    if (is->says == IS_READY) {
        snprintf(s, sizeof s, "YOU ARE %dP", is->taken);
        word((WIDE - wide(12, s)) / 2, 20, 12, s, is->taken == 1 ? P1 : P2);
        word((WIDE - wide(12, "GET READY")) / 2, 43, 12, "GET READY", LIGHT);
    } else if (is->says == IS_WRONG) {
        word((WIDE - wide(9, "THIS IS NOT THE FIGHT IT WAS")) / 2, 20, 9, "THIS IS NOT THE FIGHT IT WAS", ORANGE);
        does(230, 43, 0, "START", ORANGE, "EXIT");
    } else if (is->taken) {
        snprintf(s, sizeof s, "YOU ARE %dP", is->taken);
        word(16, 20, 9, s, is->taken == 1 ? P1 : P2);
        word(16 + wide(9, s) + 14, 20, 7, "THE OTHER ONE DOES WHAT IT DID", DULL);
        x = does(16, 43, 0, "START", ORANGE, "AGAIN FROM HERE");
        does(x + 8, 43, 0, "HOLD START", ORANGE, "BACK TO THE REPLAY");
    } else {
        float from = 62, to = WIDE - 62, at = is->length ? (float)is->second / is->length : 0;
        snprintf(s, sizeof s, "%d:%02d", is->second / 60, is->second % 60);
        word(16, 16, 8, s, LIGHT);
        snprintf(s, sizeof s, "%d:%02d", is->length / 60, is->length % 60);
        word(WIDE - 16 - wide(8, s), 16, 8, s, DULL);
        piece(from, 13, to, 19, 3, RAIL, 0);
        if (at > 0) piece(from, 13, from + (to - from) * (at > 1 ? 1 : at < 0.02f ? 0.02f : at), 19, 3, ORANGE, 0);
        for (i = 0; i < 6 && is->ko[i]; i++) if (is->length) piece(from + (to - from) * is->ko[i] / is->length - 1.5f, 10, from + (to - from) * is->ko[i] / is->length + 1.5f, 22, 1, LIGHT, 0);
        if (is->says == IS_GOING) {
            snprintf(s, sizeof s, "GOING TO %d:%02d", is->going / 60, is->going % 60);
            word(16, 43, 7, s, LIGHT);
            does(150, 43, 0, "START", ORANGE, "STAY HERE");
        } else {
            x = does(16, 43, 1, 0, ORANGE, "5 SEC");
            x = does(x, 43, 2, 0, ORANGE, "FAST");
            x = does(x, 43, 3, 0, ORANGE, "K.O.");
            x = does(x, 43, 4, 0, ORANGE, "BEGIN");
            if (is->people & 1) x = does(x, 43, 0, "A", P1, "TAKE 1P");
            if (is->people & 2) x = does(x, 43, 0, "B", P2, "TAKE 2P");
            does(x, 43, 0, "START", ORANGE, "EXIT");
        }
    }
    for (i = 0; i < l->w * l->h; i++) if (l->dots[i] == (0xFF000000UL | (PLATE & 0xFFFFFF))) l->dots[i] = PLATE;
}
