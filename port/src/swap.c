/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* swap.c - see swap.h.
 * The time is the program's (59.94 a second): waiting for the screen only keeps the picture from tearing. With a screen of less than 59 it would make
 * the game slower, and there is none. Late, where the driver can, the picture goes at once, torn: a slow computer does not fall to 30 */
#ifdef _WIN32
#include <windows.h>
#include <GL/gl.h>
#include <stdio.h>
#include <string.h>
#include "swap.h"

static int told = -1;                   /* what the driver has been told */

void swap_again(void) { told = -1; }

int swap_picture(void *dc, int present, int sooner)
{
    if (told != present) {
        BOOL (WINAPI *interval)(int);
        const char *(WINAPI *has)(HDC), *all = 0;
        int hertz = GetDeviceCaps(dc, VREFRESH), n;

        *(PROC *)&interval = wglGetProcAddress("wglSwapIntervalEXT"), *(PROC *)&has = wglGetProcAddress("wglGetExtensionsStringARB");
        if (has) all = has(dc);
        n = present == 2 || (hertz > 1 && hertz < 59) ? 0 : all && strstr(all, "WGL_EXT_swap_control_tear") ? -1 : 1;
        if (interval) {
            interval(n);
            fprintf(stderr, "v-sync: %s; the screen is of %d Hz\n", !n ? "off" : n < 0 ? "on, but not for a late picture" : "on", hertz);
        }
        told = present;
    }
    if (!SwapBuffers(dc)) return 0;
    if (present == 1 || sooner) glFinish();     /* the driver does not keep pictures waiting */
    return 1;
}
#endif
