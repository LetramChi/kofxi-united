/* 0x348000-0x348FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 on;
    s8 r[0x5F];
} Q_3480E0;
typedef struct {
    s32 on;
    s32 b;
    s8 name[32];
} R_348830;

extern Q_3480E0 *g_lobby_ids;
extern R_348830 *g_lobby_areas;
extern s32 D_003D64A0[];
extern s32 D_01DDEAB0;
extern s32 g_network_cursor;
extern s32 g_network_area;
extern s32 g_lobby_packet[];
extern s32 g_task_shared;
extern s32 D_01DFBE84;
extern s8 *g_network_socket;
extern s8 *g_lobby_socket;
extern s8 *g_lobby_server;
extern s8 D_003D4310[];
extern s8 D_003D4AA0[];
extern s8 D_003D58D0[];
extern s8 D_003D5900[];
extern s8 D_01DDFF04[];
extern s8 D_01DE1158[];
extern u8 g_own_level_free;
extern u8 g_own_level;
extern u8 D_01DFBEA8;
extern u8 D_01DFBEA9;
extern u8 D_01DFBEAA;
extern u8 D_01DFBEAB;
extern u8 game_mode;

extern s32 task_set_with_next(s8 *, s8 *);
extern s32 network_draw_task_set(s8 *, s32);
extern u16 pads_pressed(s32, s32, s32);
extern u8 menu_cursor_by_links(void *, u8, u16);
extern u8 menu_cursor_up_down_wrap(s32, u8, u16);
extern void sound_play(s32, s32);
extern void network_relogin_start();
extern void card_save_start(void);
extern void card_load_start(void);
extern void network_background_draw();
extern void network_slide_out_then(void (*)(void));
extern void network_return_tasks_set(void (*)(void), void (*)(void));
extern void lobby_connect_poll();
extern void lobby_id_menu_open(void);
extern void keyboard_open(void);
extern void lobby_id_delete_ask(void);
extern void lobby_id_menu_quit_ask(void);
extern void lobby_id_menu(void);
extern void lobby_id_use(void);
extern void lobby_id_register(void);
extern void lobby_relogin(void);
extern void lobby_connect_lobby_server(void);
extern void lobby_enter_send();
extern void lobby_record_received(void);
extern void lobby_top_enter(void);
extern void lobby_areas_ask(void);
extern void lobby_area_menu(void);
extern void lobby_area_enter(void);
extern void network_option_open(void);
extern void network_option_reopen(void);
extern void network_option_menu(void);
extern void network_option_leave(void);
extern void friends_menu_open(void);
extern void lobby_leave_ask(void);
extern void world_ranking_menu_open(void);
extern void history_area_enter(void);
extern void task_set_next(void (*)(void));

/* 0x3480E0 */
void lobby_id_menu(void) {
    u16 e = pads_pressed(3, 2, 0);
    g_network_cursor = menu_cursor_by_links(D_003D4AA0, g_network_cursor, e);
    if (e & 0x4000) {
        sound_play(0x13E, 0);
        network_slide_out_then(lobby_id_menu_quit_ask);
    }
    if (e & 0x2000) {
        sound_play(0x126, 0);
        if (g_network_cursor < 5) {
            if (g_lobby_ids[g_network_cursor].on != 'H') {
                D_01DFBE84 = 0;
                network_return_tasks_set(lobby_id_register, lobby_id_menu_open);
                g_task_shared = g_network_cursor;
                network_slide_out_then(keyboard_open);
            } else {
                network_slide_out_then(lobby_id_use);
            }
        } else if (g_network_cursor < 10) {
            if (g_lobby_ids[g_network_cursor - 5].on == 'H') {
                network_slide_out_then(lobby_id_delete_ask);
            }
        } else {
            network_slide_out_then(lobby_id_menu_quit_ask);
        }
    }
}

/* 0x348550 */
void lobby_relogin(void) {
    network_draw_task_set((s8 *)network_background_draw, 0);
    task_set_with_next((s8 *)network_relogin_start, (s8 *)lobby_connect_lobby_server);
}

