/* 0x338000-0x338FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s16 x;
    s16 y;
    s8 a[0x18];
    s32 vy;
    s8 b[0xBC];
    u32 id;
    s8 c[0x128];
    s32 cpu_script;
    s8 d[8];
    s32 cpu_new;
    s8 e[0x10];
    s16 cpu_since;
    s8 f[0x12];
    s32 cpu_reacted;
    s8 g[0xC];
    s16 cpu_move;
    s8 h[0x23E];
    s32 flags0;
    s32 flags1;
    s32 flags2;
    s8 i[0x66];
    s16 h4FE;
    s8 j[0x38];
    u32 v538;
} O_337230;
typedef struct {
    s8 a[16];
} V_30B980;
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
    s32 v[5];
} S_338B80;

extern R_330D40 D_003D2640[];
extern R_330D40 D_003D270C;
extern R_330D40 D_003D2718;
extern R_330D40 D_003D2724;
extern R_330D40 D_003D2784;
extern S_338B80 D_003D28B0[];
extern S_338B80 D_003D28F0[];
extern S_338B80 D_003D29E0[];
extern S_338B80 D_003D2A80[];
extern S_338B80 D_003D2AB0[];
extern S_338B80 D_003D2B50[];
extern S_338B80 D_003D2B80[];
extern S_338B80 D_003D2BD0[];
extern S_338B80 D_003D2C40[];
extern S_338B80 D_003D2DD0[];
extern S_338B80 D_003D2E50[];
extern s32 D_003D2790[];
extern s32 g_question_answer;
extern s32 g_pause_cursor;
extern s8 D_003D2EC0[];
extern s8 D_003D2F20[];
extern s8 D_003D2F78[];
extern u8 *D_003D2E90[];
extern u8 *D_003D2EF0[];
extern u8 *D_003D2F40[];
extern u8 g_practice_control;
extern u8 g_practice_dummy_action;
extern u8 D_009CB242;
extern u8 g_practice_counter;
extern u8 g_practice_life;
extern u8 D_009CB245;
extern u8 g_practice_gauges;
extern u8 g_practice_teams;
extern u8 g_practice_stage;
extern u8 D_009CB24A;
extern u8 g_command_play_mode;
extern u8 g_pause_side;
extern u8 g_practice_side;
extern u8 g_menu_step;
extern u8 D_01DDE880;

extern O_337230 *side_fighter(s32);
extern s32 pads_pressed(s32, s32, s32);
extern s32 menu_button_held(s32, s8);
extern s32 menu_button_alone_of(s32, s8);
extern s32 practice_cpu_apply(void);
extern s8 menu_cursor_up_down_of(s8, s32, s8);
extern s8 menu_cursor_left_right_of(s8, s32, s8);
extern u8 byte_index(u8 *, u8);
extern void sound_play(s32, s32);
extern void task_end(V_30B980 *);
extern void object_set_function(void (*)(void), V_30B980 *);
extern void pad_missing(void);
extern void menu_part_draw(R_330D40 *, s32, s32);
extern void menu_part_draw_sized(R_330D40 *, s32, s32, s32, s32, s32, s32);
extern void menu_part_draw_alpha(R_330D40 *, s32, s32, s32);
extern void menu_part_draw_turned(R_330D40 *, s32, s32, s32, s32);
extern void menu_item_move(void *);
extern void menu_state_clear(void);
extern void practice_setting_defaults(void);
extern void practice_setting_input_task(V_30B980 *);
extern void practice_setting_item_task(K_331CA0 *);
extern void practice_setting_cursor_draw(void);
extern void menu_text_draw_centered_small(s32, s32, S_338B80 *);
extern void practice_reset_ask_task(void);
extern void practice_quit_ask_task(void);
extern void practice_setting_correct(void);

#ifdef KOFXI_PORT
extern int port_practice_input(int, int, int, int);
extern int port_practice_page(void);
extern void port_practice_change(int, int);
extern void port_practice_default(void);
extern int port_practice_item(int, int, s8 **);
extern void music_stop(void);
extern void menu_curtain_task(void);
extern s8 D_00404B90[];
extern void task_start(void (*)(void), s8 *, s32, s32, s32);
#endif

/* 0x3383D0 */
void practice_setting_input_task(V_30B980 *t) {
    u16 k;
    u8 s;
    u8 *l;
    u8 i;
    O_337230 *a;
    O_337230 *b;
    if (g_practice_control == 1) {
        k = pads_pressed(2, 2, 0);
        s = 3;
    } else {
        k = pads_pressed(g_practice_side, 2, 0);
        s = g_practice_side + 1;
    }
#ifdef KOFXI_PORT       /* the pages after this one: port/src/practice.c */
    switch (port_practice_input(k, pads_pressed(g_practice_side, 0, 8) != 0, g_menu_step == 2, g_pause_cursor == 0)) {
    case 1:
        return;
    case 2:
        task_end(t);
        g_menu_step = 3;
        return;
    case 3:             /* GAME VERSION: to the character select */
        music_stop();
        task_start(menu_curtain_task, D_00404B90, 0, 0, 0);
        task_end(t);
        g_menu_step = 4;
        return;
    case 4:             /* the question goes beside GAME EXIT, as from the first page */
        g_pause_cursor = 14;
        g_question_answer = 0;
        object_set_function(practice_quit_ask_task, t);
        return;
    }
#endif
    if (pads_pressed(g_practice_side, 0, 8)) {
        task_end(t);
        g_menu_step = 3;
        return;
    }
    if (k & 1) {
        practice_setting_defaults();
#ifdef KOFXI_PORT
        port_practice_default();
#endif
        sound_play(0x126, 0);
    }
    if (g_pause_cursor == 0) {
        if (pads_pressed(2, 1, 0x2000) == 0) {
            g_pause_cursor = menu_cursor_up_down_of(g_pause_cursor, 15, s);
        }
    } else {
        g_pause_cursor = menu_cursor_up_down_of(g_pause_cursor, 15, s);
    }
#ifdef KOFXI_PORT       /* GUARD, POWER and SKILL are the port's */
    if (k & 0xA0 && (k & 0x50) == 0 && (g_pause_cursor == 5 || g_pause_cursor == 7 || g_pause_cursor == 8)) {
        port_practice_change(g_pause_cursor, k);
    } else
#endif
    if (k & 0xA0 && (k & 0x50) == 0) {
        switch (g_pause_cursor) {
        case 0:
            break;
        case 1:
            g_practice_control = menu_cursor_left_right_of(g_practice_control, 3, s);
            break;
        case 2:
            if (g_practice_control != 1 && g_practice_control != 2) {
                g_practice_dummy_action = menu_cursor_left_right_of(g_practice_dummy_action, 12, s);
            }
            break;
        case 3:
            if (g_practice_control != 1 && g_practice_control != 2 && g_practice_dummy_action != 11) {
                l = D_003D2E90[g_practice_dummy_action];
                i = byte_index(l, D_009CB242);
                D_009CB242 = l[(u8)menu_cursor_left_right_of(i, D_003D2EC0[g_practice_dummy_action], s)];
            }
            break;
        case 4:
            if (g_practice_control != 2 && (g_practice_control != 0 || g_practice_dummy_action != 11)) {
                g_practice_counter = menu_cursor_left_right_of(g_practice_counter, 2, s);
            }
            break;
        case 5:
            if (g_practice_control != 1 && g_practice_control != 2 && g_practice_dummy_action != 7 && g_practice_dummy_action != 8 && g_practice_dummy_action != 10 &&
                g_practice_dummy_action != 11) {
                l = D_003D2F40[g_practice_dummy_action];
                i = byte_index(l, g_practice_life);
                g_practice_life = l[(u8)menu_cursor_left_right_of(i, D_003D2F78[g_practice_dummy_action], s)];
            }
            break;
        case 6:
            D_009CB245 = menu_cursor_left_right_of(D_009CB245, 2, s);
            break;
        case 7:
            g_practice_gauges = menu_cursor_left_right_of(g_practice_gauges, 4, s);
            break;
        case 8:
            if (D_009CB245 == 1) {
                g_practice_teams = menu_cursor_left_right_of(g_practice_teams, 5, s);
            }
            break;
        case 9:
            g_practice_stage = menu_cursor_left_right_of(g_practice_stage, 18, s);
            break;
        case 10:
            if (g_practice_control != 2) {
                if (g_practice_dummy_action == 11 && D_009CB24A == 0) {
                    if (k & 0x80) {
                        D_009CB24A = 2;
                    } else {
                        D_009CB24A = 1;
                    }
                } else {
                    l = D_003D2EF0[g_practice_dummy_action];
                    i = byte_index(l, D_009CB24A);
                    D_009CB24A = l[(u8)menu_cursor_left_right_of(i, D_003D2F20[g_practice_dummy_action], s)];
                }
            }
            break;
        }
        practice_setting_correct();
    } else if (menu_button_alone_of(0x2000, g_practice_side + 1) && g_pause_cursor == 0) {
        if (g_menu_step == 2) {
            sound_play(0x126, 0);
            task_end(t);
            g_menu_step = 3;
            return;
        }
    } else if (menu_button_held(0x2000, s) && g_menu_step == 2) {
        switch (g_pause_cursor) {
        case 13:
            sound_play(0x126, 0);
            g_question_answer = 0;
            object_set_function(practice_reset_ask_task, t);
            break;
        case 14:
            sound_play(0x126, 0);
            g_question_answer = 0;
            object_set_function(practice_quit_ask_task, t);
            break;
        case 12:
            sound_play(0x126, 0);
            g_menu_step = 6;
            menu_state_clear();
            task_end(t);
            break;
        case 11:
            a = side_fighter(0);
            b = side_fighter(1);
            if ((a->flags0 & 0x6000) == 0 && (b->flags0 & 0x6000) == 0 && (a->flags2 & 0x10000) == 0 &&
                (b->flags2 & 0x10000) == 0) {
                sound_play(0x126, 0);
                menu_state_clear();
                g_menu_step = 7;
                g_pause_cursor = 0;
                g_command_play_mode = 9;
                D_01DDE880 = 0;
                if (g_practice_control == 1) {
                    if (menu_button_held(0x2000, 1)) {
                        g_pause_side = 0;
                    } else {
                        g_pause_side = 1;
                    }
                    practice_cpu_apply();
                    D_01DDE880 = 1;
                } else {
                    if (g_practice_control == 2) {
                        g_practice_control = 0;
                        practice_cpu_apply();
                        D_01DDE880 = 2;
                    }
                    g_pause_side = g_practice_side;
                }
                task_end(t);
            }
            break;
        }
    }
    practice_setting_cursor_draw();
}

