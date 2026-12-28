/* 0x334000-0x334FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
} R_302AE0;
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
    s8 q[0x60];
    u8 b;
} G_3342D0;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
    u8 z2[3];
} R_334C10;

extern G_3342D0 *g_colorset;
extern R_302AE0 D_003D1CC0;
extern R_302AE0 D_003D1CCC;
extern R_302AE0 D_003D1CD8;
extern R_302AE0 D_003D1E04;
extern R_302AE0 D_003D1E10;
extern R_302AE0 D_003D1E1C;
extern R_334C10 D_003D1B10[];
extern R_334C10 D_003D2160;
extern R_334C10 D_003D216C;
extern s32 g_menu_items_in;
extern s32 g_menu_frames;
extern s32 g_menu_cursor;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404648[];
extern s8 g_options_display;
extern s8 D_009CB281;
extern s8 D_009CB282;
extern s8 g_screen_x;
extern s8 g_screen_y;
extern s8 D_009CB285;
extern s8 D_009CB286;
extern u8 D_003D1E58[];
extern u8 g_menu_flags;
extern u8 g_menu_step;
extern u8 g_menu_which;

extern K_331CA0 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern s32 pads_pressed(s32, s32, s32);
extern s32 menu_number_edit(s32, s32);
extern s32 rand(void);
extern s8 menu_cursor_up_down(s8, s32);
extern s8 menu_cursor_left_right(s8, s32);
extern void sound_play(s32, s32);
extern void task_end(void *);
extern void screen_memory_layout(s32);
extern void character_setting_files_load(void);
extern void colorset_character_load(s32);
extern void colorset_open(void);
extern void colorset_presets_to_screen(void);
extern void menu_part_draw(R_334C10 *, s32, s32);
extern void menu_part_draw_depth(R_302AE0 *, s32, s32, s32);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_screen_begin(void);
extern void menu_item_slide_in(void (*)(void), s8, s8, s16, s32, s32);
extern void menu_item_slide_in_last(void (*)(void), s8, s8, s16, s32, s32);
extern void option_menu(void);
extern void sound_setting_cursor_task(void *);
extern void display_setting_menu(void);
extern void display_setting_item_task(void);
extern void display_setting_number_draw(s8, s32, u32);
extern void display_setting_cursor_task(void);
extern void display_setting_defaults(void);
extern void task_set(void (*)(void));

static inline void two_334C10(s32 n, s32 x, s32 y) {
    menu_part_draw(&D_003D1B10[D_003D1E58[n / 10]], x + 0x20, y);
    menu_part_draw(&D_003D1B10[D_003D1E58[n % 10]], x + 0x38, y);
}

/* 0x334170 */
void sound_setting_cursor_task(void *t) {
    R_302AE0 *r;
    s32 y = g_menu_cursor * 32 + 0x90;
    if (g_menu_cursor == 5) {
        menu_part_draw_depth(&D_003D1CC0, 0x1E0, 0x190, -0x57D7);
        r = (R_302AE0 *)(s32)&D_003D1CCC;
        menu_quad_add(0x200, 0x190 - 16, -0x57D7, 0x40, 0x20, r->x, r->y, r->w, r->h, 255, 0, 1);
        menu_part_draw_depth(&D_003D1CD8, 0x240, 0x190, -0x57D7);
    } else {
        menu_part_draw_depth(&D_003D1E04, 0x80, y, -0x57D7);
        r = (R_302AE0 *)(s32)&D_003D1E10;
        menu_quad_add(0xA0, y - 16, -0x57D7, 0x140, 0x20, r->x, r->y, r->w, r->h, 255, 0, 3);
        menu_part_draw_depth(&D_003D1E1C, 0x1E0, y, -0x57D7);
    }
    if (g_menu_step >= 3) {
        task_end(t);
    }
}

/* 0x3342D0 */
void display_setting_menu(void) {
    s16 e;
    switch (g_menu_step) {
    case 0:
        menu_screen_begin();
        g_menu_cursor = 0;
        g_menu_step++;
        screen_memory_layout(1);
        character_setting_files_load();
        g_colorset->a = rand() % 32;
        g_colorset->b = 0;
        colorset_open();
        colorset_character_load(g_colorset->a);
        colorset_presets_to_screen();
        break;
    case 1:
        if ((g_menu_frames & 3) == 0 && g_menu_items_in < 11) {
            switch (g_menu_items_in) {
            case 0:
                menu_item_slide_in(display_setting_item_task, 1, 0, 0x280, 0x30, 0x168);
                g_menu_items_in++;
                break;
            case 1:
                menu_item_slide_in(display_setting_item_task, 1, 1, 0x280, 0x60, 0x158);
                g_menu_items_in++;
                break;
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                menu_item_slide_in(display_setting_item_task, 0, g_menu_items_in, -0x160, (g_menu_items_in - 2) * 32 + 0xA0, 0xC8);
                g_menu_items_in++;
                break;
            case 9:
                menu_item_slide_in_last(display_setting_item_task, 0, 9, -0x160, 0x190, 0xC8);
                g_menu_items_in++;
                break;
            case 10:
                menu_item_slide_in(display_setting_item_task, 1, 10, 0x280, 0x190, 0x1E0);
                g_menu_items_in++;
                break;
            }
        }
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            g_menu_step++;
            g_menu_flags = 0;
            task_start(display_setting_cursor_task, D_00404648, 0, 0, 0);
        }
        g_menu_frames++;
        break;
    case 2:
        e = pads_pressed(2, 0, 0);
        g_menu_cursor = menu_cursor_up_down(g_menu_cursor, 8);
        switch (g_menu_cursor) {
        case 0:
            g_options_display = menu_cursor_left_right(g_options_display, 2);
            break;
        case 1:
            main_menu_column = g_screen_x + 0x18;
            main_menu_column = menu_number_edit(main_menu_column, 0x30);
            g_screen_x = main_menu_column - 0x18;
            break;
        case 2:
            main_menu_column = g_screen_y + 0x18;
            main_menu_column = menu_number_edit(main_menu_column, 0x30);
            g_screen_y = main_menu_column - 0x18;
            break;
        case 3:
            D_009CB282 = menu_cursor_left_right(D_009CB282, 2);
            break;
        case 4:
            D_009CB281 = menu_cursor_left_right(D_009CB281, 6);
            break;
        case 5:
            D_009CB285 = menu_cursor_left_right(D_009CB285, 2);
            break;
        case 6:
            D_009CB286 = menu_cursor_left_right(D_009CB286, 3);
            break;
        }
        if (e & 1) {
            display_setting_defaults();
            sound_play(0x126, 0);
        }
        if (((e & 0x2000) && g_menu_cursor == 7) || (e & 0x4000)) {
            if (e & 0x2000) {
                sound_play(0x126, 0);
            } else {
                sound_play(0x13E, 0);
            }
            g_menu_step++;
        }
        break;
    case 3:
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            task_set(option_menu);
            g_menu_which = 1;
            main_menu_row = 3;
            main_menu_column = 0;
            g_menu_step = 0;
        }
        break;
    }
}

/* 0x334C10 */
void display_setting_number_draw(s8 k, s32 x, u32 y) {
    if (k == 0) {
        two_334C10(0, x, y);
    } else if (k > 0) {
        menu_part_draw(&D_003D2160, x, y);
        two_334C10(k, x, y);
    } else {
        menu_part_draw(&D_003D216C, x, y);
        two_334C10(-k, x, y);
    }
}
