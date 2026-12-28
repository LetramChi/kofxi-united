/* 0x208000-0x208FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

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
    s8 q[0x10];
    s32 z38;
    s32 p4;
    s32 z40;
    s8 r[0x18];
    s32 z5C;
    u8 a60;
    u8 a61;
    u8 a62;
    u8 a63;
    u8 a64;
    s8 s[0x48B];
    u8 f0;
    u8 f1;
    u8 g[6];
    u8 f8;
} S_208770;
typedef struct {
    u16 k[6];
} K_1A21D0;

extern K_1A21D0 pads[];
extern S_208770 *g_colorset;
extern s32 g_menu_cursor;
extern u8 g_colorset_order[];
extern u8 g_active_pad;

extern s32 colorset_next_character(s32, s32);
extern s32 menu_cursor_up_down_wrap(s32, s32, u16);
extern s32 menu_cursor_left_right_wrap(s32, s32, u16);
extern void sound_play(s32, s32);
extern void colorset_character_load(s32);
extern void colorset_open(void);
extern void colorset_buttons_reset(s32);
extern void colorset_rows_to_screen(void);
extern void colorset_rows_restore(void);
extern void colorset_shared_colors_save(s32);
extern void colorset_start(void);
extern void colorset_row_choose(void);
extern void colorset_edit(void);
extern void colorset_leave_wait(void);
extern void task_set(void (*)(void));

/* 0x208770 */
void colorset_row_choose(void) {
    s32 h;
    u16 k;
    if ((*(pads + g_active_pad)).k[1] & 0x4000) {
        if (g_colorset->a61) {
            sound_play(0x13E, 0);
            g_colorset->a61 = 0;
        } else {
            g_colorset->a61 = 1;
            g_colorset->a62 = 4;
            sound_play(0x13E, 0);
        }
    }
    if (g_colorset->a61 == 0) {
        g_colorset->a62 = menu_cursor_up_down_wrap(5, g_colorset->a62, pads[g_active_pad].k[1]);
    }
    switch (g_colorset->a62) {
    case 0:
        h = g_colorset->cur;
        g_colorset->cur = menu_cursor_left_right_wrap(0x30, h, g_active_pad[pads].k[3]);
        g_colorset->cur = colorset_next_character(h, g_colorset->cur);
        g_colorset->f1 = 0;
        g_colorset->f8 = 0;
        if (h != g_colorset->cur) {
            g_colorset->a64 = 0;
            colorset_open();
            colorset_shared_colors_save(g_colorset->z5C);
            colorset_character_load(g_colorset_order[g_colorset->cur]);
        }
        break;
    case 2:
    case 1:
        g_colorset->f1 = 1;
        g_colorset->f8 = 10;
        h = g_colorset->h20;
        g_colorset->h20 = g_colorset->a62 == 2;
        if (h != g_colorset->h20) {
            colorset_rows_to_screen();
        }
        k = g_active_pad[pads].k[1];
        if (k & 0x2000) {
            g_colorset->f0 = 1;
            g_menu_cursor = 0;
            sound_play(0x126, 0);
            task_set(colorset_edit);
            colorset_buttons_reset(1);
        } else if (k & 1) {
            sound_play(0x126, 0);
            colorset_rows_restore();
            colorset_rows_to_screen();
        }
        break;
    case 3:
        g_colorset->f8 = 0;
        if ((*(pads + g_active_pad)).k[1] & 0x2000) {
            sound_play(0x126, 0);
            g_colorset->z40 = 0;
            colorset_shared_colors_save(g_colorset->z5C);
            task_set(colorset_start);
        }
        break;
    case 4:
        g_colorset->f8 = 0;
        if (g_colorset->a61) {
            g_colorset->a63 = menu_cursor_left_right_wrap(2, g_colorset->a63, g_active_pad[pads].k[3]);
        }
        if (pads[g_active_pad].k[1] & 0x2000) {
            if (g_colorset->a61) {
                if (g_colorset->a63) {
                    sound_play(0x126, 0);
                    colorset_shared_colors_save(g_colorset->z5C);
                    task_set(colorset_leave_wait);
                } else {
                    sound_play(0x13E, 0);
                    g_colorset->a61 = 0;
                }
            } else {
                sound_play(0x126, 0);
                g_colorset->a61 = 1;
            }
        }
        break;
    }
}
