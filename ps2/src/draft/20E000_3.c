/* 0x20E000-0x20EFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 layout_item_draw_turned(s32, s32, s32);
extern void layout_item_draw_number_turned(s32, s32, s32, s32);

/* 0x20E800 */
void layout_item_draw_number_turned(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    layout_item_draw_turned(arg1, arg2 + (arg0 * 0x10), arg3);
}
