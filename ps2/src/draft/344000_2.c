/* 0x344000-0x344FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} PG_33F2C0;

extern PG_33F2C0 D_01DE42F8;
extern s32 D_009E9478;
extern s32 D_01DFBE80;
extern s32 next_task;
extern s8 *D_003D3F80;
extern s8 D_004050A0[];
extern u16 D_01DDEAE0;
extern u16 D_01DE4310;
extern u16 D_01DFBE90;
extern u8 D_009E9488;
extern u8 D_009E9490;

extern s32 func_0014E3F0(s32, s32);
extern s32 func_001A3420(s32, s32, s32);
extern s32 func_0020A360(u16 *);
extern s32 func_002ED5E0(s32, u8, u16 *, s32);
extern s32 func_002ED718(s32, u16 *, s32, s32);
extern s32 func_00344040(u16, u16);
extern s32 func_003440D0(u16 *);
extern s32 func_00346C60(s32);
extern s32 task_set_next(s32);
extern void func_00156350(void (*)(void), void (*)(void));
extern void func_001A8250(s8 *, s32, s8 *, s32);
extern void func_0020DB00(s32, s32, u16 *);
extern void func_0020DDA0(s32, s32, u16 *);
extern void func_0020DEE0(s32, s32, u16 *, s32);
extern void func_00344380(void);
extern void func_003445C0(void);
extern void func_00344720(u16, u16, u16 *);
extern void func_00344AD0(void);
extern void func_00344BD0(void);
extern void func_00345690(void);
extern void func_00345B20(void);

/* 0x3440D0 */
s32 func_003440D0(u16 *arg0) {
    if (D_009E9478 & 0xFE000000) {
        D_01DDEAE0 = *arg0;
        func_002ED718(0, &D_01DDEAE0, 2, 0);
        if (func_002ED5E0(0, D_009E9490, &D_01DDEAE0, 2) != 0) {
            func_00344040(D_01DDEAE0, D_009E9490);
        }
        if (func_002ED5E0(0, D_009E9488, &D_01DDEAE0, 2) != 0) {
            func_00344040(D_01DDEAE0, D_009E9488);
            D_01DE4310 = 0;
        } else {
            D_01DE4310 += 1;
            if ((s32)D_01DE4310 >= 0x258) {
                func_00346C60(9);
            }
        }
        return 1;
    }
    return 0;
}

/* 0x3445C0 */
void func_003445C0(void) {
    if (func_001A3420(3, 0, 0x2000) != 0) {
        func_0014E3F0(0x126, 0);
        task_set_next(next_task);
    }
}

/* 0x344720 */
void func_00344720(u16 x, u16 y, u16 *s) {
    s32 n = func_0020A360(s);
    if (n <= 16) {
        func_0020DB00(x, y, s);
    } else if (n <= 32) {
        func_0020DDA0(x, y, s);
    } else {
        func_0020DEE0(x, y, s, 32);
        func_0020DDA0(x, y + 16, s + 32);
    }
}

/* 0x344AD0 */
void func_00344AD0(void) {
    D_01DE42F8.c = D_01DFBE80;
    if ((D_01DFBE80 + (D_01DE42F8.a + D_01DE42F8.b)) == 0) {
        D_01DFBE90 = 0x24;
        func_00156350(func_00345690, func_00344380);
        return;
    }
    if (D_01DE42F8.a > 6) {
        D_01DE42F8.a = 6;
    }
    if (D_01DE42F8.b > 4) {
        D_01DE42F8.b = 4;
    }
    if (D_01DE42F8.c > 4) {
        D_01DE42F8.c = 4;
    }
    func_001A8250(D_004050A0, 0, D_003D3F80, D_01DE42F8.a);
    func_00156350(func_00345B20, func_00344BD0);
}
