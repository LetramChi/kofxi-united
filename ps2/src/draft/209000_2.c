/* 0x209000-0x209FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x54];
    s32 on;
    s32 n;
} G_2097A0;

extern G_2097A0 *g_colorset;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_003EF820;
extern s8 g_menu_step;
extern s8 g_menu_which;

extern s32 task_set(s32);
extern s8 *task_start(s8 *, s8 *, s32, s32, s8 *);
extern void tasks_clear(void);
extern void colorset_leave(void);
extern void colorset_leave_wait(void);
extern void menu_background_task();
extern void option_menu();
extern void task_set_next(s32);

/* 0x209730 */
void colorset_leave(void) {
    tasks_clear();
    g_menu_step = 0;
    main_menu_row = 4;
    main_menu_column = 0;
    g_menu_which = 1;
    task_set((s32)option_menu);
    task_start((s8 *)menu_background_task, &D_003EF820, 0, 0x34, 0);
}

/* 0x2097A0 */
void colorset_leave_wait(void) {
    switch (g_colorset->on) {
    case 0:
        g_colorset->n = 0;
        g_colorset->on = 1;
        break;
    case 1:
        g_colorset->n++;
        if (g_colorset->n > 16) {
            colorset_leave();
        }
        break;
    default:
        colorset_leave();
        break;
    }
}

/* 0x2099D0 */
void task_set_next(s32 arg0) {
    task_set(arg0);
}
