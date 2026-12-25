/* 0x208000-0x208FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 p;
    s32 st;
    s32 all;
    s32 p2;
    s32 x;
    s32 y;
    s32 two;
    s32 p3;
    s32 v;
    s8 q[0x10];
    s32 z38;
    s32 p4;
    s32 z40;
    s8 r[0x1D];
    u8 a61;
    u8 a62;
    u8 a63;
    u8 a64;
    u8 a65;
    u8 a66;
    u8 a67;
    s8 s[0x488];
    u8 f0;
} G_206530;
typedef struct {
    u16 k[6];
} K_1A21D0;

extern G_206530 *D_01C09BF8;
extern K_1A21D0 pads[];
extern u8 D_009E9480;

extern s32 func_00205960(s32, s32, s32);
extern s32 func_00208220(void);
extern s32 func_00342AF0(s32, s32, u16);
extern s32 func_00342B80(s32, s32, u16);
extern void *memset(void *, s32, u32);
extern void func_0014E3F0(s32, s32);
extern void func_002083A0(void);
extern void func_00208660(void);
extern void func_002097A0(void);
extern void task_set(void (*)(void));

/* 0x2083A0 */
void func_002083A0(void) {
    s32 x, y, r;
    u16 k = pads[D_009E9480].k[1];
    if (k & 0x2000) {
        if (D_01C09BF8->a == 0xFF) {
            func_0014E3F0(0x126, 0);
            task_set(func_002097A0);
        } else {
            D_01C09BF8->z38 = 0;
            D_01C09BF8->z40 = 0;
            func_0014E3F0(0x126, 0);
            memset(&D_01C09BF8->x, 0, 20);
            task_set(func_00208660);
            return;
        }
    } else if (k & 0x4000) {
        if (D_01C09BF8->two == 0) {
            func_0014E3F0(0x13E, 0);
            task_set(func_002097A0);
        }
    }
    x = D_01C09BF8->x;
    y = D_01C09BF8->y;
    if (D_01C09BF8->a != 0xFF) {
        D_01C09BF8->x = func_00342B80(8, x, pads[D_009E9480].k[3]);
    }
    D_01C09BF8->y = func_00342AF0(7, D_01C09BF8->y, pads[D_009E9480].k[3]);
    r = func_00208220();
    if (D_01C09BF8->y == 4 || D_01C09BF8->y == 5) {
        if (D_01C09BF8->a == 0xFF) {
            y = 5;
            D_01C09BF8->x = 6;
            D_01C09BF8->y = 5;
        }
        r = func_00205960(x + y * 8, D_01C09BF8->x + D_01C09BF8->y * 8, r);
        if (r == 0xFF) {
            D_01C09BF8->x = 7;
            D_01C09BF8->y = 6;
        } else {
            D_01C09BF8->x = r % 8;
            D_01C09BF8->y = r / 8;
        }
    }
    if (D_01C09BF8->y == 6) {
        D_01C09BF8->a = 0xFF;
        D_01C09BF8->x = 7;
    } else {
        D_01C09BF8->a = D_01C09BF8->x + D_01C09BF8->y * 8;
    }
}
