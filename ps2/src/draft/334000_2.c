/* 0x334000-0x334FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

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
    s8 q[0x8B0];
    u8 z;
} G_3347C0;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
} R_302AE0;

extern G_3347C0 *g_colorset;
extern R_302AE0 D_003D1CC0;
extern R_302AE0 D_003D1CCC;
extern R_302AE0 D_003D1CD8;
extern R_302AE0 D_003D1E04;
extern R_302AE0 D_003D1E10;
extern R_302AE0 D_003D1E1C;
extern R_330D40 D_003D1B10[];
extern R_330D40 D_003D1B88;
extern R_330D40 D_003D20D0[];
extern R_330D40 D_003D21C0;
extern R_330D40 D_003D21CC;
extern R_330D40 D_003D21D8;
extern s32 g_menu_items_in;
extern s32 g_menu_frames;
extern s32 g_menu_cursor;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 g_screen_x;
extern s8 g_screen_y;
extern u8 D_003D1E48[];
extern u8 D_003D1E80[];
extern u8 D_003D2218[];
extern u8 D_003D2220[];
extern u8 D_003D2228[];
extern u8 D_003D2288[];
extern u8 g_options_display;
extern u8 D_009CB281;
extern u8 D_009CB282;
extern u8 D_009CB285;
extern u8 D_009CB286;
extern u8 g_menu_flags;
extern u8 g_menu_step;
extern u8 g_menu_which;

extern s32 menu_button_pressed(s32, s32);
extern s8 menu_cursor_up_down(s8, s32);
extern void task_end(void *);
extern void colorset_fighter_place_set(s32, s32, s32);
extern void colorset_fighter_frame_draw(void);
extern void menu_part_draw(R_330D40 *, s32, s32);
extern void menu_part_draw_depth(R_302AE0 *, s32, s32, s32);
extern void menu_part_draw_depth_alpha(R_330D40 *, s32, s32, s32, s32);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_screen_begin(void);
extern void menu_item_slide_in(void (*)(void), s8, s8, s16, s32, s32);
extern void menu_item_slide_in_last(void (*)(void), s8, s8, s16, s16, s32);
extern void menu_item_move(void *);
extern void option_menu(void);
extern void display_setting_item_task(K_331CA0 *);
extern void display_setting_number_draw(s32, s32, s32);
extern void display_setting_cursor_task(void *);
extern void records_menu(void);
extern void records_menu_item_task(void);
extern void ranking_screen(void);
extern void task_set(void (*)(void));

/* 0x3347C0 */
void display_setting_item_task(K_331CA0 *t) {
    R_330D40 *b;
    R_330D40 *r;
    s32 x, y;
    b = (R_330D40 *)(s32)D_003D20D0;
    menu_item_move(t);
    x = t->w->x;
    y = t->w->y;
    switch (t->w->id) {
    case 0:
        menu_part_draw(&b[0], x, y);
        break;
    case 1:
        r = (R_330D40 *)(s32)&D_003D21D8;
        menu_quad_add(x, y - 16, -0x57CD, 0x100, 0x120, r->x, r->y, r->w, r->h, 0xFF, 0, 3);
        if (g_menu_step == 2) {
            colorset_fighter_place_set(0x1D0, 0x17C, 1);
            g_colorset->z = 0;
            colorset_fighter_frame_draw();
        }
        break;
    case 2:
        menu_part_draw(&b[1], x - 0x60, y);
        menu_part_draw(&b[14], x, y);
        menu_part_draw(&b[7], x + 0x20, y);
        menu_part_draw(&b[D_003D2218[g_options_display]], x + 0x60, y);
        break;
    case 3:
        menu_part_draw(&b[2], x - 0xA0, y);
        menu_part_draw(&b[3], x - 0x20, y);
        menu_part_draw(&b[14], x, y);
        display_setting_number_draw(g_screen_x, x + 0x20, y);
        break;
    case 4:
        menu_part_draw(&b[2], x - 0xA0, y);
        menu_part_draw(&b[4], x - 0x20, y);
        menu_part_draw(&b[14], x, y);
        display_setting_number_draw(g_screen_y, x + 0x20, y);
        break;
    case 5:
        menu_part_draw(&b[5], x - 0x60, y);
        menu_part_draw(&b[14], x, y);
        menu_part_draw(&b[D_003D2220[D_009CB282]], x + 0x20, y);
        break;
    case 6:
        menu_part_draw(&b[6], x - 0xA0, y);
        menu_part_draw(&b[14], x, y);
        menu_part_draw(&b[7], x + 0x20, y);
        menu_part_draw(&D_003D1B10[D_003D1E48[D_009CB281]], x + 0x60, y);
        break;
    case 7:
        menu_part_draw(&b[23], x - 0xA0, y);
        menu_part_draw(&b[14], x, y);
        menu_part_draw(&D_003D1B10[D_003D1E80[D_009CB285]], x + 0x20, y);
        break;
    case 8:
        menu_part_draw(&b[24], x - 0xA0, y);
        menu_part_draw(&b[14], x, y);
        menu_part_draw(&D_003D20D0[D_003D2228[D_009CB286]], x + 0x20, y);
        break;
    case 10:
        menu_part_draw(&b[15], x, y);
        menu_part_draw_depth_alpha(&b[19], x, y, -0x57D8, 0xA0);
        r = (R_330D40 *)(s32)&D_003D21C0;
        menu_quad_add(x + 0x20, y - 16, -0x57D8, 0x40, 0x20, r->x, r->y, r->w, r->h, 0xA0, 0, 3);
        menu_part_draw_depth_alpha(&D_003D21CC, x + 0x60, y, -0x57D8, 0xA0);
        break;
    case 9:
        menu_part_draw(&D_003D1B88, x, y);
        break;
    }
}

