/* 0x34D000-0x34DFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 name[0x44];
    s8 b[0x42];
    s8 c[0x42];
} R_34D390;
typedef struct {
    s8 name[0x20];
    s8 what[16];
} B_3485E0;
typedef struct {
    s32 a;
    s32 b;
    s8 c[8];
} B_348740;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} N_312490;
typedef struct {
    s32 n;
    s8 name[0x20];
    s8 what[8];
} B_34CE40;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s8 n[0x44];
    s8 m[0x8C];
    s32 v;
    s8 r[0x29C];
} B_34DCE0;
typedef struct {
    s32 a;
    s32 b;
    s8 c[4];
    s32 v;
    s32 d;
    s8 n[0x40];
} B_34DDD0;

extern R_34D390 *g_history;
extern s32 g_room;
extern s32 g_network_state;
extern s32 D_009E95A0;
extern s32 D_009E95A4;
extern s32 D_009E95A8;
extern s32 D_009E95AC;
extern s32 D_01DDEAB0;
extern s32 g_lobby_socket;
extern s32 D_01DDFE50;
extern s32 g_network_page;
extern s32 g_network_cursor;
extern s32 g_lobby_id;
extern s32 D_01DEDD88;
extern s32 g_network_area;
extern s32 g_lobby_packet[];
extern s8 D_003D8E30[];
extern s8 D_003D8F60[];
extern s8 D_003D8FD0[];
extern s8 D_003D9050[];
extern s8 D_004050C0[];
extern s8 D_00405200[];
extern s8 D_00405260[];
extern s8 D_00405280[];
extern s8 g_own_name[];
extern s8 D_01DEDDA0[];
extern u16 D_003D9080;
extern u8 g_own_level_free;
extern u8 g_own_level;
extern u8 D_01DE4308;
extern u8 D_01DE4318[];
extern u8 D_01DFBEA8;
extern u8 D_01DFBEA9;
extern u8 D_01DFBEAA;

extern s32 pads_pressed(s32, s32, s32);
extern s32 network_match_ranked(void);
extern s8 *strcpy(s8 *, s8 *);
extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void scePrintf(s8 *, ...);
extern void sound_play(s32, s32);
extern void network_message_picture_load(s32);
extern void network_draw_task_set(void (*)(void), s32);
extern void menu_layer_lists_reset(void);
extern void menu_text_transition_set(s32, s32);
extern void glyphs_small_draw(s32, s32, void *);
extern void glyphs_small_draw_right(s32, s32, s32, void *);
extern void layout_draw(void *, void *);
extern void layout_draw_repeated(s32, s32, s32, void *, void *);
extern void menu_choices_draw(s32, void *, void *);
extern void lobby_packet_send(s32, s32, void *, s32);
extern void network_slide_out_then(void (*)(void));
extern void network_return_tasks_set(void (*)(void), void (*)(void));
extern void network_return_tasks_run(void);
extern void network_question_ask(void);
extern void lobby_disconnect_poll(void);
extern void lobby_reply_wait_then(void (*)(void));
extern void history_ask(void);
extern void history_input(void);
extern void history_draw(void);
extern void history_back_to_lobby(void);
extern void rematch_enter_send(void);
extern void rematch_entered(void);
extern void rematch_record_ask(void);
extern void rematch_record_received(void);
extern void rematch_top_enter(void);
extern void rematch_continue_ask(void);
extern void rematch_continue_answer(void);
extern void rematch_areas_ask(void);
extern void rematch_areas_received(void);
extern void rematch_room_enter_send(void);
extern void rematch_to_room_list(void);
extern void room_create_send(void);
extern void match_result_send(void);
extern void match_result_reply_wait(void);
extern void automatch_start(void);
extern void challenge_send_and_wait(void);
extern void task_set_next(void (*)(void));

/* 0x34D2A0 */
void history_input(void) {
    s32 e;
    e = (u16)pads_pressed(3, 0, 0);
    if (e & 0x4000) {
        sound_play(0x13E, 0);
        network_return_tasks_set(lobby_disconnect_poll, history_back_to_lobby);
        network_slide_out_then(network_return_tasks_run);
    } else if (e & 0x200) {
        sound_play(0x125, 0);
        g_network_page = g_network_page == 4 ? 0 : g_network_page + 1;
        task_set_next(history_ask);
    } else if (e & 0x100) {
        sound_play(0x125, 0);
        g_network_page = g_network_page == 0 ? 4 : g_network_page - 1;
        task_set_next(history_ask);
    }
}

/* 0x34D390 */
void history_draw(void) {
    s32 i;
    menu_layer_lists_reset();
    layout_draw(D_003D8E30, D_003D8F60);
    menu_choices_draw(g_network_page, D_003D8E30, D_003D8FD0);
    layout_draw_repeated(20, 0, 16, D_003D8E30, D_003D9050);
    menu_text_transition_set(5, 0);
    for (i = 0; i < 20; i++) {
        if (g_history[i].name[0]) {
            glyphs_small_draw(0x60, 0x68 + i * 16, g_history[i].b);
            glyphs_small_draw_right(9, 0x190, 0x68 + i * 16, g_history[i].c);
        }
    }
}

