/* 0x33D000-0x33DFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 b0;
    u8 b1;
    u16 len;
    u16 text[600];
} PAGE_33D070;
typedef struct {
    s8 p0[3];
    u8 b3;
    s8 p4[0x74];
    void *tasks[3];
    s8 p84[0x1C4];
} TT_33D070;

extern PAGE_33D070 g_command_records[];
extern TT_33D070 teams[];
extern s32 D_003D3700[][8];
extern s32 D_01DDE8B0;
extern s32 D_01DDE8C0;
extern s32 g_command_edit_row;
extern struct {
    s32 x;
    s32 y;
} D_01DDE860;
extern u16 D_003D3760[][8];
extern u16 D_01DDE898;
extern u16 g_command_edit_entry;
extern u16 save_unlock_mask;
#ifdef KOFXI_PORT
extern u16 port_unlocked(void);           /* with what the player's options open; the save keeps its own */
#else
#define port_unlocked() save_unlock_mask
#endif
extern u8 g_options_game;
extern u8 g_pause_side;
extern u8 g_menu_step;
extern u8 g_random_taken[];
extern u8 D_01DDE888;

extern s32 pads_pressed(u8, s32, s32);
extern s32 menu_button_alone_of(s32, s8);
extern s32 random_character_take(void);
extern s32 rand(void);
extern s8 menu_cursor_up_down_of(s8, s32, s8);
extern s8 menu_cursor_left_right_of(s8, s32, s8);
extern void game_memmove(void *, void *, s32);
extern void sound_play(s32, s32);
extern void command_buttons_of_bits(u16);
extern void command_edit_entry(void);
extern void random_characters_available(void);

