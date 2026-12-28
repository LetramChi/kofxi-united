/* 0x208000-0x208FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s8 b[12];
    s32 c;
    s8 d[0x4E];
    u8 e;
    u8 e2;
    u8 f;
    u8 g[3];
    u8 h;
    s8 i[0x487];
    u8 j;
} G_208290;

extern G_208290 *g_colorset;
extern s8 D_003EF820[];
extern u8 g_menu_step;

extern s8 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern void tasks_clear(void);
extern void screen_memory_layout(s32);
extern void character_setting_files_load(void);
extern void colorset_names_scroll_task(void);
extern void colorset_background_run(void);
extern void colorset_screen_draw_ask(void);
extern void colorset_start(s32);
extern void colorset_character_choose(s32);
extern void task_set(void (*)(s32));

/* 0x208290 */
void colorset_start(s32 t) {
    tasks_clear();
    if (g_menu_step == 0) {
        screen_memory_layout(1);
        character_setting_files_load();
    }
    tasks_clear();
    g_colorset->a = 0;
    g_colorset->h = 0;
    g_colorset->e = 0;
    g_colorset->f = 0;
    g_colorset->c = 0;
    g_colorset->j = 0;
    g_menu_step = 0;
    task_start(colorset_background_run, D_003EF820, 1, 0, t);
    task_start(colorset_screen_draw_ask, D_003EF820, 0, 0, t);
    task_start(colorset_names_scroll_task, D_003EF820, 0, 0, t);
    task_set(colorset_character_choose);
    colorset_character_choose(0);
}
