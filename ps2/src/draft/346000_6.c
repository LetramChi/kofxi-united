/* 0x346000-0x346FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01DDEAD8;
extern s32 next_task;
extern s8 D_00405180[];

extern s32 scePrintf(s8 *);
extern s32 task_set_next(s32);
extern void network_failure_next(void);

/* 0x346C20 */
void network_failure_next(void) {
    D_01DDEAD8 = next_task;
    scePrintf(D_00405180);
    task_set_next(D_01DDEAD8);
}
