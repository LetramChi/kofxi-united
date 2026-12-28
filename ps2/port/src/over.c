/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* over.c - see over.h; as the arcade port's. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "game.h"
#include "dummy.h"
#include "window.h"
#include "options.h"
#include "training.h"
#include "meter.h"
#include "over.h"
#include "curtain.h"
#include "signs.h"
#include "netplay.h"
#include "practice.h"
#include "skills.h"

LAYER over[OVERS];
unsigned long inputs_now[2];            /* what each one presses, as the board has it, START (0x8000) too */

static const unsigned char font[64][7] = {       /* 5 x 7, from ' ' to '_' */
    {0,0,0,0,0,0,0}, {4,4,4,4,4,0,4}, {10,10,0,0,0,0,0}, {10,10,31,10,31,10,10},
    {4,15,20,14,5,30,4}, {25,25,2,4,8,19,19}, {12,18,20,8,21,18,13}, {4,4,8,0,0,0,0},
    {2,4,8,8,8,4,2}, {8,4,2,2,2,4,8}, {0,21,14,31,14,21,0}, {0,4,4,31,4,4,0},
    {0,0,0,0,12,4,8}, {0,0,0,31,0,0,0}, {0,0,0,0,0,12,12}, {1,1,2,4,8,16,16},
    {14,17,19,21,25,17,14}, {4,12,4,4,4,4,14}, {14,17,1,6,8,16,31}, {30,1,1,14,1,1,30},
    {2,6,10,18,31,2,2}, {31,16,30,1,1,17,14}, {14,16,16,30,17,17,14}, {31,1,2,4,8,8,8},
    {14,17,17,14,17,17,14}, {14,17,17,15,1,1,14}, {0,4,4,0,4,4,0}, {0,12,12,0,12,4,8},
    {2,4,8,16,8,4,2}, {0,0,31,0,31,0,0}, {8,4,2,1,2,4,8}, {14,17,1,6,4,0,4},
    {14,17,23,21,23,16,14}, {14,17,17,31,17,17,17}, {30,17,17,30,17,17,30}, {15,16,16,16,16,16,15},
    {30,17,17,17,17,17,30}, {31,16,16,30,16,16,31}, {31,16,16,30,16,16,16}, {15,16,16,19,17,17,15},
    {17,17,17,31,17,17,17}, {14,4,4,4,4,4,14}, {7,2,2,2,2,18,12}, {17,18,20,24,20,18,17},
    {16,16,16,16,16,16,31}, {17,27,21,21,17,17,17}, {17,25,21,21,19,17,17}, {14,17,17,17,17,17,14},
    {30,17,17,30,16,16,16}, {14,17,17,17,21,18,13}, {30,17,17,30,20,18,17}, {15,16,16,14,1,1,30},
    {31,4,4,4,4,4,4}, {17,17,17,17,17,17,14}, {17,17,17,17,17,10,4}, {17,17,17,21,21,27,17},
    {17,17,10,4,10,17,17}, {17,17,10,4,4,4,4}, {31,1,2,4,8,16,31}, {14,8,8,8,8,8,14},
    {16,16,8,4,2,1,1}, {14,2,2,2,2,2,14}, {4,10,17,0,0,0,0}, {0,0,0,0,0,0,31},
};

/* ---- the game's side: the teams ---- */
typedef struct {
    char unk0[4];
    unsigned char character;
    char unk5[3];
    u16 life;                /* over 0x7FFF: beaten */
    char unk10[6];
    unsigned char place;                /* when it fights; bit 7 is not part of it */
    char unk17[15];
} MEMBER;
typedef struct {
    unsigned char b0, leader, b2, current;
    char unk4[6];
    unsigned char plays;                /* 1 a person, 2 the computer */
    char unk11[0x14C - 11];
    MEMBER team[3];
    char unk428[156];
} SIDE;
_Static_assert(sizeof(SIDE) == 0x248 && sizeof(MEMBER) == 32, "a side");
#define TEAM(side) ((const SIDE *)SIDE_AT(side))
#define LOST (*(volatile u8 *)0x9BDB00)       /* who has lost, a bit each */

