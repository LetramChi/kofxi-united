/* 0x33D000-0x33DFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 b;
    u16 n;
    u16 k[600];
} W_33D9B0;
typedef struct {
    u8 a;
    u8 chr;
    u8 b[30];
} M_14CCB0;
typedef struct {
    s8 q[0x14C];
    M_14CCB0 m[7];
    s8 r[0x1C];
} T_33DF10;

extern T_33DF10 teams[];
extern W_33D9B0 g_command_records[];
extern s32 D_01DDE8B0;
extern s32 D_01DDE8C0;
extern s32 g_command_edit_row;
extern u16 D_003D33B8[];
extern u16 D_003D33D0[];
extern u16 g_command_edit_entry;
extern u8 g_pause_side;
extern u8 g_menu_step;
extern u8 D_01DDE888;
extern u8 g_command_edit_buttons[];

extern s32 pads_pressed(s32, s32, s32);
extern s32 menu_button_alone_of(s32, s8);
extern s8 menu_cursor_up_down_of(s8, s32, s8);
extern s8 menu_cursor_left_right_of(s8, s32, s8);
extern void game_memmove(void *, void *, s32);
extern void sound_play(s32, s32);
extern void member_files_free(M_14CCB0 *, s32);
extern void command_edit_buttons(void);
extern void random_member_repeats_mark(u8, u8);

/* 0x33D9B0 */
void command_edit_buttons(void) {
    W_33D9B0 *w = &g_command_records[g_pause_side];
    u16 i, e, n;
    e = pads_pressed(g_pause_side, 2, 0);
    D_01DDE8C0 = menu_cursor_left_right_of(D_01DDE8C0, 6, g_pause_side + 1);
    if (e & 0x50) {
        sound_play(0x125, 0);
        if (D_01DDE8C0 == 0) {
            g_command_edit_buttons[D_01DDE8C0] = menu_cursor_up_down_of(g_command_edit_buttons[D_01DDE8C0], 9, g_pause_side + 1);
        } else {
            g_command_edit_buttons[D_01DDE8C0] = menu_cursor_up_down_of(g_command_edit_buttons[D_01DDE8C0], 7, g_pause_side + 1);
        }
    } else if (menu_button_alone_of(0xA000, g_pause_side + 1)) {
        sound_play(0x126, 0);
        D_01DDE888 = 0;
        g_menu_step = 3;
        g_command_edit_entry = D_003D33D0[g_command_edit_buttons[0]];
        for (i = 1; i < 7; i++) {
            if (g_command_edit_buttons[i]) {
                g_command_edit_entry |= D_003D33B8[g_command_edit_buttons[i]];
            }
        }
        if (D_01DDE8B0 == 0) {
            if (w->n < 599) {
                w->n++;
            }
            n = w->n - g_command_edit_row;
            if (n) {
                game_memmove(&g_command_records[g_pause_side].k[g_command_edit_row + 1], &g_command_records[g_pause_side].k[g_command_edit_row], n * 2);
            }
            w->k[g_command_edit_row] = g_command_edit_entry;
            if (g_command_edit_row < 599) {
                g_command_edit_row++;
                if (g_command_edit_row < 599 && g_command_edit_row == w->n) {
                    w->k[g_command_edit_row] = 0;
                }
            }
        } else {
            w->k[g_command_edit_row] = g_command_edit_entry;
            if (w->n < 599 && g_command_edit_row == w->n) {
                w->n++;
                w->k[w->n] = 0;
            }
        }
        return;
    } else if (menu_button_alone_of(0x4000, g_pause_side + 1)) {
        sound_play(0x13E, 0);
        D_01DDE888 = 0;
        g_menu_step = 3;
        return;
    }
    g_command_edit_entry = D_003D33D0[g_command_edit_buttons[0]];
    for (i = 1; i < 7; i++) {
        if (g_command_edit_buttons[i]) {
            g_command_edit_entry |= D_003D33B8[g_command_edit_buttons[i]];
        }
    }
}

/* 0x33DF10 */
void random_member_repeats_mark(u8 side, u8 i) {
    T_33DF10 *me = side & 1 ? &teams[1] : &teams[0];
    T_33DF10 *he = side & 1 ? &teams[0] : &teams[1];
    u8 at = side & 1 ? 3 : 0;
    if (he->m[0].chr != me->m[i].chr && he->m[1].chr != me->m[i].chr && he->m[2].chr != me->m[i].chr) {
        member_files_free(&me->m[i], at + i);
    }
}
