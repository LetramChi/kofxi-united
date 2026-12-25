/* 0x309000-0x309FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01D21E28;
extern s32 D_01D31E50;
extern s32 D_01D31E58;
extern s8 D_01D321A0[];
extern s8 D_01D32DA0[];
extern s8 D_01D339A0[];
extern s8 D_01D33AA0[];
extern s8 D_01D33B20[];
extern s8 D_01D347A0[];
extern u32 D_01D31E68;

extern /* n points of four floats times a matrix, seen in perspective (Sony's VU0 sample, in assembler) */
       /* clang-format off */
asm void func_00309D70();
extern s32 func_00101150(s32, s32);
extern s32 func_001017F0(s8 *, s32);
extern s32 func_0010CEE0(s32);
extern s32 func_00307A90();
extern s32 func_00307B90();
extern s32 func_00307C60(s32 *);
extern s32 func_00307F20(s32 *);
extern s32 func_00307FC0(s32 *);
extern s32 func_003080A0(s32 *);
extern s32 func_003081C0(s32 *);
extern s32 func_00308270(s32 *);
extern s32 func_003083A0(s32 *);
extern s32 func_00308480(s32 *);
extern s32 func_00308520(s32 *);
extern s32 func_003086D0();
extern s32 func_003088A0();
extern s32 func_00308980();
extern s32 func_003089D0();
extern s32 func_00308A20();
extern s32 func_00308A80();
extern s32 func_00308AD0();
extern s32 func_00308B70();
extern s32 func_003090F0(s32 *);
extern s32 func_00309250();
extern s32 func_0030AD50(s8 *);
extern s32 func_0030AF70(s8 *);
extern void func_00309630(void);
extern void func_00309730(void);
extern void func_00309770(s8 *);

/* 0x309630 */
void func_00309630(void) {
    s32 sp1C;

    func_00307A90();
    func_00307B90();
    sp1C = D_01D31E50;
    func_00307C60(&sp1C);
    func_00307F20(&sp1C);
    func_00307FC0(&sp1C);
    func_003080A0(&sp1C);
    func_003081C0(&sp1C);
    func_00308270(&sp1C);
    func_003083A0(&sp1C);
    func_00308480(&sp1C);
    func_003090F0(&sp1C);
    func_00308520(&sp1C);
    func_003086D0();
    func_003088A0();
    func_00308980();
    func_003089D0();
    func_00308A20();
    func_00308A80();
    func_00308AD0();
    func_00309250();
    func_00308B70();
    func_0030AD50(D_01D347A0);
    func_0030AF70(D_01D347A0);
}

/* 0x309730 */
void func_00309730(void) {
    D_01D31E58 = 0;
}

/* 0x309770 */
void func_00309770(s8 *arg0) {
    s32 *temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s1;
    u32 temp_s2;

    temp_s2 = FIELD(arg0, u32, 0x60);
    if ((temp_s2 != -1U) && (temp_s2 >= 7U) && (temp_s2 != D_01D31E68)) {
        temp_s1 = temp_s2 * 4;
        temp_s0 = D_01D339A0 + temp_s1;
        if (*temp_s0 != 0) {
            func_0010CEE0(0);
            temp_s0_3 = temp_s2 * 0x60;
            func_001017F0(D_01D32DA0 + temp_s0_3, *temp_s0);
            func_00101150(0, 0);
            func_001017F0(D_01D321A0 + temp_s0_3, *(s32 *)(D_01D33AA0 + temp_s1));
        } else {
            func_0010CEE0(0);
            temp_s0_2 = temp_s2 * 0x60;
            func_001017F0(D_01D32DA0 + temp_s0_2, *(s32 *)(D_01D33B20 + temp_s1));
            func_00101150(0, 0);
            func_001017F0(D_01D321A0 + temp_s0_2, *(s32 *)(D_01D33AA0 + temp_s1));
        }
        D_01D31E68 = temp_s2;
        D_01D21E28 += 1;
    }
}

/* 0x309D70 */
/* n points of four floats times a matrix, seen in perspective (Sony's VU0 sample code, in assembler) */
/* clang-format off */
asm void func_00309D70(void) { .set noreorder
    lqc2 vf4, 0(a1)
    lqc2 vf5, 0x10(a1)
    lqc2 vf6, 0x20(a1)
    lqc2 vf7, 0x30(a1)
L309D80:
    lqc2 vf8, 0(a2)
    vmulax.xyzw ACC, vf4, vf8x
    vmadday.xyzw ACC, vf5, vf8y
    vmaddaz.xyzw ACC, vf6, vf8z
    vmaddw.xyzw vf9, vf7, vf8w
    vdiv Q, vf0w, vf9w
    vwaitq
    vmulq.xyz vf9, vf9, Q
    sqc2 vf9, 0(a0)
    addi a3, a3, -1
    addi a2, a2, 0x10
    bne zero, a3, L309D80
    addi a0, a0, 0x10
    jr ra
    nop
}
