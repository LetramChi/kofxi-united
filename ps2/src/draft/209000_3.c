/* 0x209000-0x209FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_003EF970[];
extern s32 *D_01DFBEB0[];
extern s8 D_003EF830[];
extern s8 D_01C09C00[];
extern s8 D_01C09C10[];
extern u16 D_01DFBE90;

extern s32 *func_00155B50(s32, void *, s32, s32, s32);
extern void func_002099E0(s32, s32);
extern void func_00209A40(void);
extern void func_00209B00(void);
extern void func_00209B70(void);
extern void func_0021F1C8(void *, void *, void *);
extern void func_0021FB60(void *, void *, void *);
extern void task_set_next(void (*)(void));

/* 0x2099E0 */
void func_002099E0(s32 a, s32 i) {
    s32 **p = &D_01DFBEB0[i];
    if (*p) {
        (*p)[2] = a;
        return;
    }
    *p = func_00155B50(a, D_003EF970, 0, 0, 0);
}

/* 0x209A40 */
void func_00209A40(void) {
    (*(volatile u16 *)(s32)&D_01DFBE90)--;
    if (*(volatile u16 *)(s32)&D_01DFBE90 == 0) {
        func_0021F1C8(D_003EF830, D_01C09C10, D_01C09C00);
        task_set_next(func_00209B70);
        func_00209B70();
    }
}

/* 0x209B00 */
void func_00209B00(void) {
    (*(volatile u16 *)(s32)&D_01DFBE90)--;
    if (*(volatile u16 *)(s32)&D_01DFBE90 == 0) {
        func_0021FB60(D_003EF830, D_01C09C10, D_01C09C00);
        task_set_next(func_00209B70);
        func_00209B70();
    }
}
