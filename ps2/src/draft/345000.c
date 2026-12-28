/* 0x345000-0x345FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[8];
    s8 name[0x100];
    s8 title[0x138];
} R_344D70;
typedef struct {
    s8 a[0x100];
    s8 b[0x1240];
} S2_344D70;

extern R_344D70 *D_003D3F80;
extern R_344D70 *D_003D3FC0;
extern R_344D70 *D_003D4000;
extern S2_344D70 *D_003D4040;
extern s32 D_01DE42E0[];
extern s32 D_01DE42F8;
extern s32 D_01DE42FC;
extern s32 D_01DE4300;
extern s32 g_network_cursor;
extern s32 g_task_shared;
extern s8 *g_network_interface;
extern s8 D_004050A0[];
extern u16 *D_003D4048;
extern u16 *D_003D4050;
extern u16 *D_003D4058;
extern u16 g_task_count;
extern void (*next_task)(void);

extern s32 func_001A80E8(void);
extern s32 func_00221A58(s8 *);
extern s32 strcmp(s8 *, s8 *);
extern u16 pads_pressed(s32, s32, s32);
extern u8 menu_cursor_left_right_wrap(u8, u8, u16);
extern void sound_play(s32, s32);
extern void task_set_with_next(void (*)(void), void (*)(void));
extern void network_message_picture_load(s32);
extern void func_001A8108(s32 *);
extern void func_001A8968(s8 *);
extern void network_draw_task_set(void (*)(void), s32);
extern void glyphs_from_ascii(u16 *, s8 *);
extern void glyphs_from_utf8(u16 *, s8 *);
extern void network_slide_in_then(void (*)(void));
extern void network_slide_out_then(void (*)(void));
extern void network_message_ask(void);
extern void network_top_menu_open_slide(void);
extern void network_button_then_next(void);
extern void network_message_60_frames(void);
extern void network_title_shorten(u16 *);
extern void network_settings_question_start(void);
extern void network_settings_pick_show(void);
extern void network_settings_pick_change(void);
extern void network_settings_pick(void);
extern void network_settings_pick_check(void);
extern void network_card_error_find(void);
extern void network_format_ask(void);
extern void network_format_start(void);
extern void network_format_poll(void);
extern void network_settings_library_wait(void);
extern void network_interface_state(void);
extern void sceMcGetInfo(s32, s32, s32 *, s32 *, s32 *);
extern void sceMcSync(s32, s32, s32 *);
extern void task_set_next(void (*)(void));

/* 0x345020 */
void network_settings_pick_show(void) {
    s32 i;
    glyphs_from_ascii(D_003D4048, D_003D3F80[g_network_cursor].title);
    network_title_shorten(D_003D4048);
    for (i = 0; i < D_01DE42FC; i++) {
        if (strcmp(D_003D3FC0[i].name, D_003D4040[g_network_cursor].a) == 0) {
            break;
        }
    }
    if (i < D_01DE42FC) {
        glyphs_from_utf8(D_003D4050, D_003D3FC0[i].title);
        network_title_shorten(D_003D4050);
    } else {
        D_003D4050[0] = 0xFFFF;
    }
    for (i = 0; i < D_01DE4300; i++) {
        if (strcmp(D_003D4000[i].name, D_003D4040[g_network_cursor].b) == 0) {
            break;
        }
    }
    if (i < D_01DE4300) {
        glyphs_from_ascii(D_003D4058, D_003D4000[i].title);
        network_title_shorten(D_003D4058);
    } else {
        D_003D4058[0] = 0xFFFF;
    }
    network_slide_in_then(network_settings_pick);
}

/* 0x345220 */
void network_settings_pick_change(void) {
    s32 i;
    glyphs_from_ascii(D_003D4048, D_003D3F80[g_network_cursor].title);
    network_title_shorten(D_003D4048);
    for (i = 0; i < D_01DE42FC; i++) {
        if (strcmp(D_003D3FC0[i].name, D_003D4040[g_network_cursor].a) == 0) {
            break;
        }
    }
    if (i < D_01DE42FC) {
        glyphs_from_utf8(D_003D4050, D_003D3FC0[i].title);
        network_title_shorten(D_003D4050);
    } else {
        D_003D4050[0] = 0xFFFF;
    }
    for (i = 0; i < D_01DE4300; i++) {
        if (strcmp(D_003D4000[i].name, D_003D4040[g_network_cursor].b) == 0) {
            break;
        }
    }
    if (i < D_01DE4300) {
        glyphs_from_ascii(D_003D4058, D_003D4000[i].title);
        network_title_shorten(D_003D4058);
    } else {
        D_003D4058[0] = 0xFFFF;
    }
    task_set_next(network_settings_pick);
    network_settings_pick();
}

