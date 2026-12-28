/* 0x34B000-0x34BFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x40];
    s32 on;
    s8 q[12];
    s32 mark;
    s32 z;
    s8 a[32];
    s8 b[32];
    s8 c[32];
    s8 d[32];
    s8 e[32];
    s8 f[32];
} R_34B530;
typedef struct {
    s8 a[32];
    s8 b[32];
    u32 v[12];
    u16 t[13][16];
} R_34BFA0;

extern R_34B530 *g_world_ranking;
extern R_34BFA0 *g_own_ranking;
extern s32 g_network_cursor;
extern s8 D_003D7EC0[];
extern s8 D_003D80F0[];
extern s8 D_003D8180[];
extern s8 D_003D8200[];
extern s8 D_003D8230[];
extern s8 D_003D8250[];
extern s8 D_003D8300[];
extern s8 D_003D8380[];
extern s8 D_003D83B0[];
extern u16 g_task_count;
extern u16 g_task_count2;

extern s32 sound_play(s32, s32);
extern s32 pads_pressed(s32, s32, s32);
extern s32 network_message_picture_load(s32);
extern s32 network_draw_task_set(s8 *, s32);
extern s32 network_slide_in_then(s8 *);
extern s32 task_set_next(s8 *);
extern u32 text_number_next(s32 **);
extern void *memcpy(void *, void *, u32);
extern void menu_layer_lists_reset(void);
extern void menu_text_transition_set(s32, s32);
extern void glyphs_from_sjis(u16 *, s8 *);
extern void glyphs_from_number(u16 *, u32);
extern void glyphs_small_draw(s32, s32, void *);
extern void glyphs_small_draw_right(s32, s32, s32, void *);
extern void layout_draw(void *, void *);
extern void layout_draw_repeated(s32, s32, s32, void *, void *);
extern void layout_draw_moved(s32, s32, void *, void *);
extern void menu_choices_draw(s32, void *, void *);
extern void network_message_ask();
extern void network_question_ask();
extern void lobby_top_enter();
extern void lobby_area_full_message(void);
extern void lobby_area_full_button(void);
extern void lobby_leave_ask(void);
extern void lobby_leave_answer();
extern void world_ranking_menu_draw();
extern void world_ranking_menu_back(void);
extern void world_ranking_menu_open(void);
extern void world_ranking_menu();
extern void world_ranking_points_draw(void);
extern void world_ranking_wins_draw(void);
extern void own_ranking_read(s32, s32, s32 *);

/* 0x34B090 */
void lobby_area_full_message(void) {
    network_message_picture_load(0x2D);
    network_draw_task_set((s8 *)network_message_ask, 1);
    task_set_next((s8 *)lobby_area_full_button);
}

/* 0x34B0D0 */
void lobby_area_full_button(void) {
    if (pads_pressed(3, 0, 0x2000) != 0) {
        sound_play(0x126, 0);
        task_set_next((s8 *)lobby_top_enter);
    }
}

/* 0x34B120 */
void lobby_leave_ask(void) {
    g_network_cursor = 1;
    network_message_picture_load(0x46);
    network_draw_task_set((s8 *)network_question_ask, 1);
    task_set_next((s8 *)lobby_leave_answer);
}

/* 0x34B3A0 */
void world_ranking_menu_back(void) {
    g_network_cursor = (s32)g_task_count;
    network_draw_task_set((s8 *)world_ranking_menu_draw, 1);
    network_slide_in_then((s8 *)world_ranking_menu);
}

/* 0x34B3E0 */
void world_ranking_menu_open(void) {
    g_network_cursor = 0;
    network_draw_task_set((s8 *)world_ranking_menu_draw, 1);
    network_slide_in_then((s8 *)world_ranking_menu);
}

