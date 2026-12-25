/* 0x349000-0x349FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01DE4378;
extern s32 D_01DFBE88;
extern s32 D_01DFBE9C;
extern s32 D_01DFBEA0;
extern s32 D_01DFBEB0;
extern s32 D_01DFBEB4;
extern s32 D_01DFBEB8;
extern s8 D_003D64C0[];
extern s8 D_003D6610[];
extern s8 D_003D6700[];
extern s8 D_009E9738;

extern s32 func_00155A10();
extern s32 func_00156350(s32, s32);
extern s32 func_002099E0(s8 *, s32);
extern s32 func_0020A460();
extern s32 func_0020E310(s8 *, s8 *);
extern s32 func_0020E910(s32, s8 *, s8 *);
extern s32 func_00343460(s8 *);
extern u16 func_001A3420(s32, s32, s32);
extern u8 func_00342AF0(u8, u8, u16);
extern void func_0014E3F0(s32, s32);
extern void func_00343580(void (*)(void));
extern void func_00348D80();
extern void func_00349160(void);
extern void func_003491B0(void);
extern void func_00349200(void);
extern void func_00349240(void);
extern void func_00349280(void);
extern void func_00349390(void);
extern void func_003493B0();
extern void func_00349680();
extern void func_00349950(void);
extern void func_00349970(void);
extern void func_003499D0(void);
extern void func_00349A30();
extern void func_00349BA0();
extern void func_0034A940(void);
extern void task_set_next(s8 *);

/* 0x349160 */
void func_00349160(void) {
    D_009E9738 = 0;
    func_00155A10();
    D_01DFBEB0 = 0;
    D_01DFBEB4 = 0;
    D_01DFBEB8 = 0;
    func_00156350(D_01DFBE9C, D_01DFBEA0);
}

/* 0x3491B0 */
void func_003491B0(void) {
    func_0020A460();
    func_0020E910(D_01DE4378, D_003D64C0, D_003D6700);
    func_0020E310(D_003D64C0, D_003D6610);
}

/* 0x349200 */
void func_00349200(void) {
    D_01DE4378 = 0;
    func_002099E0((s8 *)func_003491B0, 1);
    func_00343460((s8 *)func_00349280);
}

/* 0x349240 */
void func_00349240(void) {
    D_01DE4378 = D_01DFBE88;
    func_002099E0((s8 *)func_003491B0, 1);
    func_00343460((s8 *)func_00349280);
}

/* 0x349280 */
void func_00349280(void) {
    u16 k = func_001A3420(3, 2, 0);
    D_01DE4378 = func_00342AF0(3, D_01DE4378, k);
    if (k & 0x4000) {
        func_0014E3F0(0x13E, 0);
        func_00343580(func_00349390);
    } else if (k & 0x2000) {
        func_0014E3F0(0x126, 0);
        switch (D_01DE4378) {
        case 0:
            D_01DFBE88 = 0;
            func_00343580(func_0034A940);
            break;
        case 1:
            D_01DFBE88 = 1;
            func_00343580(func_00349950);
            break;
        case 2:
            D_01DFBE88 = 2;
            func_00343580(func_00349950);
            break;
        }
    }
}

/* 0x349390 */
void func_00349390(void) {
    D_01DE4378 = 4;
    task_set_next((s8 *)func_00348D80);
}

/* 0x349970 */
void func_00349970(void) {
    if (D_01DFBE88 == 1) {
        func_002099E0((s8 *)func_003493B0, 1);
    } else {
        func_002099E0((s8 *)func_00349680, 1);
    }
    func_00343460((s8 *)func_00349A30);
}

/* 0x3499D0 */
void func_003499D0(void) {
    if (D_01DFBE88 == 1) {
        func_002099E0((s8 *)func_003493B0, 1);
    } else {
        func_002099E0((s8 *)func_00349680, 1);
    }
    func_00343460((s8 *)func_00349BA0);
}
