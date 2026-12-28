/* 0x346000-0x346FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 g_task_count;
extern s32 g_network_interface;
extern s32 g_network_cursor;
extern s8 *g_network_socket;
extern s8 *g_lobby_socket;
extern s8 *g_lobby_server;
extern s8 D_003D4310[];
extern s8 D_003D4420[];
extern s8 D_01DDFF04[];
extern s8 D_01DDFF88[];
extern s8 D_01DE00E0[];
extern s8 D_01DE1158[];
extern s8 D_01DE21D0[];
extern s8 D_01DE3248[];

extern s32 task_set_with_next(s8 *, s8 *);
extern s32 network_message_picture_load(s32);
extern s32 network_draw_task_set(s8 *, s32);
extern s32 lobby_socket_state(s8 *);
extern s32 func_00221740(s32);
extern s32 func_00221870(s32);
extern s32 func_00221A58(s32);
extern s32 func_00224050(s8 *);
extern s32 network_down_to_top_menu();
extern s32 task_set_next(s8 *);
extern void patch_check_start();
extern void network_message_ask();
extern void network_question_ask();
extern void network_socket_open_poll();
extern void network_socket_1_open(void);
extern void network_socket_2_open(void);
extern void network_socket_3_open(void);
extern void network_socket_4_open(void);
extern void network_interface_down(void);
extern void network_interface_down_wait();
extern void network_sockets_close(void);
extern void network_close_wait(void);
extern void network_close_done();
extern void network_login_again(void);
extern void network_lost_close_lobby(void);
extern void network_lost_close_room(void);
extern void network_server_closed_message(void);
extern void network_server_closed_button();
extern void network_line_cut_message(void);
extern void network_line_cut_button();
extern void network_retry_ask_connected();
extern void network_retry_ask_again(void);
extern void network_retry_choice();
extern void network_quit_ask(void);
extern void network_quit_choice();
extern void lobby_disconnect_poll();
extern void lobby_login_start();

/* 0x346100 */
void network_socket_1_open(void) {
    g_network_socket = D_01DE00E0;
    task_set_with_next((s8 *)network_socket_open_poll, (s8 *)network_socket_2_open);
}

/* 0x346130 */
void network_socket_2_open(void) {
    g_network_socket = D_01DE1158;
    task_set_with_next((s8 *)network_socket_open_poll, (s8 *)network_socket_3_open);
}

/* 0x346160 */
void network_socket_3_open(void) {
    g_network_socket = D_01DE21D0;
    task_set_with_next((s8 *)network_socket_open_poll, (s8 *)network_socket_4_open);
}

/* 0x346190 */
void network_socket_4_open(void) {
    g_network_socket = D_01DE3248;
    task_set_with_next((s8 *)network_socket_open_poll, (s8 *)patch_check_start);
}

/* 0x3463D0 */
void network_interface_down(void) {
    if (func_00221870(g_network_interface) == 0) {
        network_down_to_top_menu();
        return;
    }
    task_set_next((s8 *)network_interface_down_wait);
}

/* 0x3464B0 */
void network_sockets_close(void) {
    func_00224050(D_01DE00E0);
    func_00224050(D_01DE1158);
    func_00224050(D_01DE21D0);
    func_00224050(D_01DE3248);
    if ((u32)(func_00221A58(g_network_interface) - 7) < 2U) {
        task_set_next((s8 *)network_close_done);
        return;
    }
    func_00221740(g_network_interface);
    task_set_next((s8 *)network_close_wait);
}

/* 0x346540 */
void network_close_wait(void) {
    if (func_00221A58(g_network_interface) == 6) {
        func_00221870(g_network_interface);
        task_set_next((s8 *)network_close_done);
    }
}

/* 0x346600 */
void network_login_again(void) {
    task_set_next((s8 *)lobby_login_start);
}

/* 0x3467A0 */
void network_lost_close_lobby(void) {
    if (lobby_socket_state(D_01DDFF04) > 0) {
        g_lobby_socket = D_01DDFF04;
        g_lobby_server = D_003D4310;
        g_network_socket = D_01DE1158;
        task_set_with_next((s8 *)lobby_disconnect_poll, (s8 *)network_lost_close_room);
        return;
    }
    task_set_next((s8 *)network_lost_close_room);
}

/* 0x346820 */
void network_lost_close_room(void) {
    if (lobby_socket_state(D_01DDFF04) > 0) {
        g_lobby_socket = D_01DDFF88;
        g_lobby_server = D_003D4420;
        g_network_socket = D_01DE21D0;
        task_set_with_next((s8 *)lobby_disconnect_poll, (s8 *)network_retry_ask_connected);
        return;
    }
    task_set_next((s8 *)network_retry_ask_connected);
}

/* 0x3468A0 */
void network_server_closed_message(void) {
    network_message_picture_load(0xD);
    network_draw_task_set((s8 *)network_message_ask, 1);
    g_task_count = 0x3C;
    task_set_next((s8 *)network_server_closed_button);
}

/* 0x346930 */
void network_line_cut_message(void) {
    network_message_picture_load(0x49);
    network_draw_task_set((s8 *)network_message_ask, 1);
    task_set_next((s8 *)network_line_cut_button);
}

/* 0x346A30 */
void network_retry_ask_again(void) {
    network_message_picture_load(0x20);
    network_draw_task_set((s8 *)network_question_ask, 1);
    g_network_cursor = 0;
    task_set_next((s8 *)network_retry_choice);
}

/* 0x346B20 */
void network_quit_ask(void) {
    g_network_cursor = 1;
    network_message_picture_load(0x19);
    network_draw_task_set((s8 *)network_question_ask, 1);
    task_set_next((s8 *)network_quit_choice);
}
