/* 0x339000-0x339FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
    u8 z2[3];
} R_334C10;
typedef struct {
    s32 x;
    s32 y;
} XY_332800;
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

extern R_334C10 D_003D2730;
extern R_334C10 D_003D273C;
extern R_334C10 D_003D2748;
extern R_334C10 D_003D2754;
extern R_334C10 D_003D2760;
extern R_334C10 D_003D276C;
extern XY_332800 D_003D2830[];
extern s32 D_01DDE8D0;
extern s32 D_01DDE8D8;
extern s32 g_question_answer;
extern s32 g_pause_cursor;
extern s8 D_00404B90[];
extern s8 D_00404D68;
extern s8 D_00404D70;
extern s8 D_00404D78;
extern s8 D_00404D80;
extern s8 D_00404D88;
extern s8 D_00404D90;
extern s8 D_00404DA0;
extern s8 D_00404DA8;
extern u8 g_practice_control;
extern u8 g_practice_dummy_action;
extern u8 D_009CB242;
extern u8 g_practice_counter;
extern u8 g_practice_life;
extern u8 D_009CB245;
extern u8 g_practice_gauges;
extern u8 D_009CB247;
extern u8 g_practice_teams;
extern u8 g_practice_stage;
extern u8 D_009CB24A;
extern u8 g_command_play_mode;
extern u8 g_practice_side;
extern u8 g_menu_step;
extern u8 D_01DDE868;
extern u8 D_01DDE869;
extern u8 D_01DDE86A;
extern u8 D_01DDE86B;
extern u8 D_01DDE86C;
extern u8 D_01DDE86D;
extern u8 D_01DDE86E;
extern u8 D_01DDE86F;
extern u8 D_01DDE870;
extern u8 D_01DDE871;
extern u8 D_01DDE872;

extern K_3303D0 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern s32 game_strlen(s8 *);
extern s32 pads_pressed(s32, s32, s32);
extern void music_stop(void);
extern void sound_play(s32, s32);
extern void task_end(void *);
extern void object_set_function(void (*)(void), void *);
extern void menu_part_draw_sized(R_334C10 *, s32, s32, s32, s32, s32, s32);
extern void menu_quad_add(s32, s32, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_curtain_task(void);
extern void practice_setting_input_task(void);
extern void practice_setting_cursor_draw(void);
extern void menu_text_draw_centered_small(s32, s32, s8 *);
extern void menu_text_draw(s32, s32, s8 *, s8);
extern void menu_text_draw_centered(s32, s32, s8 *, s8);
extern void practice_setting_open(s32);
extern void practice_reset_ask_task(void *);
extern void practice_quit_ask_task(void *);
extern void practice_question_draw(s32);
extern void menu_yes_no_draw(s32, s32, s32);
extern void menu_yes_no_draw_column(s32, s32, s32);
extern void practice_setting_correct(void);
extern void command_play_clear(void);
#ifdef KOFXI_PORT       /* the pages stay while it asks: port/src/practice.c */
extern void port_practice_asking(void);
#endif

/* 0x3392E0 */
void practice_setting_cursor_draw(void) {
    s32 y;
    u32 t4786;
    s32 x = (*(g_pause_cursor + D_003D2830)).x;
    t4786 = (*(g_pause_cursor + D_003D2830)).y;
    if (g_pause_cursor == 0) {
        menu_part_draw_sized(&D_003D2730, x, t4786, -0x57D7, 0x20, 0x20, 255);
        menu_part_draw_sized(&D_003D273C, x + 0x20, t4786, -0x57D7, 0x80, 0x20, 255);
        menu_part_draw_sized(&D_003D2748, x + 0xA0, t4786, -0x57D7, 0x20, 0x20, 255);
    } else if (g_pause_cursor == 14) {
        t4786 -= 0x18;
        menu_part_draw_sized(&D_003D2730, x, t4786, -0x57D7, 0x20, 0x20, 255);
        menu_part_draw_sized(&D_003D273C, x + 0x20, t4786, -0x57D7, 0x80, 0x20, 255);
        menu_part_draw_sized(&D_003D2748, x + 0xA0, t4786, -0x57D7, 0x20, 0x20, 255);
    } else {
        t4786 -= 0x18;
        menu_part_draw_sized(&D_003D2754, x, t4786, -0x57D7, 0x20, 0x20, 255);
        for (y = 0; y < 16; y++) {
            menu_part_draw_sized(&D_003D2760, (x + 0x20) + (y * 32), t4786, -0x57D7, 0x20, 0x20, 255);
        }

        menu_part_draw_sized(&D_003D276C, x + 0x220, t4786, -0x57D7, 0x20, 0x20, 255);
    }
}

