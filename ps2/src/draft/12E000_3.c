/* 0x12E000-0x12EFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_00411D10;
extern s8 D_00411DF0[];

extern s32 func_0012EDD0(void);
extern s32 func_0019F680(s8 *, s32, s32);
extern s32 func_0032C8B0(s32, s32);

/* 0x12EDD0 */
s32 func_0012EDD0(void) {
    s32 temp_v0;

    temp_v0 = func_0032C8B0(5, 0xF);
    D_00411D10 = temp_v0;
    func_0019F680(D_00411DF0, temp_v0, 0x200);
    return 1;
}
