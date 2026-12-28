/* 0x321000-0x321FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 g_effect_textures[];
extern s8 D_00403EC8[];
extern s8 D_01DC0410[];
extern s8 D_01DC7010[];

extern s32 effects_character_load_now(s32);
extern void character_file_load_now(u8);
extern void character_textures_make(u8, void *, void *, void *, s32);
extern void debug_palette_load(void *);
extern void texture_queue_add(void *);

/* 0x3215D0 */
s32 effects_character_load_now(s32 c) {
    character_file_load_now(c);
    character_textures_make(c, g_effect_textures, D_01DC7010, D_01DC0410, 0x4000);
    texture_queue_add(g_effect_textures);
    debug_palette_load(D_00403EC8);
    return 1;
}
