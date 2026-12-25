/* 0x208000-0x208FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 cur;
    s32 p;
    s32 st;
    s32 all;
    s32 p2;
    s32 x;
    s32 y;
    s32 two;
    s32 h20;
    s8 q[0x38];
    s32 z5C;
    u8 a60;
    u8 a61;
    u8 a62;
    u8 a63;
    u8 a64;
    u8 a65;
    u8 a66;
    u8 a67;
    s8 q2[4];
    u16 u6C;
    u16 pal[0x241];
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u8 fa;
    u8 fb;
    u8 fc;
    u8 fd;
    u8 fe;
    u8 ff;
    u8 g0;
    u8 g1;
    u8 n2;
    u8 g3;
    u16 tab[16];
    u8 t[1];
} S_208CF0;
typedef struct {
    u16 k[6];
} K_1A21D0;

extern K_1A21D0 pads[];
extern S_208CF0 *D_01C09BF8;
extern u16 *D_009EB7C8;
extern u16 D_009BF240[][512];
extern u8 D_003998A0[];
extern u8 D_009E9480;

extern s32 func_00208BD0(u8, s32, s32, s32 *);
extern s32 func_00208C60(s32, s32, s32, s32 *);
extern s32 func_00342AF0(s32, s32, u16);
extern s32 func_00342B80(s32, s32, u16);
extern void func_0014E3F0(s32, s32);
extern void func_00203E40(s32);
extern void func_002041D0();
extern void func_00205250(void);
extern void func_002052E0(void);
extern void func_00205410(void);
extern void func_002054B0(void);
extern void func_00205750(s32);
extern void func_00205800(s32, s32);
extern void func_00205C80(s32, s32, s32, s32);
extern void func_00205D60(s32, s32);
extern void func_00205EA0(s32, s32);
extern void func_00208150(void);
extern void func_00208190(void);
extern void func_002081D0(void);
extern void func_00208770(void);
extern void func_00208CF0(void);
extern void func_002094C0(void);
extern void task_set(void (*)(void));

static inline s32 lim_208CF0(s32 v) {
    if (v > 11) {
        v = 11;
    }
    return v;
}

static inline void lim2_208CF0(u8 *d, u8 *p) {
    s32 v = *p;
    if (v > 11) {
        v = 11;
    }
    *d = v;
}

static inline u8 lim3_208CF0(u8 v) {
    if (v > 11) {
        return 11;
    }
    return v;
}

static inline s32 any_208CF0(u16 k) {
    return func_00342AF0(2, 0, k);
}

/* 0x208CF0 */
void func_00208CF0(void) {
    s32 err;
    s32 rep;
    u16 k;
    u8 *a;
    u8 *b;
    u8 *a2;
    u8 *b2;
    s32 oa;
    u16 held;
    s32 ob;
    u16 now;
    u8 n;
    s32 v;
    held = pads[D_009E9480].k[0];
    now = pads[D_009E9480].k[1];
    rep = (*(pads + D_009E9480)).k[3];
    err = 0;
    func_002054B0();
    if (D_01C09BF8->two) {
        a = &D_01C09BF8->a66;
        b = &D_01C09BF8->a67;
        a2 = &D_01C09BF8->a64;
        b2 = &D_01C09BF8->a65;
        n = 12;
    } else {
        n = D_01C09BF8->n2;
        a = &D_01C09BF8->a64;
        b = &D_01C09BF8->a65;
        a2 = &D_01C09BF8->a66;
        b2 = &D_01C09BF8->a67;
    }
    oa = *a;
    ob = *b;
    if (D_01C09BF8->f0 == 3) {
        if (!(D_01C09BF8->a61 & 2)) {
            *a = func_00208C60(15, oa, rep, &err);
        }
        if (!(D_01C09BF8->a61 & 1)) {
            *b = func_00208BD0(n, *b, rep, &err);
        }
    } else {
        if (!(D_01C09BF8->a61 & 2)) {
            *a = func_00342B80(15, oa, rep);
        }
        if (!(D_01C09BF8->a61 & 1)) {
            *b = func_00342AF0(n, *b, rep);
        }
    }
    if (((oa == 0) && ((*a) == 14)) || ((oa == 14) && ((*a) == 0))) {
        err |= 1;
    }
    if (D_01C09BF8->y) {
        k = rep;
        if (func_00342AF0(2, 0, k)) {
            func_00205410();
        }
        if ((D_01C09BF8->all && func_00342B80(2, 0, k)) && (D_01C09BF8->f0 != 3)) {
            *a2 = 0;
            *a = 0;
            if ((D_01C09BF8->two == 0) && (D_01C09BF8->f0 != 3)) {
                v = *b;
                v = (v > 11) ? (11) : (v);
                *b2 = v;
            }
            func_00205410();
            func_00203E40(D_01C09BF8->tab[D_01C09BF8->a65]);
            D_01C09BF8->two = !D_01C09BF8->two;
            return;
        }
        if (err & 1) {
            *a2 = *a;
            *a = oa;
            if (D_01C09BF8->two == 0) {
                v = *b;
                v = (v > 11) ? (11) : (v);
                *b2 = v;
            }
            D_01C09BF8->two = !D_01C09BF8->two;
            func_00205410();
            func_00203E40(D_01C09BF8->tab[D_01C09BF8->a65]);
        }
    }
    if ((D_01C09BF8->two == 0) && (ob != (*b))) {
        func_00203E40(D_01C09BF8->tab[D_01C09BF8->a65]);
    }
    if (now & 0x8000) {
        if (D_01C09BF8->f0 == 3) {
            return;
        }
        func_002041D0();
        func_00205C80((u8)D_01C09BF8->cur, (u8)D_01C09BF8->h20, *a, *b);
        return;
    }
    if (held & 0x8000) {
        if (D_01C09BF8->f0 == 3) {
            func_00205D60(*a, *b);
        }
        return;
    }
    if ((D_01C09BF8->f0 == 3) && (held ^ 0x8000)) {
        func_00208190();
        return;
    }
    if ((now & 0x2000) && D_01C09BF8->f1) {
        D_01C09BF8->all = 0;
        D_01C09BF8->u6C = D_009BF240[D_01C09BF8->z5C][((D_01C09BF8->a64 + (D_01C09BF8->h20 * 256)) +
                                                       (D_01C09BF8->t[D_01C09BF8->a65 + (D_01C09BF8->z5C * 16)] * 16)) +
                                                      1];
        func_002041D0(2);
        func_0014E3F0(0x126, 0);
        task_set(func_002094C0);
        D_01C09BF8->a61 = 0;
        return;
    }
    if (now & 8) {
        if (D_01C09BF8->f7 == 9) {
            D_01C09BF8->y = 1;
            D_01C09BF8->f7 = 11;
            D_01C09BF8->f1 = 0;
            func_00205410();
            return;
        }
        if (D_01C09BF8->y) {
            func_002081D0();
        }
        return;
    }
    if (now & 1) {
        if (D_01C09BF8->f8 == 10) {
            if (D_01C09BF8->all) {
                func_0014E3F0(0x126, 0);
                func_00205750(D_01C09BF8->a65);
                func_002052E0();
                return;
            } else {
                func_0014E3F0(0x126, 0);
                func_00205800(D_01C09BF8->a65, D_01C09BF8->a64 + 1);
                func_00205250();
            }
        }
        return;
    }
    if (now & 0x4000) {
        func_0014E3F0(0x13E, 0);
        if (D_01C09BF8->x) {
            func_00208150();
        } else if (D_01C09BF8->y) {
            func_002081D0();
        } else {
            func_002041D0(0);
            task_set(func_00208770);
            D_01C09BF8->a61 = 0;
            D_01C09BF8->all = 0;
            D_01C09BF8->a64 = 0;
            D_01C09BF8->a65 = 0;
            func_00203E40(D_009EB7C8[D_003998A0[D_01C09BF8->cur] * 16]);
        }
        return;
    }
    if (now & 0x800) {
        if (D_01C09BF8->f5 == 5) {
            D_01C09BF8->a61 |= 2;
            D_01C09BF8->f5 = 7;
            D_01C09BF8->all = 1;
        } else {
            D_01C09BF8->a61 ^= 2;
            D_01C09BF8->f5 = 5;
            D_01C09BF8->all = 0;
        }
        return;
    }
    if (now & 0x400) {
        if (D_01C09BF8->f6 == 6) {
            D_01C09BF8->x = 1;
            D_01C09BF8->f1 = 0;
            D_01C09BF8->f6 = 7;
        } else if (D_01C09BF8->x) {
            func_00208150();
        }
        return;
    }
    if (now & 0x1000) {
        func_00205EA0(D_01C09BF8->a64, D_01C09BF8->a65);
    }
}
