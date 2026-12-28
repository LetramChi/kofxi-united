/* 0x340000-0x340FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
    s8 p[3];
} R_330D40;

#ifdef KOFXI_PORT
extern u64 port_titles_sum;             /* port/src/cards.c */
extern int hd_title_at(int, int *, int *, int *);
#endif
extern R_330D40 D_003D3830[];
extern s32 g_gallery_page;
extern u32 g_gallery_kind;

extern s32 gallery_entry_unlocked(u32);
extern void menu_part_draw(R_330D40 *, s32, s32);
extern void gallery_entry_draw(s32, s32, s32);

/* 0x340680 */
void gallery_entry_draw(s32 x, s32 y, s32 n) {
    s32 xx;
    R_330D40 *r = D_003D3830;
    if (g_gallery_kind == 0) {
        if (((g_gallery_page * 18) + n) < 40) {
            if (gallery_entry_unlocked(n)) {
                menu_part_draw(&r[((g_gallery_page * 18) + 0x2E) + n], x, y);
            } else {
                menu_part_draw(&r[12], x, y);
            }
        }
    } else if (g_gallery_kind == 1) {
        if (((g_gallery_page * 18) + n) < 36) {
            menu_part_draw(&r[((g_gallery_page * 18) + 0x2E) + n], x, y);
        }
    } else {
        if (((g_gallery_page * 9) + n) < 34) {
            if (gallery_entry_unlocked(n)) {
                menu_part_draw(&r[n + 0x5C], x, y);
            } else {
                menu_part_draw(&r[91], x, y);
            }
            xx = x + 0x40;
#ifdef KOFXI_PORT                       /* the titles in English or Spanish: ours */
            if (port_titles_sum) {
                R_330D40 own = { 0 };
                int u, v, h, w = hd_title_at((g_gallery_page * 9) + n, &u, &v, &h);
                own.x = u; own.y = v; own.w = w; own.h = h; own.z = 2;
                menu_part_draw(&own, xx - w / 2, y + 0x3E);
                return;
            }
#endif
            xx -= D_003D3830[((g_gallery_page * 9) + 0x66) + n].w / 2;
            menu_part_draw(&r[((g_gallery_page * 9) + 0x66) + n], xx, y + 0x38);
        }
    }
}
