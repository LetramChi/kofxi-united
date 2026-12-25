/* 0x163000-0x163FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_00361DF0[];

extern s32 func_00163150(s32, s32);
extern s32 func_0018EA60(s32);

/* 0x163150 */
s32 func_00163150(s32 arg0, s32 arg1) {
    u8 temp_a0;

    temp_a0 = *(u8 *)(((arg1 & 0xFF) * 2) + (D_00361DF0 + (arg0 * 4)));
    if (temp_a0 != 0xFF) {
        func_0018EA60((s32)temp_a0);
        return 1;
    }
    return 0;
}
