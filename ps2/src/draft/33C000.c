/* 0x33C000-0x33CFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
    s8 p[3];
} R_330D40;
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
    s32 v1C;
} W_331CA0;
typedef struct {
    s8 a[16];
    W_331CA0 *w;
} K_331CA0;
typedef struct {
    u8 a;
    u8 chr;
    u8 c[2];
    u8 d;
    u8 e[3];
    u8 f[24];
} M_13B460;
typedef struct {
    u8 q0[3];
    u8 cur;
    s8 q[0x148];
    M_13B460 m[7];
    s8 r[0x1C];
} T_33CC90;
typedef struct {
    u16 n;
    u16 d[600];
} REC_33CC90;
typedef struct {
    u8 st;
    u8 chr;
    u16 i;
    u16 d[0x258];
} LL_33CC90;
typedef struct {
    u8 st;
    u16 i;
    REC_33CC90 *a;
    REC_33CC90 *b;
} Q_33CC90;

extern LL_33CC90 D_009E8B10[];
extern Q_33CC90 D_009E8AF0[];
extern REC_33CC90 D_009CB290[][49];
extern REC_33CC90 D_01D509C0[][49];
extern R_330D40 D_003D30B0[];
extern R_330D40 D_003D3158;
extern R_330D40 D_003D3164;
extern R_330D40 D_003D32E4;
extern T_33CC90 D_009BDB50[];
extern s16 D_003D33B8;
extern s32 D_003D2800[];
extern s32 D_009BD590;
extern s32 D_01DDE860;
extern s32 D_01DDE864;
extern s32 D_01DDE8B0;
extern s32 D_01DDE8B8;
extern s32 D_01DDE8C8;
extern s32 D_01DDE8E8;
extern s32 D_01DDE8F0;
extern s8 D_00404B90[];
extern s8 D_00404E70[];
extern s8 D_00404E80[];
extern s8 D_01DDE890;
extern s8 D_01DDE891;
extern s8 D_01DDE892;
extern s8 D_01DDE895;
extern u16 D_003D33D2;
extern u8 D_009CB240;
extern u8 D_009E95C0;
extern u8 D_009E9730;
extern u8 D_009E9740;
extern u8 D_01DDE818;
extern u8 D_01DDE880;
extern u8 D_01DDE893;
extern u8 D_01DDE894;

extern K_331CA0 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern s32 func_001A3420(s32, s32, s32);
extern s32 func_00336A10(s32, s8);
extern s32 func_0033C3D0(u16);
extern s8 func_003365E0(s8, s32, s8);
extern void *memcpy(void *, void *, u32);
extern void func_0014D0E0(void);
extern void func_0014E3F0(s32, s32);
extern void func_001A3DB0(void *, void *);
extern void func_00301AE0(s32, s32);
extern void func_00302AE0(R_330D40 *, s32, s32);
extern void func_00305940(void);
extern void func_003059E0(void (*)(void));
extern void func_00307110(void);
extern void func_003302F0(void);
extern void func_00330330(void);
extern void func_00330970(void);
extern void func_00337E70(void);
extern void func_00339A40(void);
extern void func_0033B4E0(void);
extern void func_0033BA10(void);
extern void func_0033C200(u16, s32, s32, s32);
extern void func_0033C460(u16);
extern void func_0033C510(void);
extern void func_0033C9C0(void);
extern void func_0033CC90(s32);
extern void func_0033CFC0(void);
extern void func_0033D070(void);
extern void func_0033D9B0(void);

/* 0x33C200 */
void func_0033C200(u16 k, s32 x, s32 y, s32 c) {
    u16 n;
    if (k & 0xFF && k & 0x3F00) {
        func_00302AE0(&D_003D3158, x, y);
    } else if (k & 0xFF) {
        if (k & 1 && k & 8) {
            n = 1;
        } else if (k & 2 && k & 8) {
            n = 3;
        } else if (k & 2 && k & 4) {
            n = 5;
        } else if (k & 1 && k & 4) {
            n = 7;
        } else if (k & 1) {
            n = 0;
        } else if (k & 8) {
            n = 2;
        } else if (k & 2) {
            n = 4;
        } else if (k & 4) {
            n = 6;
        } else {
            n = 15;
        }
        func_00302AE0(&D_003D30B0[n], x, y);
    } else if (k & 0x3F00) {
        switch (k & 0x3F00) {
        case 0x100:
            n = 9;
            break;
        case 0x200:
            n = 11;
            break;
        case 0x400:
            n = 8;
            break;
        case 0x800:
            n = 10;
            break;
        case 0x1000:
            n = 13;
            break;
        case 0x2000:
            n = 12;
            break;
        default:
            n = 14;
            break;
        }
        func_00302AE0(&D_003D30B0[n], x, y);
    } else if (c == 0) {
        func_00302AE0(&D_003D3164, x, y);
    } else {
        func_00302AE0(&D_003D32E4, x, y);
    }
}

