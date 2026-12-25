/* 0x339000-0x339FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
    u8 z2[3];
} R_334C10;
typedef struct {
    s32 x;
    s32 y;
} XY_332800;
typedef struct {
    s8 id;
    s8 st;
    s16 x;
    s16 y;
    s8 q[2];
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
} W_3303D0;
typedef struct {
    s8 a[16];
    W_3303D0 *w;
} K_3303D0;

extern R_334C10 D_003D2730;
extern R_334C10 D_003D273C;
extern R_334C10 D_003D2748;
extern R_334C10 D_003D2754;
extern R_334C10 D_003D2760;
extern R_334C10 D_003D276C;
extern XY_332800 D_003D2830[];
extern s32 D_01DDE8D0;
extern s32 D_01DDE8D8;
extern s32 D_01DDE8E8;
extern s32 D_01DDE8F0;
extern s8 D_00404B90[];
extern s8 D_00404D68;
extern s8 D_00404D70;
extern s8 D_00404D78;
extern s8 D_00404D80;
extern s8 D_00404D88;
extern s8 D_00404D90;
extern s8 D_00404DA0;
extern s8 D_00404DA8;
extern u8 D_009CB240;
extern u8 D_009CB241;
extern u8 D_009CB242;
extern u8 D_009CB243;
extern u8 D_009CB244;
extern u8 D_009CB245;
extern u8 D_009CB246;
extern u8 D_009CB247;
extern u8 D_009CB248;
extern u8 D_009CB249;
extern u8 D_009CB24A;
extern u8 D_009E95C0;
extern u8 D_009E9748;
extern u8 D_01DDE818;
extern u8 D_01DDE868;
extern u8 D_01DDE869;
extern u8 D_01DDE86A;
extern u8 D_01DDE86B;
extern u8 D_01DDE86C;
extern u8 D_01DDE86D;
extern u8 D_01DDE86E;
extern u8 D_01DDE86F;
extern u8 D_01DDE870;
extern u8 D_01DDE871;
extern u8 D_01DDE872;

extern K_3303D0 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern s32 func_0012A0F8(s8 *);
extern s32 func_001A3420(s32, s32, s32);
extern void func_0014CC60(void);
extern void func_0014E3F0(s32, s32);
extern void func_00155CA0(void *);
extern void func_00155DA0(void (*)(void), void *);
extern void func_00302B40(R_334C10 *, s32, s32, s32, s32, s32, s32);
extern void func_00302EA0(s32, s32, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032FE70(void);
extern void func_003383D0(void);
extern void func_003392E0(void);
extern void func_003394C0(s32, s32, s8 *);
extern void func_003396F0(s32, s32, s8 *, s8);
extern void func_003397F0(s32, s32, s8 *, s8);
extern void func_00339930(s32);
extern void func_00339A90(void *);
extern void func_00339BE0(void *);
extern void func_00339D30(s32);
extern void func_00339E90(s32, s32, s32);
extern void func_00339F20(s32, s32, s32);
extern void func_00339FF0(void);
extern void func_0033BA10(void);

/* 0x3392E0 */
void func_003392E0(void) {
    s32 y;
    u32 t4786;
    s32 x = (*(D_01DDE8F0 + D_003D2830)).x;
    t4786 = (*(D_01DDE8F0 + D_003D2830)).y;
    if (D_01DDE8F0 == 0) {
        func_00302B40(&D_003D2730, x, t4786, -0x57D7, 0x20, 0x20, 255);
        func_00302B40(&D_003D273C, x + 0x20, t4786, -0x57D7, 0x80, 0x20, 255);
        func_00302B40(&D_003D2748, x + 0xA0, t4786, -0x57D7, 0x20, 0x20, 255);
    } else if (D_01DDE8F0 == 14) {
        t4786 -= 0x18;
        func_00302B40(&D_003D2730, x, t4786, -0x57D7, 0x20, 0x20, 255);
        func_00302B40(&D_003D273C, x + 0x20, t4786, -0x57D7, 0x80, 0x20, 255);
        func_00302B40(&D_003D2748, x + 0xA0, t4786, -0x57D7, 0x20, 0x20, 255);
    } else {
        t4786 -= 0x18;
        func_00302B40(&D_003D2754, x, t4786, -0x57D7, 0x20, 0x20, 255);
        for (y = 0; y < 16; y++) {
            func_00302B40(&D_003D2760, (x + 0x20) + (y * 32), t4786, -0x57D7, 0x20, 0x20, 255);
        }

        func_00302B40(&D_003D276C, x + 0x220, t4786, -0x57D7, 0x20, 0x20, 255);
    }
}

/* 0x3394C0 */
void func_003394C0(s32 x, s32 y, s8 *s) {
    s32 n = func_0012A0F8(s);
    s32 c, yy;
    x -= n / 2 * 16;
    if (n % 2) {
        x -= 8;
    }
    if (*s) {
        yy = y - 16;
        do {
            c = *s;
            if (c == ' ') {
                c = -1;
            } else if (c == '?') {
                c = 45;
            } else if (c == '!') {
                c = 44;
            } else if (c == ',') {
                c = 10;
            } else if (c == '.') {
                c = 11;
            } else if (c == '+') {
                c = 12;
            } else if (c == '-') {
                c = 13;
            } else if (c >= 'A' && c < 'O') {
                c -= 49;
            } else if (c >= 'O' && c < '[') {
                c -= 47;
            } else if (c >= '0' && c < ':') {
                c -= '0';
            }
            if (c != -1) {
                func_00302EA0(x, yy, 0xA833, 16, 32, c % 16 * 16, c / 16 * 32 + 0x1A0, 16, 32, 255, 0, 1), x += 16;
            } else {
                x += 16;
            }
            s++;
        } while (*s);
    }
}

