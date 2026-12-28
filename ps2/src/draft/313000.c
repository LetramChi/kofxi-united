/* 0x313000-0x313FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 q[0xC];
    s32 off;
    s16 w;
    s16 h;
    u8 cols;
    u8 rows;
    u16 k16;
    u8 psm;
} M_312CB0;
typedef struct {
    s8 q[0x18];
    u8 psm;
    s8 q1[3];
    u16 w;
    u16 h;
    s8 px[1];
} T_313590;
typedef struct {
    M_312CB0 *t;
    u32 col;
    s32 kC;
    s32 x;
    s32 y;
    s32 flip;
    s32 w;
    s32 h;
    u32 sx;
    u32 sy;
    s32 ang;
    s32 cx;
    s32 cy;
} B_313590;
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
extern void textured_sprite_draw_large(B_313590 *);

static inline s32 adj_313590(u32 y) {
    return g_options_display ? (((s32)y - 0x8000) * 448 / 480 + 0x8000) & ~0xF : y;
}

static int double_seen_313590(double x) {
    return x < 0;
}

/* 0x313590 */
void textured_sprite_draw_large(B_313590 *p) {
    u32 u1;
    u32 v1;
    s32 i;
    s32 j;
    u32 x0;
    s32 y;
    s32 dx;
    s32 dy;
    s32 tw;
    s32 th;
    u32 size;
    s32 k;
    u8 *px;
    s32 a;
    s32 xs[4];
    s32 cx;
    u32 r;
    s32 ys[4];
    f32 sn;
    M_312CB0 *t;
    u32 g;
    u32 rows;
    s32 tfx;
    u32 cols;
    s32 cy;
    u64 *d;
    u32 b;
    f32 cs;
    B_313590 *s;
    s32 x;

    s = (B_313590 *)((s32)p + 0);
    t = s->t;
    cols = t->cols;
    rows = t->rows;
    tw = t->w;
    th = t->h;
    px = (u8 *)t + t->off;
    size = tw * th * 2;
    if (t->psm == 2) {
        size = tw * th * 4;
    }
    if (t->k16) {
        *(s32 *)1 = 1;
    }
    dx = (tw * s->sx) >> 8;
    u1 = tw * 16;
    x = s->x;
    if (s->flip & 1) {
        x += s->w;
        dx = -dx;
    }
    x0 = x;
    dy = (th * s->sy) >> 8;
    v1 = th * 16;
    y = s->y;
    if (s->flip & 2) {
        y += s->h;
        dy = -dy;
    }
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
    for (j = 0; j < rows; j++) {
        x = x0;
        for (i = 0; i < cols; i++) {
            xs[0] = xs[2] = x;
            xs[1] = xs[3] = x + dx;
            ys[0] = ys[1] = y;
            ys[2] = ys[3] = y + dy;
            cx = s->cx;
            cy = s->cy;
            for (k = 0; k < 4; k++) {
                s32 a, c;
                xs[k] = xs[k] - cx;
                ys[k] = ys[k] - cy;
                a = xs[k];
                c = ys[k];
                xs[k] = 0.5 + (f64)(a * cs - c * sn);
                ys[k] = 0.5 + (f64)(a * sn + c * cs);
                xs[k] += cx;
                ys[k] += cy;
            }

            if (px != (u8 *)D_01DA4790) {
                if (t->psm != 2) {
                    sceGsSetDefLoadImage(D_70000060, 0x3480, 4, 2, 0, 0, tw, th);
                    ps2_FlushCache(0);
                    sceGsExecLoadImage(D_70000060, px);
                    sceGsSyncPath(0, 0);
                } else {
                    sceGsSetDefLoadImage(D_70000060, 0x3480, 4, 0, 0, 0, tw, th);
                    ps2_FlushCache(0);
                    sceGsExecLoadImage(D_70000060, px);
                    sceGsSyncPath(0, 0);
                }
                D_01DA4790 = (s8 *)px;
            }
            px += size;
            g_packet_at = D_700000D0;
            d = (u64 *)g_packet_at;
            d[0] = (u64)4 | (u64)0x10000000 << 32;
            d[1] = 0xE;
            d[2] = 0;
            d[3] = 0x3F;
            g_packet_at += 8;
            d = (u64 *)g_packet_at;
            if (t->psm != 2) {
                d[0] = (u64)0x3480 | (u64)4 << 14 | (u64)2 << 20 | (u64)size_power_of_two(tw) << 26 |
                       (u64)size_power_of_two(th) << 30 | (u64)1 << 34 | (u64)tfx << 35 | (u64)0 << 37 | (u64)0 << 51 |
                       (u64)0 << 55 | (u64)0 << 56 | (u64)1 << 61;
            } else {
                d[0] = (u64)0x3480 | (u64)4 << 14 | (u64)0 << 20 | (u64)size_power_of_two(tw) << 26 |
                       (u64)size_power_of_two(th) << 30 | (u64)1 << 34 | (u64)tfx << 35 | (u64)0 << 37 | (u64)0 << 51 |
                       (u64)0 << 55 | (u64)0 << 56 | (u64)1 << 61;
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
            g_packet_at[0] = 8;
            g_packet_at[1] = 8;
            g_packet_at[2] = 0;
            g_packet_at[3] = 0;
            g_packet_at += 4;
            g_packet_at[0] = r;
            g_packet_at[1] = g;
            g_packet_at[2] = b;
            g_packet_at[3] = a;
            g_packet_at += 4;
            g_packet_at[0] = xs[0] * 16 + 0x6C00;
            g_packet_at[1] = g_options_display ? (((s32)((u32)(ys[0] * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF
                                       : ys[0] * 16 + 0x7100;
            g_packet_at[2] = -0x57CD;
            g_packet_at[3] = 0;
            g_packet_at += 4;
            g_packet_at[0] = u1;
            g_packet_at[1] = 8;
            g_packet_at[2] = 0;
            g_packet_at[3] = 0;
            g_packet_at += 4;
            g_packet_at[0] = r;
            g_packet_at[1] = g;
            g_packet_at[2] = b;
            g_packet_at[3] = a;
            g_packet_at += 4;
            g_packet_at[0] = xs[1] * 16 + 0x6C00;
            g_packet_at[1] = g_options_display ? (((s32)((u32)(ys[1] * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF
                                       : ys[1] * 16 + 0x7100;
            g_packet_at[2] = -0x57CD;
            g_packet_at[3] = 0;
            g_packet_at += 4;
            g_packet_at[0] = 8;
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
            g_packet_at[1] = g_options_display ? (((s32)((u32)(ys[2] * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF
                                       : ys[2] * 16 + 0x7100;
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
            g_packet_at[1] = g_options_display ? (((s32)((u32)(ys[3] * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF
                                       : ys[3] * 16 + 0x7100;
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
            x += dx;
        }
        y += dy;
    }
}
