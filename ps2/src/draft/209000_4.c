/* 0x209000-0x209FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_01DFBE90;
extern s32 D_01DE4378;
extern s8 *next_task;

extern s32 func_00225EF8(s32);
extern s32 func_00343180(void);
extern void func_001A47C0(s32);
extern void func_001A48C0(s32);
extern void func_00209830();
extern void func_002099E0(s32, s32);
extern void func_00209AB0(void);
extern void func_00209B00();
extern void func_00209C90(void);
extern void func_00209F80(void);
extern void func_00209FD0(void);
extern void func_0020A010();
extern void func_00344000();
extern void func_00346930();
extern void task_set_next(s8 *);

/* 0x209AB0 */
void func_00209AB0(void) {
    func_00225EF8(0);
    func_001A47C0(0);
    func_002099E0((s32)func_00209830, 1);
    D_01DFBE90 = 4;
    task_set_next((s8 *)func_00209B00);
}

/* 0x209C90 */
void func_00209C90(void) {
    func_00225EF8(0);
    task_set_next(next_task);
}

/* 0x209F80 */
void func_00209F80(void) {
    if (func_00343180() != 0) {
        task_set_next((s8 *)func_00346930);
        return;
    }
    task_set_next((s8 *)func_00209FD0);
}

/* 0x209FD0 */
void func_00209FD0(void) {
    func_001A48C0(0x20);
    func_002099E0((s32)func_00344000, 1);
    D_01DE4378 = 0;
    task_set_next((s8 *)func_0020A010);
}
