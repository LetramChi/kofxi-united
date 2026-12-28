/* 0x204000-0x204FFF, part 7: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 k;
} G_204B10;

extern G_204B10 *g_colorset;
extern s8 D_0039A13C[];
extern u32 g_frame_count;
extern u8 g_colorset_order[];
extern u8 D_003998F0[][19];
extern u8 D_0039A148[];

extern s32 game_strlen(s8 *);
extern void colorset_sprite_draw(u32, s32, s8 *);
extern void colorset_text_draw(u32, s32, s8 *, u32);
extern void colorset_name_with_arrows_draw(s32, u32);

/* 0x204BE0 */
void colorset_name_with_arrows_draw(s32 x, u32 y) {
    s32 w8037;
    s32 w5423;
    s8 *s = D_003998F0[g_colorset_order[g_colorset->k]];
    w8037 = game_strlen(s);
    w5423 = x - ((w8037 / 2) * 18);
    if (((s32)w8037) % 2) {
        w5423 -= 8;
    }
    if ((((g_frame_count % 60) * 255) / 60) > 136) {
        colorset_sprite_draw(w5423 - 20, y, D_0039A13C);
        colorset_sprite_draw((w5423 + (w8037 * 16)) + 4, y, D_0039A148);
    }
    colorset_text_draw(w5423, y, s, 0x80);
}
