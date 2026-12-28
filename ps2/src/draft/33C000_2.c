/* 0x33C000-0x33CFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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
    u16 n;
    u16 d[1];
} P1_33C9C0;
typedef struct {
    u16 m;
    u16 n;
    u16 d[1];
} P2_33BB40;
typedef struct {
    u8 st;
    u16 i;
    P1_33C9C0 *a;
    P2_33BB40 *b;
} Q_33C9C0;
typedef struct {
    u8 st;
    u16 i;
    u16 d[0x258];
} L_33C9C0;
typedef struct {
    u16 x;
    u16 y;
    s8 s[0x28];
} X_33C9C0;

extern L_33C9C0 g_command_records[];
extern R_330D40 D_003D32FC;
extern R_330D40 D_003D3308;
extern R_330D40 D_003D3314;
extern R_330D40 D_003D3398;
extern X_33C9C0 D_00404A00[];
extern s32 D_01DDE864;
extern s32 D_01DDE8B0;
extern s32 D_01DDE8E0;
extern s32 g_question_answer;
extern s32 g_pause_cursor;
extern s8 D_003D2F90[][0x20];
extern s8 D_00404E68[];
extern u32 D_01DDE860;
extern u8 g_command_play_mode;
extern u8 g_pause_side;
extern u8 g_paused;
extern u8 g_menu_step;

extern void task_end(K_331CA0 *);
extern void menu_part_draw(R_330D40 *, s32, s32);
extern void menu_part_draw_alpha(R_330D40 *, s32, s32, s32);
extern void menu_text_draw(s32, s32, s8 *, s32);
extern void menu_yes_no_draw(s32, s32, s8);
extern void command_record_line_draw(L_33C9C0 *, u8);
extern void command_edit_texts_task(K_331CA0 *);

/* 0x33C9C0 */
void command_edit_texts_task(K_331CA0 *t) {
    s32 i;
    s32 y, x;
    L_33C9C0 *r = &g_command_records[g_pause_side];
    if (g_paused == 0 || g_command_play_mode == 0) {
        task_end(t);
        return;
    }
    switch (g_menu_step) {
    case 0:
        return;
    case 1:
        break;
    case 2:
        x = D_00404A00[g_pause_cursor].x + 0xB4;
        y = D_00404A00[g_pause_cursor].y;
        menu_text_draw(x, y, D_003D2F90[g_pause_cursor], 0);
        menu_yes_no_draw(x + 0x24, y + 0x12, g_question_answer);
        break;
    case 3:
        x = 0xC0;
        y = 0x80;
        menu_part_draw(&D_003D32FC, x, y);
        if (D_01DDE8B0) {
            menu_part_draw_alpha(&D_003D3398, 0x160, 0xC0, 0xA0);
        }
        if (D_01DDE864 && D_01DDE860 >= 6) {
            y += D_01DDE864 * 32;
            menu_part_draw(&D_003D3314, 0x180, y);
        } else {
            x += D_01DDE860 * 32;
            y += D_01DDE864 * 32;
            menu_part_draw(&D_003D3308, x, y);
        }
        break;
    case 4:
        command_record_line_draw(r, 1);
        return;
    case 9:
        task_end(t);
        break;
    }
    {
        s8(*p)[0x2C] = (s8(*)[0x2C])D_00404A00;
        X_33C9C0 *q = (X_33C9C0 *)p;
        for (i = 0; i < 9; i++, p++, q++) {
            D_01DDE8E0 = g_pause_cursor != i;
            menu_text_draw(q->x, q->y, &(*p)[4], D_01DDE8E0);
        }
    }
    menu_text_draw(D_00404A00[g_pause_cursor].x - 0x12, D_00404A00[g_pause_cursor].y, D_00404E68, 0);
    command_record_line_draw(r, 0);
}
