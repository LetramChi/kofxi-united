/* 0x305000-0x305FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 g_menu_step;
extern u8 g_command_play_mode;
extern void (*D_01D11D40)(void);

extern s32 pause_end();
extern s32 pause_function_set(s8 *);
extern void pause_command_list_back(void);
extern void pause_function_run(void);
extern void command_edit_menu();

/* 0x3058E0 */
void pause_command_list_back(void) {
    if (g_command_play_mode == 9) {
        g_menu_step = 1;
        pause_function_set((s8 *)command_edit_menu);
        return;
    }
    g_command_play_mode = 0;
    pause_end();
}

/* 0x3059F0 */
void pause_function_run(void) {
    D_01D11D40();
}
