/* 0x33A000-0x33AFFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 teams[];
extern u32 g_stage_loaded;
extern u8 g_practice_stage;

extern s32 stage_voice_load();
extern s32 practice_life_refill(s8 *, s8 *, s32, s32);
extern s32 rand();
extern s8 stage_load_with_3d();
extern s8 tasks_clear();
extern void practice_life_apply(void);
extern void practice_stage_random(void);

/* 0x33A950 */
void practice_life_apply(void) {
    s8 *var_a0;
    s8 *var_a1;
    s32 var_a2;
    s32 var_a3;

    var_a3 = 0;
    var_a1 = teams;
    do {
        var_a2 = 0;
        var_a0 = var_a1;
    loop_2:
        if (FIELD((s32)var_a0, s16, 0x154) >= 0) {
            FIELD(var_a0, s16, 0x154) = 0x70;
            FIELD(var_a0, s16, 0x156) = 0x70;
        }
        var_a2 += 1;
        var_a0 += 0x20;
        if (var_a2 < 3) {
            goto loop_2;
        }
        var_a3 += 1;
        var_a1 += 0x248;
    } while (var_a3 < 2);
    practice_life_refill(var_a0, var_a1, var_a2, var_a3);
}

/* 0x33ADB0 */
void practice_stage_random(void) {
    s32 temp_v0;
    s64 var_a0;

    var_a0 = (u16)g_practice_stage;
    if (var_a0 == 0x11) {
        do {
            temp_v0 = rand();
            var_a0 = 0x11;
        } while ((temp_v0 % 17) == (s8)g_stage_loaded);
        tasks_clear();
        stage_load_with_3d((temp_v0 % 17));
        stage_voice_load((s8)g_stage_loaded);
    }
}
