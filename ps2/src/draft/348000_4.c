/* 0x348000-0x348FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[0x40];
    s8 b[0x20];
} R_3483B0;
typedef struct {
    s8 a[16];
} V_30B980;

extern R_3483B0 *g_lobby_ids;
extern V_30B980 D_003D57E0[];
extern V_30B980 D_003D5830[];
extern V_30B980 D_003D5880[];
extern s32 g_network_cursor;
extern s8 D_003D53D0[];
extern s8 D_003D5580[];
extern s8 D_003D5670[];
extern s8 D_003D56F0[];

extern void menu_layer_lists_reset(void);
extern void menu_text_transition_set(s32, s32);
extern void glyphs_large_draw(s32, s32, void *);
extern void layout_item_draw(void *, void *);
extern void layout_draw(void *, void *);
extern void menu_choices_draw(s32, void *, void *);
extern void lobby_id_menu_draw(void);

/* 0x3483B0 */
void lobby_id_menu_draw(void) {
    s32 i;
    menu_layer_lists_reset();
    if (g_network_cursor < 10) {
        menu_choices_draw(g_network_cursor % 5, D_003D53D0, D_003D5670);
    } else {
        menu_choices_draw(g_network_cursor, D_003D53D0, D_003D5670);
    }
    menu_choices_draw(g_network_cursor, D_003D53D0, D_003D56F0);
    layout_draw(D_003D53D0, D_003D5580);
    for (i = 0; i < 5; i++) {
        if (g_lobby_ids[i].a[0] != 0x48) {
            layout_item_draw(D_003D53D0, &D_003D57E0[i]);
            layout_item_draw(D_003D53D0, &D_003D5830[i]);
        } else {
            menu_text_transition_set(3, 5 - i);
            glyphs_large_draw(0xA0, 0x60 + i * 0x38, g_lobby_ids[i].b);
            layout_item_draw(D_003D53D0, &D_003D5880[i]);
        }
    }
}
