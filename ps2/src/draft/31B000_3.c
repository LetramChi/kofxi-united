/* 0x31B000-0x31BFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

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
    s32 n;
    s32 kC;
    V_31B310 v[4];
} P_31BDA0;

extern f32 g_fade_level;
extern s32 *g_packet_at;
extern s32 g_dma_gif;
extern s32 D_700000C0[];
extern s32 D_700000D0[];
extern s32 D_70000190[];
extern s8 *D_01DA4790;
extern s8 D_70000060[];
extern u8 g_fade_flags;
extern volatile u8 g_options_display;

extern s32 size_power_of_two(s32);
extern void sceGsSyncPath(s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s32, s32, s32, s32, s16, s16);
extern void sceGsExecLoadImage(void *, void *);
extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void stage_quad_place(f32 *, f32 *, f32 *);
extern void stage_quad_draw_8bit(P_31BDA0 *);

static int double_seen_31BDA0(double x) {
    return x < 0;
}

/* 0x31BDA0 */
void stage_quad_draw_8bit(P_31BDA0 *p) {
    s32 c;
    s32 r;
    s32 v0;
    s32 g;
    f32 fa;
    s32 u0;
    s32 v1;
    s32 w;
    s32 x0;
    s32 x1;
    f32 fb;
    s32 u1;
    s32 size[5] = {0, 0, 256, 128, 64};
    s32 y0;
    u32 a;
    s32 y1;
    u32 b;
    s8 *px;
    f32 fc;
    V_31B310 *v;
    w = size[p->n];
    v = p->v;
    px = p->px;
    c = v->col;
    a = (c & 0xFF000000) >> 24;
    r = (c & 0xFF0000) >> 16;
    g = (c & 0xFF00) >> 8;
    b = c & 0xFF;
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
    u0 = v[0].u * w;
    u1 = v[3].u * w;
    v0 = v[0].v * w;
    v1 = v[3].v * w;
    if (px != D_01DA4790) {
        sceGsSetDefLoadImage(D_70000060, 0x3480, 4, 0, 0, 0, w, w);
        ps2_FlushCache(0);
        sceGsExecLoadImage(D_70000060, px);
        sceGsSyncPath(0, 0);
        D_01DA4790 = px;
    }
    g_packet_at = D_700000D0;
    ((u64 *)g_packet_at)[0] = (u64)4 | (u64)0x10000000 << 32;
    ((u64 *)g_packet_at)[1] = 0xE;
    ((u64 *)g_packet_at)[2] = 0;
    ((u64 *)g_packet_at)[3] = 0x3F;
    g_packet_at += 8;
    ((u64 *)g_packet_at)[0] = (u64)0x3480 | (u64)4 << 14 | (u64)0 << 20 | (u64)size_power_of_two(w) << 26 |
                             (u64)size_power_of_two(w) << 30 | (u64)1 << 34 | (u64)0 << 35 | (u64)0 << 37 | (u64)0 << 51 |
                             (u64)0 << 55 | (u64)0 << 56 | (u64)1 << 61;
    ((u64 *)g_packet_at)[1] = 6;
    ((u64 *)g_packet_at)[2] = 0;
    ((u64 *)g_packet_at)[3] = 0x14;
    ((u64 *)g_packet_at)[4] = 5;
    ((u64 *)g_packet_at)[5] = 8;
    ((u64 *)g_packet_at)[6] = (u64)0x8001 | (u64)0x60AB4000 << 32;
    ((u64 *)g_packet_at)[7] = 0x513513;
    g_packet_at += 16;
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