static const char *const names[] = {
    "ASH", "OSWALD", "SHEN WOO", "ELISABETH", "DUO LON", "BENIMARU", "TERRY", "KIM", "DUCK KING", "RYO", "YURI", "KING",
    "B. JENET", "GATO", "TIZOC", "RALF", "CLARK", "WHIP", "ATHENA", "KENSOU", "MOMOKO", "VANESSA", "MARY", "RAMON", "MALIN",
    "KASUMI", "EIJI", "K'", "KULA", "MAXIMA", "KYO", "IORI", "SHINGO", "GAI", "HAYATE", "ADELHEID", "SILBER", "JAZU", "SHION", "MAGAKI",
    "MAI", "ROBERT", "MR. BIG", "GEESE", "HOTARU", "TUNG", "EX KYO"
};
#define NAMES ((int)(sizeof names / sizeof names[0]))
const char *over_name(int c) { c -= c > 40; return c >= 0 && c < NAMES ? names[c] : "?"; }

typedef struct { signed char who, beaten, leads, here; } LINE;
static struct { LINE team[2][3]; int plays[2]; } seen;          /* of the last fight, in the order they fight */

/* ---- what each one presses ---- */
#define ROWS 64
typedef struct { unsigned long bits; int frames; } PRESS;
static PRESS press[2][ROWS];            /* the newest one first */
static int presses[2], pressed;         /* pressed: counts the changes */

void over_restart(void)
{
    memset(&seen, 0, sizeof seen);
    memset(seen.team, -1, sizeof seen.team);
    presses[0] = presses[1] = 0;
    pressed++;
}

void over_tick(void)
{
    static int was, started;
    static char alive[2][3];            /* in this fight: until it begins, the last one's life is there */
    int fight = g_scene_number == 0x303, i, k;

    if (!started) { started = 1; over_restart(); }
    if (fight && !was) memset(alive, 0, sizeof alive);
    if (fight && !was) { presses[0] = presses[1] = 0; pressed++; }
    if (was && !fight)                          /* who has lost, and the computer, have no team until the next fight */
        for (i = 0; i < 2; i++) if (LOST >> i & 1 || TEAM(i)->plays != 1) memset(seen.team[i], -1, sizeof seen.team[i]);
    was = fight;
    for (i = 0; i < 2; i++) {
        unsigned long now = inputs_now[i];
        const SIDE *s = TEAM(i);

        if ((presses[i] || now) && (!presses[i] || press[i][0].bits != now)) {
            memmove(&press[i][1], &press[i][0], sizeof press[i] - sizeof press[i][0]);
            press[i][0].bits = now;
            press[i][0].frames = 0;
            if (presses[i] < ROWS) presses[i]++;
        }
        if (presses[i] && press[i][0].frames < 999) { press[i][0].frames++; pressed++; }
        if (!fight) continue;
        seen.plays[i] = s->plays;
        for (k = 0; k < 3; k++) {
            int at = s->team[k].place & 0x7F;
            LINE *l;
            if (at > 2) at = k;
            l = &seen.team[i][at];
            l->who = s->team[k].character < 40 ? s->team[k].character : s->team[k].character < 48 ? s->team[k].character - 1 : -1;
            if (s->team[k].life <= 0x7FFF) alive[i][k] = 1;
            l->beaten = alive[i][k] && s->team[k].life > 0x7FFF;
            l->leads = s->leader == k;
            l->here = s->current == k && !l->beaten;
        }
    }
}

/* dark stripes, and a line of light along the game */
static void built_in(int x, int w, int sw, int sh)
{
    int i, j, unit = sh < 720 ? 1 : sh / 720, band = 9 * unit;

    for (j = 0; j < sh; j++)
        for (i = 0; i < sw; i++) {
            int far = i < x ? x - 1 - i : i - x - w, light, r, g, b;
            if (far < 0) { over[OVER_ART].dots[j * sw + i] = 0xFF000000UL; continue; }
            light = 16 + 14 * (x - far) / (x + 1);
            if ((i + j) % band < band / 3) light = light * 3 / 4;
            r = light * 9 / 10; g = light * 9 / 10; b = light * 5 / 4;
            if (far < 2 * unit) { r = 0xF0; g = 0x80; b = 0x18; }
            else if (far < 14 * unit) {
                int k = 14 * unit - far;
                r += 90 * k * k / (196 * unit * unit);
                g += 44 * k * k / (196 * unit * unit);
            }
            over[OVER_ART].dots[j * sw + i] = 0xFF000000UL | (unsigned long)r << 16 | (unsigned long)g << 8 | (unsigned long)b;
        }
}

