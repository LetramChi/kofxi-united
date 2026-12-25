/* 0x312000-0x312FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_01DFBE92;
extern u16 D_01DFBE90;

extern s32 func_001A4810(u16);
extern s32 func_002099E0(s8 *, s32);
extern s32 func_00273A80();
extern s32 func_00273D78();
extern s32 func_003431D0();
extern s32 task_set_next(s8 *);
extern void func_00312360();
extern void func_003123A0();
extern void func_00312630(void);
extern void func_003126E0();
extern void func_00312740();

/* 0x312630 */
void func_00312630(void) {
    func_003431D0();
    func_001A4810(D_01DFBE90);
    if (D_01DFBE90 != 0) {
        func_002099E0((s8 *)func_003123A0, 1);
    } else {
        func_002099E0((s8 *)func_00312360, 1);
    }
    if (func_00273A80() == -3) {
        func_00273D78();
        task_set_next((s8 *)func_003126E0);
        return;
    }
    D_01DFBE92 = 0x1E;
    task_set_next((s8 *)func_00312740);
}