/* 0x34D5E0 */
void rematch_enter_send(void) {
    B_3485E0 b;
    memset(&b, 0, 0x28);
    memcpy(b.name, D_01DEDDA0, 0x20);
    strcpy(b.what, D_00405200);
    lobby_packet_send(g_lobby_socket, 0x3010, &b, 0x28);
    lobby_reply_wait_then(rematch_entered);
}

/* 0x34D670 */
void rematch_record_ask(void) {
    s8 b[0x20];
    memcpy(b, D_01DEDDA0, 0x20);
    lobby_packet_send(g_lobby_socket, 0x3520, b, 0x20);
    lobby_reply_wait_then(rematch_record_received);
}

/* 0x34D6C0 */
void rematch_record_received(void) {
    s32 *z = (s32 *)(s32)g_lobby_packet;
    D_01DDEAB0 = z[23];
    g_own_level = z[24];
    g_own_level_free = z[22];
    if (g_own_level <= 0) {
        g_own_level = 1;
    }
    if (g_own_level >= 100) {
        g_own_level = 99;
    }
    task_set_next(rematch_top_enter);
}

/* 0x34D730 */
void rematch_top_enter(void) {
    B_348740 b;
    memset(&b, 0, 16);
    b.a = D_01DEDD88;
    b.b = 0;
    strcpy(b.c, D_004050C0);
    g_lobby_id = D_01DEDD88;
    lobby_packet_send(g_lobby_socket, 0x3130, &b, 16);
    lobby_reply_wait_then(rematch_continue_ask);
}

/* 0x34D7B0 */
void rematch_continue_ask(void) {
    if (D_01DDFE50 <= 2) {
        task_set_next(rematch_areas_ask);
        return;
    }
    g_network_cursor = 1;
    network_message_picture_load(0x21);
    network_draw_task_set(network_question_ask, 1);
    task_set_next(rematch_continue_answer);
}

/* 0x34D910 */
void rematch_areas_ask(void) {
    N_312490 b;
    memset(&b, 0, 16);
    b.c = 0;
    b.a = g_lobby_id;
    b.b = 2;
    b.d = 6;
    lobby_packet_send(g_lobby_socket, 0x3120, &b, 16);
    lobby_reply_wait_then(rematch_areas_received);
}

/* 0x34DBF0 */
void rematch_room_enter_send(void) {
    B_34CE40 b;
    memset(&b, 0, 0x2C);
    b.n = g_lobby_id;
    memcpy(b.name, D_01DEDDA0, 0x20);
    strcpy(b.what, D_00405200);
    lobby_packet_send(g_lobby_socket, 0x1010, &b, 0x2C);
    if (D_01DDFE50 > 2) {
        if (D_01DFBEA9 && g_network_area) {
            lobby_reply_wait_then(automatch_start);
        } else {
            lobby_reply_wait_then(room_create_send);
        }
    } else {
        lobby_reply_wait_then(rematch_to_room_list);
    }
}

/* 0x34DCE0 */
void room_create_send(void) {
    B_34DCE0 b;
    s32 v;
    u8 k = g_network_area == 0 ? g_own_level_free : g_own_level;
    memset(&b, 0, 0x37C);
    v = 0;
    v += D_01DFBEAA;
    v <<= 8;
    v += k;
    v <<= 8;
    v += D_01DFBEA9;
    v <<= 8;
    v += D_01DFBEA8;
    b.a = 1;
    b.b = 0;
    b.c = 0;
    D_01DE4308 = D_01DFBEA8;
    b.v = v;
    strcpy(b.n, D_004050C0);
    strcpy(b.m, g_own_name);
    lobby_packet_send(g_lobby_socket, 0x1110, &b, 0x37C);
    lobby_reply_wait_then(challenge_send_and_wait);
}

/* 0x34DDD0 */
void match_result_send(void) {
    B_34DDD0 b;
    s32 v;
    if (g_network_area == 4) {
        D_009E95A8 = 0;
    }
    v = 0;
    v += D_009E95A0;
    v += D_009E95A4;
    v += D_009E95A8;
    v += D_009E95AC;
    scePrintf(D_00405260, v);
    if (network_match_ranked() == 0) {
        v = 0;
    }
    if (D_01DDFE50 == 2) {
        v = 0;
    }
    memset(&b, 0, 0x54);
    b.a = g_room;
    b.b = D_01DDFE50;
    memset(b.c, 0, 4);
    b.v = v;
    b.d = D_003D9080;
    memset(b.n, 0, 0x40);
    D_01DE4318[4] = D_01DDFE50;
    memcpy(b.n, D_01DE4318, 10);
    scePrintf(D_00405280, D_01DE4318[0], D_01DE4318[1], D_01DE4318[2], D_01DE4318[3], D_01DE4318[4], D_01DE4318[5],
                  D_01DE4318[6], D_01DE4318[7], D_01DE4318[8], D_01DE4318[9]);
    g_network_state = 0x100000;
    lobby_packet_send(g_lobby_socket, 0x1160, &b, 0x54);
    lobby_reply_wait_then(match_result_reply_wait);
}