/* 0x34B530 */
void world_ranking_points_draw(void) {
    s32 pg, i;
    pg = g_task_count2;
    menu_layer_lists_reset();
    menu_text_transition_set(5, 0);
    layout_draw(D_003D7EC0, D_003D80F0);
    menu_choices_draw(pg, D_003D7EC0, D_003D8180);
    layout_draw_repeated(20, 0, 16, D_003D7EC0, D_003D8200);
    for (i = 0; i < 20; i++) {
        if (g_world_ranking[i].on) {
            if (g_world_ranking[i].mark) {
                layout_draw_moved(0, i * 16, D_003D7EC0, D_003D8230);
            }
            glyphs_small_draw_right(3, 0x60, 0x68 + i * 16, g_world_ranking[i].b);
            glyphs_small_draw(0xB0, 0x68 + i * 16, g_world_ranking[i].a);
            glyphs_small_draw_right(6, 0x150, 0x68 + i * 16, g_world_ranking[i].f);
            glyphs_small_draw_right(6, 0x1C0, 0x68 + i * 16, g_world_ranking[i].c);
        }
    }
}

/* 0x34B6C0 */
void world_ranking_wins_draw(void) {
    s32 pg, i;
    pg = g_task_count2;
    menu_layer_lists_reset();
    menu_text_transition_set(5, 0);
    layout_draw(D_003D7EC0, D_003D8250);
    menu_choices_draw(pg, D_003D7EC0, D_003D8300);
    layout_draw_repeated(20, 0, 16, D_003D7EC0, D_003D8380);
    for (i = 0; i < 20; i++) {
        if (g_world_ranking[i].on) {
            if (g_world_ranking[i].mark) {
                layout_draw_moved(0, i * 16, D_003D7EC0, D_003D83B0);
            }
            glyphs_small_draw_right(3, 0x40, 0x68 + i * 16, g_world_ranking[i].b);
            glyphs_small_draw(0x80, 0x68 + i * 16, g_world_ranking[i].a);
            glyphs_small_draw_right(5, 0x110, 0x68 + i * 16, g_world_ranking[i].d);
            glyphs_small_draw_right(5, 0x170, 0x68 + i * 16, g_world_ranking[i].e);
            glyphs_small_draw_right(6, 0x1E0, 0x68 + i * 16, g_world_ranking[i].c);
        }
    }
}

/* 0x34BFA0 */
void own_ranking_read(s32 k, s32 n, s32 *s) {
    s32 *p;
    switch (k) {
    case 0:
        memcpy(g_own_ranking->a, s + 1, 32);
        memcpy(g_own_ranking->b, s + 9, 32);
        g_own_ranking->v[6] = s[0];
        g_own_ranking->v[7] = n;
        p = s + 17;
        g_own_ranking->v[0] = text_number_next(&p);
        g_own_ranking->v[1] = text_number_next(&p);
        g_own_ranking->v[2] += text_number_next(&p);
        g_own_ranking->v[3] += text_number_next(&p);
        g_own_ranking->v[4] += text_number_next(&p);
        g_own_ranking->v[5] += text_number_next(&p);
        if (g_own_ranking->v[0] > 99) {
            g_own_ranking->v[0] = 99;
        }
        glyphs_from_sjis(g_own_ranking->t[0], g_own_ranking->b);
        glyphs_from_number(g_own_ranking->t[1], g_own_ranking->v[0]);
        glyphs_from_number(g_own_ranking->t[2], g_own_ranking->v[1]);
        glyphs_from_number(g_own_ranking->t[3], g_own_ranking->v[2]);
        glyphs_from_number(g_own_ranking->t[4], g_own_ranking->v[3]);
        glyphs_from_number(g_own_ranking->t[5], g_own_ranking->v[4]);
        glyphs_from_number(g_own_ranking->t[6], g_own_ranking->v[5]);
        glyphs_from_number(g_own_ranking->t[7], g_own_ranking->v[6]);
        glyphs_from_number(g_own_ranking->t[8], g_own_ranking->v[7]);
        break;
    case 1:
        g_own_ranking->v[8] = s[0];
        g_own_ranking->v[9] = n;
        glyphs_from_number(g_own_ranking->t[11], g_own_ranking->v[8]);
        glyphs_from_number(g_own_ranking->t[12], g_own_ranking->v[9]);
    case 2:
        g_own_ranking->v[10] = s[0];
        g_own_ranking->v[11] = n;
        glyphs_from_number(g_own_ranking->t[9], g_own_ranking->v[10]);
        glyphs_from_number(g_own_ranking->t[10], g_own_ranking->v[11]);
        break;
    }
}
