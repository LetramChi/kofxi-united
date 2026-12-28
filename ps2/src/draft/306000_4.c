/* 0x306000-0x306FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 g_menu_step;
extern u8 game_mode;

extern s32 menu_page_load(s32, s32);
extern void pause_function_set(s32);
extern void pause_menu_versus();
extern void pause_menu_arcade();
extern void pause_menu_challenge();
extern void pause_menu_story();
extern void pause_menu_reopen(void);

/* 0x306C90 */
void pause_menu_reopen(void) {
    menu_page_load(0, 9);
    g_menu_step = 0;
    switch (game_mode) {
    case 14:
        pause_function_set((s32)pause_menu_versus);
        return;
    case 1:
    case 3:
    case 5:
        pause_function_set((s32)pause_menu_story);
        return;
    case 7:
        pause_function_set((s32)pause_menu_challenge);
        return;
    default:
        pause_function_set((s32)pause_menu_arcade);
        return;
    }
}
