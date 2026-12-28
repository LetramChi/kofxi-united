/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* card.c - what gs.c gives the graphics card, whichever draws: card_gl.c (OpenGL) or card_sdl.c (Vulkan and Direct3D 12). Triangles wait
 * here, together while they are drawn alike. */
#include <stdlib.h>
#include <string.h>
#include "port.h"

u32 card_count[3];
static const CARD *card_now;
static CARD_BATCH *batches;
static CARD_DOT *dots;
static int batches_n, batches_most, dots_n, dots_most, times;
static u32 aim_fbp[CARD_AIMS] = { ~0u, ~0u }, looked_at;

int card_aim(u32 fbp)                       /* the two pictures the game draws on in turn */
{
    static int next;
    int i;

    for (i = 0; i < CARD_AIMS; i++) if (aim_fbp[i] == fbp) return i;
    i = next, next = (next + 1) % CARD_AIMS;
    aim_fbp[i] = fbp;
    return i;
}
int card_seen(void) { return card_aim(looked_at); }     /* the one that is to be shown */

CARD_DOT *card_add(const CARD_HOW *how, int n)
{
    if (dots_n + n > dots_most) dots = realloc(dots, (dots_most = dots_most * 2 + n + 30000) * sizeof *dots);
    if (!batches_n || memcmp(&batches[batches_n - 1].how, how, sizeof *how)) {
        if (batches_n == batches_most) batches = realloc(batches, (batches_most = batches_most * 2 + 500) * sizeof *batches);
        batches[batches_n].how = *how, batches[batches_n].first = dots_n, batches[batches_n++].n = 0;
    }
    batches[batches_n - 1].n += n;
    dots_n += n;
    return &dots[dots_n - n];
}

void card_flush(void)                       /* what is waiting, to the card */
{
    if (!batches_n) return;
    if (port_frames + 30 >= port_fast) card_now->draw(batches, batches_n, dots, dots_n), card_count[0] += batches_n;     /* if not: tests, nobody will see it */
    batches_n = dots_n = 0;
}

int card_open(const CARD *who, int n)
{
    card_now = who, times = n, batches_n = dots_n = 0;
    return who->size(n);
}
int card_size(int n)                        /* the pictures, n times as large. They are lost */
{
    if (n == times) return 1;
    card_flush();
    times = n;
    return card_now->size(n);
}
int card_times(void) { return times; }

void card_texture(int slot, int w, int h, const u32 *what)     /* 0: nobody wants it */
{
    card_texture_rows(slot, w, h, 0, h, what);
}
void card_texture_rows(int slot, int w, int h, int y, int rows, const u32 *what)
{
    card_count[1] += !y, card_count[2] += w * rows;
    card_now->texture(slot, w, h, y, rows, what);
}

void card_show(u32 fbp) { card_flush(), looked_at = fbp; }
void card_read(u32 *to) { card_now->read(to); }         /* tests: the picture, in the console's size */
