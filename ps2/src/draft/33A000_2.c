/* 0x33A000-0x33AFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x64];
    s32 a;
    s32 b;
    s32 c[3];
    s32 d[3];
    s32 e[3];
    s32 f[6];
    s32 g[6];
    s32 h[16];
    s32 i[16];
    s32 j[3];
    s8 q[0xFC];
} T_33A5F0;

extern T_33A5F0 teams[];
extern s32 D_009BDB88;
extern s32 D_009BDB8C;
extern s32 D_009BDDD0;
extern s32 D_009BDDD4;
extern s32 D_01DDE8D0;
extern s32 D_01DDE8D8;
extern s8 D_009E95C8;
extern u8 D_009CB240;
extern u8 D_009CB241;
extern u8 D_009CB242;
extern u8 D_009CB243;
extern u8 D_009CB244;
extern u8 D_009CB245;
extern u8 D_009CB246;
extern u8 D_009CB247;
extern u8 D_009CB248;
extern u8 D_009CB249;
extern u8 D_009CB24A;
extern u8 D_009E8AE0;
extern u8 D_009E8AE1;
extern u8 D_009E8AE2;
extern u8 D_009E8AE3;
extern u8 D_009E8AE4;
extern u8 D_009E8AE5;
extern u8 D_009E8AE6;
extern u8 D_009E8AE7;
extern u8 D_009E8AE8;
extern u8 D_009E8AE9;
extern u8 D_009E8AEA;
extern u8 D_009E9740;
extern u8 D_01DDE86F;
extern u8 D_01DDE871;

extern s32 func_0014B030();
extern s32 func_0015C2F0();
extern s32 func_0033A390(void);
extern s32 func_0033A750(void);
extern s32 func_0033ADB0();
extern s32 func_0033BA10();
extern s32 task_set(s8 *);
extern void func_00171AD0(s32);
extern void func_0030DA70();
extern void func_0033A5F0(void);
extern void func_0033A6F0(void);
extern void func_0033A8D0(void);

/* 0x33A390 */
s32 func_0033A390(void) {
    if (D_009E9740 != 0) {
        return 1;
    }
    if (D_009E8AE0 != D_009CB240) {
        return 1;
    }
    if (D_009E8AE1 != D_009CB241) {
        return 1;
    }
    if (D_009E8AE2 != D_009CB242) {
        return 1;
    }
    if (D_009E8AE3 != D_009CB243) {
        return 1;
    }
    if (D_009E8AE4 != D_009CB244) {
        return 1;
    }
    if (D_009E8AE5 != D_009CB245) {
        return 1;
    }
    if (D_009E8AE6 != D_009CB246) {
        return 1;
    }
    if (D_009E8AE7 != D_009CB247) {
        return 1;
    }
    if (D_009E8AE8 != D_009CB248) {
        return 1;
    }
    if (D_009E8AE9 != D_009CB249) {
        return 1;
    }
    return D_009E8AEA != D_009CB24A;
}

/* 0x33A5F0 */
void func_0033A5F0(void) {
    s32 i, n;
    for (i = 0; i < 4; i++) {
        func_00171AD0(i);
        teams[i].a = 0;
        teams[i].b = 0;
        for (n = 0; n < 3; n++) {
            teams[i].c[n] = 0;
            teams[i].d[n] = 0;
            teams[i].j[n] = 0;
        }
        for (n = 0; n < 6; n++) {
            teams[i].f[n] = 0;
            teams[i].g[n] = 0;
        }
        for (n = 0; n < 16; n++) {
            teams[i].h[n] = 0;
            teams[i].i[n] = 0;
        }
    }
}

/* 0x33A6F0 */
void func_0033A6F0(void) {
    func_0033ADB0();
    func_0015C2F0();
    task_set((s8 *)func_0030DA70);
    D_009E95C8 = 1;
    D_01DDE8D8 = 0;
    D_01DDE8D0 = 0;
    func_0014B030();
    func_0033BA10();
}

/* 0x33A750 */
s32 func_0033A750(void) {
    if (D_01DDE86F != D_009CB247) {
        return 1;
    }
    return D_01DDE871 != D_009CB249;
}

/* 0x33A8D0 */
void func_0033A8D0(void) {
    switch (D_009CB246) {
    case 1:
        D_009BDB8C = 0xE0;
        D_009BDDD4 = 0xE0;
        return;
    case 2:
    case 3:
        D_009BDB88 = 0x230;
        D_009BDDD0 = 0x230;
        D_009BDB8C = 0xE0;
        D_009BDDD4 = 0xE0;
        return;
    }
}
