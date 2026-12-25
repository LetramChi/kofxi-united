/* 0x14B000-0x14BFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_00415D48;
extern s8 *D_00392090[];
extern s8 D_003DCE00[];
extern s8 D_003DCE20[];
extern s8 D_003DCE38[];
extern s8 D_003DCE50[];
extern s8 D_003DCE80[];
extern s8 D_0092F340;
extern u16 D_0035E110[];
extern u16 D_0035E180[];
extern u64 D_00415D50[];
extern u8 D_00415D28;
extern u8 D_00415D40[];
extern u8 D_00415D80[];
extern u8 D_0047B2C0[][0x46000];
extern u8 D_009BDCA0;
extern u8 D_009BDCC0;
extern u8 D_009BDCE0;
extern u8 D_009BDEE8;
extern u8 D_009BDF08;
extern u8 D_009BDF28;

extern s32 func_0014B550(s32, s32, s32);
extern s32 func_0014BA70(s8);
extern s32 func_0014BE50(void);
extern s32 printf(s8 *, ...);
extern u64 func_0014ADF0(u16, void *);
extern void func_0014AF50(void);
extern void func_0014B2F0(u16, u8, u8);

/* 0x14B2F0 */
void func_0014B2F0(u16 a, u8 b, u8 c) {
    u16 i;
    u8 k;
    u64 n;
    a = (a & 0xFFFF) & 0x3F;
    if (a >= 0x30) {
        printf(D_003DCE00, a);
        a = 0x30;
    }
    if (c == 0 && D_0035E180[a] != 0xFFFF) {
        k = b >= 3;
        if (D_00415D40[k] != a) {
            func_0014ADF0(D_0035E180[a], D_0047B2C0[k]);
            printf(D_003DCE20, c, a, D_00392090[a]);
            D_00415D40[k] = a;
            printf(D_003DCE38);
        }
    }
    for (i = 0; i < 6; i++) {
        if (D_00415D80[i] == a) {
            {
                u64 o = D_00415D50[i];
                D_00415D80[b] = a;
                D_00415D50[b] = o;
            }
            printf(D_003DCE50, a);
            return;
        }
    }
    D_00415D80[b] = a;
    D_00415D50[b] = (u32)D_00415D48;
    n = func_0014ADF0(D_0035E110[a], (void *)D_00415D48);
    printf(D_003DCE80, a, b, n);
    D_00415D48 += (s32)n;
}

/* 0x14BE50 */
s32 func_0014BE50(void) {
    switch (D_00415D28) {
    case 0:
        break;
    case 1:
        func_0014AF50();
        D_00415D28++;
        break;
    case 2:
        if (func_0014B550(D_009BDCA0, 0, 0)) {
            D_00415D28++;
        }
        return 0;
    case 3:
        if (func_0014B550(D_009BDCC0, 1, 1)) {
            D_00415D28++;
        }
        return 0;
    case 4:
        if (func_0014B550(D_009BDCE0, 2, 2)) {
            D_00415D28++;
        }
        return 0;
    case 5:
        if (func_0014B550(D_009BDEE8, 3, 3)) {
            D_00415D28++;
        }
        return 0;
    case 6:
        if (func_0014B550(D_009BDF08, 4, 4)) {
            D_00415D28++;
        }
        return 0;
    case 7:
        if (func_0014B550(D_009BDF28, 5, 5)) {
            D_00415D28 = 0xFF;
        }
        return 0;
    case 8:
    case 0xFE:
        if (func_0014BA70(D_0092F340)) {
            D_00415D28++;
        }
        return 0;
    case 0xFF:
        D_00415D28 = 0;
        return 1;
    }
}
