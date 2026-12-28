/* 0x350000-0x350FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_match_seed;
extern s8 *g_network_socket;
extern s8 *g_lobby_socket;
extern s8 *g_lobby_server;
extern s8 D_003D4310[];
extern s8 D_003D4530[];
extern s8 D_004053B0[];
extern s8 g_sides_playing;
extern s8 D_01DDFF04[];
extern s8 D_01DE000C[];
extern s8 D_01DE1158[];
extern s8 D_01DE3248[];
extern s8 D_01DE4318[];
extern s8 D_01DE4328;
extern s8 D_01DE4329;
extern s8 D_01DE4330;
extern s8 game_mode;
extern s8 sides_in_play;
extern u16 g_task_wait;
extern u8 g_network_side;

extern s32 scePrintf(s8 *, s32);
extern s32 task_set_with_next(s8 *, s8 *);
extern s32 random_table_make();
extern s32 func_002ED2F0(s32 *, s32, s8 *, s8 *);
extern s32 network_failure();
extern s32 lobby_reply_wait_then(s8 *);
extern s32 waiting_game_begin(u8);
extern s32 memset(s8 *, s32, s32);
extern void lobby_disconnect_poll();
extern void lobby_record_ask();
extern void rematch_record_ask();
extern void waiting_game_back_to_lobby(void);
extern void room_leave_reply_wait(void);
extern void room_leave_reply_wait_2(void);
extern void lobby_back_record_ask(void);
extern void match_info_received();
extern void match_ready_reply_wait(void);
extern void match_leave_servers(void);
extern void match_leave_room_server(void);
extern void match_peer_connect();
extern void match_seed_receive(void);
extern void task_set_next(s8 *);

/* 0x350700 */
void waiting_game_back_to_lobby(void) {
    g_lobby_socket = D_01DDFF04;
    g_lobby_server = D_003D4310;
    g_network_socket = D_01DE1158;
    task_set_next((s8 *)rematch_record_ask);
}

/* 0x3507A0 */
void room_leave_reply_wait(void) {
    lobby_reply_wait_then((s8 *)match_info_received);
}

/* 0x3507E0 */
void room_leave_reply_wait_2(void) {
    lobby_reply_wait_then((s8 *)match_info_received);
}

/* 0x350810 */
void lobby_back_record_ask(void) {
    g_lobby_socket = D_01DDFF04;
    g_lobby_server = D_003D4310;
    g_network_socket = D_01DE1158;
    task_set_next((s8 *)lobby_record_ask);
}

/* 0x350940 */
void match_ready_reply_wait(void) {
    lobby_reply_wait_then((s8 *)match_leave_servers);
}

/* 0x350950 */
void match_leave_servers(void) {
    g_lobby_socket = D_01DDFF04;
    g_lobby_server = D_003D4310;
    g_network_socket = D_01DE1158;
    task_set_with_next((s8 *)lobby_disconnect_poll, (s8 *)match_leave_room_server);
}

/* 0x3509A0 */
void match_leave_room_server(void) {
    g_lobby_socket = D_01DE000C;
    g_lobby_server = D_003D4530;
    g_network_socket = D_01DE3248;
    task_set_next((s8 *)match_peer_connect);
}

/* 0x350C30 */
void match_seed_receive(void) {
    u8 sp1F;
    s32 sp18;

    if (func_002ED2F0(&g_match_seed, 4, &sp18, &sp1F) != 0) {
        scePrintf(D_004053B0, g_match_seed);
        memset(D_01DE4318, 0xFF, 0xA);
        D_01DE4330 = 0;
        D_01DE4328 = 0;
        D_01DE4329 = 0;
        game_mode = 0xD;
        random_table_make();
        sides_in_play = 3;
        g_sides_playing = 2;
        waiting_game_begin(g_network_side);
    }
    g_task_wait = (g_task_wait - 1);
    if (g_task_wait == 0) {
        network_failure(9);
    }
}