/* 0x3396F0 */
void func_003396F0(s32 x, s32 y, s8 *s, s8 k) {
    s32 v = 0x180;
    s32 yy;
    if (k == 0) {
        v = 0x140;
    } else if (k == 2) {
        v = 0x1C0;
    }
    if (*s) {
        yy = y - 16;
        do {
            s32 c = *s;
            func_00302EA0(x, yy, 0xA833, 16, 16, (c - 32) % 16 * 16, v + (c - 32) / 16 * 16, 16, 16, 255, 0, 1);
            s++;
            x += 16;
        } while (*s);
    }
}

/* 0x339930 */
void func_00339930(s32 k) {
    if (k) {
        D_01DDE8F0 = 12;
        D_01DDE818 = 0;
    } else {
        D_01DDE868 = D_009CB240;
        D_01DDE869 = D_009CB241;
        D_01DDE86A = D_009CB242;
        D_01DDE86B = D_009CB243;
        D_01DDE86C = D_009CB244;
        D_01DDE86D = D_009CB245;
        D_01DDE86E = D_009CB246;
        D_01DDE86F = D_009CB247;
        D_01DDE870 = D_009CB248;
        D_01DDE871 = D_009CB249;
        D_01DDE872 = D_009CB24A;
        D_01DDE8F0 = 0;
        D_01DDE818 = 0;
    }
    func_0033BA10();
    D_01DDE8D8 = 0;
    D_01DDE8D0 = 0;
    D_009E95C0 = 0;
}

/* 0x339A90 */
void func_00339A90(void *t) {
    s32 e;
    if (D_009CB240 == 1) {
        e = (u16)func_001A3420(2, 2, 0);
    } else {
        e = (u16)func_001A3420(D_009E9748, 0, 0);
    }
    if (e & 0x2000) {
        if (D_01DDE8E8 == 0) {
            func_0014E3F0(0x126, 0);
            func_00155DA0(func_003383D0, t);
        } else {
            func_0014E3F0(0x126, 0);
            func_0014CC60();
            func_00155B50(func_0032FE70, D_00404B90, 0, 0, 0);
            func_00155CA0(t);
            D_01DDE818 = 4;
        }
    } else if (e & 0x4000) {
        func_0014E3F0(0x13E, 0);
        func_00155DA0(func_003383D0, t);
    } else if (e & 0xA0) {
        func_0014E3F0(0x125, 0);
        D_01DDE8E8 = !D_01DDE8E8;
    }
    func_003392E0();
    func_00339D30(0);
}

/* 0x339BE0 */
void func_00339BE0(void *t) {
    s32 e;
    if (D_009CB240 == 1) {
        e = (u16)func_001A3420(2, 2, 0);
    } else {
        e = (u16)func_001A3420(D_009E9748, 0, 0);
    }
    if (e & 0x2000) {
        if (D_01DDE8E8 == 0) {
            func_0014E3F0(0x13E, 0);
            func_00155DA0(func_003383D0, t);
        } else {
            func_0014E3F0(0x126, 0);
            func_00155B50(func_0032FE70, D_00404B90, 0, 0, 0);
            func_00155CA0(t);
            D_01DDE818 = 5;
        }
    } else if (e & 0x4000) {
        func_0014E3F0(0x13E, 0);
        func_00155DA0(func_003383D0, t);
    } else if (e & 0xA0) {
        func_0014E3F0(0x125, 0);
        D_01DDE8E8 = !D_01DDE8E8;
    }
    func_003392E0();
    func_00339D30(1);
}

/* 0x339E90 */
void func_00339E90(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        func_003396F0(arg0, arg1, &D_00404D68, 0);
        func_003396F0(arg0 + 0x48, arg1, &D_00404D70, 1);
        return;
    }
    func_003396F0(arg0, arg1, &D_00404D78, 1);
    func_003396F0(arg0 + 0x48, arg1, &D_00404D80, 0);
}

/* 0x339F20 */
void func_00339F20(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        func_003397F0(arg0, arg1, &D_00404D88, 0);
        func_003397F0(arg0, arg1, &D_00404D90, 1);
        return;
    }
    func_003397F0(arg0, arg1, &D_00404DA0, 1);
    func_003397F0(arg0, arg1, &D_00404DA8, 0);
}

/* 0x339FF0 */
void func_00339FF0(void) {
    if (D_009CB240) {
        return;
    }
    switch (D_009CB241) {
    case 9:
        switch (D_009CB242) {
        case 7:
            D_009CB242 = 0;
            break;
        }
        break;
    case 10:
        switch (D_009CB242) {
        case 7:
        case 5:
            D_009CB242 = 0;
            break;
        }
        switch (D_009CB244) {
        case 1:
        case 2:
        case 5:
        case 6:
        case 7:
            D_009CB244 = 0;
            break;
        }
        break;
    case 1:
        switch (D_009CB242) {
        case 6:
        case 7:
        case 5:
            D_009CB242 = 0;
            break;
        }
        break;
    case 7:
    case 8:
        switch (D_009CB241) {
        case 6:
            D_009CB242 = 0;
            break;
        }
        switch (D_009CB242) {
        case 6:
        case 7:
        case 5:
            D_009CB242 = 0;
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        switch (D_009CB242) {
        case 6:
        case 7:
        case 5:
            D_009CB242 = 0;
            break;
        }
        switch (D_009CB244) {
        case 1:
        case 2:
        case 3:
        case 5:
        case 6:
            D_009CB244 = 0;
            break;
        }
        break;
    case 0:
    case 11:
        break;
    }
}
