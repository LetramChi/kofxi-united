/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* gpu.c - who draws with the graphics card: what the option says or, with AUTO, the first that can. */
#include <stdio.h>
#include "gfx.h"
#include "gpu.h"
#include "options.h"
#include "graphics.h"
#include "over.h"
#include "united.h"

static const struct { const CARD *card; int who, renderer; } all[] = {
    { &card_sdl, 1, DRAW_VULKAN },
    { &card_sdl, 1, DRAW_D3D12 },
#ifdef _WIN32
    { &card_gl, 2, DRAW_OPENGL },
#endif
};
static const CARD *now;
char gpu_what[160];
int gpu_took, gpu_again, gpu_drawn = 1;

int gpu_times(int w, int h)
{
    int x, y, n;

    if (options.resolution) return gpu_drawn = options.resolution;
    over_place(w, h, &x, &y, &w, &h);
    n = (h + 479) / 480;
    return gpu_drawn = n < 1 ? 1 : n > graphics_most() ? graphics_most() : n;
}

int gpu_open(void *window)
{
    static int next;
    unsigned i = gpu_again ? next : 0;

#ifdef KOFXI_UNITED
    for (i = 0; i < sizeof all / sizeof all[0]; i++) if (all[i].renderer == united->drawing) {        /* the one that has the window */
        if (!all[i].card->open(window, all[i].renderer, 1)) return 0;
        now = all[i].card;
        gfx_card = 1;
        fprintf(stderr, "drawn by %s\n", gpu_what);
        return 1;
    }
    return 0;
#endif
    gpu_again = 0;
    for (; i < sizeof all / sizeof all[0]; i++) {
        if (options.renderer != DRAW_AUTO && options.renderer != all[i].renderer) continue;
        if (window && gpu_took && gpu_took != all[i].who) {
            gpu_again = 1;
            next = i;
            return 0;
        }
        if (!all[i].card->open(window, all[i].renderer, !window || options.renderer != DRAW_AUTO)) continue;
        now = all[i].card;
        gfx_card = window != 0;
        fprintf(stderr, "drawn by %s\n", gpu_what);
        return 1;
    }
    return 0;
}

void gpu_close(void)
{
    if (now) now->close();
    now = 0;
    gfx_card = 0;
}

int gpu_show(int w, int h)
{
    if (now && now->show(w, h)) return 1;
    if (now) fprintf(stderr, "the graphics card has stopped\n");
    gpu_close();
    return 0;
}

void gpu_present(void) { if (now) now->present(); }
void gpu_forget(struct TEX *t) { if (now) now->forget(t); }

/* for tests (main.c, --compare): without a window */
int gpu_draw(unsigned long *out, int times)
{
    int i, k;

    if ((!now && !gpu_open(0)) || !now->draw(out, times)) return 0;
    if (gfx_fade < 1.0f) for (i = 0; i < 640 * 480 * times * times; i++) {
        unsigned long f = gfx_fade <= 0 ? 0 : (unsigned long)(gfx_fade * 256), x = out[i], y = 0xFF000000UL;
        for (k = 0; k < 24; k += 8) y |= ((x >> k & 255) * f >> 8) << k;
        out[i] = y;
    }
    return 1;
}

const char *gpu_name(void) { return now ? gpu_what : 0; }
