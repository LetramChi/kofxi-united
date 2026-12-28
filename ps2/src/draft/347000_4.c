/* 0x347000-0x347FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 g_task_count;
extern s16 g_task_count2;
extern s16 D_01DFBE94;
extern s32 g_lobby_socket;
extern s8 *g_lobby_ids;
extern s8 D_003D4310[];
extern s8 g_lobby_packet[];
extern u32 D_003D4410;

extern s32 lobby_packet_send(s32, s32, s32, s32);
extern s32 lobby_reply_wait_then(s8 *);
extern s8 *strcpy(s8 *, s8 *);
extern u32 task_set_with_next(s8 *, s8 *);
extern void *memset(void *, s32, u32);
extern void network_draw_task_set(void (*)(void), s32);
extern void network_background_draw(void);
extern void network_slide_in_then(void (*)(void));
extern void lobby_disconnect_poll(void);
extern void lobby_ids_ask(void);
extern void lobby_ids_ask_again(void);
extern void lobby_ids_received();
extern void lobby_ids_received_again();
extern void keyboard_draw(void);
extern void keyboard_open(void);
extern void keyboard_input(void);
extern void lobby_server_change(void);
extern void lobby_relogin(void);

/* 0x347390 */
void lobby_ids_ask(void) {
    lobby_packet_send(g_lobby_socket, 0x4210, 0, 0);
    lobby_reply_wait_then((s8 *)lobby_ids_received);
}

/* 0x3473D0 */
void lobby_ids_ask_again(void) {
    lobby_packet_send(g_lobby_socket, 0x4210, 0, 0);
    lobby_reply_wait_then((s8 *)lobby_ids_received_again);
}

/* 0x347A30 */
void keyboard_open(void) {
    network_draw_task_set(network_background_draw, 0);
    network_draw_task_set(keyboard_draw, 1);
    g_task_count = 0;
    g_task_count2 = 0;
    D_01DFBE94 = 0;
    memset(g_lobby_ids + 0x220, 0xFF, 32);
    network_slide_in_then(keyboard_input);
}

/* 0x347DD0 */
void lobby_server_change(void) {
    u8 k8191;
    strcpy(D_003D4310, ((s8 *)((s32)g_lobby_packet)) + (k8191 = 0x40));
    D_003D4410 = *((s32 *)(((s32)g_lobby_packet) + 0x80));
    task_set_with_next(lobby_disconnect_poll, lobby_relogin);
}
