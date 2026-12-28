/* 0x32F000-0x32FFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_menu_fade;
extern u8 g_menu_flags;
extern u8 g_menu_step;

extern void task_end(void);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8, s32, u8);
extern void menu_curtain_task(void);

/* 0x32FE70 */
void menu_curtain_task(void) {
    if (g_menu_step == 0) {
        task_end();
        return;
    }
    g_menu_fade += 2;
    if (g_menu_fade > 30) {
        g_menu_fade = 30;
        task_end();
        g_menu_flags |= 8;
    }
    menu_quad_add(0, -0x10, -1, 0x280, g_menu_fade * 8, 0, 0, 0x10, 0x10, 0xFF, 0, 0);
    menu_quad_add(0, 0x1D0 - g_menu_fade * 8, -1, 0x280, g_menu_fade * 8, 0, 0, 0x10, 0x10, 0xFF, 0, 0);
}
