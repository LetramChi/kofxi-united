/* 0x139000-0x139FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern u8 D_00415D28;
extern u8 D_01DCF360;

extern s32 func_00155DA0(s8 *, s32);
extern void func_00139560(s32);
extern void func_001395B0();

/* 0x139560 */
void func_00139560(s32 arg0) {
    if ((D_00415D28 == 0) && (D_01DCF360 == 0xFF)) {
        func_00155DA0((s8 *)func_001395B0, arg0);
    }
}
