/* 0x312000-0x312FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 g_task_count2;
extern u16 g_task_count;

extern s32 patch_message_picture_load(u16);
extern s32 network_draw_task_set(s8 *, s32);
extern s32 func_00273A80();
extern s32 func_00273D78();
extern s32 network_cable_check_reset();
extern s32 task_set_next(s8 *);
extern void patch_message_draw();
extern void patch_please_wait_draw();
extern void patch_error(void);
extern void patch_cancel_wait();
extern void patch_error_wait();

/* 0x312630 */
void patch_error(void) {
    network_cable_check_reset();
    patch_message_picture_load(g_task_count);
    if (g_task_count != 0) {
        network_draw_task_set((s8 *)patch_please_wait_draw, 1);
    } else {
        network_draw_task_set((s8 *)patch_message_draw, 1);
    }
    if (func_00273A80() == -3) {
        func_00273D78();
        task_set_next((s8 *)patch_cancel_wait);
        return;
    }
    g_task_count2 = 0x1E;
    task_set_next((s8 *)patch_error_wait);
}
