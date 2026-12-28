/* 0x20A000-0x20AFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_menu_layers;
extern s32 D_01C0A068;
extern s32 D_01C0A070;
extern s32 D_01C0A078;
extern s32 D_01C0A4A0;
extern s32 D_01C0A4A8;
extern s32 D_01C0A4B0;
extern s32 g_network_slide;
extern s32 g_network_cursor;
extern s8 *D_01C0A460;
extern s8 *D_01C0A468;
extern s8 *D_01C0A470;
extern s8 *D_01C0A478;
extern s8 *g_text_packet_at;
extern s8 *g_text_packet;
extern s8 *next_task;
extern u32 D_009BE680;
extern u8 D_01C0A450;
extern u8 D_01C0A451;
extern u8 D_01C0A452;
extern u8 D_01C0A453;

extern s32 sound_play(s32, s32);
extern s32 glyphs_length(u16 *);
extern s32 func_0021EDA0(void);
extern s32 func_00225EF8(s32);
extern u16 pads_pressed(u8, s32, s32);
extern void task_set_with_next(s32, s32);
extern void network_picture_load(s32);
extern void network_message_picture_load(s32);
extern void network_message_draw();
extern void network_login_start();
extern void network_draw_task_set(s32, s32);
extern void network_retry_ask();
extern void network_retry_answer(void);
extern void network_disconnect_ask(void);
extern void network_disconnect_answer(void);
extern void network_logout_start(void);
extern void network_logout_poll(void);
extern void network_logout_end(void);
extern void texture_queue_run(void);
extern void menu_layer_message_ask(void);
extern void menu_layer_wins_ask(void);
extern void menu_layer_please_wait_ask(void);
extern void menu_layer_yes_no_ask(u8);
extern void menu_layer_lists_reset(void);
extern void menu_sprite_transition(u32, s32, s32, s32 *, s32 *, s32 *);
extern void func_0021FC08(void);
extern void network_question_ask();
extern void network_sockets_close();
extern void lobby_connect_login_server();
extern void task_set_next(s8 *);

/* 0x20A010 */
void network_retry_answer(void) {
    s32 temp_s0;

    temp_s0 = pads_pressed(3U, 0, 0) & 0xFFFF;
    if (temp_s0 & 0xA0) {
        sound_play(0x125, 0);
        g_network_cursor = !g_network_cursor;
    }
    if (temp_s0 & 0x2000) {
        if (g_network_cursor == 0) {
            sound_play(0x126, 0);
            task_set_with_next((s32)network_login_start, (s32)lobby_connect_login_server);
        } else {
            sound_play(0x13E, 0);
            task_set_next((s8 *)network_disconnect_ask);
        }
    }
}

/* 0x20A0D0 */
void network_disconnect_ask(void) {
    g_network_cursor = 1;
    network_message_picture_load(0x19);
    network_draw_task_set((s32)network_question_ask, 1);
    task_set_next((s8 *)network_disconnect_answer);
}

/* 0x20A120 */
void network_disconnect_answer(void) {
    s32 temp_s0;

    temp_s0 = pads_pressed(3U, 0, 0) & 0xFFFF;
    if (temp_s0 & 0xA0) {
        sound_play(0x125, 0);
        g_network_cursor = !g_network_cursor;
    }
    if (temp_s0 & 0x2000) {
        if (g_network_cursor == 0) {
            sound_play(0x126, 0);
            task_set_next((s8 *)network_sockets_close);
        } else {
            sound_play(0x13E, 0);
            task_set_next((s8 *)network_retry_ask);
        }
    }
}

/* 0x20A1D0 */
void network_logout_start(void) {
    func_00225EF8(0);
    network_picture_load(0);
    network_draw_task_set((s32)network_message_draw, 1);
    func_0021FC08();
    task_set_next((s8 *)network_logout_poll);
    network_logout_poll();
}

/* 0x20A330 */
void network_logout_end(void) {
    func_0021EDA0();
    func_00225EF8(0);
    task_set_next(next_task);
}

/* 0x20A360 */
s32 glyphs_length(u16 *s) {
    s32 n = 0;
    while (*s != 0xFFFF) {
        s++;
        n++;
    }
    return n;
}

/* 0x20A3A0 */
void texture_queue_run(void) {
    g_menu_layers |= 1;
}

/* 0x20A3C0 */
void menu_layer_message_ask(void) {
    g_menu_layers |= 2;
}

/* 0x20A3E0 */
void menu_layer_wins_ask(void) {
    g_menu_layers |= 0x20;
}

/* 0x20A400 */
void menu_layer_please_wait_ask(void) {
    g_menu_layers |= 0x10;
}

/* 0x20A420 */
void menu_layer_yes_no_ask(u8 arg0) {
    if (!arg0) {
        g_menu_layers |= 4;
    } else {
        g_menu_layers |= 8;
    }
}

/* 0x20A460 */
void menu_layer_lists_reset(void) {
    D_01C0A450 = 0;
    D_01C0A451 = 0;
    D_01C0A452 = 0;
    D_01C0A453 = 0;
    D_01C0A4A8 = 0;
    D_01C0A4A0 = 0;
    D_01C0A4B0 = 0x80;
    D_01C0A470 = D_01C0A478 + 16;
    D_01C0A070 = 0;
    D_01C0A460 = D_01C0A468 + 16;
    D_01C0A078 = 0;
    g_text_packet_at = g_text_packet + 16;
    D_01C0A068 = 0;
    g_menu_layers |= 0x80;
}

/* 0x20A510 */
void menu_sprite_transition(u32 mode, s32 p, s32 c, s32 *ox, s32 *oy, s32 *oa) {
    s32 n;
    u32 t;
    *ox = 0;
    *oy = 0;
    *oa = c;
    n = g_network_slide;
    p = (n >= 0) ? (n - (p * 5)) : (-n);
    if (p < 0) {
        p = 0;
    }
    p *= p + 1;
    switch (mode) {
    case 0:
        break;
    case 1:
        *oy = -p;
        break;
    case 2:
        *oy = p;
        break;
    case 3:
        *ox = -p;
        break;
    case 4:
        *ox = p;
        break;
    case 5:
        if (n >= 0) {
            *oa = ((0x28 - n) * c) / 40;
        } else {
            *oa = ((n + 0x28) * c) / 40;
        }
        break;
    case 6:
        if (n) {
            *oa = 0;
        } else {
            t = D_009BE680 % 96;
            if (t < 32) {
                *oa = 0;
            } else if (t < 64) {
                *oa = c;
            } else {
                *oa = (c * (96 - t)) >> 5;
            }
        }
        break;
    }
}
