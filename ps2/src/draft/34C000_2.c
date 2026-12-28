/* 0x34C000-0x34CFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} N_312490;
typedef struct {
    s8 p[16];
    s8 d[0x64];
} Z_34C350;
typedef struct {
    s32 a;
    s32 on;
    s8 q[0x40];
    s8 t1[0x20];
    s8 t2[0x20];
    s8 t3[0x20];
    s8 t4[0x20];
} Z_34C5D0;
typedef struct {
    s32 a;
    s32 n;
    s8 q[8];
    s8 d[1];
} J_34CB30;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} PG_33F2C0;

extern Z_34C350 g_lobby_packet[];
extern Z_34C5D0 *g_character_ranking;
extern s32 g_lobby_socket;
extern s32 g_network_page;
extern s32 g_network_cursor;
extern s32 g_lobby_id;
extern s8 D_003D7EC0[];
extern s8 D_003D8700[];
extern s8 D_003D8940[];
extern s8 D_003D89E0[];
extern s8 D_003D8A30[];
extern s8 D_003D8A60[];
extern u16 g_task_count;
extern u16 g_task_count2;
extern u8 D_00405230[];

extern s32 pads_pressed(s32, s32, s32);
extern void *memset(void *, s32, u32);
extern void sound_play(s32, s32);
extern void menu_layer_lists_reset(void);
extern void menu_text_transition_set(s32, s32);
extern void glyphs_small_draw(s32, s32, void *);
extern void glyphs_small_draw_right(s32, s32, s32, void *);
extern void layout_item_draw_moved_2(s32, void *, void *, s32, s32);
extern void layout_draw(void *, void *);
extern void layout_draw_repeated(s32, s32, s32, void *, void *);
extern void menu_choices_draw(s32, void *, void *);
extern void lobby_packet_send(s32, s32, void *, s32);
extern void network_lists_clear(void);
extern void network_slide_out_then(void (*)(void));
extern void lobby_reply_wait_then(void (*)(void));
extern void world_ranking_menu_back(void);
extern void world_ranking_points_read(s32, s8 *);
extern void world_ranking_wins_read(s32, s8 *);
extern void world_ranking_ask(void);
extern void world_ranking_received_1(void);
extern void world_ranking_received_2(void);
extern void world_ranking_input(void);
extern void character_ranking_draw(void);
extern void character_ranking_read(s32, void *);
extern void character_ranking_ask(void);
extern void character_ranking_received_1(void);
extern void character_ranking_received_2(void);
extern void character_ranking_input(void);
extern void own_ranking_ask(void);
extern void own_ranking_received_1(void);
extern void history_ask(void);
extern void history_received_1(void);
extern void task_set_next(void (*)(void));

/* 0x34C2C0 */
void world_ranking_ask(void) {
    N_312490 b;
    network_lists_clear();
    b.a = g_lobby_id;
    b.b = D_00405230[g_task_count];
    b.c = g_task_count2 * 20;
    b.d = 10;
    lobby_packet_send(g_lobby_socket, 0x3530, &b, 16);
    lobby_reply_wait_then(world_ranking_received_1);
}

/* 0x34C350 */
void world_ranking_received_1(void) {
    N_312490 b;
    s32 i;
    Z_34C350 *z = g_lobby_packet;
    if (g_task_count == 1) {
        for (i = 0; i < 10; i++, z++) {
            world_ranking_wins_read(i, z->d);
        }
    } else {
        for (i = 0; i < 10; i++, z++) {
            world_ranking_points_read(i, z->d);
        }
    }
    b.a = g_lobby_id;
    b.b = D_00405230[g_task_count];
    b.c = g_task_count2 * 20 + 10;
    b.d = 10;
    lobby_packet_send(g_lobby_socket, 0x3530, &b, 16);
    lobby_reply_wait_then(world_ranking_received_2);
}

