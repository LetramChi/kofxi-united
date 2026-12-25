/* 0x306000-0x306FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_01DDE818;
extern u8 game_mode;

extern s32 func_00301AE0(s32, s32);
extern void func_003059E0(s32);
extern void func_00305A00();
extern void func_00305DF0();
extern void func_003061F0();
extern void func_00306830();
extern void func_00306C90(void);

/* 0x306C90 */
void func_00306C90(void) {
    func_00301AE0(0, 9);
    D_01DDE818 = 0;
    switch (game_mode) {
    case 14:
        func_003059E0((s32)func_00305A00);
        return;
    case 1:
    case 3:
    case 5:
        func_003059E0((s32)func_00306830);
        return;
    case 7:
        func_003059E0((s32)func_003061F0);
        return;
    default:
        func_003059E0((s32)func_00305DF0);
        return;
    }
}
