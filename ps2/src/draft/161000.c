/* 0x161000-0x161FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern f32 fixed_8_8_to_float(s32);
extern s32 movement_value_start(u16 *, s8 *, s32);

/* 0x161D40 */
s32 movement_value_start(u16 *arg0, s8 *arg1, s32 arg2) {
    f32 temp_f0;
    s32 temp_v1;

    temp_f0 = fixed_8_8_to_float((s32)*arg0);
    temp_v1 = arg2 & 0xFF;
    switch (temp_v1) {
    case 1:
        FIELD(arg1, f32, 0) = temp_f0;
        FIELD(arg1, s32, 8) = 0;
        FIELD(arg1, s32, 0x10) = 0;
        break;
    case 2:
        FIELD(arg1, f32, 4) = temp_f0;
        FIELD(arg1, s32, 0xC) = 0;
        FIELD(arg1, s32, 0x14) = 0;
        break;
    }
    return 2;
}
