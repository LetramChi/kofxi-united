/* 0x20E000-0x20EFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 func_0020E6F0(s32, s32, s32);
extern void func_0020E800(s32, s32, s32, s32);

/* 0x20E800 */
void func_0020E800(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_0020E6F0(arg1, arg2 + (arg0 * 0x10), arg3);
}
