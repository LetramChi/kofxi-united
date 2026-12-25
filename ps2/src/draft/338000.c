/* 0x338000-0x338FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s16 h0;
    s16 h2;
    s8 a[0x18];
    s32 v1C;
    s8 b[0xBC];
    u32 vDC;
    s8 c[0x128];
    s32 v208;
    s8 d[8];
    s32 v214;
    s8 e[0x10];
    s16 h228;
    s8 f[0x12];
    s32 v23C;
    s8 g[0xC];
    s16 h24C;
    s8 h[0x23E];
    s32 v48C;
    s32 v490;
    s32 v494;
    s8 i[0x66];
    s16 h4FE;
    s8 j[0x38];
    u32 v538;
} O_337230;
typedef struct {
    s8 a[16];
} V_30B980;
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
    s32 v[5];
} S_338B80;

extern R_330D40 D_003D2640[];
extern R_330D40 D_003D270C;
extern R_330D40 D_003D2718;
extern R_330D40 D_003D2724;
extern R_330D40 D_003D2784;
extern S_338B80 D_003D28B0[];
extern S_338B80 D_003D28F0[];
extern S_338B80 D_003D29E0[];
extern S_338B80 D_003D2A80[];
extern S_338B80 D_003D2AB0[];
extern S_338B80 D_003D2B50[];
extern S_338B80 D_003D2B80[];
extern S_338B80 D_003D2BD0[];
extern S_338B80 D_003D2C40[];
extern S_338B80 D_003D2DD0[];
extern S_338B80 D_003D2E50[];
extern s32 D_003D2790[];
extern s32 D_01DDE8E8;
extern s32 D_01DDE8F0;
extern s8 D_003D2EC0[];
extern s8 D_003D2F20[];
extern s8 D_003D2F78[];
extern u8 *D_003D2E90[];
extern u8 *D_003D2EF0[];
extern u8 *D_003D2F40[];
extern u8 D_009CB240;
extern u8 D_009CB241;
extern u8 D_009CB242;
extern u8 D_009CB243;
extern u8 D_009CB244;
extern u8 D_009CB245;
extern u8 D_009CB246;
extern u8 D_009CB248;
extern u8 D_009CB249;
extern u8 D_009CB24A;
extern u8 D_009E95C0;
extern u8 D_009E9730;
extern u8 D_009E9748;
extern u8 D_01DDE818;
extern u8 D_01DDE880;

extern O_337230 *func_0018A040(s32);
extern s32 func_001A3420(s32, s32, s32);
extern s32 func_003369A0(s32, s8);
extern s32 func_00336A10(s32, s8);
extern s32 func_0033A790(void);
extern s8 func_003365E0(s8, s32, s8);
extern s8 func_003366D0(s8, s32, s8);
extern u8 func_00336E50(u8 *, u8);
extern void func_0014E3F0(s32, s32);
extern void func_00155CA0(V_30B980 *);
extern void func_00155DA0(void (*)(void), V_30B980 *);
extern void func_001A3210(void);
extern void func_00302AE0(R_330D40 *, s32, s32);
extern void func_00302B40(R_330D40 *, s32, s32, s32, s32, s32, s32);
extern void func_00302BA0(R_330D40 *, s32, s32, s32);
extern void func_00302BF0(R_330D40 *, s32, s32, s32, s32);
extern void func_00330220(void *);
extern void func_003302F0(void);
extern void func_00336E10(void);
extern void func_003383D0(V_30B980 *);
extern void func_00338B80(K_331CA0 *);
extern void func_003392E0(void);
extern void func_003394C0(s32, s32, S_338B80 *);
extern void func_00339A90(void);
extern void func_00339BE0(void);
extern void func_00339FF0(void);

/* 0x3383D0 */
void func_003383D0(V_30B980 *t) {
    u16 k;
    u8 s;
    u8 *l;
    u8 i;
    O_337230 *a;
    O_337230 *b;
    if (D_009CB240 == 1) {
        k = func_001A3420(2, 2, 0);
        s = 3;
    } else {
        k = func_001A3420(D_009E9748, 2, 0);
        s = D_009E9748 + 1;
    }
    if (func_001A3420(D_009E9748, 0, 8)) {
        func_00155CA0(t);
        D_01DDE818 = 3;
        return;
    }
    if (k & 1) {
        func_00336E10();
        func_0014E3F0(0x126, 0);
    }
    if (D_01DDE8F0 == 0) {
        if (func_001A3420(2, 1, 0x2000) == 0) {
            D_01DDE8F0 = func_003365E0(D_01DDE8F0, 15, s);
        }
    } else {
        D_01DDE8F0 = func_003365E0(D_01DDE8F0, 15, s);
    }
    if (k & 0xA0 && (k & 0x50) == 0) {
        switch (D_01DDE8F0) {
        case 0:
            break;
        case 1:
            D_009CB240 = func_003366D0(D_009CB240, 3, s);
            break;
        case 2:
            if (D_009CB240 != 1 && D_009CB240 != 2) {
                D_009CB241 = func_003366D0(D_009CB241, 12, s);
            }
            break;
        case 3:
            if (D_009CB240 != 1 && D_009CB240 != 2 && D_009CB241 != 11) {
                l = D_003D2E90[D_009CB241];
                i = func_00336E50(l, D_009CB242);
                D_009CB242 = l[(u8)func_003366D0(i, D_003D2EC0[D_009CB241], s)];
            }
            break;
        case 4:
            if (D_009CB240 != 2 && (D_009CB240 != 0 || D_009CB241 != 11)) {
                D_009CB243 = func_003366D0(D_009CB243, 2, s);
            }
            break;
        case 5:
            if (D_009CB240 != 1 && D_009CB240 != 2 && D_009CB241 != 7 && D_009CB241 != 8 && D_009CB241 != 10 &&
                D_009CB241 != 11) {
                l = D_003D2F40[D_009CB241];
                i = func_00336E50(l, D_009CB244);
                D_009CB244 = l[(u8)func_003366D0(i, D_003D2F78[D_009CB241], s)];
            }
            break;
        case 6:
            D_009CB245 = func_003366D0(D_009CB245, 2, s);
            break;
        case 7:
            D_009CB246 = func_003366D0(D_009CB246, 4, s);
            break;
        case 8:
            if (D_009CB245 == 1) {
                D_009CB248 = func_003366D0(D_009CB248, 5, s);
            }
            break;
        case 9:
            D_009CB249 = func_003366D0(D_009CB249, 18, s);
            break;
        case 10:
            if (D_009CB240 != 2) {
                if (D_009CB241 == 11 && D_009CB24A == 0) {
                    if (k & 0x80) {
                        D_009CB24A = 2;
                    } else {
                        D_009CB24A = 1;
                    }
                } else {
                    l = D_003D2EF0[D_009CB241];
                    i = func_00336E50(l, D_009CB24A);
                    D_009CB24A = l[(u8)func_003366D0(i, D_003D2F20[D_009CB241], s)];
                }
            }
            break;
        }
        func_00339FF0();
    } else if (func_00336A10(0x2000, D_009E9748 + 1) && D_01DDE8F0 == 0) {
        if (D_01DDE818 == 2) {
            func_0014E3F0(0x126, 0);
            func_00155CA0(t);
            D_01DDE818 = 3;
            return;
        }
    } else if (func_003369A0(0x2000, s) && D_01DDE818 == 2) {
        switch (D_01DDE8F0) {
        case 13:
            func_0014E3F0(0x126, 0);
            D_01DDE8E8 = 0;
            func_00155DA0(func_00339A90, t);
            break;
        case 14:
            func_0014E3F0(0x126, 0);
            D_01DDE8E8 = 0;
            func_00155DA0(func_00339BE0, t);
            break;
        case 12:
            func_0014E3F0(0x126, 0);
            D_01DDE818 = 6;
            func_003302F0();
            func_00155CA0(t);
            break;
        case 11:
            a = func_0018A040(0);
            b = func_0018A040(1);
            if ((a->v48C & 0x6000) == 0 && (b->v48C & 0x6000) == 0 && (a->v494 & 0x10000) == 0 &&
                (b->v494 & 0x10000) == 0) {
                func_0014E3F0(0x126, 0);
                func_003302F0();
                D_01DDE818 = 7;
                D_01DDE8F0 = 0;
                D_009E95C0 = 9;
                D_01DDE880 = 0;
                if (D_009CB240 == 1) {
                    if (func_003369A0(0x2000, 1)) {
                        D_009E9730 = 0;
                    } else {
                        D_009E9730 = 1;
                    }
                    func_0033A790();
                    D_01DDE880 = 1;
                } else {
                    if (D_009CB240 == 2) {
                        D_009CB240 = 0;
                        func_0033A790();
                        D_01DDE880 = 2;
                    }
                    D_009E9730 = D_009E9748;
                }
                func_00155CA0(t);
            }
            break;
        }
    }
    func_003392E0();
}

