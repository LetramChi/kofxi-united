/* 0x34C000-0x34CFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 on;
    s8 n[0x20];
    s8 m[0x20];
    s8 t1[0x20];
    s8 t2[0x20];
    s8 t3[0x20];
    s8 t4[0x20];
} Z_34C750;
typedef struct {
    s32 id;
    s8 q[0x40];
    s8 r[1];
} Y_34C750;
typedef struct {
    s32 a;
    s32 b;
    s8 c[8];
} B_348740;
typedef struct {
    s32 on;
    s32 b;
    s8 name[32];
} R_348830;
typedef struct {
    s32 n;
    s8 name[0x20];
    s8 what[8];
} B_34CE40;

extern R_348830 *g_lobby_areas;
extern Z_34C750 *g_character_ranking;
extern s16 g_task_count2;
extern s16 D_01DFBE9A;
extern s32 g_lobby_socket;
extern s32 g_network_page;
extern s32 g_network_cursor;
extern s32 g_lobby_id;
extern s8 D_003D8A70[][20];
extern s8 D_004050C0[];
extern s8 D_00405200[];
extern s8 D_01DEDDA0[];
extern s8 g_lobby_packet[];
extern u16 g_task_count;
extern u16 D_01DFBE98;

extern s32 sound_play(s32, s32);
extern s32 network_draw_task_set(s8 *, s32);
extern s32 network_lists_clear();
extern s32 network_slide_in_then(s8 *);
extern s32 text_number_next(s8 **);
extern s32 world_ranking_points_read(s32, s8 *);
extern s32 world_ranking_wins_read(s32, s8 *);
extern s32 task_set_next(s8 *);
extern s8 *strcpy(s8 *, s8 *);
extern u16 pads_pressed(u8, s32, s32);
extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void glyphs_from_ascii(s8 *, s8 *);
extern void glyphs_from_ascii_part(s32, s8 *, s8 *);
extern void glyphs_from_number(s8 *, s32);
extern void lobby_packet_send(s32, s32, void *, s32);
extern void network_slide_out_then(s32);
extern void lobby_reply_wait_then(void (*)(void));
extern void world_ranking_menu_back();
extern void world_ranking_points_draw();
extern void world_ranking_wins_draw();
extern void text_field_next(s8 *, s8 **);
extern void world_ranking_open(void);
extern void world_ranking_ask();
extern void world_ranking_received_2(void);
extern void world_ranking_input();
extern void character_ranking_draw();
extern void character_ranking_read(s32, Y_34C750 *);
extern void character_ranking_open(void);
extern void character_ranking_ask();
extern void own_ranking_input(void);
extern void history_area_enter(void);
extern void history_server_set(void);
extern void history_enter_send(void);
extern void history_open(void);
extern void history_ask();
extern void history_draw();

/* 0x34C240 */
void world_ranking_open(void) {
    u16 temp_s0;

    temp_s0 = g_task_count;
    g_task_count2 = 0;
    if (temp_s0 == 0) {
        network_draw_task_set((s8 *)world_ranking_points_draw, 1);
    } else {
        network_draw_task_set((s8 *)world_ranking_wins_draw, 1);
    }
    network_lists_clear();
    D_01DFBE98 = temp_s0;
    D_01DFBE9A = 0;
    network_slide_in_then((s8 *)world_ranking_ask);
}

/* 0x34C450 */
void world_ranking_received_2(void) {
    s8 *var_s0;
    s32 var_s1;
    s32 var_s1_2;

    var_s0 = g_lobby_packet;
    if (g_task_count == 1) {
        var_s1 = 0;
        do {
            world_ranking_wins_read(var_s1 + 0xA, var_s0 + 0x10);
            var_s1 += 1;
            var_s0 += 0x74;
        } while (var_s1 < 0xA);
    } else {
        var_s1_2 = 0;
        do {
            world_ranking_points_read(var_s1_2 + 0xA, var_s0 + 0x10);
            var_s1_2 += 1;
            var_s0 += 0x74;
        } while (var_s1_2 < 0xA);
    }
    task_set_next((s8 *)world_ranking_input);
}

/* 0x34C750 */
void character_ranking_read(s32 k, Y_34C750 *y) {
    s8 *p;
    g_character_ranking[k].on = y->id;
    p = y->r;
    g_character_ranking[k].a = text_number_next(&p) - 1;
    text_field_next(g_character_ranking[k].n, &p);
    text_field_next(g_character_ranking[k].m, &p);
    glyphs_from_number(g_character_ranking[k].t1, g_character_ranking[k].on);
    glyphs_from_ascii(g_character_ranking[k].t2, D_003D8A70[g_character_ranking[k].a]);
    glyphs_from_ascii_part(2, g_character_ranking[k].t3, g_character_ranking[k].n);
    glyphs_from_ascii_part(2, g_character_ranking[k].t4, g_character_ranking[k].m);
}

/* 0x34C870 */
void character_ranking_open(void) {
    g_task_count2 = 0;
    network_draw_task_set((s8 *)character_ranking_draw, 1);
    network_lists_clear();
    D_01DFBE9A = 0;
    network_slide_in_then((s8 *)character_ranking_ask);
}

/* 0x34CCC0 */
void own_ranking_input(void) {
    if (pads_pressed(3U, 2, 0) & 0xFFFF & 0x4000) {
        sound_play(0x13E, 0);
        network_slide_out_then((s32)world_ranking_menu_back);
    }
}

/* 0x34CD10 */
void history_area_enter(void) {
    B_348740 b;
    memset(&b, 0, 16);
    b.a = g_lobby_areas[4].b;
    b.b = 4;
    strcpy(b.c, D_004050C0);
    g_lobby_id = g_lobby_areas[4].b;
    lobby_packet_send(g_lobby_socket, 0x3130, &b, 16);
    lobby_reply_wait_then(history_server_set);
}

/* 0x34CE40 */
void history_enter_send(void) {
    B_34CE40 b;
    memset(&b, 0, 0x2C);
    b.n = g_lobby_id;
    memcpy(b.name, D_01DEDDA0, 0x20);
    strcpy(b.what, D_00405200);
    lobby_packet_send(g_lobby_socket, 0x1010, &b, 0x2C);
    lobby_reply_wait_then(history_open);
}

/* 0x34CEC0 */
void history_open(void) {
    network_lists_clear();
    network_draw_task_set((s8 *)history_draw, 1);
    g_network_page = 0;
    g_network_cursor = 0;
    network_slide_in_then((s8 *)history_ask);
}
