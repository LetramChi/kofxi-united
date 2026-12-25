/* 0x13B000-0x13BFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_00415BF0;

extern s32 func_00137130(s32, s32);
extern s32 func_0013B290();
extern s32 func_0013B360();
extern void func_0013B420(s32);

/* 0x13B420 */
void func_0013B420(s32 arg0) {
    D_00415BF0 = 0;
    func_0013B290();
    func_00137130(arg0, func_0013B360() & 0xFF);
}
