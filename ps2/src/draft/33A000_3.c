/* 0x33A000-0x33AFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
    s32 e;
} Q_33A790;
typedef struct {
    s8 a[0xDC];
    s32 f;
} O_33A790;
typedef struct {
    s8 a[16];
    O_33A790 *o;
} K_33A790;
typedef struct {
    s8 a[10];
    u8 c;
    s8 b[0x6D];
    K_33A790 *k[3];
    s8 r[0x1C4];
} T_33A790;

extern Q_33A790 D_009CB240;
extern T_33A790 teams[];
extern s16 D_00415C60;
extern s8 D_003D2DB0[];
extern s8 D_0092F340;
extern u8 D_00415C50;
extern u8 D_00415C58;
extern u8 D_009CB249;
extern u8 D_009CB271;
extern u8 D_009E95C8;
extern u8 D_009E9748;
extern u8 D_01DDE871;

extern void func_0014B510(s8);
extern void func_001543F0(s8);
extern void func_00155A10(void);
extern void func_0033A790(void);
extern void func_0033AD30(void);

/* 0x33A790 */
void func_0033A790(void) {
    s32 i, j;
    O_33A790 *o;
    D_00415C58 = D_009CB271;
    D_00415C50 = 4;
    D_00415C60 = 3;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (teams[i].k[j]) {
                o = teams[i].k[j]->o;
                o->f &= ~0x300;
                if (D_009CB240.a == 2) {
                    o->f |= 0x200;
                    teams[i].c = 2;
                } else if (D_009CB240.a == 1) {
                    o->f |= 0x100;
                    teams[i].c = 1;
                } else if (i == D_009E9748) {
                    o->f |= 0x100;
                    teams[i].c = 1;
                } else if (D_009CB240.c == 7) {
                    o->f |= 0x100;
                    teams[i].c = 1;
                } else {
                    o->f |= 0x200;
                    teams[i].c = 2;
                }
            }
        }
    }
}

/* 0x33AD30 */
void func_0033AD30(void) {
    if ((D_01DDE871 != D_009CB249) && (D_009CB249 != 0x11) && (D_009E95C8 == 0)) {
        func_00155A10();
        func_001543F0(*(u8 *)(D_003D2DB0 + D_009CB249));
        func_0014B510(D_0092F340);
    }
}
