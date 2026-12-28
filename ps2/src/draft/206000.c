/* 0x206000-0x206FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_colorset;
extern s8 g_character_palettes[];
extern u8 D_009CB281;

extern s32 game_memcmp(s32, s32, u32);
extern void colors_shift_rgb(u16 *, u16 *, s32, s32, s32);
extern void colorset_changed(s32);
extern void colorset_cell_draw_large(s32, s32, s32, s32, s32, u8);
extern void cell_quad_4bit(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void cell_quad_colored(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void cell_quad_blend(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void cell_quad_blend_2(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void cell_quad_blend_3(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void cell_quad_shadow(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* 0x206190 */
void colors_shift_rgb(u16 *s, u16 *d, s32 dr, s32 dg, s32 db) {
    s32 i;
    s32 n;
    s8 r;
    s8 g;
    s8 b;
    for (i = 1; i < 16; i++) {
        r = (s[i] & 0x7C00) >> 10;
        g = (s[i] & 0x3E0) >> 5;
        b = s[i] & 0x1F;
        n = r + dr;
        n = (n < 0) ? (0) : ((n > 31) ? (31) : (n));
        r = n;
        n = g + dg;
        n = (n < 0) ? (0) : ((n > 31) ? (31) : (n));
        g = n;
        n = b + db;
        n = (n < 0) ? (0) : ((n > 31) ? (31) : (n));
        b = n;
        d[i] = r << 10;
        d[i] |= g << 5;
        d[i] |= b;
    }
}

/* 0x2062C0 */
void colorset_changed(s32 arg0) {
    game_memcmp(g_colorset + 0x8E, (s32)(g_character_palettes + (arg0 << 0xA)), 0x400U);
}

/* 0x206B30 */
void colorset_cell_draw_large(s32 x, s32 y, s32 w, s32 h, s32 a, u8 fl) {
    s32 x2 = x + (w * 16);
    s32 y2 = y + (h * 16);
    s32 u0;
    s32 u1;
    s32 v1;
    s32 n;
    if (fl & 2) {
        w *= 8;
        u1 = 0;
        if (x2 < 0x40) {
            return;
        }
        if (x2 > 0x130) {
            u1 = (x2 - 0x130) / 2;
            x2 = 0x130;
        }
        if (x < 64) {
            w -= (0x40 - x) / 2;
            x = 0x40;
        }
        u0 = (w * 16) - 8;
        u1 *= 16;
    } else {
        u0 = 0;
        u1 = w * 8;
        u1 = (u1 * 16) + 8;
        u0 = u0 * 16;
    }
    if (fl & 1) {
        v1 = 0;
        w = (h * 8) - 8;
        if (y <= 79) {
            w -= (0x50 - y) / 2;
            y = 0x50;
        }
        if (y2 > 0x190) {
            v1 = (y2 - 0x190) / 2;
            y2 = 0x190;
        }
        n = (w * 16) - 8;
        v1 *= 16;
    } else {
        v1 = h * 8;
        h = 0;
        if (y < 80) {
            h = (0x50 - y) / 2;
            y = 0x50;
        }
        if (y2 > 0x1A0) {
            v1 -= (y2 - 0x1A0) / 2;
            y2 = 0x1A0;
        }
        n = (h * 16) + 8;
        v1 *= 16;
    }
    a = (a + 1) >> 1;
    switch (D_009CB281) {
    case 0:
        cell_quad_4bit(x, y, x2, y2, u0, n, u1, v1, 0x80, 0x80, 0x80, a);
        break;
    case 1:
        cell_quad_colored(x, y, x2, y2, u0, n, u1, v1, 0x80, 0x80, 0x80, a);
        break;
    case 2:
        cell_quad_blend(x, y, x2, y2, u0, n, u1, v1, 0x80, 0x80, 0x80, a);
        break;
    case 3:
        cell_quad_blend_2(x, y, x2, y2, u0, n, u1, v1, 0x80, 0x80, 0x80, a);
        break;
    case 4:
        cell_quad_blend_3(x, y, x2, y2, u0, n, u1, v1, 0x80, 0x80, 0x80, a);
        break;
    case 5:
        cell_quad_shadow(x, y, x2, y2, u0, n, u1, v1, 0x80, 0x80, 0x80, a);
        break;
    }
}
