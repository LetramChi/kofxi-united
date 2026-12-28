/* 0x319000-0x319FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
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
extern s32 D_01DA4794;
extern s32 D_01DA4798;
extern s32 D_01DA479C;
extern s32 D_700000C0[];
extern s32 D_700000D0[];
extern s32 D_700001F0[];
extern s8 *D_01DA4790;
extern s8 D_70000060[];
extern volatile u8 g_options_display;

extern f32 sine_degrees(s32);
extern f32 cosine_degrees(s32);
extern void sceGsSyncPath(s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s32, s32, s32, s32, s16, s16);
extern void sceGsExecLoadImage(void *, void *);
extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void clip_sprite_draw_16bit_large(S_314E40 *);

static int double_seen_319010(double x) {
    return x < 0;
}

/* 0x319010 */
void clip_sprite_draw_16bit_large(S_314E40 *p) {
    s32 x0;
    s32 xs[4];
    s32 ya;
    s32 x1;
    s32 tfx;
    s32 du1;
    f32 sn;
    s32 y0;
    s32 a;
    s32 i;
    s32 y1;
    f32 cs;
    u32 last;
    u32 th;
    s32 j;
    s32 v1;
    u32 g;
    f32 fx;
    f32 f;
    f32 fy;
    s32 dv0;
    u64 *d;
    s32 dv1;
    s32 xa;
    s32 k;
    s32 u1;
    s8 *px;
    u32 psm;
    s32 ys[4];
    s32 size;
    s32 du0;
    u32 tw;
    u32 rows;
    S_314E40 *s;
    s32 xb;
    T_313590 *t;
    u32 cols;
    u32 r;
    s32 u;
    u32 b;
    s32 v;
    s32 yb;
    s = (S_314E40 *)(((s32)p) + 0);
    t = s->t;
    fx = s->x;
    fy = s->y;
    tw = t->w;
    th = t->h;
    psm = t->psm;
    px = t->px;
    if ((s->flip & 1) == 0) {
        x0 = fx - (s->ox * s->sx);
        f = fx + (s->sx * (s->w - s->ox));
        x1 = f;
        if (x1 != f) {
            x1++;
        }
    } else {
        x0 = fx - (s->ox * s->sx);
        f = fx + (s->sx * (s->w - s->ox));
        x1 = f;
        if (x1 != f) {
            x1++;
        }
    }
    if ((s->flip & 2) == 0) {
        y0 = fy - (s->oy * s->sy);
        f = fy + (s->sy * (s->h - s->oy));
        y1 = f;
        if (y1 != f) {
            y1++;
        }
    } else {
        y0 = fy - (s->oy * s->sy);
        f = fy + (s->sy * (s->h - s->oy));
        y1 = f;
        if (y1 != f) {
            y1++;
        }
    }
    u = s->u;
    u1 = u + s->w;
    v = s->v;
    v1 = v + s->h;
    {
        s32 c = s->col;
        a = (c & 0xFF000000) >> 24;
        r = (c & 0xFF0000) >> 16;
        g = (c & 0xFF00) >> 8;
        b = c & 0xFF;
    }
    a = ((s32)(a + 1)) >> 1;
    r = ((s32)(r + 1)) >> 1;
    g = ((s32)(g + 1)) >> 1;
    b = ((s32)(b + 1)) >> 1;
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
    cols = tw >> 8;
    rows = th >> 8;
    size = 0x20000;
    if (psm == 2) {
        size = 0x40000;
    }
    for (j = 0; j < rows; j++) {
        for (i = 0; i < cols; i++) {
            yb = 1;
            if ((u1 < (i * 256)) || (u > ((i + 1) * 256))) {
                yb = 0;
            } else if ((v1 < (j * 256)) || (v > ((j + 1) * 256))) {
                yb = 0;
            }
            if (yb) {
                if (px != D_01DA4790) {
                    if (psm != 2) {
                        sceGsSetDefLoadImage(D_70000060, 0x3480, 4, 2, 0, 0, 0x100, 0x100);
                        ps2_FlushCache(0);
                        sceGsExecLoadImage(D_70000060, px);
                        sceGsSyncPath(0, 0);
                    } else {
                        sceGsSetDefLoadImage(D_70000060, 0x3480, 4, 0, 0, 0, 0x100, 0x100);
                        ps2_FlushCache(0);
                        sceGsExecLoadImage(D_70000060, px);
                        sceGsSyncPath(0, 0);
                    }
                    D_01DA4790 = px;
                    D_01DA4794 = 0;
                    D_01DA4798 = 0;
                    D_01DA479C = 0;
                }
                du0 = (u < (i * 256)) ? (0) : (u - (i * 256));
                dv0 = (v < (j * 256)) ? (0) : (v - (j * 256));
                du1 = (((i + 1) * 256) < u1) ? (0x100) : (u1 - (i * 256));
                dv1 = (v1 > ((j + 1) * 256)) ? (0x100) : (v1 - (j * 256));
                if ((s->flip & 1) == 0) {
                    xa = x0 + (s->sx * ((du0 + (i * 256)) - u));
                    xb = x0 + (s->sx * ((du1 + (i * 256)) - u));
                } else {
                    xa = x1 - (s->sx * ((du0 + (i * 256)) - u));
                    xb = x1 - (s->sx * ((du1 + (i * 256)) - u));
                }
                if ((s->flip & 2) == 0) {
                    ya = y0 + (s->sy * ((s32)((dv0 + (j * 256)) - v)));
                    yb = y0 + (s->sy * ((s32)((dv1 + (j * 256)) - v)));
                } else {
                    ya = y1 - (s->sy * ((s32)((dv0 + (j * 256)) - v)));
                    yb = y1 - (s->sy * ((s32)((dv1 + (j * 256)) - v)));
                }
                xs[0] = (xs[2] = xa);
                xs[1] = (xs[3] = xb);
                ys[0] = (ys[1] = ya);
                ys[2] = (ys[3] = yb);
                for (k = 0; k < 4; k++) {
                    s32 e;
                    s32 h;
                    xs[k] = xs[k] - fx;
                    ys[k] = ys[k] - fy;
                    e = xs[k];
                    h = ys[k];
                    xs[k] = 0.5 + ((f64)((e * cs) - (h * sn)));
                    ys[k] = 0.5 + ((f64)((e * sn) + (h * cs)));
                    xs[k] += fx;
                    ys[k] += fy;
                }
                g_packet_at = D_700000D0;
                d = (u64 *)g_packet_at;
                d[0] = ((u64)4) | (((u64)0x10000000) << 32);
                d[1] = 0xE;
                d[2] = 0;
                d[3] = 0x3F;
                if (psm != 2) {
                    d[4] = ((((((((((((u64)0x3480) | (((u64)4) << 14)) | (((u64)2) << 20)) | (((u64)8) << 26)) |
                                  (((u64)8) << 30)) |
                                 (((u64)1) << 34)) |
                                (((u64)tfx) << 35)) |
                               (((u64)0) << 37)) |
                              (((u64)0) << 51)) |
                             (0 << 55)) |
                            (((u64)0) << 56)) |
                           (((u64)1) << 61);
                } else {
                    d[4] = ((((((((((((u64)0x3480) | (((u64)4) << 14)) | (((u64)0) << 20)) | (((u64)8) << 26)) |
                                  (((u64)8) << 30)) |
                                 (((u64)1) << 34)) |
                                (((u64)tfx) << 35)) |
                               (((u64)0) << 37)) |
                              (((u64)0) << 51)) |
                             (((u64)0) << 55)) |
                            (((u64)0) << 56)) |
                           (((u64)1) << 61);
                }
                ((u64 *)g_packet_at)[5] = 6;
                ((u64 *)g_packet_at)[6] = 0;
                ((u64 *)g_packet_at)[7] = 0x14;
                ((u64 *)g_packet_at)[8] = 5;
                ((u64 *)g_packet_at)[9] = 8;
                ((u64 *)g_packet_at)[10] = ((u64)0x8001) | (((u64)0xC0AA4000) << 32);
                ((u64 *)g_packet_at)[11] = (((u64)0x5135) << 32) | 0x13513513;
                g_packet_at += 24;
                g_packet_at[0] = (du0 * 16) + 8;
                g_packet_at[1] = (dv0 * 16) + 8;
                g_packet_at[2] = 0;
                g_packet_at[3] = 0;
                g_packet_at += 4;
                g_packet_at[0] = r;
                g_packet_at[1] = g;
                g_packet_at[2] = b;
                g_packet_at[3] = a;
                g_packet_at += 4;
                g_packet_at[0] = (xs[0] * 16) + 0x6C00;
                g_packet_at[1] =
                    (g_options_display)
                        ? (((((((s32)(((u32)(ys[0] * 16)) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                        : ((ys[0] * 16) + 0x7100);
                g_packet_at[2] = -0x57CD;
                g_packet_at[3] = 0;
                g_packet_at += 4;
                g_packet_at[0] = du1 * 16;
                g_packet_at[1] = dv0 * 16;
                g_packet_at[2] = 0;
                g_packet_at[3] = 0;
                g_packet_at += 4;
                g_packet_at[0] = r;
                g_packet_at[1] = g;
                g_packet_at[2] = b;
                g_packet_at[3] = a;
                g_packet_at += 4;
                g_packet_at[0] = (xs[1] * 16) + 0x6C00;
                g_packet_at[1] =
                    (g_options_display)
                        ? (((((((s32)(((u32)(ys[1] * 16)) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                        : ((ys[1] * 16) + 0x7100);
                g_packet_at[2] = -0x57CD;
                g_packet_at[3] = 0;
                g_packet_at += 4;
                g_packet_at[0] = du0 * 16;
                g_packet_at[1] = dv1 * 16;
                g_packet_at[2] = 0;
                g_packet_at[3] = 0;
                g_packet_at += 4;
                g_packet_at[0] = r;
                g_packet_at[1] = g;
                g_packet_at[2] = b;
                g_packet_at[3] = a;
                g_packet_at += 4;
                g_packet_at[0] = (xs[2] * 16) + 0x6C00;
                g_packet_at[1] =
                    (g_options_display)
                        ? (((((((s32)(((u32)(ys[2] * 16)) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                        : ((ys[2] * 16) + 0x7100);
                g_packet_at[2] = -0x57CD;
                g_packet_at[3] = 0;
                g_packet_at += 4;
                g_packet_at[0] = du1 * 16;
                g_packet_at[1] = dv1 * 16;
                g_packet_at[2] = 0;
                g_packet_at[3] = 0;
                g_packet_at += 4;
                g_packet_at[0] = r;
                g_packet_at[1] = g;
                g_packet_at[2] = b;
                g_packet_at[3] = a;
                g_packet_at += 4;
                g_packet_at[0] = (xs[3] * 16) + 0x6C00;
                g_packet_at[1] =
                    (g_options_display)
                        ? (((((((s32)(((u32)(ys[3] * 16)) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                        : ((ys[3] * 16) + 0x7100);
                g_packet_at[2] = -0x57CD;
                g_packet_at[3] = 0;
                g_packet_at += 4;
                *((s128_1A0F90 *)D_700000C0) = 0;
                D_700000C0[0] = 0x10000012;
                *((s128_1A0F90 *)D_700001F0) = 0;
                D_700001F0[0] = 0x70000000;
                ps2_FlushCache(0);
                sceDmaSend(g_dma_gif, D_700000C0);
                while ((*((volatile s32 *)0x1000A000)) & 0x100)
                    ;
            }
            px += size;
        }
    }
}
