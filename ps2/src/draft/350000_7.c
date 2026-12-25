/* 0x350000-0x350FFF, part 7: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_003D9650;
extern s8 D_00405380[];
extern s8 D_01DDFE58[];
extern s8 D_01DDFE60[];
extern u16 D_01DFBE96;

extern s32 func_0010F948(s8 *, s32);
extern s32 func_002EDA40(s8 *, s8 *);
extern s32 func_00346C60();
extern s32 task_set_next(s8 *);
extern void func_00350AF0(void);
extern void func_00350BA0();

/* 0x350AF0 */
void func_00350AF0(void) {
    s32 temp_v0;

    temp_v0 = func_002EDA40(D_01DDFE60, D_01DDFE58);
    if (temp_v0 == 5) {
        D_01DFBE96 = 0x4B0;
        task_set_next((s8 *)func_00350BA0);
    }
    if (temp_v0 != D_003D9650) {
        func_0010F948(D_00405380, temp_v0);
        D_003D9650 = temp_v0;
    }
    D_01DFBE96 = (D_01DFBE96 - 1);
    if (D_01DFBE96 == 0) {
        func_00346C60(9);
    }
}