/* 0x338B80 */
void func_00338B80(K_331CA0 *t) {
    W_331CA0 *w;
    s32 x, y;
    O_337230 *a;
    O_337230 *b;
    func_00330220(t);
    w = t->w;
    x = w->x;
    y = w->y;
    switch (w->id) {
    case 0:
        func_00302B40(&D_003D270C, x, y, -0x57DC, 0x20, 0x20, 0xA0);
        func_00302B40(&D_003D2718, x + 0x20, y, -0x57DC, 0x80, 0x20, 0xA0);
        func_00302B40(&D_003D2724, x + 0xA0, y, -0x57DC, 0x20, 0x20, 0xA0);
        func_00302AE0(&D_003D2640[D_003D2790[w->id]], x, y);
        break;
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
    case 11:
    case 13:
    case 15:
    case 17:
    case 19:
    case 22:
    case 23:
        func_00302AE0(&D_003D2640[D_003D2790[w->id]], x, y);
        break;
    case 21:
        a = func_0018A040(0);
        b = func_0018A040(1);
        if (a->v48C & 0x6000 || b->v48C & 0x6000 || a->v494 & 0x10000 || b->v494 & 0x10000) {
            func_00302BA0(&D_003D2640[D_003D2790[w->id]], x, y, 0x80);
        } else {
            func_00302AE0(&D_003D2640[D_003D2790[w->id]], x, y);
        }
        break;
    case 24:
        func_00302B40(&D_003D270C, x, y, -0x57DC, 0x20, 0x20, 0xA0);
        func_00302B40(&D_003D2718, x + 0x20, y, -0x57DC, 0x80, 0x20, 0xA0);
        func_00302B40(&D_003D2724, x + 0xA0, y, -0x57DC, 0x20, 0x20, 0xA0);
        func_00302AE0(&D_003D2640[D_003D2790[w->id]], x, y);
        break;
    case 25:
        func_00302BF0(&D_003D2784, x, y, -0x57CD, 0x5A);
        break;
    case 2:
        if (D_009CB240 == 1) {
            func_001A3210();
            func_003394C0(x, y, &D_003D28B0[D_009CB240]);
        } else {
            func_003394C0(x, y, &D_003D28B0[D_009CB240]);
        }
        break;
    case 4:
        if (D_009CB240 == 1 || D_009CB240 == 2) {
            func_003394C0(x, y, D_003D2E50);
        } else {
            func_003394C0(x, y, &D_003D28F0[D_009CB241]);
        }
        break;
    case 6:
        if (D_009CB240 == 1 || D_009CB240 == 2 || D_009CB241 == 11) {
            func_003394C0(x, y, D_003D2E50);
        } else {
            func_003394C0(x, y, &D_003D29E0[D_009CB242]);
        }
        break;
    case 8:
        if (D_009CB240 != 2 && (D_009CB240 != 0 || D_009CB241 != 11)) {
            func_003394C0(x, y, &D_003D2A80[D_009CB243]);
        } else {
            func_003394C0(x, y, D_003D2E50);
        }
        break;
    case 10:
        switch (D_009CB240) {
        case 1:
        case 2:
            func_003394C0(x, y, D_003D2E50);
            break;
        case 0:
            switch (D_009CB241) {
            case 7:
            case 8:
            case 10:
            case 11:
                func_003394C0(x, y, D_003D2E50);
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 9:
                func_003394C0(x, y, &D_003D2AB0[D_009CB244]);
                break;
            }
            break;
        }
        break;
    case 12:
        func_003394C0(x, y, &D_003D2B50[D_009CB245]);
        break;
    case 14:
        func_003394C0(x, y, &D_003D2B80[D_009CB246]);
        break;
    case 16:
        if (D_009CB245 != 1) {
            func_003394C0(x, y, D_003D2E50);
        } else {
            func_003394C0(x, y, &D_003D2BD0[D_009CB248]);
        }
        break;
    case 18:
        func_003394C0(x, y, &D_003D2C40[D_009CB249]);
        break;
    case 20:
        if (D_009CB240 == 2) {
            func_003394C0(x, y, D_003D2E50);
        } else if (D_009CB241 != 0 && D_009CB24A == 0) {
            func_003394C0(x, y, D_003D2E50);
        } else {
            func_003394C0(x, y, &D_003D2DD0[D_009CB24A]);
        }
        break;
    }
}
