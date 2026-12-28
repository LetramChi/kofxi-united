/* 0x303000-0x303FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 x[4];
    s32 y[4];
    s32 w;
    s32 h;
    s32 u;
    s32 v;
    s32 uw;
    s32 vh;
    s32 z;
    u8 a;
    u8 b;
    u8 c;
    u8 d;
    s32 e;
} Q_303260_302280;

extern Q_303260_302280 g_menu_quads[];
extern u32 D_01CB0C60;
extern u32 g_menu_quads_count;

extern void menu_packet_begin(void);
extern void menu_page_quads_send(void);
extern void menu_font_page_send(void);
extern void menu_own_page_send(Q_303260_302280 *);
extern void menu_page_send(s32);
extern void menu_quad_draw(Q_303260_302280 *);
extern void menu_quads_sort(Q_303260_302280 *, u32);
extern void menu_quads_draw(void);

/* 0x303260 */
void menu_quads_draw(void) {
    u32 i;
    menu_quads_sort(g_menu_quads, g_menu_quads_count);
    D_01CB0C60 = 0;
    menu_packet_begin();
    for (i = 0; i < g_menu_quads_count; i++) {
        if (g_menu_quads[i].b & 0x10) {
            if (D_01CB0C60) {
                menu_page_quads_send();
                menu_packet_begin();
                D_01CB0C60 = 0;
            }
            menu_quad_draw(&g_menu_quads[i]);
            menu_font_page_send();
            menu_packet_begin();
        } else if (g_menu_quads[i].b & 0x20) {
            if (D_01CB0C60) {
                menu_page_quads_send();
                menu_packet_begin();
                D_01CB0C60 = 0;
            }
            menu_quad_draw(&g_menu_quads[i]);
            menu_own_page_send(&g_menu_quads[i]);
            menu_packet_begin();
        } else if (g_menu_quads[i].b & 0x40) {
            if (D_01CB0C60) {
                menu_page_quads_send();
                menu_packet_begin();
                D_01CB0C60 = 0;
            }
            menu_quad_draw(&g_menu_quads[i]);
            menu_page_send(g_menu_quads[i].b & 15);
            menu_packet_begin();
        } else {
            menu_quad_draw(&g_menu_quads[i]);
            D_01CB0C60++;
            if (D_01CB0C60 >= 0xB8) {
                menu_page_quads_send();
                menu_packet_begin();
                D_01CB0C60 = 0;
            }
        }
    }
    if (D_01CB0C60) {
        menu_page_quads_send();
    }
}
