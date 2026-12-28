/* 0x206000-0x206FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x61];
    u8 a;
    u8 b;
    u8 c;
    s8 q[0x48C];
    u8 z;
} G_2066A0;

extern G_2066A0 *g_colorset;
extern s8 D_00399E90[];
extern s8 D_00399EA8[];
extern s8 D_00399F14[];
extern s8 D_00399F20[];
extern s8 D_0039A028[];

extern void colorset_help_draw(void);
extern void colorset_sprite_draw(s32, s32, void *);
extern void colorset_sprite_draw_alpha(s32, s32, s32, void *);
extern void colorset_character_name_draw(s32, s32, s32);
extern void colorset_name_with_arrows_draw(s32, s32);
extern void colorset_texts_task(void);

/* 0x2066A0 */
void colorset_texts_task(void) {
    if (g_colorset->z) {
        return;
    }
    switch (g_colorset->b) {
    case 4:
        if (g_colorset->a) {
            if (g_colorset->c) {
                colorset_sprite_draw(0x160, 0x174, D_00399F14);
            } else {
                colorset_sprite_draw(0x160, 0x174, D_00399F20);
            }
        }
        colorset_sprite_draw(0x1E0, 0x174, D_00399EA8);
        break;
    default:
        colorset_sprite_draw(0x140, g_colorset->b * 16 + 0x130, D_0039A028);
        colorset_sprite_draw_alpha(0x1E0, 0x174, 0x40, D_00399E90);
    }
    colorset_help_draw();
    if (g_colorset->b == 0) {
        colorset_name_with_arrows_draw(0x1F0, 0x130);
    } else {
        colorset_character_name_draw(0x1F0, 0x130, 0x80);
    }
}
