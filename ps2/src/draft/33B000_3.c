/* 0x33B000-0x33BFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_01DDE8A8;
extern s32 g_command_edit_row;
extern s8 g_command_records[];
extern s8 D_01DDE888;
extern u16 D_003D33F0;
extern u8 g_pause_side;

extern s32 object_set_function(s8 *, s32);
extern s32 pause_function_set(s8 *);
extern s32 command_entry_is_mixed(u16, s32, u8);
extern void command_play_countdown_task(s32);
extern void pause_begin_task();
extern void command_edit_entry();

/* 0x33BA50 */
void command_play_countdown_task(s32 arg0) {
    s32 var_s0;
    s32 temp_a1;
    u16 *var_a0;
    u16 temp_s2;

    temp_a1 = g_pause_side * 0x4B4;
    temp_s2 = FIELD((g_command_edit_row * 2) + (g_command_records + temp_a1), u16, 4);
    var_s0 = 0;
    D_01DDE8A8 = 0;
    if ((temp_s2 != 0) && (command_entry_is_mixed(temp_s2, temp_a1, g_pause_side) == 0)) {
        var_a0 = &D_003D33F0;
    loop_3:
        if (!(temp_s2 & 0xFFFF & *var_a0)) {
            var_s0 += 1;
            var_a0 += 1;
            if (var_s0 >= 0xF) {

            } else {
                goto loop_3;
            }
        }
    }
    D_01DDE8A8 = var_s0;
    D_01DDE888 = 0;
    pause_function_set((s8 *)command_edit_entry);
    object_set_function((s8 *)pause_begin_task, arg0);
}
