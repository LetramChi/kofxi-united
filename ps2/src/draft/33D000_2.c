/* 0x33D000-0x33DFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 b;
    u16 n;
    u16 k[600];
} W_33D9B0;
typedef struct {
    u8 a;
    u8 chr;
    u8 b[30];
} M_14CCB0;
typedef struct {
    s8 q[0x14C];
    M_14CCB0 m[7];
    s8 r[0x1C];
} T_33DF10;

extern T_33DF10 teams[];
extern W_33D9B0 D_009E8B10[];
extern s32 D_01DDE8B0;
extern s32 D_01DDE8C0;
extern s32 D_01DDE8C8;
extern u16 D_003D33B8[];
extern u16 D_003D33D0[];
extern u16 D_01DDE8A0;
extern u8 D_009E9730;
extern u8 D_01DDE818;
extern u8 D_01DDE888;
extern u8 D_01DDE890[];

extern s32 func_001A3420(s32, s32, s32);
extern s32 func_00336A10(s32, s8);
extern s8 func_003365E0(s8, s32, s8);
extern s8 func_003366D0(s8, s32, s8);
extern void func_001271D0(void *, void *, s32);
extern void func_0014E3F0(s32, s32);
extern void func_00311270(M_14CCB0 *, s32);
extern void func_0033D9B0(void);
extern void func_0033DF10(u8, u8);

/* 0x33D9B0 */
void func_0033D9B0(void) {
    W_33D9B0 *w = &D_009E8B10[D_009E9730];
    u16 i, e, n;
    e = func_001A3420(D_009E9730, 2, 0);
    D_01DDE8C0 = func_003366D0(D_01DDE8C0, 6, D_009E9730 + 1);
    if (e & 0x50) {
        func_0014E3F0(0x125, 0);
        if (D_01DDE8C0 == 0) {
            D_01DDE890[D_01DDE8C0] = func_003365E0(D_01DDE890[D_01DDE8C0], 9, D_009E9730 + 1);
        } else {
            D_01DDE890[D_01DDE8C0] = func_003365E0(D_01DDE890[D_01DDE8C0], 7, D_009E9730 + 1);
        }
    } else if (func_00336A10(0xA000, D_009E9730 + 1)) {
        func_0014E3F0(0x126, 0);
        D_01DDE888 = 0;
        D_01DDE818 = 3;
        D_01DDE8A0 = D_003D33D0[D_01DDE890[0]];
        for (i = 1; i < 7; i++) {
            if (D_01DDE890[i]) {
                D_01DDE8A0 |= D_003D33B8[D_01DDE890[i]];
            }
        }
        if (D_01DDE8B0 == 0) {
            if (w->n < 599) {
                w->n++;
            }
            n = w->n - D_01DDE8C8;
            if (n) {
                func_001271D0(&D_009E8B10[D_009E9730].k[D_01DDE8C8 + 1], &D_009E8B10[D_009E9730].k[D_01DDE8C8], n * 2);
            }
            w->k[D_01DDE8C8] = D_01DDE8A0;
            if (D_01DDE8C8 < 599) {
                D_01DDE8C8++;
                if (D_01DDE8C8 < 599 && D_01DDE8C8 == w->n) {
                    w->k[D_01DDE8C8] = 0;
                }
            }
        } else {
            w->k[D_01DDE8C8] = D_01DDE8A0;
            if (w->n < 599 && D_01DDE8C8 == w->n) {
                w->n++;
                w->k[w->n] = 0;
            }
        }
        return;
    } else if (func_00336A10(0x4000, D_009E9730 + 1)) {
        func_0014E3F0(0x13E, 0);
        D_01DDE888 = 0;
        D_01DDE818 = 3;
        return;
    }
    D_01DDE8A0 = D_003D33D0[D_01DDE890[0]];
    for (i = 1; i < 7; i++) {
        if (D_01DDE890[i]) {
            D_01DDE8A0 |= D_003D33B8[D_01DDE890[i]];
        }
    }
}

/* 0x33DF10 */
void func_0033DF10(u8 side, u8 i) {
    T_33DF10 *me = side & 1 ? &teams[1] : &teams[0];
    T_33DF10 *he = side & 1 ? &teams[0] : &teams[1];
    u8 at = side & 1 ? 3 : 0;
    if (he->m[0].chr != me->m[i].chr && he->m[1].chr != me->m[i].chr && he->m[2].chr != me->m[i].chr) {
        func_00311270(&me->m[i], at + i);
    }
}
