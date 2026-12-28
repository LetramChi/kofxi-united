/* 0x206000-0x206FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 id[3];
    s8 col[3][9];
} SET_2062F0;

extern SET_2062F0 *D_0039A2A0[];
extern s8 *g_colorset;
extern s8 D_0039A240[];
extern s8 D_0039A248[][3];
extern s8 D_009BEA22[];
extern u16 g_character_palettes[][512];
extern u8 g_active_pad;
extern u8 g_menu_which;

extern s32 colorset_changed(s32);
extern void colors_shift_rgb(u16 *, u16 *, s32, s32, s32);
extern void colorset_shared_colors_save(s32);
extern void colorset_save_if_open(void);
extern void colorset_pause_task(void);

/* 0x2062F0 */
void colorset_shared_colors_save(s32 n) {
    s8 *id;
    u16 *q2;
    s32 i;
    u16 *r2;
    u16 *r;
    SET_2062F0 *p;
    s32 k;
    s8 *c;
    u16 *q;
    if (colorset_changed(n)) {
        p = D_0039A2A0[n];
        if (p) {
            q = g_character_palettes[n];
            r = q + 256;
            for (i = 0; i < 3; i++) {
                if (p->id[i] != 0xFF) {
                    c = p->col[i];
                    colors_shift_rgb(q, &q[p->id[i] * 16], c[0], c[0] + 1, c[0] + 2);
                    colors_shift_rgb(r, &q[(p->id[i] * 16) + 256], c[0], c[0] + 1, c[0] + 2);
                }
            }
        }
        q2 = g_character_palettes[n];
        r2 = q2 + 256;
        id = D_0039A240;
        c = D_0039A248[0];
        for (i = 0; i < 4; i++, id++, c += 3) {
            colors_shift_rgb(q2, &q2[(*id) * 16], k = c[0], k + 1, k + 2);
            colors_shift_rgb(r2, &q2[((*id) * 16) + 256], c[0], c[0] + 1, c[0] + 2);
        }
    }
}

/* 0x206490 */
void colorset_save_if_open(void) {
    s32 temp_a0;

    if (g_menu_which == 6) {
        temp_a0 = FIELD(g_colorset, s32, 0x5C);
        if (temp_a0 < 0x30) {
            colorset_shared_colors_save(temp_a0);
        }
        g_menu_which = 0;
    }
}

/* 0x2064E0 */
void colorset_pause_task(void) {
    if (*(u16 *)(D_009BEA22 + (g_active_pad * 0xC)) & 0x200) {
        FIELD(g_colorset, s32, 0x30) = (s32)(!(FIELD(g_colorset, s32, 0x30)));
    }
}
