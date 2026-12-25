/* 0x207000-0x207FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s16 pg;
    s16 u;
    s16 v;
    s16 w;
    s16 h;
    s16 z;
} T_204510;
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
    s32 v;
    s8 q[0xC];
    s32 x34;
    s32 x38;
    s32 p4;
    s32 z40;
    s8 r[0x10];
    s32 z54;
} S_207750;

extern S_207750 *D_01C09BF8;
extern T_204510 D_00399E84;
extern T_204510 D_00399E90;
extern T_204510 D_00399EA8;
extern T_204510 D_00399EC0;
extern T_204510 D_00399ED8;
extern T_204510 D_00399EF0;
extern T_204510 D_00399F14;
extern T_204510 D_00399F20;
extern u8 D_003998D0[];
extern u8 D_003998E0[];
extern u8 D_01DDE818;

extern s32 func_002076F0(s32);
extern void func_00204480(s32, s32, T_204510 *);
extern void func_00204B00(s32, s32, s32, T_204510 *);
extern void func_00204B10(s32, s32, u8);
extern void func_00207750(void);
extern void func_0020B9B0(s32, s32, s32, T_204510 *);

static inline s32 pos_x_207750(s32 x, s32 y) {
    return x * 64 + (y % 2 ? 0x50 : 0x30);
}

static inline s32 pos_y_207750(s32 y) {
    return y / 2 * 96 + (y % 2 ? 0x90 : 0x60);
}

/* 0x207750 */
void func_00207750(void) {
    s32 y;
    s32 c;
    T_204510 t;
    s32 mm;
    s32 n;
    s32 i;
    s32 g;
    s32 y0;
    s32 j;
    s32 x;
    s32 k;
    if ((D_01C09BF8->z54 == 0) && (D_01C09BF8->x34 < 0x40)) {
        D_01C09BF8->x34 += 4;
    } else if ((D_01C09BF8->z54 != 0) && (D_01C09BF8->x34 > 0)) {
        D_01C09BF8->x34 -= 4;
    }
    if ((D_01C09BF8->z54 == 0) && (D_01C09BF8->z40 < 0x80)) {
        D_01C09BF8->z40 += 8;
    } else if ((D_01C09BF8->z54 != 0) && (D_01C09BF8->z40 > 0)) {
        D_01C09BF8->z40 -= 8;
    }
    func_00204480(0, D_01C09BF8->x34 - 0x40, &D_00399EC0);
    if (D_01DDE818) {
        return;
    }
    if ((D_01C09BF8->z54 == 0) && (D_01C09BF8->x38 < 0x100)) {
        D_01C09BF8->x38 += 0x10;
    } else if ((D_01C09BF8->z54 != 0) && (D_01C09BF8->x38 > 0)) {
        D_01C09BF8->x38 -= 0x10;
    }
    D_00399ED8.w = D_01C09BF8->x38;
    func_00204480(0x250 - D_01C09BF8->x38, 0x30, &D_00399ED8);
    t.z = 0;
    t.pg = 1;
    t.h = 0x40;
    t.w = t.h;
    n = 1;
    for (j = 0; j < 4; j++) {
        y = (j % 2) ? (0x50) : (0x30);
        for (y0 = (j % 2) ? (0x90) : (0x60), i = 0; i < 8; i++) {
            k = n;
            if (n > 0x1F) {
                k = n - 0x1F;
                t.pg = 2;
            }
            t.u = (k % 4) * 64;
            t.v = (k / 4) * 64;
            func_0020B9B0(y + (i * 64), y0 + ((j / 2) * 96), D_01C09BF8->z40, &t);
            n++;
        }
    }
    g = 0;
    for (j = 4; j < 6; j++) {
        y = (j % 2) ? (0x50) : (0x30);
        y0 = (j % 2) ? (0x90) : (0x60);
        for (i = 0; i < 8; i++) {
            c = D_003998D0[g];
            n = D_003998E0[g];
            g++;
            if (func_002076F0(c) == 0) {
                if (c == 0xFE) {
                    continue;
                }
                t.pg = 2;
                t.u = 0x40;
                t.v = 0x100;
            } else {
                if (n > 0x1F) {
                    n -= 0x1F;
                    t.pg = 2;
                }
                t.u = (n % 4) * 64;
                t.v = (n / 4) * 64;
            }
            func_0020B9B0(y + (i * 64), y0 + ((j / 2) * 96), D_01C09BF8->z40, &t);
        }
    }
    if (D_01C09BF8->two == 0) {
        if (D_01C09BF8->y == 6) {
            func_00204480(0x1E0, 0x184, &D_00399EA8);
        } else {
            x = D_01C09BF8->x * 64;
            y = (D_01C09BF8->y / 2) * 96;
            x += (D_01C09BF8->y % 2) ? (0x50) : (0x30);
            y += (D_01C09BF8->y % 2) ? (0x90) : (0x60);
            func_0020B9B0(x, y, D_01C09BF8->z40, &D_00399EF0);
            func_00204B10(x + 0x20, y + 0x18, D_01C09BF8->z40);
            func_00204B00(0x1E0, 0x184, 0x40, &D_00399E90);
        }
    } else {
        if (D_01C09BF8->h20) {
            func_00204480(0x160, 0x184, &D_00399F14);
        } else {
            func_00204480(0x160, 0x184, &D_00399F20);
        }
        func_00204480(0x1E0, 0x184, &D_00399EA8);
    }
    func_00204480(0x1E0, 0x184, &D_00399E84);
}
