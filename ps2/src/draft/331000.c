/* 0x331000-0x331FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[8];
    s32 last;
    s32 d;
    s32 pos;
    s32 cnt;
} P_331180;
typedef struct {
    s8 a[16];
    P_331180 *p;
} K_331180;

extern s32 g_menu_items_in;
extern s32 g_menu_frames;
extern s32 g_menu_cursor;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_003D1890[];
extern u16 pads[][6];
extern u8 D_003D1E78[];
extern u8 g_active_pad;
extern u8 g_menu_flags;
extern u8 g_menu_step;
extern u8 g_menu_which;
extern u8 D_01DFBF18;
extern void (*D_003D1850[])(void);

extern s32 card_snapshot_differs(void);
extern s32 menu_button_pressed(u16, s8);
extern s8 menu_cursor_up_down(s8, s8);
extern void task_end(void *);
extern void task_set_with_next(void (*)(void), void (*)(void));
extern void autosave_start(void);
extern void menu_part_draw_turned(void *, s32, s32, s32, s32);
extern void menu_screen_picture_draw(void);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void scene3d_draw_ask(void);
extern void scene3d_moving_hide(void);
extern void menu_screen_begin(void);
extern void menu_item_slide_in(void (*)(void), s32, s8, s32, s32, s32);
extern void menu_item_slide_in_last(void (*)(void), s32, s8, s32, s32, s32);
extern void menu_background_task(K_331180 *);
extern void option_menu(void);
extern void option_menu_item_task(void);
extern void task_main_menu(void);
extern void task_set(void (*)(void));

/* 0x331180 */
void menu_background_task(K_331180 *t) {
    P_331180 *w = t->p;
    s32 c;
    if (g_menu_which == 0 && g_menu_step == 10) {
        task_end(t);
        return;
    }
    if (g_menu_which == 0x13 && g_menu_step == 10) {
        task_end(t);
        return;
    }
    if (g_menu_which == 0x12) {
        task_end(t);
        return;
    }
    scene3d_draw_ask();
    switch (g_menu_which) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        menu_quad_add(0, 0, -0x57E1, 0x280, 0x1C0, 0, 0, 0x20, 0x20, 0x70, 0, 0);
        break;
    case 0x13:
        if (D_01DFBF18 == 0) {
            menu_quad_add(0, 0, -0x57E1, 0x280, 0x1C0, 0, 0, 0x20, 0x20, 0x70, 0, 0);
        }
        break;
    }
    if (g_menu_which != 0x13) {
        menu_screen_picture_draw();
    } else if (D_01DFBF18 == 0) {
        menu_screen_picture_draw();
    }
    if (g_menu_which == 0 || g_menu_which == 1 || g_menu_which == 14) {
        if (w->last != g_menu_cursor) {
            w->cnt = 5;
            w->last = g_menu_cursor;
        }
        if (w->cnt >= 0) {
            if (w->pos >= 0xA6) {
                w->d = -w->d;
            }
            if (w->pos < 0x10) {
                w->d = 1;
            }
            w->pos += w->d;
            w->cnt--;
        }
        menu_part_draw_turned(D_003D1890, 0x1B0, 0x10, -0x57B9, w->pos >= 0x5A ? w->pos - 0x5A : w->pos + 0x10E);
    }
}

#ifdef KOFXI_PORT
extern void port_menu_opens(void);         /* port/src/mainmenu.c */
#endif

/* 0x331760 */
void option_menu(void) {
    switch (g_menu_step) {
    case 0:
        menu_screen_begin();
        g_menu_cursor = main_menu_row;
        g_menu_step++;
        break;
    case 1:
        if ((g_menu_frames & 3) == 0) {
            if (g_menu_items_in < 7) {
#ifdef KOFXI_PORT       /* GRAPHIC SETTING, for a television, is not there: those after it go up. And SAVE & LOAD, the 6, is PC SETTING, the menu of F1: it saves itself */
                if (g_menu_items_in == 3) {
                    g_menu_items_in++;
                }
                menu_item_slide_in(option_menu_item_task, 0, g_menu_items_in, -0x120, (g_menu_items_in - (g_menu_items_in > 3)) * 32 + 0xA0, 0x20);
#else
                menu_item_slide_in(option_menu_item_task, 0, g_menu_items_in, -0x120, g_menu_items_in * 32 + 0xA0, 0x20);
#endif
                g_menu_items_in++;
            }
            if (g_menu_items_in == 7) {
                menu_item_slide_in_last(option_menu_item_task, 1, g_menu_items_in, 0x280, 0x190, 0x1E0);
                g_menu_items_in++;
            }
        }
        if (g_menu_flags & 1 && g_menu_flags & 2) {
            g_menu_step++;
        }
        g_menu_frames++;
        break;
    case 2:
#ifdef KOFXI_PORT
        g_menu_cursor = main_menu_row;
        main_menu_row = menu_cursor_up_down(main_menu_row, 8);
        if (main_menu_row == 3) {
            main_menu_row = g_menu_cursor < 3 ? 4 : 2;
        }
        g_menu_cursor = main_menu_row;
#else
        g_menu_cursor = main_menu_row = menu_cursor_up_down(main_menu_row, 8);
#endif
        if (menu_button_pressed(0x2000, 3)) {
#ifdef KOFXI_PORT
            if (g_menu_cursor == 6) {
                port_menu_opens();
                break;
            }
#endif
            g_active_pad = !(pads[0][1] & 0x2000);
            g_menu_step = 3;
            if (g_menu_cursor == 7) {
                g_menu_step = 4;
            }
            g_menu_flags = 0;
        } else if (menu_button_pressed(0x4000, 3)) {
            g_menu_step = 4;
            g_menu_flags = 0;
        }
        if (g_menu_frames < 0x55) {
            g_menu_frames++;
            if (g_menu_frames == 0x55) {
                scene3d_moving_hide();
            }
        }
        break;
    case 3:
        if (g_menu_flags & 1 && g_menu_flags & 2) {
            task_set(D_003D1850[g_menu_cursor]);
            g_menu_which = D_003D1E78[g_menu_cursor];
            g_menu_step = 0;
            main_menu_row = 0;
        }
        break;
    case 4:
        if (g_menu_flags & 1 && g_menu_flags & 2) {
            task_set(task_main_menu);
            g_menu_which = 0;
            g_menu_step = 9;
            main_menu_row = 5;
            main_menu_column = 1;
            if (card_snapshot_differs()) {
                task_set_with_next(autosave_start, task_main_menu);
            } else {
                task_set(task_main_menu);
            }
        }
        break;
    }
}
