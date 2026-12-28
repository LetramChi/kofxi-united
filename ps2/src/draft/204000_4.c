/* 0x204000-0x204FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s16 pg;
    s16 u;
    s16 v;
    s16 w;
    s16 h;
    s16 z;
} T_204510;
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
    s8 q[0x38];
    s32 z5C;
    u8 a60;
    u8 a61;
    u8 a62;
    u8 a63;
    u8 a64;
    u8 a65;
    u8 a66;
    u8 a67;
    s8 q2[0x488];
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u8 fa;
    u8 fb;
    u8 fc;
    u8 fd;
    u8 fe;
    u8 ff;
    u8 g0;
    u8 g1;
    u8 n2;
} S_204510;

extern S_204510 *g_colorset;
extern T_204510 D_00399C80[];
extern T_204510 D_0039A10C;
extern T_204510 D_0039A118;
extern T_204510 D_0039A124;
extern T_204510 D_0039A130;
extern s32 D_00399820[];
extern s32 D_00399860[];
extern u32 g_frame_count;

extern void colorset_sprite_draw(s32, s32, T_204510 *);
extern void colorset_cursor_draw(void);

static inline void mark_204510(s32 on, s32 x, s32 y, T_204510 *t) {
    if (on) {
        colorset_sprite_draw(x, y, t);
    }
}

/* 0x204510 */
void colorset_cursor_draw(void) {
    s32 all;
    s32 z;
    s32 r;
    s32 x;
    s32 k = (u8)((g_colorset->f0 == 3) ? (0x35) : (0x36));
    s32 c;
    s32 x0;
    s32 t;
    s32 n;
    s32 *y;
    n = (g_colorset->two) ? (12) : (g_colorset->n2);
    all = g_colorset->ff;
    if (all && (g_colorset->y == 0)) {
        return;
    }
    if (g_colorset->st) {
        if (g_colorset->f9 != g_colorset->z5C) {
            return;
        }
        if (all == 0) {
            x0 = 0x150;
            y = D_00399820;
            if (g_colorset->fa != g_colorset->h20) {
                return;
            }
        } else {
            x0 = 0x3E;
            y = D_00399860;
            if (g_colorset->fa != g_colorset->a65) {
                return;
            }
        }
        for (c = g_colorset->fc; c < (g_colorset->fe + 1); c++) {
            for (r = g_colorset->fb; r < (g_colorset->fd + 1); r++) {
                colorset_sprite_draw(x0 + (r * 16), y[c], &D_00399C80[k]);
            }
        }
        if ((g_colorset->f0 == 3) && ((g_frame_count & 0x1F) < 0x10)) {
            x = x0 + (16.0f * (g_colorset->fb + ((g_colorset->fd - g_colorset->fb) / 2.0f)));
            t = y[g_colorset->fc] - 16;
            if (g_colorset->fc > 0) {
                colorset_sprite_draw(x, t, &D_0039A10C);
            }
            t = y[g_colorset->fe] + 16;
            if (g_colorset->fe < (n - 1)) {
                colorset_sprite_draw(x, t, &D_0039A118);
            }
            x = x0 + ((g_colorset->fb * 16) - 16);
            z = y[g_colorset->fc] + ((y[g_colorset->fe] - y[g_colorset->fc]) / 2.0f);
            if (g_colorset->fb > 0) {
                colorset_sprite_draw(x, z, &D_0039A124);
            }
            x = (x0 + (g_colorset->fd * 16)) + 16;
            if (g_colorset->fd < 14) {
                colorset_sprite_draw(x, z, &D_0039A130);
            }
        }
    }
}
