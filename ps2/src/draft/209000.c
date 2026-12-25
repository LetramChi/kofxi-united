/* 0x209000-0x209FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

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
    s32 k20;
    s32 v;
    s8 q[0x34];
    s32 pg;
    s8 q2[4];
    u8 a64;
    u8 a65;
    s8 q3[2];
    u8 sel;
    s8 q4[3];
    u16 u6C;
    s8 r[0x4B6];
    u8 t[1];
} G_2094C0;

extern G_2094C0 *D_01C09BF8;
extern s16 D_009BF242[][512];
extern u16 D_01DFBE90;
extern u16 D_01DFBE92;
extern u16 pads[][6];
extern u8 D_009E9480;
extern u8 D_01C09C00[];
extern u8 D_01C09C10[];
extern u8 D_01C09C20[];

extern s32 func_0012A0F8(s8 *);
extern s32 func_00209CC0(s8 *, s8 *);
extern u8 func_00342AF0(s32, s32, u16);
extern u8 func_00342B80(s32, s32, u16);
extern void func_0014E3F0(s32, s32);
extern void func_00156350(s32, s32);
extern void func_001A47C0(s32);
extern void func_002041D0(s32);
extern void func_00205250(void);
extern void func_002054B0(void);
extern void func_00205510(void);
extern void func_00205650(void);
extern void func_00205800(s32, s32);
extern void func_00208CF0(void);
extern void func_002094C0(void);
extern void func_00209830(void);
extern void func_00209840(void);
extern void func_00209870(u8 *, u8 *);
extern void func_00209950(void);
extern void func_002099E0(void (*)(void), s32);
extern void func_00209A40(void);
extern void func_00209E60(void);
extern void func_00209E80();
extern void func_00209F00(void);
extern void func_00209F40(void);
extern void func_0020A330();
extern void func_0020A3C0(void);
extern void func_0020A400(void);
extern void func_0021EC38(s32, s32, s32, s32, s32);
extern void func_00225EF8(s32);
extern void task_set(void (*)(void));
extern void task_set_next(void (*)(void));

/* 0x2094C0 */
void func_002094C0(void) {
    u8 old;
    u16 k;
    D_01C09BF8->v = 0;
    D_01C09BF8->v = pads[D_009E9480][0] & 0x800;
    func_002054B0();
    old = D_01C09BF8->sel;
    D_01C09BF8->sel = func_00342AF0(3, old, pads[D_009E9480][3]);
    if (old == D_01C09BF8->sel && func_00342B80(3, 1, pads[D_009E9480][3]) != 1) {
        if (D_01C09BF8->v) {
            func_00205650();
        } else {
            func_00205510();
        }
    }
    k = pads[D_009E9480][1];
    if (k & 0x2000) {
        func_0014E3F0(0x126, 0);
        func_002041D0(1);
        task_set(func_00208CF0);
    } else if (k & 0x4000) {
        func_0014E3F0(0x13E, 0);
        D_009BF242[D_01C09BF8->pg][D_01C09BF8->a64 + D_01C09BF8->k20 * 256 +
                                   D_01C09BF8->t[D_01C09BF8->a65 + D_01C09BF8->pg * 16] * 16] = D_01C09BF8->u6C;
        func_00205250();
        func_002054B0();
        func_002041D0(1);
        task_set(func_00208CF0);
    }
    if (pads[D_009E9480][1] & 1) {
        func_00205800(D_01C09BF8->a65, D_01C09BF8->a64 + 1);
        func_0014E3F0(0x126, 0);
        func_00205250();
    }
}

/* 0x209830 */
void func_00209830(void) {
    func_0020A3C0();
}

/* 0x209840 */
void func_00209840(void) {
    func_0020A3C0();
    func_0020A400();
}

/* 0x209870 */
void func_00209870(u8 *a, u8 *b) {
    u8 *s = D_01C09C20;
    while (*s != '\n') {
        s++;
    }
    s++;
    while (*s != '\n') {
        s++;
    }
    s++;
    while (*s != '\n') {
        *a++ = *s++;
    }
    *a = 0;
    s++;
    while (*s != '\n') {
        *b++ = *s++;
    }
    *b = 0;
}

/* 0x209950 */
void func_00209950(void) {
    func_00225EF8(0);
    func_0021EC38(0, 0x24, 0, 0, 0);
    func_00209870(D_01C09C10, D_01C09C00);
    func_001A47C0(0);
    func_002099E0(func_00209830, 1);
    D_01DFBE90 = 4;
    task_set_next(func_00209A40);
}

/* 0x209CC0 */
s32 func_00209CC0(s8 *arg0, s8 *arg1) {
    s32 temp_v0;
    s32 var_a2;
    s8 *var_s1;
    s8 temp_a0;
    s8 var_v1;

    var_s1 = arg0;
    temp_v0 = func_0012A0F8(arg1);
    var_v1 = *var_s1;
    if (var_v1 != 0) {
    loop_2:
        if (var_v1 == *arg1) {
            var_a2 = 0;
            if (temp_v0 > 0) {
            loop_4:
                temp_a0 = *(s8 *)(var_s1 + var_a2);
                if ((temp_a0 == arg1[var_a2]) && (temp_a0 != 0)) {
                    var_a2 += 1;
                    if (var_a2 < temp_v0) {
                        goto loop_4;
                    }
                }
            }
            if (var_a2 == temp_v0) {
                return 1;
            }
            goto block_9;
        }
    block_9:
        var_s1 += 1;
        var_v1 = *var_s1;
        if (var_v1 == 0) {
            goto block_10;
        }
        goto loop_2;
    }
block_10:
    return var_v1 != 0;
}

/* 0x209E60 */
void func_00209E60(void) {
    func_00156350((s32)func_0020A330, (s32)func_00209E80);
}

/* 0x209F00 */
void func_00209F00(void) {
    (*(volatile u16 *)(s32)&D_01DFBE92)--;
    if (*(volatile u16 *)(s32)&D_01DFBE92 == 0) {
        task_set_next(func_00209F40);
    }
}
