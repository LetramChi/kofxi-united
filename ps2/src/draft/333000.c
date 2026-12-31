/* 0x333000-0x333FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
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
    s8 p[0x1C];
    s32 k;
} W_333180;
typedef struct {
    s8 p[16];
    W_333180 *w;
} K_333180;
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

extern R_302AE0 D_003D204C;
extern R_302AE0 D_003D2058;
extern R_302AE0 D_003D2064;
extern R_302AE0 D_003D20A0;
extern R_302AE0 D_003D20AC;
extern R_302AE0 D_003D20B8;
extern s32 g_menu_items_in;
extern s32 g_menu_frames;
extern s32 g_key_setting_cursors[];
extern s32 g_menu_cursor;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404648[];
extern s8 g_options_sound;
extern s8 g_music_arranged;
extern s8 g_music_volume;
extern u8 g_menu_flags;
extern u8 g_menu_step;
extern u8 g_menu_which;

extern K_331CA0 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern s32 pads_pressed(s32, s32, s32);
extern s32 menu_button_held(s32, s32);
extern s8 menu_cursor_up_down(s8, s32);
extern s8 menu_cursor_left_right(s8, s32);
extern void sound_test_music_play(s32);
extern void music_stop(void);
extern void sound_play(s32, s32);
extern void task_end(K_333180 *);
extern void menu_part_draw_depth(R_302AE0 *, s32, s32, s32);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_screen_begin(void);
extern void menu_item_slide_in(void (*)(void), s8, s8, s16, s32, s32);
extern void menu_item_slide_in_last(void (*)(void), s8, s8, s16, s32, s32);
extern void option_menu(void);
extern void key_setting_cursor_task(K_333180 *);
extern void sound_setting_menu(void);
extern void sound_setting_item_task(void);
extern void sound_setting_cursor_task(void);
extern void music_volume_edit(void);
extern void sound_setting_defaults(void);
extern void task_set(void (*)(void));

#ifdef KOFXI_PORT       /* port/src/unlock.c: the volumes and the music are F1's */
extern void port_music_turn(void);
extern void port_volume_turn(int);
extern void port_sound_defaults(void);
extern void port_sound_done(void);
#endif

/* 0x333180 */
void key_setting_cursor_task(K_333180 *t) {
    R_302AE0 *r;
    s32 x = t->w->k ? 0x154 : 0x54;
    s32 y = g_key_setting_cursors[t->w->k] * 32 + 0x6F;
    if (g_key_setting_cursors[t->w->k] == 9) {
        menu_part_draw_depth(&D_003D204C, 0x1E0, 0x190, -0x57D7);
        r = (R_302AE0 *)(s32)&D_003D2058;
        menu_quad_add(0x200, 0x190 - 16, -0x57D7, 0x40, 0x20, r->x, r->y, r->w, r->h, 255, 0, 1);
        menu_part_draw_depth(&D_003D2064, 0x240, 0x190, -0x57D7);
    } else {
        menu_part_draw_depth(&D_003D20A0, x, y, -0x57D7);
        r = (R_302AE0 *)(s32)&D_003D20AC;
        menu_quad_add(x + 0x20, y - 16, -0x57D7, 0xB0, 0x20, r->x, r->y, r->w, r->h, 255, 0, 1);
        menu_part_draw_depth(&D_003D20B8, x + 0xD0, y, -0x57D7);
    }
    if (g_menu_step >= 3) {
        task_end(t);
    }
}

/* 0x333930 */
void sound_setting_menu(void) {
    s16 e;
    switch (g_menu_step) {
    case 0:
        menu_screen_begin();
        g_menu_cursor = main_menu_row;
        g_menu_step++;
        break;
    case 1:
        if ((g_menu_frames & 3) == 0 && g_menu_items_in < 8) {
            switch (g_menu_items_in) {
            case 0:
                menu_item_slide_in(sound_setting_item_task, 1, 0, 0x280, 0x40, 0x160);
                g_menu_items_in++;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                menu_item_slide_in(sound_setting_item_task, 0, g_menu_items_in, -0x200, (g_menu_items_in - 1) * 32 + 0x90, 0x12C);
                g_menu_items_in++;
                break;
            case 6:
                menu_item_slide_in_last(sound_setting_item_task, 0, 6, -0x200, 0x190, 0xC0);
                g_menu_items_in++;
                break;
            case 7:
                menu_item_slide_in(sound_setting_item_task, 1, 7, 0x280, 0x190, 0x1E0);
                g_menu_items_in++;
                break;
            }
        }
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            g_menu_step++;
            g_menu_flags = 0;
            task_start(sound_setting_cursor_task, D_00404648, 0, 0, 0);
        }
        g_menu_frames++;
        break;
    case 2:
        e = pads_pressed(2, 0, 0);
        g_menu_cursor = menu_cursor_up_down(g_menu_cursor, 6);
        switch (g_menu_cursor) {
        case 0:
            g_options_sound = menu_cursor_left_right(g_options_sound, 2);
            break;
        case 1:
#ifdef KOFXI_PORT
            port_music_turn();
#else
            g_music_arranged = menu_cursor_left_right(g_music_arranged, 2);
#endif
            break;
        case 2:
#ifdef KOFXI_PORT
            port_volume_turn(0);
#else
            g_music_volume = menu_cursor_left_right(g_music_volume, 8);
#endif
            break;
        case 3:
#ifdef KOFXI_PORT
            port_volume_turn(1);
#else
            music_volume_edit();
#endif
            break;
        case 4:
            main_menu_column = menu_cursor_left_right(main_menu_column, 0x2F);
            if (menu_button_held(0x2000, 3)) {
#ifdef KOFXI_PORT
                music_stop();           /* the menu's is playing */
#endif
                sound_test_music_play(main_menu_column);
            }
            break;
        }
        if (e & 1) {
            sound_setting_defaults();
#ifdef KOFXI_PORT
            port_sound_defaults();
#endif
            main_menu_column = 0;
            sound_play(0x126, 0);
        } else if (((e & 0x2000) && g_menu_cursor == 5) || (e & 0x4000)) {
            if (e & 0x2000) {
                sound_play(0x126, 0);
            } else {
                sound_play(0x13E, 0);
            }
            music_stop();
#ifdef KOFXI_PORT
            port_sound_done();
#endif
            g_menu_step++;
        }
        break;
    case 3:
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            task_set(option_menu);
            g_menu_which = 1;
            main_menu_row = 2;
            main_menu_column = 0;
            g_menu_step = 0;
        }
        break;
    }
}
