/* 0x32D000-0x32DFFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern u8 g_preloaded_characters;
extern u8 g_preloaded_files;

extern s32 syFree(s32);
extern void preloaded_forget(s32);

/* 0x32D300 */
void preloaded_forget(s32 arg0) {
    s32 temp_s0;
    s32 var_s3;
    u8 *var_s2;
    s32 *var_s1;

    temp_s0 = arg0 & 0xFF;
    if (temp_s0 == 0xFF) {
        return;
    }
    var_s3 = 0;
    var_s2 = &g_preloaded_characters;
    var_s1 = &g_preloaded_files;
    do {
        if (*var_s2 == temp_s0) {
            syFree(*var_s1);
            *var_s1 = 0;
            *var_s2 = 0xFF;
        }
        var_s3 += 1;
        var_s2 += 1;
        var_s1 += 1;
    } while (var_s3 < 3);
}
