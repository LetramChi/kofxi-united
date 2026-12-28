/* 0x33C000-0x33CFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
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
    u8 a;
    u8 chr;
    u8 c[2];
    u8 d;
    u8 e[3];
    u8 f[24];
} M_13B460;
typedef struct {
    u8 q0[3];
    u8 cur;
    s8 q[0x148];
    M_13B460 m[7];
    s8 r[0x1C];
} T_33CC90;
typedef struct {
    u16 n;
    u16 d[600];
} REC_33CC90;
typedef struct {
    u8 st;
    u8 chr;
    u16 i;
    u16 d[0x258];
} LL_33CC90;
typedef struct {
    u8 st;
    u16 i;
    REC_33CC90 *a;
    REC_33CC90 *b;
} Q_33CC90;

extern LL_33CC90 g_command_records[];
extern Q_33CC90 g_command_plays[];
extern REC_33CC90 D_009CB290[][49];
extern REC_33CC90 D_01D509C0[][49];
extern R_330D40 D_003D30B0[];
extern R_330D40 D_003D3158;
extern R_330D40 D_003D3164;
extern R_330D40 D_003D32E4;
extern T_33CC90 teams[];
extern s16 D_003D33B8;
extern s32 D_003D2800[];
extern s32 D_009BD590;
extern s32 D_01DDE860;
extern s32 D_01DDE864;
extern s32 D_01DDE8B0;
extern s32 D_01DDE8B8;
extern s32 g_command_edit_row;
extern s32 g_question_answer;
extern s32 g_pause_cursor;
extern s8 D_00404B90[];
extern s8 D_00404E70[];
extern s8 D_00404E80[];
extern s8 g_command_edit_buttons;
extern s8 D_01DDE891;
extern s8 D_01DDE892;
extern s8 D_01DDE895;
extern u16 D_003D33D2;
extern u8 g_practice_control;
extern u8 g_command_play_mode;
extern u8 g_pause_side;
extern u8 D_009E9740;
extern u8 g_menu_step;
extern u8 D_01DDE880;
extern u8 D_01DDE893;
extern u8 D_01DDE894;

extern K_331CA0 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern s32 pads_pressed(s32, s32, s32);
extern s32 menu_button_alone_of(s32, s8);
extern s32 command_entry_is_mixed(u16);
extern s8 menu_cursor_up_down_of(s8, s32, s8);
extern void *memcpy(void *, void *, u32);
extern void sounds_cut_but_menu(void);
extern void sound_play(s32, s32);
extern void disc_file_read(void *, void *);
extern void menu_page_load(s32, s32);
extern void menu_part_draw(R_330D40 *, s32, s32);
extern void pause_end(void);
extern void pause_function_set(void (*)(void));
extern void command_list_open_from_pause(void);
extern void menu_state_clear(void);
extern void pause_shade_start(void);
extern void menu_ribbon_task(void);
extern void pause_menu_practice(void);
extern void practice_setting_back_from_list(void);
extern void command_record_hook_none(void);
extern void command_play_clear(void);
extern void command_direction_draw(u16, s32, s32, s32);
extern void command_buttons_of_bits(u16);
extern void command_edit_menu(void);
extern void command_edit_texts_task(void);
extern void command_edit_do(s32);
extern void command_entry_delete(void);
extern void command_edit_entry(void);
extern void command_edit_buttons(void);

/* 0x33C200 */
void command_direction_draw(u16 k, s32 x, s32 y, s32 c) {
    u16 n;
    if (k & 0xFF && k & 0x3F00) {
        menu_part_draw(&D_003D3158, x, y);
    } else if (k & 0xFF) {
        if (k & 1 && k & 8) {
            n = 1;
        } else if (k & 2 && k & 8) {
            n = 3;
        } else if (k & 2 && k & 4) {
            n = 5;
        } else if (k & 1 && k & 4) {
            n = 7;
        } else if (k & 1) {
            n = 0;
        } else if (k & 8) {
            n = 2;
        } else if (k & 2) {
            n = 4;
        } else if (k & 4) {
            n = 6;
        } else {
            n = 15;
        }
        menu_part_draw(&D_003D30B0[n], x, y);
    } else if (k & 0x3F00) {
        switch (k & 0x3F00) {
        case 0x100:
            n = 9;
            break;
        case 0x200:
            n = 11;
            break;
        case 0x400:
            n = 8;
            break;
        case 0x800:
            n = 10;
            break;
        case 0x1000:
            n = 13;
            break;
        case 0x2000:
            n = 12;
            break;
        default:
            n = 14;
            break;
        }
        menu_part_draw(&D_003D30B0[n], x, y);
    } else if (c == 0) {
        menu_part_draw(&D_003D3164, x, y);
    } else {
        menu_part_draw(&D_003D32E4, x, y);
    }
}

