/* 0x14A000-0x14AFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_00415D00;
extern s32 D_00415D08;
extern s8 D_003DCDD0[];
extern s8 D_003DCDF0[];

extern s32 ADXF_Close(s32);
extern s32 func_0014ACB0(s32, s32);
extern s32 func_0014AD20(s32, s32);
extern s32 func_001B12C0(s32);
extern s32 func_001B1328(s32);
extern s32 printf(s8 *);

/* 0x14AD20 */
s32 func_0014AD20(s32 arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = func_001B1328(D_00415D08);
    if (temp_v0 != 3) {
        if (temp_v0 == 4) {
            ADXF_Close(D_00415D08);
            D_00415D08 = 0;
            printf(D_003DCDD0);
            func_0014ACB0(arg0, arg1);
            return 0;
        }
        printf(D_003DCDF0);
        return 0;
    }
    D_00415D00 = func_001B12C0(D_00415D08);
    ADXF_Close(D_00415D08);
    D_00415D08 = 0;
    return 1;
}
