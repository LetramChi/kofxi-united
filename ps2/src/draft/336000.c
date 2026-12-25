/* 0x336000-0x336FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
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
} W_335250;
typedef struct {
    s8 a[16];
    W_335250 *w;
} K_335250;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
} R_302AE0;
typedef struct {
    s8 a;
    s8 b;
    s16 x;
    s16 y;
    s8 p[6];
    s32 c;
    s32 q;
    s32 v;
    s32 to;
    s32 d;
    s8 r[12];
    s32 last;
} W_32FF70;
typedef struct {
    s8 p[16];
    W_32FF70 *w;
} K_32FF70;

extern R_302AE0 D_003D1CC0;
extern R_302AE0 D_003D1CCC;
extern R_302AE0 D_003D1CD8;
extern R_302AE0 D_003D1E04;
extern R_302AE0 D_003D1E10;
extern R_302AE0 D_003D1E1C;
extern R_330D40 D_003D1B10[];
extern R_330D40 D_003D1CE4;
extern R_330D40 D_003D1CF0;
extern R_330D40 D_003D1CFC;
extern s32 D_01DDE808;
extern s8 D_00404B90[];
extern s8 D_009CB240[];
extern s8 D_009CB24A;
extern s8 D_009CB268;
extern s8 D_009CB269;
extern s8 D_009CB26A;
extern s8 D_009CB26B;
extern s8 D_009CB270;
extern s8 D_009CB271;
extern s8 D_009CB272;
extern s8 D_009CB273;
extern s8 D_009CB274;
extern s8 D_009CB275;
extern s8 D_009CB276;
extern s8 D_009CB277;
extern s8 D_009CB278;
extern s8 D_009CB279;
extern s8 D_009CB27A;
extern s8 D_009CB280;
extern s8 D_009CB281;
extern s8 D_009CB282;
extern s8 D_009CB283;
extern s8 D_009CB284;
extern s8 D_009CB285;
extern s8 D_009CB286;
extern u16 D_009BEA22;
extern u16 D_009BEA2E;
extern u16 pads[][6];
extern u8 D_003D1E80[];
extern u8 D_009CB288;
extern u8 D_01DDE818;

extern K_32FF70 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern s32 func_00336920(s32, s32);
extern s32 func_003369A0(s32, s8);
extern s32 func_00336A10(u16, s8);
extern s32 func_00336AF0(u16, s8);
extern s32 memset(s8 *, s32, s32);
extern s8 func_00336520(s8, s8);
extern s8 func_003365E0(s8, s8, s8);
extern s8 func_003366D0(s8, s8, s8);
extern s8 func_003367C0(s8, s8);
extern u8 func_00336E50(u8 *, u8);
extern void func_0014E3F0(s32, s32);
extern void func_00155CA0(void *);
extern void func_00302AE0(R_330D40 *, s32, s32);
extern void func_00302C50(R_302AE0 *, s32, s32, s32);
extern void func_00302CB0(R_330D40 *, s32, s32, s32, s32);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00330220(void);
extern void func_003361D0(K_335250 *);
extern void func_003363A0(void *);
extern void func_00336880(void);
extern void func_00336C10(void);
extern void func_00336CA0(void);
extern void func_00336D00(void);
extern void func_00336E10(void);
extern void func_00336EA0(void (*f)(void), s8, s8, s16, s16, s32);
extern void func_00336F40(void (*f)(void), s8, s8, s16, s16, s32);

/* 0x3361D0 */
void func_003361D0(K_335250 *t) {
    R_330D40 *r;
    R_330D40 *b;
    s32 x, y;
    b = (R_330D40 *)(s32)D_003D1B10;
    func_00330220();
    x = t->w->x;
    y = t->w->y;
    switch (t->w->id) {
    case 0:
        func_00302AE0(&b[52], x, y);
        break;
    case 1:
        func_00302AE0(&b[54], x - 0x40, y);
        break;
    case 2:
        func_00302AE0(&b[53], x - 0x40, y);
        break;
    case 3:
        func_00302AE0(&b[55], x - 0xA0, y);
        func_00302AE0(&b[54], x - 0x40, y);
        func_00302AE0(&b[8], x, y);
        func_00302AE0(&b[D_003D1E80[D_009CB288]], x + 0x20, y);
        break;
    case 5:
        func_00302AE0(&b[9], x, y);
        func_00302CB0(&D_003D1CE4, x, y, -0x57D8, 0xA0);
        r = (R_330D40 *)(s32)&D_003D1CF0;
        func_00302EA0(x + 0x20, y - 16, -0x57D8, 0x40, 0x20, r->x, r->y, r->w, r->h, 0xA0, 0, 1);
        func_00302CB0(&D_003D1CFC, x + 0x60, y, -0x57D8, 0xA0);
        break;
    case 4:
        func_00302AE0(&b[10], x, y);
        break;
    }
}