/* 0x3394C0 */
void menu_text_draw_centered_small(s32 x, s32 y, s8 *s) {
    s32 n = game_strlen(s);
    s32 c, yy;
    x -= n / 2 * 16;
    if (n % 2) {
        x -= 8;
    }
    if (*s) {
        yy = y - 16;
        do {
            c = *s;
            if (c == ' ') {
                c = -1;
            } else if (c == '?') {
                c = 45;
            } else if (c == '!') {
                c = 44;
            } else if (c == ',') {
                c = 10;
            } else if (c == '.') {
                c = 11;
            } else if (c == '+') {
                c = 12;
            } else if (c == '-') {
                c = 13;
            } else if (c >= 'A' && c < 'O') {
                c -= 49;
            } else if (c >= 'O' && c < '[') {
                c -= 47;
            } else if (c >= '0' && c < ':') {
                c -= '0';
            }
            if (c != -1) {
                menu_quad_add(x, yy, 0xA833, 16, 32, c % 16 * 16, c / 16 * 32 + 0x1A0, 16, 32, 255, 0, 1), x += 16;
            } else {
                x += 16;
            }
            s++;
        } while (*s);
    }
}

/* 0x3396F0 */
void menu_text_draw(s32 x, s32 y, s8 *s, s8 k) {
    s32 v = 0x180;
    s32 yy;
    if (k == 0) {
        v = 0x140;
    } else if (k == 2) {
        v = 0x1C0;
    }
    if (*s) {
        yy = y - 16;
        do {
            s32 c = *s;
            menu_quad_add(x, yy, 0xA833, 16, 16, (c - 32) % 16 * 16, v + (c - 32) / 16 * 16, 16, 16, 255, 0, 1);
            s++;
            x += 16;
        } while (*s);
    }
}

/* 0x339930 */
void practice_setting_open(s32 k) {
#ifdef KOFXI_PORT
    extern void port_practice_open(void);
    port_practice_open();
#endif
    if (k) {
        g_pause_cursor = 12;
        g_menu_step = 0;
    } else {
        D_01DDE868 = g_practice_control;
        D_01DDE869 = g_practice_dummy_action;
        D_01DDE86A = D_009CB242;
        D_01DDE86B = g_practice_counter;
        D_01DDE86C = g_practice_life;
        D_01DDE86D = D_009CB245;
        D_01DDE86E = g_practice_gauges;
        D_01DDE86F = D_009CB247;
        D_01DDE870 = g_practice_teams;
        D_01DDE871 = g_practice_stage;
        D_01DDE872 = D_009CB24A;
        g_pause_cursor = 0;
        g_menu_step = 0;
    }
    command_play_clear();
    D_01DDE8D8 = 0;
    D_01DDE8D0 = 0;
    g_command_play_mode = 0;
}

