/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* meter_draw.c - the frame meter on the picture, the same in the two versions. meter.c is what it says */
#include <stdio.h>
#include <string.h>
#include "meter.h"
#include "options.h"
#include "over.h"

#define WHITE 0xFFFFFFFFUL

/* the frame meter: a row of cells for each one, and over or under it its last move in numbers, with the advantage at the right end, always in the
 * same place. At the end of each run of cells, how many they are, without those in which a hit stops it. A white line over a cell: no blow can
 * touch it in that frame. TOTAL: the first frame that hits is in STARTUP and in ACTIVE, and it is counted once */
static void says_of(char *s, const MOVE *v)
{
    int i, total = v->startup ? v->startup - 1 + v->recovery : v->recovery;

    *s = 0;
    if (!v->there) return;
    if (v->startup) s += sprintf(s, "STARTUP %d", v->startup); else s += sprintf(s, "STARTUP -");
    s += sprintf(s, "   ACTIVE ");
    if (!v->hits) s += sprintf(s, v->thrown ? "SHOT" : "-");
    for (i = 0; i < v->hits; i++) {
        s += sprintf(s, "%d", v->active[i]);
        total += v->active[i] + (i + 1 < v->hits ? v->gap[i] : 0);
        if (i + 1 < v->hits) s += sprintf(s, "(%d)", v->gap[i]);
    }
    if (v->cancelled) s += sprintf(s, "   CANCELLED"); else if (v->startup) s += sprintf(s, "   RECOVERY %d   TOTAL %d", v->recovery, total); else s += sprintf(s, "   RECOVERY %d", v->recovery);
    if (!v->contact) return;
    sprintf(s, v->contact == DOES_GUARD ? "   GUARDED" : v->down ? "   DOWN" : "   HIT");
}

/* Everything goes by the dots of the window, and not by whole times of the game's: it takes the same part of the picture, some 82 %, in
 * any window. All the cells are as wide as each other */
void meter_draw(int gx, int gy, int gw, int gh, int seen)
{
    static const unsigned long look[DOES_KINDS] = { 0xFF2A2D36UL, 0xFF6A7C96UL, 0xFF18B090UL, 0xFFE83838UL, 0xFF3A78E8UL, 0xFFF0C828UL, 0xFFE88020UL };
    static METER before;
    static int bw, bh, bx, by, was;
    LAYER *l = &over[OVER_METER];
    int i, k, n, each = gh * 7 / 480, line = each / 7, cell, tall, row, head, edge, big, wide, high;
    char s[160];

    if (!seen || !options.meter || !(meter.cells + meter.move[0].there + meter.move[1].there)) {
        if (l->dots) over_none(l);
        return;
    }
    if (l->dots && bw == gw && bh == gh && bx == gx && by == gy && was == options.meter && !memcmp(&before, &meter, sizeof meter)) return;
    before = meter;
    bw = gw; bh = gh; bx = gx; by = gy; was = options.meter;
    if (each < 7) each = 7;
    if (line < 1) line = 1;
    cell = each - line;                 /* without what parts it from the next one */
    tall = gh * 10 / 480; if (tall < 10) tall = 10;
    row = tall + line;
    big = cell / 5; if (big > (tall - 1) / 7) big = (tall - 1) / 7;     /* the letters, 5 x 7: they fit in a cell */
    if (big < 1) big = 1;
    head = 7 * big + 5 * line;
    edge = 4 * line;
    wide = CELLS * each + 2 * edge - line;
    high = 2 * head + 2 * row - line;
    l->times = 1;
    if (!over_size(l, wide, high)) return;
    l->x = gx + (gw - wide) / 2;
    l->y = gy + (options.meter == 1 ? gh * 427 / 480 - high : gh * 104 / 480);
    over_box(l, 0, 0, wide, high, 0xA60E0F13UL);
    for (i = 0; i < 2; i++) {
        int y = head + i * row, words = i ? y + tall + (head - 7 * big) / 2 : (head - 7 * big) / 2;

        says_of(s, &meter.move[i]);
        over_write(l, edge, words, big, i ? "2P" : "1P", i ? 0xFF70A0FFUL : 0xFFFF6078UL);
        k = (wide - 2 * edge) / (6 * big) - 4 - 5;          /* the letters there are, without 1P and the advantage */
        if (k < (int)strlen(s)) s[k] = 0;
        over_write(l, edge + 24 * big, words, big, s, WHITE);
        if (meter.move[i].there && meter.move[i].contact && meter.move[i].known) {
            n = meter.move[i].advantage;
            k = sprintf(s, n ? "%+d" : "0", n);
            over_write(l, wide - edge - (6 * k - 1) * big, words, big, s, n > 0 ? 0xFF40D0FFUL : n < 0 ? 0xFFFF5048UL : WHITE);
        }
        for (k = 0; k < CELLS; k++) {
            int c = k < meter.cells ? meter.cell[i][k] : 0;
            unsigned long color = look[c & DOES];

            if (c & CELL_STOP) color = 0xFF000000UL | (color >> 1 & 0x7F7F7F);
            over_box(l, edge + k * each, y, cell, tall, k < meter.cells ? (color & 0xFFFFFF) | 0xE6000000UL : 0x462A2D36UL);
            if (c & CELL_SAFE) over_box(l, edge + k * each, y, cell, line + (line + 1) / 2, WHITE);
            if (c & CELL_SHOT) over_box(l, edge + k * each, y + tall - 2 * line, cell, 2 * line, look[DOES_ACTIVE]);
        }
        for (k = n = 0; k < meter.cells; k++) {
            int c = meter.cell[i][k] & DOES, end = k + 1 == meter.cells || (meter.cell[i][k + 1] & DOES) != c, d;

            if (!(meter.cell[i][k] & CELL_STOP)) n++;
            if (!end) continue;
            d = sprintf(s, "%d", n);
            if (c && n >= d) while (d--) {
                char one[2] = { s[d], 0 };
                over_write(l, edge + (k - ((int)strlen(s) - 1 - d)) * each + (cell - 5 * big + 1) / 2, y + (tall - 7 * big) / 2, big, one, c == DOES_HIT ? 0xFF101010UL : WHITE);
            }
            n = 0;
        }
    }
}
