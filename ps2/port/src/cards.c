/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* cards.c - what each challenge asks for (CHALLENGE, and its pause). The disc has it only as 40 pictures in Japanese; with the game in English
 * or Spanish the picture is ours, of the texts in port/src/challenges.h: this one is of the game's size, for the console's memory, and hd.c
 * draws the same larger for the card.
 * A picture: 256 colours of 32 bits, 0x40 of alpha is all of it, and 256 x 512 dots, turned: the card's first column is the last line. */
#include "port.h"
#include "options.h"
#include "hd.h"
#include <stdlib.h>
#include <string.h>

enum { LEFT = 32, WIDE = 512, HIGH = 192, SOLID = 0x40000000 };
u64 port_card_sum, port_titles_sum;

/* the console keeps the colours in another order (8 to 15 and 16 to 23 change places): only those that are the same in both */
static int in_order(int i) { return !(i & 8) == !(i & 16); }

/* the picture in the console's way: its colours, and each dot's number. A dot is there or not */
static u32 *colours;
static int many;
static int number_of(u32 c)
{
    u32 own;
    int i;

    if (c >> 24 < 0x60) return 0;
    c = (c & 0xF0F0F0) | (c >> 4 & 0x0F0F0F);
    own = SOLID | (c & 255) << 16 | (c & 0xFF00) | (c >> 16 & 255);
    for (i = 2; i < many && !(in_order(i) && colours[i] == own); i++) {}
    if (i == many) {
        while (i < 256 && !in_order(i)) i++;
        if (i < 256) colours[i] = own, many = i + 1;
        else {                                  /* there are no more: the nearest */
            int k, d, best = 1 << 30;
            for (k = 2; k < 256; k++) if (in_order(k)) {
                d = abs((int)(colours[k] & 255) - (int)(own & 255)) + abs((int)(colours[k] >> 8 & 255) - (int)(own >> 8 & 255)) + abs((int)(colours[k] >> 16 & 255) - (int)(own >> 16 & 255));
                if (d < best) best = d, i = k;
            }
        }
    }
    return i;
}
static void page_new(u8 *page)
{
    int y;

    memset(page, 0, 1024 + 256 * 512);
    colours = (u32 *)page; many = 2;
    colours[1] = SOLID;
    for (y = 0; y < 32; y++) memset(page + 1024 + y * 256, 1, 32);      /* the black that shades the screen */
}
static u64 page_sum(const u8 *dots)     /* as menu_of in gs.c */
{
    u64 sum = 14695981039346656037ull;
    u32 at = 12345;
    int i;

    for (i = 0; i < 1500; i++) at = at * 1103515245 + 12345, sum = (sum ^ colours[dots[(at >> 19) % 512 * 256 + (at >> 8) % 256]]) * 1099511628211ull;
    return sum;
}

void port_card_picture(int which, u8 *page)
{
    u32 *dots;
    int x, y;

    port_card_sum = 0;
    if (!port_international || !options.language || which < 0 || which >= 40 || !(dots = malloc(WIDE * HIGH * 4))) return;
    hd_card(which, options.language == 2);
    if (hd_card_dots(dots)) {
        page_new(page);
        for (y = 0; y < HIGH; y++) for (x = 0; x < WIDE; x++) if (dots[y * WIDE + x] >> 24 >= 0x60) page[1024 + (511 - x) * 256 + LEFT + y] = number_of(dots[y * WIDE + x]);
        port_card_sum = page_sum(page + 1024);
    }
    free(dots);
}

/* The titles of GALLERY's ENDING: only in Japanese on the discs of Japan and the USA. Ours are of other widths, each in another place (titles.h) */
void port_titles_picture(u8 *page)
{
    u32 *dots;
    int i;

    port_titles_sum = 0;
    if (!port_international || !options.language || !(dots = malloc(256 * 512 * 4))) return;
    hd_titles(options.language == 2);
    if (hd_title_dots(dots)) {
        page_new(page);
        for (i = 0; i < 256 * 512; i++) if (dots[i] >> 24 >= 0x60) page[1024 + i] = number_of(dots[i]);
        port_titles_sum = page_sum(page + 1024);
    }
    free(dots);
}
