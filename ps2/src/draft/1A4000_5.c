/* 0x1A4000-0x1A4FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 *D_009EB8F0;

extern s32 syFree(u32);
extern u32 func_001A4E80(u32);
extern u32 syMalloc(u32);
extern void func_001A4A10(u32, u32, u32);

/* 0x1A4E80 */
u32 func_001A4E80(u32 arg0) {
    s32 temp_v0;
    u32 var_s1;
    s8 *var_v1;

    var_v1 = D_009EB8F0;
    var_s1 = 0;
    if (var_v1 != NULL) {
    loop_1:
        if (FIELD(var_v1, s32, 8) == arg0) {
            var_s1 = FIELD(var_v1, u32, 0x10);
        } else {
            var_v1 = FIELD(var_v1, s8 *, 4);
            if (var_v1 == NULL) {

            } else {
                goto loop_1;
            }
        }
    }
    syFree(arg0);
    if (var_s1 == 0) {
        return 0U;
    }
    temp_v0 = syMalloc(var_s1);
    func_001A4A10(temp_v0, arg0, var_s1);
    return temp_v0;
}
