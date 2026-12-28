/* 0x316000-0x316FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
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
extern s32 D_01DA4780;
extern s32 D_01DA4794;
extern s32 D_01DA4798;
extern s32 D_01DA479C;
extern s32 D_700000C0[];
extern s32 D_700000D0[];
extern s32 D_70000190[];
extern s8 *D_01DA4790;
extern s8 D_70000000[];
extern s8 D_70000060[];
extern volatile u8 g_options_display;

extern s32 size_power_of_two(s32);
extern void sceGsSyncPath(s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s32, s32, s32, s32, s16, s16);
extern void sceGsExecLoadImage(void *, void *);
extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void clip_sprite_draw_8bit(S_314E40 *);
extern void clip_sprite_draw_16bit(S_314E40 *);

/* 0x316370 */
void clip_sprite_draw_8bit(S_314E40 *p) {
    s32 x0;
    u32 u1;
    u64 *d;
    s32 y0;
    u32 b;
    s32 x1;
    s32 y1;
    T_313590 *t;
    u32 g;
    u32 r;
    f32 f;
    s32 a;
    u32 tw;
    f32 fy;
    u32 v0;
    u32 th;
    S_314E40 *s;
    s32 v1;
    u32 u0;
    f32 fx;
    s32 tfx;
    s = (S_314E40 *)((s32)p + 0);
    t = s->t;
    fx = s->x;
    fy = s->y;
    tw = t->w;
    th = t->h;
    if ((s->flip & 1) == 0) {
        x0 = fx - s->ox * s->sx;
        f = fx + s->sx * (s->w - s->ox);
        x1 = f;
        if (x1 != f) {
            x1++;
        }
    } else {
        x1 = fx - s->ox * s->sx;
        f = fx + s->sx * (s->w - s->ox);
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
    if (s->pal != D_01DA4780) {
        sceGsSetDefLoadImage(D_70000000, 0x3E80, 1, 2, 0, 0, 16, 16);
        ps2_FlushCache(0);
        sceGsExecLoadImage(D_70000000, (void *)s->pal);
        sceGsSyncPath(0, 0);
        D_01DA4780 = s->pal;
    }
    if (t->px != D_01DA4790) {
        sceGsSetDefLoadImage(D_70000060, 0x3480, 4, 0x13, 0, 0, tw, th);
        ps2_FlushCache(0);
        sceGsExecLoadImage(D_70000060, t->px);
        sceGsSyncPath(0, 0);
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
    d[0] = (u64)0x3480 | (u64)4 << 14 | (u64)0x13 << 20 | (u64)size_power_of_two(tw) << 26 | (u64)size_power_of_two(th) << 30 |
           (u64)1 << 34 | (u64)tfx << 35 | (u64)0x3E80 << 37 | (u64)2 << 51 | (u64)0 << 55 | (u64)0 << 56 |
           (u64)1 << 61;
    d[1] = 6;
    d[2] = 0;
    d[3] = 0x14;
    d[4] = 5;
    d[5] = 8;
    d[6] = (u64)0x8001 | (u64)0x60AB4000 << 32;
    d[7] = 0x513513;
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
    g_packet_at[0] = x0 * 16 + 0x6C00;
    g_packet_at[1] =
        g_options_display ? (((s32)((u32)((y0) * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF : (y0) * 16 + 0x7100;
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
        g_options_display ? (((s32)((u32)((y1) * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) : (y1) * 16 + 0x7100;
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

/* 0x316BB0 */
void clip_sprite_draw_16bit(S_314E40 *p) {
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    s32 j;
    s32 last;
    u32 r;
    u32 g;
    u32 b;
    s32 a;
    s32 psm;
    s32 u1;
    s32 v1;
    u32 rows;
    s32 tfx;
    u64 *d;
    f32 fx;
    f32 fy;
    f32 f;
    T_313590 *t;
    u32 tw;
    u32 th;
    s32 u;
    s32 v;
    s32 i;
    s32 size;
    u32 cols;
    s8 *px;
    s32 ok;
    s32 du0;
    s32 dv0;
    s32 du1;
    s32 dv1;
    s32 xa;
    s32 xb;
    s32 ya;
    s32 yb;
    S_314E40 *s;
    s = (S_314E40 *)((s32)p + 0);
    t = s->t;
    fx = s->x;
    fy = s->y;
    tw = t->w;
    th = t->h;
    psm = t->psm;
    px = t->px;
    if ((s->flip & 1) == 0) {
        x0 = fx - s->ox * s->sx;
        f = fx + s->sx * (s->w - s->ox);
        x1 = f;
        if (x1 != f) {
            x1++;
        }
    } else {
        x0 = fx - s->ox * s->sx;
        f = fx + s->sx * (s->w - s->ox);
        x1 = f;
        if (x0 != f) {
            x1++;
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
        y0 = fy - s->oy * s->sy;
        f = fy + s->sy * (s->h - s->oy);
        y1 = f;
        if (y1 != f) {
            y1++;
        }
    }
    u = s->u;
    v = s->v;
    u1 = u + s->w;
    v1 = v + s->h;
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
    cols = tw >> 8;
    rows = th >> 8;
    size = 0x20000;
    if (psm == 2) {
        size = 0x40000;
    }
    for (j = 0; j < rows; j++) {
        for (i = 0; i < cols; i++) {
            ok = 1;
            if (u1 < i * 256 || u >= (i + 1) * 256) {
                ok = 0;
            } else if (v1 < j * 256 || v >= (j + 1) * 256) {
                ok = 0;
            }
            if (ok) {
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
                du0 = u < i * 256 ? 0 : u - i * 256;
                dv0 = v < j * 256 ? 0 : v - j * 256;
                du1 = (i + 1) * 256 < u1 ? 0x100 : u1 - i * 256;
                if (v1 > (j + 1) * 256) {
                    last = 0;
                    dv1 = 0x100;
                } else {
                    dv1 = v1 - j * 256;
                    last = 1;
                }
                if ((s->flip & 1) == 0) {
                    xa = x0 + s->sx * (du0 + i * 256 - u);
                    xb = x0 + s->sx * (du1 + i * 256 - u);
                } else {
                    xa = x1 - s->sx * (du0 + i * 256 - u);
                    xb = x1 - s->sx * (du1 + i * 256 - u);
                }
                if ((s->flip & 2) == 0) {
                    ya = y0 + s->sy * (s32)(dv0 + j * 256 - v);
                    yb = y0 + s->sy * (s32)(dv1 + j * 256 - v);
                } else {
                    ya = y1 - s->sy * (s32)(dv0 + j * 256 - v);
                    yb = y1 - s->sy * (s32)(dv1 + j * 256 - v);
                }
                g_packet_at = D_700000D0;
                d = (u64 *)g_packet_at;
                d[0] = (u64)4 | (u64)0x10000000 << 32;
                d[1] = 0xE;
                d[2] = 0;
                d[3] = 0x3F;
                if (psm != 2) {
                    d[4] = (u64)0x3480 | (u64)4 << 14 | (u64)2 << 20 | (u64)8 << 26 | (u64)8 << 30 | (u64)1 << 34 |
                           (u64)tfx << 35 | (u64)0 << 37 | (u64)0 << 51 | (u64)0 << 55 | (u64)0 << 56 | (u64)1 << 61;
                } else {
                    d[4] = (u64)0x3480 | (u64)4 << 14 | (u64)0 << 20 | (u64)8 << 26 | (u64)8 << 30 | (u64)1 << 34 |
                           (u64)tfx << 35 | (u64)0 << 37 | (u64)0 << 51 | (u64)0 << 55 | (u64)0 << 56 | (u64)1 << 61;
                }
                ((u64 *)g_packet_at)[5] = 6;
                ((u64 *)g_packet_at)[6] = 0;
                ((u64 *)g_packet_at)[7] = 0x14;
                ((u64 *)g_packet_at)[8] = 5;
                ((u64 *)g_packet_at)[9] = 8;
                ((u64 *)g_packet_at)[10] = (u64)0x8001 | (u64)0x60AB4000 << 32;
                ((u64 *)g_packet_at)[11] = 0x513513;
                g_packet_at += 24;
                g_packet_at[0] = du0 * 16 + 8;
                g_packet_at[1] = dv0 * 16 + 8;
                g_packet_at[2] = 0;
                g_packet_at[3] = 0;
                g_packet_at += 4;
                g_packet_at[0] = r;
                g_packet_at[1] = g;
                g_packet_at[2] = b;
                g_packet_at[3] = a;
                g_packet_at += 4;
                g_packet_at[0] = xa * 16 + 0x6C00;
                g_packet_at[1] = g_options_display ? (((s32)((u32)(ya * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF
                                           : ya * 16 + 0x7100;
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
                g_packet_at[0] = xb * 16 + 0x6C00;
                if (last) {
                    g_packet_at[1] = g_options_display ? (((s32)((u32)(yb * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000)
                                               : yb * 16 + 0x7100;
                } else {
                    g_packet_at[1] = g_options_display ? (((s32)((u32)(yb * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF
                                               : yb * 16 + 0x7100;
                }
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
            px += size;
        }
    }
}
