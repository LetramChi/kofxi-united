/* 0x33E000-0x33EFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 r0;
    u8 d;
    u8 e;
    u8 f;
    u8 r[25];
} MM_33E0B0;
typedef struct {
    s8 a[0x14C];
    MM_33E0B0 m[7];
    s8 r[0x1C];
} T_33E0B0;
typedef struct {
    s8 a;
    s8 b;
    s16 x;
    s16 y;
    s8 p[6];
    s32 c;
    s32 q;
    s32 v;
    s32 to;
    s32 d;
    s32 g;
    s8 r[8];
    s32 last;
} W_33E330;
typedef struct {
    s8 p[16];
    W_33E330 *w;
} K_33E330;

extern T_33E0B0 teams[];
extern s32 g_menu_items_in;
extern s32 g_menu_frames;
extern s32 g_menu_cursor;
extern s32 g_gallery_view;
extern s32 g_gallery_cursor;
extern s32 g_gallery_kind;
extern s32 main_menu_column;
extern s8 D_00404F08[];
extern u32 main_menu_row;
extern u8 D_003D37A0[];
extern u8 g_menu_flags;
extern u8 g_menu_step;
extern u8 g_menu_which;
extern void (*D_003D3790[])(void);

extern K_33E330 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern s32 menu_button_pressed(u16, s8);
extern s8 menu_cursor_up_down(s8, s8);
extern u8 color_not_taken(s32, s32);
extern u8 random_character_take(void);
extern void menu_page_load(s32, s32);
extern void scene3d_moving_show(void);
extern void scene3d_moving_hide(void);
extern void member_files_load_now(void *, s32);
extern void menu_screen_begin(void);
extern void menu_item_slide_in(void (*)(void), s32, s8, s32, s32, s32);
extern void random_characters_available(void);
extern void random_team_for_side_any(u8);
extern void gallery_item_start(void (*fn)(void), s8, s8, s16, s16, s32, s32, s32, s32, s32);
extern void gallery_menu(void);
extern void gallery_menu_item_task(void);
extern void gallery_pictures_reset(void);
extern void task_main_menu(void);
extern void task_set(void (*)(void));

/* 0x33E0B0 */
void random_team_for_side_any(u8 n) {
    T_33E0B0 *t;
    u8 b, c, p;
    s32 i;
    t = n & 1 ? &teams[1] : &teams[0];
    b = n & 1 ? 3 : 0;
    random_characters_available();
    for (i = 0; i < 3; i++) {
        c = random_character_take();
        p = color_not_taken(c, 0x100);
        t->m[i].d = c;
        t->m[i].b = c;
        t->m[i].e = p;
        t->m[i].c = p;
        t->m[i].f = p;
        member_files_load_now(&t->m[i], b + i);
    }
}

/* 0x33E330 */
void gallery_item_start(void (*fn)(void), s8 a, s8 b, s16 x, s16 y, s32 to, s32 f, s32 g, s32 h, s32 l) {
    W_33E330 *w = task_start(fn, D_00404F08, 0, 0x34, 0)->w;
    w->c = a;
    w->a = b;
    w->x = x;
    w->y = y;
    w->b = 0;
    w->v = 0x30;
    w->to = to;
    w->g = f;
    w->g = g;
    w->g = h;
    w->last = l;
}

/* 0x33E400 */
void gallery_menu(void) {
    switch (g_menu_step) {
    case 0:
        menu_screen_begin();
        main_menu_column = (g_menu_cursor = 0);
        gallery_pictures_reset();
        g_menu_step++;
        break;
    case 1:
        if (((g_menu_frames & 3) == 0) && (g_menu_items_in < 4)) {
            switch (g_menu_items_in) {
            case 0:
            case 1:
            case 2:
                menu_item_slide_in(gallery_menu_item_task, 0, g_menu_items_in, -0x120, (g_menu_items_in * 32) + 0xC0, 0x20);
                g_menu_items_in++;
                break;
            case 3:
                menu_item_slide_in(gallery_menu_item_task, 1, 3, 0x280, 0x190, 0x1E0);
                ++g_menu_items_in;
                break;
            }
        }
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            g_menu_step++;
        }
        if (g_menu_frames <= 84) {
            g_menu_frames++;
            if (0x55 == g_menu_frames) {
                scene3d_moving_hide();
            }
        }
        g_menu_frames++;
        break;
    case 2:
        if (((s32)g_menu_frames) <= 84) {
            g_menu_frames++;
            if (0x55 == g_menu_frames) {
                scene3d_moving_hide();
            }
        }
        g_menu_cursor = (main_menu_row = menu_cursor_up_down(main_menu_row, 4));
        if (menu_button_pressed(0x2000, 3)) {
            g_menu_step = 3;
            if (g_menu_cursor == 3) {
                g_menu_step = 4;
            } else {
                menu_page_load(g_menu_cursor, 12);
            }
            g_menu_flags = 0;
        } else if (menu_button_pressed(0x4000, 3)) {
            g_menu_step = 4;
            g_menu_flags = 0;
        }
        break;
    case 3:
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            task_set(D_003D3790[(s32)g_menu_cursor]);
            g_menu_which = *(g_menu_cursor + D_003D37A0);
            g_gallery_kind = g_menu_cursor;
            g_gallery_view = 1;
            g_menu_step = (g_gallery_cursor = 0);
        }
        break;
    case 4:
        if ((1 & g_menu_flags) && ((s32)(g_menu_flags & 2))) {
            task_set(task_main_menu);
            g_menu_which = 0;
            main_menu_row = 4;
            main_menu_column = 1;
            g_menu_step = 9;
            scene3d_moving_show();
        }
        break;
    }
}
