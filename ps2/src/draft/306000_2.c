/* 0x306000-0x306FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_009BDA40;
extern s32 D_01DDE8E8;
extern s8 D_004035A8[];
extern u8 D_009E9730;

extern s32 func_0014D1F0();
extern s32 func_00155A10();
extern s32 func_001A0430();
extern s32 func_001A0910();
extern s32 func_001A1C70();
extern s32 func_001A4B00();
extern s32 func_00305940();
extern s32 func_0032C7D0();
extern s32 func_0032FAF0();
extern s32 func_00336A10(s32, s8);
extern s32 func_003505C0();
extern u16 func_001A3420(s32, s32, s32);
extern void func_0014E3F0(s32, s32);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003059E0(void (*)(void));
extern void func_003066E0(void);
extern void func_00306E50(void);
extern void func_00306EC0(void);
extern void func_003397F0(s32, s32, s8 *, s32);
extern void func_00339F20(s32, s32, s32);
extern void func_00354360(void);

/* 0x3066E0 */
void func_003066E0(void) {
    if (D_009BDA40 > 0) {
        D_009BDA40 = 300;
    }
    if ((s16)func_001A3420(D_009E9730, 0, 0) & 0xA0) {
        func_0014E3F0(0x125, 0);
        D_01DDE8E8 = !D_01DDE8E8;
    } else if (func_00336A10(0x2000, D_009E9730 + 1)) {
        func_0014E3F0(0x126, 0);
        if (D_01DDE8E8 == 1) {
            func_003059E0(func_00354360);
        } else {
            func_003059E0(func_00306EC0);
        }
    }
    func_00302EA0(-0x60, -0x60, -2, 0x300, 0x240, 0, 0, 0x20, 0x20, 0xFF, 0, 1);
    func_003397F0(0x140, 0xA4, D_004035A8, 0);
    func_00339F20(0x140, 0xC8, D_01DDE8E8);
}

/* 0x306E50 */
void func_00306E50(void) {
    func_00155A10();
    func_0014D1F0();
    func_001A1C70();
    func_001A4B00();
    func_0032C7D0();
    func_0032FAF0();
    func_001A0910();
    func_001A0430();
    func_00305940();
    func_003505C0();
}
