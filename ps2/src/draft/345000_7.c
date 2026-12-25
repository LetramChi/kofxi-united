/* 0x345000-0x345FFF, part 7: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_01DFBE90;
extern s16 D_01DFBE92;
extern s32 (*D_01DFBE80)(void);
extern s32 D_01DFBE84;
extern s32 D_01DFBE88;

extern void func_00345CF0(void);
extern void func_00345DB0(s32 (*f)(void), s32, s16, s16, u64);
extern void task_set_next(void (*)(void));

/* 0x345DB0 */
void func_00345DB0(s32 (*f)(void), s32 r, s16 a, s16 b, u64 t) {
    D_01DFBE84 = r;
    D_01DFBE80 = f;
    D_01DFBE90 = a;
    D_01DFBE92 = b;
    D_01DFBE88 = t;
    task_set_next(func_00345CF0);
}
