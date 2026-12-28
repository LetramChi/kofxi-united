/* 0x340000-0x340FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
} R_302AE0;

extern R_302AE0 D_003D3C38;
extern R_302AE0 D_003D3C44;
extern R_302AE0 D_003D3C50;
extern R_302AE0 D_003D3C5C;
extern s32 D_003D3EE8[];
extern s32 g_menu_fade;
extern s32 g_gallery_page;
extern s32 g_gallery_cursor;
extern s32 D_01DDEA74;
extern s32 g_gallery_kind;
extern u8 g_menu_step;

extern s32 menu_fade_in_step(void);
extern void menu_pages_setup_main(s32);
extern void menu_page_load(s32, s32);
extern void menu_part_draw(R_302AE0 *, s32, s32);
extern void menu_part_draw_stretched_alpha(R_302AE0 *, s32, s32, s32, s32, s32);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void gallery_picture_view_task(void);
extern void gallery_picture_open(s32);
extern void gallery_picture_move(void);

/* 0x340E10 */
void gallery_picture_view_task(void) {
    if (g_menu_step == 0) {
        g_menu_step++;
        menu_page_load(0, 1);
        menu_pages_setup_main(4);
        menu_quad_add(0, -16, -1, 0x280, 0x1E0, 0, 0, 16, 16, (u8)g_menu_fade, 0, 0);
    } else if (g_menu_step == 1) {
        gallery_picture_open(g_gallery_cursor + g_gallery_page * D_003D3EE8[g_gallery_kind]);
        g_menu_fade = 0xFF;
        g_menu_step++;
        menu_fade_in_step();
    } else {
        gallery_picture_move();
        if (D_01DDEA74) {
            menu_part_draw_stretched_alpha(&D_003D3C5C, 0, 0x17C, 0x280, 0x40, 0xA0);
            menu_part_draw(&D_003D3C38, 0, 0x17C);
            menu_part_draw(&D_003D3C44, 0xC0, 0x17C);
            menu_part_draw(&D_003D3C50, 0x1C0, 0x17C);
        }
        if (g_menu_step == 2 && menu_fade_in_step()) {
            g_menu_step = 3;
        }
    }
}
