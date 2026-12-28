/* 0x349000-0x349FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 n[16];
    u8 on;
    u8 q;
} E_3493B0;

extern E_3493B0 g_refused_list[];
extern E_3493B0 g_friends_list[];
extern s16 g_task_wait;
extern s32 g_network_cursor;
extern s32 g_task_shared;
extern s8 D_003D6750[];
extern s8 D_003D69B0[];
extern s8 D_003D6A50[];
extern s8 D_003D6AF0[];
extern s8 D_003D6BC0[];
extern s8 D_003D6D70[];
extern s8 D_003D6DA0[];
extern s8 D_003D6DC0[];
extern s8 D_003D6DF0[];
extern s8 D_003D6E10[];
extern s8 D_003D6E50[];
extern s8 D_003D6E90[];
extern s8 D_003D6ED0[];

extern s32 network_message_picture_load(s32, s32);
extern s32 network_draw_task_set(s8 *, s32);
extern s32 task_set_next(s8 *);
extern void menu_layer_lists_reset(void);
extern void menu_text_transition_set(s32, s32);
extern void glyphs_small_draw(s32, s32, u16 *);
extern void layout_draw(void *, void *);
extern void layout_draw_repeated(s32, s32, s32, void *, void *);
extern void layout_draw_moved(s32, s32, void *, void *);
extern void layout_item_draw_number_moved(s32, s32, s32, void *, void *);
extern void menu_choices_draw(s32, void *, void *);
extern void network_question_ask();
extern void friends_list_draw(void);
extern void refused_list_draw(void);
extern void friends_list_open(void);
extern void friends_list_show();
extern void friends_add_ask(void);
extern void friends_add_answer();

/* 0x3493B0 */
void friends_list_draw(void) {
    s32 i;
    s32 k = g_network_cursor % 20;
    s32 pg = g_network_cursor / 20;
    menu_layer_lists_reset();
    layout_draw(D_003D6750, D_003D69B0);
    menu_choices_draw(k, D_003D6750, D_003D6BC0);
    layout_draw_repeated(10, 0, 24, D_003D6750, D_003D6AF0);
    for (i = 0; i < 10; i++) {
        if (g_friends_list[i].n[0] != 0xFFFF) {
            menu_text_transition_set(3, 0);
            glyphs_small_draw(0x40, 0x78 + i * 24, g_friends_list[i].n);
            layout_item_draw_number_moved(g_friends_list[i].on, 0, i * 24, D_003D6750, D_003D6D70);
            layout_draw_moved(0, i * 24, D_003D6750, D_003D6DA0);
        }
    }
    for (i = 0; i < 10; i++) {
        if (g_friends_list[i + 10].n[0] != 0xFFFF) {
            menu_text_transition_set(4, 0);
            glyphs_small_draw(0x150, 0x78 + i * 24, g_friends_list[i + 10].n);
            layout_item_draw_number_moved(g_friends_list[i + 10].on, 0, i * 24, D_003D6750, D_003D6DC0);
            layout_draw_moved(0, i * 24, D_003D6750, D_003D6DF0);
        }
    }
    if (g_network_cursor >= 20) {
        if (k < 10) {
            layout_draw_moved(0, k * 24, D_003D6750, D_003D6E10);
            layout_item_draw_number_moved(pg - 1, 0, k * 24, D_003D6750, D_003D6E90);
        } else {
            layout_draw_moved(0, (k - 10) * 24, D_003D6750, D_003D6E50);
            layout_item_draw_number_moved(pg - 1, 0, (k - 10) * 24, D_003D6750, D_003D6ED0);
        }
    }
}

/* 0x349680 */
void refused_list_draw(void) {
    s32 i;
    s32 k = g_network_cursor % 20;
    s32 pg = g_network_cursor / 20;
    menu_layer_lists_reset();
    layout_draw(D_003D6750, D_003D6A50);
    menu_choices_draw(k, D_003D6750, D_003D6BC0);
    layout_draw_repeated(10, 0, 24, D_003D6750, D_003D6AF0);
    for (i = 0; i < 10; i++) {
        if (g_refused_list[i].n[0] != 0xFFFF) {
            menu_text_transition_set(3, 0);
            glyphs_small_draw(0x40, 0x78 + i * 24, g_refused_list[i].n);
            layout_item_draw_number_moved(g_refused_list[i].on, 0, i * 24, D_003D6750, D_003D6D70);
            layout_draw_moved(0, i * 24, D_003D6750, D_003D6DA0);
        }
    }
    for (i = 0; i < 10; i++) {
        if (g_refused_list[i + 10].n[0] != 0xFFFF) {
            menu_text_transition_set(4, 0);
            glyphs_small_draw(0x150, 0x78 + i * 24, g_refused_list[i + 10].n);
            layout_item_draw_number_moved(g_refused_list[i + 10].on, 0, i * 24, D_003D6750, D_003D6DC0);
            layout_draw_moved(0, i * 24, D_003D6750, D_003D6DF0);
        }
    }
    if (g_network_cursor >= 20) {
        if (k < 10) {
            layout_draw_moved(0, k * 24, D_003D6750, D_003D6E10);
            layout_item_draw_number_moved(pg - 1, 0, k * 24, D_003D6750, D_003D6E90);
        } else {
            layout_draw_moved(0, (k - 10) * 24, D_003D6750, D_003D6E50);
            layout_item_draw_number_moved(pg - 1, 0, (k - 10) * 24, D_003D6750, D_003D6ED0);
        }
    }
}

/* 0x349950 */
void friends_list_open(void) {
    g_network_cursor = 0;
    task_set_next((s8 *)friends_list_show);
}

/* 0x349D20 */
void friends_add_ask(void) {
    g_network_cursor = g_task_shared;
    g_task_wait = (s16)g_task_shared;
    network_message_picture_load(0x1B, g_task_shared);
    g_network_cursor = 1;
    network_draw_task_set((s8 *)network_question_ask, 1);
    task_set_next((s8 *)friends_add_answer);
}
