/* 0x208000-0x208FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 *g_colorset;
extern s8 D_003EF820[];
extern u8 g_colorset_order[];
extern u8 g_menu_step;

extern s8 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern void colorset_fighter_place_set(s32, s32, s32);
extern void colorset_character_load(u8);
extern void colorset_open(void);
extern void colorset_pause_task(void);
extern void colorset_sliders_task(void);
extern void colorset_texts_task(void);
extern void colorset_panel_task(void);
extern void colorset_tasks_start(s32);
extern void colorset_row_choose(void);
extern void task_set(void (*)(void));

/* 0x208660 */
void colorset_tasks_start(s32 t) {
    colorset_open();
    colorset_fighter_place_set(0xB0, 0x186, 1);
    task_start(colorset_texts_task, D_003EF820, 0, 0, t);
    task_start(colorset_panel_task, D_003EF820, 0, 0, t);
    task_start(colorset_sliders_task, D_003EF820, 0, 0, t);
    task_start(colorset_pause_task, D_003EF820, 0, 0, t);
    g_menu_step = 1;
    if (*g_colorset > 0x2F) {
        *g_colorset = 0;
    }
    colorset_character_load(g_colorset_order[*g_colorset]);
    task_set(colorset_row_choose);
}
