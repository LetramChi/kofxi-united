/* 0x174000-0x174FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    u8 b8;
    u8 b9;
    u8 b10;
    u8 b11;
    u8 b12;
    u8 b13;
    u8 b14;
    u8 b15;
    u8 b16;
} SET_174750;
typedef struct {
    s16 x;
    s16 y;
    u16 w4;
    u8 b6;
    u8 b7;
} SLOT_174750;
typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    u8 b8;
    u16 wA;
    u16 wC;
    u8 bE;
    u8 bF;
    SLOT_174750 q[4];
} CRE_174750;

extern CRE_174750 D_009B9E10;
extern SET_174750 D_009B9E40;
extern s32 D_009E9478;
extern u16 D_009BDAB0;
extern u8 D_009B9E58;
extern u8 D_009BDA58[];
extern u8 D_009BDAA0;
extern u8 D_009BDAC8;
extern u8 D_009BDAD0;
extern u8 D_009BDAD8;
extern u8 D_009E9780;

extern s32 func_0019F6C0(void);
extern u8 func_0019F710(void);
extern void func_0014E130(void);
extern void func_001502A0(s32);
extern void func_00174750(void);
extern void func_00174C70(SET_174750 *, CRE_174750 *);
extern void func_001755E0(SET_174750 *, CRE_174750 *);
extern void func_00175E70(void);
extern void func_0017C2B0(void);
extern void func_0019F6F0(SET_174750 *);
extern void func_0019F700(CRE_174750 *);

/* 0x174750 */
void func_00174750(void) {
    SET_174750 set;
    CRE_174750 cr;
    u8 i;
    u8 n;
    s32 k = 0;
    if (((((((D_009E9780 != 1) && (D_009E9780 != 3)) && (D_009E9780 != 5)) && (D_009E9780 != 8)) &&
          (D_009E9780 != 7)) &&
         (D_009E9780 != 10)) &&
        (!D_009E9478)) {
        if (D_009E9780 == 6) {
            k = 1;
        }
        if (!k) {
            func_0019F6F0(&set);
            func_0019F700(&cr);
            D_009BDAD0 = 0;
            D_009B9E58 = func_0019F710();
            if (D_009B9E58 == 1) {
                func_0014E130();
            } else if (D_009B9E58 == 2) {
                func_0014E130();
            }
            if ((D_009B9E58 == 1) || (D_009B9E58 == 2)) {
                if (set.b1 == 0) {
                    D_009BDAD0 |= 3;
                } else {
                    for (i = 0; i < D_009BDAA0; i++) {
                        if (cr.q[i].w4 != D_009B9E10.q[i].w4) {
                            D_009BDAD0 |= 1 << i;
                        }
                    }
                }
            }
            if ((D_009BDAD8 & 3) && D_009BDAD0) {
                if ((D_009BDAB0 & 0xFF00) != 0x300) {
                    D_009BDAC8 = D_009BDAD0;
                } else {
                    D_009BDAC8 = 0;
                }
            }
            D_009B9E40 = set;
            D_009B9E10 = cr;
        }
        if (func_0019F6C0() == 0) {
            n = 0;
            for (i = 0; i < D_009BDAA0; i++) {
                if (D_009BDA58[i] & 3) {
                    n++;
                }
            }
            for (i = 0; i < D_009BDAA0; i++) {
                if (D_009BDA58[i] & 4) {
                    func_001502A0(3);
                    D_009BDA58[i] &= ~4;
                }
                if (D_009BDA58[i] & 8) {
                    func_001502A0(4);
                    D_009BDA58[i] &= ~8;
                }
            }
            if (n) {
                func_0017C2B0();
            } else if (!k) {
                func_00174C70(&set, &cr);
            }
            func_001755E0(&set, &cr);
        } else {
            func_00175E70();
        }
    }
}
