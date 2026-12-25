/* 0x14B000-0x14BFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_00415D00;
extern s32 D_00415D08;
extern s32 D_00415D48;
extern s8 *D_00392090[];
extern s8 D_003921F0[];
extern s8 D_003DCE00[];
extern s8 D_003DCE20[];
extern s8 D_003DCE50[];
extern s8 D_0044F2C0[];
extern s8 D_009BDC9D[];
extern s8 D_009BDEE5[];
extern u16 D_0035E110[];
extern u64 D_00415D50[];
extern u8 D_003DCE38[];
extern u8 D_00415D40;
extern u8 D_00415D41;
extern u8 D_00415D80[];
extern u8 D_009BDB53;
extern u8 D_009BDD9B;

extern s32 ADXF_Close(s32);
extern s32 func_0014AD20(u32, void *);
extern s32 func_0014ADF0(u16, s8 *);
extern s32 func_0014B090(u8, s32);
extern s32 func_0014B540(void);
extern s32 func_0014B550(u16, u8, u8);
extern s32 func_0014BA70(void);
extern u32 printf(s8 *, ...);
extern void func_0014ACB0(s32, void *);
extern void func_0014B010(void);
extern void func_0014B030(void);
extern void func_0014B510(s8);
extern void func_0014BD10(void);

/* 0x14B010 */
void func_0014B010(void) {
    D_00415D41 = 0xFF;
    D_00415D40 = 0xFF;
}

/* 0x14B030 */
void func_0014B030(void) {
    func_0014B090(*(u8 *)(D_009BDC9D + (D_009BDB53 << 5)), 0);
    func_0014B090(*(u8 *)(D_009BDEE5 + (D_009BDD9B << 5)), 1);
}

/* 0x14B510 */
void func_0014B510(s8 arg0) {
    func_0014ADF0(*(u16 *)(D_003921F0 + (arg0 * 2)), D_0044F2C0);
}

/* 0x14B540 */
s32 func_0014B540(void) {
    return 1;
}

/* 0x14B550 */
s32 func_0014B550(u16 a, u8 b, u8 c) {
    u64 w2835;
    u16 i;
    a = (a & 0x3F) & 0xFFFF;
    if (a >= 48) {
        printf(D_003DCE00, a);
        a = 0x30;
    }
    for (i = 0; i < 6; i++) {
        if (D_00415D80[i] == a) {
            D_00415D80[b] = a;
            D_00415D50[b] = D_00415D50[i];
            printf(D_003DCE50, a);
            return 1;
        }
    }

    if (!D_00415D08) {
        func_0014ACB0(D_0035E110[a], (void *)D_00415D48);
        printf(D_003DCE20, c, a, D_00392090[a]);
        return 0;
    }
    if (func_0014AD20(D_0035E110[a], (void *)D_00415D48) == 0) {
        return 0;
    }
    w2835 = D_00415D00 << 11;
    printf(D_003DCE38);
    D_00415D80[b] = a;
    D_00415D50[b] = (u32)D_00415D48;
    D_00415D48 += w2835;
    return 1;
}

/* 0x14BA70 */
s32 func_0014BA70(void) {
    return 1;
}

/* 0x14BD10 */
void func_0014BD10(void) {
    if (D_00415D08 != 0) {
        ADXF_Close(D_00415D08);
        D_00415D08 = 0;
    }
}
