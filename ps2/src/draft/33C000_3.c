/* 0x33C000-0x33CFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_command_edit_row;
extern s8 g_command_records[];
extern u8 g_pause_side;

extern s32 game_memmove(s8 *, s8 *, s32);
extern void command_entry_delete(void);

/* 0x33CFC0 */
void command_entry_delete(void) {
    u16 temp_a0;
    u16 temp_v1;
    s8 *temp_a2;

    temp_a2 = g_command_records + (g_pause_side * 0x4B4);
    temp_v1 = FIELD((s32)temp_a2, u16, 2);
    if ((s32)temp_v1 > 0) {
        FIELD(temp_a2, u16, 2) = (u16)(temp_v1 - 1);
        temp_a0 = FIELD(temp_a2, u16, 2);
        if ((s32)temp_a0 >= g_command_edit_row) {
            game_memmove(temp_a2 + (g_command_edit_row * 2) + 4, temp_a2 + ((g_command_edit_row + 1) * 2) + 4,
                          ((temp_a0 - g_command_edit_row) + 1) * 2);
        }
    }
    if (g_command_edit_row > 0) {
        g_command_edit_row -= 1;
    }
}
