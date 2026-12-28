/* 0x205000-0x205FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 *D_009EB7D0;
extern u8 *g_colorset;

extern void colorset_color_get_rgba();
extern void colorset_chosen_color_mark(void);

/* 0x2054B0 */
void colorset_chosen_color_mark(void) {
    u32 sp1C;

    colorset_color_get_rgba(
        &sp1C,
        (s16)FIELD((FIELD(g_colorset, s32, 0x5C) * 0x10) + (FIELD((s32)g_colorset, u8, 0x65) + (u32)g_colorset), u8,
                   0x524),
        FIELD(g_colorset, u8, 0x64) + 1);
    FIELD((s32)D_009EB7D0, s32, 0x3D4) = (s32)sp1C;
}
