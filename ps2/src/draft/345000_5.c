/* 0x345000-0x345FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 (*D_01DFBE80)(void);
extern s32 D_01DFBE84;
extern u16 D_01DFBE90;
extern u16 D_01DFBE92;
extern void (*D_01DFBE88)(void);

extern void func_00345CF0(void);
extern void func_00346C60(u16);
extern void task_set_next(void (*)(void));

/* 0x345CF0 */
void func_00345CF0(void) {
    if (D_01DFBE84 != D_01DFBE80()) {
        task_set_next(D_01DFBE88);
        return;
    }
    (*(volatile u16 *)(s32)&D_01DFBE90)--;
    if (*(volatile u16 *)(s32)&D_01DFBE90 == 0) {
        func_00346C60(D_01DFBE92);
    }
}
