/* 0x14B000-0x14BFFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 *D_00392090[];
extern s8 D_003DCE00[];
extern s8 D_003DCE20[];
extern s8 D_003DCE38[];
extern u16 D_0035E180[];
extern u32 D_00415D08;
extern u8 D_00415D40[];
extern u8 D_0047B2C0[][286720];

extern s16 printf(s8 *, ...);
extern s32 func_0014AD20(u16, void *);
extern s32 func_0014B730(u16, u8, u8);
extern void func_0014ACB0(u16, void *);

/* 0x14B730 */
s32 func_0014B730(u16 n, u8 ch, u8 k) {
    u8 w3658;
    n = n & 0x3F;
    if (n >= 48) {
        printf(D_003DCE00, n);
        n = 0x30;
    }
    k = k;
    if (k != 0) {
        return 1;
    }
    if (D_0035E180[n] == 0xFFFF) {
        return 1;
    }
    w3658 = ch > 2;
    if (D_00415D08 == 0) {
        func_0014ACB0(D_0035E180[n], D_0047B2C0[w3658]);
        printf(D_003DCE20, k, n, D_00392090[n]);
        return 0;
    }
    if (func_0014AD20(D_0035E180[n], D_0047B2C0[w3658]) == 0) {
        return 0;
    }
    D_00415D40[w3658] = n;
    printf(D_003DCE38);
    return 1;
}
