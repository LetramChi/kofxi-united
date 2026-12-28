/* 0x12E000-0x12EFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_palette_file;
extern s8 g_attribute_palette[];

extern s32 attribute_palette_load(void);
extern s32 colors_copy(s8 *, s32, s32);
extern s32 file_part(s32, s32);

/* 0x12EDD0 */
s32 attribute_palette_load(void) {
    s32 temp_v0;

    temp_v0 = file_part(5, 0xF);
    g_palette_file = temp_v0;
    colors_copy(g_attribute_palette, temp_v0, 0x200);
    return 1;
}
