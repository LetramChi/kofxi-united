/* 0x18F000-0x18FFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_009BB840;
extern s32 D_009BB848;
extern s32 D_009BB850;
extern s32 D_009BBBF0;
extern s32 D_009BBBF8;
extern s32 D_009BBC00;
extern s32 D_009BCEE0[];
extern s32 D_009BCEF8;
extern s32 D_009BCF04;
extern s32 D_009BCF10;
extern s32 D_009BCF1C;
extern s8 D_00364290[];
extern s8 D_003642A0[];
extern s8 D_003642B0[];
extern u8 D_009BCED0;

extern s32 func_0018F5F0(void);
extern s32 func_0018F790(void);
extern s32 func_003036A0(void);
extern s32 func_0032C8B0(s32, s32);
extern void func_0018F3E0(void);
extern void func_0018F460(void);
extern void func_00197FF0(void);
extern void func_003036D0(void *);
extern void func_003221B0(s32, s32, void *, void *, void *, s32, s32);

/* 0x18F3E0 */
void func_0018F3E0(void) {
    D_009BBC00 = 0;
    D_009BB840 = 0;
    D_009BB850 = 0;
    D_009BB848 = 0;
    D_009BBBF8 = 0;
    D_009BBBF0 = 0;
}

/* 0x18F5F0 */
s32 func_0018F5F0(void) {
    s32 i;
    switch (D_009BCED0) {
    case 0:
        for (i = 0; i < 4; i++) {
            D_009BCEE0[i] = func_0032C8B0(5, i + 1);
        }
        D_009BCED0 = 0x20;
        break;
    case 0x20:
        D_009BCEF8 = D_009BCEE0[0];
        D_009BCF04 = D_009BCEE0[1];
        D_009BCF10 = D_009BCEE0[2];
        D_009BCF1C = D_009BCEE0[3];
        D_009BCED0 = 0x21;
    case 0x21:
        func_003036D0(D_00364290);
        D_009BCED0 = 0x22;
        break;
    case 0x22:
        if (func_003036A0()) {
            func_0018F460();
            func_00197FF0();
            D_009BCED0 = 0x30;
        }
        break;
    case 0x30:
        func_003221B0(func_0032C8B0(5, 0), 0, D_00364290, D_003642A0, D_003642B0, 2, 0);
        func_0018F460();
        D_009BCED0 = 0x40;
        break;
    case 0x40:
        return 1;
    }
    return 0;
}

/* 0x18F790 */
s32 func_0018F790(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        D_009BCEE0[i] = func_0032C8B0(5, i + 1);
    }
    D_009BCEF8 = D_009BCEE0[0];
    D_009BCF04 = D_009BCEE0[1];
    D_009BCF10 = D_009BCEE0[2];
    D_009BCF1C = D_009BCEE0[3];
    func_003036D0(D_00364290);
    func_0018F460();
    func_003221B0(func_0032C8B0(5, 0), 0, D_00364290, D_003642A0, D_003642B0, 2, 0);
    func_0018F460();
    return 1;
}
