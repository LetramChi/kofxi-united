/* 0x344000-0x344FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01DE4378;

extern s32 func_0014E3F0(s32, s32);
extern u16 func_001A3420(u8, s32, s32);
extern void func_00156350(s32, s32);
extern void func_00300F90();
extern void func_00344380();
extern void func_003448D0(void);
extern void func_00344990();
extern void task_set_next(s8 *);

/* 0x3448D0 */
void func_003448D0(void) {
    s32 temp_s0;

    temp_s0 = func_001A3420(3U, 0, 0) & 0xFFFF;
    if (temp_s0 & 0xA0) {
        func_0014E3F0(0x125, 0);
        D_01DE4378 = !D_01DE4378;
    }
    if (temp_s0 & 0x2000) {
        if (D_01DE4378 == 0) {
            func_0014E3F0(0x126, 0);
            func_00156350((s32)func_00300F90, (s32)func_00344990);
        } else {
            func_0014E3F0(0x13E, 0);
            task_set_next((s8 *)func_00344380);
        }
    }
}
