/* 0x209000-0x209FFF, part 8: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 func_001A3420(s32, s32, s32);
extern s32 task_set_next(s8 *);
extern void func_00209F40(void);
extern void func_00209F80();

/* 0x209F40 */
void func_00209F40(void) {
    if (func_001A3420(3, 0, 0x2000) != 0) {
        task_set_next((s8 *)func_00209F80);
    }
}
