/* 0x34D000-0x34DFFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 task_set_next(s8 *);
extern void rematch_to_room_list(void);
extern void room_list_ask_first();

/* 0x34DCD0 */
void rematch_to_room_list(void) {
    task_set_next((s8 *)room_list_ask_first);
}
