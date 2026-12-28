/* 0x315000-0x315FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 q[0x18];
    u8 psm;
    s8 q1[3];
    u16 w;
    u16 h;
    s8 px[1];
} T_313590;
typedef struct {
    T_313590 *t;
    s32 pal;
    u32 col;
    s32 kC;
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
    s32 ang;
    s32 k40;
    s8 q[0xCC];
    u32 z;
    void (*fn)(void);
} S_314E40;
typedef int __attribute__((mode(TI))) s128_1A0F90;

extern s32 *g_packet_at;
extern s32 g_dma_gif;
extern s32 D_700000C0[];
extern s32 D_700000D0[];
extern s32 D_700001F0[];
extern s8 *D_01DA4790;
extern s8 D_70000060[];
extern volatile u8 g_options_display;

extern f32 sine_degrees(s32);
extern f32 cosine_degrees(s32);
extern s32 size_power_of_two(s32);
extern void sceGsSyncPath(s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s32, s32, s32, s32, s16, s16);
extern void sceGsExecLoadImage(void *, void *);
extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void clip_sprite_draw_4bit_large(S_314E40 *);

/* 0x315700 */
void clip_sprite_draw_4bit_large(S_314E40 *p) {
    u32 u0;
    s32 xs[4];
    f32 fx;
    s32 x1;
    u32 u1;
    u32 g;
    s32 x0;
    s32 ys[4];
    u64 *d;
    u32 r;
    s32 psm;
    s32 y0;
    s32 i;
    f32 f;
    s32 y1;
    s32 tw;
    u32 b;
    u32 a;
    u32 v0;
    f32 fy;
    f32 sn;
    T_313590 *t;
    f32 cs;
    S_314E40 *s;
    u32 v1;
    s32 tfx;
    u32 th;
    s = (S_314E40 *)((s32)p + 0);
    t = s->t;
    fx = s->x;
    fy = s->y;
    tw = t->w;
    th = t->h;
    psm = t->psm;
    if ((s->flip & 1) == 0) {
        x0 = fx - s->ox * s->sx;
        f = fx + s->sx * (s->w - s->ox);
        x1 = f;
        if (x1 != f) {
            x1++;
        }
    } else {
        x1 = fx - s->ox * s->sx;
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
        y1 = fy + s->oy * s->sy;
        f = fy - s->sy * (s->h - s->oy);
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
    if (s->kC & 0xFFFFFF) {
        tfx = 3;
        {
            s32 k = (s->kC & 0xFF0000) >> 16;
            a += k >> 1;
        }
    }
    sn = sine_degrees(s->ang);
    cs = cosine_degrees(s->ang);
    xs[0] = xs[2] = x0;
    xs[1] = xs[3] = x1;
    ys[0] = ys[1] = y0;
    ys[2] = ys[3] = y1;
    for (i = 0; i < 4; i++) {
        s32 a, c;
        xs[i] = xs[i] - fx;
        ys[i] = ys[i] - fy;
        a = xs[i];
        c = ys[i];
        xs[i] = 0.5 + (f64)(a * cs - c * sn);
        ys[i] = 0.5 + (f64)(a * sn + c * cs);
        xs[i] += fx;
        ys[i] += fy;
    }
    if (t->px != D_01DA4790) {
        if (psm != 2) {
            sceGsSetDefLoadImage(D_70000060, 0x3480, 4, 2, 0, 0, tw, th);
            ps2_FlushCache(0);
            sceGsExecLoadImage(D_70000060, t->px);
            sceGsSyncPath(0, 0);
        } else {
            sceGsSetDefLoadImage(D_70000060, 0x3480, 4, 0, 0, 0, tw, th);
            ps2_FlushCache(0);
            sceGsExecLoadImage(D_70000060, t->px);
            sceGsSyncPath(0, 0);
        }
        D_01DA4790 = t->px;
    }
    g_packet_at = D_700000D0;
    d = (u64 *)g_packet_at;
    d[0] = (u64)4 | (u64)0x10000000 << 32;
    d[1] = 0xE;
    d[2] = 0;
    d[3] = 0x3F;
    g_packet_at += 8;
    d = (u64 *)g_packet_at;
    if (psm != 2) {
        d[0] = (u64)0x3480 | (u64)4 << 14 | (u64)2 << 20 | (u64)size_power_of_two(tw) << 26 | (u64)size_power_of_two(th) << 30 |
               (u64)1 << 34 | (u64)tfx << 35 | (u64)0 << 37 | (u64)0 << 51 | (u64)0 << 55 | (u64)0 << 56 | (u64)1 << 61;
    } else {
        d[0] = (u64)0x3480 | (u64)4 << 14 | (u64)0 << 20 | (u64)size_power_of_two(tw) << 26 | (u64)size_power_of_two(th) << 30 |
               (u64)1 << 34 | (u64)tfx << 35 | (u64)0 << 37 | (u64)0 << 51 | (u64)0 << 55 | (u64)0 << 56 | (u64)1 << 61;
    }
    d = (u64 *)g_packet_at;
    d[1] = 6;
    d[2] = 0;
    d[3] = 0x14;
    d[4] = 5;
    d[5] = 8;
    d[6] = (u64)0x8001 | (u64)0xC0AA4000 << 32;
    d[7] = (u64)0x5135 << 32 | 0x13513513;
    g_packet_at += 16;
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
    g_packet_at[0] = xs[0] * 16 + 0x6C00;
    g_packet_at[1] = g_options_display ? (((s32)((u32)((ys[0]) * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF
                               : (ys[0]) * 16 + 0x7100;
    g_packet_at[2] = -0x57CD;
    g_packet_at[3] = 0;
    g_packet_at += 4;
    g_packet_at[0] = u1;
    g_packet_at[1] = v0;
    g_packet_at[2] = 0;
    g_packet_at[3] = 0;
    g_packet_at += 4;
    g_packet_at[0] = r;
    g_packet_at[1] = g;
    g_packet_at[2] = b;
    g_packet_at[3] = a;
    g_packet_at += 4;
    g_packet_at[0] = xs[1] * 16 + 0x6C00;
    g_packet_at[1] =
        g_options_display ? (((s32)((u32)((ys[1]) * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) : (ys[1]) * 16 + 0x7100;
    g_packet_at[2] = -0x57CD;
    g_packet_at[3] = 0;
    g_packet_at += 4;
    g_packet_at[0] = u0;
    g_packet_at[1] = v1;
    g_packet_at[2] = 0;
    g_packet_at[3] = 0;
    g_packet_at += 4;
    g_packet_at[0] = r;
    g_packet_at[1] = g;
    g_packet_at[2] = b;
    g_packet_at[3] = a;
    g_packet_at += 4;
    g_packet_at[0] = xs[2] * 16 + 0x6C00;
    g_packet_at[1] =
        g_options_display ? (((s32)((u32)((ys[2]) * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) : (ys[2]) * 16 + 0x7100;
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
    g_packet_at[0] = xs[3] * 16 + 0x6C00;
    g_packet_at[1] =
        g_options_display ? (((s32)((u32)((ys[3]) * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) : (ys[3]) * 16 + 0x7100;
    g_packet_at[2] = -0x57CD;
    g_packet_at[3] = 0;
    g_packet_at += 4;
    *(s128_1A0F90 *)D_700000C0 = 0;
    D_700000C0[0] = 0x10000012;
    *(s128_1A0F90 *)D_700001F0 = 0;
    D_700001F0[0] = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, D_700000C0);
    while (*(volatile s32 *)0x1000A000 & 0x100)
        ;
}
