/* 0x344000-0x344FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_network_cursor;

extern s32 sound_play(s32, s32);
extern u16 pads_pressed(u8, s32, s32);
extern void task_set_with_next(s32, s32);
extern void network_settings_save_card_check();
extern void network_top_menu_open_slide();
extern void network_settings_question(void);
extern void network_settings_list_start();
extern void task_set_next(s8 *);

/* 0x3448D0 */
void network_settings_question(void) {
    s32 temp_s0;

    temp_s0 = pads_pressed(3U, 0, 0) & 0xFFFF;
    if (temp_s0 & 0xA0) {
        sound_play(0x125, 0);
        g_network_cursor = !g_network_cursor;
    }
    if (temp_s0 & 0x2000) {
        if (g_network_cursor == 0) {
            sound_play(0x126, 0);
            task_set_with_next((s32)network_settings_save_card_check, (s32)network_settings_list_start);
        } else {
            sound_play(0x13E, 0);
            task_set_next((s8 *)network_top_menu_open_slide);
        }
    }
}