/* 0x334E00 */
void display_setting_cursor_task(void *t) {
    R_302AE0 *r;
    s32 y = g_menu_cursor * 32 + 0xA0;
    if (g_menu_cursor == 7) {
        menu_part_draw_depth(&D_003D1CC0, 0x1E0, 0x190, -0x57D7);
        r = (R_302AE0 *)(s32)&D_003D1CCC;
        menu_quad_add(0x200, 0x190 - 16, -0x57D7, 0x40, 0x20, r->x, r->y, r->w, r->h, 255, 0, 1);
        menu_part_draw_depth(&D_003D1CD8, 0x240, 0x190, -0x57D7);
    } else {
        menu_part_draw_depth(&D_003D1E04, 0x30, y, -0x57D7);
        r = (R_302AE0 *)(s32)&D_003D1E10;
        menu_quad_add(0x50, y - 16, -0x57D7, 0xE8, 0x20, r->x, r->y, r->w, r->h, 255, 0, 3);
        menu_part_draw_depth(&D_003D1E1C, 0x138, y, -0x57D7);
    }
    if (g_menu_step >= 3) {
        task_end(t);
    }
}

/* 0x334F60 */
void records_menu(void) {
    s32 k;
    switch (g_menu_step) {
    case 0:
        menu_screen_begin();
        g_menu_cursor = main_menu_row;
        g_menu_step++;
        break;
    case 1:
        if ((g_menu_frames & 3) == 0 && g_menu_items_in < 7) {
            switch (g_menu_items_in) {
            case 0:
                g_menu_items_in++;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                menu_item_slide_in(records_menu_item_task, 0, g_menu_items_in, -0x120, g_menu_items_in * 32 + 0xC0, 0x20);
                g_menu_items_in++;
                break;
            case 6:
                menu_item_slide_in_last(records_menu_item_task, 1, 6, 0x280, 0x190, 0x1E0);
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
        g_menu_cursor = menu_cursor_up_down(g_menu_cursor, 6);
        if (menu_button_pressed(0x2000, 3)) {
            g_menu_step = 3;
            if (g_menu_cursor == 5) {
                g_menu_step = 4;
            }
            g_menu_flags = 0;
        } else if (menu_button_pressed(0x4000, 3)) {
            g_menu_step = 4;
            g_menu_flags = 0;
        }
        break;
    case 3:
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            task_set(ranking_screen);
            g_menu_which = D_003D2288[g_menu_cursor];
            g_menu_step = 0;
            main_menu_row = 0;
        }
        break;
    case 4:
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            task_set(option_menu);
            g_menu_which = 1;
            main_menu_row = 5;
            main_menu_column = 0;
            g_menu_step = 0;
        }
        break;
    }
}