static void art(int x, int w, int sw, int sh)
{
    static int before = -1;
    int i, now = options.wide && x > 0 && options.art != ART_NONE ? options.art : -2;

    if (now == before && (now == -2 || (over[OVER_ART].dots && over[OVER_ART].w == sw && over[OVER_ART].h == sh))) return;
    before = now;
    if (now == -2 || !over_size(&over[OVER_ART], sw, sh)) {
        over_none(&over[OVER_ART]);
        return;
    }
    over[OVER_ART].times = 1;
    if (now == ART_PNG && window_png(over[OVER_ART].dots, sw, sh)) {
        for (i = 0; i < sw * sh; i++) {         /* darker, for the letters */
            unsigned long c = over[OVER_ART].dots[i];
            over[OVER_ART].dots[i] = 0xFF000000UL | ((c >> 1 & 0x7F7F7F) + (c >> 2 & 0x3F3F3F));
        }
        return;
    }
    built_in(x, w, sw, sh);
}

void over_place(int sw, int sh, int *x, int *y, int *w, int *h)
{
    *w = sw; *h = sh;
    if (sw * 3 > sh * 4) *w = sh * 4 / 3; else *h = sw * 3 / 4;
    *x = (sw - *w) / 2;
    *y = (sh - *h) / 2;
}

int over_size(LAYER *l, int w, int h)
{
    if (!l->dots || l->w != w || l->h != h) {
        free(l->dots);
        l->w = w; l->h = h;
        l->dots = malloc((size_t)w * h * 4);
    }
    if (l->dots) memset(l->dots, 0, (size_t)w * h * 4);
    l->fresh = 1;
    return l->dots != 0;
}

void over_none(LAYER *l)
{
    free(l->dots);
    l->dots = 0;
    l->fresh = 1;
}

void over_box(LAYER *l, int x, int y, int w, int h, unsigned long c)
{
    int i, j;

    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > l->w) w = l->w - x;
    if (y + h > l->h) h = l->h - y;
    for (j = 0; j < h; j++) for (i = 0; i < w; i++) l->dots[(y + j) * l->w + x + i] = c;
}

void over_write(LAYER *l, int x, int y, int k, const char *s, unsigned long c)
{
    int i, j;

    for (; *s; s++, x += 6 * k) {
        int ch = *s >= 'a' && *s <= 'z' ? *s - 32 : *s;
        if (ch == '|') over_box(l, x + 2 * k, y, k, 7 * k, c);
        if (ch <= ' ' || ch > '_') continue;
        for (j = 0; j < 7; j++) for (i = 0; i < 5; i++) if (font[ch - ' '][j] >> (4 - i) & 1) over_box(l, x + i * k, y + j * k, k, k, c);
    }
}


/* the hitboxes, in the colours players know from other viewers: over the finished picture, so that no filter
 * touches them, and also while the game is paused */
static void blend(LAYER *l, int x, int y, int w, int h, unsigned long c)
{
    unsigned a = c >> 24;
    int i, j, k;

    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > l->w) w = l->w - x;
    if (y + h > l->h) h = l->h - y;
    for (j = 0; j < h; j++) for (i = 0; i < w; i++) {
        unsigned long *d = &l->dots[(y + j) * l->w + x + i], was = *d, to;
        unsigned under = (was >> 24) * (255 - a) / 255, all = a + under;
        if (!under) { *d = c; continue; }
        to = (unsigned long)all << 24;
        for (k = 0; k < 24; k += 8) to |= ((c >> k & 255) * a + (was >> k & 255) * under) / all << k;
        *d = to;
    }
}

/* the CRT filter curves the picture (port/shaders/show.src): where a dot of the game (640 x 480) is then in the
 * layer. A box stays straight, each side where its middle goes */
