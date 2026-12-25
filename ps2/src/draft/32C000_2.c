/* 0x32C000-0x32CFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_01DCF380[];

extern s32 func_001A40D0(s32, s32, s32);
extern s32 func_001A4F20(s32, s32);
extern s32 func_0032C8B0(s32, s32);
extern s32 func_0032CF90(s32, s32);
extern s32 syMalloc(s32);
extern void func_0032C890(s32, s32);
extern void func_0032C8E0(s32);
extern void syFree(s32);

/* 0x32C890 */
void func_0032C890(s32 arg0, s32 arg1) {
    *(s32 *)(D_01DCF380 + (arg0 * 4)) = arg1;
}

/* 0x32C8B0 */
s32 func_0032C8B0(s32 arg0, s32 arg1) {
    s32 temp_v1;

    temp_v1 = *(s32 *)(D_01DCF380 + (arg0 * 4));
    return temp_v1 + *(s32 *)(temp_v1 + ((arg1 + 1) * 4));
}

/* 0x32C8E0 */
void func_0032C8E0(s32 arg0) {
    s32 *temp_s0;
    s32 temp_a0;

    temp_s0 = (int *)(D_01DCF380 + (arg0 * 4));
    temp_a0 = *temp_s0;
    if (temp_a0 != 0) {
        syFree(temp_a0);
    }
    *temp_s0 = 0;
}

/* 0x32CF90 */
s32 func_0032CF90(s32 a, s32 n) {
    s32 p = syMalloc(n);
    if (p == 0) {
        *(s32 *)1 = 1;
    }
    func_001A4F20(p, func_001A40D0(a, p, n));
    return p;
}
