/* 0x332000-0x332FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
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
    u16 u;
    u16 v;
    u16 w;
    u16 h;
    s32 k;
} TX_332800;
typedef struct {
    s32 x;
    s32 y;
} XY_332800;
typedef struct {
    u16 k[6];
} K_1A21D0;

extern K_1A21D0 pads[];
extern R_330D40 D_003D1B10[];
extern R_330D40 D_003D1CE4;
extern R_330D40 D_003D1CF0;
extern R_330D40 D_003D1CFC;
extern TX_332800 D_003D1CC0;
extern TX_332800 D_003D1CCC;
extern TX_332800 D_003D1CD8;
extern TX_332800 D_003D1E04;
extern TX_332800 D_003D1E10;
extern TX_332800 D_003D1E1C;
extern XY_332800 D_003D1E90[];
extern s32 g_menu_items_in;
extern s32 g_menu_frames;
extern s32 g_key_setting_cursors[];
extern s32 g_menu_cursor;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404648[];
extern u8 D_003D1E40[];
extern u8 D_003D1E48[];
extern u8 D_003D1E80[];
extern u8 D_003D1E88[];
extern u8 g_options_game;
extern u8 D_009CB271;
extern u8 D_009CB272;
extern u8 D_009CB273;
extern u8 D_009CB274;
extern u8 D_009CB275;
extern u8 D_009CB276;
extern u8 D_009CB277;
extern u8 D_009CB278;
extern u8 D_009CB279;
extern u8 D_009CB27A;
extern u8 g_menu_flags;
extern u8 g_menu_step;
extern u8 g_menu_which;
extern u8 key_setting_1p[][9];

extern K_331CA0 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern s8 menu_cursor_up_down_of(s8, s32, s8);
extern s8 menu_cursor_left_right_of(s8, s32, s8);
extern void sound_play(s32, s32);
extern void task_end(void *);
extern void key_setting_default(u8);
extern void vibration_start(u8, s32);
extern void vibration_stop(void);
extern void menu_part_draw(R_330D40 *, s32, s32);
extern void menu_part_draw_depth(TX_332800 *, s32, s32, s32);
extern void menu_part_draw_depth_alpha(R_330D40 *, s32, s32, s32, s32);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_screen_begin(void);
extern void menu_item_slide_in(void (*)(void), s8, s8, s16, s32, s32);
extern void menu_item_slide_in_last(void (*)(void), s8, s8, s16, s32, s32);
extern void menu_item_move(void *);
extern void option_menu(void);
extern void game_setting_item_task(K_331CA0 *);
extern void game_setting_cursor_task(void *);
extern void key_setting_menu(void);
extern void key_setting_item_task(void);
extern void key_setting_cursor_task(void);
extern void pause_item_slide_in(void (*)(void), s32, s32, s32, s32, s32);
extern void task_set(void (*)(void));

/* 0x3321E0 */
void game_setting_item_task(K_331CA0 *t) {
    R_330D40 *b;
    R_330D40 *r;
    s32 x, y;
    s32 y2;
    s32 x3;
    s32 x2;
    b = (R_330D40 *)(s32)D_003D1B10;
    menu_item_move(t);
    x = t->w->x;
    y = t->w->y;
    switch (t->w->id) {
    case 0:
        menu_part_draw(&b[0], x, y);
        break;
    case 1:
        menu_part_draw(&b[66], x - 0x88, y);
        menu_part_draw(&b[8], x, y);
        menu_part_draw(&b[D_003D1E88[g_options_game]], x + 0x20, y);
        break;
    case 2:
        menu_part_draw(&b[1], x - 0x88, y);
        menu_part_draw(&b[8], x, y);
        menu_part_draw(&b[D_003D1E48[D_009CB271]], x + 0x20, y);
        break;
    case 3:
        menu_part_draw(&b[2], x - 0x88, y);
        menu_part_draw(&b[8], x, y);
        switch (D_009CB272) {
        case 0:
            menu_part_draw(&b[32], x + 0x20, y);
            break;
        case 1:
            menu_part_draw(&b[31], x + 0x20, y);
            menu_part_draw(&b[32], x + 0x70, y);
            break;
        case 2:
            menu_part_draw(&b[34], x + 0x20, y);
            break;
        case 3:
            menu_part_draw(&b[31], x + 0x20, y);
            menu_part_draw(&b[33], x + 0x70, y);
            break;
        case 4:
            menu_part_draw(&b[33], x + 0x20, y);
            break;
        case 5:
            menu_part_draw(&b[60], x + 0x20, y);
            break;
        }
        break;
    case 4:
        menu_part_draw(&b[61], x - 0xC0, y);
        menu_part_draw(&b[8], x, y);
        menu_part_draw(&b[D_003D1E48[D_009CB274]], x + 0x20, y);
        break;
    case 5:
        menu_part_draw(&b[67], x - 0x100, y);
        menu_part_draw(&b[8], x, y);
        menu_part_draw(&b[D_003D1E80[D_009CB273]], x + 0x20, y);
        break;
    case 6:
        menu_part_draw(&b[3], x - 0xE0, y);
        x3 = x - 0x20;
        menu_part_draw(&b[6], x3, y);
        menu_part_draw(&b[8], x, y);
        x2 = x + 0x20;
        menu_part_draw(&b[D_003D1E48[D_009CB275]], x2, y);
        y2 = y + 0x18;
        menu_part_draw(&b[7], x3, y2);
        menu_part_draw(&b[8], x, y2);
        menu_part_draw(&b[D_003D1E48[D_009CB276]], x2, y2);
        break;
    case 7:
        menu_part_draw(&b[4], x - 0xE0, y);
        x3 = x - 0x20;
        menu_part_draw(&b[6], x3, y);
        menu_part_draw(&b[8], x, y);
        x2 = x + 0x20;
        menu_part_draw(&b[D_003D1E40[D_009CB277]], x2, y);
        y2 = y + 0x18;
        menu_part_draw(&b[7], x3, y2);
        menu_part_draw(&b[8], x, y2);
        menu_part_draw(&b[D_003D1E40[D_009CB278]], x2, y2);
        break;
    case 8:
        menu_part_draw(&b[5], x - 0xC0, y);
        x3 = x - 0x20;
        menu_part_draw(&b[6], x3, y);
        menu_part_draw(&b[8], x, y);
        x2 = x + 0x20;
        menu_part_draw(&b[D_003D1E40[D_009CB279]], x2, y);
        y2 = y + 0x18;
        menu_part_draw(&b[7], x3, y2);
        menu_part_draw(&b[8], x, y2);
        menu_part_draw(&b[D_003D1E40[D_009CB27A]], x2, y2);
        break;
    case 10:
        menu_part_draw(&b[9], x, y);
        menu_part_draw_depth_alpha(&D_003D1CE4, x, y, -0x57D8, 0xA0);
        r = (R_330D40 *)(s32)&D_003D1CF0;
        menu_quad_add(x + 0x20, y - 16, -0x57D8, 0x40, 0x20, r->x, r->y, r->w, r->h, 0xA0, 0, 1);
        menu_part_draw_depth_alpha(&D_003D1CFC, x + 0x60, y, -0x57D8, 0xA0);
        break;
    case 9:
        menu_part_draw(&b[10], x, y);
        break;
    }
}

