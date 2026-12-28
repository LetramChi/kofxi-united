/* 0x208000-0x208FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x110];
    s32 a;
    void (*f)(void);
} E_208100;

extern E_208100 g_draws[];
extern s32 g_draws_count;
extern s8 *g_colorset;
extern s8 D_009BEA26[];
extern u8 g_active_pad;

extern s32 pad_direction_number(void);
extern u8 menu_move_up_down(u8, u8, u16);
extern u8 menu_move_left_right(u8, u8, u16);
extern void sound_play(s32, s32);
extern void colorset_buttons_reset(s32);
extern void colorset_screen_draw(void);
extern void colorset_screen_draw_ask(void);
extern void colorset_pick_mode_marks(void);
extern void colorset_copy_mode_marks(void);
extern void colorset_modes_clear(void);

/* 0x208100 */
void colorset_screen_draw_ask(void) {
    E_208100 *e = &g_draws[g_draws_count++];
    e->a = 0;
    e->f = colorset_screen_draw;
}

/* 0x208150 */
void colorset_pick_mode_marks(void) {
    FIELD(g_colorset, s32, 0x14) = 0;
    if (FIELD(g_colorset, s32, 0x18) == 0) {
        FIELD(g_colorset, s8, 0x4F1) = 1;
    }
    FIELD(g_colorset, s8, 0x4F6) = 6;
}

/* 0x208190 */
void colorset_copy_mode_marks(void) {
    colorset_buttons_reset(1);
    if (FIELD(g_colorset, s32, 0x18) != 0) {
        FIELD(g_colorset, s8, 0x4F1) = 0;
    }
}

/* 0x2081D0 */
void colorset_modes_clear(void) {
    FIELD(g_colorset, s32, 0x1C) = 0;
    FIELD(g_colorset, s32, 0x18) = 0;
    FIELD(g_colorset, s8, 0x4F7) = 9;
    if (FIELD(g_colorset, s32, 0x14) == 0) {
        FIELD(g_colorset, s8, 0x4F1) = 1;
    }
}

/* 0x208220 */
s32 pad_direction_number(void) {
    u16 temp_v1;

    temp_v1 = *(u16 *)(D_009BEA26 + (g_active_pad * 0xC));
    if (temp_v1 & 0x10) {
        return 0;
    }
    if (temp_v1 & 0x40) {
        return 1;
    }
    if (temp_v1 & 0x80) {
        return 2;
    }
    if (!(temp_v1 & 0x20)) {
        return -1;
    }
    return 3;
}

/* 0x208BD0 */
u8 menu_move_up_down(u8 n, u8 i, u16 k) {
    u8 old = i;
    if (k & 0x10) {
        if (i != 0) {
            i--;
        }
    } else if (k & 0x40) {
        if (i != n - 1) {
            i++;
        }
    }
    if (i != old) {
        sound_play(0x125, 0);
    }
    return i;
}

/* 0x208C60 */
u8 menu_move_left_right(u8 n, u8 i, u16 k) {
    u8 old = i;
    if (k & 0x80) {
        if (i != 0) {
            i--;
        }
    } else if (k & 0x20) {
        if (i != n - 1) {
            i++;
        }
    }
    if (i != old) {
        sound_play(0x125, 0);
    }
    return i;
}
