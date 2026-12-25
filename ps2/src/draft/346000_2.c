/* 0x346000-0x346FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[0x100];
    s32 a100;
    s32 a104;
    s32 a108;
    s32 a10C;
} Q_346F30;

extern Q_346F30 *D_01DDEAD0;
extern s32 D_003D40A0;
extern s32 D_003D40A8;
extern s32 D_003D41E0;
extern s32 D_01DDEAB8;
extern s8 D_00405160[];
extern u16 D_01DFBE90;
extern void (*next_task)(void);

extern s32 func_00221A58(s32);
extern s32 func_003430A0(void);
extern s32 func_00346040(void);
extern s32 func_003463D0();
extern s32 func_00346F20(void);
extern void func_0010F948(s8 *, ...);
extern void func_001A48C0(s32);
extern void func_002099E0(void (*)(void), s32);
extern void func_0020F2D8(s32, s32, void *, s32, s32, s32, s32, s32, s32, s32);
extern void func_00224C60(s32, s32, s32);
extern void func_00343FF0(void);
extern void func_00345D70(s32 (*)(void), s32, s32, s32);
extern void func_00346050(void);
extern void func_00346390(void);
extern void func_00346610(void);
extern void func_003466F0(void);
extern void func_00346C60(s32);
extern void func_00346F30(void);
extern void task_set_next(void (*)(void));

/* 0x346050 */
void func_00346050(void) {
    s32 r = func_00346040();
    switch (r) {
    case 0:
    case 5:
        func_00224C60(D_003D40A0, D_003D40A8, D_003D41E0);
        func_00345D70(func_00346040, r, 3600, 1);
        break;
    case 1:
        task_set_next(next_task);
        break;
    case -1:
        func_00346C60(1);
        break;
    }
}

/* 0x346390 */
void func_00346390(void) {
    if (func_00221A58(D_003D40A8) == 6) {
        func_003463D0();
    }
}

/* 0x346610 */
void func_00346610(void) {
    u16 r;
    func_0010F948(D_00405160);
    r = D_01DFBE90;
    if (func_003430A0() == 0) {
        r = 16;
    }
    if (r == 2) {
        func_001A48C0(3);
    } else if (r == 15) {
        func_001A48C0(2);
    } else if (r == 16) {
        func_001A48C0(0x3B);
    } else if (r == 13) {
        func_001A48C0(1);
    } else {
        func_001A48C0(13);
    }
    func_002099E0(func_00343FF0, 1);
    D_01DFBE90 = 120;
    task_set_next(func_003466F0);
}

/* 0x346F30 */
void func_00346F30(void) {
    s32 r = func_00346F20();
    switch (r) {
    case 0:
        func_0020F2D8(D_01DDEAB8, D_003D40A0, D_01DDEAD0, D_01DDEAD0->a100, D_01DDEAD0->a104, 0xB4, D_01DDEAD0->a108,
                      0x400, D_01DDEAD0->a10C, 0x2000);
        func_00345D70(func_00346F20, r, 6000, 2);
        break;
    case 1:
        task_set_next(next_task);
        break;
    case 2:
    case 3:
    case 4:
        break;
    case -2:
        func_00346C60(13);
        break;
    case -1:
    case 5:
        func_00346C60(15);
        break;
    }
}
