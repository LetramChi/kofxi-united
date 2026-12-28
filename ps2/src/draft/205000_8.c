/* 0x205000-0x205FFF, part 8: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 cur;
    s32 p;
    s32 st;
    s32 all;
    s32 p2;
    s32 x;
    s32 y;
    s32 two;
    s32 h20;
    s8 q[0x4D5];
    u8 f9;
    u8 fa;
    u8 fb;
    u8 fc;
    u8 fd;
    u8 fe;
    u8 ff;
    u8 g[2];
    u8 n2;
    u8 g3[0x21];
    u8 t[1];
} S_205EA0;

extern S_205EA0 *g_colorset;
extern u16 *D_01C09BF0;
extern u16 g_character_palettes[][512];
extern u8 g_colorset_order[];

extern void colorset_rows_to_screen(void);
extern void colorset_column_to_screen(s32, s32);
extern void colorset_range_colors_change(u8, u8);

static inline s32 other_205EA0(void) {
    return g_colorset->h20 != g_colorset->fa || g_colorset_order[g_colorset->cur] != g_colorset->f9;
}

/* 0x205EA0 */
void colorset_range_colors_change(u8 col, u8 row) {
    s32 r;
    s32 c;
    s32 st;
    s8 flag;
    if (g_colorset->all) {
        col = 0;
    }
    if (g_colorset->st && (g_colorset->two == 0)) {
        st = row;
        flag = (other_205EA0() || g_colorset->ff) != 0;
        for (r = g_colorset->fb; (r < (g_colorset->fd + 1)) && (col < 15); col++, r++) {
            for (row = st, c = g_colorset->fc; (c < (g_colorset->fe + 1)) && (row < g_colorset->n2); row++, c++) {
                if ((((flag || (col < g_colorset->fb)) || (col > g_colorset->fd)) || (row < g_colorset->fc)) ||
                    (row > g_colorset->fe)) {
                    g_character_palettes[g_colorset_order[g_colorset->cur]][(((g_colorset->h20 * 256) +
                                                              (g_colorset->t[row + (g_colorset_order[g_colorset->cur] * 16)] *
                                                               16)) +
                                                             col) +
                                                            1] =
                        (g_colorset->ff)
                            ? (D_01C09BF0[((((g_colorset->f9 * 0xC00) + (c * 256)) +
                                            (g_colorset->t[g_colorset->fa + (g_colorset->f9 * 16)] * 16)) +
                                           r) +
                                          1])
                            : (g_character_palettes[g_colorset->f9][(r + ((g_colorset->fa * 256) +
                                                                (g_colorset->t[c + (g_colorset->f9 * 16)] * 16))) +
                                                          1]);
                    colorset_column_to_screen(c, r);
                }
            }
        }
    }
    colorset_rows_to_screen();
}