/* 0x33C3D0 */
s32 command_entry_is_mixed(u16 k) {
    if ((k & 0xFF) && (k & 0x3F00)) {
        return 1;
    }
    switch (k & 0x3F00) {
    case 0x100:
    case 0x200:
    case 0x400:
    case 0x800:
    case 0x1000:
        return 0;
    case 0:
        break;
    default:
        return 1;
    }
    return 0;
}

/* 0x33C460 */
void command_buttons_of_bits(u16 arg0) {
    s32 var_t0;
    u16 *var_a3;
    u16 *var_a3_2;
    s8 *var_a1;
    s32 var_a0;

    g_command_edit_buttons = 0;
    var_t0 = 1;
    var_a3 = &D_003D33D2;
    D_01DDE891 = 0;
    D_01DDE892 = 0;
    D_01DDE893 = 0;
    D_01DDE894 = 0;
    D_01DDE895 = 0;
    do {
        if ((0xFF & arg0) == *var_a3) {
            g_command_edit_buttons = var_t0;
        }
        var_t0 = var_t0 + 1;
        var_a3 += 1;
    } while (var_t0 < 9);
    var_a0 = 0;
    var_a3_2 = &D_003D33B8;
    var_a1 = &D_01DDE891;
    do {
        if (-1 & arg0 & *var_a3_2) {
            *var_a1 = (s8)var_a0;
            var_a1 += 1;
        }
        var_a0 += 1;
        var_a3_2 = var_a3_2 + 1;
    } while (7 > var_a0);
}