/* 0x339A90 */
void practice_reset_ask_task(void *t) {
    s32 e;
#ifdef KOFXI_PORT
    port_practice_asking();
#endif
    if (g_practice_control == 1) {
        e = (u16)pads_pressed(2, 2, 0);
    } else {
        e = (u16)pads_pressed(g_practice_side, 0, 0);
    }
    if (e & 0x2000) {
        if (g_question_answer == 0) {
            sound_play(0x126, 0);
            object_set_function(practice_setting_input_task, t);
        } else {
            sound_play(0x126, 0);
            music_stop();
            task_start(menu_curtain_task, D_00404B90, 0, 0, 0);
            task_end(t);
            g_menu_step = 4;
        }
    } else if (e & 0x4000) {
        sound_play(0x13E, 0);
        object_set_function(practice_setting_input_task, t);
    } else if (e & 0xA0) {
        sound_play(0x125, 0);
        g_question_answer = !g_question_answer;
    }
    practice_setting_cursor_draw();
    practice_question_draw(0);
}

/* 0x339BE0 */
void practice_quit_ask_task(void *t) {
    s32 e;
#ifdef KOFXI_PORT
    port_practice_asking();
#endif
    if (g_practice_control == 1) {
        e = (u16)pads_pressed(2, 2, 0);
    } else {
        e = (u16)pads_pressed(g_practice_side, 0, 0);
    }
    if (e & 0x2000) {
        if (g_question_answer == 0) {
            sound_play(0x13E, 0);
            object_set_function(practice_setting_input_task, t);
        } else {
            sound_play(0x126, 0);
            task_start(menu_curtain_task, D_00404B90, 0, 0, 0);
            task_end(t);
            g_menu_step = 5;
        }
    } else if (e & 0x4000) {
        sound_play(0x13E, 0);
        object_set_function(practice_setting_input_task, t);
    } else if (e & 0xA0) {
        sound_play(0x125, 0);
        g_question_answer = !g_question_answer;
    }
    practice_setting_cursor_draw();
    practice_question_draw(1);
}

/* 0x339E90 */
void menu_yes_no_draw(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        menu_text_draw(arg0, arg1, &D_00404D68, 0);
        menu_text_draw(arg0 + 0x48, arg1, &D_00404D70, 1);
        return;
    }
    menu_text_draw(arg0, arg1, &D_00404D78, 1);
    menu_text_draw(arg0 + 0x48, arg1, &D_00404D80, 0);
}

/* 0x339F20 */
void menu_yes_no_draw_column(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        menu_text_draw_centered(arg0, arg1, &D_00404D88, 0);
        menu_text_draw_centered(arg0, arg1, &D_00404D90, 1);
        return;
    }
    menu_text_draw_centered(arg0, arg1, &D_00404DA0, 1);
    menu_text_draw_centered(arg0, arg1, &D_00404DA8, 0);
}

/* 0x339FF0 */
void practice_setting_correct(void) {
    if (g_practice_control) {
        return;
    }
    switch (g_practice_dummy_action) {
    case 9:
        switch (D_009CB242) {
        case 7:
            D_009CB242 = 0;
            break;
        }
        break;
    case 10:
        switch (D_009CB242) {
        case 7:
        case 5:
            D_009CB242 = 0;
            break;
        }
        switch (g_practice_life) {
        case 1:
        case 2:
        case 5:
        case 6:
        case 7:
            g_practice_life = 0;
            break;
        }
        break;
    case 1:
        switch (D_009CB242) {
        case 6:
        case 7:
        case 5:
            D_009CB242 = 0;
            break;
        }
        break;
    case 7:
    case 8:
        switch (g_practice_dummy_action) {
        case 6:
            D_009CB242 = 0;
            break;
        }
        switch (D_009CB242) {
        case 6:
        case 7:
        case 5:
            D_009CB242 = 0;
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        switch (D_009CB242) {
        case 6:
        case 7:
        case 5:
            D_009CB242 = 0;
            break;
        }
        switch (g_practice_life) {
        case 1:
        case 2:
        case 3:
        case 5:
        case 6:
            g_practice_life = 0;
            break;
        }
        break;
    case 0:
    case 11:
        break;
    }
}
