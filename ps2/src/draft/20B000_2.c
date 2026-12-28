/* 0x20B000-0x20BFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 page;
    u16 u;
    u16 v;
    u16 w;
    u16 h;
    u16 next;
} PIECE_204890;

extern void menu_sprite_piece_draw_now(s32, s32, s32, s32, u32, s32, s32, s32, s32, s32);
extern void menu_sprite_draw_now_alpha(s32, s32, s32, PIECE_204890 *);

/* 0x20B9B0 */
void menu_sprite_draw_now_alpha(s32 x, s32 y, s32 c, PIECE_204890 *r) {
    menu_sprite_piece_draw_now(x, y, r->w, r->h, c, r->page, r->u, r->v, r->w, r->h);
    while (r->next) {
        if (r->next & 1) {
            x += r->w;
        } else {
            y += r->h;
        }
        r++;
        menu_sprite_piece_draw_now(x, y, r->w, r->h, c, r->page, r->u, r->v, r->w, r->h);
    }
}