/* 0x33D070 */
void command_edit_entry(void) {
    PAGE_33D070 *t = &g_command_records[g_pause_side];
    u16 key = pads_pressed(g_pause_side, 6, 0);
    u16 n;
    s8 y;
    g_command_edit_entry = t->text[g_command_edit_row];
    if (teams[g_pause_side].tasks[teams[g_pause_side].b3] == 0) {
        return;
    }
    D_01DDE860.x = menu_cursor_left_right_of(D_01DDE860.x, 8, g_pause_side + 1);
    y = menu_cursor_up_down_of(D_01DDE860.y, 3, g_pause_side + 1);
    D_01DDE860.y = y;
    if ((key & 0x20) && D_01DDE860.x == 7 && y != 0) {
        D_01DDE860.x = 0;
    } else if ((key & 0x80) && D_01DDE860.x == 6 && D_01DDE860.y != 0) {
        D_01DDE860.x = 5;
    }
    if (menu_button_alone_of(0x2000, g_pause_side + 1)) {
        switch (D_003D3700[D_01DDE860.y][D_01DDE860.x]) {
        case 0:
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
        case 11:
        case 12:
        case 13:
        case 14:
            if (D_01DDE8B0 == 0) {
                sound_play(0x126, 0);
                if (t->len <= 598) {
                    t->len++;
                }
                n = t->len - g_command_edit_row;
                if (n) {
                    game_memmove(&g_command_records[g_pause_side].text[g_command_edit_row + 1],
                                  &g_command_records[g_pause_side].text[g_command_edit_row], n * 2);
                }
                t->text[g_command_edit_row] = D_003D3760[D_01DDE860.y][D_01DDE860.x];
                if (g_command_edit_row <= 598) {
                    g_command_edit_row++;
                    if (g_command_edit_row <= 598 && g_command_edit_row == t->len) {
                        t->text[g_command_edit_row] = 0;
                    }
                }
            } else if (t->len <= 599) {
                sound_play(0x126, 0);
                t->text[g_command_edit_row] = D_003D3760[D_01DDE860.y][D_01DDE860.x];
                if (t->len <= 598) {
                    if (g_command_edit_row == t->len) {
                        t->len++;
                        t->text[t->len] = 0;
                    }
                    g_command_edit_row++;
                }
            }
            break;
        case 15:
        case 16:
            break;
        case 17:
            D_01DDE8B0 ^= 1;
            break;
        case 18:
            if (g_command_edit_row > 0) {
                g_command_edit_row--;
                sound_play(0x125, 0);
            }
            break;
        case 19:
            if (t->len > g_command_edit_row) {
                g_command_edit_row++;
                sound_play(0x125, 0);
            }
            break;
        case 20:
            sound_play(0x126, 0);
            if (D_01DDE8B0 == 0) {
                D_01DDE898 = 0;
                g_command_edit_entry = 0;
                command_buttons_of_bits(0);
            } else {
                D_01DDE898 = g_command_edit_entry;
                command_buttons_of_bits(g_command_edit_entry);
            }
            D_01DDE8C0 = 0;
            D_01DDE888 = 1;
            g_menu_step = 4;
            break;
        case 21:
            g_menu_step = 1;
            sound_play(0x126, 0);
            break;
        }
    } else if (key & 0x2000) {
        switch (D_003D3700[D_01DDE860.y][D_01DDE860.x]) {
        case 16:
            if (t->len > 0 && g_command_edit_row > 0) {
                sound_play(0x126, 0);
                if (t->len >= g_command_edit_row) {
                    n = t->len - g_command_edit_row + 1;
                    game_memmove(&g_command_records[g_pause_side].text[g_command_edit_row - 1],
                                  &g_command_records[g_pause_side].text[g_command_edit_row], n * 2);
                }
                t->len--;
                g_command_edit_row--;
            }
            break;
        case 15:
            if (t->len > 0) {
                sound_play(0x126, 0);
                t->len--;
                if (t->len >= g_command_edit_row) {
                    n = t->len - g_command_edit_row + 1;
                    game_memmove(&g_command_records[g_pause_side].text[g_command_edit_row],
                                  &g_command_records[g_pause_side].text[g_command_edit_row + 1], n * 2);
                }
            } else {
                t->text[0] = 0;
            }
            if (g_command_edit_row > t->len) {
                g_command_edit_row--;
            }
            break;
        }
    } else if (key & 0x200) {
        if (t->len > g_command_edit_row) {
            g_command_edit_row++;
            sound_play(0x125, 0);
        }
    } else if (key & 0x100) {
        if (g_command_edit_row > 0) {
            g_command_edit_row--;
            sound_play(0x125, 0);
        }
    } else if (key & 0x800) {
        if (t->len > g_command_edit_row) {
            sound_play(0x125, 0);
            g_command_edit_row += 15;
            if (g_command_edit_row > t->len) {
                g_command_edit_row = t->len;
            }
        }
    } else if (key & 0x400) {
        if (g_command_edit_row > 0) {
            sound_play(0x125, 0);
            g_command_edit_row -= 15;
            if (g_command_edit_row < 0) {
                g_command_edit_row = 0;
            }
        }
    } else if (key & 0x4000) {
        if (t->len > 0) {
            sound_play(0x126, 0);
            t->len--;
            if (t->len >= g_command_edit_row) {
                n = t->len - g_command_edit_row + 1;
                game_memmove(&g_command_records[g_pause_side].text[g_command_edit_row], &g_command_records[g_pause_side].text[g_command_edit_row + 1],
                              n * 2);
            }
        } else {
            t->text[0] = 0;
        }
        if (g_command_edit_row > t->len) {
            g_command_edit_row--;
        }
    } else if (menu_button_alone_of(0x1000, g_pause_side + 1)) {
        D_01DDE8B0 ^= 1;
    } else if (menu_button_alone_of(0x8000, g_pause_side + 1)) {
        sound_play(0x126, 0);
        if (D_01DDE8B0 == 0) {
            D_01DDE898 = 0;
            g_command_edit_entry = 0;
            command_buttons_of_bits(0);
        } else {
            D_01DDE898 = g_command_edit_entry;
            command_buttons_of_bits(g_command_edit_entry);
        }
        D_01DDE8C0 = 0;
        D_01DDE888 = 1;
        g_menu_step = 4;
    } else if (menu_button_alone_of(8, g_pause_side + 1)) {
        g_menu_step = 1;
    }
}

/* 0x33DDA0 */
void random_characters_available(void) {
    s32 i;
    for (i = 0; i < 48; i++) {
        g_random_taken[i] = 0;
        if (i >= 0x21 && i < 0x28 && !(port_unlocked() & 1 << (i - 0x21))) {
            g_random_taken[i] = 0xFF;
        }
        if (i >= 0x29 && i < 0x30 && !(port_unlocked() & 1 << (i - 0x22))) {
            g_random_taken[i] = 0xFF;
        }
    }
    if (g_options_game == 1) {
        g_random_taken[0x29] = 0xFF;
        g_random_taken[0x2A] = 0xFF;
        g_random_taken[0x2B] = 0xFF;
        g_random_taken[0x2C] = 0xFF;
        g_random_taken[0x2D] = 0xFF;
        g_random_taken[0x2E] = 0xFF;
        g_random_taken[0x2F] = 0xFF;
    }
    g_random_taken[0x28] = 0xFF;
}

/* 0x33DE90 */
s32 random_character_take(void) {
    s32 n;
    do {
        n = rand() % 48;
    } while (g_random_taken[n] == 0xFF);
    g_random_taken[n] = 0xFF;
    if (n == 0x1E || n == 0x2F) {
        g_random_taken[0x1E] = 0xFF;
        g_random_taken[0x2F] = 0xFF;
    }
    return n;
}