/* 0x33C3D0 */
s32 func_0033C3D0(u16 k) {
    if ((k & 0xFF) && (k & 0x3F00)) {
        return 1;
    }
    switch (k & 0x3F00) {
    case 0x100:
    case 0x200:
    case 0x400:
    case 0x800:
    case 0x1000:
        return 0;
    case 0:
        break;
    default:
        return 1;
    }
    return 0;
}

/* 0x33C460 */
void func_0033C460(u16 arg0) {
    s32 var_t0;
    u16 *var_a3;
    u16 *var_a3_2;
    s8 *var_a1;
    s32 var_a0;

    D_01DDE890 = 0;
    var_t0 = 1;
    var_a3 = &D_003D33D2;
    D_01DDE891 = 0;
    D_01DDE892 = 0;
    D_01DDE893 = 0;
    D_01DDE894 = 0;
    D_01DDE895 = 0;
    do {
        if ((0xFF & arg0) == *var_a3) {
            D_01DDE890 = var_t0;
        }
        var_t0 = var_t0 + 1;
        var_a3 += 1;
    } while (var_t0 < 9);
    var_a0 = 0;
    var_a3_2 = &D_003D33B8;
    var_a1 = &D_01DDE891;
    do {
        if (-1 & arg0 & *var_a3_2) {
            *var_a1 = (s8)var_a0;
            var_a1 += 1;
        }
        var_a0 += 1;
        var_a3_2 = var_a3_2 + 1;
    } while (7 > var_a0);
}

