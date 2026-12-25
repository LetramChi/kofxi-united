/* 0x337000-0x337FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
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
    s8 q[0x10];
    O_337230 *o;
} TK_337230;
typedef struct {
    TK_337230 *t[0x92];
} TT_337230;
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

extern TT_337230 D_009BDBC8[];
extern s32 D_009BDA70;
extern s32 D_01DDE7C8;
extern s32 D_01DDE7D0;
extern s32 D_01DDE7E8;
extern s32 D_01DDE8D8;
extern s8 D_00404B90[];
extern u8 D_009BDB53[][0x248];
extern u8 D_009CB240;
extern u8 D_009CB241;
extern u8 D_009CB242;
extern u8 D_009CB244;
extern u8 D_009CB24A;
extern u8 D_009E9748;
extern u8 D_01DDE810;
extern u8 D_01DDE818;

extern K_331CA0 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern O_337230 *func_0018A040(s32);
extern s32 func_0016A220(s32, s32, s32, s32);
extern s32 func_00171AB0(u32);
extern s32 func_0033A220(void);
extern s32 func_0033A750(void);
extern s32 rand(void);
extern u16 func_001A3420(s32, s32, s32);
extern void func_00140740(s32, O_337230 *);
extern void func_0014D0E0(void);
extern void func_00301AE0(s32, s32);
extern void func_003059E0(void (*)(void));
extern void func_0032FE70(void);
extern void func_003302F0(void);
extern void func_00330330(void);
extern void func_00330970(void);
extern void func_00333300(void);
extern void func_00336EA0(void (*)(void), s32, s8, s32, s32, s32);
extern void func_00336F40(void (*)(void), s32, s32, s32, s32, s32);
extern void func_00337230(O_337230 *);
extern void func_00337CB0(s32, O_337230 *);
extern void func_00337E70(void);
extern void func_003383D0(void);
extern void func_00338B80(void);
extern void func_0033A290(void);
extern void func_0033A510(void);
extern void func_0033BA10(void);
extern void func_0033C510(void);
extern void func_0033C9C0(void);
extern void func_0033CC90(s32);

/* 0x337230 */
void func_00337230(O_337230 *o) {
    s32 k = func_00171AB0(o->vDC);
    O_337230 *p;
    switch (D_009CB241) {
    case 0:
        break;
    case 9:
        if (D_009CB242 == 2 || D_009CB242 == 4) {
            u32 c = (u8)D_009BDA70;
            if ((!(c >= 0x84) && !(c < 0x7D)) || c >= 0xFD || c == 0) {
                func_0016A220(k, 0, 0, 1);
            } else {
                func_0016A220(k, 4, 0, 1);
            }
        } else {
            func_0016A220(k, 4, 0, 1);
        }
        break;
    case 10:
        func_0016A220(k, 8, 0, 1);
        break;
    case 1:
        if (D_009CB240 == 0 && D_009CB241 < 2u && (D_009CB244 == 1 || D_009CB244 == 3) && D_009CB242 != 7) {
            func_0016A220(k, 7, 0, 1);
        } else if (D_009CB240 == 0 && D_009CB241 < 2u && D_009CB244 == 2 && D_009CB242 != 7) {
            if (D_01DDE8D8 > 0) {
                func_0016A220(k, 7, 0, 1);
            } else {
                func_0016A220(k, 6, 0, 1);
            }
        } else {
            func_0016A220(k, 6, 0, 1);
        }
        break;
    case 2:
        func_0016A220(k, 2, 0, 1);
        break;
    case 3:
        if ((D_009BDA70 & 0x7F) == 0) {
            o->v214 = 1;
            func_00337CB0(1, o);
        }
        break;
    case 4:
        if ((D_009BDA70 & 0x7F) == 0) {
            o->v214 = 1;
        }
        func_00337CB0(7, o);
        break;
    case 5:
        if ((D_009BDA70 & 0x7F) == 0 && (o->v490 & 0x2000) == 0) {
            o->v214 = 1;
        }
        func_00337CB0(10, o);
        break;
    case 6:
        func_0016A220(k, 9, 0, 1);
        break;
    case 8:
        func_0016A220(k, 0x24, 0, 1);
        break;
    case 7:
        if ((o->v48C & 0x80000) == 0 && (o->v48C & 0x100000) == 0 && (o->v48C & 0x200000) == 0) {
            func_0016A220(k, 0x23, 0, 1);
        } else {
            func_0016A220(k, 4, 0, 1);
        }
        break;
    }
    p = D_009BDBC8[D_009E9748].t[D_009BDB53[D_009E9748][0]]->o;
    if (D_009CB241 == 0 && p->h4FE) {
        func_0016A220(k, 4, 0, 1);
    }
    if (D_009CB24A == 0 && D_009CB241 == 0 && func_001A3420(D_009E9748, 1, 1)) {
        func_0016A220(k, 4, 0, 1);
    }
    if (D_009CB244 == 4) {
        switch (D_009CB241) {
        case 7:
        case 8:
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 9:
        case 10:
            if (o->v494 & 1 && (o->v538 & 0xF0000) >> 16 != 8) {
                func_0018A040(D_009E9748 ^ 1);
                if (o->v490 & 0x2000 && o->v1C < 0 && o->h2 >= 0x220) {
                    if ((o->v23C & 1) == 0) {
                        if (o->v1C < 0) {
                            o->v23C |= 1;
                            func_0016A220(k, 0, 0x300, 1);
                        }
                    }
                    o->v208 = 0;
                    if ((D_009BDA70 & 3) == 0) {
                        o->v23C &= ~1;
                    }
                }
            }
            break;
        }
    } else if (D_009CB244 == 5) {
        if (o->v494 & 0x400) {
            o->v214 = 1;
            func_00140740(6, o);
        }
        o->v208 = 0;
    } else if (D_009CB244 == 6) {
        if (o->v494 & 0x400) {
            o->v214 = 1;
            func_00140740(7, o);
        }
        o->v208 = 0;
    }
    if (D_009CB241 == 6 || D_009CB241 == 5 || D_009CB241 == 4 || D_009CB241 == 3 || D_009CB241 == 2 ||
        (D_009BDA70 & 0x7F) == 0) {
        switch (D_009CB242) {
        case 0:
        case 7:
            break;
        case 1:
            switch (D_009CB241) {
            case 2:
            case 3:
            case 4:
            case 6:
                if (o->v490 & 0x2000 && o->v1C < 0 && o->h2 >= 0x220) {
                    func_0016A220(k, 0, 0x100, 1);
                }
                break;
            case 5:
                if (o->v490 & 0x2000 && o->v214 == 1) {
                    func_0016A220(k, 0, 0x100, 1);
                }
                break;
            default:
                func_0016A220(k, 0, 0x100, 1);
                break;
            }
            break;
        case 2:
            switch (D_009CB241) {
            case 2:
            case 3:
            case 4:
            case 6:
                if (o->v490 & 0x2000 && o->v1C < 0 && o->h2 >= 0x20C) {
                    func_0016A220(k, 0, 0x400, 1);
                }
                break;
            case 5:
                if (o->v490 & 0x2000 && o->v214 == 1) {
                    func_0016A220(k, 0, 0x400, 1);
                }
                break;
            default:
                func_0016A220(k, 0, 0x400, 1);
                break;
            }
            break;
        case 3:
            switch (D_009CB241) {
            case 2:
            case 3:
            case 4:
            case 6:
                if (o->v490 & 0x2000 && o->v1C < 0 && o->h2 >= 0x220) {
                    func_0016A220(k, 0, 0x200, 1);
                }
                break;
            case 5:
                if (o->v490 & 0x2000 && o->v214 == 1) {
                    func_0016A220(k, 0, 0x200, 1);
                }
                break;
            default:
                func_0016A220(k, 0, 0x200, 1);
                break;
            }
            break;
        case 4:
            switch (D_009CB241) {
            case 2:
            case 3:
            case 4:
            case 6:
                if (o->v490 & 0x2000 && o->v1C < 0 && o->h2 >= 0x220) {
                    func_0016A220(k, 0, 0x800, 1);
                }
                break;
            case 5:
                if (o->v490 & 0x2000 && o->v214 == 1) {
                    func_0016A220(k, 0, 0x800, 1);
                }
                break;
            default:
                func_0016A220(k, 0, 0x800, 1);
                break;
            }
            break;
        case 5:
            o->v23C |= 0x20000;
            o->h24C = 0;
            o->h228 = 0;
            if ((s32)(2.0 * rand() / 2147483648.0)) {
                func_0016A220(k, 4, 0x400, 1);
            } else {
                func_0016A220(k, 4, 0x800, 1);
            }
            break;
        case 6:
            if ((s32)(2.0 * rand() / 2147483648.0)) {
                func_0016A220(k, 0, 0xA00, 1);
            } else {
                func_0016A220(k, 0, 0x500, 1);
            }
            break;
        }
    }
}

