/* 0x322000-0x322FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_01DCF010;
extern s32 D_01DCF02C;
extern s32 D_01DCF030;

extern void func_00322180(void);

/* 0x322180 */
void func_00322180(void) {
    if (D_01DCF030 < D_01DCF02C) {
        D_01DCF010 = (s16)D_01DCF02C;
    }
}
