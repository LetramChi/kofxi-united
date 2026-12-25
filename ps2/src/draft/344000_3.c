/* 0x344000-0x344FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_01DFBE90;

extern s32 func_00344650();
extern s32 func_00344CA0();
extern s32 task_set_next(s32 (*)());
extern void func_00344610(void);
extern void func_00344C70(void);

/* 0x344610 */
void func_00344610(void) {
    D_01DFBE90 = 0x3C;
    task_set_next(func_00344650);
    func_00344650();
}

/* 0x344C70 */
void func_00344C70(void) {
    D_01DFBE90 = 0;
    task_set_next(func_00344CA0);
    func_00344CA0();
}
