/* 0x33B000-0x33BFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_01DDE8A8;
extern s32 D_01DDE8C8;
extern s8 D_009E8B10[];
extern s8 D_01DDE888;
extern u16 D_003D33F0;
extern u8 D_009E9730;

extern s32 func_00155DA0(s8 *, s32);
extern s32 func_003059E0(s8 *);
extern s32 func_0033C3D0(u16, s32, u8);
extern void func_0033BA50(s32);
extern void func_0033BB30();
extern void func_0033D070();

/* 0x33BA50 */
void func_0033BA50(s32 arg0) {
    s32 var_s0;
    s32 temp_a1;
    u16 *var_a0;
    u16 temp_s2;

    temp_a1 = D_009E9730 * 0x4B4;
    temp_s2 = FIELD((D_01DDE8C8 * 2) + (D_009E8B10 + temp_a1), u16, 4);
    var_s0 = 0;
    D_01DDE8A8 = 0;
    if ((temp_s2 != 0) && (func_0033C3D0(temp_s2, temp_a1, D_009E9730) == 0)) {
        var_a0 = &D_003D33F0;
    loop_3:
        if (!(temp_s2 & 0xFFFF & *var_a0)) {
            var_s0 += 1;
            var_a0 += 1;
            if (var_s0 >= 0xF) {

            } else {
                goto loop_3;
            }
        }
    }
    D_01DDE8A8 = var_s0;
    D_01DDE888 = 0;
    func_003059E0((s8 *)func_0033D070);
    func_00155DA0((s8 *)func_0033BB30, arg0);
}
