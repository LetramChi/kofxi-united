/* 0x347000-0x347FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s8 c[16];
    s8 d[12];
    s32 e;
    s8 f[8];
} B_3472F0;

extern s32 g_lobby_ids;
extern s32 g_network_state;
extern s32 g_lobby_socket;
extern s32 D_01DDEAC0;
extern s32 D_01DDEAC8;
extern s32 g_network_cursor;
extern s32 g_network_area;
extern s32 g_task_shared;
extern s8 D_00405200[];
extern s8 D_01C0A020[];
extern s8 D_01C0A040[];
extern s8 D_01DDFE7B;
extern s8 g_lobby_packet[];
extern u16 D_003D4C58[];
extern u16 D_01DDFE72;
extern u8 D_01DFBEA9;
extern void (*next_task)(void);
extern volatile u16 g_task_wait;

extern s32 task_set_with_next(s8 *, s8 *);
extern s32 network_draw_task_set(s8 *, s32);
extern s32 glyphs_from_sjis(s32, s32);
extern s32 func_002110C0(void);
extern s32 network_draw_tasks_end();
extern s32 network_lists_clear();
extern s32 network_slide_in_then(s8 *);
extern s32 lobby_connection_state(void);
extern s32 memcpy(s32, s8 *, s32);
extern s8 *strcpy(s8 *, s8 *);
extern void *memset(void *, s32, u32);
extern void network_login_start();
extern void glyph_large_draw(s32, s32, s32, s32, s32, s32);
extern void func_0020F5B0(s32);
extern void lobby_packet_send(s32, s32, void *, s32);
extern void func_0021E2A8(s32, s8 *, s8 *);
extern void network_background_draw();
extern void network_state_wait_change(s32 (*)(void), s32, s32, s32);
extern void network_failure(s32);
extern void lobby_disconnect_poll(void);
extern void lobby_reply_wait(void);
extern void lobby_reply_wait_then(void (*)(void));
extern void lobby_login_start(void);
extern void lobby_connect_login_server();
extern void lobby_login_send(void);
extern void lobby_ids_ask(void);
extern void lobby_ids_received(void);
extern void lobby_id_menu_open(void);
extern void lobby_notice_message(void);
extern void keyboard_letters_draw(s32);
extern void lobby_id_menu();
extern void lobby_id_menu_draw();
extern void lobby_area_full_message(void);
extern void room_search_start(void);
extern void automatch_start(void);
extern void task_set_next(void (*)(void));

/* 0x347010 */
void lobby_disconnect_poll(void) {
    s32 r = lobby_connection_state();
    switch (r) {
    case 1:
        func_0020F5B0(g_lobby_socket);
        network_state_wait_change(lobby_connection_state, r, 6000, 6);
        break;
    case 0:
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

/* 0x3470C0 */
void lobby_reply_wait(void) {
    if (D_01DDEAC0) {
        switch (D_01DDEAC8) {
        case 3:
            if (D_01DDFE7B) {
                if (D_01DDFE72 == 0x4221) {
                    task_set_next(lobby_notice_message);
                    return;
                    return;
                }
                if (D_01DDFE72 == 0x3131) {
                    task_set_next(lobby_area_full_message);
                    return;
                }
                if (D_01DDFE72 == 0x1121) {
                    if (g_network_area && D_01DFBEA9) {
                        task_set_next(automatch_start);
                    } else {
                        task_set_next(room_search_start);
                    }
                    return;
                }
                network_failure(15);
                return;
            }
            if (D_01DDFE72 == 0x1121) {
                g_network_state = 0x10000;
            }
            task_set_next(next_task);
            break;

        case -2:
            network_failure(13);
            break;

        case -1:

        case 5:
            network_failure(15);
        }
    }

    g_task_wait--;
    if (g_task_wait == 0) {
        network_failure(13);
    }
}

/* 0x347280 */
void lobby_login_start(void) {
    task_set_with_next((s8 *)network_login_start, (s8 *)lobby_connect_login_server);
}

/* 0x3472F0 */
void lobby_login_send(void) {
    B_3472F0 b;
    memset(&b, 0, 0x30);
    b.a = 17;
    b.b = 1;
    strcpy(b.c, D_01C0A040);
    func_0021E2A8(func_002110C0(), b.d, D_01C0A020);
    b.e = 4;
    strcpy(b.f, D_00405200);
    lobby_packet_send(g_lobby_socket, 0x4010, &b, 0x30);
    lobby_reply_wait_then(lobby_ids_ask);
}

/* 0x347410 */
void lobby_ids_received(void) {
    s32 temp_v0;
    s32 var_s2;
    s8 *var_s1;
    s32 var_s0;

    g_network_cursor = 0;
    var_s1 = g_lobby_packet;
    network_lists_clear();
    var_s2 = 0;
    var_s0 = 0;
    do {
        memcpy(g_lobby_ids + var_s0, var_s1 + 0x104, 0x20);
        memcpy(g_lobby_ids + var_s0 + 0x20, var_s1 + 0x124, 0x20);
        temp_v0 = g_lobby_ids + var_s0;
        glyphs_from_sjis(temp_v0 + 0x40, temp_v0 + 0x20);
        var_s2 += 1;
        var_s1 += 0xA4;
        var_s0 += 0x60;
    } while (var_s2 < 5);
    network_draw_tasks_end();
    network_draw_task_set((s8 *)network_background_draw, 0);
    network_draw_task_set((s8 *)lobby_id_menu_draw, 1);
    network_slide_in_then((s8 *)lobby_id_menu);
}

/* 0x3474F0 */
void lobby_id_menu_open(void) {
    g_network_cursor = g_task_shared;
    network_draw_tasks_end();
    network_draw_task_set((s8 *)network_background_draw, 0);
    network_draw_task_set((s8 *)lobby_id_menu_draw, 1);
    network_slide_in_then((s8 *)lobby_id_menu);
}

/* 0x3476E0 */
void keyboard_letters_draw(s32 n) {
    s32 i, j, v = D_003D4C58[n];
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            glyph_large_draw(j * 32 + 0xD0, i * 32 + 0x80, 0x80, 0x80, 0x80, v);
            v++;
        }
    }
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            glyph_large_draw(j * 32 + 0x190, i * 32 + 0x80, 0x80, 0x80, 0x80, v);
            v++;
        }
    }
}
