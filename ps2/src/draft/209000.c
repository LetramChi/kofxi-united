/* 0x209000-0x209FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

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
    s32 k20;
    s32 v;
    s8 q[0x34];
    s32 pg;
    s8 q2[4];
    u8 a64;
    u8 a65;
    s8 q3[2];
    u8 sel;
    s8 q4[3];
    u16 u6C;
    s8 r[0x4B6];
    u8 t[1];
} G_2094C0;

extern G_2094C0 *g_colorset;
extern s16 D_009BF242[][512];
extern u16 g_task_count;
extern u16 g_task_count2;
extern u16 pads[][6];
extern u8 g_active_pad;
extern u8 D_01C09C00[];
extern u8 D_01C09C10[];
extern u8 D_01C09C20[];

extern s32 game_strlen(s8 *);
extern s32 text_find(s8 *, s8 *);
extern u8 menu_cursor_up_down_wrap(s32, s32, u16);
extern u8 menu_cursor_left_right_wrap(s32, s32, u16);
extern void sound_play(s32, s32);
extern void task_set_with_next(s32, s32);
extern void network_picture_load(s32);
extern void colorset_buttons_reset(s32);
extern void colorset_color_to_screen(void);
extern void colorset_chosen_color_mark(void);
extern void colorset_rgb_edit(void);
extern void colorset_rgb_edit_all(void);
extern void colorset_color_restore(s32, s32);
extern void colorset_edit(void);
extern void colorset_slider_edit(void);
extern void network_message_draw(void);
extern void network_message_draw_wait(void);
extern void network_id_password_parse(u8 *, u8 *);
extern void network_login_start(void);
extern void network_draw_task_set(void (*)(void), s32);
extern void network_login_wait(void);
extern void network_error_after_logout(void);
extern void network_error_message();
extern void network_error_message_wait(void);
extern void network_error_button_wait(void);
extern void network_logout_end();
extern void menu_layer_message_ask(void);
extern void menu_layer_please_wait_ask(void);
extern void func_0021EC38(s32, s32, s32, s32, s32);
extern void func_00225EF8(s32);
extern void task_set(void (*)(void));
extern void task_set_next(void (*)(void));

/* 0x2094C0 */
void colorset_slider_edit(void) {
    u8 old;
    u16 k;
    g_colorset->v = 0;
    g_colorset->v = pads[g_active_pad][0] & 0x800;
    colorset_chosen_color_mark();
    old = g_colorset->sel;
    g_colorset->sel = menu_cursor_up_down_wrap(3, old, pads[g_active_pad][3]);
    if (old == g_colorset->sel && menu_cursor_left_right_wrap(3, 1, pads[g_active_pad][3]) != 1) {
        if (g_colorset->v) {
            colorset_rgb_edit_all();
        } else {
            colorset_rgb_edit();
        }
    }
    k = pads[g_active_pad][1];
    if (k & 0x2000) {
        sound_play(0x126, 0);
        colorset_buttons_reset(1);
        task_set(colorset_edit);
    } else if (k & 0x4000) {
        sound_play(0x13E, 0);
        D_009BF242[g_colorset->pg][g_colorset->a64 + g_colorset->k20 * 256 +
                                   g_colorset->t[g_colorset->a65 + g_colorset->pg * 16] * 16] = g_colorset->u6C;
        colorset_color_to_screen();
        colorset_chosen_color_mark();
        colorset_buttons_reset(1);
        task_set(colorset_edit);
    }
    if (pads[g_active_pad][1] & 1) {
        colorset_color_restore(g_colorset->a65, g_colorset->a64 + 1);
        sound_play(0x126, 0);
        colorset_color_to_screen();
    }
}

/* 0x209830 */
void network_message_draw(void) {
    menu_layer_message_ask();
}

/* 0x209840 */
void network_message_draw_wait(void) {
    menu_layer_message_ask();
    menu_layer_please_wait_ask();
}

/* 0x209870 */
void network_id_password_parse(u8 *a, u8 *b) {
    u8 *s = D_01C09C20;
    while (*s != '\n') {
        s++;
    }
    s++;
    while (*s != '\n') {
        s++;
    }
    s++;
    while (*s != '\n') {
        *a++ = *s++;
    }
    *a = 0;
    s++;
    while (*s != '\n') {
        *b++ = *s++;
    }
    *b = 0;
}

/* 0x209950 */
void network_login_start(void) {
    func_00225EF8(0);
    func_0021EC38(0, 0x24, 0, 0, 0);
    network_id_password_parse(D_01C09C10, D_01C09C00);
    network_picture_load(0);
    network_draw_task_set(network_message_draw, 1);
    g_task_count = 4;
    task_set_next(network_login_wait);
}

/* 0x209CC0 */
s32 text_find(s8 *arg0, s8 *arg1) {
    s32 temp_v0;
    s32 var_a2;
    s8 *var_s1;
    s8 temp_a0;
    s8 var_v1;

    var_s1 = arg0;
    temp_v0 = game_strlen(arg1);
    var_v1 = *var_s1;
    if (var_v1 != 0) {
    loop_2:
        if (var_v1 == *arg1) {
            var_a2 = 0;
            if (temp_v0 > 0) {
            loop_4:
                temp_a0 = *(s8 *)(var_s1 + var_a2);
                if ((temp_a0 == arg1[var_a2]) && (temp_a0 != 0)) {
                    var_a2 += 1;
                    if (var_a2 < temp_v0) {
                        goto loop_4;
                    }
                }
            }
            if (var_a2 == temp_v0) {
                return 1;
            }
            goto block_9;
        }
    block_9:
        var_s1 += 1;
        var_v1 = *var_s1;
        if (var_v1 == 0) {
            goto block_10;
        }
        goto loop_2;
    }
block_10:
    return var_v1 != 0;
}

/* 0x209E60 */
void network_error_after_logout(void) {
    task_set_with_next((s32)network_logout_end, (s32)network_error_message);
}

/* 0x209F00 */
void network_error_message_wait(void) {
    (*(volatile u16 *)(s32)&g_task_count2)--;
    if (*(volatile u16 *)(s32)&g_task_count2 == 0) {
        task_set_next(network_error_button_wait);
    }
}
