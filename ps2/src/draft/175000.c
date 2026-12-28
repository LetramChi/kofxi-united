/* 0x175000-0x175FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern u16 scene;
extern u8 g_board_area;
extern u8 g_credits_hidden;

extern void credits_draw_for_scene(u8 *, void *);
extern void draw_shared_credits(void *);
extern void draw_each_credits(void *);

/* 0x1755E0 */
void credits_draw_for_scene(u8 *a, void *b) {
    if (g_credits_hidden & 1) {
        return;
    }
    if (scene & 0xFF00) {
        if (a[0] == 0) {
            if (a[1] == 0) {
                draw_shared_credits(b);
            } else {
                draw_each_credits(b);
            }
        }
    } else if (scene == 8 && g_board_area != 1) {
        if (a[0] == 0) {
            if (a[1] == 0) {
                draw_shared_credits(b);
            } else {
                draw_each_credits(b);
            }
        }
    }
}
