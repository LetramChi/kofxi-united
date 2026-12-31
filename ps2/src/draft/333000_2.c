/* 0x333000-0x333FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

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
    u16 k[6];
} K_1A21D0;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
    s8 p[3];
} R_330D40;

extern K_1A21D0 pads[];
extern R_330D40 D_003D1B10[];
extern R_330D40 D_003D1CE4;
extern R_330D40 D_003D1CF0;
extern R_330D40 D_003D1CFC;
extern s32 g_menu_items_in;
extern s32 g_menu_frames;
extern s32 g_key_setting_cursors[];
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404650[];
extern u8 D_0035E068;
extern u8 D_003D1E58[];
extern u8 D_003D1E68[];
extern u8 g_options_sound;
extern u8 g_music_arranged;
extern u8 g_music_volume;
extern u8 g_effects_volume;
extern u8 g_menu_flags;
extern u8 g_menu_step;
extern u8 game_mode;
extern u8 key_setting_1p[][9];

extern K_331CA0 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern s32 menu_button_alone_of(s32, s8);
extern s8 menu_cursor_up_down_of(s8, s32, s8);
extern s8 menu_cursor_left_right_of(s8, s32, s8);
extern void sound_play(s32, s32);
extern void key_setting_default(u8);
extern void vibration_start(u8, s32);
extern void vibration_stop(void);
extern void menu_page_load(s32, s32);
extern void menu_part_draw(R_330D40 *, s32, s32);
extern void menu_part_draw_depth_alpha(R_330D40 *, s32, s32, s32, s32);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void pause_function_set(void (*)(void));
extern void pause_menu_reopen(void);
extern void menu_item_move(void *);
extern void menu_state_clear(void);
extern void key_setting_item_task(void);
extern void key_setting_cursor_task(void);
extern void key_setting_menu_from_pause(void);
extern void sound_setting_item_task(K_331CA0 *);
extern void pause_item_slide_in(void (*)(void), s32, s32, s32, s32, s32);
extern void pause_item_slide_in_last(void (*)(void), s32, s32, s32, s32, s32);
extern void pause_menu_practice(void);
extern void practice_setting_open(void);

/* 0x333300 */
void key_setting_menu_from_pause(void) {
    u16 i;
    u16 e;
    switch (g_menu_step) {
    case 0:
        if (game_mode != 8) {
            menu_page_load(0, 5);
        } else {
            menu_page_load(0, 4);
        }
        g_key_setting_cursors[1] = 0;
        g_key_setting_cursors[0] = 0;
        menu_state_clear();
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
                pause_item_slide_in(key_setting_item_task, 1, 0, 0x280, 0x30, 0x160);
                g_menu_items_in++;
                break;
            case 11:
                pause_item_slide_in_last(key_setting_item_task, 0, 11, -0x200, 0x190, 0xC0);
                g_menu_items_in++;
                break;
            case 12:
                pause_item_slide_in(key_setting_item_task, 1, 12, 0x280, 0x190, 0x1E0);
                g_menu_items_in++;
                break;
            }
        }
        if (g_menu_frames > 0x32) {
            g_menu_step++;
            g_menu_flags = 0;
            for (i = 0; i < 2; i++) {
                K_331CA0 *k = task_start(key_setting_cursor_task, D_00404650, 0, 0x34, 0);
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
            if ((menu_button_alone_of(0x2000, i + 1) && g_key_setting_cursors[i] == 9) || menu_button_alone_of(0x4000, i + 1)) {
                if (menu_button_alone_of(0x2000, i + 1) && g_key_setting_cursors[i] == 9) {
                    sound_play(0x126, 0);
                } else {
                    sound_play(0x13E, 0);
                }
                vibration_stop();
                menu_state_clear();
                g_menu_step = 9;
            }
        }
        break;
    case 9:
        if (g_menu_frames++ > 0x1E) {
            menu_state_clear();
            main_menu_row = 2;
            main_menu_column = 0;
            g_menu_step = 1;
            if (game_mode == 8) {
                practice_setting_open();
                pause_function_set(pause_menu_practice);
                menu_page_load(0, 3);
                menu_state_clear();
                g_menu_flags |= 1;
                g_menu_step = 1;
            } else {
                pause_function_set(pause_menu_reopen);
                g_menu_flags |= 1;
            }
        }
        break;
    }
}

#ifdef KOFXI_PORT       /* F1's volume, from 0 to 10: port/src/unlock.c */
extern int port_volume(int);
#define LEVEL(effects, own) \
    if (port_volume(effects) == 10) { \
        menu_part_draw(&b[D_003D1E58[1]], x + 0x20, y); \
        menu_part_draw(&b[D_003D1E58[0]], x + 0x34, y); \
    } else \
        menu_part_draw(&b[D_003D1E58[port_volume(effects)]], x + 0x20, y)
#else
#define LEVEL(effects, own) menu_part_draw(&b[D_003D1E58[own]], x + 0x20, y)
#endif

/* 0x333D60 */
void sound_setting_item_task(K_331CA0 *t) {
    R_330D40 *b;
    R_330D40 *r;
    s32 x, y;
    b = (R_330D40 *)(s32)D_003D1B10;
    menu_item_move(t);
    x = t->w->x;
    y = t->w->y;
    switch (t->w->id) {
    case 0:
        menu_part_draw(&b[42], x, y);
        break;
    case 1:
        menu_part_draw(&b[43], x - 0x80, y);
        menu_part_draw(&b[8], x, y);
        if (g_options_sound) {
            menu_part_draw(&b[47], x + 0x20, y);
        } else {
            menu_part_draw(&b[48], x + 0x20, y);
        }
        break;
    case 2:
        menu_part_draw(&b[49], x - 0x40, y);
        menu_part_draw(&b[8], x, y);
        if (g_music_arranged) {
            menu_part_draw(&b[50], x + 0x20, y);
        } else {
            menu_part_draw(&b[51], x + 0x20, y);
        }
        break;
    case 3:
        menu_part_draw(&b[44], x - 0xA0, y);
        menu_part_draw(&b[8], x, y);
        LEVEL(0, g_music_volume);
        break;
    case 4:
        menu_part_draw(&b[45], x - 0x80, y);
        menu_part_draw(&b[8], x, y);
        LEVEL(1, g_effects_volume);
        break;
    case 5:
        menu_part_draw(&b[46], x - 0xA0, y);
        menu_part_draw(&b[8], x, y);
        if (main_menu_column != D_0035E068) {
            menu_part_draw(&b[D_003D1E58[(main_menu_column + 1) / 10]], x + 0x20, y);
            menu_part_draw(&b[D_003D1E58[(main_menu_column + 1) % 10]], x + 0x34, y);
        } else {
            menu_part_draw(&b[D_003D1E68[(main_menu_column + 1) / 10]], x + 0x20, y);
            menu_part_draw(&b[D_003D1E68[(main_menu_column + 1) % 10]], x + 0x34, y);
        }
        break;
    case 7:
        menu_part_draw(&b[9], x, y);
        menu_part_draw_depth_alpha(&D_003D1CE4, x, y, -0x57D8, 0xA0);
        r = (R_330D40 *)(s32)&D_003D1CF0;
        menu_quad_add(x + 0x20, y - 16, -0x57D8, 0x40, 0x20, r->x, r->y, r->w, r->h, 0xA0, 0, 1);
        menu_part_draw_depth_alpha(&D_003D1CFC, x + 0x60, y, -0x57D8, 0xA0);
        break;
    case 6:
        menu_part_draw(&b[10], x, y);
        break;
    }
}
