/* 0x209000-0x209FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 g_task_count;
extern s32 g_network_cursor;
extern s8 *next_task;

extern s32 func_00225EF8(s32);
extern s32 network_connected(void);
extern void network_picture_load(s32);
extern void network_message_picture_load(s32);
extern void network_message_draw();
extern void network_draw_task_set(s32, s32);
extern void network_relogin_start(void);
extern void network_relogin_wait();
extern void network_login_next(void);
extern void network_error_next(void);
extern void network_retry_ask(void);
extern void network_retry_answer();
extern void network_question_ask();
extern void network_line_cut_message();
extern void task_set_next(s8 *);

/* 0x209AB0 */
void network_relogin_start(void) {
    func_00225EF8(0);
    network_picture_load(0);
    network_draw_task_set((s32)network_message_draw, 1);
    g_task_count = 4;
    task_set_next((s8 *)network_relogin_wait);
}

/* 0x209C90 */
void network_login_next(void) {
    func_00225EF8(0);
    task_set_next(next_task);
}

/* 0x209F80 */
void network_error_next(void) {
    if (network_connected() != 0) {
        task_set_next((s8 *)network_line_cut_message);
        return;
    }
    task_set_next((s8 *)network_retry_ask);
}

/* 0x209FD0 */
void network_retry_ask(void) {
    network_message_picture_load(0x20);
    network_draw_task_set((s32)network_question_ask, 1);
    g_network_cursor = 0;
    task_set_next((s8 *)network_retry_answer);
}