static void bent(const LAYER *l, int crt, float x, float y, int *to_x, int *to_y)
{
    float qx = x / 640 - 0.5f, qy = y / 480 - 0.5f, px = qx, py = qy;
    int i;

    for (i = 0; crt && i < 4; i++) {
        float k = (1 + 0.045f * 0.5f) / (1 + 0.045f * 2 * (px * px + py * py));
        px = qx * k; py = qy * k;
    }
    if (to_x) *to_x = (int)((px + 0.5f) * l->w + 64) - 64;
    if (to_y) *to_y = (int)((py + 0.5f) * l->h + 64) - 64;
}

static void hitboxes(int gx, int gy, int gw, int gh)
{
    static const struct { unsigned long line, inside; } look[BOX_KINDS] = {
        { 0xFF00C800UL, 0 }, { 0xFF4488FFUL, 0x404488FFUL }, { 0xFFCCAA00UL, 0x28CCAA00UL }, { 0xFFFF00FFUL, 0x48FF00FFUL }, { 0xFFFF4444UL, 0x50FF4444UL } };
    static SHOWN before;
    static int bw, bh, was;
    LAYER *l = &over[OVER_BOXES];
    int k = gh < 480 ? 1 : gh / 480, i, kind, crt = 0;

    if (!options.boxes || !(shown.boxes + shown.crosses)) {
        if (l->dots) over_none(l);
        return;
    }
    l->x = gx; l->y = gy;
    if (l->dots && bw == gw && bh == gh && was == crt && !memcmp(&before, &shown, sizeof shown)) return;
    before = shown;
    bw = gw; bh = gh; was = crt;
    l->times = k;
    if (!over_size(l, gw / k, gh / k)) return;
    for (kind = 0; kind < BOX_KINDS; kind++)            /* what hits, on top */
        for (i = 0; i < shown.boxes; i++) {
            const AREA *a = &shown.box[i];
            float mx = (a->x0 + a->x1) / 2.0f, my = (a->y0 + a->y1) / 2.0f;
            int x, y, w, h;
            if (a->kind != kind) continue;
            bent(l, crt, a->x0, my, &x, 0); bent(l, crt, a->x1, my, &w, 0); w -= x;
            bent(l, crt, mx, a->y0, 0, &y); bent(l, crt, mx, a->y1, 0, &h); h -= y;
            if (w < 1 || h < 1) continue;
            if (look[kind].inside) blend(l, x, y, w, h, look[kind].inside);
            over_box(l, x, y, w, 1, look[kind].line);
            over_box(l, x, y + h - 1, w, 1, look[kind].line);
            over_box(l, x, y, 1, h, look[kind].line);
            over_box(l, x + w - 1, y, 1, h, look[kind].line);
        }
    for (i = 0; i < shown.crosses; i++) {
        int x, y;
        bent(l, crt, shown.cross[i][0], shown.cross[i][1], &x, &y);
        over_box(l, x - 5, y, 11, 1, C_WHITE);
        over_box(l, x, y - 5, 1, 11, C_WHITE);
    }
}

/* the frame meter: a row of cells for each one, and over or under it its last move in numbers. At the end of each
 * run of cells, how many they are, without those in which a hit stops it */
static void move_says(char *s, const MOVE *v)
{
    int i;

    *s = 0;
    if (!v->there) return;
    if (v->startup) s += sprintf(s, "STARTUP %d", v->startup); else s += sprintf(s, "STARTUP -");
    s += sprintf(s, "   ACTIVE ");
    if (!v->hits) s += sprintf(s, v->thrown ? "SHOT" : "-");
    for (i = 0; i < v->hits; i++) {
        s += sprintf(s, "%d", v->active[i]);
        if (i + 1 < v->hits) s += sprintf(s, "(%d)", v->gap[i]);
    }
    if (v->cancelled) s += sprintf(s, "   CANCELLED"); else s += sprintf(s, "   RECOVERY %d", v->recovery);
    if (!v->contact) return;
    s += sprintf(s, v->contact == DOES_GUARD ? "   GUARDED" : v->down ? "   DOWN" : "   HIT");
    if (v->known) sprintf(s, " %+d", v->advantage);
}

