/* 0x345000-0x345FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_01DFBE90;
extern s16 D_01DFBE92;
extern s32 D_01DFBE80;
extern s32 D_01DFBE84;
extern s32 D_01DFBE88;
extern s32 current_task;

extern void func_00345CF0();
extern void func_00345D70(s32, s32, s16, s16);
extern void task_set_next(s8 *);

/* 0x345D70 */
void func_00345D70(s32 arg0, s32 arg1, s16 arg2, s16 arg3) {
    D_01DFBE80 = arg0;
    D_01DFBE84 = arg1;
    D_01DFBE90 = arg2;
    D_01DFBE92 = arg3;
    D_01DFBE88 = current_task;
    task_set_next((s8 *)func_00345CF0);
}
