/* 0x34F000-0x34FFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} PG_33F2C0;

extern s32 g_fade_level;
extern s32 g_lobby_socket;
extern s32 g_network_page;
extern s32 g_lobby_id;
extern s32 D_01DFBE70;
extern s8 D_004052C0[];

extern s32 scePrintf(s8 *, ...);
extern s32 sound_play(s32, s32);
extern s32 pads_pressed(s32, s32, s32);
extern s32 network_message_picture_load(s32);
extern s32 network_draw_task_set(s8 *, s32);
extern s32 task_set_next(s8 *);
extern void *memset(void *, s32, u32);
extern void lobby_packet_send(s32, s32, void *, s32);
extern void network_message_ask();
extern void lobby_reply_wait_then(void (*)(void));
extern void room_list_ask_first();
extern void room_search_start(void);
extern void room_search_ask(void);
extern void room_search_received(void);
extern void room_none_message(void);
extern void room_refused_message(void);
extern void room_gone_message(void);
extern void room_message_button(void);
extern void automatch_start(void);
extern void automatch_ask(void);
extern void automatch_ask_page(void);
extern void automatch_received(void);
extern void automatch_ask_page_2(void);
extern void automatch_received_2(void);

/* 0x34F340 */
void room_search_start(void) {
    g_network_page = 0;
    task_set_next((s8 *)room_search_ask);
}

/* 0x34F360 */
void room_search_ask(void) {
    PG_33F2C0 b;
    memset(&b, 0, 12);
    b.a = g_lobby_id;
    b.b = 1;
    b.c = 20;
    lobby_packet_send(g_lobby_socket, 0x1410, &b, 12);
    lobby_reply_wait_then(room_search_received);
}

/* 0x34F560 */
void room_none_message(void) {
    g_fade_level = 0;
    network_message_picture_load(0x1E);
    network_draw_task_set((s8 *)network_message_ask, 1);
    task_set_next((s8 *)room_message_button);
}

/* 0x34F5A0 */
void room_refused_message(void) {
    g_fade_level = 0;
    network_message_picture_load(0x48);
    network_draw_task_set((s8 *)network_message_ask, 1);
    task_set_next((s8 *)room_message_button);
}

/* 0x34F5E0 */
void room_gone_message(void) {
    g_fade_level = 0;
    network_message_picture_load(0x1F);
    network_draw_task_set((s8 *)network_message_ask, 1);
    task_set_next((s8 *)room_message_button);
}

/* 0x34F620 */
void room_message_button(void) {
    if (pads_pressed(3, 0, 0x2000) != 0) {
        sound_play(0x126, 0);
        task_set_next((s8 *)room_list_ask_first);
    }
}

/* 0x34F670 */
void automatch_start(void) {
    D_01DFBE70 = 0;
    task_set_next((s8 *)automatch_ask);
}

/* 0x34F690 */
void automatch_ask(void) {
    PG_33F2C0 b;
    scePrintf(D_004052C0, D_01DFBE70);
    g_network_page = 0;
    memset(&b, 0, 12);
    b.a = g_lobby_id;
    b.b = 1;
    b.c = 20;
    lobby_packet_send(g_lobby_socket, 0x1410, &b, 12);
    lobby_reply_wait_then(automatch_received);
}

/* 0x34F710 */
void automatch_ask_page(void) {
    PG_33F2C0 b;
    memset(&b, 0, 12);
    b.a = g_lobby_id;
    b.b = g_network_page * 20 + 1;
    b.c = 20;
    lobby_packet_send(g_lobby_socket, 0x1410, &b, 12);
    lobby_reply_wait_then(automatch_received);
}

/* 0x34FC60 */
void automatch_ask_page_2(void) {
    PG_33F2C0 b;
    memset(&b, 0, 12);
    b.a = g_lobby_id;
    b.b = g_network_page * 20 + 1;
    b.c = 20;
    lobby_packet_send(g_lobby_socket, 0x1410, &b, 12);
    lobby_reply_wait_then(automatch_received_2);
}
