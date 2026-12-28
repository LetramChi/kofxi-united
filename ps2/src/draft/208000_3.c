/* 0x208000-0x208FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 p;
    s32 st;
    s32 all;
    s32 p2;
    s32 x;
    s32 y;
    s32 two;
    s32 p3;
    s32 v;
    s8 q[0x10];
    s32 z38;
    s32 p4;
    s32 z40;
    s8 r[0x1D];
    u8 a61;
    u8 a62;
    u8 a63;
    u8 a64;
    u8 a65;
    u8 a66;
    u8 a67;
    s8 s[0x488];
    u8 f0;
} G_206530;
typedef struct {
    u16 k[6];
} K_1A21D0;

extern G_206530 *g_colorset;
extern K_1A21D0 pads[];
extern u8 g_active_pad;

extern s32 colorset_cursor_to_character(s32, s32, s32);
extern s32 pad_direction_number(void);
extern s32 menu_cursor_up_down_wrap(s32, s32, u16);
extern s32 menu_cursor_left_right_wrap(s32, s32, u16);
extern void *memset(void *, s32, u32);
extern void sound_play(s32, s32);
extern void colorset_character_choose(void);
extern void colorset_tasks_start(void);
extern void colorset_leave_wait(void);
extern void task_set(void (*)(void));

/* 0x2083A0 */
void colorset_character_choose(void) {
    s32 x, y, r;
    u16 k = pads[g_active_pad].k[1];
    if (k & 0x2000) {
        if (g_colorset->a == 0xFF) {
            sound_play(0x126, 0);
            task_set(colorset_leave_wait);
        } else {
            g_colorset->z38 = 0;
            g_colorset->z40 = 0;
            sound_play(0x126, 0);
            memset(&g_colorset->x, 0, 20);
            task_set(colorset_tasks_start);
            return;
        }
    } else if (k & 0x4000) {
        if (g_colorset->two == 0) {
            sound_play(0x13E, 0);
            task_set(colorset_leave_wait);
        }
    }
    x = g_colorset->x;
    y = g_colorset->y;
    if (g_colorset->a != 0xFF) {
        g_colorset->x = menu_cursor_left_right_wrap(8, x, pads[g_active_pad].k[3]);
    }
    g_colorset->y = menu_cursor_up_down_wrap(7, g_colorset->y, pads[g_active_pad].k[3]);
    r = pad_direction_number();
    if (g_colorset->y == 4 || g_colorset->y == 5) {
        if (g_colorset->a == 0xFF) {
            y = 5;
            g_colorset->x = 6;
            g_colorset->y = 5;
        }
        r = colorset_cursor_to_character(x + y * 8, g_colorset->x + g_colorset->y * 8, r);
        if (r == 0xFF) {
            g_colorset->x = 7;
            g_colorset->y = 6;
        } else {
            g_colorset->x = r % 8;
            g_colorset->y = r / 8;
        }
    }
    if (g_colorset->y == 6) {
        g_colorset->a = 0xFF;
        g_colorset->x = 7;
    } else {
        g_colorset->a = g_colorset->x + g_colorset->y * 8;
    }
}
