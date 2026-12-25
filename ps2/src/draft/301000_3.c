/* 0x301000-0x301FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01CB0CB0[];
extern s32 D_01CB0CE0[];
extern s8 D_01CC1E80[][0x60];
extern s8 D_01CC2180[][0x60];

extern void func_001014C8(void *, s16, s32, s32, s32, s32, s32, s32);
extern void func_003019D0(u8, s32);
extern void func_00301AC0(void);
extern void func_00302020(void);

/* 0x3019D0 */
void func_003019D0(u8 i, s32 at) {
    func_001014C8(D_01CC2180[i], i * 512 + 0x3480, 4, 0x13, 0, 0, 0x100, 0x200);
    func_001014C8(D_01CC1E80[i], i * 4 + 0x3E80, 1, 0, 0, 0, 16, 16);
    D_01CB0CE0[i] = at;
    D_01CB0CB0[i] = at + 0x400;
    func_00301AC0();
    func_00302020();
}
