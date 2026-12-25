/* 0x345000-0x345FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_003D40A8;
extern s32 D_01DE4378;
extern void (*D_01DFBE80)(void);
extern void (*D_01DFBE84)(void);

extern s32 func_001A3420(s32, s32, s32);
extern s32 func_00345DF0(void);
extern s32 sceMcGetInfo(s32, s32, s32 *, s32 *, s32 *);
extern s32 sceMcSync(s32, s32, s32 *);
extern void func_0014E3F0(s32, s32);
extern void func_00156350(void (*)(void), void (*)(void));
extern void func_001A48C0(s32);
extern void func_002099E0(void (*)(void), s32);
extern void func_00221660(s32);
extern void func_00343FF0(void);
extern void func_003445C0(void);
extern void func_00344840(void);
extern void func_00345850(void);
extern void func_00345D70(s32 (*)(void), s32, s32, s32);
extern void func_00345F70(void);
extern void func_00346100(void);
extern void func_00346C60(s32);
extern void task_set_next(void (*)(void));

/* 0x345850 */
void func_00345850(void) {
    s32 type, fmt, res;
    u16 e;
    sceMcGetInfo(0, 0, &type, 0, &fmt);
    sceMcSync(0, 0, &res);
    if (!(type == 2 && res != -1)) {
        func_001A48C0(0x39);
        func_002099E0(func_00343FF0, 1);
        func_00156350(func_003445C0, func_00344840);
        return;
    }
    e = func_001A3420(3, 0, 0);
    if (e & 0xA0) {
        D_01DE4378 = !D_01DE4378;
    }
    if (e & 0x2000) {
        if (D_01DE4378 == 0) {
            func_0014E3F0(0x126, 0);
            task_set_next(D_01DFBE80);
        } else {
            func_0014E3F0(0x13E, 0);
            task_set_next(D_01DFBE84);
        }
    }
}

/* 0x345F70 */
void func_00345F70(void) {
    s32 r = func_00345DF0();
    switch (r) {
    case 1:
    case 6:
    case 7:
        func_00346C60(0);
        break;
    case 2:
        func_00221660(D_003D40A8);
        func_00345D70(func_00345DF0, r, 3600, 0);
        break;
    case 3:
        func_00345D70(func_00345DF0, r, 3600, 0);
        break;
    case 4:
        task_set_next(func_00346100);
        break;
    case -1:
        func_00346C60(0);
        break;
    }
}
