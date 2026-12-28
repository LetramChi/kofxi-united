/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* winner.c - the place of the seven's portraits in the winner's screen.
 *
 * The movie has three clips for each of the cartridge's 40, with the place of the middle of the picture. It is always the one that
 * makes the drawing end at the same height: 460 the large one, under the screen's edge, and 375 the other two, behind the line.
 * The seven have no clips: the PS2 shows them all with Ash's, and those whose drawing is shorter than his stay in the air (Tung
 * by 22). Here they end where the 40 do. From side to side they are where the PS2 has them, for both versions. */
#include "winner.h"

/* where each drawing ends, right and down */
static const short ends[3][7][2] = {
    { { 378, 446 }, { 338, 463 }, { 366, 478 }, { 453, 478 }, { 322, 431 }, { 263, 418 }, { 281, 456 } },
    { { 220, 259 }, { 196, 269 }, { 212, 278 }, { 271, 256 }, { 194, 259 }, { 157, 250 }, { 169, 273 } },
    { { 146, 171 }, { 130, 177 }, { 140, 184 }, { 179, 189 }, { 128, 171 }, { 103, 165 }, { 111, 181 } },
};

/* the cartridge's sizes are what is drawn, up to the next 64 */
static int up(int n) { return (n + 63) & ~63; }
int winner_wide(int which, int ch) { return up(ends[which][ch - 41][0]); }
int winner_high(int which, int ch) { return up(ends[which][ch - 41][1]); }

void winner_place(void *movie, int which, int clip, int ch, int wide, int high)
{
    static const struct { short first, x, ash, ground; } at[3] = { { 9, 870, 384, 460 }, { 49, 779, 256, 375 }, { 89, 464, 192, 375 } };
    const unsigned *list = movie;       /* how many clips, and where each begins */
    short *w;
    int k;

    if (ch < 41 || ch > 47 || (unsigned)(at[which].first + clip) >= list[0]) return;
    w = (short *)((char *)movie + (list[1 + at[which].first + clip] & 0xFFFFFF));
    for (k = 0; k < 40 && w[k] != -24570; k++) {}       /* the order that says the place */
    if (k == 40) return;
    w[k + 1] = at[which].x - at[which].ash / 2 + wide / 2;
    w[k + 2] = at[which].ground - ends[which][ch - 41][1] + high / 2;
}
