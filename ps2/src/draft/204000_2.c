/* 0x204000-0x204FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 *g_colorset;

extern s32 motion_frame(s8 *, s32);
extern s32 movement_frame(s8 *, s8 *, u8);
extern s32 colorset_fighter_move();
extern s32 menu_sprite_draw_now(s32, s32, s32);
extern s32 menu_sprite_draw_now_alpha(s32, s32, s32, s32);
extern void *memset(void *, s32, u32);
extern void colorset_fighter_frame(void);
extern void colorset_open(void);
extern void colorset_buttons_reset(s32);
extern void colorset_sprite_draw(s32, s32, void *);
extern void colorset_sprite_draw_alpha(s32, s32, u8, void *);
extern void colorset_rows_to_screen(void);

/* 0x204120 */
void colorset_fighter_frame(void) {
    s32 temp_v1;

    colorset_fighter_move();
    if (FIELD(g_colorset, s32, 0x30) == 0) {
        motion_frame(g_colorset + 0x824, 0);
        movement_frame(g_colorset + 0x824, g_colorset + 0xA8C, FIELD(g_colorset, u8, 0x8B0));
        temp_v1 = FIELD(g_colorset, u16, 0xA9A) & 0xC000;
        if ((temp_v1 != 0) && (temp_v1 & 0x8000)) {
            FIELD(g_colorset, s32, 0xA94) = 8;
        }
    }
}

/* 0x2041A0 */
void colorset_open(void) {
    FIELD(g_colorset, s32, 4) = 0;
    colorset_rows_to_screen();
    colorset_buttons_reset(0);
}

/* 0x2041D0 */
void colorset_buttons_reset(s32 arg0) {
    struct {
        u8 v;
    } sp3C;
    u8 var_v1;
    u32 temp_s0;
    u8 temp_s1;
    switch (arg0) {
    case 0:
        memset(g_colorset + 0x4F1, 0, 8U);
        *(g_colorset + 0x4F0) = 0U;
        *(g_colorset + 0x4F1) = 1;
        g_colorset[0x4F2] = 2;
        g_colorset[0x4F8] = 0xA;
        *((u8 *)(((s8 *)g_colorset) + 0x4F6)) = sp3C.v;
        return;
    case 1:
        temp_s1 = g_colorset[0x4F5];
        temp_s0 = *((u8 *)(g_colorset + 0x4F6));
        memset(g_colorset + 0x4F1, 0, 8U);
        *(g_colorset + 0x4F1) = 1;
        *((s8 *)(g_colorset + 0x4F2)) = 2;
        g_colorset[0x4F3] = 4;
        *((s8 *)(g_colorset + 0x4F4)) = 3;
        g_colorset[0x4F5] = (var_v1 = ((*((u8 *)(g_colorset + 0x4F0))) == 3) ? (temp_s1 & 0xFF) : (5));
        temp_s1 = ((*((u8 *)(g_colorset + 0x4F0))) == 3) ? (temp_s0 & 0xFF) : (6);
        *((u8 *)(g_colorset + 0x4F6)) = temp_s1;
        g_colorset[0x4F7] = (!(*((s32 *)(g_colorset + 0x18)))) ? (9) : (0xB);
        *((s8 *)(g_colorset + 0x4F8)) = 0xA;
        g_colorset[0x4F0] = 1U;
        return;
    case 2:
        memset(g_colorset + 0x4F1, 0, 8U);
        g_colorset[0x4F0] = 2U;
        g_colorset[0x4F1] = 1;
        *(g_colorset + 0x4F2) = 2;
        g_colorset[0x4F8] = 0xA;
        *((u8 *)(g_colorset + 0x4F5)) = 8U;
        return;
    case 3:
        temp_s1 = *((u8 *)(g_colorset + 0x4F5));
        var_v1 = g_colorset[0x4F6];
        memset(g_colorset + 0x4F1, 0, 8U);
        *((u8 *)(g_colorset + 0x4F0)) = 3U;
        g_colorset[0x4F3] = 4;
        *(g_colorset + 0x4F4) = 3;
        g_colorset[0x4F5] = temp_s1;
        g_colorset[0x4F6] = var_v1;
        return;
    }
}

/* 0x204480 */
void colorset_sprite_draw(s32 arg0, s32 arg1, void *arg2) {
    menu_sprite_draw_now(arg0, arg1 + 0x10, (s32)arg2);
}

/* 0x204B00 */
void colorset_sprite_draw_alpha(s32 arg0, s32 arg1, u8 arg2, void *arg3) {
    menu_sprite_draw_now_alpha(arg0, arg1 + 0x10, arg2 & 0xFF, (s32)arg3);
}
