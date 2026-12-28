/* 0x31D000-0x31DFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 k0;
    s32 k4;
    s32 k8;
    u32 col;
    s32 k10;
    s32 x;
    s32 y;
    s32 ox;
    s32 oy;
    s32 flip;
    s32 u;
    s32 v;
    u32 w;
    u32 h;
    f32 sx;
    f32 sy;
    s8 q[0xD0];
    u32 z;
    void (*fn)(void);
} S_31D590;

extern S_31D590 g_draws[];
extern s32 g_draws_count;

extern void plain_sprite_add(f32, f32, f32, s32, s32, u32, s32, s32, s32, s32, s32, s32, u32, u32);
extern void plain_sprite_draw(void);

/* 0x31D590 */
void plain_sprite_add(f32 z, f32 sx, f32 sy, s32 k4, s32 k8, u32 col, s32 k10, s32 x, s32 y, s32 flip, s32 u, s32 v, u32 w,
                   u32 h) {
    S_31D590 *e;
    s32 cx;
    s32 cy;
    s32 hw;
    s32 hh;
    s32 l;
    s32 r;
    s32 t;
    s32 b;
    cx = (f32)x + (f32)w * 0.5;
    cy = (f32)y + (f32)h * 0.5;
    hw = w * sx / 2.0f;
    hh = h * sy / 2.0f;
    l = cx - hw;
    r = cx + hw;
    t = cy - hh;
    b = cy + hh;
    if (l > 640 || r < 0) {
        return;
    }
    if (t > 480 || b < 0) {
        return;
    }
    {
        if (g_draws_count >= 400) {
            *(s32 *)1 = 1;
        }
        e = &g_draws[g_draws_count++];
        e->z = (u32)(1000.0f * z) + 0x80000000;
        e->k0 = 0;
        e->k4 = k4;
        e->k8 = k8;
        e->x = cx;
        e->y = cy;
        e->ox = w >> 1;
        e->oy = h >> 1;
        e->flip = flip;
        e->u = u;
        e->v = v;
        e->w = w;
        e->h = h;
        e->col = col;
        e->k10 = k10;
        e->sx = sx;
        e->sy = sy;
        e->fn = plain_sprite_draw;
    }
}
