/* 0x31B000-0x31BFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 q[0x18];
    u8 b18;
    s8 q1[3];
    u16 w;
    u16 h;
} T_31A9D0;
typedef struct {
    T_31A9D0 *t;
    s32 k4;
    s32 k8;
    s32 kC;
    s32 x;
    s32 y;
    s32 k18;
    s32 k1C;
    s32 k20;
    s32 k24;
    s32 k28;
    s32 w;
    s32 h;
    f32 sx;
    f32 sy;
    s32 ang;
    s32 k40;
    s8 q[0xCC];
    u32 z;
    void (*fn)(void);
} S_31A9D0;
typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 col;
    s32 k18;
} V_31B310;
typedef struct {
    s32 pal;
    s8 *px;
    s32 k8;
    s32 n;
    V_31B310 v[4];
} P_31B5E0;

extern S_31A9D0 g_draws[];
extern const s32 D_004037B0[];
extern f32 g_fade_level;
extern s32 *g_packet_at;
extern s32 g_dma_gif;
extern s32 g_draws_count;
extern s32 D_01DA4780;
extern s32 D_700000C0[];
extern s32 D_700000D0[];
extern s32 D_70000190[];
extern s8 *D_01DA4790[];
extern s8 D_70000000[];
extern s8 D_70000060[];
extern u8 g_fade_flags;
extern volatile u8 g_options_display;

extern void sceGsSyncPath(s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s32, s32, s32, s32, s16, s16);
extern void sceGsExecLoadImage(void *, void *);
extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void stage_quad_place(f32 *, f32 *, f32 *);
extern void clip_sprite_draw_tiled(void);
extern void scaled_sprite_add_tiled(T_31A9D0 *, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, u32, u32);
extern void stage_quad_draw_4bit(P_31B5E0 *);

static int double_seen_31B5E0(double x) {
    return x < 0;
}

/* 0x31B0D0 */
void scaled_sprite_add_tiled(T_31A9D0 *t, s32 i, s32 a, s32 b, f32 z, f32 sx, f32 sy, s32 x, s32 y, s32 c, s32 u, s32 v, u32 w,
                   u32 h) {
    s32 t0;
    s32 b0;
    s32 l0;
    s32 r0;
    S_31A9D0 *e;
    s32 y2;
    s32 hh;
    s32 x2;
    s32 hw;
    hw = w * sx / 2.0f;
    hh = h * sy / 2.0f;
    x2 = (f32)x + (f32)hw;
    y2 = (f32)y + (f32)hh;
    l0 = x2 - hw;
    r0 = x2 + hw;
    t0 = y2 - hh;
    b0 = y2 + hh;
    if (l0 > 0x280 || r0 < 0) {
        return;
    }
    if (t0 > 0x1E0 || b0 < 0) {
        return;
    }
    if (g_draws_count >= 400) {
        *(s32 *)1 = 1;
    }
    e = &g_draws[g_draws_count++];
    e->z = (u32)(1000.0f * z) + 0x80000000;
    e->t = t;
    e->k4 = 0;
    e->x = l0;
    e->y = t0;
    e->k18 = w / 2;
    e->k1C = h / 2;
    e->k20 = c;
    e->k24 = u;
    e->k28 = v;
    e->w = w;
    e->h = h;
    e->k8 = a;
    e->kC = b;
    e->sx = sx;
    e->sy = sy;
    e->fn = clip_sprite_draw_tiled;
}

