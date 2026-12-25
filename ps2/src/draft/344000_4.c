/* 0x344000-0x344FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01DE42F8;
extern u16 *D_003D4050;
extern u16 *D_003D4058;
extern u16 D_01DFBE90;
extern void (*next_task)(void);

extern u16 func_001A3420(s32, s32, s32);
extern void func_0014E3F0(s32, s32);
extern void func_002099E0(void (*)(void), s32);
extern void func_00344650(void);
extern void func_003447D0(void);
extern void func_00344CA0(void);
extern void func_00344D10(void);
extern void func_00344D70(void);
extern void func_00344FA0(void);
extern void func_00345020(void);
extern void task_set_next(void (*)(void));

/* 0x344650 */
void func_00344650(void) {
    (*(volatile u16 *)(s32)&D_01DFBE90)--;
    if (*(volatile u16 *)(s32)&D_01DFBE90 == 0) {
        func_0014E3F0(0x126, 0);
        task_set_next(next_task);
    }
    if (func_001A3420(3, 0, 0x2000)) {
        func_0014E3F0(0x126, 0);
        task_set_next(next_task);
    }
}

/* 0x344D10 */
void func_00344D10(void) {
    u16 *p = (u16 *)(s32)&D_01DFBE90;
    if (*p + 1 >= D_01DE42F8) {
        task_set_next(func_00344D70);
    } else {
        ++*p;
        task_set_next(func_00344CA0);
        func_00344CA0();
    }
}

/* 0x344FA0 */
void func_00344FA0(void) {
    (*(volatile u16 *)(s32)&D_01DFBE90)--;
    if (*(volatile u16 *)(s32)&D_01DFBE90 == 0) {
        D_003D4050[0] = 0xFFFF;
        D_003D4058[0] = 0xFFFF;
        func_002099E0(func_003447D0, 1);
        task_set_next(func_00345020);
        func_00345020();
    }
}