/* 0x3363A0 */
void func_003363A0(void *t) {
    R_302AE0 *r;
    s32 y = D_01DDE808 * 32 + 0xB0;
    if (D_01DDE808 == 3) {
        func_00302C50(&D_003D1CC0, 0x1E0, 0x190, -0x57D7);
        r = (R_302AE0 *)(s32)&D_003D1CCC;
        func_00302EA0(0x200, 0x190 - 16, -0x57D7, 0x40, 0x20, r->x, r->y, r->w, r->h, 255, 0, 1);
        func_00302C50(&D_003D1CD8, 0x240, 0x190, -0x57D7);
    } else {
        func_00302C50(&D_003D1E04, 0x80, y, -0x57D7);
        r = (R_302AE0 *)(s32)&D_003D1E10;
        func_00302EA0(0xA0, y - 16, -0x57D7, 0x140, 0x20, r->x, r->y, r->w, r->h, 255, 0, 3);
        func_00302C50(&D_003D1E1C, 0x1E0, y, -0x57D7);
    }
    if (D_01DDE818 >= 3) {
        func_00155CA0(t);
    }
}

/* 0x336520 */
s8 func_00336520(s8 i, s8 n) {
    u16 k = pads[0][3] | pads[1][3];
    if (k & 0x50) {
        func_0014E3F0(0x125, 0);
        i++;
        if (k & 0x10) {
            i -= 2;
        }
        if (i < 0) {
            i = n - 1;
        } else if (i >= n) {
            i = 0;
        }
    }
    return i;
}

/* 0x3365E0 */
s8 func_003365E0(s8 i, s8 n, s8 who) {
    u16 k = 0;
    if (who & 1) {
        k |= pads[0][3];
    }
    if (who & 2) {
        k |= pads[1][3];
    }
    if (k & 0x50) {
        func_0014E3F0(0x125, 0);
        i++;
        if (k & 0x10) {
            i -= 2;
        }
        if (i < 0) {
            i = n - 1;
        } else if (i >= n) {
            i = 0;
        }
    }
    return i;
}

/* 0x3366D0 */
s8 func_003366D0(s8 i, s8 n, s8 who) {
    u16 k = 0;
    if (who & 1) {
        k |= pads[0][3];
    }
    if (who & 2) {
        k |= pads[1][3];
    }
    if (k & 0xA0) {
        func_0014E3F0(0x125, 0);
        i++;
        if (k & 0x80) {
            i -= 2;
        }
        if (i < 0) {
            i = n - 1;
        } else if (i >= n) {
            i = 0;
        }
    }
    return i;
}

/* 0x3367C0 */
s8 func_003367C0(s8 i, s8 n) {
    u16 k = pads[0][3] | pads[1][3];
    if (k & 0xA0) {
        func_0014E3F0(0x125, 0);
        i++;
        if (k & 0x80) {
            i -= 2;
        }
        if (i < 0) {
            i = n - 1;
        } else if (i >= n) {
            i = 0;
        }
    }
    return i;
}

/* 0x336880 */
void func_00336880(void) {
    u16 k = pads[0][3] | 1 [pads][3];
    s8 i = D_009CB26B;
    if (((u32)k) & 0xA0) {
        i++;
        if (k & 0x80) {
            i -= 2;
        }
        if (i < 0) {
            i = 7;
        } else if (i >= 8) {
            i = 0;
        }
        D_009CB26B = i;
        func_0014E3F0(0x125, 0);
    }
}

/* 0x336920 */
s32 func_00336920(s32 i, s32 n) {
    u16 k = pads[0][3] | pads[1][3];
    if (k & 0xA0) {
        i++;
        if (k & 0x80) {
            i -= 2;
        }
        if (i < 0) {
            return 0;
        }
        if (i >= n) {
            return n;
        }
        func_0014E3F0(0x125, 0);
    }
    return i;
}

