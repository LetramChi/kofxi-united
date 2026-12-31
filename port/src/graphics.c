/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* graphics.c - see graphics.h */
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif
#include "options.h"
#include "portraits.h"
#include "graphics.h"

enum { SHARP = 2, SMOOTH = 3, SOFTWARE = 4, HIGH_IS = 3 };       /* FILTER's; RENDERER's; 1920 x 1440 */

int graphics_is(void)
{
    if (options.renderer == SOFTWARE) return GRAPHICS_CUSTOM;
    if (!options.resolution) return GRAPHICS_AUTO;
    if (options.resolution == 1 && options.filter <= SMOOTH && !options.wide) return GRAPHICS_LOW;
    return options.resolution == HIGH_IS ? GRAPHICS_HIGH : GRAPHICS_CUSTOM;
}

void graphics_set(int which)
{
    static int low, wide, filter;       /* what LOW took away, to give it back */

    if (which == GRAPHICS_LOW && graphics_is() != GRAPHICS_LOW) {
        low = 1, wide = options.wide, filter = options.filter;
        options.wide = 0;
        if (options.filter > SMOOTH) options.filter = SHARP;
    } else if (which != GRAPHICS_LOW && low && graphics_is() == GRAPHICS_LOW) {
        low = 0, options.wide = wide;
        if (filter > SMOOTH) options.filter = filter;
    }
    if (options.renderer == SOFTWARE) options.renderer = 0;
    options.resolution = which == GRAPHICS_LOW ? 1 : which == GRAPHICS_HIGH ? HIGH_IS : 0;
    if (which == GRAPHICS_AUTO) graphics_again();
}

/* ---- AUTO ----
 * It begins as large as the window asks, up to 3 times, or at the game's own size if the PC has less than 4 processors; and it goes down if the card is what cannot. That is kept
 * in kofxi.ini (auto_resolution), or each time the game opens it would be slow until it found out again. */
static int most, from;                  /* 0: not known yet; from: what the file said then */

static int processors(void)
{
#ifdef _WIN32
    SYSTEM_INFO s;
    GetSystemInfo(&s);
    return s.dwNumberOfProcessors;
#else
    return sysconf(_SC_NPROCESSORS_ONLN);
#endif
}

int graphics_most(void)
{
    if (!most || from != options.auto_most) from = options.auto_most, most = from ? from : processors() < 4 ? 1 : 3;
    return most;
}
void graphics_again(void) { most = options.auto_most = 0; }

int graphics_second(int fps, double work, double show)
{
    static int slow;

    /* if the processor is what does not arrive, a smaller picture gives nothing. It waits one refresh of the screen at most for v-sync: more is the card */
    if (options.resolution || options.speed || fps >= 57 || graphics_most() < 2 || (work >= 14 && show <= 17)) { slow = 0; return 0; }
    if ((slow += fps < 40 ? 2 : 1) < 4) return 0;
    slow = 0, most--;
    if (!portraits_making()) from = options.auto_most = most, options_save();      /* while the faces are being made it is slower than it will be: not to be kept */
    return 1;
}
