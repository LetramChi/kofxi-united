/* 0x165000-0x165FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_009B47E0[];

extern s32 motion_mark_entered(s32);

/* 0x1659E0 */
s32 motion_mark_entered(s32 arg0) {
    s32 temp_a1;
    u32 *temp_a0;
    u32 temp_v0;

    temp_a1 = (arg0 & 0xF) * 2;
    temp_a0 = (unsigned int *)(D_009B47E0 + ((arg0 >> 4) * 4));
    temp_v0 = *temp_a0 | (2 << temp_a1);
    *temp_a0 = temp_v0;
    return (temp_v0 >> temp_a1) & 3;
}
