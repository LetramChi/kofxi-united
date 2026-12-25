/* 0x14B000-0x14BFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_003923D0[];
extern s32 D_00415D08;
extern s32 D_00415D38;
extern s8 *D_00392090[];
extern s8 *D_00392150[];
extern s8 *D_00392220[];
extern s8 D_003DCE00[];
extern s8 D_003DCE20[];
extern s8 D_003DCE38[];
extern s8 D_003DCEB0[];
extern s8 D_003DCED0[];
extern s8 D_0044F2C0[];
extern s8 D_00886CC0[];
extern u16 D_0035E180[];
extern u16 D_0035E1F0[];
extern u16 D_0035E200[];
extern u16 D_003921F0[];
extern u8 D_0035E078;
extern u8 D_00415D20;
extern u8 D_00415D40[];
extern u8 D_0047B2C0[][0x46000];
extern u8 D_009BDC9D;
extern u8 D_009BDCAC;
extern u8 D_009BDCBD;
extern u8 D_009BDCCC;
extern u8 D_009BDCDD;
extern u8 D_009BDCEC;
extern u8 D_009BDEE5;
extern u8 D_009BDEF4;
extern u8 D_009BDF05;
extern u8 D_009BDF14;
extern u8 D_009BDF25;
extern u8 D_009BDF34;

extern s32 func_0014AD20(u16, void *);
extern s32 func_0014AF50();
extern s32 func_0014B2F0(u8, s32, u8);
extern s32 func_0014BA80(s8);
extern s32 func_0014BB50(u8, u8);
extern s32 func_0014BD50(u8);
extern s32 printf(s8 *, ...);
extern u64 func_0014ADF0(u16, void *);
extern void ADXF_Close(s32);
extern void func_0014ACB0(u16, void *);
extern void func_0014B090(u16, u8);
extern void func_0014B190(void);
extern void func_0014B240(void);
extern void func_0014B8A0(u16, u8);

/* 0x14B090 */
void func_0014B090(u16 a, u8 b) {
    a = (a & 0xFFFF) & 0x3F;
    if (a >= 0x30) {
        printf(D_003DCE00, a);
        a = 0x30;
    }
    if (D_0035E180[a] != 0xFFFF && D_00415D40[b] != a) {
        func_0014ADF0(D_0035E180[a], D_0047B2C0[b]);
        printf(D_003DCE20, b, a, D_00392090[a]);
        D_00415D40[b] = a;
        printf(D_003DCE38);
    }
}

/* 0x14B190 */
void func_0014B190(void) {
    func_0014B2F0(D_009BDC9D, 0, D_009BDCAC);
    func_0014B2F0(D_009BDCBD, 1, D_009BDCCC);
    func_0014B2F0(D_009BDCDD, 2, D_009BDCEC);
    func_0014B2F0(D_009BDEE5, 3, D_009BDEF4);
    func_0014B2F0(D_009BDF05, 4, D_009BDF14);
    func_0014B2F0(D_009BDF25, 5, D_009BDF34);
}

/* 0x14B240 */
void func_0014B240(void) {
    func_0014AF50();
    func_0014B2F0(D_009BDC9D, 0, D_009BDCAC);
    func_0014B2F0(D_009BDCBD, 1, D_009BDCCC);
    func_0014B2F0(D_009BDCDD, 2, D_009BDCEC);
    func_0014B2F0(D_009BDEE5, 3, D_009BDEF4);
    func_0014B2F0(D_009BDF05, 4, D_009BDF14);
    func_0014B2F0(D_009BDF25, 5, D_009BDF34);
}

/* 0x14B8A0 */
void func_0014B8A0(u16 a, u8 b) {
    a = (a & 0xFFFF) & 0x3F;
    if (a >= 48) {
        printf(D_003DCE00, a);
        a = 0x30;
    }
    switch (D_00415D20) {
    case 0:
        return;
    case 1:
        if ((D_0035E180[a] == 0xFFFF) || (D_00415D40[b] == a)) {
            D_00415D20 = 0;
            break;
        }
        ADXF_Close(D_00415D08);
        D_00415D08 = 0;
        func_0014ACB0(D_0035E180[a], D_0047B2C0[b]);
        printf(D_003DCE20, b, a, D_00392090[a]);
        D_00415D40[b] = a;
        D_00415D20++;
        break;
    case 2:
        if (func_0014AD20(D_0035E180[a], D_0047B2C0[b])) {
            printf(D_003DCE38);
            D_00415D20 = 0;
        }
        break;
    }
}

/* 0x14BA80 */
s32 func_0014BA80(s8 a) {
    if (D_00415D08 == 0) {
        func_0014ACB0(D_003921F0[a], D_0044F2C0);
        printf(D_003DCEB0, a, D_00392150[a]);
        return 0;
    }
    if (func_0014AD20(D_003921F0[a], D_0044F2C0) == 0) {
        return 0;
    }
    printf(D_003DCE38);
    return 1;
}

/* 0x14BB50 */
s32 func_0014BB50(u8 a, u8 b) {
    u16 n;
    if (D_00415D08 == 0) {
        switch (a) {
        case 7:
            n = b & 0xF;
            break;
        default:
            return 1;
        case 4:
            n = 0x10;
            break;
        case 5:
            n = 0x11;
            break;
        case 6:
            n = 0x12;
            break;
        }
        D_00415D38 = D_003923D0[n];
        func_0014ACB0(D_0035E200[n], D_0044F2C0);
        return 0;
    }
    if (func_0014AD20(0, 0) == 0) {
        return 0;
    }
    printf(D_003DCE38);
    return 1;
}

/* 0x14BD50 */
s32 func_0014BD50(u8 n) {
    if (D_0035E078 == n) {
        return 1;
    }
    if (D_00415D08 == 0) {
        func_0014ACB0(D_0035E1F0[n], D_00886CC0);
        printf(D_003DCED0, n, D_00392220[n]);
        D_0035E078 = 0xF0;
        return 0;
    }
    if (func_0014AD20(D_0035E1F0[n], D_00886CC0) == 0) {
        return 0;
    }
    D_0035E078 = n;
    printf(D_003DCE38);
    return 1;
}
