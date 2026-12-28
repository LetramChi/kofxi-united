/* 0x31A000-0x31AFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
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
    M_312CB0 *t;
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
} S_31A090;
typedef int __attribute__((mode(TI))) s128_1A0F90;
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

extern S_31A9D0 g_draws[];
extern s32 *g_packet_at;
extern s32 g_dma_gif;
extern s32 g_draws_count;
extern s32 D_01DA4380[];
extern s32 D_700000C0[];
extern s32 D_700000D0[];
extern s32 D_70000190[];
extern s8 *D_01DA4790;
extern s8 D_70000060[];
extern u16 scene;
extern volatile u8 g_options_display;

extern s32 size_power_of_two(s32);
extern void sceGsSyncPath(s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s32, s32, s32, s32, s16, s16);
extern void sceGsExecLoadImage(void *, void *);
extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void clip_sprite_draw_4bit(void);
extern void clip_sprite_draw_4bit_large(void);
extern void clip_sprite_draw_8bit(void);
extern void clip_sprite_draw_16bit(void);
extern void clip_sprite_draw_16bit_wide(void);
extern void clip_sprite_draw_16bit_tall(void);
extern void clip_sprite_draw_16bit_large(void);
extern void clip_sprite_draw_tiled(S_31A090 *);
extern void scaled_sprite_add(T_31A9D0 *, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, u32, u32, u16);
extern void scaled_sprite_add_2(T_31A9D0 *, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, u32, u32, u16, s32);

static inline s32 adj_31A090(u32 y) {
    return g_options_display ? (((s32)y - 0x8000) * 448 / 480 + 0x8000) & ~0xF : y;
}

/* 0x31A090 */
void clip_sprite_draw_tiled(S_31A090 *p) {
    u32 u1;
    u32 i;
    u32 b;
    s32 dx;
    M_312CB0 *t;
    u32 v1;
    s32 a;
    s32 j;
    s32 x0;
    u32 ok;
    u8 *px;
    s32 size;
    u64 *d;
    u32 tw;
    s32 y;
    u32 cols;
    s32 dy;
    u32 rows;
    u32 r;
    s32 tfx;
    u32 g;
    u32 th;
    S_31A090 *s;
    s32 x;
    s = (S_31A090 *)((s32)p + 0);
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
    dx = tw * s->sx;
    u1 = tw * 16;
    x = s->x;
    if (s->flip & 1) {
        dx = -dx;
        x += s->w;
    }
    x0 = x;
    dy = th * s->sy;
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
    for (j = 0; j < rows; j++) {
        x = x0;
        for (i = 0; i < cols; i++) {
            ok = 1;
            if ((s->flip & 1) == 0) {
                if (x + dx < 0) {
                    ok = 0;
                }
                if (x > 640) {
                    ok = 0;
                }
            } else {
                if (x < 0) {
                    ok = 0;
                }
                if (x + dx > 640) {
                    ok = 0;
                }
            }
            if ((s->flip & 2) == 0) {
                if (y + dy < 0) {
                    ok = 0;
                }
                if (y > 480) {
                    ok = 0;
                }
            } else {
                if (y < 0) {
                    ok = 0;
                }
                if (y + dy > 480) {
                    ok = 0;
                }
            }
            if (ok) {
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
                d[6] = (u64)0x8001 | (u64)0x60AB4000 << 32;
                d[7] = 0x513513;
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
                g_packet_at[0] = x * 16 + 0x6C00;
                g_packet_at[1] = adj_31A090((y) * 16 + 0x7100);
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
                g_packet_at[0] = (x + dx) * 16 + 0x6C00;
                g_packet_at[1] = g_options_display
                                    ? (((s32)((u32)((y + dy) * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF
                                    : (y + dy) * 16 + 0x7100;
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
            x += dx;
        }
        y += dy;
    }
}

/* 0x31A9D0 */
void scaled_sprite_add(T_31A9D0 *t, s32 i, s32 a, s32 b, f32 z, f32 sx, f32 sy, s32 x, s32 y, s32 c, s32 u, s32 v, u32 w,
                   u32 h, u16 ang) {
    s32 ww;
    u8 k8;
    s32 x2;
    s32 y2;
    s32 hh;
    s32 n;
    s32 r0;
    s32 b0;
    S_31A9D0 *e;
    n = (w * sx) / 2;
    hh = (h * sy) / 2;
    x2 = x + ((f32)n);
    y2 = y + ((f32)hh);
    r0 = x2 + n;
    ww = y2 - hh;
    b0 = y2 + hh;
    if (((x2 - n) > 0x280) || (r0 < 0)) {
        return;
    }
    if ((ww > 0x1E0) || (b0 < 0)) {
        return;
    }
    if (g_draws_count >= 400) {
        *((s32 *)1) = 1;
    }
    e = &g_draws[g_draws_count++];
    e->z = ((u32)(1000.0f * z)) + 0x80000000;
    e->t = t;
    t = e->t;
    e->k4 = 0;
    e->x = x2;
    e->y = y2;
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
    e->ang = (ang * 360) / 36000u;
    e->fn = clip_sprite_draw_4bit;
    if (ang) {
        e->fn = clip_sprite_draw_4bit_large;
    }
    if ((t->w > 0x100) || (t->h > 0x100)) {
        e->fn = clip_sprite_draw_16bit;
        n = t->b18;
        if ((t->w == 0x400) && (n != 2)) {
            e->fn = clip_sprite_draw_16bit_wide;
            if ((scene == 0x303) || (scene == 0x102)) {
                e->fn = clip_sprite_draw_16bit_tall;
            }
        }
        if (ang) {
            e->fn = clip_sprite_draw_16bit_large;
        }
    }
    if (((*((s32 *)(&t->b18))) & 0xFF00) == 0x700) {
        if ((t->w > 0x100) || (t->h > 0x100)) {
            *((s32 *)1) = 1;
        }
        e->k4 = D_01DA4380[i];
        e->fn = clip_sprite_draw_8bit;
    }
}

/* 0x31AD50 */
void scaled_sprite_add_2(T_31A9D0 *t, s32 i, s32 a, s32 b, f32 z, f32 sx, f32 sy, s32 x, s32 y, s32 c, s32 u, s32 v, u32 w,
                   u32 h, u16 ang, s32 q) {
    s32 ww;
    u8 k8;
    s32 x2;
    s32 y2;
    s32 hh;
    s32 n;
    s32 r0;
    s32 b0;
    S_31A9D0 *e;
    n = (w * sx) / 2;
    hh = (h * sy) / 2;
    x2 = x + ((f32)n);
    y2 = y + ((f32)hh);
    r0 = x2 + n;
    ww = y2 - hh;
    b0 = y2 + hh;
    if (((x2 - n) > 0x280) || (r0 < 0)) {
        return;
    }
    if ((ww > 0x1E0) || (b0 < 0)) {
        return;
    }
    if (g_draws_count >= 400) {
        *((s32 *)1) = 1;
    }
    e = &g_draws[g_draws_count++];
    e->z = ((u32)(1000.0f * z)) + 0x80000000;
    e->t = t;
    t = e->t;
    e->k4 = 0;
    e->x = x2;
    e->y = y2;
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
    e->ang = (ang * 360) / 36000u;
    e->k40 = q;
    e->fn = clip_sprite_draw_4bit;
    if (ang) {
        e->fn = clip_sprite_draw_4bit_large;
    }
    if ((t->w > 0x100) || (t->h > 0x100)) {
        e->fn = clip_sprite_draw_16bit;
        n = t->b18;
        if ((t->w == 0x400) && (n != 2)) {
            e->fn = clip_sprite_draw_16bit_wide;
            if ((scene == 0x303) || (scene == 0x102)) {
                e->fn = clip_sprite_draw_16bit_tall;
            }
        }
        if (ang) {
            e->fn = clip_sprite_draw_16bit_large;
        }
    }
    if (((*((s32 *)(&t->b18))) & 0xFF00) == 0x700) {
        if ((t->w > 0x100) || (t->h > 0x100)) {
            *((s32 *)1) = 1;
        }
        e->k4 = D_01DA4380[i];
        e->fn = clip_sprite_draw_8bit;
    }
}