/* 0x345420 */
void network_settings_pick(void) {
    s32 old = g_network_cursor;
    u16 k = pads_pressed(3, 2, 0);
    if (k & 0x2000) {
        sound_play(0x126, 0);
        network_slide_out_then(network_settings_pick_check);
        return;
    }
    if (k & 0x4000) {
        sound_play(0x13E, 0);
        network_slide_out_then(network_top_menu_open_slide);
    } else {
        g_network_cursor = menu_cursor_left_right_wrap(D_01DE42F8, g_network_cursor, k);
        while (D_01DE42E0[g_network_cursor]) {
            if (old == g_network_cursor) {
                g_network_cursor++;
            }
            g_network_cursor = menu_cursor_left_right_wrap(D_01DE42F8, g_network_cursor, k);
        }
        if (g_network_cursor != old) {
            task_set_next(network_settings_pick_change);
        }
    }
}

/* 0x345690 */
void network_card_error_find(void) {
    s32 type, fmt, r;
    s32 n = 0;
    u16 say = g_task_count;
    while (1) {
        sceMcGetInfo(0, 0, &type, 0, &fmt);
        sceMcSync(0, 0, &r);
        switch (r) {
        case -1:
            say = 0x35;
            break;
        case 0:
        case -2:
            if (type == 2) {
                if (fmt == 0) {
                    n++;
                    if (n < 5) {
                        continue;
                    }
                }
                break;
            }
        default:
            say = 0x25;
            break;
        }
        break;
    }
    network_message_picture_load(say);
    network_draw_task_set(network_message_ask, 1);
    task_set_with_next(network_button_then_next, network_settings_question_start);
}

/* 0x345970 */
void network_format_start(void) {
    s32 type, fmt, r;
    sceMcGetInfo(0, 0, &type, 0, &fmt);
    sceMcSync(0, 0, &r);
    if (type != 2 || r == -1) {
        network_message_picture_load(0x39);
        network_draw_task_set(network_message_ask, 1);
        task_set_with_next(network_button_then_next, network_settings_question_start);
    } else {
        network_message_picture_load(0x32);
        network_draw_task_set(network_message_ask, 1);
        func_001A8968(D_004050A0);
        task_set_next(network_format_poll);
    }
}

/* 0x345A40 */
void network_format_poll(void) {
    s32 b[0xC4];
    if (func_001A80E8()) {
        return;
    }
    func_001A8108(b);
    if (b[0] < 0) {
        network_message_picture_load(0x33);
        network_draw_task_set(network_message_ask, 1);
        task_set_with_next(network_button_then_next, network_settings_question_start);
    } else {
        network_message_picture_load(0x34);
        network_draw_task_set(network_message_ask, 1);
        task_set_with_next(network_message_60_frames, network_settings_question_start);
    }
}

/* 0x345B20 */
void network_settings_library_wait(void) {
    s32 b[0xC4];
    if (func_001A80E8()) {
        return;
    }
    func_001A8108(b);
    if (b[0] < 0) {
        switch (b[0]) {
        case -15:
            g_task_count = 0x2E;
            task_set_with_next(network_format_ask, network_top_menu_open_slide);
            break;
        case -1:
        case -14:
            g_task_count = 0x30;
            task_set_with_next(network_format_ask, network_top_menu_open_slide);
            break;
        case -100:
            g_task_count = 0x24;
            task_set_with_next(network_card_error_find, network_top_menu_open_slide);
            break;
        case -21:
            g_task_shared = 0;
            task_set_next(next_task);
            break;
        case -9:
        case -10:
        case -11:
            g_task_count = 0x37;
            task_set_with_next(network_card_error_find, network_top_menu_open_slide);
            break;
        case -8:
            g_task_count = 0x37;
            task_set_with_next(network_card_error_find, network_top_menu_open_slide);
            break;
        default:
            g_task_count = 0x35;
            task_set_with_next(network_card_error_find, network_top_menu_open_slide);
            break;
        }
    } else {
        g_task_shared = b[0];
        task_set_next(next_task);
    }
}

/* 0x345DF0 */
void network_interface_state(void) {
    func_00221A58(g_network_interface);
}
