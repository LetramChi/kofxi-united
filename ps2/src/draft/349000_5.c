/* 0x349000-0x349FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_task_shared;
extern u16 g_task_wait;

extern s32 sound_play(s32, s32);
extern u16 pads_pressed(u8, s32, s32);
extern void network_return_tasks_set(s32, s32);
extern void keyboard_open();
extern void friends_add_ask();
extern void friends_add_error_button(void);
extern void friends_list_return();
extern void task_set_next(s8 *);

/* 0x349EF0 */
void friends_add_error_button(void) {
    if (pads_pressed(3U, 0, 0) & 0xFFFF & 0x2000) {
        sound_play(0x126, 0);
        network_return_tasks_set((s32)friends_add_ask, (s32)friends_list_return);
        g_task_shared = (s32)g_task_wait;
        task_set_next((s8 *)keyboard_open);
    }
}
