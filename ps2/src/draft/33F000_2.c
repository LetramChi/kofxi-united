/* 0x33F000-0x33FFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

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
    s32 v20[3];
    s32 v2C;
} W_33F940;
typedef struct {
    s8 a[16];
    W_33F940 *w;
} K_33F940;

extern R_330D40 D_003D3830[];
extern R_330D40 D_003D38B4;
extern R_330D40 D_003D3C68;
extern s32 D_003D3EA8[];
extern s32 D_003D3EB8[];
extern s32 D_003D3EC8[];
extern s32 D_003D3ED8[];
extern s32 D_01DDEA64;
extern s32 D_01DDEA68;
extern s32 D_01DDEA78;
extern s32 D_01DDEA7C;
extern u32 D_003D3EF8[];
extern u32 D_009BDA70;
extern u8 D_003D3E90[];
extern u8 D_003D3F08[];
extern u8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 D_01DDE820;

extern u8 func_00340470(u8, u8, u8);
extern void func_00155CA0(K_33F940 *);
extern void func_00302AE0(R_330D40 *, s32, s32);
extern void func_00302B40(R_330D40 *, s32, s32, s32, s32, s32, s32);
extern void func_00302BA0(R_330D40 *, s32, s32, s32);
extern void func_00302E00(R_330D40 *, s32, s32, s32, s32);
extern void func_00302E50(R_330D40 *, s32, s32, s32, s32, s32);
extern void func_0033F940(K_33F940 *);
extern void func_003404D0(u8, u8, s32, s32);
extern void func_00340680(s32, s32, s32);

/* 0x33F940 */
void func_0033F940(K_33F940 *t) {
    W_33F940 *w;
    R_330D40 *b;
    s32 x, y, i, n;
    s32 g;
    g = func_00340470(0x7F, 0xFF * (D_009BDA70 % 120) / 120, 0xE0);
    w = t->w;
    x = w->x;
    y = w->y;
    switch (w->st) {
    case 0:
        if (w->vC == 0) {
            x += w->v14;
            if (x >= w->v18) {
                x = w->v18;
                w->st++;
                if (w->v2C) {
                    D_01DDE810 |= 2;
                }
            }
        } else {
            x -= w->v14;
            if (x <= w->v18) {
                x = w->v18;
                w->st++;
                if (w->v2C) {
                    D_01DDE810 |= 2;
                }
            }
        }
        break;
    case 1:
        switch (w->id) {
        case 0:
        case 7:
        case 8:
            if (D_01DDE818 >= 9) {
                w->st++;
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            if (D_01DDE818 >= 9) {
                w->st++;
            } else if (D_01DDE818 == 3) {
                w->st++;
            }
            break;
        }
        break;
    case 2:
        if (w->vC == 0) {
            x -= 0x30;
            if (x <= -0x120) {
                if (w->v2C) {
                    D_01DDE810 |= 2;
                }
                func_00155CA0(t);
                return;
            }
        } else {
            x += 0x30;
            if (x > 0x280) {
                if (w->v2C) {
                    D_01DDE810 |= 2;
                }
                func_00155CA0(t);
                return;
            }
        }
        break;
    }
    w->x = x;
    w->y = y;
    b = (R_330D40 *)(s32)D_003D3830;
    if (D_01DDEA78 == 2) {
        switch (w->id) {
        case 0:
            func_00302AE0(&b[D_003D3E90[(s32)(D_01DDE820 - 15)]], x, y);
            func_003404D0(D_01DDEA64, D_003D3F08[D_01DDEA78], x + 0xA8, y);
            break;
        case 1:
        case 3:
            i = w->id - 1;
            n = i * 3;
            if ((D_01DDEA64 * 9) - -n <= D_003D3EF8[D_01DDEA78]) {
                if (i == D_01DDEA68 / 3 && D_01DDEA7C == 0) {
                    func_00302E00(&b[45], x + 0x20, y, 0x280, 0x40);
                } else {
                    func_00302E50(&b[44], x + 0x20, y, 0x280, 0x40, 0xA0);
                }
                func_00340680(x, y, n);
                func_00340680(x + 0xB8, y, n + 1);
                func_00340680(x + 0x170, y, n + 2);
                func_00302E00(&b[10], x + 0x20, y, 0x280, 0x40);
                if (i == D_01DDEA68 / 3 && D_01DDEA7C == 0) {
                    func_00302BA0(&D_003D3C68, x + D_003D3EC8[D_01DDEA68 % 3], y, g);
                }
            }
            break;
        case 2:
            i = w->id - 1;
            n = i * 3;
            if ((D_01DDEA64 * 9) - -n <= D_003D3EF8[D_01DDEA78]) {
                if (i == D_01DDEA68 / 3 && D_01DDEA7C == 0) {
                    func_00302E00(&b[45], x - 0x280, y, 0x260, 0x40);
                } else {
                    func_00302E50(&b[44], x - 0x280, y, 0x260, 0x40, 0xA0);
                }
                func_00340680(x - 0x1F0, y, n);
                func_00340680(x - 0x138, y, n + 1);
                func_00340680(x - 0x80, y, n + 2);
                func_00302E00(&b[10], x - 0x280, y, 0x260, 0x40);
                if (i == D_01DDEA68 / 3 && D_01DDEA7C == 0) {
                    func_00302BA0(&D_003D3C68, x - D_003D3ED8[D_01DDEA68 % 3], y, g);
                }
            }
            break;
        case 4:
        case 5:
        case 6:
            break;
        case 7:
            func_00302AE0(&b[13], x, y);
            func_00302AE0(&b[14], x + 0x40, y);
            func_00302AE0(&b[15], x + 0x80, y);
            func_00302AE0(&b[16], x + 0xc0, y);
            func_00302AE0(&b[17], x + 0x100, y);
            break;
        case 8:
            if (D_01DDEA7C) {
                func_00302AE0(&b[7], x, y);
                func_00302B40(&b[8], x + 0x20, y, -0x57CD, 0x40, 0x20, 0xFF);
                func_00302AE0(&b[9], x + 0x60, y);
            } else {
                func_00302BA0(&b[4], x, y, 0xA0);
                func_00302B40(&b[5], x + 0x20, y, -0x57CD, 0x40, 0x20, 0xA0);
                func_00302BA0(&b[6], x + 0x60, y, 0xA0);
            }
            func_00302AE0(&b[3], x, y);
            break;
        }
    } else {
        switch (w->id) {
        case 0:
            func_00302AE0(&b[D_003D3E90[(s32)(D_01DDE820 - 15)]], x, y);
            func_003404D0(D_01DDEA64, D_003D3F08[D_01DDEA78], x + 0xA8, y);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            i = w->id - 1;
            n = i * 3;
            if ((D_01DDEA64 * 9 * 2) - -n <= D_003D3EF8[D_01DDEA78]) {
                if (i & 1) {
                    if (i == D_01DDEA68 / 3) {
                        func_00302E00(&b[45], x + 0x20, y, 0x100, 0x40);
                    } else {
                        func_00302E50(&b[44], x + 0x20, y, 0x100, 0x40, 0xA0);
                    }
                    func_00340680(x, y, n);
                    func_00340680(x + 0x58, y, n + 1);
                    func_00340680(x + 0xB0, y, n + 2);
                    func_00302E00(&b[10], x + 0x20, y, 0x100, 0x40);
                    if (i == D_01DDEA68 / 3 && D_01DDEA7C == 0) {
                        func_00302BA0(&D_003D38B4, x + D_003D3EA8[D_01DDEA68 % 3], y, g);
                    }
                } else {
                    if (i == D_01DDEA68 / 3) {
                        func_00302E00(&b[45], x, y, 0x100, 0x40);
                    } else {
                        func_00302E50(&b[44], x, y, 0x100, 0x40, 0xA0);
                    }
                    func_00340680(x + 0x38, y, n);
                    func_00340680(x + 0x90, y, n + 1);
                    func_00340680(x + 0xE8, y, n + 2);
                    func_00302E00(&b[10], x, y, 0x108, 0x40);
                    if (i == D_01DDEA68 / 3 && D_01DDEA7C == 0) {
                        func_00302BA0(&D_003D38B4, x + D_003D3EB8[D_01DDEA68 % 3], y, g);
                    }
                }
            }
            break;
        case 7:
            func_00302AE0(&b[13], x, y);
            func_00302AE0(&b[14], x + 0x40, y);
            func_00302AE0(&b[15], x + 0x80, y);
            func_00302AE0(&b[16], x + 0xc0, y);
            func_00302AE0(&b[17], x + 0x100, y);
            break;
        case 8:
            if (D_01DDEA7C) {
                func_00302AE0(&b[7], x, y);
                func_00302B40(&b[8], x + 0x20, y, -0x57CD, 0x40, 0x20, 0xFF);
                func_00302AE0(&b[9], x + 0x60, y);
            } else {
                func_00302BA0(&b[4], x, y, 0xA0);
                func_00302B40(&b[5], x + 0x20, y, -0x57CD, 0x40, 0x20, 0xA0);
                func_00302BA0(&b[6], x + 0x60, y, 0xA0);
            }
            func_00302AE0(&b[3], x, y);
            break;
        }
    }
}
