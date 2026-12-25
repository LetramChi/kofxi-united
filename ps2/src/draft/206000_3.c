/* 0x206000-0x206FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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
    u16 x;
    u16 y;
} POS_204890;

extern G_206530 *D_01C09BF8;
extern POS_204890 D_0039A1D4;
extern s32 D_00399820[];
extern s32 D_00399860[];
extern s8 D_00399EFC[];
extern s8 D_0039A064[];
extern u32 D_009BDA70;

extern void func_00204480(s32, s32, void *);
extern void func_00204F50(s32);
extern void func_00204FA0(s32);
extern void func_00206530(void);

/* 0x206530 */
void func_00206530(void) {
    s32 *t;
    s32 x, i;
    u8 a, b;
    if (D_01C09BF8->f0 == 0) {
        return;
    }
    func_00204480(((POS_204890 *)(s32)&D_0039A1D4)->x, ((POS_204890 *)(s32)&D_0039A1D4)->y, D_0039A064);
    func_00204F50(0);
    if (D_01C09BF8->f0 == 2) {
        func_00204FA0(D_01C09BF8->v);
    }
    if (D_01C09BF8->two) {
        a = D_01C09BF8->a66;
        b = D_01C09BF8->a67;
        x = 0x3E;
        t = D_00399860;
    } else {
        a = D_01C09BF8->a64;
        b = D_01C09BF8->a65;
        x = 0x150;
        t = D_00399820;
    }
    if (D_01C09BF8->all) {
        for (i = 0; i < 15; i++, x += 16) {
            func_00204480(x, t[b], D_00399EFC);
        }
    } else if (D_009BDA70 % 30 * 255 / 30 > 0x88) {
        func_00204480(x + a * 16, t[b], D_00399EFC);
    }
}