/* 0x34C4E0 */
void world_ranking_input(void) {
    s32 n = g_task_count2;
    u16 e = pads_pressed(3, 2, 0);
    if (e & 0x4000) {
        sound_play(0x13E, 0);
        network_slide_out_then(world_ranking_menu_back);
        g_network_cursor = g_task_count;
    } else if (e & 0x200) {
        sound_play(0x125, 0);
        g_task_count2 = n < 4 ? n + 1 : 0;
        task_set_next(world_ranking_ask);
    } else if (e & 0x100) {
        sound_play(0x125, 0);
        g_task_count2 = n != 0 ? n - 1 : 4;
        task_set_next(world_ranking_ask);
    }
}

/* 0x34C5D0 */
void character_ranking_draw(void) {
    s32 n = g_task_count2;
    s32 i;
    menu_layer_lists_reset();
    menu_text_transition_set(5, 0);
    layout_draw(D_003D7EC0, D_003D8940);
    menu_choices_draw(n, D_003D7EC0, D_003D89E0);
    layout_draw_repeated(20, 0, 16, D_003D7EC0, D_003D8A30);
    for (i = 0; i < 20; i++) {
        if (g_character_ranking[i].on) {
            glyphs_small_draw_right(3, 0x40, i * 16 + 0x68, g_character_ranking[i].t1);
            layout_item_draw_moved_2(g_character_ranking[i].a, D_003D8700, D_003D8A60, 0, i * 16);
            glyphs_small_draw(0xA0, i * 16 + 0x68, g_character_ranking[i].t2);
            glyphs_small_draw_right(5, 0x190, i * 16 + 0x68, g_character_ranking[i].t4);
            glyphs_small_draw_right(5, 0x1F0, i * 16 + 0x68, g_character_ranking[i].t3);
        }
    }
}

/* 0x34C8C0 */
void character_ranking_ask(void) {
    N_312490 b;
    network_lists_clear();
    b.b = 200;
    b.a = g_lobby_id;
    b.c = g_task_count2 * 20;
    b.d = 10;
    lobby_packet_send(g_lobby_socket, 0x3530, &b, 16);
    lobby_reply_wait_then(character_ranking_received_1);
}

/* 0x34C940 */
void character_ranking_received_1(void) {
    N_312490 b;
    s32 i;
    for (i = 0; i < 10; i++) {
        character_ranking_read(i, g_lobby_packet[i].d);
    }
    b.b = 200;
    b.a = g_lobby_id;
    b.c = g_task_count2 * 20 + 10;
    b.d = 10;
    lobby_packet_send(g_lobby_socket, 0x3530, &b, 16);
    lobby_reply_wait_then(character_ranking_received_2);
}

/* 0x34CA50 */
void character_ranking_input(void) {
    s32 n = g_task_count2;
    s32 e;
    e = (u16)pads_pressed(3, 2, 0);
    if (e & 0x4000) {
        sound_play(0x13E, 0);
        network_slide_out_then(world_ranking_menu_back);
        g_network_cursor = 1;
    } else if (e & 0x200) {
        sound_play(0x125, 0);
        g_task_count2 = n == 2 ? 0 : n + 1;
        task_set_next(character_ranking_ask);
    } else if (e & 0x100) {
        sound_play(0x125, 0);
        g_task_count2 = n == 0 ? 2 : n - 1;
        task_set_next(character_ranking_ask);
    }
}

/* 0x34CB30 */
void own_ranking_ask(void) {
    N_312490 b;
    network_lists_clear();
    b.c = 0;
    b.a = g_lobby_id;
    b.b = 100;
    b.d = 1;
    lobby_packet_send(g_lobby_socket, 0x3530, &b, 16);
    lobby_reply_wait_then(own_ranking_received_1);
}

/* 0x34CF10 */
void history_ask(void) {
    PG_33F2C0 b;
    network_lists_clear();
    memset(&b, 0, 12);
    b.a = 0;
    b.b = g_network_page * 20 + 1;
    b.c = 10;
    lobby_packet_send(g_lobby_socket, 0x1410, &b, 12);
    lobby_reply_wait_then(history_received_1);
}
