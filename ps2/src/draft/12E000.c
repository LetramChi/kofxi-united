/* 0x12E000-0x12EFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern u16 g_palettes[];
extern u8 g_character_palettes[][2][0x200];
extern u8 D_009E7EE0[][0x400];
extern u8 g_network_side;
extern u8 game_mode;

extern void fighter_palette_load(u8 *, u8, u8, u8, u8);
extern void colors_copy(void *, void *, s32);

/* 0x12E9C0 */
void fighter_palette_load(u8 *src, u8 slot, u8 ch, u8 a, u8 b) {
    u16 *d = &g_palettes[slot * 0x100];
    s32 i;
    if (a < 12) {
        colors_copy(d, src + (a * 0x200), 0x100);
    } else if (game_mode == 13) {
        if (g_network_side == 0) {
            if (slot < 3) {
                colors_copy(d, g_character_palettes[ch][a - 12], 0x100);
            } else {
                colors_copy(d, D_009E7EE0[slot - 3], 0x100);
            }
        } else {
            if (slot < 3) {
                colors_copy(d, D_009E7EE0[slot], 0x100);
            } else {
                colors_copy(d, g_character_palettes[ch][a - 12], 0x100);
            }
        }
    } else {
        colors_copy(d, g_character_palettes[ch][a - 12], 0x100);
    }
    for (i = 0; i < 16; i++) {
        d[i * 16] = 0x3DEF;
    }
    d = &g_palettes[(slot * 0x100) + 0xC00];
    if (b < 12) {
        colors_copy(d, src + (b * 0x200), 0x100);
    } else {
        colors_copy(d, g_character_palettes[slot][b - 12], 0x100);
    }
    for (i = 0; i < 16; i++) {
        d[i * 16] = 0x3DEF;
    }
}
