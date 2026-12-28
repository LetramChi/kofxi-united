/* 0x345000-0x345FFF, part 7: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 g_task_count;
extern s16 g_task_count2;
extern s32 (*g_task_shared)(void);
extern s32 D_01DFBE84;
extern s32 D_01DFBE88;

extern void network_state_wait(void);
extern void network_state_wait_of(s32 (*f)(void), s32, s16, s16, u64);
extern void task_set_next(void (*)(void));

/* 0x345DB0 */
void network_state_wait_of(s32 (*f)(void), s32 r, s16 a, s16 b, u64 t) {
    D_01DFBE84 = r;
    g_task_shared = f;
    g_task_count = a;
    g_task_count2 = b;
    D_01DFBE88 = t;
    task_set_next(network_state_wait);
}
