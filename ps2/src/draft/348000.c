/* 0x348000-0x348FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 n;
    s8 name[0x20];
    s8 pad[8];
} B_348250;
typedef struct {
    s8 a[0x20];
    s8 b[0x40];
} R_348250;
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
    s32 on;
    s32 b;
    s8 name[32];
} R_348830;

extern R_348250 *g_lobby_ids;
extern R_348830 *g_lobby_areas;
extern s16 g_task_count;
extern s32 g_fade_level;
extern s32 g_lobby_socket;
extern s32 g_network_cursor;
extern s32 g_lobby_id;
extern s32 D_01DEDD88;
extern s32 g_network_area;
extern s32 g_lobby_packet;
extern s8 D_003D5930[];
extern s8 D_003D5BF0[];
extern s8 D_003D5F60[];
extern s8 D_003D61F0[];
extern s8 D_003D6290[];
extern s8 D_003D6330[];
extern s8 D_003D6380[];
extern s8 D_003D63B0[];
extern s8 D_003D63E0[];
extern s8 D_003D6420[];
extern s8 D_003D6440[];
extern s8 D_004050C0[];
extern s8 D_00405200[];
extern s8 D_009E9510[];
extern s8 g_own_name[];
extern s8 D_01DEDDA0[];
extern s8 game_mode;
extern u8 D_009E94A0;
extern u8 D_01DFBEA8;
extern u8 D_01DFBEA9;
extern u8 D_01DFBEAA;
extern u8 D_01DFBEAB;

extern s32 sound_play(s32, s32);
extern s32 screen_memory_layout(s32);
extern s32 network_menu_files_load();
extern s32 network_draw_task_set(s8 *, s32);
extern s32 menu_layer_lists_reset();
extern s32 layout_draw(s8 *, s8 *);
extern s32 layout_item_draw_number(u8, s8 *, s8 *);
extern s32 layout_draw_turned(s8 *, s8 *, s32);
extern s32 layout_item_draw_number_turned(u8, s8 *, s8 *, s32);
extern s32 menu_choices_draw(s32, s8 *, s8 *);
extern s32 network_slide_in_then(s8 *);
extern s8 *strcpy(s8 *, s8 *);
extern u16 pads_pressed(u8, s32, s32);
extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void task_set_with_next(s32, s32);
extern void glyphs_from_sjis(s8 *, s8 *);
extern void lobby_packet_send(s32, s32, void *, s32);
extern void network_background_draw();
extern void network_logout_and_close();
extern void lobby_disconnect_poll();
extern void lobby_reply_wait_then(void (*)(void));
extern void lobby_id_menu_open();
extern void lobby_server_change(void);
extern void lobby_id_menu_quit_answer(void);
extern void lobby_id_use(void);
extern void lobby_enter_send(void);
extern void lobby_entered(void);
extern void lobby_record_ask(void);
extern void lobby_record_received(void);
extern void lobby_top_enter(void);
extern void lobby_areas_ask(void);
extern void lobby_areas_received(void);
extern void lobby_area_enter(void);
extern void network_option_draw(void);
extern void network_option_open(void);
extern void network_option_reopen(void);
extern void network_option_menu();
extern void lobby_room_server_set(void);
extern void task_set_next(s8 *);

/* 0x348020 */
void lobby_id_menu_quit_answer(void) {
    s32 temp_s0;

    temp_s0 = pads_pressed(3U, 0, 0) & 0xFFFF;
    if (temp_s0 & 0xA0) {
        sound_play(0x125, 0);
        g_network_cursor = !g_network_cursor;
    }
    if (temp_s0 & 0x2000) {
        if (g_network_cursor == 0) {
            sound_play(0x126, 0);
            task_set_with_next((s32)lobby_disconnect_poll, (s32)network_logout_and_close);
        } else {
            sound_play(0x13E, 0);
            task_set_next((s8 *)lobby_id_menu_open);
        }
    }
}

/* 0x348250 */
void lobby_id_use(void) {
    B_348250 b;
    D_009E94A0 = 0;
    memset(&b, 0, 0x24);
    memcpy(D_01DEDDA0, g_lobby_ids[g_network_cursor].a, 0x20);
    memcpy(g_own_name, g_lobby_ids[g_network_cursor].b, 0x20);
    glyphs_from_sjis(D_009E9510, g_own_name);
    b.n = g_network_cursor + 1;
    strcpy(b.name, g_own_name);
    lobby_packet_send(g_lobby_socket, 0x4220, &b, 0x24);
    lobby_reply_wait_then(lobby_server_change);
}

