/* 0x346000-0x346FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[0x100];
    s32 a100;
    s32 a104;
    s32 a108;
    s32 a10C;
} Q_346F30;

extern Q_346F30 *g_lobby_server;
extern s32 g_network_socket;
extern s32 g_network_interface;
extern s32 D_003D41E0;
extern s32 g_lobby_socket;
extern s8 D_00405160[];
extern u16 g_task_count;
extern void (*next_task)(void);

extern s32 func_00221A58(s32);
extern s32 network_cable_connected(void);
extern s32 network_socket_state(void);
extern s32 network_interface_down();
extern s32 lobby_connection_state(void);
extern void scePrintf(s8 *, ...);
extern void network_message_picture_load(s32);
extern void network_draw_task_set(void (*)(void), s32);
extern void lobby_socket_connect(s32, s32, void *, s32, s32, s32, s32, s32, s32, s32);
extern void func_00224C60(s32, s32, s32);
extern void network_message_ask(void);
extern void network_state_wait_change(s32 (*)(void), s32, s32, s32);
extern void network_socket_open_poll(void);
extern void network_interface_up_wait(void);
extern void network_lost_message(void);
extern void network_lost_button(void);
extern void network_failure(s32);
extern void lobby_connect_poll(void);
extern void task_set_next(void (*)(void));

/* 0x346050 */
void network_socket_open_poll(void) {
    s32 r = network_socket_state();
    switch (r) {
    case 0:
    case 5:
        func_00224C60(g_network_socket, g_network_interface, D_003D41E0);
        network_state_wait_change(network_socket_state, r, 3600, 1);
        break;
    case 1:
        task_set_next(next_task);
        break;
    case -1:
        network_failure(1);
        break;
    }
}

/* 0x346390 */
void network_interface_up_wait(void) {
    if (func_00221A58(g_network_interface) == 6) {
        network_interface_down();
    }
}

/* 0x346610 */
void network_lost_message(void) {
    u16 r;
    scePrintf(D_00405160);
    r = g_task_count;
    if (network_cable_connected() == 0) {
        r = 16;
    }
    if (r == 2) {
        network_message_picture_load(3);
    } else if (r == 15) {
        network_message_picture_load(2);
    } else if (r == 16) {
        network_message_picture_load(0x3B);
    } else if (r == 13) {
        network_message_picture_load(1);
    } else {
        network_message_picture_load(13);
    }
    network_draw_task_set(network_message_ask, 1);
    g_task_count = 120;
    task_set_next(network_lost_button);
}

/* 0x346F30 */
void lobby_connect_poll(void) {
    s32 r = lobby_connection_state();
    switch (r) {
    case 0:
        lobby_socket_connect(g_lobby_socket, g_network_socket, g_lobby_server, g_lobby_server->a100, g_lobby_server->a104, 0xB4, g_lobby_server->a108,
                      0x400, g_lobby_server->a10C, 0x2000);
        network_state_wait_change(lobby_connection_state, r, 6000, 2);
        break;
    case 1:
        task_set_next(next_task);
        break;
    case 2:
    case 3:
    case 4:
        break;
    case -2:
        network_failure(13);
        break;
    case -1:
    case 5:
        network_failure(15);
        break;
    }
}
