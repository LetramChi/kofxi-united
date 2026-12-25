/* 0x308000-0x308FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 *D_01D347BC;
extern s8 D_01D347A0[];

extern s32 func_003087C0(s8 *, s8 *);
extern s32 func_00308860(s8 *, s32);
extern s8 *func_00308800(s8 *, s8 *);
extern void func_00308AD0(void);

/* 0x308AD0 */
void func_00308AD0(void) {
    s8 *temp_a1;
    s8 *var_s0;

    var_s0 = D_01D347BC;
    if (var_s0 != NULL) {
        do {
            temp_a1 = FIELD((s32)var_s0, s8 *, 8);
            if (FIELD(temp_a1, s32, 0x28) == 3) {
                FIELD(FIELD(var_s0, s8 *, 8), s32, 0x20) =
                    func_00308860(D_01D347A0, FIELD(FIELD(func_00308800(D_01D347A0, temp_a1), s8 *, 8), s32, 0x60));
            } else {
                FIELD(FIELD(var_s0, s8 *, 8), s32, 0x20) = func_003087C0(D_01D347A0, temp_a1);
            }
            var_s0 = FIELD(var_s0, s8 *, 4);
        } while (var_s0 != NULL);
    }
}
