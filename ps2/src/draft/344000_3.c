/* 0x344000-0x344FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 g_task_count;

extern s32 network_message_wait_or_button();
extern s32 network_settings_combine_get();
extern s32 task_set_next(s32 (*)());
extern void network_message_60_frames(void);
extern void network_settings_combine_start(void);

/* 0x344610 */
void network_message_60_frames(void) {
    g_task_count = 0x3C;
    task_set_next(network_message_wait_or_button);
    network_message_wait_or_button();
}

/* 0x344C70 */
void network_settings_combine_start(void) {
    g_task_count = 0;
    task_set_next(network_settings_combine_get);
    network_settings_combine_get();
}