/* 0x33C510 */
void func_0033C510(void) {
    W_331CA0 *w;
    switch (D_01DDE818) {
    case 0:
        func_0014D0E0();
        func_0033B4E0();
        func_00301AE0(0, 7);
        func_003302F0();
        func_00330330();
        func_0033BA10();
        func_00155B50(func_0033C9C0, D_00404B90, 0, 0, 0);
        D_01DDE8F0 = 0;
        D_01DDE818++;
        break;
    case 1:
        if (func_001A3420(D_009E9730, 1, 0x6000) == 0) {
            D_01DDE8F0 = func_003365E0(D_01DDE8F0, 9, D_009E9730 + 1);
        }
        if (func_00336A10(0x4000, D_009E9730 + 1)) {
            func_0014E3F0(0x13E, 0);
            D_01DDE8B8 = 8;
            D_01DDE8F0 = 8;
            D_01DDE8E8 = 0;
            D_01DDE818 = 2;
        } else if (func_00336A10(0x2000, D_009E9730 + 1)) {
            func_0014E3F0(0x126, 0);
            D_01DDE8B8 = D_003D2800[D_01DDE8F0];
            switch (D_01DDE8B8) {
            case 0:
                D_01DDE8C8 = 0;
                func_0033B4E0();
                func_0033BA10();
                D_01DDE818 = 0;
                func_00305940();
                break;
            case 1:
                D_01DDE8C8 = 0;
                func_0033B4E0();
                func_0033BA10();
                D_01DDE818 = 0;
                func_00305940();
                break;
            case 3:
                D_01DDE860 = 1;
                D_01DDE864 = 1;
                D_01DDE818 = 3;
                break;
            case 2:
                func_003059E0(func_00307110);
                D_01DDE818 = 0;
                break;
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                D_01DDE818 = 2;
                break;
            }
            D_01DDE8E8 = 0;
        }
        break;
    case 2:
        if ((s16)func_001A3420(D_009E9730, 0, 0) & 0xA0) {
            func_0014E3F0(0x125, 0);
            D_01DDE8E8 = !D_01DDE8E8;
        } else if (func_00336A10(0x2000, D_009E9730 + 1) && D_01DDE818 == 2) {
            func_0014E3F0(0x126, 0);
            if (D_01DDE8E8 == 1) {
                switch (D_01DDE8B8) {
                case 4:
                case 5:
                case 6:
                    func_0033CC90(D_01DDE8B8);
                    D_01DDE818 = 1;
                    break;
                case 7:
                    func_0033CC90(7);
                case 8:
                    D_009BD590 = 0;
                    func_00339A40();
                    func_003059E0(func_00337E70);
                    D_009E95C0 = 9;
                    D_009CB240 = D_01DDE880;
                    func_00301AE0(0, 3);
                    func_003302F0();
                    w = func_00155B50(func_00330970, D_00404B90, 0, 0x34, 0)->w;
                    w->x = 0;
                    w->y = -0x40;
                    w->st = 0;
                    D_009E95C0 = 0;
                    D_01DDE818 = 1;
                    break;
                }
            } else {
                D_01DDE818 = 1;
            }
        } else if (func_00336A10(0x4000, D_009E9730 + 1)) {
            func_0014E3F0(0x13E, 0);
            D_01DDE818 = 1;
        }
        break;
    case 3:
        func_0033D070();
        break;
    case 4:
        func_0033D9B0();
        break;
    case 9:
        break;
    }
}

/* 0x33CC90 */
void func_0033CC90(s32 k) {
    LL_33CC90 *r = &D_009E8B10[D_009E9730];
    s32 n = D_009E9730 != 0;
    s32 c;
    LL_33CC90 *q;
    c = D_009E8B10[n].chr = D_009BDB50[n].m[D_009BDB50[n].cur].chr;
    switch (k) {
    case 4:
        for (D_01DDE8C8 = 0; D_01DDE8C8 < r->i;) {
            q = &D_009E8B10[D_009E9730];
            if (q->d[D_01DDE8C8]) {
                if (q->d[D_01DDE8C8] == q->d[D_01DDE8C8 + 1]) {
                    func_0033CFC0();
                } else {
                    D_01DDE8C8++;
                }
            } else {
                D_01DDE8C8++;
            }
        }
        D_01DDE8C8 = 0;
        break;
    case 5:
        D_009E8B10[n].i = 0;
        D_009E8B10[n].d[0] = 0;
        D_01DDE8C8 = 0;
        break;
    case 6:
        D_01DDE8C8 = 0;
        func_001A3DB0(D_00404E70, D_01D509C0);
        {
            u8 *p = (u8 *)D_01D509C0;
            if (n) {
                p += 0xE612;
            }
            p += c * 0x4B2;
            memcpy((REC_33CC90 *)((u8 *)D_009CB290 + n * 0xE612) + c, p, 0x4B2);
        }
        func_001A3DB0(D_00404E80, D_01D509C0);
        goto load;
    case 7:
        D_009CB290[n][c].n = D_009E8B10[n].i;
        memcpy(D_009CB290[n][c].d, D_009E8B10[n].d, 0x4B0);
        break;
    case 10:
    load:
        D_009E95C0 = 9;
        func_0033BA10();
        memcpy(D_009E8B10[n].d, D_009CB290[n][c].d, 0x4B0);
        D_009E8B10[n].i = D_009CB290[n][c].n;
        D_009E8B10[n].st = 0;
        D_009E8AF0[n].st = 0;
        D_009E8AF0[n].i = 0;
        D_009E8AF0[n].a = &D_009CB290[n][c];
        D_01DDE8C8 = 0;
        D_01DDE8B0 = 0;
        break;
    case 8:
    case 9:
        break;
    }
    D_009E9740 = 1;
}
