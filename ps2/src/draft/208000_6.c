/* 0x208000-0x208FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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
    s8 q[0x38];
    s32 z5C;
    u8 a60;
    u8 a61;
    u8 a62;
    u8 a63;
    u8 a64;
    u8 a65;
    u8 a66;
    u8 a67;
    s8 q2[4];
    u16 u6C;
    u16 pal[0x241];
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u8 fa;
    u8 fb;
    u8 fc;
    u8 fd;
    u8 fe;
    u8 ff;
    u8 g0;
    u8 g1;
    u8 n2;
    u8 g3;
    u16 tab[16];
    u8 t[1];
} S_208CF0;
typedef struct {
    u16 k[6];
} K_1A21D0;

extern K_1A21D0 pads[];
extern S_208CF0 *g_colorset;
extern u16 *D_009EB7C8;
extern u16 g_character_palettes[][512];
extern u8 g_colorset_order[];
extern u8 g_active_pad;

extern s32 menu_move_up_down(u8, s32, s32, s32 *);
extern s32 menu_move_left_right(s32, s32, s32, s32 *);
extern s32 menu_cursor_up_down_wrap(s32, s32, u16);
extern s32 menu_cursor_left_right_wrap(s32, s32, u16);
extern void sound_play(s32, s32);
extern void colorset_motion_start(s32);
extern void colorset_buttons_reset();
extern void colorset_color_to_screen(void);
extern void colorset_line_to_screen(void);
extern void colorset_presets_to_screen(void);
extern void colorset_chosen_color_mark(void);
extern void colorset_row_restore(s32);
extern void colorset_color_restore(s32, s32);
extern void colorset_marks_set(s32, s32, s32, s32);
extern void colorset_range_mark_set(s32, s32);
extern void colorset_range_colors_change(s32, s32);
extern void colorset_pick_mode_marks(void);
extern void colorset_copy_mode_marks(void);
extern void colorset_modes_clear(void);
extern void colorset_row_choose(void);
extern void colorset_edit(void);
extern void colorset_slider_edit(void);
extern void task_set(void (*)(void));

static inline s32 lim_208CF0(s32 v) {
    if (v > 11) {
        v = 11;
    }
    return v;
}

static inline void lim2_208CF0(u8 *d, u8 *p) {
    s32 v = *p;
    if (v > 11) {
        v = 11;
    }
    *d = v;
}

static inline u8 lim3_208CF0(u8 v) {
    if (v > 11) {
        return 11;
    }
    return v;
}

static inline s32 any_208CF0(u16 k) {
    return menu_cursor_up_down_wrap(2, 0, k);
}

/* 0x208CF0 */
void colorset_edit(void) {
    s32 err;
    s32 rep;
    u16 k;
    u8 *a;
    u8 *b;
    u8 *a2;
    u8 *b2;
    s32 oa;
    u16 held;
    s32 ob;
    u16 now;
    u8 n;
    s32 v;
    held = pads[g_active_pad].k[0];
    now = pads[g_active_pad].k[1];
    rep = (*(pads + g_active_pad)).k[3];
    err = 0;
    colorset_chosen_color_mark();
    if (g_colorset->two) {
        a = &g_colorset->a66;
        b = &g_colorset->a67;
        a2 = &g_colorset->a64;
        b2 = &g_colorset->a65;
        n = 12;
    } else {
        n = g_colorset->n2;
        a = &g_colorset->a64;
        b = &g_colorset->a65;
        a2 = &g_colorset->a66;
        b2 = &g_colorset->a67;
    }
    oa = *a;
    ob = *b;
    if (g_colorset->f0 == 3) {
        if (!(g_colorset->a61 & 2)) {
            *a = menu_move_left_right(15, oa, rep, &err);
        }
        if (!(g_colorset->a61 & 1)) {
            *b = menu_move_up_down(n, *b, rep, &err);
        }
    } else {
        if (!(g_colorset->a61 & 2)) {
            *a = menu_cursor_left_right_wrap(15, oa, rep);
        }
        if (!(g_colorset->a61 & 1)) {
            *b = menu_cursor_up_down_wrap(n, *b, rep);
        }
    }
    if (((oa == 0) && ((*a) == 14)) || ((oa == 14) && ((*a) == 0))) {
        err |= 1;
    }
    if (g_colorset->y) {
        k = rep;
        if (menu_cursor_up_down_wrap(2, 0, k)) {
            colorset_presets_to_screen();
        }
        if ((g_colorset->all && menu_cursor_left_right_wrap(2, 0, k)) && (g_colorset->f0 != 3)) {
            *a2 = 0;
            *a = 0;
            if ((g_colorset->two == 0) && (g_colorset->f0 != 3)) {
                v = *b;
                v = (v > 11) ? (11) : (v);
                *b2 = v;
            }
            colorset_presets_to_screen();
            colorset_motion_start(g_colorset->tab[g_colorset->a65]);
            g_colorset->two = !g_colorset->two;
            return;
        }
        if (err & 1) {
            *a2 = *a;
            *a = oa;
            if (g_colorset->two == 0) {
                v = *b;
                v = (v > 11) ? (11) : (v);
                *b2 = v;
            }
            g_colorset->two = !g_colorset->two;
            colorset_presets_to_screen();
            colorset_motion_start(g_colorset->tab[g_colorset->a65]);
        }
    }
    if ((g_colorset->two == 0) && (ob != (*b))) {
        colorset_motion_start(g_colorset->tab[g_colorset->a65]);
    }
    if (now & 0x8000) {
        if (g_colorset->f0 == 3) {
            return;
        }
        colorset_buttons_reset();
        colorset_marks_set((u8)g_colorset->cur, (u8)g_colorset->h20, *a, *b);
        return;
    }
    if (held & 0x8000) {
        if (g_colorset->f0 == 3) {
            colorset_range_mark_set(*a, *b);
        }
        return;
    }
    if ((g_colorset->f0 == 3) && (held ^ 0x8000)) {
        colorset_copy_mode_marks();
        return;
    }
    if ((now & 0x2000) && g_colorset->f1) {
        g_colorset->all = 0;
        g_colorset->u6C = g_character_palettes[g_colorset->z5C][((g_colorset->a64 + (g_colorset->h20 * 256)) +
                                                       (g_colorset->t[g_colorset->a65 + (g_colorset->z5C * 16)] * 16)) +
                                                      1];
        colorset_buttons_reset(2);
        sound_play(0x126, 0);
        task_set(colorset_slider_edit);
        g_colorset->a61 = 0;
        return;
    }
    if (now & 8) {
        if (g_colorset->f7 == 9) {
            g_colorset->y = 1;
            g_colorset->f7 = 11;
            g_colorset->f1 = 0;
            colorset_presets_to_screen();
            return;
        }
        if (g_colorset->y) {
            colorset_modes_clear();
        }
        return;
    }
    if (now & 1) {
        if (g_colorset->f8 == 10) {
            if (g_colorset->all) {
                sound_play(0x126, 0);
                colorset_row_restore(g_colorset->a65);
                colorset_line_to_screen();
                return;
            } else {
                sound_play(0x126, 0);
                colorset_color_restore(g_colorset->a65, g_colorset->a64 + 1);
                colorset_color_to_screen();
            }
        }
        return;
    }
    if (now & 0x4000) {
        sound_play(0x13E, 0);
        if (g_colorset->x) {
            colorset_pick_mode_marks();
        } else if (g_colorset->y) {
            colorset_modes_clear();
        } else {
            colorset_buttons_reset(0);
            task_set(colorset_row_choose);
            g_colorset->a61 = 0;
            g_colorset->all = 0;
            g_colorset->a64 = 0;
            g_colorset->a65 = 0;
            colorset_motion_start(D_009EB7C8[g_colorset_order[g_colorset->cur] * 16]);
        }
        return;
    }
    if (now & 0x800) {
        if (g_colorset->f5 == 5) {
            g_colorset->a61 |= 2;
            g_colorset->f5 = 7;
            g_colorset->all = 1;
        } else {
            g_colorset->a61 ^= 2;
            g_colorset->f5 = 5;
            g_colorset->all = 0;
        }
        return;
    }
    if (now & 0x400) {
        if (g_colorset->f6 == 6) {
            g_colorset->x = 1;
            g_colorset->f1 = 0;
            g_colorset->f6 = 7;
        } else if (g_colorset->x) {
            colorset_pick_mode_marks();
        }
        return;
    }
    if (now & 0x1000) {
        colorset_range_colors_change(g_colorset->a64, g_colorset->a65);
    }
}