/* 0x3369A0 */
s32 func_003369A0(s32 arg0, s8 arg1) {
    if ((arg1 & 1) && (D_009BEA22 & (arg0 & 0xFFFF))) {
        return 1;
    }
    if ((arg1 & 2) && (D_009BEA2E & (arg0 & 0xFFFF))) {
        return 1;
    }
    return 0;
}

/* 0x336A10 */
s32 func_00336A10(u16 b, s8 who) {
    if (who & 1) {
        u16 p = pads[0][2];
        u16 k = pads[0][0];
        if (k & 0xF0) {
            return 0;
        }
        if (p & b && !(k & b)) {
            pads[0][1] &= b ^ 0xFFFF;
            return 1;
        }
    }
    if (who & 2) {
        u16 k = pads[1][0];
        u16 p = pads[1][2];
        if (k & 0xF0) {
            return 0;
        }
        if (p & b && !(k & b)) {
            return 1;
        }
    }
    return 0;
}

/* 0x336AF0 */
s32 func_00336AF0(u16 b, s8 who) {
    if (who & 1 && pads[0][1] & b) {
        if (b & 0x2000) {
            func_0014E3F0(0x126, 0);
        } else if (b & 0x4000) {
            func_0014E3F0(0x13E, 0);
        } else if (b & 0xF0) {
            func_0014E3F0(0x125, 0);
        }
        return 1;
    }
    if (who & 2 && pads[1][1] & b) {
        if (b & 0x2000) {
            func_0014E3F0(0x126, 0);
        } else if (b & 0x4000) {
            func_0014E3F0(0x13E, 0);
        } else if (b & 0xF0) {
            func_0014E3F0(0x125, 0);
        }
        return 1;
    }
    return 0;
}

/* 0x336C10 */
void func_00336C10(void) {
    memset(&D_009CB270, 0, 0xB);
    D_009CB270 = 1;
    D_009CB271 = 3;
    D_009CB272 = 2;
    D_009CB273 = 1;
    D_009CB275 = 3;
    D_009CB276 = 3;
    D_009CB277 = 0;
    D_009CB278 = 0;
    D_009CB279 = 0;
    D_009CB27A = 0;
    D_009CB274 = 1;
}

/* 0x336CA0 */
void func_00336CA0(void) {
    memset(&D_009CB280, 0, 7);
    D_009CB280 = 0;
    D_009CB281 = 0;
    D_009CB282 = 0;
    D_009CB283 = 0;
    D_009CB284 = 0;
    D_009CB285 = 0;
    D_009CB286 = 0;
}

/* 0x336D00 */
void func_00336D00(void) {
    memset(&D_009CB268, 0, 4);
    D_009CB268 = 0;
    D_009CB269 = 1;
    D_009CB26A = 3;
    D_009CB26B = 3;
}

/* 0x336E10 */
void func_00336E10(void) {
    memset(D_009CB240, 0, 0xB);
    D_009CB24A = 2;
}

/* 0x336E50 */
u8 func_00336E50(u8 *l, u8 c) {
    u8 i;
    for (i = 0; *l != 0xFF; i++, l++) {
        if (*l == c) {
            return i;
        }
    }
    return 0;
}

/* 0x336EA0 */
void func_00336EA0(void (*f)(void), s8 a, s8 b, s16 x, s16 y, s32 to) {
    W_32FF70 *w = func_00155B50(f, D_00404B90, 0, 0x34, 0)->w;
    w->c = a;
    w->d = a;
    w->a = b;
    w->x = x;
    w->y = y;
    w->b = 0;
    w->v = 0x30;
    w->to = to;
    w->last = 0;
}

/* 0x336F40 */
void func_00336F40(void (*f)(void), s8 a, s8 b, s16 x, s16 y, s32 to) {
    W_32FF70 *w = func_00155B50(f, D_00404B90, 0, 0x34, 0)->w;
    w->c = a;
    w->d = a;
    w->a = b;
    w->x = x;
    w->y = y;
    w->b = 0;
    w->v = 0x30;
    w->to = to;
    w->last = 1;
}
