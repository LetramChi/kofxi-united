/* 0x33B000-0x33BFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 g_command_plays;
extern s8 D_009E8AFC;
extern s8 g_command_records;
extern s8 D_009E8FC4;
extern s8 g_paused;

extern void task_end(s8 *);
extern void command_play_clear(void);
extern void pause_begin_task(s8 *);

/* 0x33BA10 */
void command_play_clear(void) {
    g_command_records = 0;
    D_009E8FC4 = 0;
    g_command_plays = 0;
    D_009E8AFC = 0;
}

/* 0x33BB30 */
void pause_begin_task(s8 *arg0) {
    g_paused = 1;
    task_end(arg0);
}
