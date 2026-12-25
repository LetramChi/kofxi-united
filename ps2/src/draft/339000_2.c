/* 0x339000-0x339FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 x;
    s32 y;
} XY_332800;

extern XY_332800 D_003D2830[];
extern s32 D_01DDE8D0;
extern s32 D_01DDE8D8;
extern s32 D_01DDE8E8;
extern s32 D_01DDE8F0;
extern s8 D_003D2640[];
extern s8 D_003D264C[];
extern s8 D_00404D68[];
extern s8 D_00404D70[];
extern s8 D_00404D78[];
extern s8 D_00404D80[];
extern s8 D_009E95C0;
extern s8 D_01DDE818;

extern s32 func_0012A0F8(s8 *);
extern s32 func_0033BA10(s32);
extern void func_00302AE0(void *, s32, s32);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003396F0(s32, s32, s8 *, s32);
extern void func_003397F0(s32, s32, s8 *, s8);
extern void func_00339A40(void);
extern void func_00339D30(s32, s32, s32);

/* 0x3397F0 */
void func_003397F0(s32 x, s32 y, s8 *s, s8 f) {
    s32 b;
    s32 y2;
    s32 c;
    s32 n = func_0012A0F8(s);
    x -= n / 2 * 16;
    if (n % 2) {
        x -= 8;
    }
    b = 0x180;
    if (f == 0) {
        b = 0x140;
    }
    if (*s) {
        y2 = y - 16;
        do {
            c = *s;
            func_00302EA0(x, y2, -1, 16, 16, (c - 0x20) % 16 * 16, b + (c - 0x20) / 16 * 16, 16, 16, 0xFF, 0, 1);
            s++;
            x += 16;
        } while (*s);
    }
}

/* 0x339A40 */
void func_00339A40(void) {
    D_01DDE8F0 = 0xB;
    D_01DDE818 = 0;
    func_0033BA10(0xB);
    D_01DDE8D8 = 0;
    D_01DDE8D0 = 0;
    D_009E95C0 = 0;
}

/* 0x339D30 */
void func_00339D30(s32 k, s32 x, s32 y) {
    switch (k) {
    case 0:
        x = D_003D2830[D_01DDE8F0].x + 0x120;
        y = D_003D2830[D_01DDE8F0].y - 0x18;
        break;
    case 1:
        x = D_003D2830[D_01DDE8F0].x - 0x60;
        y = D_003D2830[D_01DDE8F0].y - 0x18;
        break;
    case 2:
        if (D_01DDE8E8) {
            func_003396F0(0xF8, 0xDC, D_00404D68, 0);
            func_003396F0(0x10A, 0xDC, D_00404D70, 1);
        } else {
            func_003396F0(0xF8, 0xDC, D_00404D78, 1);
            func_003396F0(0x10A, 0xDC, D_00404D80, 0);
        }
        return;
    }
    if (D_01DDE8E8) {
        func_00302AE0(D_003D2640, x, y);
    } else {
        func_00302AE0(D_003D264C, x, y);
    }
}
