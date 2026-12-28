/* 0x312000-0x312FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 g_task_count;
extern s32 g_command_list_ask;
extern s32 g_network_cursor;
extern u8 g_command_list_page;
extern u8 g_command_list_chosen;

extern s32 sound_play(s32, s32);
extern s32 command_list_page_draw(u8, u8);
extern u16 pads_pressed(u8, s32, s32);
extern void network_error_text_number(s32);
extern void command_list_draw(void);
extern void patch_check_start();
extern void patch_progress_set(s32, s32);
extern void patch_error();
extern void patch_retry_answer(void);
extern void network_sockets_close();
extern void task_set_next(s8 *);

/* 0x3122B0 */
void command_list_draw(void) {
    if (g_command_list_ask != 0) {
        command_list_page_draw(g_command_list_chosen, g_command_list_page);
        g_command_list_ask = 0;
    }
}

/* 0x3125D0 */
void patch_progress_set(s32 arg0, s32 arg1) {
    if (arg0 == 0xA) {
        network_error_text_number(arg1);
        g_task_count = (s16)-arg1;
    } else {
        g_task_count = 0;
    }
    task_set_next((s8 *)patch_error);
}

/* 0x312820 */
void patch_retry_answer(void) {
    s16 temp_v0;

    temp_v0 = pads_pressed(3U, 0, 0);
    if (temp_v0 & 0xA0) {
        sound_play(0x125, 0);
        g_network_cursor = !g_network_cursor;
    } else {
        if (temp_v0 & 0x2000) {
            sound_play(0x126, 0);
            if (g_network_cursor != 0) {
                task_set_next((s8 *)network_sockets_close);
                return;
            }
            task_set_next((s8 *)patch_check_start);
        }
    }
}
