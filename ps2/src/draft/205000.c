/* 0x205000-0x205FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x5C];
    s32 pg;
    s8 q[4];
    u8 a;
    u8 b;
    s8 r[0x4BE];
    u8 t[1];
} G_205180;

extern G_205180 *D_01C09BF8;
extern s8 *D_009EB7D0;
extern u8 D_003998D0[];

extern s32 func_00205130(s32, s32);
extern s32 func_00205860(s32, s32);
extern s32 func_002076F0(u8);
extern void func_002039E0(u8 *, u8 *, u8 *, s32, s32);
extern void func_00203A70(s32 *, s32, s32);
extern void func_00203B00(s32 *, s32, s32);
extern void func_00203BA0(u8, u8, u8, s32, s32);
extern void func_00205180(s32);
extern void func_00205210(void);
extern void func_00205250(void);
extern void func_00205390(s32, s32);
extern void func_00205410(void);
extern void func_00205750(s32);
extern void func_002057C0(void);
extern void func_00205800(s32, s32);
extern void func_00205C30(s32, s32 *, s32 *);

static inline s32 no_205860(u8 c) {
    return func_002076F0(c) == 0;
}

static inline s32 small_205860(s32 b) {
    return b <= 0x20;
}

static inline s32 bef_205860(s32 a, s32 b) {
    return a < b && a != 0;
}

static inline s32 bef2_205860(s32 a, s32 b) {
    if (a < b) {
        return a != 0;
    }
    return 0;
}

static inline s32 bef3_205860(s32 a, s32 b) {
    s32 r = 0;
    if (a < b) {
        r = a != 0;
    }
    return r;
}

/* 0x205130 */
s32 func_00205130(s32 a, s32 b) {
    s32 n = b + a * 16;
    if (a % 2) {
        if (b < 8) {
            n -= 8;
        }
    } else {
        if (b > 7) {
            n += 8;
        }
    }
    return n;
}

/* 0x205180 */
void func_00205180(s32 a) {
    s32 n, v;
    s32 *p = (s32 *)(D_009EB7D0 + 0x20400);
    for (n = 1; n < 16; n++) {
        func_00203A70(&v, a, n);
        p[func_00205130(a, n)] = v;
    }
}

/* 0x205210 */
void func_00205210(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        func_00205180(var_s0);
        var_s0 += 1;
    } while (var_s0 < 0x10);
}

/* 0x205250 */
void func_00205250(void) {
    s32 v;
    s32 *p;
    s32 k;
    u8 c = D_01C09BF8->t[D_01C09BF8->b + D_01C09BF8->pg * 16];
    func_00203A70(&v, c, D_01C09BF8->a + 1);
    p = (s32 *)(D_009EB7D0 + 0x20400);
    k = func_00205130(c, D_01C09BF8->a + 1);
    p += k;
    *p = v;
}

/* 0x205390 */
void func_00205390(s32 i, s32 n) {
    s32 v;
    s32 *p;
    s32 k;
    func_00203A70(&v, i, n + 1);
    p = (s32 *)(D_009EB7D0 + 0x20400);
    k = func_00205130(D_01C09BF8->t[i], n + 1);
    p += k;
    *p = v;
}

/* 0x205410 */
void func_00205410(void) {
    s32 b, a, v;
    for (a = 0; a < 12; a++) {
        for (b = 1; b < 16; b++) {
            s32 *p;
            s32 k;
            func_00203B00(&v, a, b);
            p = (s32 *)(D_009EB7D0 + 0x40800);
            k = func_00205130(a + 1, b);
            p += k;
            *p = v;
        }
    }
}

/* 0x205750 */
void func_00205750(s32 k) {
    s32 i;
    u8 a, b, c;
    for (i = 1; i < 16; i++) {
        func_002039E0(&a, &b, &c, k, i);
        func_00203BA0(a, b, c, k, i);
    }
}

/* 0x2057C0 */
void func_002057C0(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        func_00205750(var_s0);
        var_s0 += 1;
    } while (var_s0 < 0x10);
}

/* 0x205800 */
void func_00205800(s32 k, s32 i) {
    u8 a, b, c;
    func_002039E0(&a, &b, &c, k, i);
    func_00203BA0(a, b, c, k, i);
}

/* 0x205860 */
s32 func_00205860(s32 a, s32 b) {
    s32 i;
    s32 z;
    if (a == b) {
        return b;
    }
    z = b < 33;
    if (!z) {
        z = 0;
        if (a < b) {
            z = a != 0;
        }
        if (z) {
            i = b - 0x20;
            for (b = 0; (i < 15) && (z = D_003998D0[i]); i++) {
                if (func_002076F0(z)) {
                    b = i + 0x20;
                    break;
                }
            }
        } else {
            i = b - 0x20;
            for (b = 0x20; i >= 0; i--) {
                z = !func_002076F0(D_003998D0[i]);
                if (!z) {
                    b = i + 0x20;
                    break;
                }
            }
        }
    }
    return b;
}

/* 0x205C30 */
void func_00205C30(s32 c, s32 *a, s32 *b) {
    *b = c + 32;
    if (c == 127) {
        *a = 255;
        *b = 255;
    } else if (c > 0) {
        *a = D_003998D0[c];
    } else {
        *a = c + 32;
    }
}
