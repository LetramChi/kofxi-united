/* 0x208000-0x208FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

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
    s8 q[0x10];
    s32 z38;
    s32 p4;
    s32 z40;
    s8 r[0x18];
    s32 z5C;
    u8 a60;
    u8 a61;
    u8 a62;
    u8 a63;
    u8 a64;
    s8 s[0x48B];
    u8 f0;
    u8 f1;
    u8 g[6];
    u8 f8;
} S_208770;
typedef struct {
    u16 k[6];
} K_1A21D0;

extern K_1A21D0 pads[];
extern S_208770 *D_01C09BF8;
extern s32 D_01DDE808;
extern u8 D_003998A0[];
extern u8 D_009E9480;

extern s32 func_00205860(s32, s32);
extern s32 func_00342AF0(s32, s32, u16);
extern s32 func_00342B80(s32, s32, u16);
extern void func_0014E3F0(s32, s32);
extern void func_00203EA0(s32);
extern void func_002041A0(void);
extern void func_002041D0(s32);
extern void func_00205210(void);
extern void func_002057C0(void);
extern void func_002062F0(s32);
extern void func_00208290(void);
extern void func_00208770(void);
extern void func_00208CF0(void);
extern void func_002097A0(void);
extern void task_set(void (*)(void));

/* 0x208770 */
void func_00208770(void) {
    s32 h;
    u16 k;
    if ((*(pads + D_009E9480)).k[1] & 0x4000) {
        if (D_01C09BF8->a61) {
            func_0014E3F0(0x13E, 0);
            D_01C09BF8->a61 = 0;
        } else {
            D_01C09BF8->a61 = 1;
            D_01C09BF8->a62 = 4;
            func_0014E3F0(0x13E, 0);
        }
    }
    if (D_01C09BF8->a61 == 0) {
        D_01C09BF8->a62 = func_00342AF0(5, D_01C09BF8->a62, pads[D_009E9480].k[1]);
    }
    switch (D_01C09BF8->a62) {
    case 0:
        h = D_01C09BF8->cur;
        D_01C09BF8->cur = func_00342B80(0x30, h, D_009E9480[pads].k[3]);
        D_01C09BF8->cur = func_00205860(h, D_01C09BF8->cur);
        D_01C09BF8->f1 = 0;
        D_01C09BF8->f8 = 0;
        if (h != D_01C09BF8->cur) {
            D_01C09BF8->a64 = 0;
            func_002041A0();
            func_002062F0(D_01C09BF8->z5C);
            func_00203EA0(D_003998A0[D_01C09BF8->cur]);
        }
        break;
    case 2:
    case 1:
        D_01C09BF8->f1 = 1;
        D_01C09BF8->f8 = 10;
        h = D_01C09BF8->h20;
        D_01C09BF8->h20 = D_01C09BF8->a62 == 2;
        if (h != D_01C09BF8->h20) {
            func_00205210();
        }
        k = D_009E9480[pads].k[1];
        if (k & 0x2000) {
            D_01C09BF8->f0 = 1;
            D_01DDE808 = 0;
            func_0014E3F0(0x126, 0);
            task_set(func_00208CF0);
            func_002041D0(1);
        } else if (k & 1) {
            func_0014E3F0(0x126, 0);
            func_002057C0();
            func_00205210();
        }
        break;
    case 3:
        D_01C09BF8->f8 = 0;
        if ((*(pads + D_009E9480)).k[1] & 0x2000) {
            func_0014E3F0(0x126, 0);
            D_01C09BF8->z40 = 0;
            func_002062F0(D_01C09BF8->z5C);
            task_set(func_00208290);
        }
        break;
    case 4:
        D_01C09BF8->f8 = 0;
        if (D_01C09BF8->a61) {
            D_01C09BF8->a63 = func_00342B80(2, D_01C09BF8->a63, D_009E9480[pads].k[3]);
        }
        if (pads[D_009E9480].k[1] & 0x2000) {
            if (D_01C09BF8->a61) {
                if (D_01C09BF8->a63) {
                    func_0014E3F0(0x126, 0);
                    func_002062F0(D_01C09BF8->z5C);
                    task_set(func_002097A0);
                } else {
                    func_0014E3F0(0x13E, 0);
                    D_01C09BF8->a61 = 0;
                }
            } else {
                func_0014E3F0(0x126, 0);
                D_01C09BF8->a61 = 1;
            }
        }
        break;
    }
}
