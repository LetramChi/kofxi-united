/* 0x335000-0x335FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
    s8 p[3];
} R_330D40;
typedef struct {
    s8 id;
    s8 st;
    s16 x;
    s16 y;
} W_335250;
typedef struct {
    s8 a[16];
    W_335250 *w;
} K_335250;

extern R_330D40 D_003D1AC0;
extern R_330D40 D_003D1ACC;
extern R_330D40 D_003D1AD8;
extern R_330D40 D_003D1AE4;
extern R_330D40 D_003D1AF0;
extern R_330D40 D_003D1AFC;
extern R_330D40 D_003D2230[];
extern s32 g_menu_items_in;
extern s32 g_menu_frames;
extern s32 g_menu_cursor;
extern s32 main_menu_row;
extern u8 g_menu_flags;
extern u8 g_menu_step;
extern u8 g_menu_which;

extern s32 menu_button_pressed(s32, s32);
extern void menu_part_draw(R_330D40 *, s32, s32);
extern void menu_part_draw_alpha(R_330D40 *, s32, s32, s32);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_screen_begin(void);
extern void menu_item_slide_in(void (*)(void), s8, s8, s16, s32, s32);
extern void menu_item_slide_in_last(void (*)(void), s8, s8, s16, s16, s32);
extern void menu_item_move(void);
extern void records_menu(void);
extern void records_menu_item_task(K_335250 *);
extern void ranking_screen(void);
extern void ranking_row_task(void);
extern void task_set(void (*)(void));

/* 0x335250 */
void records_menu_item_task(K_335250 *t) {
    W_335250 *w;
    R_330D40 *r;
    s32 x, y, n;
    menu_item_move();
    w = t->w;
    x = w->x;
    y = w->y;
    switch (w->id) {
    case 0:
        menu_part_draw(D_003D2230, x, y);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        n = 0xC0;
        if (w->id == 7) {
            n = 0x40;
        }
        if (g_menu_cursor == w->id - 1) {
            menu_part_draw(&D_003D1AE4, x, y);
            r = (R_330D40 *)(s32)&D_003D1AF0;
            menu_quad_add(x + 0x20, y - 16, -0x57CD, n, 0x20, r->x, r->y, r->w, r->h, 0xFF, 0, 1);
            menu_part_draw(&D_003D1AFC, x + 0x20 + n, y);
        } else {
            menu_part_draw_alpha(&D_003D1AC0, x, y, 0xA0);
            r = (R_330D40 *)(s32)&D_003D1ACC;
            menu_quad_add(x + 0x20, y - 16, -0x57CD, n, 0x20, r->x, r->y, r->w, r->h, 0xA0, 0, 1);
            menu_part_draw_alpha(&D_003D1AD8, x + 0x20 + n, y, 0xA0);
        }
        menu_part_draw(&D_003D2230[w->id], x, y);
        break;
    }
}

/* 0x335420 */
void ranking_screen(void) {
    switch (g_menu_step) {
    case 0:
        menu_screen_begin();
        g_menu_step++;
        break;
    case 1:
        if ((g_menu_frames & 3) == 0 && g_menu_items_in < 12) {
            switch (g_menu_items_in) {
            case 0:
                menu_item_slide_in(ranking_row_task, 1, 0, -0x80, 0x30, 0x158);
                g_menu_items_in++;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                menu_item_slide_in(ranking_row_task, 0, g_menu_items_in, -0x120, (g_menu_items_in - 1) * 64 + 0x50, 0x28);
                g_menu_items_in++;
                break;
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
                menu_item_slide_in(ranking_row_task, 1, g_menu_items_in, 0x280, (g_menu_items_in - 6) * 64 + 0x50, 0x140);
                g_menu_items_in++;
                break;
            case 11:
                menu_item_slide_in_last(ranking_row_task, 1, 11, 0x280, 0x190, 0x1E0);
                g_menu_items_in++;
                break;
            }
        }
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            g_menu_step++;
        }
        g_menu_frames++;
        break;
    case 2:
        if (menu_button_pressed(0x2000, 3)) {
            g_menu_step = 4;
            g_menu_flags = 0;
        } else if (menu_button_pressed(0x4000, 3)) {
            g_menu_step = 4;
            g_menu_flags = 0;
        }
        break;
    case 4:
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            task_set(records_menu);
            g_menu_which = 7;
            main_menu_row = g_menu_cursor;
            g_menu_step = 0;
        }
        break;
    }
}
