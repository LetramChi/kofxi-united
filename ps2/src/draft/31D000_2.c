/* 0x31D000-0x31DFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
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
typedef struct {
    void *k0;
    f32 k4;
    s8 q[0x108];
    u32 z;
    void (*fn)(void);
} S_31DF90;

extern S_31DF90 g_draws[];
extern s32 *g_packet_at;
extern s32 g_dma_gif;
extern s32 g_draws_count;
extern s32 D_700000C0[];
extern s32 D_700000D0[];
extern s32 D_70000190[];
extern volatile u8 g_options_display;

extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void plain_sprite_draw(S_31D590 *);
extern void snow_add(void *, f32, f32);
extern void snow_draw(void);

/* 0x31D8F0 */
void plain_sprite_draw(S_31D590 *s) {
    f32 fx;
    f32 fy;
    f32 f;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    s32 u0;
    s32 u1;
    s32 v0;
    s32 v1;
    u32 r;
    u32 g;
    u32 b;
    u32 a;
    s32 tfx;
    fx = s->x;
    fy = s->y;
    if ((s->flip & 1) == 0) {
        x0 = fx - s->ox * s->sx;
        f = fx + s->sx * (s->w - s->ox);
        x1 = f;
        if (x1 != f) {
            x1++;
        }
    } else {
        x1 = fx - s->sx * (s->w - s->ox);
        f = fx + s->ox * s->sx;
        x0 = f;
        if (x0 != f) {
            x0++;
        }
    }
    if ((s->flip & 2) == 0) {
        y0 = fy - s->oy * s->sy;
        f = fy + s->sy * (s->h - s->oy);
        y1 = f;
        if (y1 != f) {
            y1++;
        }
    } else {
        y1 = fy - s->sy * (s->h - s->oy);
        f = fy + s->oy * s->sy;
        y0 = f;
        if (y0 != f) {
            y0++;
        }
    }
    u0 = s->u * 16 + 8;
    u1 = (s->u + s->w) * 16;
    v0 = s->v * 16 + 8;
    v1 = (s->v + s->h) * 16;
    {
        s32 c = s->col;
        a = (c & 0xFF000000) >> 24;
        r = (c & 0xFF0000) >> 16;
        g = (c & 0xFF00) >> 8;
        b = c & 0xFF;
    }
    a = (s32)(a + 1) >> 1;
    r = (s32)(r + 1) >> 1;
    g = (s32)(g + 1) >> 1;
    b = (s32)(b + 1) >> 1;
    tfx = 0;
    if (s->k10 & 0xFFFFFF) {
        tfx = 3;
        {
            s32 k = (s->k10 & 0xFF0000) >> 16;
            a += k >> 1;
        }
    }
    g_packet_at = D_700000D0;
    ((u64 *)g_packet_at)[0] = (u64)4 | (u64)0x10000000 << 32;
    ((u64 *)g_packet_at)[1] = 0xE;
    ((u64 *)g_packet_at)[2] = 0;
    ((u64 *)g_packet_at)[3] = 0x3F;
    ((u64 *)g_packet_at)[4] = (u64)0x3EA0 | (u64)8 << 14 | (u64)0x14 << 20 | (u64)8 << 26 | (u64)8 << 30 | (u64)1 << 34 |
                             (u64)tfx << 35 | (u64)0x3F20 << 37 | (u64)2 << 51 | (u64)0 << 55 | (u64)0 << 56 |
                             (u64)1 << 61;
    ((u64 *)g_packet_at)[5] = 6;
    ((u64 *)g_packet_at)[6] = 0;
    ((u64 *)g_packet_at)[7] = 0x14;
    ((u64 *)g_packet_at)[8] = 5;
    ((u64 *)g_packet_at)[9] = 8;
    ((u64 *)g_packet_at)[10] = (u64)0x8001 | (u64)0x60AB4000 << 32;
    ((u64 *)g_packet_at)[11] = 0x513513;
    g_packet_at += 24;
    g_packet_at[0] = u0;
    g_packet_at[1] = v0;
    g_packet_at[2] = 0;
    g_packet_at[3] = 0;
    g_packet_at += 4;
    g_packet_at[0] = r;
    g_packet_at[1] = g;
    g_packet_at[2] = b;
    g_packet_at[3] = a;
    g_packet_at += 4;
    g_packet_at[0] = x0 * 16 + 0x6C00;
    g_packet_at[1] =
        g_options_display ? (((s32)((u32)(y0 * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF : y0 * 16 + 0x7100;
    g_packet_at[2] = -0x57CD;
    g_packet_at[3] = 0;
    g_packet_at += 4;
    g_packet_at[0] = u1;
    g_packet_at[1] = v1;
    g_packet_at[2] = 0;
    g_packet_at[3] = 0;
    g_packet_at += 4;
    g_packet_at[0] = r;
    g_packet_at[1] = g;
    g_packet_at[2] = b;
    g_packet_at[3] = a;
    g_packet_at += 4;
    g_packet_at[0] = x1 * 16 + 0x6C00;
    g_packet_at[1] =
        g_options_display ? (((s32)((u32)(y1 * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF : y1 * 16 + 0x7100;
    g_packet_at[2] = -0x57CD;
    g_packet_at[3] = 0;
    g_packet_at += 4;
    *(s128_1A0F90 *)D_700000C0 = 0;
    D_700000C0[0] = 0x1000000C;
    *(s128_1A0F90 *)D_70000190 = 0;
    D_70000190[0] = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, D_700000C0);
    while (*(volatile s32 *)0x1000A000 & 0x100)
        ;
}

/* 0x31DF90 */
void snow_add(void *p, f32 a, f32 b) {
    S_31DF90 *e;
    if (g_draws_count >= 399) {
        *(s32 *)1 = 1;
    }
    e = &g_draws[g_draws_count++];
    e->z = (u32)(1000.0f * a) + 0x80000000;
    e->fn = snow_draw;
    e->k0 = p;
    e->k4 = a;
    e = &g_draws[g_draws_count++];
    e->z = (u32)(1000.0f * b) + 0x80000000;
    e->fn = snow_draw;
    e->k0 = p;
    e->k4 = b;
}
