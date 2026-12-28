/* 0x204000-0x204FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 k;
} G_204B10;

extern G_204B10 *g_colorset;
extern s8 D_003998F0[][19];
extern u8 g_colorset_order[];

extern s32 game_strlen(s8 *);
extern void colorset_text_draw(s32, s32, s8 *, s32);
extern void colorset_character_name_draw(s32, s32, s32);

/* 0x204B10 */
void colorset_character_name_draw(s32 x, s32 y, s32 c) {
    s8 *s = D_003998F0[g_colorset_order[g_colorset->k]];
    s32 px;
    s32 n = game_strlen(s);
    px = x - n / 2 * 18;
    if (n % 2) {
        px -= 8;
    }
    colorset_text_draw(px, y, s, c);
}