/* 0x33C510 */
void command_edit_menu(void) {
    W_331CA0 *w;
    switch (g_menu_step) {
    case 0:
        sounds_cut_but_menu();
        command_record_hook_none();
        menu_page_load(0, 7);
        menu_state_clear();
        pause_shade_start();
        command_play_clear();
        task_start(command_edit_texts_task, D_00404B90, 0, 0, 0);
        g_pause_cursor = 0;
        g_menu_step++;
        break;
    case 1:
        if (pads_pressed(g_pause_side, 1, 0x6000) == 0) {
            g_pause_cursor = menu_cursor_up_down_of(g_pause_cursor, 9, g_pause_side + 1);
        }
        if (menu_button_alone_of(0x4000, g_pause_side + 1)) {
            sound_play(0x13E, 0);
            D_01DDE8B8 = 8;
            g_pause_cursor = 8;
            g_question_answer = 0;
            g_menu_step = 2;
        } else if (menu_button_alone_of(0x2000, g_pause_side + 1)) {
            sound_play(0x126, 0);
            D_01DDE8B8 = D_003D2800[g_pause_cursor];
            switch (D_01DDE8B8) {
            case 0:
                g_command_edit_row = 0;
                command_record_hook_none();
                command_play_clear();
                g_menu_step = 0;
                pause_end();
                break;
            case 1:
                g_command_edit_row = 0;
                command_record_hook_none();
                command_play_clear();
                g_menu_step = 0;
                pause_end();
                break;
            case 3:
                D_01DDE860 = 1;
                D_01DDE864 = 1;
                g_menu_step = 3;
                break;
            case 2:
                pause_function_set(command_list_open_from_pause);
                g_menu_step = 0;
                break;
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                g_menu_step = 2;
                break;
            }
            g_question_answer = 0;
        }
        break;
    case 2:
        if ((s16)pads_pressed(g_pause_side, 0, 0) & 0xA0) {
            sound_play(0x125, 0);
            g_question_answer = !g_question_answer;
        } else if (menu_button_alone_of(0x2000, g_pause_side + 1) && g_menu_step == 2) {
            sound_play(0x126, 0);
            if (g_question_answer == 1) {
                switch (D_01DDE8B8) {
                case 4:
                case 5:
                case 6:
                    command_edit_do(D_01DDE8B8);
                    g_menu_step = 1;
                    break;
                case 7:
                    command_edit_do(7);
                case 8:
                    D_009BD590 = 0;
                    practice_setting_back_from_list();
                    pause_function_set(pause_menu_practice);
                    g_command_play_mode = 9;
                    g_practice_control = D_01DDE880;
                    menu_page_load(0, 3);
                    menu_state_clear();
                    w = task_start(menu_ribbon_task, D_00404B90, 0, 0x34, 0)->w;
                    w->x = 0;
                    w->y = -0x40;
                    w->st = 0;
                    g_command_play_mode = 0;
                    g_menu_step = 1;
                    break;
                }
            } else {
                g_menu_step = 1;
            }
        } else if (menu_button_alone_of(0x4000, g_pause_side + 1)) {
            sound_play(0x13E, 0);
            g_menu_step = 1;
        }
        break;
    case 3:
        command_edit_entry();
        break;
    case 4:
        command_edit_buttons();
        break;
    case 9:
        break;
    }
}

/* 0x33CC90 */
void command_edit_do(s32 k) {
    LL_33CC90 *r = &g_command_records[g_pause_side];
    s32 n = g_pause_side != 0;
    s32 c;
    LL_33CC90 *q;
    c = g_command_records[n].chr = teams[n].m[teams[n].cur].chr;
    switch (k) {
    case 4:
        for (g_command_edit_row = 0; g_command_edit_row < r->i;) {
            q = &g_command_records[g_pause_side];
            if (q->d[g_command_edit_row]) {
                if (q->d[g_command_edit_row] == q->d[g_command_edit_row + 1]) {
                    command_entry_delete();
                } else {
                    g_command_edit_row++;
                }
            } else {
                g_command_edit_row++;
            }
        }
        g_command_edit_row = 0;
        break;
    case 5:
        g_command_records[n].i = 0;
        g_command_records[n].d[0] = 0;
        g_command_edit_row = 0;
        break;
    case 6:
        g_command_edit_row = 0;
        disc_file_read(D_00404E70, D_01D509C0);
        {
            u8 *p = (u8 *)D_01D509C0;
            if (n) {
                p += 0xE612;
            }
            p += c * 0x4B2;
            memcpy((REC_33CC90 *)((u8 *)D_009CB290 + n * 0xE612) + c, p, 0x4B2);
        }
        disc_file_read(D_00404E80, D_01D509C0);
        goto load;
    case 7:
        D_009CB290[n][c].n = g_command_records[n].i;
        memcpy(D_009CB290[n][c].d, g_command_records[n].d, 0x4B0);
        break;
    case 10:
    load:
        g_command_play_mode = 9;
        command_play_clear();
        memcpy(g_command_records[n].d, D_009CB290[n][c].d, 0x4B0);
        g_command_records[n].i = D_009CB290[n][c].n;
        g_command_records[n].st = 0;
        g_command_plays[n].st = 0;
        g_command_plays[n].i = 0;
        g_command_plays[n].a = &D_009CB290[n][c];
        g_command_edit_row = 0;
        D_01DDE8B0 = 0;
        break;
    case 8:
    case 9:
        break;
    }
    D_009E9740 = 1;
}
