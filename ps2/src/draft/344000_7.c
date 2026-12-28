/* 0x344000-0x344FFF, part 7: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 g_task_count;

extern s32 network_message_picture_load(s32);
extern s32 network_draw_task_set(s8 *, s32);
extern s32 task_set_next(s8 *);
extern void network_message_ask();
extern void network_settings_pick_message(void);
extern void network_settings_pick_open();

/* 0x344F50 */
void network_settings_pick_message(void) {
    network_message_picture_load(0x2C);
    network_draw_task_set((s8 *)network_message_ask, 1);
    g_task_count = 0x1E;
    task_set_next((s8 *)network_settings_pick_open);
}