static void frame_meter(int gx, int gy, int gw, int gh)
{
    static const unsigned long look[DOES_KINDS] = { 0xFF2A2D36UL, 0xFF6A7C96UL, 0xFF18B090UL, 0xFFE83838UL, 0xFF3A78E8UL, 0xFFF0C828UL, 0xFFE88020UL };
    enum { WIDE = CELLS * 7 + 7, HIGH = 45, ROW1 = 12, ROW2 = 23 };
    static METER before;
    static int bw, bh, bx, was;
    LAYER *l = &over[OVER_METER];
    int i, k, n;
    char s[160];

    if (!options.meter || !(meter.cells + meter.move[0].there + meter.move[1].there)) {
        if (l->dots) over_none(l);
        return;
    }
    if (l->dots && bw == gw && bh == gh && bx == gx && was == options.meter && !memcmp(&before, &meter, sizeof meter)) return;
    before = meter;
    bw = gw; bh = gh; bx = gx; was = options.meter;
    l->times = gh < 960 ? 1 : gh / 480;
    if (!over_size(l, WIDE, HIGH)) return;
    l->x = gx + (gw - WIDE * l->times) / 2;
    l->y = gy + (options.meter == 1 ? gh * 427 / 480 - HIGH * l->times : gh * 104 / 480);
    over_box(l, 0, 0, WIDE, HIGH, 0xA60E0F13UL);
    for (i = 0; i < 2; i++) {
        int y = i ? ROW2 : ROW1;

        move_says(s, &meter.move[i]);
        over_write(l, 4, i ? ROW2 + 13 : 2, 1, i ? "2P" : "1P", i ? 0xFF70A0FFUL : 0xFFFF6078UL);
        over_write(l, 28, i ? ROW2 + 13 : 2, 1, s, C_WHITE);
        for (k = 0; k < CELLS; k++) {
            int c = k < meter.cells ? meter.cell[i][k] : 0;
            unsigned long color = look[c & DOES];

            if (c & CELL_STOP) color = 0xFF000000UL | (color >> 1 & 0x7F7F7F);
            over_box(l, 4 + k * 7, y, 6, 10, k < meter.cells ? (color & 0xFFFFFF) | 0xE6000000UL : 0x462A2D36UL);
            if (c & CELL_SHOT) over_box(l, 4 + k * 7, y + 8, 6, 2, look[DOES_ACTIVE]);
        }
        for (k = n = 0; k < meter.cells; k++) {
            int c = meter.cell[i][k] & DOES, end = k + 1 == meter.cells || (meter.cell[i][k + 1] & DOES) != c, d;

            if (!(meter.cell[i][k] & CELL_STOP)) n++;
            if (!end) continue;
            d = sprintf(s, "%d", n);
            if (c && n >= d) while (d--) {
                char one[2] = { s[d], 0 };
                over_write(l, 4 + (k - ((int)strlen(s) - 1 - d)) * 7 + 1, y + 2, 1, one, c == DOES_HIT ? 0xFF101010UL : C_WHITE);
            }
            n = 0;
        }
    }
}

static LAYER *const info = &over[OVER_INFO];
#define dot(x, y, c) over_box(info, x, y, 1, 1, c)
#define box(x, y, w, h, c) over_box(info, x, y, w, h, c)
#define write(x, y, k, s, c) over_write(info, x, y, k, s, c)

#define DARK   0xFF7A2830UL
#define P1     0xFFFF4060UL
#define P2     0xFF5088FFUL

/* the lever: two arrows, up and up and to the right, turned as it takes */
static void arrow(int x, int y, int dx, int dy, unsigned long c)
{
    static const unsigned char up[7] = { 0x08, 0x1C, 0x3E, 0x7F, 0x1C, 0x1C, 0x1C }, corner[7] = { 0x1F, 0x0F, 0x0F, 0x1F, 0x39, 0x70, 0x20 };
    int i, j;

    if (!dx && !dy) { box(x + 2, y + 2, 3, 3, c); return; }
    for (j = 0; j < 7; j++) for (i = 0; i < 7; i++) {
        if (!((dx && dy ? corner : up)[j] >> (6 - i) & 1)) continue;
        if (dx && dy) dot(x + (dx > 0 ? i : 6 - i), y + (dy > 0 ? j : 6 - j), c);
        else if (dy) dot(x + i, y + (dy > 0 ? j : 6 - j), c);
        else dot(x + (dx > 0 ? 6 - j : j), y + i, c);
    }
}

