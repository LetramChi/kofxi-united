/* 0x33B000-0x33BFFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
    u8 z;
    s8 p[3];
} R_33BB40;
typedef struct {
    s16 n;
    s16 d[1];
} P1_33BB40;
typedef struct {
    u16 m;
    u16 n;
    u16 d[1];
} P2_33BB40;
typedef struct {
    u8 st;
    u16 i;
    P1_33BB40 *a;
    P2_33BB40 *b;
} Q_33BB40;
typedef struct {
    s8 st;
    u16 i;
    u16 d[0x258];
} L_33BB40;
typedef struct {
    u16 x;
    u16 p;
    s16 y;
    u16 r;
} XY_33BB40;

extern Q_33BB40 g_command_plays[];
extern R_33BB40 D_003D30B0[];
extern R_33BB40 D_003D3170;
extern R_33BB40 D_003D317C;
extern R_33BB40 D_003D31A0;
extern R_33BB40 D_003D31AC;
extern R_33BB40 D_003D3260;
extern R_33BB40 D_003D326C;
extern R_33BB40 D_003D3278;
extern R_33BB40 D_003D3284;
extern R_33BB40 D_003D32D8;
extern XY_33BB40 D_003D3410[];
extern s32 D_01DDE8C0;
extern s32 g_command_edit_row;
extern s8 D_003D3480[][32];
extern s8 D_003D35C0[][32];
extern u16 D_003D33A8[];
extern u16 D_003D33B8[];
extern u16 D_003D3460[];
extern u16 g_command_edit_entry;
extern u32 g_frame_count;
extern u8 g_pause_side;
extern u8 g_menu_step;
extern u8 D_01DDE888;
extern u8 g_command_edit_buttons[];

extern void menu_part_draw(R_33BB40 *, u32, u16);
extern void menu_part_draw_alpha(R_33BB40 *, s32, s32, s32);
extern void menu_text_draw(s32, s32, s8 *, s32);
extern void command_record_line_draw(L_33BB40 *, u8);
extern void command_direction_draw(u16, s32, s32, s32);
extern void command_buttons_of_bits(u16);

/* 0x33BB40 */
void command_record_line_draw(L_33BB40 *r, u8 f) {
    u32 x;
    u16 j;
    u16 n;
    s32 g = (u8)((0xFF * (g_frame_count % 30)) / 30);
    u16 w12;
    u16 y;
    if (D_01DDE888 == 0) {
        g_command_edit_entry = r->d[g_command_edit_row];
    }
    if ((0 != (g_command_edit_entry & 0xFF)) && ((g_command_edit_entry & 0x3F00) != 0)) {
        menu_part_draw(&D_003D3260, 0x130, 0x18);
        if ((f & 0xFF) == 0) {
            command_buttons_of_bits(g_command_edit_entry);
        }
        f = 1;
    } else if (g_command_edit_entry & 0xFF) {
        if ((g_command_edit_entry & 1) && (g_command_edit_entry & 8)) {
            n = 0x17;
        } else if ((g_command_edit_entry & 2) && (g_command_edit_entry & 8)) {
            n = 0x19;
        } else if ((g_command_edit_entry & 2) && (g_command_edit_entry & 4)) {
            n = 0x1B;
        } else if ((g_command_edit_entry & 1) && (g_command_edit_entry & 4)) {
            n = 0x1D;
        } else if (!(!(g_command_edit_entry & 1))) {
            n = 0x16;
        } else if (g_command_edit_entry & 8) {
            n = 0x18;
        } else if (g_command_edit_entry & 2) {
            n = 0x1A;
        } else if (g_command_edit_entry & 4) {
            n = 0x1C;
        } else {
            n = 0x25;
        }
        menu_part_draw(&D_003D30B0[n], 0x130, 0x18);
    } else if (!(!(0x3F00 & g_command_edit_entry))) {
        switch (g_command_edit_entry & 0x3F00) {
        case 0x100:
            j = 0x1F;
            break;
        case 0x200:
            j = 0x21;
            break;
        case 0x400:
            j = 0x1E;
            break;
        case 0x800:
            j = 0x20;
            break;
        case 0x1000:
            j = 0x22;
            break;
        case 0x2000:
            j = 0x23;
            break;
        default:
            j = 0x24;
            if (!(f & 0xFF)) {
                command_buttons_of_bits(g_command_edit_entry);
            }
            f = 1;
            break;
        }
        menu_part_draw(&D_003D30B0[j], 0x130, 0x18);
    } else {
        menu_part_draw(&D_003D326C, 0x130, 0x18);
    }
    if (f) {
        menu_part_draw(&D_003D31A0, 0x150, 0x30);
        command_direction_draw(*((u8 *)(&g_command_edit_entry)), 0x160, 0x30, 1);
        j = 1;
        if (D_01DDE888) {
            for (y = 1; y < 6; j++, y++) {
                command_direction_draw(D_003D33B8[g_command_edit_buttons[y]], (j * 16) + 0x160, 0x30, 1);
            }
        } else {
            for (y = 0; y < 6; y++) {
                if (g_command_edit_entry & D_003D33A8[y]) {
                    command_direction_draw(g_command_edit_entry & D_003D33A8[y], (j * 16) + 0x160, 0x30, 1);
                    j++;
                }
            }
            for (y = j; y < 6; j++, y++) {
                command_direction_draw(0, (j * 16) + 0x160, 0x30, 1);
            }
        }
        j++;
        menu_part_draw(&D_003D31AC, (j * 16) + 0x150, 0x30);
    }
    menu_part_draw(&D_003D3278, 0x110, 0x18);
    menu_part_draw(&D_003D3284, 0x150, 0x18);
    if (g_command_edit_row >= 14) {
        n = 14;
    } else if (g_command_edit_row > 0) {
        n = g_command_edit_row;
    } else {
        n = 0;
    }
    for (j = 0; j < n; j++) {
        command_direction_draw(r->d[(g_command_edit_row - 1) - j], 0x118 - (j * 16), 0x20, 0);
    }
    if (g_command_edit_row <= r->i) {
        w12 = r->i - g_command_edit_row;
        if (w12 > 15) {
            w12 = 15;
        }
    } else {
        w12 = 0;
        if (w12 > 15) {
            w12 = 15;
        }
    }
    for (j = 0; j < w12; j++) {
        command_direction_draw(r->d[(g_command_edit_row + 1) + j], 0x158 + (16 * j), 0x20, 0);
    }
    menu_part_draw(&D_003D3170, 0x10, 0x20);
    menu_part_draw(&D_003D3170, 0x20, 0x20);
    menu_part_draw(&D_003D317C, 0x260, 0x20);
    menu_part_draw(&D_003D317C, 0x250, 0x20);
    if (((*(g_pause_side + g_command_plays)).st != 3) && D_01DDE888) {
        menu_part_draw_alpha(&D_003D32D8, (D_01DDE8C0 * 16) + 0x160, 0x40, g);
    }
    for (j = 0; j < 10; j++) {
        x = D_003D3410[j].x;
        y = D_003D3410[j].y;
        menu_part_draw(&D_003D30B0[D_003D3460[j]], x, y);
        if (!(g_menu_step != 3)) {
            menu_text_draw(((u16)x) + 0x24, y, D_003D35C0[j], 0);
        } else {
            menu_text_draw(((u16)x) + 0x24, y, D_003D3480[j], 0);
        }
    }
}
