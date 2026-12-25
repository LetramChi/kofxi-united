/* 0x340000-0x340FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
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

extern R_334C10 D_003D3830[];
extern s32 D_01DDE7E8;
extern s32 D_01DDEA60;
extern s32 D_01DDEA64;
extern s32 D_01DDEA68;
extern s32 D_01DDEA6C;
extern s32 D_01DDEA74;
extern s32 D_01DDEA78;
extern s32 D_01DDEA7C;
extern s8 *D_01DDEA40;
extern s8 *D_01DDEA48;
extern s8 *D_01DDEA50;
extern s8 *D_01DDEA58;
extern s8 D_00404F08[];
extern s8 D_0105E880[];
extern s8 D_01DDE910[];
extern s8 D_01DDE970[];
extern u32 D_003D3EE8[];
extern u32 D_003D3EF8[];
extern u8 D_003D3E98[];
extern u8 D_003D3EA0[];
extern u8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 D_01DDE820;

extern K_331CA0 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern s32 func_001A3420(s32, s32, s32);
extern s32 func_00341640(s32);
extern s8 func_00336520(s8, s8);
extern s8 func_003367C0(s8, s8);
extern u8 func_00340470(u8, u8, u8);
extern void func_001014C8(void *, s16, s32, s32, s32, s32, s32, s32);
extern void func_0014E3F0(s32, s32);
extern void func_00153870(void);
extern void func_00155CA0(K_331CA0 *);
extern void func_00302AE0(R_334C10 *, s32, s32);
extern void func_0032FDC0(void);
extern void func_003404D0(u8, u8, s32, u32);
extern void func_00340870(K_331CA0 *);
extern void func_00340FB0(void);
extern void func_00341170(void);
extern void func_00341190(void);
extern void func_003424C0(void);

/* 0x340470 */
u8 func_00340470(u8 a, u8 b, u8 c) {
    if (b > a) {
        b = c - c * (b - (a + 1)) / (a + 1);
    } else {
        b = b * c / a;
    }
    return b;
}

/* 0x3404D0 */
void func_003404D0(u8 a, u8 n, s32 x, u32 y) {
    s32 i;
    if (D_01DDEA78 == 2) {
        for (i = 0, y = y; i < n; i++) {
            if (i == a) {
                func_00302AE0(&D_003D3830[D_003D3E98[i]], (x + (i * 32)) - 32, y);
            } else {
                func_00302AE0(&D_003D3830[D_003D3EA0[i]], (x + (i * 32)) - 32, y);
            }
        }
    }

    else {
        for (i = 0, y = y; i < n; i++) {
            if (i == a) {
                func_00302AE0(&D_003D3830[D_003D3E98[i]], x + (i * 32), y);
            } else {
                func_00302AE0(&D_003D3830[D_003D3EA0[i]], x + (i * 32), y);
            }
        }
    }
}

/* 0x340870 */
void func_00340870(K_331CA0 *t) {
    s32 k = (u16)func_001A3420(2, 2, 0);
    s32 c, r, x, y;
    s32 n;
    if (k & 0x200) {
        func_0014E3F0(0x126, 0);
        D_01DDEA6C = 1;
        D_01DDE818 = 3;
        D_01DDE810 = 0;
        func_00155CA0(t);
        return;
    } else if (k & 0x100) {
        func_0014E3F0(0x126, 0);
        D_01DDEA6C = -1;
        D_01DDE818 = 3;
        D_01DDE810 = 0;
        func_00155CA0(t);
        return;
    } else if (k & 0x2000) {
        if (D_01DDEA7C) {
            func_0014E3F0(0x126, 0);
            D_01DDE818 = 10;
            D_01DDE810 = 0;
            func_00155CA0(t);
            return;
        }
        switch (D_01DDE820) {
        case 15:
        case 16:
            if (func_00341640(D_01DDEA68)) {
                func_0014E3F0(0x126, 0);
                D_01DDE7E8 = 0;
                D_01DDE818 = 9;
                D_01DDE810 = 0;
                func_00155CA0(t);
                func_00155B50(func_0032FDC0, D_00404F08, 0, 0, 0);
                return;
            }
            break;
        case 17:
            if (D_01DDEA68 + D_01DDEA64 * 9 < 16) {
                if (func_00341640(D_01DDEA68)) {
                    func_0014E3F0(0x126, 0);
                    func_003424C0();
                    func_00153870();
                }
            } else if (func_00341640(D_01DDEA68)) {
                func_0014E3F0(0x126, 0);
                D_01DDE7E8 = 0;
                D_01DDE818 = 9;
                D_01DDE810 = 0;
                func_00155CA0(t);
                func_00155B50(func_0032FDC0, D_00404F08, 0, 0, 0);
                return;
            }
            break;
        }
    } else if (k & 0x4000) {
        func_0014E3F0(0x13E, 0);
        D_01DDE818 = 10;
        D_01DDE810 = 0;
        func_00155CA0(t);
        return;
    }
    n = D_003D3EE8[D_01DDEA78];
    if (!((D_01DDEA64 + 1) * n < D_003D3EF8[D_01DDEA78])) {
        n = D_003D3EF8[D_01DDEA78] % (u32)n;
    }
    if (D_01DDEA78 == 2) {
        if (n == 0) {
            c = 3;
            r = 3;
        } else {
            c = n % 3;
            r = n / 3;
        }
        x = D_01DDEA68 % 3;
        y = D_01DDEA68 / 3;
        if (y >= r) {
            x = func_003367C0(x, c);
        } else {
            x = func_003367C0(x, 3);
        }
        if (x >= c) {
            y = func_00336520(y, r + 1);
            D_01DDEA7C = y == r;
        } else {
            if (r > 0) {
                y = func_00336520(y, 4);
            }
            D_01DDEA7C = y == 3;
        }
        D_01DDEA68 = y * 3 + x;
    } else {
        if (n == 0) {
            c = 6;
            r = 3;
        } else {
            c = n % 6;
            r = n / 6;
        }
        x = D_01DDEA68 % 6;
        y = D_01DDEA68 / 6;
        if (y >= r) {
            x = func_003367C0(x, c);
        } else {
            x = func_003367C0(x, 6);
        }
        if (x >= c) {
            y = func_00336520(y, r + 1);
            D_01DDEA7C = y == r;
        } else if (r > 0) {
            y = func_00336520(y, 4);
            D_01DDEA7C = y == 3;
        } else {
            y = func_00336520(y, 2);
            D_01DDEA7C = y == 1;
        }
        D_01DDEA68 = y * 6 + x;
    }
}

/* 0x340FB0 */
void func_00340FB0(void) {
    D_01DDEA60 = 1;
    D_01DDEA64 = 0;
    D_01DDEA68 = 0;
    D_01DDEA74 = 1;
    D_01DDEA58 = D_0105E880;
    D_01DDEA50 = D_01DDEA58 + 0x500000;
    D_01DDEA48 = D_01DDEA50 + 0x100000;
    D_01DDEA40 = D_01DDEA48;
    func_00341170();
    func_00341190();
    func_001014C8(D_01DDE970, 0x3480, 4, 0x13, 0, 0, 0x70, 0x50);
    func_001014C8(D_01DDE910, 0x3E80, 1, 0, 0, 0, 16, 16);
}
