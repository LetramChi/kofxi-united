/* 0x32F000-0x32FFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01DDE7E8;
extern u8 D_01DDE810;
extern u8 D_01DDE818;

extern void func_00155CA0(void);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8, s32, u8);
extern void func_0032FE70(void);

/* 0x32FE70 */
void func_0032FE70(void) {
    if (D_01DDE818 == 0) {
        func_00155CA0();
        return;
    }
    D_01DDE7E8 += 2;
    if (D_01DDE7E8 > 30) {
        D_01DDE7E8 = 30;
        func_00155CA0();
        D_01DDE810 |= 8;
    }
    func_00302EA0(0, -0x10, -1, 0x280, D_01DDE7E8 * 8, 0, 0, 0x10, 0x10, 0xFF, 0, 0);
    func_00302EA0(0, 0x1D0 - D_01DDE7E8 * 8, -1, 0x280, D_01DDE7E8 * 8, 0, 0, 0x10, 0x10, 0xFF, 0, 0);
}