/* 0x348590 */
void lobby_connect_lobby_server(void) {
    g_lobby_socket = D_01DDFF04;
    g_lobby_server = D_003D4310;
    g_network_socket = D_01DE1158;
    task_set_with_next((s8 *)lobby_connect_poll, (s8 *)lobby_enter_send);
}

/* 0x3486D0 */
void lobby_record_received(void) {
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
    task_set_next(lobby_top_enter);
}

/* 0x348960 */
void lobby_area_menu(void) {
    u16 k = pads_pressed(3, 2, 0);
    s8 *t;
    u8 i = g_network_area + 4;
    t = D_003D58D0;
    if (g_lobby_areas[5].on) {
        t = D_003D5900;
    }
    g_network_area = menu_cursor_by_links(t, i, k) - 4;
    if (k & 0x4000) {
        sound_play(0x13E, 0);
        network_slide_out_then(lobby_leave_ask);
        return;
    }
    if (k & 0x2000) {
        if (g_network_area < 0) {
            sound_play(0x126, 0);
            if (g_network_area == (-4)) {
                network_slide_out_then(network_option_open);
            }
            if ((-3) == g_network_area) {
                network_slide_out_then(world_ranking_menu_open);
            }
            if (g_network_area == (-2)) {
                network_slide_out_then(history_area_enter);
            }
            if (g_network_area == (-1)) {
                network_slide_out_then(lobby_leave_ask);
            }
            return;
        }
        if ((*(g_network_area + g_lobby_areas)).on) {
            sound_play(0x126, 0);
            network_slide_out_then(lobby_area_enter);
        }
        return;
    }
}

/* 0x348DF0 */
void network_option_menu(void) {
    u16 e = (u16)pads_pressed(3, 2, 0);
    if (D_01DFBEA9) {
        g_network_cursor = menu_cursor_up_down_wrap(7, g_network_cursor, e);
    } else {
        g_network_cursor = D_003D64A0[menu_cursor_up_down_wrap(7, g_network_cursor, e)];
    }
    if (e & 0x20) {
        switch (g_network_cursor) {
        case 0:
            sound_play(0x125, 0);
            D_01DFBEA9 = D_01DFBEA9 == 2 ? 0 : D_01DFBEA9 + 1;
            break;
        case 1:
            sound_play(0x125, 0);
            D_01DFBEA8 = D_01DFBEA8 == 4 ? 0 : D_01DFBEA8 + 1;
            break;
        case 2:
            sound_play(0x125, 0);
            D_01DFBEAA = D_01DFBEAA == 2 ? 0 : D_01DFBEAA + 1;
            break;
        case 3:
            sound_play(0x125, 0);
            D_01DFBEAB = D_01DFBEAB == 3 ? 0 : D_01DFBEAB + 1;
            break;
        }
    } else if (e & 0x80) {
        switch (g_network_cursor) {
        case 0:
            sound_play(0x125, 0);
            D_01DFBEA9 = D_01DFBEA9 == 0 ? 2 : D_01DFBEA9 - 1;
            break;
        case 1:
            sound_play(0x125, 0);
            D_01DFBEA8 = D_01DFBEA8 == 0 ? 4 : D_01DFBEA8 - 1;
            break;
        case 2:
            sound_play(0x125, 0);
            D_01DFBEAA = D_01DFBEAA == 0 ? 2 : D_01DFBEAA - 1;
            break;
        case 3:
            sound_play(0x125, 0);
            D_01DFBEAB = D_01DFBEAB == 0 ? 3 : D_01DFBEAB - 1;
            break;
        }
    }
    if (e & 0x4000) {
        sound_play(0x13E, 0);
        network_slide_out_then(lobby_areas_ask);
    } else if (e & 0x2000) {
        switch (g_network_cursor) {
        case 4:
            sound_play(0x126, 0);
            network_slide_out_then(friends_menu_open);
            break;
        case 5:
            sound_play(0x126, 0);
            game_mode = 15;
            network_return_tasks_set(card_save_start, network_option_reopen);
            network_slide_out_then(network_option_leave);
            break;
        case 6:
            sound_play(0x126, 0);
            game_mode = 15;
            network_return_tasks_set(card_load_start, network_option_reopen);
            network_slide_out_then(network_option_leave);
            break;
        }
    }
}