/* on: over the game, because it has no sides; only what is pressed, without a background */
static void side(int i, int x, int w, int on)
{
    static const struct { unsigned long bit; char name[2]; unsigned long c; } buttons[5] = {
        { 0x10, "A", 0xFFFF5050UL }, { 0x80, "B", 0xFFFFD030UL }, { 0x20, "C", 0xFF50D860UL }, { 0x100, "D", 0xFF58A0FFUL }, { 0x40, "E", 0xFFE8E8E8UL } };
    int y = 8, k, n;
    char s[16];

    if (on) { y = 64; w = 70; }
    else if (!options.labels && !options.teams && !options.inputs) return;
    else box(x + 2, 3, w - 4, info->h - 6, 0x90000000UL);
    x += 5; w -= 10;
    if (options.labels && !on) {
        write(x, y, 2, i ? "2P" : "1P", i ? P2 : P1);
        if (seen.plays[i] == 2) write(x + 28, y + 7, 1, "CPU", C_GREY);
        y += 22;
    }
    if (options.teams && !on) {
        write(x, y, 1, "TEAM", C_ORANGE);
        y += 12;
        for (k = 0; k < 3; k++, y += 11) {
            const LINE *l = &seen.team[i][k];
            if (l->who < 0) { write(x + 7, y, 1, "---", C_GREY); continue; }
            if (l->here) write(x, y, 1, ">", C_GOLD);
            write(x + 7, y, 1, names[(int)l->who], l->beaten ? DARK : l->leads ? C_GREEN : l->here ? C_WHITE : C_GREY);
            if (l->leads && w > 7 + 6 * 9 + 6) write(x + w - 5, y, 1, "L", l->beaten ? DARK : C_GREEN);
        }
        y += 8;
    }
    if (!options.inputs) return;
    if (!on) {
        write(x, y, 1, "INPUTS", C_ORANGE);
        y += 12;
    }
    for (n = 0; n < presses[i] && n < (on ? 14 : ROWS) && y < info->h - 24; n++, y += 10) {
        const PRESS *p = &press[i][n];
        int dx = !!(p->bits & 8) - !!(p->bits & 4), dy = !!(p->bits & 1) - !!(p->bits & 2), at = x + 17, room;

        if (on) box(x - 3, y - 2, w + 6, 11, 0xA0000000UL);
        s[0] = '5' + dx + 3 * dy; s[1] = 0;
        write(x, y, 1, s, dx || dy ? C_WHITE : C_GREY);
        arrow(x + 7, y, dx, dy, dx || dy ? C_WHITE : C_GREY);
        for (k = 0; k < 5; k++) if (p->bits & buttons[k].bit) {
            box(at, y - 1, 7, 9, buttons[k].c);
            write(at + 1, y, 1, buttons[k].name, 0xFF101010UL);
            at += 8;
        }
        if (p->bits & 0x8000) { write(at, y, 1, "ST", C_ORANGE); at += 13; }
        room = sprintf(s, "%d", p->frames) * 6 - 1;
        if (at <= x + w - room) write(x + w - room, y, 1, s, C_GREY);
    }
}

/* what a combo takes, under the game's HIT COMBO, or its COUNTER!, and with the game's own letters: 34 DAMAGE, 38 STUN.
 * No other message of the game gets there */
