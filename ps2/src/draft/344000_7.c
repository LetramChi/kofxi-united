/* 0x344000-0x344FFF, part 7: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_01DFBE90;

extern s32 func_001A48C0(s32);
extern s32 func_002099E0(s8 *, s32);
extern s32 task_set_next(s8 *);
extern void func_00343FF0();
extern void func_00344F50(void);
extern void func_00344FA0();

/* 0x344F50 */
void func_00344F50(void) {
    func_001A48C0(0x2C);
    func_002099E0((s8 *)func_00343FF0, 1);
    D_01DFBE90 = 0x1E;
    task_set_next((s8 *)func_00344FA0);
}