/* 0x337E70 */
void func_00337E70(void) {
    W_331CA0 *w;
    s32 n;
    switch (D_01DDE818) {
    case 0:
        func_0014D0E0();
        func_00301AE0(0, 3);
        func_003302F0();
        w = func_00155B50(func_00330970, D_00404B90, 0, 0x34, 0)->w;
        w->x = 0;
        w->y = -0x40;
        w->st = 0;
        func_00330330();
        D_01DDE818++;
        break;
    case 1:
        if ((D_01DDE7D0 & 1) == 0 && D_01DDE7C8 < 0x1A) {
            switch (D_01DDE7C8) {
            case 0:
                func_00336EA0(func_00338B80, 1, 0, 0x280, 0x40, 0x1A0);
                D_01DDE7C8++;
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
                n = (D_01DDE7C8 - 1) / 2 * 24 + 0x60;
                func_00336EA0(func_00338B80, 0, D_01DDE7C8, -0x120, n, 0x40);
                D_01DDE7C8++;
                func_00336EA0(func_00338B80, 1, D_01DDE7C8, 0x2E0, n, 0x200);
                D_01DDE7C8++;
                break;
            case 21:
            case 22:
            case 23:
                func_00336EA0(func_00338B80, 0, D_01DDE7C8, -0x120, (D_01DDE7C8 - 21) * 24 + 0x150, 0x40);
                D_01DDE7C8++;
                break;
            case 24:
                func_00336EA0(func_00338B80, 1, 24, 0x280, 0x1A0, 0x1A0);
                D_01DDE7C8++;
                break;
            case 25:
                func_00336F40(func_00338B80, 0, 25, -0x120, 0x130, 0xA8);
                D_01DDE7C8++;
                break;
            }
        }
        if (D_01DDE7D0 > 0x2B) {
            func_00155B50(func_003383D0, D_00404B90, 0, 0, 0);
            D_01DDE810 = 0;
            D_01DDE818++;
        }
        D_01DDE7D0++;
        break;
    case 2:
        func_003302F0();
        break;
    case 3:
        if (func_0033A750()) {
            D_01DDE7E8 = 0;
            func_00155B50(func_0032FE70, D_00404B90, 0, 0, 0);
            D_01DDE818 = 8;
            D_01DDE810 = 0;
        } else if (D_01DDE810 & 1) {
            if (D_01DDE810 & 2) {
                D_01DDE810 = 0;
                if (func_0033A220()) {
                    return;
                }
            }
        }
        break;
    case 4:
        if (D_01DDE810 & 8) {
            func_0033A510();
            D_01DDE818 = 0;
        }
        break;
    case 5:
        if (D_01DDE810 & 8) {
            func_0033A290();
            D_01DDE818 = 0;
        }
        break;
    case 6:
        if (D_01DDE7D0++ > 0x1E) {
            func_003059E0(func_00333300);
            func_003302F0();
            D_01DDE818 = 0;
        }
        break;
    case 7:
        if (D_01DDE7D0++ > 0x1E) {
            func_00155B50(func_0033C9C0, D_00404B90, 0, 0, 0);
            func_003059E0(func_0033C510);
            func_003302F0();
            func_0033BA10();
            func_00301AE0(0, 7);
            func_0033CC90(10);
            D_01DDE818 = 1;
        }
        break;
    case 8:
        if (D_01DDE810 & 8) {
            func_0033A220();
        }
        break;
    case 9:
    case 10:
        break;
    }
}
