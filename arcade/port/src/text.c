/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* text.c - Ninja's text on the screen (njPrint*): the board's test menu and the game's own debug
 * pages. Each letter takes a square of the size njPrintSize gives, and a place is counted in those
 * squares: column << 16 | row. The letters are the port's, not Sega's. */
#include <stdarg.h>
#include <stdio.h>
#include "system.h"
#include "gfx.h"
#include "text.h"
#include "point.h"

const unsigned char font[64][7] = {       /* 5 x 7, from ' ' to '_' */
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

static struct { short x, y, size; char c; unsigned long col; } letters[4096];
static int count, size = 16;
static unsigned long colour = 0xFFFFFFFF;

void text_begin(void) { count = 0; }
int text_any(void) { return count != 0; }

static void letter(long loc, int col, char c)
{
    if (c == ' ' || count >= (int)(sizeof letters / sizeof letters[0])) return;
    letters[count].x = ((short)(loc >> 16) + col) * size;
    letters[count].y = (short)loc * size;
    letters[count].size = size;
    letters[count].c = c;
    letters[count++].col = colour;
}

void njInitPrint(void *tex, long a, long b) {}
void njExitPrint(void) {}
void njPrintColor(unsigned long c) { colour = c; }
void njPrintSize(unsigned short n) { size = n; }

void njPrintC(long loc, const char *s)
{
    int i;
    for (i = 0; s[i]; i++) letter(loc, i, s[i]);
}

void njPrint(long loc, const char *fmt, ...)
{
    char s[256];
    va_list ap;

    va_start(ap, fmt);
    vsnprintf(s, sizeof s, fmt, ap);
    va_end(ap);
    njPrintC(loc, s);
}

/* n figures, with zeros before; the minus takes a place of its own */
void njPrintD(long loc, long v, long n)
{
    char s[24];

    if (n <= 0) return;
    snprintf(s, sizeof s, "%0*ld", (int)(n > 20 ? 20 : n) + (v < 0), v);
    njPrintC(loc, s);
}

void njPrintH(long loc, long v, long n)
{
    char s[12];
    int i;

    n = n > 8 ? 8 : n < 0 ? 0 : n;
    for (i = n; i-- > 0; v = (unsigned long)v >> 4) s[i] = "0123456789ABCDEF"[v & 15];
    s[n] = 0;
    njPrintC(loc, s);
}

void text_draw(void)
{
    int i, x, y;

    for (i = 0; i < count; i++) {
        int c = letters[i].c >= 'a' && letters[i].c <= 'z' ? letters[i].c - 32 : letters[i].c, n = letters[i].size;

        if (c < 32 || c > 95) continue;
        for (y = 0; y < n; y++) {
            int row = y * 8 / n, sy = letters[i].y + y;
            if (row > 6 || sy < 0 || sy >= 480) continue;
            for (x = 0; x < n; x++) {
                /* a dot is half a dot wider than its place, for strokes easier to read */
                int dots = font[c - 32][row] << 2, bit = 7 - x * 8 / n, more = 7 - (x - n / 16) * 8 / n, sx = letters[i].x + x;
                if (sx >= 0 && sx < 640 && (dots >> bit & 1 || (more < 8 && dots >> more & 1)))
                    gfx_screen[sy][sx] = 0xFF000000UL | letters[i].col;
            }
        }
    }
}

void text_state(PART *part)
{
    part(&size, sizeof size);
    part(&colour, sizeof colour);
}
