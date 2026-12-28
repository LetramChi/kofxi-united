/* 0x314000-0x314FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 col;
} E_314180;
typedef struct {
    u32 n;
    E_314180 e[1];
} P_314180;
typedef struct {
    u32 col;
    f32 x;
    f32 y;
    f32 r;
    u32 n;
} P_3145A0;
typedef struct {
    s8 q[0x18];
    u32 kind;
    u16 w;
    u16 h;
} T_314AB0;
typedef struct {
    T_314AB0 *t;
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
} S_314AB0;
typedef struct {
    u16 n;
    s16 x;
    s16 y;
    s8 q6[2];
    f32 z;
    u16 kC;
    u16 kE;
    u16 w;
    u16 h;
    u8 k14;
    s8 q15[3];
    f32 sx;
    f32 sy;
    u32 k20;
    s32 k24;
    s8 q28[12];
    s32 k34;
    s8 q38[12];
    f32 cx;
    f32 cy;
    s8 q4C[12];
    s32 ang;
} O_314AB0;
typedef struct {
    s32 a;
    u32 b;
    T_314AB0 *t;
} E_314AB0;

extern S_314AB0 g_draws[];
extern s32 *g_packet_at;
extern s32 g_dma_gif;
extern s32 g_draws_count;
extern s32 D_700000C0[];
extern s32 D_700000D0[];
extern u16 scene;
extern u32 D_01DA4380[];
extern volatile u8 g_options_display;

extern f32 sine_degrees(s32);
extern f32 cosine_degrees(s32);
extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void polygon_2d_draw(P_314180 *);
extern void circle_draw(P_3145A0 *);
extern void clip_sprite_add(E_314AB0 **, O_314AB0 *, f32, f32, f32);
extern void clip_sprite_draw_4bit(void);
extern void clip_sprite_draw_4bit_large(void);
extern void clip_sprite_draw_8bit(void);
extern void clip_sprite_draw_16bit(void);
extern void clip_sprite_draw_16bit_wide(void);
extern void clip_sprite_draw_16bit_tall(void);
extern void clip_sprite_draw_16bit_large(void);

/* 0x314180 */
void polygon_2d_draw(P_314180 *p) {
    u32 i;
    E_314180 *e;
    u32 c;
    s32 a;
    s32 n;
    s32 r;
    s32 g;
    s32 b;
    e = p->e;
    g_packet_at = D_700000D0;
    ((u64 *)g_packet_at)[0] = (u64)(p->n >> 2) | ((u64)0x8000 | (u64)0x80264000 << 32);
    ((u64 *)g_packet_at)[1] = 0x51515151;
    g_packet_at += 4;
    for (i = 0; i < p->n; i++) {
        c = e->col;
        r = (s32)(c & 0xFF0000) >> 16;
        g = (s32)(c & 0xFF00) >> 8;
        b = c & 0xFF;
        a = (s32)(((c & 0xFF000000) >> 24) + 1) / 2;
        g_packet_at[0] = r;
        g_packet_at[1] = g;
        g_packet_at[2] = b;
        g_packet_at[3] = a;
        g_packet_at += 4;
        g_packet_at[0] = (s32)e->x * 16 + 0x6C00;
        g_packet_at[1] = g_options_display ? (((s32)((u32)((s32)e->y * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF
                                   : (s32)e->y * 16 + 0x7100;
        g_packet_at[2] = -0x57CD;
        g_packet_at[3] = 0;
        g_packet_at += 4;
        e++;
    }
    n = p->n * 2 + 1;
    *(s128_1A0F90 *)D_700000C0 = 0;
    D_700000C0[0] = n + 0x10000000;
    *(s128_1A0F90 *)&D_700000D0[n * 4] = 0;
    D_700000D0[n * 4] = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, D_700000C0);
    while (*(volatile s32 *)0x1000A000 & 0x100)
        ;
}

/* 0x3145A0 */
void circle_draw(P_3145A0 *p) {
    u32 c;
    u32 i;
    s32 a;
    u32 r;
    u32 n;
    f32 cx;
    f32 cy;
    f32 rad;
    f32 sn;
    f32 cs;
    u32 ang;
    s32 q;
    f32 dx;
    f32 dy;
    c = p->col;
    cx = p->x;
    cy = p->y;
    rad = p->r;
    n = p->n;
    a = (s32)(((c & 0xFF000000) >> 24) + 1) / 2;
    g_packet_at = D_700000D0;
    ((u64 *)g_packet_at)[0] = (u64)(n + 2) | ((u64)0x8000 | (u64)0x2026C000 << 32);
    ((u64 *)g_packet_at)[1] = 0x51;
    g_packet_at += 4;
    g_packet_at[0] = (s32)(c & 0xFF0000) >> 16;
    g_packet_at[1] = (s32)(c & 0xFF00) >> 8;
    g_packet_at[2] = c & 0xFF;
    g_packet_at[3] = a;
    g_packet_at += 4;
    g_packet_at[0] = (s32)cx * 16 + 0x6C00;
    g_packet_at[1] =
        g_options_display ? ((s32)((u32)((s32)cy * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000 : (s32)cy * 16 + 0x7100;
    g_packet_at[2] = -0x57CD;
    g_packet_at[3] = 0;
    g_packet_at += 4;
    for (i = 0; i < n; i++) {
        ang = i * 360 / n;
        sn = sine_degrees(ang);
        cs = cosine_degrees(ang);
        dx = rad * sn;
        dy = rad * cs;
        dx += cx;
        dy += cy;
        g_packet_at[0] = (s32)(c & 0xFF0000) >> 16;
        g_packet_at[1] = (s32)(c & 0xFF00) >> 8;
        g_packet_at[2] = c & 0xFF;
        g_packet_at[3] = a;
        g_packet_at += 4;
        g_packet_at[0] = (s32)dx * 16 + 0x6C00;
        g_packet_at[1] =
            g_options_display ? ((s32)((u32)((s32)dy * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000 : (s32)dy * 16 + 0x7100;
        g_packet_at[2] = -0x57CD;
        g_packet_at[3] = 0;
        g_packet_at += 4;
    }
    dx = 0.0f;
    dy = rad;
    dx += cx;
    dy += cy;
    g_packet_at[0] = (s32)(c & 0xFF0000) >> 16;
    g_packet_at[1] = (s32)(c & 0xFF00) >> 8;
    g_packet_at[2] = c & 0xFF;
    g_packet_at[3] = a;
    g_packet_at += 4;
    g_packet_at[0] = (s32)dx * 16 + 0x6C00;
    g_packet_at[1] =
        g_options_display ? ((s32)((u32)((s32)dy * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000 : (s32)dy * 16 + 0x7100;
    g_packet_at[2] = -0x57CD;
    g_packet_at[3] = 0;
    g_packet_at += 4;
    q = (n + 2) * 2 + 1;
    *(s128_1A0F90 *)D_700000C0 = 0;
    D_700000C0[0] = q + 0x10000000;
    *(s128_1A0F90 *)&D_700000D0[q * 4] = 0;
    D_700000D0[q * 4] = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, D_700000C0);
    while (*(volatile s32 *)0x1000A000 & 0x100)
        ;
}

/* 0x314AB0 */
void clip_sprite_add(E_314AB0 **l, O_314AB0 *o, f32 px, f32 py, f32 pz) {
    s32 x = ((s32)px) + o->x;
    s32 y = ((s32)py) + o->y;
    s32 r0;
    s32 b0;
    s32 x2;
    s32 y2;
    s32 w;
    s32 h;
    S_314AB0 *e;
    T_314AB0 *t;
    u32 kk;
    w = o->w;
    h = o->h;
    x2 = x + ((s32)o->cx);
    y2 = y + ((s32)o->cy);
    r0 = x + w;
    b0 = y + h;
    if ((x > 640) || (r0 < 0)) {
        return;
    }
    if ((y > 480) || (b0 < 0)) {
        return;
    }
    if (g_draws_count >= 400) {
        *((s32 *)1) = 1;
    }
    t = (*l)[o->n].t;
    e = &g_draws[g_draws_count++];
    e->z = ((u32)((o->z + pz) * 1000.0f)) + 0x80000000;
    e->t = t;
    t = e->t;
    e->k4 = 0;
    e->x = x2;
    e->y = y2;
    e->k18 = x2 - x;
    e->k1C = y2 - y;
    e->k20 = o->k14;
    e->k24 = o->kC;
    e->k28 = o->kE;
    e->w = w;
    e->h = h;
    e->k8 = o->k24;
    e->kC = o->k34;
    e->sx = o->sx;
    e->sy = o->sy;
    e->ang = o->ang;
    e->fn = clip_sprite_draw_4bit;
    if (e->ang) {
        e->fn = clip_sprite_draw_4bit_large;
    }
    if ((t->w > 0x100) || (t->h > 0x100)) {
        e->fn = clip_sprite_draw_16bit;
        kk = *((u8 *)(&t->kind));
        if ((t->w == 0x400) && (kk != 2)) {
            e->fn = clip_sprite_draw_16bit_wide;
            if ((scene == 0x303) || (scene == 0x102)) {
                e->fn = clip_sprite_draw_16bit_tall;
            }
        }
        if (e->ang) {
            e->fn = clip_sprite_draw_16bit_large;
        }
    }
    if ((t->kind & 0xFF00) == 0x700) {
        if ((t->w >= 257) || (t->h > 0x100)) {
            *((s32 *)1) = 1;
        }
        e->k4 = D_01DA4380[o->n];
        e->fn = clip_sprite_draw_8bit;
    }
}