/* 0x332800 */
void game_setting_cursor_task(void *t) {
    s32 x = (*(D_003D1E90 + g_menu_cursor)).x;
    s32 y = (*(g_menu_cursor + D_003D1E90)).y;
    if (g_menu_cursor == 11) {
        menu_part_draw_depth(&D_003D1CC0, x, y, -0x57D7);
        {
            TX_332800 *q = (TX_332800 *)(&D_003D1CCC);
            menu_quad_add(x + 0x20, y - 0x10, -0x57D7, 0x40, 0x20, q->u, q->v, q->w, q->h, 0xFF, 0, 1);
        }
        menu_part_draw_depth(&D_003D1CD8, x + 0x60, y, -0x57D7);
    } else {
        menu_part_draw_depth(&D_003D1E04, x, y, -0x57D7);
        {
            TX_332800 *q = (TX_332800 *)(&D_003D1E10);
            menu_quad_add(x + 0x20, y - 0x10, -0x57D7, 0x1C0, 0x20, q->u, q->v, q->w, q->h, 0xFF, 0, 3);
        }
        menu_part_draw_depth(&D_003D1E1C, x + 0x1E0, y, -0x57D7);
    }
    if (g_menu_step >= 3) {
        task_end(t);
    }
}

/* 0x332980 */
void key_setting_menu(void) {
    u16 i;
    u16 e;
    switch (g_menu_step) {
    case 0:
        menu_screen_begin();
        g_key_setting_cursors[1] = 0;
        g_key_setting_cursors[0] = 0;
        g_menu_step++;
        break;
    case 1:
        if ((g_menu_frames & 1) == 0 && g_menu_items_in < 13) {
            for (i = 0; i < 2; i++) {
                switch (g_menu_items_in) {
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                    task_start(key_setting_item_task, D_00404648, 0, 0x34, 0);
                    if (i == 0) {
                        pause_item_slide_in(key_setting_item_task, i, g_menu_items_in, -0xC0, (g_menu_items_in - 1) * 32 + 0x50, 0x60);
                    } else {
                        pause_item_slide_in(key_setting_item_task, i, g_menu_items_in, 0x280, (g_menu_items_in - 1) * 32 + 0x50, 0x160);
                        g_menu_items_in++;
                    }
                    break;
                case 0:
                    break;
                }
            }
            switch (g_menu_items_in) {
            case 0:
                menu_item_slide_in(key_setting_item_task, 1, 0, 0x280, 0x30, 0x160);
                g_menu_items_in++;
                break;
            case 11:
                menu_item_slide_in_last(key_setting_item_task, 0, 11, -0x200, 0x190, 0xC0);
                g_menu_items_in++;
                break;
            case 12:
                menu_item_slide_in(key_setting_item_task, 1, 12, 0x280, 0x190, 0x1E0);
                g_menu_items_in++;
                break;
            }
        }
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            g_menu_step++;
            g_menu_flags = 0;
            for (i = 0; i < 2; i++) {
                K_331CA0 *k = task_start(key_setting_cursor_task, D_00404648, 0, 0x34, 0);
                k->w->v1C = i;
            }
        }
        g_menu_frames++;
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            e = pads[i].k[1];
#ifdef KOFXI_PORT                       /* no VIBRATION, the 8: from the last button to EXIT */
            {
                s32 was = g_key_setting_cursors[i];
                g_key_setting_cursors[i] = menu_cursor_up_down_of(was, 10, i + 1);
                if (g_key_setting_cursors[i] == 8) {
                    g_key_setting_cursors[i] = was == 9 ? 7 : 9;
                }
            }
#else
            g_key_setting_cursors[i] = menu_cursor_up_down_of(g_key_setting_cursors[i], 10, i + 1);
#endif
            if (e & 1) {
                sound_play(0x126, 0);
                key_setting_default(i);
            } else if (g_key_setting_cursors[i] < 8) {
                key_setting_1p[i][g_key_setting_cursors[i]] = menu_cursor_left_right_of(key_setting_1p[i][g_key_setting_cursors[i]], 13, i + 1);
            } else if (g_key_setting_cursors[i] == 8) {
                if (e & 0xA0) {
                    key_setting_1p[i][8] = menu_cursor_left_right_of(key_setting_1p[i][8], 2, i + 1);
                    if (key_setting_1p[i][8]) {
                        vibration_start(i, 20);
                    }
                } else if (e & 0x2000) {
                    sound_play(0x125, 0);
                    key_setting_1p[i][8] ^= 1;
                    if (key_setting_1p[i][8]) {
                        vibration_start(i, 20);
                    }
                }
            }
            if (((e & 0x2000) && g_key_setting_cursors[i] == 9) || (e & 0x4000)) {
                vibration_stop();
                if (e & 0x2000) {
                    sound_play(0x126, 0);
                } else {
                    sound_play(0x13E, 0);
                }
                g_menu_step = 3;
            }
        }
        break;
    case 3:
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            task_set(option_menu);
            g_menu_which = 1;
            main_menu_row = 1;
            main_menu_column = 0;
            g_menu_step = 0;
        }
        break;
    }
}
