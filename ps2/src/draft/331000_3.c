/* 0x331000-0x331FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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
} W_3303D0;
typedef struct {
    s8 a[16];
    W_3303D0 *w;
} K_3303D0;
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

extern R_330D40 D_003D1A60[];
extern R_330D40 D_003D1AC0;
extern R_330D40 D_003D1ACC;
extern R_330D40 D_003D1AD8;
extern R_330D40 D_003D1AE4;
extern R_330D40 D_003D1AF0;
extern R_330D40 D_003D1AFC;
extern s32 g_menu_items_in;
extern s32 g_menu_frames;
extern s32 g_menu_cursor;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404648[];
extern s8 g_options_game;
extern s8 D_009CB271;
extern s8 D_009CB272;
extern s8 D_009CB273;
extern s8 D_009CB274;
extern s8 D_009CB275;
extern s8 D_009CB276;
extern s8 D_009CB277;
extern s8 D_009CB278;
extern s8 D_009CB279;
extern s8 D_009CB27A;
extern u8 g_menu_flags;
extern u8 g_menu_step;
extern u8 g_menu_which;

extern K_331CA0 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern s32 pads_pressed(s32, s32, s32);
extern s8 menu_cursor_up_down(s8, s32);
extern s8 menu_cursor_left_right(s8, s32);
extern void sound_play(s32, s32);
extern void menu_part_draw(R_330D40 *, s32, s32);
extern void menu_part_draw_alpha(R_330D40 *, s32, s32, s32);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_screen_begin(void);
extern void menu_item_slide_in(void (*)(void), s8, s8, s16, s32, s32);
extern void menu_item_slide_in_last(void (*)(void), s8, s8, s16, s32, s32);
extern void menu_item_move(void *);
extern void option_menu(void);
extern void option_menu_item_task(K_3303D0 *);
extern void game_setting_menu(void);
extern void game_setting_item_task(void);
extern void game_setting_cursor_task(void);
extern void game_setting_defaults(void);
extern void task_set(void (*)(void));

#ifdef KOFXI_PORT
extern void port_option_name(int, int);     /* port/src/mainmenu.c: PC SETTING, where SAVE & LOAD was */
#define NAME(id, x, y) ((id) == 6 ? port_option_name(x, y) : menu_part_draw(&D_003D1A60[id], x, y))
#else
#define NAME(id, x, y) menu_part_draw(&D_003D1A60[id], x, y)
#endif

/* 0x331AE0 */
void option_menu_item_task(K_3303D0 *t) {
    W_3303D0 *w;
    R_330D40 *r;
    s32 x, y, n;
    menu_item_move(t);
    w = t->w;
    x = w->x;
    y = w->y;
    n = 0xC0;
    if (w->id == 7) {
        n = 0x40;
    }
    if (main_menu_row == w->id) {
        menu_part_draw(&D_003D1AE4, x, y);
        r = (R_330D40 *)(s32)&D_003D1AF0;
        menu_quad_add(x + 0x20, y - 16, -0x57CD, n, 0x20, r->x, r->y, r->w, r->h, 0xFF, 0, 1);
        menu_part_draw(&D_003D1AFC, x + 0x20 + n, y);
        NAME(w->id, x, y);
    } else {
        menu_part_draw_alpha(&D_003D1AC0, x, y, 0xA0);
        r = (R_330D40 *)(s32)&D_003D1ACC;
        menu_quad_add(x + 0x20, y - 16, -0x57CD, n, 0x20, r->x, r->y, r->w, r->h, 0xA0, 0, 1);
        menu_part_draw_alpha(&D_003D1AD8, x + 0x20 + n, y, 0xA0);
        NAME(w->id, x, y);
    }
}

/* 0x331CA0 */
void game_setting_menu(void) {
    s16 e;
    switch (g_menu_step) {
    case 0:
        menu_screen_begin();
        g_menu_cursor = main_menu_row;
        g_menu_step++;
        break;
    case 1:
        if ((g_menu_frames & 1) == 0 && g_menu_items_in < 11) {
            switch (g_menu_items_in) {
            case 0:
                menu_item_slide_in(game_setting_item_task, 1, 0, 0x280, 0x30, 0x160);
                g_menu_items_in++;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                menu_item_slide_in(game_setting_item_task, 0, g_menu_items_in, -0x200, (g_menu_items_in - 1) * 32 + 0x50, 0x160);
                g_menu_items_in++;
                break;
            case 7:
                menu_item_slide_in(game_setting_item_task, 0, g_menu_items_in, -0x200, 0x120, 0x160);
                g_menu_items_in++;
                break;
            case 8:
                menu_item_slide_in(game_setting_item_task, 0, g_menu_items_in, -0x200, 0x150, 0x160);
                g_menu_items_in++;
                break;
            case 9:
                menu_item_slide_in_last(game_setting_item_task, 0, g_menu_items_in, -0x200, 0x190, 0xC0);
                g_menu_items_in++;
                break;
            case 10:
                menu_item_slide_in(game_setting_item_task, 1, 10, 0x280, 0x190, 0x1E0);
                g_menu_items_in++;
                break;
            }
        }
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            g_menu_step++;
            task_start(game_setting_cursor_task, D_00404648, 0, 0, 0);
        }
        g_menu_frames++;
        break;
    case 2:
        e = pads_pressed(2, 0, 0);
        g_menu_cursor = menu_cursor_up_down(g_menu_cursor, 12);
        switch (g_menu_cursor) {
        case 0:
            g_options_game = menu_cursor_left_right(g_options_game, 2);
            break;
        case 1:
            D_009CB271 = menu_cursor_left_right(D_009CB271, 8);
            break;
        case 2:
            D_009CB272 = menu_cursor_left_right(D_009CB272, 6);
            break;
        case 3:
            D_009CB274 = menu_cursor_left_right(D_009CB274, 3);
            break;
        case 4:
            D_009CB273 = menu_cursor_left_right(D_009CB273, 2);
            break;
        case 5:
            D_009CB275 = menu_cursor_left_right(D_009CB275, 8);
            break;
        case 6:
            D_009CB276 = menu_cursor_left_right(D_009CB276, 8);
            break;
        case 7:
            D_009CB277 = menu_cursor_left_right(D_009CB277, 2);
            break;
        case 8:
            D_009CB278 = menu_cursor_left_right(D_009CB278, 2);
            break;
        case 9:
            D_009CB279 = menu_cursor_left_right(D_009CB279, 2);
            break;
        case 10:
            D_009CB27A = menu_cursor_left_right(D_009CB27A, 2);
            break;
        }
        if (e & 1) {
            game_setting_defaults();
            main_menu_column = 0;
            sound_play(0x126, 0);
        } else if (((e & 0x2000) && g_menu_cursor == 11) || (e & 0x4000)) {
            if (e & 0x2000) {
                sound_play(0x126, 0);
            } else {
                sound_play(0x13E, 0);
            }
            g_menu_step++;
            g_menu_flags = 0;
        }
        break;
    case 3:
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            g_menu_step++;
        }
        break;
    case 4:
        task_set(option_menu);
        g_menu_which = 1;
        g_menu_step = 0;
        main_menu_row = 0;
        main_menu_column = 0;
        break;
    }
}
