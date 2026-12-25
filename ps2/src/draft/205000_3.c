/* 0x205000-0x205FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 *D_009EB7D0;
extern u8 *D_01C09BF8;

extern void func_00203A70();
extern void func_002054B0(void);

/* 0x2054B0 */
void func_002054B0(void) {
    u32 sp1C;

    func_00203A70(
        &sp1C,
        (s16)FIELD((FIELD(D_01C09BF8, s32, 0x5C) * 0x10) + (FIELD((s32)D_01C09BF8, u8, 0x65) + (u32)D_01C09BF8), u8,
                   0x524),
        FIELD(D_01C09BF8, u8, 0x64) + 1);
    FIELD((s32)D_009EB7D0, s32, 0x3D4) = (s32)sp1C;
}
