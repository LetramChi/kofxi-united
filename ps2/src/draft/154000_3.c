/* 0x154000-0x154FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 g_stage_loaded;
extern u8 g_game_settings;

extern s32 rand(void);
extern void stage_voice_load(s8);
extern void stage_load_with_3d(s32);
extern void stage_load_random(void);

/* 0x154680 */
void stage_load_random(void) {
    s32 n;
    do {
        if (g_game_settings == 1) {
            n = rand() % 9;
        } else {
            n = rand() % 17;
        }
    } while (n == g_stage_loaded);
    stage_load_with_3d(n);
    stage_voice_load(g_stage_loaded);
}