/* 0x3485E0 */
void lobby_enter_send(void) {
    B_3485E0 b;
    memset(&b, 0, 0x28);
    memcpy(b.name, D_01DEDDA0, 0x20);
    strcpy(b.what, D_00405200);
    lobby_packet_send(g_lobby_socket, 0x3010, &b, 0x28);
    lobby_reply_wait_then(lobby_entered);
}

/* 0x348650 */
void lobby_entered(void) {
    D_01DEDD88 = g_lobby_packet;
    g_network_area = 0;
    task_set_next((s8 *)lobby_record_ask);
}

/* 0x348680 */
void lobby_record_ask(void) {
    s8 b[0x20];
    memcpy(b, D_01DEDDA0, 0x20);
    lobby_packet_send(g_lobby_socket, 0x3520, b, 0x20);
    lobby_reply_wait_then(lobby_record_received);
}

/* 0x348740 */
void lobby_top_enter(void) {
    B_348740 b;
    memset(&b, 0, 16);
    b.a = D_01DEDD88;
    b.b = 0;
    strcpy(b.c, D_004050C0);
    g_lobby_id = D_01DEDD88;
    lobby_packet_send(g_lobby_socket, 0x3130, &b, 16);
    lobby_reply_wait_then(lobby_areas_ask);
}

/* 0x3487C0 */
void lobby_areas_ask(void) {
    N_312490 b;
    memset(&b, 0, 16);
    b.c = 0;
    b.a = g_lobby_id;
    b.b = 2;
    b.d = 6;
    lobby_packet_send(g_lobby_socket, 0x3120, &b, 16);
    lobby_reply_wait_then(lobby_areas_received);
}

/* 0x348AF0 */
void lobby_area_enter(void) {
    B_348740 b;
    memset(&b, 0, 16);
    b.a = g_lobby_areas[g_network_area].b;
    b.b = g_lobby_id;
    strcpy(b.c, D_004050C0);
    g_lobby_id = g_lobby_areas[g_network_area].b;
    lobby_packet_send(g_lobby_socket, 0x3130, &b, 16);
    lobby_reply_wait_then(lobby_room_server_set);
}

/* 0x348BB0 */
void network_option_draw(void) {
    menu_layer_lists_reset();
    if ((u32)(D_01DFBEA9 - 1) < 2U) {
        menu_choices_draw(g_network_cursor, D_003D5930, D_003D61F0);
        layout_draw(D_003D5930, D_003D5BF0);
        layout_item_draw_number(D_01DFBEA8, D_003D5930, D_003D6330);
        layout_item_draw_number(D_01DFBEA9, D_003D5930, D_003D6380);
        layout_item_draw_number(D_01DFBEAA, D_003D5930, D_003D63B0);
        layout_item_draw_number(D_01DFBEAB, D_003D5930, D_003D63E0);
    } else {
        menu_choices_draw(g_network_cursor, D_003D5930, D_003D6290);
        layout_draw(D_003D5930, D_003D5F60);
        layout_item_draw_number(D_01DFBEA8, D_003D5930, D_003D6330);
        layout_item_draw_number(D_01DFBEA9, D_003D5930, D_003D6380);
    }
    if (g_network_cursor == 1) {
        layout_draw_turned(D_003D5930, D_003D6420, 0x5A);
        layout_item_draw_number_turned(D_01DFBEA8, D_003D5930, D_003D6440, 0x5A);
    }
}

/* 0x348D40 */
void network_option_open(void) {
    network_draw_task_set((s8 *)network_option_draw, 1);
    g_task_count = 0;
    g_network_cursor = 0;
    network_slide_in_then((s8 *)network_option_menu);
}

/* 0x348D80 */
void network_option_reopen(void) {
    screen_memory_layout(0);
    network_menu_files_load();
    g_fade_level = 0;
    game_mode = 0xC;
    network_draw_task_set((s8 *)network_background_draw, 0);
    network_draw_task_set((s8 *)network_option_draw, 1);
    g_task_count = 0;
    network_slide_in_then((s8 *)network_option_menu);
}
