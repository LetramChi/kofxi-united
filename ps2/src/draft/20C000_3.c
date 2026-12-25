/* 0x20C000-0x20CFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;

extern s32 *D_01C0A488;
extern s8 *D_01C0A480;
extern u32 D_009BE688;

extern void func_00102810(s32, s32);
extern void func_0010CEE0(s8);
extern void func_0020C440(s32, s32);
extern void func_0020C550(void);

/* 0x20C550 */
void func_0020C550(void) {
    s32 temp_v0;
    s128_1A0F90 *temp_v0_2;
    s32 var_s0;
    for (var_s0 = 0; var_s0 < 3; var_s0 += 1) {
        func_0020C440(var_s0, var_s0 + 1);
    }
    *((s128_1A0F90 *)D_01C0A488) = 0;
    temp_v0 = D_01C0A480 - D_01C0A488;
    var_s0 = temp_v0 >> 4;
    if (temp_v0 < 0) {
        var_s0 = (temp_v0 + 0xF) >> 4;
    }
    *D_01C0A488 = var_s0 + 0x0FFFFFFF;
    temp_v0_2 = D_01C0A488 + (var_s0 * 4);
    *temp_v0_2 = 0;
    *((s32 *)temp_v0_2) = 0x70000000;
    func_0010CEE0(0);
    func_00102810(D_009BE688, (s32)D_01C0A488);
}