static void combo_signs(int i, int gx, int gy, int gw, int gh)
{
    static struct { int damage, stun, gw, gh, ready; } before[2], now;
    LAYER *l = &over[OVER_COMBO1 + i];
    const COMBO *c = &combo[i];
    float dot = gh / 480.0f;
    static const char *const word[2] = { "DAMAGE", "STUN" };
    static const float size[2] = { 13, 13 };            /* dots high */
    int k, n, w[2], numbers, words, edge = (int)(2 * dot) + 3, x;
    char s[2][16];

    if (options.combo) signs_prepare(size[0] * dot, size[1] * dot);
    if (!options.combo || !c->left || c->hidden || (options.combo == 1 && c->times < 2)) {
        if (before[i].gw) over_none(l);
        before[i].gw = 0;
        return;
    }
    now.damage = c->damage; now.stun = c->stun; now.gw = gw; now.gh = gh; now.ready = signs_ready();
    sprintf(s[0], "%d", c->damage);
    sprintf(s[1], "%d", c->stun);
    if (memcmp(&before[i], &now, sizeof now)) {
        before[i] = now;
        l->times = 1;
        if (now.ready) {
            for (numbers = words = k = 0; k < 2; k++) {
                w[k] = signs_write(0, 0, 0, size[k] * dot, s[k], 0);
                n = signs_write(0, 0, 0, size[k] * dot, "00", 0);       /* the words do not move from 9 to 10 */
                if (n > numbers) numbers = n;
                if (w[k] > numbers) numbers = w[k];
                n = signs_write(0, 0, 0, size[k] * dot, word[k], 0);
                if (n > words) words = n;
            }
            x = edge + numbers + (int)(size[0] * 0.33f * dot);
            if (!over_size(l, x + words + edge, (int)((size[0] + 5 + size[1]) * dot) + 2 * edge)) return;
            for (k = 0; k < 2; k++) {
                int y = edge + (k ? (int)((size[0] + 5) * dot) : 0);
                unsigned long colour = k ? 0xFFFF0078UL : 0xFF184EC8UL;
                signs_write(l, x, y, size[k] * dot, word[k], colour);
                signs_write(l, edge + numbers - w[k], y, size[k] * dot, s[k], colour);
            }
        } else {                        /* the game has not shown its letters yet */
            int t = gh < 960 ? 1 : gh / 480;
            strcat(s[0], " DAMAGE"); strcat(s[1], " STUN");
            if (!over_size(l, 62 * t, 20 * t)) return;
            over_box(l, 0, 0, l->w, l->h, 0xB0000000UL);
            over_write(l, 2 * t, 2 * t, t, s[0], C_WHITE);
            over_write(l, 2 * t, 11 * t, t, s[1], C_GOLD);
        }
    }
    x = gw * 14 / 640 - edge;
    l->x = i ? gx + gw - x - l->w : gx + x;
    l->y = gy + (int)((c->lower ? 275 : 246) * dot) - edge;
}

void over_frame(int sw, int sh, int fps)
{
    static struct { int sw, sh, fps, pressed, labels, teams, inputs, wide; } before, now;
    static __typeof__(seen) team;
    int x, y, w, h, sides, k, column;
    char s[16];

    over_place(sw, sh, &x, &y, &w, &h);
    art(x, w, sw, sh);
    hitboxes(x, y, w, h);
    frame_meter(x, y, w, h);
    combo_signs(0, x, y, w, h);
    combo_signs(1, x, y, w, h);
    netplay_over(x, y, w, h);
    practice_over(x, y, w, h);
    skills_over(x, y, w, h);
    curtain_over(sw, sh);
    sides = options.wide && x >= 60;
    now.sw = sw; now.sh = sh; now.fps = fps; now.pressed = options.inputs ? pressed : 0;
    now.labels = options.labels; now.teams = options.teams; now.inputs = options.inputs; now.wide = options.wide;
    if (before.sw && !memcmp(&before, &now, sizeof now) && !memcmp(&team, &seen, sizeof seen)) return;
    before = now;
    team = seen;
    if (!sides && options.inputs < 2 && fps < 0) { over_none(info); return; }
    /* a window wider than 16:9 does not make the letters bigger: they are as at 16:9, in columns beside the game */
    column = sh * 2 / 9 < x - 4 ? sh * 2 / 9 : x;
    k = sides ? (column + 38) / 80 : sh / 360;
    if (k < 1) k = 1;
    info->times = k;
    if (!over_size(info, (sw + k - 1) / k, (sh + k - 1) / k)) return;
    if (sides) {
        int right = (x + w + k - 1) / k, wide = column / k;
        side(0, x / k - wide, wide, 0);
        side(1, right, column < x ? wide : info->w - right, 0);
    } else if (options.inputs == 2) {
        side(0, x / k, 0, 1);
        side(1, (x + w) / k - 70, 0, 1);
    }
    if (fps >= 0) {
        int n = sprintf(s, "%d FPS", fps) * 6 + 5;
        if (sides) write(5, info->h - 14, 1, s, C_GREY);
        else {
            box(0, 0, n, 13, 0xC0000000UL);
            write(3, 3, 1, s, C_WHITE);
        }
    }
}