/* 0x31B5E0 */
void stage_quad_draw_4bit(P_31B5E0 *p) {
    f32 fa;
    f32 fb;
    s32 x0;
    u32 r;
    s32 y0;
    u32 a;
    f32 fc;
    s32 u1;
    s32 v0;
    s32 y1;
    s32 v1;
    s32 g;
    s32 x1;
    s32 u0;
    u32 b;
    s8 *px;
    s32 n;
    s32 pal;
    V_31B310 *v;
    v = p->v;
    pal = p->pal;
    px = p->px;
    {
        s32 c = v->col;
        a = (c & 0xFF000000) >> 24;
        r = (c & 0xFF0000) >> 16;
        g = (c & 0xFF00) >> 8;
        b = c & 0xFF;
    }
    a = (s32)(a + 1) >> 1;
    r = (s32)(r + 1) >> 1;
    g = (s32)(g + 1) >> 1;
    b = (s32)(b + 1) >> 1;
    if (g_fade_flags & 2) {
        r = g = b = (s32)((1.0 - g_fade_level) * 128.0);
    }
    stage_quad_place(&fa, &fb, &fc);
    if (fc < 0.999f) {
        x0 = (v[0].x - 0.1) * 16.0;
        x1 = (v[3].x + 0.1) * 16.0;
        y0 = (v[0].y - 0.1) * 16.0;
        y1 = (v[3].y + 0.1) * 16.0;
    } else {
        x0 = v[0].x * 16.0f;
        x1 = v[3].x * 16.0f;
        y0 = v[0].y * 16.0f;
        y1 = v[3].y * 16.0f;
    }
    u0 = v[0].u * 512.0;
    u1 = v[3].u * 512.0;
    v0 = v[0].v * 512.0;
    v1 = v[3].v * 512.0;
    n = p->n;
    if (pal != D_01DA4780) {
        sceGsSetDefLoadImage(D_70000000, 0x3E80, 1, 2, 0, 0, 16, 16);
        ps2_FlushCache(0);
        sceGsExecLoadImage(D_70000000, (void *)pal);
        sceGsSyncPath(0, 0);
        D_01DA4780 = pal;
    }
    if (px != D_01DA4790[n]) {
        sceGsSetDefLoadImage(D_70000060, D_004037B0[n], 8, 0x13, 0, 0, 0x200, 0x200);
        ps2_FlushCache(0);
        sceGsExecLoadImage(D_70000060, px);
        sceGsSyncPath(0, 0);
        D_01DA4790[n] = px;
    }
    g_packet_at = D_700000D0;
    ((u64 *)g_packet_at)[0] = (u64)4 | (u64)0x10000000 << 32;
    ((u64 *)g_packet_at)[1] = 0xE;
    ((u64 *)g_packet_at)[2] = 0;
    ((u64 *)g_packet_at)[3] = 0x3F;
    ((u64 *)g_packet_at)[4] = (u64)D_004037B0[n] | (u64)8 << 14 | (u64)0x13 << 20 | (u64)9 << 26 | (u64)9 << 30 |
                             (u64)1 << 34 | (u64)0 << 35 | (u64)0x3E80 << 37 | (u64)2 << 51 | (u64)0 << 55 |
                             (u64)0 << 56 | (u64)1 << 61;
    ((u64 *)g_packet_at)[5] = 6;
    ((u64 *)g_packet_at)[6] = 0;
    ((u64 *)g_packet_at)[7] = 0x14;
    ((u64 *)g_packet_at)[8] = 5;
    ((u64 *)g_packet_at)[9] = 8;
    ((u64 *)g_packet_at)[10] = (u64)0x8001 | (u64)0x60AB4000 << 32;
    ((u64 *)g_packet_at)[11] = 0x513513;
    g_packet_at += 24;
    g_packet_at[0] = u0 * 16;
    g_packet_at[1] = v0 * 16;
    g_packet_at[2] = 0;
    g_packet_at[3] = 0;
    g_packet_at += 4;
    g_packet_at[0] = r;
    g_packet_at[1] = g;
    g_packet_at[2] = b;
    g_packet_at[3] = a;
    g_packet_at += 4;
    g_packet_at[0] = x0 + 0x8000;
    g_packet_at[1] = g_options_display ? (((s32)((u32)y0 + 0x8000) - 0x8000) * 448 / 480 + 0x8000) & ~0xF : y0 + 0x8000;
    g_packet_at[2] = -0x57CD;
    g_packet_at[3] = 0;
    g_packet_at += 4;
    g_packet_at[0] = u1 * 16;
    g_packet_at[1] = v1 * 16;
    g_packet_at[2] = 0;
    g_packet_at[3] = 0;
    g_packet_at += 4;
    g_packet_at[0] = r;
    g_packet_at[1] = g;
    g_packet_at[2] = b;
    g_packet_at[3] = a;
    g_packet_at += 4;
    g_packet_at[0] = x1 + 0x8000;
    g_packet_at[1] = g_options_display ? (((s32)((u32)y1 + 0x8000) - 0x8000) * 448 / 480 + 0x8000) : y1 + 0x8000;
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
