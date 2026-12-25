/* 0x33B000-0x33BFFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
    u8 z;
    s8 p[3];
} R_33BB40;
typedef struct {
    s16 n;
    s16 d[1];
} P1_33BB40;
typedef struct {
    u16 m;
    u16 n;
    u16 d[1];
} P2_33BB40;
typedef struct {
    u8 st;
    u16 i;
    P1_33BB40 *a;
    P2_33BB40 *b;
} Q_33BB40;
typedef struct {
    s8 st;
    u16 i;
    u16 d[0x258];
} L_33BB40;
typedef struct {
    u16 x;
    u16 p;
    s16 y;
    u16 r;
} XY_33BB40;

extern Q_33BB40 D_009E8AF0[];
extern R_33BB40 D_003D30B0[];
extern R_33BB40 D_003D3170;
extern R_33BB40 D_003D317C;
extern R_33BB40 D_003D31A0;
extern R_33BB40 D_003D31AC;
extern R_33BB40 D_003D3260;
extern R_33BB40 D_003D326C;
extern R_33BB40 D_003D3278;
extern R_33BB40 D_003D3284;
extern R_33BB40 D_003D32D8;
extern XY_33BB40 D_003D3410[];
extern s32 D_01DDE8C0;
extern s32 D_01DDE8C8;
extern s8 D_003D3480[][32];
extern s8 D_003D35C0[][32];
extern u16 D_003D33A8[];
extern u16 D_003D33B8[];
extern u16 D_003D3460[];
extern u16 D_01DDE8A0;
extern u32 D_009BDA70;
extern u8 D_009E9730;
extern u8 D_01DDE818;
extern u8 D_01DDE888;
extern u8 D_01DDE890[];

extern void func_00302AE0(R_33BB40 *, u32, u16);
extern void func_00302BA0(R_33BB40 *, s32, s32, s32);
extern void func_003396F0(s32, s32, s8 *, s32);
extern void func_0033BB40(L_33BB40 *, u8);
extern void func_0033C200(u16, s32, s32, s32);
extern void func_0033C460(u16);

/* 0x33BB40 */
void func_0033BB40(L_33BB40 *r, u8 f) {
    u32 x;
    u16 j;
    u16 n;
    s32 g = (u8)((0xFF * (D_009BDA70 % 30)) / 30);
    u16 w12;
    u16 y;
    if (D_01DDE888 == 0) {
        D_01DDE8A0 = r->d[D_01DDE8C8];
    }
    if ((0 != (D_01DDE8A0 & 0xFF)) && ((D_01DDE8A0 & 0x3F00) != 0)) {
        func_00302AE0(&D_003D3260, 0x130, 0x18);
        if ((f & 0xFF) == 0) {
            func_0033C460(D_01DDE8A0);
        }
        f = 1;
    } else if (D_01DDE8A0 & 0xFF) {
        if ((D_01DDE8A0 & 1) && (D_01DDE8A0 & 8)) {
            n = 0x17;
        } else if ((D_01DDE8A0 & 2) && (D_01DDE8A0 & 8)) {
            n = 0x19;
        } else if ((D_01DDE8A0 & 2) && (D_01DDE8A0 & 4)) {
            n = 0x1B;
        } else if ((D_01DDE8A0 & 1) && (D_01DDE8A0 & 4)) {
            n = 0x1D;
        } else if (!(!(D_01DDE8A0 & 1))) {
            n = 0x16;
        } else if (D_01DDE8A0 & 8) {
            n = 0x18;
        } else if (D_01DDE8A0 & 2) {
            n = 0x1A;
        } else if (D_01DDE8A0 & 4) {
            n = 0x1C;
        } else {
            n = 0x25;
        }
        func_00302AE0(&D_003D30B0[n], 0x130, 0x18);
    } else if (!(!(0x3F00 & D_01DDE8A0))) {
        switch (D_01DDE8A0 & 0x3F00) {
        case 0x100:
            j = 0x1F;
            break;
        case 0x200:
            j = 0x21;
            break;
        case 0x400:
            j = 0x1E;
            break;
        case 0x800:
            j = 0x20;
            break;
        case 0x1000:
            j = 0x22;
            break;
        case 0x2000:
            j = 0x23;
            break;
        default:
            j = 0x24;
            if (!(f & 0xFF)) {
                func_0033C460(D_01DDE8A0);
            }
            f = 1;
            break;
        }
        func_00302AE0(&D_003D30B0[j], 0x130, 0x18);
    } else {
        func_00302AE0(&D_003D326C, 0x130, 0x18);
    }
    if (f) {
        func_00302AE0(&D_003D31A0, 0x150, 0x30);
        func_0033C200(*((u8 *)(&D_01DDE8A0)), 0x160, 0x30, 1);
        j = 1;
        if (D_01DDE888) {
            for (y = 1; y < 6; j++, y++) {
                func_0033C200(D_003D33B8[D_01DDE890[y]], (j * 16) + 0x160, 0x30, 1);
            }
        } else {
            for (y = 0; y < 6; y++) {
                if (D_01DDE8A0 & D_003D33A8[y]) {
                    func_0033C200(D_01DDE8A0 & D_003D33A8[y], (j * 16) + 0x160, 0x30, 1);
                    j++;
                }
            }
            for (y = j; y < 6; j++, y++) {
                func_0033C200(0, (j * 16) + 0x160, 0x30, 1);
            }
        }
        j++;
        func_00302AE0(&D_003D31AC, (j * 16) + 0x150, 0x30);
    }
    func_00302AE0(&D_003D3278, 0x110, 0x18);
    func_00302AE0(&D_003D3284, 0x150, 0x18);
    if (D_01DDE8C8 >= 14) {
        n = 14;
    } else if (D_01DDE8C8 > 0) {
        n = D_01DDE8C8;
    } else {
        n = 0;
    }
    for (j = 0; j < n; j++) {
        func_0033C200(r->d[(D_01DDE8C8 - 1) - j], 0x118 - (j * 16), 0x20, 0);
    }
    if (D_01DDE8C8 <= r->i) {
        w12 = r->i - D_01DDE8C8;
        if (w12 > 15) {
            w12 = 15;
        }
    } else {
        w12 = 0;
        if (w12 > 15) {
            w12 = 15;
        }
    }
    for (j = 0; j < w12; j++) {
        func_0033C200(r->d[(D_01DDE8C8 + 1) + j], 0x158 + (16 * j), 0x20, 0);
    }
    func_00302AE0(&D_003D3170, 0x10, 0x20);
    func_00302AE0(&D_003D3170, 0x20, 0x20);
    func_00302AE0(&D_003D317C, 0x260, 0x20);
    func_00302AE0(&D_003D317C, 0x250, 0x20);
    if (((*(D_009E9730 + D_009E8AF0)).st != 3) && D_01DDE888) {
        func_00302BA0(&D_003D32D8, (D_01DDE8C0 * 16) + 0x160, 0x40, g);
    }
    for (j = 0; j < 10; j++) {
        x = D_003D3410[j].x;
        y = D_003D3410[j].y;
        func_00302AE0(&D_003D30B0[D_003D3460[j]], x, y);
        if (!(D_01DDE818 != 3)) {
            func_003396F0(((u16)x) + 0x24, y, D_003D35C0[j], 0);
        } else {
            func_003396F0(((u16)x) + 0x24, y, D_003D3480[j], 0);
        }
    }
}
