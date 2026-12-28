/* 0x207000-0x207FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s16 pg;
    s16 u;
    s16 v;
    s16 w;
    s16 h;
    s16 z;
} T_204510;
typedef struct {
    s32 cur;
    s32 p;
    s32 st;
    s32 all;
    s32 p2;
    s32 x;
    s32 y;
    s32 two;
    s32 h20;
    s32 v;
    s8 q[0xC];
    s32 x34;
    s32 x38;
    s32 p4;
    s32 z40;
    s8 r[0x10];
    s32 z54;
} S_207750;

extern S_207750 *g_colorset;
extern T_204510 D_00399E84;
extern T_204510 D_00399E90;
extern T_204510 D_00399EA8;
extern T_204510 D_00399EC0;
extern T_204510 D_00399ED8;
extern T_204510 D_00399EF0;
extern T_204510 D_00399F14;
extern T_204510 D_00399F20;
extern u8 D_003998D0[];
extern u8 D_003998E0[];
extern u8 g_menu_step;

extern s32 character_unlocked(s32);
extern void colorset_sprite_draw(s32, s32, T_204510 *);
extern void colorset_sprite_draw_alpha(s32, s32, s32, T_204510 *);
extern void colorset_character_name_draw(s32, s32, u8);
extern void colorset_names_scroll_task(void);
extern void menu_sprite_draw_now_alpha(s32, s32, s32, T_204510 *);

static inline s32 pos_x_207750(s32 x, s32 y) {
    return x * 64 + (y % 2 ? 0x50 : 0x30);
}

static inline s32 pos_y_207750(s32 y) {
    return y / 2 * 96 + (y % 2 ? 0x90 : 0x60);
}

/* 0x207750 */
void colorset_names_scroll_task(void) {
    s32 y;
    s32 c;
    T_204510 t;
    s32 mm;
    s32 n;
    s32 i;
    s32 g;
    s32 y0;
    s32 j;
    s32 x;
    s32 k;
    if ((g_colorset->z54 == 0) && (g_colorset->x34 < 0x40)) {
        g_colorset->x34 += 4;
    } else if ((g_colorset->z54 != 0) && (g_colorset->x34 > 0)) {
        g_colorset->x34 -= 4;
    }
    if ((g_colorset->z54 == 0) && (g_colorset->z40 < 0x80)) {
        g_colorset->z40 += 8;
    } else if ((g_colorset->z54 != 0) && (g_colorset->z40 > 0)) {
        g_colorset->z40 -= 8;
    }
    colorset_sprite_draw(0, g_colorset->x34 - 0x40, &D_00399EC0);
    if (g_menu_step) {
        return;
    }
    if ((g_colorset->z54 == 0) && (g_colorset->x38 < 0x100)) {
        g_colorset->x38 += 0x10;
    } else if ((g_colorset->z54 != 0) && (g_colorset->x38 > 0)) {
        g_colorset->x38 -= 0x10;
    }
    D_00399ED8.w = g_colorset->x38;
    colorset_sprite_draw(0x250 - g_colorset->x38, 0x30, &D_00399ED8);
    t.z = 0;
    t.pg = 1;
    t.h = 0x40;
    t.w = t.h;
    n = 1;
    for (j = 0; j < 4; j++) {
        y = (j % 2) ? (0x50) : (0x30);
        for (y0 = (j % 2) ? (0x90) : (0x60), i = 0; i < 8; i++) {
            k = n;
            if (n > 0x1F) {
                k = n - 0x1F;
                t.pg = 2;
            }
            t.u = (k % 4) * 64;
            t.v = (k / 4) * 64;
            menu_sprite_draw_now_alpha(y + (i * 64), y0 + ((j / 2) * 96), g_colorset->z40, &t);
            n++;
        }
    }
    g = 0;
    for (j = 4; j < 6; j++) {
        y = (j % 2) ? (0x50) : (0x30);
        y0 = (j % 2) ? (0x90) : (0x60);
        for (i = 0; i < 8; i++) {
            c = D_003998D0[g];
            n = D_003998E0[g];
            g++;
            if (character_unlocked(c) == 0) {
                if (c == 0xFE) {
                    continue;
                }
                t.pg = 2;
                t.u = 0x40;
                t.v = 0x100;
            } else {
                if (n > 0x1F) {
                    n -= 0x1F;
                    t.pg = 2;
                }
                t.u = (n % 4) * 64;
                t.v = (n / 4) * 64;
            }
            menu_sprite_draw_now_alpha(y + (i * 64), y0 + ((j / 2) * 96), g_colorset->z40, &t);
        }
    }
    if (g_colorset->two == 0) {
        if (g_colorset->y == 6) {
            colorset_sprite_draw(0x1E0, 0x184, &D_00399EA8);
        } else {
            x = g_colorset->x * 64;
            y = (g_colorset->y / 2) * 96;
            x += (g_colorset->y % 2) ? (0x50) : (0x30);
            y += (g_colorset->y % 2) ? (0x90) : (0x60);
            menu_sprite_draw_now_alpha(x, y, g_colorset->z40, &D_00399EF0);
            colorset_character_name_draw(x + 0x20, y + 0x18, g_colorset->z40);
            colorset_sprite_draw_alpha(0x1E0, 0x184, 0x40, &D_00399E90);
        }
    } else {
        if (g_colorset->h20) {
            colorset_sprite_draw(0x160, 0x184, &D_00399F14);
        } else {
            colorset_sprite_draw(0x160, 0x184, &D_00399F20);
        }
        colorset_sprite_draw(0x1E0, 0x184, &D_00399EA8);
    }
    colorset_sprite_draw(0x1E0, 0x184, &D_00399E84);
}
