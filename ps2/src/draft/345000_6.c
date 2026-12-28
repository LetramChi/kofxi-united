/* 0x345000-0x345FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 g_task_count;
extern s16 g_task_count2;
extern s32 g_task_shared;
extern s32 D_01DFBE84;
extern s32 D_01DFBE88;
extern s32 current_task;

extern void network_state_wait();
extern void network_state_wait_change(s32, s32, s16, s16);
extern void task_set_next(s8 *);

/* 0x345D70 */
void network_state_wait_change(s32 arg0, s32 arg1, s16 arg2, s16 arg3) {
    g_task_shared = arg0;
    D_01DFBE84 = arg1;
    g_task_count = arg2;
    g_task_count2 = arg3;
    D_01DFBE88 = current_task;
    task_set_next((s8 *)network_state_wait);
}
