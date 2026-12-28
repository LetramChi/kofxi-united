/* 0x345000-0x345FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_network_cursor;
extern s8 *g_task_shared;
extern s8 *D_01DFBE84;
extern u16 g_task_count;

extern s32 task_set_with_next(s8 *, s8 *);
extern s32 network_message_picture_load(u16);
extern s32 network_draw_task_set(s8 *, s32);
extern s32 task_set_next(s8 *);
extern void network_message_ask();
extern void network_question_ask();
extern void network_button_then_next();
extern void network_settings_question_start();
extern void network_card_error_show(void);
extern void network_format_ask(void);
extern void network_format_answer();
extern void network_format_start();
extern void network_format_refused();

/* 0x345790 */
void network_card_error_show(void) {
    network_message_picture_load(g_task_count);
    network_draw_task_set((s8 *)network_message_ask, 1);
    task_set_with_next((s8 *)network_button_then_next, (s8 *)network_settings_question_start);
}

/* 0x3457E0 */
void network_format_ask(void) {
    network_message_picture_load(g_task_count);
    network_draw_task_set((s8 *)network_question_ask, 1);
    g_network_cursor = 1;
    g_task_shared = (s8 *)network_format_start;
    D_01DFBE84 = (s8 *)network_format_refused;
    task_set_next((s8 *)network_format_answer);
}
