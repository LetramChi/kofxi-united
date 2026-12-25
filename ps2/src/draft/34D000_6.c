/* 0x34D000-0x34DFFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 task_set_next(s8 *);
extern void func_0034DCD0(void);
extern void func_0034E0E0();

/* 0x34DCD0 */
void func_0034DCD0(void) {
    task_set_next((s8 *)func_0034E0E0);
}
