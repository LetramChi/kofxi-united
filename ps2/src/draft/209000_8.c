/* 0x209000-0x209FFF, part 8: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 pads_pressed(s32, s32, s32);
extern s32 task_set_next(s8 *);
extern void network_error_button_wait(void);
extern void network_error_next();

/* 0x209F40 */
void network_error_button_wait(void) {
    if (pads_pressed(3, 0, 0x2000) != 0) {
        task_set_next((s8 *)network_error_next);
    }
}
