/* 0x312000-0x312FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 g_task_count2;
extern s32 D_01DA29D0;
extern s32 D_01DA29DC;

extern s32 func_00273A80(s32);
extern s32 func_00273E90(s32 *);
extern s32 task_set_next(s8 *);
extern void patch_cancel_wait(void);
extern void patch_error_wait();

/* 0x3126E0 */
void patch_cancel_wait(void) {
    D_01DA29DC = 0;
    func_00273E90(&D_01DA29D0);
    if (D_01DA29D0 == 2) {
        func_00273A80(2);
        g_task_count2 = 0x1E;
        task_set_next((s8 *)patch_error_wait);
    }
}
