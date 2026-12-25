/* 0x321000-0x321FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 *D_01DC03C0;
extern s8 *D_01DC03C4;
extern s8 *D_01DC03C8;
extern s8 *D_01DC03CC;
extern s8 *D_01DC03D0;
extern s8 *D_01DC03D4;
extern u8 D_01DC03A0;
extern u8 D_01DC03A4;
extern u8 D_01DC03A8;
extern u8 D_01DC03AC;
extern u8 D_01DC03B0;
extern u8 D_01DC03B4;

extern s32 func_0018EA60(s32);
extern s32 func_003211F0(void);
extern s32 func_00321410(s8 *, s32);
extern s32 func_003215D0(s32);
extern s32 func_00321640(void);
extern void func_0014BC30(u8);

/* 0x3211F0 */
s32 func_003211F0(void) {
    func_003215D0(0x30);
    func_0014BC30(2U);
    func_0018EA60(0x31);
    func_00321410(D_01DC03C0, (s32)D_01DC03A0);
    func_00321410(D_01DC03C4, (s32)D_01DC03A4);
    func_00321410(D_01DC03C8, (s32)D_01DC03A8);
    func_00321410(D_01DC03CC, (s32)D_01DC03AC);
    func_00321410(D_01DC03D0, (s32)D_01DC03B0);
    func_00321410(D_01DC03D4, (s32)D_01DC03B4);
    return 1;
}

/* 0x321640 */
s32 func_00321640(void) {
    return 0;
}
