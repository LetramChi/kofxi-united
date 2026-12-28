/* 0x330000-0x330FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a;
    s8 st;
} W_330220;
typedef struct {
    s8 p[0x10];
    W_330220 *w;
} K_330220;

extern s32 D_01DDE7C0;
extern s32 g_menu_items_in;
extern s32 g_menu_frames;
extern s32 g_curtain_height;
extern s32 g_menu_fade;
extern s8 D_00404650[];
extern s8 g_menu_flags;
extern u8 g_menu_step;
extern u8 game_mode;

extern s32 menu_item_leave_step(W_330220 *);
extern s8 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern void task_end(K_330220 *);
extern void menu_item_slide_step(W_330220 *);
extern void menu_item_move(K_330220 *);
extern void menu_state_clear(void);
extern void pause_shade_start(void);
extern void pause_shade_task(void);

/* 0x330220 */
void menu_item_move(K_330220 *t) {
    W_330220 *w = t->w;
    switch (w->st) {
    case 0:
        menu_item_slide_step(w);
        break;
    case 1:
        if (game_mode == 7) {
            if (g_menu_step >= 9) {
                w->st++;
            }
        } else if (g_menu_step >= 3) {
            w->st++;
        }
        break;
    case 2:
        if (menu_item_leave_step(w)) {
            task_end(t);
        }
        break;
    }
}

/* 0x3302F0 */
void menu_state_clear(void) {
    g_menu_flags = 0;
    g_menu_frames = 0;
    g_menu_items_in = 0;
    D_01DDE7C0 = 1;
    g_menu_fade = 0;
    g_curtain_height = 0;
}

/* 0x330330 */
void pause_shade_start(void) {
    task_start(pause_shade_task, D_00404650, 0, 0, 0);
}
