/* 0x346000-0x346FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 *D_003D40A0;
extern s32 D_003D40A8;
extern s32 D_01DE4378;
extern s8 *D_01DDEAB8;
extern u32 D_01DFBE90;

extern s32 func_00156350(s8 *, s8 *);
extern s32 func_00221740(s32);
extern s32 func_00221A58(s32);
extern s32 func_002245E8(s32 *);
extern s32 func_00225EE8(void);
extern s32 func_00343180(void);
extern s8 func_0020F2A8(s8 *);
extern u16 func_001A3420(s32, s32, s32);
extern void func_0014E3F0(s32, s32);
extern void func_001A39A0(void);
extern void func_001A48C0(s32);
extern void func_002099E0(void (*)(void), s32);
extern void func_0020A1D0();
extern void func_00225ED8(void);
extern void func_00343FF0(void);
extern void func_00344000(void);
extern void func_00344380(void);
extern void func_00346040(void);
extern void func_003461C0(void);
extern void func_003462C0(void);
extern void func_00346390(void);
extern void func_003463D0(void);
extern void func_00346460(void);
extern void func_00346490(void);
extern void func_003464B0();
extern void func_00346590(void);
extern void func_003465E0(void);
extern void func_00346600();
extern void func_00346930(void);
extern void func_003469C0(void);
extern void func_00346A70(void);
extern void func_00346F10(void);
extern void func_00346F20(void);
extern void task_set_next(void (*)(void));

/* 0x346040 */
void func_00346040(void) {
    func_002245E8(D_003D40A0);
}

/* 0x3461C0 */
void func_003461C0(void) {
    s32 r;
    r = func_00225EE8();
    func_00225ED8();
    (*(u32 *)(s32)&D_01DFBE90)++;
    if (r != 0 || *(u32 *)(s32)&D_01DFBE90 >= 60) {
        switch (r) {
        case -20000:
        case -20001:
            func_001A48C0(8);
            break;
        case -20002:
            func_001A48C0(0x3C);
            break;
        case -20003:
            func_001A48C0(0x3A);
            break;
        case -20004:
            func_001A48C0(6);
            break;
        default:
            func_001A48C0(8);
            break;
        }
        func_002099E0(func_00343FF0, 1);
        task_set_next(func_003462C0);
    }
}

/* 0x3462C0 */
void func_003462C0(void) {
    if (func_001A3420(3, 0, 0x2000)) {
        func_0014E3F0(0x126, 0);
        switch (func_00221A58(D_003D40A8)) {
        case 0:
        case 7:
        case 8:
            func_00346460();
            break;
        case 6:
            func_003463D0();
            break;
        default:
            if (func_00221740(D_003D40A8) == 0) {
                func_003463D0();
            } else {
                task_set_next(func_00346390);
            }
        }
    }
}

/* 0x346490 */
void func_00346490(void) {
    func_00156350((s8 *)func_0020A1D0, (s8 *)func_003464B0);
}

/* 0x346590 */
void func_00346590(void) {
    s32 r = func_00221A58(D_003D40A8);
    if (!((r != 8) && (r != 7))) {
        func_001A39A0();
        task_set_next(func_00344380);
    }
}

/* 0x3465E0 */
void func_003465E0(void) {
    func_00156350((s8 *)func_0020A1D0, (s8 *)func_00346600);
}

/* 0x3469C0 */
void func_003469C0(void) {
    if (func_00343180()) {
        task_set_next(func_00346930);
        return;
    }
    func_001A48C0(0x20);
    func_002099E0(func_00344000, 1);
    D_01DE4378 = 0;
    task_set_next(func_00346A70);
}

/* 0x346F10 */
void func_00346F10(void) {
}

/* 0x346F20 */
void func_00346F20(void) {
    func_0020F2A8(D_01DDEAB8);
}
