/* 0x346000-0x346FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_network_cursor;
extern s8 *g_network_socket;
extern s8 *g_lobby_socket;
extern s8 *g_lobby_server;
extern s8 D_003D4200[];
extern s8 D_01DDFE80;
extern s8 D_01DE00E0[];

extern s32 sound_play(s32, s32);
extern s32 lobby_socket_state(s8 *);
extern u16 pads_pressed(u8, s32, s32);
extern void task_set_with_next(s32, s32);
extern void network_sockets_close();
extern void network_lost_button(void);
extern void network_lost_close_lobby();
extern void network_server_closed_button(void);
extern void network_line_cut_button(void);
extern void network_retry_ask_connected();
extern void network_retry_ask_again();
extern void network_retry_choice(void);
extern void network_quit_ask();
extern void network_quit_choice(void);
extern void lobby_disconnect_poll();
extern void lobby_login_start();
extern void task_set_next(s8 *);

/* 0x3466F0 */
void network_lost_button(void) {
    if (pads_pressed(3U, 0, 0) & 0xFFFF & 0x2000) {
        sound_play(0x126, 0);
        if (lobby_socket_state(&D_01DDFE80) > 0) {
            g_lobby_socket = &D_01DDFE80;
            g_lobby_server = D_003D4200;
            g_network_socket = D_01DE00E0;
            task_set_with_next((s32)lobby_disconnect_poll, (s32)network_lost_close_lobby);
            return;
        }
        task_set_next((s8 *)network_lost_close_lobby);
    }
}

/* 0x3468F0 */
void network_server_closed_button(void) {
    if (pads_pressed(3U, 0, 0) & 0xFFFF & 0x2000) {
        task_set_next((s8 *)network_retry_ask_connected);
    }
}

/* 0x346970 */
void network_line_cut_button(void) {
    if (pads_pressed(3U, 0, 0) & 0xFFFF & 0x2000) {
        sound_play(0x126, 0);
        task_set_next((s8 *)network_sockets_close);
    }
}

/* 0x346A70 */
void network_retry_choice(void) {
    s32 temp_s0;

    temp_s0 = pads_pressed(3U, 0, 0) & 0xFFFF;
    if (temp_s0 & 0xA0) {
        sound_play(0x125, 0);
        g_network_cursor = !g_network_cursor;
    }
    if (temp_s0 & 0x2000) {
        if (g_network_cursor == 0) {
            sound_play(0x126, 0);
            task_set_next((s8 *)lobby_login_start);
        } else {
            sound_play(0x13E, 0);
            task_set_next((s8 *)network_quit_ask);
        }
    }
}

/* 0x346B70 */
void network_quit_choice(void) {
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
            task_set_next((s8 *)network_retry_ask_again);
        }
    }
}
