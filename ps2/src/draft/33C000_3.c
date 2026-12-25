/* 0x33C000-0x33CFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01DDE8C8;
extern s8 D_009E8B10[];
extern u8 D_009E9730;

extern s32 func_001271D0(s8 *, s8 *, s32);
extern void func_0033CFC0(void);

/* 0x33CFC0 */
void func_0033CFC0(void) {
    u16 temp_a0;
    u16 temp_v1;
    s8 *temp_a2;

    temp_a2 = D_009E8B10 + (D_009E9730 * 0x4B4);
    temp_v1 = FIELD((s32)temp_a2, u16, 2);
    if ((s32)temp_v1 > 0) {
        FIELD(temp_a2, u16, 2) = (u16)(temp_v1 - 1);
        temp_a0 = FIELD(temp_a2, u16, 2);
        if ((s32)temp_a0 >= D_01DDE8C8) {
            func_001271D0(temp_a2 + (D_01DDE8C8 * 2) + 4, temp_a2 + ((D_01DDE8C8 + 1) * 2) + 4,
                          ((temp_a0 - D_01DDE8C8) + 1) * 2);
        }
    }
    if (D_01DDE8C8 > 0) {
        D_01DDE8C8 -= 1;
    }
}
