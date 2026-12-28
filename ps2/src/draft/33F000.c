/* 0x33F000-0x33FFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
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
    s8 q[2];
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
} W_331CA0;
typedef struct {
    s8 a[16];
    W_331CA0 *w;
} K_331CA0;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} PG_33F2C0;
typedef struct {
    s8 h[0x691440];
    s8 p[1][0x20400];
} BG_33F2C0;

extern BG_33F2C0 D_009ED840[];
extern PG_33F2C0 g_gallery_page;
extern s32 g_menu_items_in;
extern s32 g_menu_frames;
extern s32 g_menu_fade;
extern s32 g_menu_cursor;
extern s32 g_gallery_view;
extern s32 g_gallery_kind;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404F08[];
extern s8 D_0105E880[];
extern u8 D_003D3F08[];
extern u8 g_menu_flags;
extern u8 g_menu_step;
extern u8 g_menu_which;

extern K_331CA0 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern void menu_page_set(u8, s32);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void scene3d_moving_hide(void);
extern void menu_screen_begin(void);
extern void menu_item_slide_in(void (*)(void), s8, s8, s16, s32, s32);
extern void gallery_item_start(void (*fn)(void), s8, s8, s16, s16, s32, s32, s32, s32, s32);
extern void gallery_menu(void);
extern void gallery_demo_list(void);
extern void gallery_list_item_task(void);
extern void gallery_input_task(void);
extern void gallery_picture_view_task(void);
extern void gallery_state_clear(void);
extern void task_set(void (*)(void));

/* 0x33F2C0 */
void gallery_demo_list(void) {
    switch (g_menu_step) {
    case 0:
        menu_screen_begin();
        menu_page_set(2, (s32)D_0105E880);
        menu_page_set(3, (s32)&D_009ED840[0].p[g_gallery_page.a]);
        g_menu_cursor = 0;
        main_menu_row = 0;
        main_menu_column = 0;
        scene3d_moving_hide();
        g_menu_step++;
        break;
    case 1:
        if ((g_menu_frames & 3) == 0) {
            switch (g_menu_items_in) {
            case 0:
                menu_item_slide_in(gallery_list_item_task, 1, g_menu_items_in, 0x280, 0x50, 0x140);
                g_menu_items_in++;
                break;
            case 1:
                gallery_item_start(gallery_list_item_task, 1, 1, 0x260, 0x70, 0x40, 0, 1, 2, 0);
                gallery_item_start(gallery_list_item_task, 0, 2, 0x20, 0xD0, 0x240, 3, 4, 5, 0);
                gallery_item_start(gallery_list_item_task, 1, 3, 0x260, 0x130, 0x40, 6, 7, 8, 1);
                g_menu_items_in += 6;
                break;
            case 7:
                menu_item_slide_in(gallery_list_item_task, 0, 7, -0x120, 0x190, 0x40);
                g_menu_items_in++;
                break;
            case 8:
                menu_item_slide_in(gallery_list_item_task, 1, 8, 0x280, 0x190, 0x1E0);
                g_menu_items_in++;
                break;
            }
        }
        if (g_menu_flags & 1 && g_menu_flags & 2 && g_menu_items_in >= 9) {
            task_start(gallery_input_task, D_00404F08, 0, 0, 0);
            g_menu_flags = 0;
            g_menu_step++;
        }
        g_menu_frames++;
        break;
    case 2:
        if (g_menu_frames < 0x55) {
            g_menu_frames++;
            if (g_menu_frames == 0x55) {
                scene3d_moving_hide();
            }
        }
        break;
    case 3:
        if (g_menu_flags & 2) {
            g_gallery_page.a += g_gallery_page.c;
            if (g_gallery_page.a < 0) {
                g_gallery_page.a = D_003D3F08[g_gallery_kind] - 1;
            } else if (g_gallery_page.a >= D_003D3F08[g_gallery_kind]) {
                g_gallery_page.a = 0;
            }
            menu_page_set(3, (s32)&D_009ED840[0].p[g_gallery_page.a]);
            g_gallery_page.b = 0;
            g_menu_flags = 0;
            g_menu_frames = 0;
            g_menu_items_in = 0;
            g_menu_step = 4;
        }
        break;
    case 4:
        if ((g_menu_frames++ & 3) == 0) {
            switch (g_menu_items_in) {
            case 1:
                gallery_item_start(gallery_list_item_task, 1, 1, 0x260, 0x70, 0x40, 0, 1, 2, 0);
                gallery_item_start(gallery_list_item_task, 0, 2, 0x20, 0xD0, 0x240, 3, 4, 5, 0);
                gallery_item_start(gallery_list_item_task, 1, 3, 0x260, 0x130, 0x40, 6, 7, 8, 1);
                g_menu_items_in += 7;
                break;
            case 0:
            case 7:
            case 8:
                g_menu_items_in++;
                break;
            }
        }
        if (g_menu_flags & 2) {
            task_start(gallery_input_task, D_00404F08, 0, 0, 0);
            g_menu_flags = 0;
            g_menu_step = 2;
        }
        break;
    case 9:
        if (g_menu_flags & 1 && g_menu_flags & 2 && g_menu_flags & 4) {
            g_gallery_view = 2;
            task_set(gallery_picture_view_task);
            g_menu_step = 0;
            menu_quad_add(0, -0x10, -1, 0x280, 0x1E0, 0, 0, 16, 16, (u8)g_menu_fade, 0, 0);
            g_menu_which = 18;
        }
        break;
    case 10:
        if (g_menu_flags & 1 && g_menu_flags & 2) {
            task_set(gallery_menu);
            g_menu_which = 14;
            g_menu_step = 0;
            main_menu_row = 2;
            gallery_state_clear();
        }
        break;
    }
}
