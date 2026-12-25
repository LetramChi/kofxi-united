/* 0x312000-0x312FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_01DFBE90;
extern s32 D_01D4D930;
extern s32 D_01DE4378;
extern u8 D_01D4D938;
extern u8 D_01D4D940;

extern s32 func_0014E3F0(s32, s32);
extern s32 func_00311F50(u8, u8);
extern u16 func_001A3420(u8, s32, s32);
extern void func_0020EB80(s32);
extern void func_003122B0(void);
extern void func_003123D0();
extern void func_003125D0(s32, s32);
extern void func_00312630();
extern void func_00312820(void);
extern void func_003464B0();
extern void task_set_next(s8 *);

/* 0x3122B0 */
void func_003122B0(void) {
    if (D_01D4D930 != 0) {
        func_00311F50(D_01D4D940, D_01D4D938);
        D_01D4D930 = 0;
    }
}

/* 0x3125D0 */
void func_003125D0(s32 arg0, s32 arg1) {
    if (arg0 == 0xA) {
        func_0020EB80(arg1);
        D_01DFBE90 = (s16)-arg1;
    } else {
        D_01DFBE90 = 0;
    }
    task_set_next((s8 *)func_00312630);
}

/* 0x312820 */
void func_00312820(void) {
    s16 temp_v0;

    temp_v0 = func_001A3420(3U, 0, 0);
    if (temp_v0 & 0xA0) {
        func_0014E3F0(0x125, 0);
        D_01DE4378 = !D_01DE4378;
    } else {
        if (temp_v0 & 0x2000) {
            func_0014E3F0(0x126, 0);
            if (D_01DE4378 != 0) {
                task_set_next((s8 *)func_003464B0);
                return;
            }
            task_set_next((s8 *)func_003123D0);
        }
    }
}
