/* 0x346000-0x346FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 *g_network_socket;
extern s32 g_network_interface;
extern s32 g_network_cursor;
extern s8 *g_lobby_socket;
extern u32 g_task_count;

extern s32 task_set_with_next(s8 *, s8 *);
extern s32 func_00221740(s32);
extern s32 func_00221A58(s32);
extern s32 func_002245E8(s32 *);
extern s32 func_00225EE8(void);
extern s32 network_connected(void);
extern s8 lobby_socket_state(s8 *);
extern u16 pads_pressed(s32, s32, s32);
extern void sound_play(s32, s32);
extern void network_modules_unload(void);
extern void network_message_picture_load(s32);
extern void network_draw_task_set(void (*)(void), s32);
extern void network_logout_start();
extern void func_00225ED8(void);
extern void network_message_ask(void);
extern void network_question_ask(void);
extern void network_top_menu_open_slide(void);
extern void network_socket_state(void);
extern void network_failure_message(void);
extern void network_failure_button(void);
extern void network_interface_up_wait(void);
extern void network_interface_down(void);
extern void network_down_to_top_menu(void);
extern void network_logout_and_close(void);
extern void network_sockets_close();
extern void network_close_done(void);
extern void network_logout_and_login(void);
extern void network_login_again();
extern void network_line_cut_message(void);
extern void network_retry_ask_connected(void);
extern void network_retry_choice(void);
extern void network_failure_hook_none(void);
extern void lobby_connection_state(void);
extern void task_set_next(void (*)(void));

/* 0x346040 */
void network_socket_state(void) {
    func_002245E8(g_network_socket);
}

/* 0x3461C0 */
void network_failure_message(void) {
    s32 r;
    r = func_00225EE8();
    func_00225ED8();
    (*(u32 *)(s32)&g_task_count)++;
    if (r != 0 || *(u32 *)(s32)&g_task_count >= 60) {
        switch (r) {
        case -20000:
        case -20001:
            network_message_picture_load(8);
            break;
        case -20002:
            network_message_picture_load(0x3C);
            break;
        case -20003:
            network_message_picture_load(0x3A);
            break;
        case -20004:
            network_message_picture_load(6);
            break;
        default:
            network_message_picture_load(8);
            break;
        }
        network_draw_task_set(network_message_ask, 1);
        task_set_next(network_failure_button);
    }
}

/* 0x3462C0 */
void network_failure_button(void) {
    if (pads_pressed(3, 0, 0x2000)) {
        sound_play(0x126, 0);
        switch (func_00221A58(g_network_interface)) {
        case 0:
        case 7:
        case 8:
            network_down_to_top_menu();
            break;
        case 6:
            network_interface_down();
            break;
        default:
            if (func_00221740(g_network_interface) == 0) {
                network_interface_down();
            } else {
                task_set_next(network_interface_up_wait);
            }
        }
    }
}

/* 0x346490 */
void network_logout_and_close(void) {
    task_set_with_next((s8 *)network_logout_start, (s8 *)network_sockets_close);
}

/* 0x346590 */
void network_close_done(void) {
    s32 r = func_00221A58(g_network_interface);
    if (!((r != 8) && (r != 7))) {
        network_modules_unload();
        task_set_next(network_top_menu_open_slide);
    }
}

/* 0x3465E0 */
void network_logout_and_login(void) {
    task_set_with_next((s8 *)network_logout_start, (s8 *)network_login_again);
}

/* 0x3469C0 */
void network_retry_ask_connected(void) {
    if (network_connected()) {
        task_set_next(network_line_cut_message);
        return;
    }
    network_message_picture_load(0x20);
    network_draw_task_set(network_question_ask, 1);
    g_network_cursor = 0;
    task_set_next(network_retry_choice);
}

/* 0x346F10 */
void network_failure_hook_none(void) {
}

/* 0x346F20 */
void lobby_connection_state(void) {
    lobby_socket_state(g_lobby_socket);
}
