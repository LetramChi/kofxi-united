/* 0x345000-0x345FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 (*g_task_shared)(void);
extern s32 D_01DFBE84;
extern u16 g_task_count;
extern u16 g_task_count2;
extern void (*D_01DFBE88)(void);

extern void network_state_wait(void);
extern void network_failure(u16);
extern void task_set_next(void (*)(void));

/* 0x345CF0 */
void network_state_wait(void) {
    if (D_01DFBE84 != g_task_shared()) {
        task_set_next(D_01DFBE88);
        return;
    }
    (*(volatile u16 *)(s32)&g_task_count)--;
    if (*(volatile u16 *)(s32)&g_task_count == 0) {
        network_failure(g_task_count2);
    }
}
