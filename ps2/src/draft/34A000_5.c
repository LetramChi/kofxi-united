/* 0x34A000-0x34AFFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 fl;
    s8 n[0x20];
} H_34A7D0;

extern H_34A7D0 *g_search_results;
extern s32 g_network_cursor;
extern s8 g_refused_list[][34];
extern s8 g_friends_list[][34];
extern s8 D_009E9510[];
extern u16 g_task_wait;
extern volatile u16 D_01DFBE94;

extern s32 glyphs_differ(s8 *, s8 *);
extern s32 player_search_name_new(s64);
extern s32 name_slot_find(void *, s8 *);
extern void *memset(void *, s32, u32);
extern void network_message_picture_load(s32);
extern void network_draw_task_set(void (*)(void), s32);
extern void network_message_ask(void);
extern void network_question_ask(void);
extern void player_search_add_ask(void);
extern void player_search_add_answer(void);
extern void player_search_error_button(void);
extern void task_set_next(void (*)(void));

/* 0x34A7D0 */
s32 player_search_name_new(s64 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (glyphs_differ(g_search_results[n].n, g_search_results[i].n) == 0) {
            return 0;
        }
    }
    return glyphs_differ(D_009E9510, g_search_results[n].n) != 0;
}

/* 0x34ACB0 */
void player_search_add_ask(void) {
    s32 p, k;
    k = g_network_cursor;
    g_task_wait = 0;
    p = (k + 20) / 20;
    k = k % 20;
    if (p == 2) {
        D_01DFBE94 = name_slot_find(g_refused_list, g_search_results[k].n);
    } else {
        D_01DFBE94 = name_slot_find(g_friends_list, g_search_results[k].n);
    }
    if (D_01DFBE94 == 0xFF) {
        if (p == 2) {
            network_message_picture_load(0x43);
        } else {
            network_message_picture_load(0x42);
        }
        network_draw_task_set(network_message_ask, 1);
        task_set_next(player_search_error_button);
    } else if (p & g_search_results[k].fl) {
        g_search_results[k].fl ^= p;
        memset(p == 2 ? g_refused_list[D_01DFBE94] : g_friends_list[D_01DFBE94], 0xFF, 0x20);
    } else {
        if (p == 2) {
            network_message_picture_load(0x41);
        } else {
            network_message_picture_load(0x40);
        }
        g_task_wait = g_network_cursor;
        g_network_cursor = 1;
        network_draw_task_set(network_question_ask, 1);
        task_set_next(player_search_add_answer);
    }
}
