/* 0x34B000-0x34BFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[12];
    s8 n[0x40];
    s32 v;
} J_34B300;
typedef struct {
    s8 a[0x20];
    s8 n[0x20];
    s32 id;
    s32 v;
    s32 g;
    s32 h;
    s32 me;
    s32 sum;
    s8 t1[0x20];
    s8 t2[0x20];
    s8 t3[0x20];
    s8 t4[0x20];
    s8 t5[0x20];
    s8 t6[0x20];
} Z_34BDE0;
typedef struct {
    s32 id;
    s8 a[0x20];
    s8 n[0x20];
    s8 r[1];
} Y_34BC30;

extern J_34B300 g_lobby_packet;
extern Z_34BDE0 *g_world_ranking;
extern s16 g_task_count;
extern s32 D_003D4520;
extern s32 g_network_cursor;
extern s8 D_003D4420[];
extern s8 g_own_name[];

extern s32 text_number_next(s8 **);
extern s32 strcmp(s8 *, s8 *);
extern s8 *strcpy(s8 *, s8 *);
extern u16 pads_pressed(s32, s32, s32);
extern u8 menu_cursor_up_down_wrap(u8, u8, u16);
extern void *memcpy(void *, void *, u32);
extern void sound_play(s32, s32);
extern void glyphs_from_sjis(s8 *, s8 *);
extern void glyphs_from_ascii_part(s32, s8 *, s8 *);
extern void glyphs_from_number(s8 *, s32);
extern void network_slide_out_then(void (*)(void));
extern void lobby_areas_ask(void);
extern void lobby_room_server_set(void);
extern void world_ranking_menu(void);
extern void text_field_next(s8 *, s8 **);
extern void world_ranking_wins_read(s32, Y_34BC30 *);
extern void world_ranking_open(void);
extern void character_ranking_open(void);
extern void own_ranking_ask(void);
extern void room_server_connect(void);
extern void task_set_next(void (*)(void));

/* 0x34B300 */
void lobby_room_server_set(void) {
    J_34B300 *j = (J_34B300 *)(s32)&g_lobby_packet;
    strcpy(D_003D4420, j->n);
    D_003D4520 = j->v;
    task_set_next(room_server_connect);
}

/* 0x34B420 */
void world_ranking_menu(void) {
    u16 k = pads_pressed(3, 2, 0);
    g_task_count = g_network_cursor = menu_cursor_up_down_wrap(4, g_network_cursor, k);
    if (k & 0x2000) {
        sound_play(0x126, 0);
        switch (g_network_cursor) {
        case 0:
        case 1:
            network_slide_out_then(world_ranking_open);
            break;
        case 2:
            network_slide_out_then(character_ranking_open);
            break;
        case 3:
            network_slide_out_then(own_ranking_ask);
            break;
        }
    }
    if (k & 0x4000) {
        sound_play(0x13E, 0);
        network_slide_out_then(lobby_areas_ask);
    }
}

/* 0x34BDE0 */
void world_ranking_wins_read(s32 k, Y_34BC30 *y) {
    s8 *p;
    memcpy(g_world_ranking[k].a, y->a, 0x20);
    memcpy(g_world_ranking[k].n, y->n, 0x20);
    if (strcmp(g_world_ranking[k].n, g_own_name) == 0) {
        g_world_ranking[k].me = 1;
    } else {
        g_world_ranking[k].me = 0;
    }
    g_world_ranking[k].id = y->id;
    p = y->r;
    text_field_next(g_world_ranking[k].t6, &p);
    p++;
    g_world_ranking[k].g = text_number_next(&p);
    p++;
    g_world_ranking[k].h = text_number_next(&p);
    glyphs_from_number(g_world_ranking[k].t2, g_world_ranking[k].id);
    glyphs_from_sjis(g_world_ranking[k].t1, g_world_ranking[k].n);
    glyphs_from_number(g_world_ranking[k].t4, g_world_ranking[k].g);
    glyphs_from_number(g_world_ranking[k].t5, g_world_ranking[k].h);
    glyphs_from_ascii_part(3, g_world_ranking[k].t3, g_world_ranking[k].t6);
}
