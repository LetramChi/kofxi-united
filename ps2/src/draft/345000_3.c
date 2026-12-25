/* 0x345000-0x345FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01DE4378;
extern s8 *D_01DFBE80;
extern s8 *D_01DFBE84;
extern u16 D_01DFBE90;

extern s32 func_00156350(s8 *, s8 *);
extern s32 func_001A48C0(u16);
extern s32 func_002099E0(s8 *, s32);
extern s32 task_set_next(s8 *);
extern void func_00343FF0();
extern void func_00344000();
extern void func_003445C0();
extern void func_00344840();
extern void func_00345790(void);
extern void func_003457E0(void);
extern void func_00345850();
extern void func_00345970();
extern void func_00345AE0();

/* 0x345790 */
void func_00345790(void) {
    func_001A48C0(D_01DFBE90);
    func_002099E0((s8 *)func_00343FF0, 1);
    func_00156350((s8 *)func_003445C0, (s8 *)func_00344840);
}

/* 0x3457E0 */
void func_003457E0(void) {
    func_001A48C0(D_01DFBE90);
    func_002099E0((s8 *)func_00344000, 1);
    D_01DE4378 = 1;
    D_01DFBE80 = (s8 *)func_00345970;
    D_01DFBE84 = (s8 *)func_00345AE0;
    task_set_next((s8 *)func_00345850);
}
