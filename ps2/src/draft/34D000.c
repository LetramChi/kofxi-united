/* 0x34D000-0x34DFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 on;
    s8 a[33];
    s8 b[34];
    u16 c[33];
    u16 d[33];
} R_34D130;
typedef struct {
    s8 a[26];
    s8 b[190];
} I_34D130;
typedef struct {
    s32 a;
    s32 n;
    u8 h[0x98];
    I_34D130 it[20];
} Z_34D130;

extern R_34D130 *g_history;
extern Z_34D130 g_lobby_packet;
extern s32 g_fade_level;
extern s32 g_network_state;
extern s32 D_01DDFE50;
extern s32 g_network_draw_tasks;
extern s32 D_01DFBEB4;
extern s32 D_01DFBEB8;
extern s8 *g_network_socket;
extern s8 *g_lobby_socket;
extern s8 *g_lobby_server;
extern s8 D_003D4310[];
extern s8 D_003D4420[];
extern s8 D_00405240[];
extern s8 g_paused;
extern s8 D_01DDFF04[];
extern s8 D_01DDFF88[];
extern s8 D_01DE1158[];
extern s8 D_01DE21D0[];

extern s32 scePrintf(s8 *);
extern s32 music_stop();
extern s32 sounds_cut_all();
extern s32 game_reset();
extern s32 tasks_clear();
extern s32 task_set_with_next(s8 *, s8 *);
extern s32 screen_memory_layout(s32);
extern s32 network_menu_files_load();
extern s32 network_draw_task_set(s8 *, s32);
extern s32 network_draw_tasks_end();
extern s32 lobby_reply_wait_then(s8 *);
extern s32 njSetBackColor(s32, s32, s32);
extern void *memcpy(void *, void *, u32);
extern void victory_start_kind1();
extern void network_relogin_start();
extern void glyphs_from_ascii(u16 *, s8 *);
extern void network_background_draw();
extern void lobby_connect_poll();
extern void lobby_disconnect_poll();
extern void history_received_2(void);
extern void history_input(void);
extern void rematch_start(void);
extern void rematch_connect_lobby(void);
extern void rematch_enter_send();
extern void rematch_connect_room(void);
extern void rematch_room_enter_send();
extern void match_result_reply_wait(void);
extern void match_result_done(void);
extern void task_set_next(void *);

/* 0x34D130 */
void history_received_2(void) {
    u16 i;
    Z_34D130 *z = (Z_34D130 *)(&g_lobby_packet);
    if (z->n) {
        for (i = 0; i < z->n; i++) {
            I_34D130 *q;
            g_history[i + 10].on = 0xFF;
            q = &z->it[i + 10];
            memcpy(g_history[i + 10].a, q->a, 16);
            g_history[i + 10].a[15] = 0;
            memcpy(g_history[i + 10].b, q->b, 16);
            g_history[i + 10].b[15] = 0;
            glyphs_from_ascii(g_history[i + 10].c, g_history[i + 10].a);
            glyphs_from_ascii(g_history[i + 10].d, g_history[i + 10].b);
        }
    }
    task_set_next(history_received_2);
    history_input();
}

/* 0x34D4D0 */
void rematch_start(void) {
    scePrintf(D_00405240);
    game_reset();
    network_draw_tasks_end();
    g_paused = 0;
    tasks_clear();
    g_network_draw_tasks = 0;
    D_01DFBEB4 = 0;
    D_01DFBEB8 = 0;
    njSetBackColor(0, 0, 0);
    sounds_cut_all();
    music_stop();
    g_network_state = 0x100;
    screen_memory_layout(0);
    network_menu_files_load();
    g_fade_level = 0;
    network_draw_task_set((s8 *)network_background_draw, 0);
    task_set_with_next((s8 *)network_relogin_start, (s8 *)rematch_connect_lobby);
}

/* 0x34D590 */
void rematch_connect_lobby(void) {
    g_lobby_socket = D_01DDFF04;
    g_lobby_server = D_003D4310;
    g_network_socket = D_01DE1158;
    task_set_with_next((s8 *)lobby_connect_poll, (s8 *)rematch_enter_send);
}

/* 0x34DBA0 */
void rematch_connect_room(void) {
    g_network_state = 0x100;
    g_lobby_socket = D_01DDFF88;
    g_lobby_server = D_003D4420;
    g_network_socket = D_01DE21D0;
    task_set_with_next((s8 *)lobby_connect_poll, (s8 *)rematch_room_enter_send);
}

/* 0x34DF90 */
void match_result_reply_wait(void) {
    lobby_reply_wait_then((s8 *)match_result_done);
}

/* 0x34DFA0 */
void match_result_done(void) {
    g_network_state = 0x01000000;
    if (D_01DDFE50 == 2) {
        task_set_with_next((s8 *)lobby_disconnect_poll, (s8 *)rematch_start);
        return;
    }
    task_set_with_next((s8 *)lobby_disconnect_poll, (s8 *)victory_start_kind1);
}
