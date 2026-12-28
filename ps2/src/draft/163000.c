/* 0x163000-0x163FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 g_character_helpers[];

extern s32 helper_file_load(s32, s32);
extern s32 character_file_load_now(s32);

/* 0x163150 */
s32 helper_file_load(s32 arg0, s32 arg1) {
    u8 temp_a0;

    temp_a0 = *(u8 *)(((arg1 & 0xFF) * 2) + (g_character_helpers + (arg0 * 4)));
    if (temp_a0 != 0xFF) {
        character_file_load_now((s32)temp_a0);
        return 1;
    }
    return 0;
}
