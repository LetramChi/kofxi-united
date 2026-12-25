/* 0x131000-0x131FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_00415608;
extern s32 D_004159C0;
extern s8 D_0035D840[];

extern s32 func_0018F5A0(u32);
extern s32 func_0032C8E0(s32);
extern s32 njReleaseTexture(s8 *);
extern void func_00131C70(void);

/* 0x131C70 */
void func_00131C70(void) {
    s32 *var_v1;
    u32 var_a0;

    njReleaseTexture(D_0035D840);
    func_0032C8E0(1);
    var_a0 = 0;
    var_v1 = &D_004159C0;
    do {
        var_a0 += 1;
        *var_v1 = 0;
        var_v1 += 1;
    } while (var_a0 < 0x36U);
    D_00415608 = 0;
    func_0018F5A0(var_a0);
}