/* 0x338B80 */
void practice_setting_item_task(K_331CA0 *t) {
    W_331CA0 *w;
    s32 x, y;
    O_337230 *a;
    O_337230 *b;
    menu_item_move(t);
#ifdef KOFXI_PORT
    if (port_practice_page()) {
        return;
    }
#endif
    w = t->w;
    x = w->x;
    y = w->y;
#ifdef KOFXI_PORT
    {
        s8 *s;
        if (port_practice_item(w->id, x, &s)) {
            if (s != 0) {
                menu_text_draw_centered_small(x, y, (S_338B80 *)s);
            }
            return;
        }
    }
#endif
    switch (w->id) {
    case 0:
        menu_part_draw_sized(&D_003D270C, x, y, -0x57DC, 0x20, 0x20, 0xA0);
        menu_part_draw_sized(&D_003D2718, x + 0x20, y, -0x57DC, 0x80, 0x20, 0xA0);
        menu_part_draw_sized(&D_003D2724, x + 0xA0, y, -0x57DC, 0x20, 0x20, 0xA0);
        menu_part_draw(&D_003D2640[D_003D2790[w->id]], x, y);
        break;
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
    case 11:
    case 13:
    case 15:
    case 17:
    case 19:
    case 22:
    case 23:
        menu_part_draw(&D_003D2640[D_003D2790[w->id]], x, y);
        break;
    case 21:
        a = side_fighter(0);
        b = side_fighter(1);
        if (a->flags0 & 0x6000 || b->flags0 & 0x6000 || a->flags2 & 0x10000 || b->flags2 & 0x10000) {
            menu_part_draw_alpha(&D_003D2640[D_003D2790[w->id]], x, y, 0x80);
        } else {
            menu_part_draw(&D_003D2640[D_003D2790[w->id]], x, y);
        }
        break;
    case 24:
        menu_part_draw_sized(&D_003D270C, x, y, -0x57DC, 0x20, 0x20, 0xA0);
        menu_part_draw_sized(&D_003D2718, x + 0x20, y, -0x57DC, 0x80, 0x20, 0xA0);
        menu_part_draw_sized(&D_003D2724, x + 0xA0, y, -0x57DC, 0x20, 0x20, 0xA0);
        menu_part_draw(&D_003D2640[D_003D2790[w->id]], x, y);
        break;
    case 25:
        menu_part_draw_turned(&D_003D2784, x, y, -0x57CD, 0x5A);
        break;
    case 2:
        if (g_practice_control == 1) {
            pad_missing();
            menu_text_draw_centered_small(x, y, &D_003D28B0[g_practice_control]);
        } else {
            menu_text_draw_centered_small(x, y, &D_003D28B0[g_practice_control]);
        }
        break;
    case 4:
        if (g_practice_control == 1 || g_practice_control == 2) {
            menu_text_draw_centered_small(x, y, D_003D2E50);
        } else {
            menu_text_draw_centered_small(x, y, &D_003D28F0[g_practice_dummy_action]);
        }
        break;
    case 6:
        if (g_practice_control == 1 || g_practice_control == 2 || g_practice_dummy_action == 11) {
            menu_text_draw_centered_small(x, y, D_003D2E50);
        } else {
            menu_text_draw_centered_small(x, y, &D_003D29E0[D_009CB242]);
        }
        break;
    case 8:
        if (g_practice_control != 2 && (g_practice_control != 0 || g_practice_dummy_action != 11)) {
            menu_text_draw_centered_small(x, y, &D_003D2A80[g_practice_counter]);
        } else {
            menu_text_draw_centered_small(x, y, D_003D2E50);
        }
        break;
    case 10:
        switch (g_practice_control) {
        case 1:
        case 2:
            menu_text_draw_centered_small(x, y, D_003D2E50);
            break;
        case 0:
            switch (g_practice_dummy_action) {
            case 7:
            case 8:
            case 10:
            case 11:
                menu_text_draw_centered_small(x, y, D_003D2E50);
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 9:
                menu_text_draw_centered_small(x, y, &D_003D2AB0[g_practice_life]);
                break;
            }
            break;
        }
        break;
    case 12:
        menu_text_draw_centered_small(x, y, &D_003D2B50[D_009CB245]);
        break;
    case 14:
        menu_text_draw_centered_small(x, y, &D_003D2B80[g_practice_gauges]);
        break;
    case 16:
        if (D_009CB245 != 1) {
            menu_text_draw_centered_small(x, y, D_003D2E50);
        } else {
            menu_text_draw_centered_small(x, y, &D_003D2BD0[g_practice_teams]);
        }
        break;
    case 18:
        menu_text_draw_centered_small(x, y, &D_003D2C40[g_practice_stage]);
        break;
    case 20:
        if (g_practice_control == 2) {
            menu_text_draw_centered_small(x, y, D_003D2E50);
        } else if (g_practice_dummy_action != 0 && D_009CB24A == 0) {
            menu_text_draw_centered_small(x, y, D_003D2E50);
        } else {
            menu_text_draw_centered_small(x, y, &D_003D2DD0[D_009CB24A]);
        }
        break;
    }
}
