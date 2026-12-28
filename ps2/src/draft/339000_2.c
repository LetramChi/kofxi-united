/* 0x339000-0x339FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 x;
    s32 y;
} XY_332800;

extern XY_332800 D_003D2830[];
extern s32 D_01DDE8D0;
extern s32 D_01DDE8D8;
extern s32 g_question_answer;
extern s32 g_pause_cursor;
extern s8 D_003D2640[];
extern s8 D_003D264C[];
extern s8 D_00404D68[];
extern s8 D_00404D70[];
extern s8 D_00404D78[];
extern s8 D_00404D80[];
extern s8 g_command_play_mode;
extern s8 g_menu_step;

extern s32 game_strlen(s8 *);
extern s32 command_play_clear(s32);
extern void menu_part_draw(void *, s32, s32);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_text_draw(s32, s32, s8 *, s32);
extern void menu_text_draw_centered(s32, s32, s8 *, s8);
extern void practice_setting_back_from_list(void);
extern void practice_question_draw(s32, s32, s32);

/* 0x3397F0 */
void menu_text_draw_centered(s32 x, s32 y, s8 *s, s8 f) {
    s32 b;
    s32 y2;
    s32 c;
    s32 n = game_strlen(s);
    x -= n / 2 * 16;
    if (n % 2) {
        x -= 8;
    }
    b = 0x180;
    if (f == 0) {
        b = 0x140;
    }
    if (*s) {
        y2 = y - 16;
        do {
            c = *s;
            menu_quad_add(x, y2, -1, 16, 16, (c - 0x20) % 16 * 16, b + (c - 0x20) / 16 * 16, 16, 16, 0xFF, 0, 1);
            s++;
            x += 16;
        } while (*s);
    }
}

/* 0x339A40 */
void practice_setting_back_from_list(void) {
    g_pause_cursor = 0xB;
    g_menu_step = 0;
    command_play_clear(0xB);
    D_01DDE8D8 = 0;
    D_01DDE8D0 = 0;
    g_command_play_mode = 0;
}

/* 0x339D30 */
void practice_question_draw(s32 k, s32 x, s32 y) {
    switch (k) {
    case 0:
        x = D_003D2830[g_pause_cursor].x + 0x120;
        y = D_003D2830[g_pause_cursor].y - 0x18;
        break;
    case 1:
        x = D_003D2830[g_pause_cursor].x - 0x60;
        y = D_003D2830[g_pause_cursor].y - 0x18;
        break;
    case 2:
        if (g_question_answer) {
            menu_text_draw(0xF8, 0xDC, D_00404D68, 0);
            menu_text_draw(0x10A, 0xDC, D_00404D70, 1);
        } else {
            menu_text_draw(0xF8, 0xDC, D_00404D78, 1);
            menu_text_draw(0x10A, 0xDC, D_00404D80, 0);
        }
        return;
    }
    if (g_question_answer) {
        menu_part_draw(D_003D2640, x, y);
    } else {
        menu_part_draw(D_003D264C, x, y);
    }
}
