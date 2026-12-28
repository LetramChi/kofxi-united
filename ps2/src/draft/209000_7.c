/* 0x209000-0x209FFF, part 7: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 g_task_count2;
extern u16 g_task_count;

extern s32 func_00225EF8(s32);
extern s32 network_cable_connected(void);
extern void network_picture_load(s32);
extern void network_message_picture_load(s32);
extern void network_message_draw();
extern void network_message_draw_wait();
extern void network_draw_task_set(s32, s32);
extern void network_error_message(void);
extern void network_error_message_wait();
extern void task_set_next(s8 *);

/* 0x209E80 */
void network_error_message(void) {
    func_00225EF8(0);
    if (network_cable_connected() == 0) {
        network_message_picture_load(0x3B);
        network_draw_task_set((s32)network_message_draw, 1);
    } else {
        network_picture_load((s32)g_task_count);
        network_draw_task_set((s32)network_message_draw_wait, 1);
    }
    g_task_count2 = 0x1E;
    task_set_next((s8 *)network_error_message_wait);
}
