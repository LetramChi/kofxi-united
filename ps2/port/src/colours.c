/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* colours.c - CHARACTER SETTING: the colours of a character, read and written. Six small functions of the executable, 0x203940-0x203C4C.
 * A colour is 16 bits, 5 of each: 0x7C00, 0x3E0, 0x1F */
#include "port.h"

typedef unsigned char u8c;
typedef unsigned short u16c;
extern int D_01C09BE0, D_01C09BE4, D_01C09BE8;
extern u16c *D_01C09BF0;                /* the colours the character comes with */
extern u8c *g_colorset;                 /* the screen's state. 0: the character's place in the list; 32: the page */
extern u8c g_colorset_order[];                /* which character is in each place */
extern u8c g_character_palettes[];                /* the player's colours: 1024 bytes for each character */

static int who(void) { return g_colorset_order[*(int *)g_colorset]; }
static int page(void) { return *(int *)(g_colorset + 32) * 256; }
static int row(int k) { return g_colorset[1316 + who() * 16 + k] * 16; }
static u16c *own(int i) { return (u16c *)(g_character_palettes + who() * 1024) + i; }
static u16c *first(int i) { return D_01C09BF0 + who() * 3072 + i; }
static void apart(const u16c *c, u8c *r, u8c *g, u8c *b) { *r = *c >> 10 & 31; *g = *c >> 5 & 31; *b = *c & 31; }
static unsigned whole(unsigned c) { return 0x80000000 | (c & 0x7C00) >> 7 | (c & 0x3E0) << 6 | (c & 0x1F) << 19; }

void colorset_fighter_place_set(int x, int y, int on) { D_01C09BE0 = x; D_01C09BE4 = y; D_01C09BE8 = on; }
void colorset_color_get(u8c *r, u8c *g, u8c *b, int k, int i) { apart(own(page() + row(k) + i), r, g, b); }
void colorset_color_original_get(u8c *r, u8c *g, u8c *b, int k, int i) { apart(first(page() + row(k) + i), r, g, b); }
void colorset_color_get_rgba(unsigned *to, int k, int i) { *to = whole(*own(page() + k * 16 + i)); }
void colorset_preset_get_rgba(unsigned *to, int p, int i) { *to = whole(*first(p * 256 + row(g_colorset[101]) + i)); }
void colorset_color_put(int r, int g, int b, int k, int i) { *own(page() + row(k) + i) = 0x8000 | (r & 31) << 10 | (g & 31) << 5 | (b & 31); }
