/* 0x34A000-0x34AFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 on;
    u8 f;
    u16 name[16];
} R_34A2A0;
typedef struct {
    s8 n[32];
} N_34A460;

extern N_34A460 D_01DFBDD0[];
extern R_34A2A0 *g_search_results;
extern s16 g_task_count;
extern s16 g_task_count2;
extern s32 g_network_cursor;
extern s32 g_task_shared;
extern s32 D_01DFBE88;
extern s8 D_003D6F70[];
extern s8 D_003D7170[];
extern s8 D_003D71E0[];
extern s8 D_003D7270[];
extern s8 D_003D7300[];
extern s8 D_003D7320[];
extern s8 D_003D7340[];
extern s8 g_refused_list[];
extern s8 g_friends_list[];
extern s8 g_network_draw_tasks[];
extern u16 g_task_wait;

extern s32 sound_play(s32, s32);
extern s32 network_draw_task_set(s8 *, s32);
extern s32 glyphs_differ(void *, N_34A460 *);
extern s32 network_lists_clear();
extern s32 network_slide_in_then(s8 *);
extern s32 name_was_refused(s32, void *);
extern s8 *memset(s8 *, s32, s32);
extern u16 pads_pressed(u8, s32, s32);
extern void task_end(s8 *);
extern void menu_layer_lists_reset(void);
extern void menu_text_transition_set(s32, s32);
extern void glyphs_small_draw(s32, s32, u16 *);
extern void layout_draw(void *, void *);
extern void layout_draw_repeated(s32, s32, s32, void *, void *);
extern void menu_choices_draw(s32, void *, void *);
extern void menu_choice_draw_moved(void *, void *, s32, s32, s32);
extern void menu_choices_draw_repeated(s32, s32, s32, s32, void *, void *);
extern void friends_list_show(void);
extern void friends_list_show_delete();
extern void network_draw_task_end(s32);
extern void friends_list_return(void);
extern void friends_delete_do(void);
extern void friends_delete_answer(void);
extern void player_search_draw(void);
extern void player_search_start(void);
extern void player_search_ask();
extern void player_search_open(void);
extern void player_search_pick();
extern void player_search_add_answer(void);
extern void player_search_add_do(void);
extern void task_set_next(s8 *);

/* 0x34A040 */
void network_draw_task_end(s32 arg0) {
    s8 **temp_s0;
    s8 *temp_a0;

    temp_s0 = (s8 **)(g_network_draw_tasks + (arg0 * 4));
    temp_a0 = *temp_s0;
    if (temp_a0 != NULL) {
        task_end(temp_a0);
        *temp_s0 = NULL;
    }
}

/* 0x34A090 */
void friends_list_return(void) {
    g_network_cursor = g_task_shared;
    friends_list_show();
}

/* 0x34A0B0 */
void friends_delete_do(void) {
    s32 temp_hi;

    temp_hi = (s32)g_task_wait % 20;
    switch (D_01DFBE88) {
    case 1:
        memset(g_friends_list + (temp_hi * 0x22), 0xFF, 0x20);
        return;
    case 2:
        memset(g_refused_list + (temp_hi * 0x22), 0xFF, 0x20);
        return;
    default:
        D_01DFBE88 = 0;
        return;
    }
}

/* 0x34A1C0 */
void friends_delete_answer(void) {
    s32 temp_s0;

    temp_s0 = pads_pressed(3U, 0, 0) & 0xFFFF;
    if (temp_s0 & 0xA0) {
        sound_play(0x125, 0);
        g_network_cursor = !g_network_cursor;
    }
    if (temp_s0 & 0x2000) {
        sound_play(0x126, 0);
        if (g_network_cursor == 0) {
            friends_delete_do();
            g_network_cursor = (s32)g_task_wait % 20;
            task_set_next((s8 *)friends_list_show);
            return;
        }
        g_network_cursor = (s32)g_task_wait;
        task_set_next((s8 *)friends_list_show_delete);
    }
}

/* 0x34A2A0 */
void player_search_draw(void) {
    s32 i;
    menu_layer_lists_reset();
    layout_draw(D_003D6F70, D_003D7170);
    layout_draw_repeated(20, 0, 16, D_003D6F70, D_003D71E0);
    menu_choices_draw_repeated(g_network_cursor % 20, 20, 0, 16, D_003D6F70, D_003D7270);
    for (i = 0; i < 20; i++) {
        if (g_search_results[i].on) {
            menu_choice_draw_moved(D_003D6F70, D_003D7300, g_search_results[i].f & 1, 0, i * 16);
            menu_choice_draw_moved(D_003D6F70, D_003D7320, g_search_results[i].f & 2, 0, i * 16);
            menu_text_transition_set(5, 0);
            glyphs_small_draw(0x60, 0x68 + i * 16, g_search_results[i].name);
        } else {
            menu_choice_draw_moved(D_003D6F70, D_003D7300, 0, 0, i * 16);
            menu_choice_draw_moved(D_003D6F70, D_003D7320, 0, 0, i * 16);
        }
    }
    menu_choices_draw(g_network_cursor, D_003D6F70, D_003D7340);
}

/* 0x34A460 */
s32 name_was_refused(s32 n, void *a) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (glyphs_differ(a, &D_01DFBDD0[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

/* 0x34A940 */
void player_search_start(void) {
    g_task_count = 0;
    g_task_count2 = 0;
    g_task_shared = 0;
    network_lists_clear();
    network_draw_task_set((s8 *)player_search_draw, 1);
    network_slide_in_then((s8 *)player_search_ask);
}

/* 0x34ABB0 */
void player_search_open(void) {
    network_draw_task_set((s8 *)player_search_draw, 1);
    network_slide_in_then((s8 *)player_search_pick);
}

/* 0x34AEC0 */
void player_search_add_answer(void) {
    s32 temp_s0;

    temp_s0 = pads_pressed(3U, 0, 0) & 0xFFFF;
    if (temp_s0 & 0xA0) {
        sound_play(0x125, 0);
        g_network_cursor = !g_network_cursor;
    }
    if (temp_s0 & 0x2000) {
        sound_play(0x126, 0);
        if (g_network_cursor == 0) {
            player_search_add_do();
        }
        g_network_cursor = (s32)g_task_wait;
        task_set_next((s8 *)player_search_open);
    }
}
