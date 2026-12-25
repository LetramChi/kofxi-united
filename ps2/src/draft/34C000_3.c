/* 0x34C000-0x34CFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_009E9478;
extern s8 *D_003D40A0;
extern s8 *D_01DDEAB8;
extern s8 *D_01DDEAD0;
extern s8 D_003D4420[];
extern s8 D_01DDFF88[];
extern s8 D_01DE21D0[];
extern s8 D_01DEDDC0[];

extern s32 func_00156350(s8 *, s8 *);
extern s32 func_0034C750(s32, s8 *);
extern s32 task_set_next(s8 *);
extern void func_00346F30();
extern void func_0034C9F0(void);
extern void func_0034CA50();
extern void func_0034CDF0(void);
extern void func_0034CE40();

/* 0x34C9F0 */
void func_0034C9F0(void) {
    s32 var_s1;
    s8 *var_s0;

    var_s1 = 0;
    var_s0 = D_01DEDDC0;
    do {
        func_0034C750(var_s1 + 0xA, var_s0 + 0x10);
        var_s1 += 1;
        var_s0 += 0x74;
    } while (var_s1 < 0xA);
    task_set_next((s8 *)func_0034CA50);
}

/* 0x34CDF0 */
void func_0034CDF0(void) {
    D_009E9478 = 0x100;
    D_01DDEAB8 = D_01DDFF88;
    D_01DDEAD0 = D_003D4420;
    D_003D40A0 = D_01DE21D0;
    func_00156350((s8 *)func_00346F30, (s8 *)func_0034CE40);
}
