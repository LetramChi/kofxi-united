/* 0x302000-0x302FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
} QW_20C040;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
    u64 d[2];
} QW_1A7D60;
typedef struct {
    s32 x[4];
    s32 y[4];
    s32 p20[2];
    s32 u;
    s32 v;
    s32 du;
    s32 dv;
    s32 z;
    s8 p3C;
    u8 fl;
    u8 al;
} SP_302410;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
} R_302AE0;

extern QW_1A7D60 *g_menu_packet_at;
extern QW_20C040 D_01CC2490[];
extern s32 g_dma_gif;
extern s32 D_01CB0C60;
extern s32 g_menu_quads_count;
extern s8 *D_01CB0CB0[];
extern s8 *D_01CB0CE0[];
extern s8 g_menu_quads[];
extern s8 D_01CC1E80[][0x60];
extern s8 D_01CC2180[][0x60];
extern struct {
    u8 a;
    s32 b;
} g_options_display;
extern u32 D_01CB0C58;

extern void sceGsSyncPath(s32, s32);
extern void sceGsExecLoadImage(void *, void *);
extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void menu_quads_clear(void);
extern void menu_page_quads_send(void);
extern void menu_quad_draw(SP_302410 *);
extern void menu_part_draw(R_302AE0 *, s32, s32);
extern void menu_part_draw_alpha(R_302AE0 *, s32, s32, s32);
extern void menu_part_draw_turned(R_302AE0 *, s32, s32, s32, s32);
extern void pause_shade_draw(void);
extern void pause_shade_draw_2(void);
extern void menu_part_draw_stretched(R_302AE0 *, s32, s32, s32, s32);
extern void menu_part_draw_stretched_alpha(R_302AE0 *, s32, s32, s32, s32, s32);
extern void menu_quad_add(s32, s32, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_quad_add_turned(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* 0x302020 */
void menu_quads_clear(void) {
    u32 var_a2;
    s8 *var_a1;

    var_a2 = 0;
    var_a1 = g_menu_quads;
    do {
        FIELD(var_a1, s32, 0) = 0;
        var_a2 += 1;
        FIELD(var_a1, s32, 0x10) = 0;
        FIELD(var_a1, s32, 4) = 0;
        FIELD(var_a1, s32, 0x14) = 0;
        FIELD(var_a1, s32, 8) = 0;
        FIELD(var_a1, s32, 0x18) = 0;
        FIELD(var_a1, s32, 0xC) = 0;
        FIELD(var_a1, s32, 0x1C) = 0;
        FIELD(var_a1, s32, 0x20) = 0;
        FIELD(var_a1, s32, 0x24) = 0;
        FIELD(var_a1, s32, 0x28) = 0;
        FIELD(var_a1, s32, 0x2C) = 0;
        FIELD(var_a1, s32, 0x30) = 0;
        FIELD(var_a1, s32, 0x34) = 0;
        FIELD(var_a1, s8, 0x3D) = 0;
        FIELD(var_a1, s8, 0x3C) = 0;
        FIELD(var_a1, s32, 0x38) = 0;
        FIELD(var_a1, s32, 0x40) = 0;
        FIELD(var_a1, u8, 0x3E) = 0xFF;
        var_a1 += 0x44;
    } while (var_a2 < 0xB9U);
    g_menu_quads_count = 0;
}

/* 0x3020A0 */
void menu_page_quads_send(void) {
    u32 i;
    for (i = 0; i < D_01CB0C58; i++) {
        ps2_FlushCache(0);
        sceGsExecLoadImage(D_01CC2180[i], D_01CB0CB0[i]);
        sceGsSyncPath(0, 0);
        sceGsExecLoadImage(D_01CC1E80[i], D_01CB0CE0[i]);
        sceGsSyncPath(0, 0);
    }
    D_01CC2490[0].q = 0;
    D_01CC2490[0].w[0] = (D_01CB0C60 * 18) + 0x10000000;
    D_01CC2490[(D_01CB0C60 * 18) + 1].q = 0;
    D_01CC2490[(D_01CB0C60 * 18) + 1].w[0] = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, D_01CC2490);
}

/* 0x302410 */
void menu_quad_draw(SP_302410 *s) {
    s32 y, n;
    g_menu_packet_at[0].d[0] = (u64)4 | ((u64)0x10000000 << 32);
    g_menu_packet_at[0].d[1] = 0xE;
    g_menu_packet_at[1].d[0] = 0;
    g_menu_packet_at[1].d[1] = 0x3F;
    g_menu_packet_at += 2;
    if (s->fl & 0x10) {
        g_menu_packet_at->d[0] = (u64)0x6932B480 | ((u64)0x2007D006 << 32);
    } else if (s->fl & 0x20) {
        g_menu_packet_at->d[0] = (u64)0xDD313480 | ((u64)0x2007D005 << 32);
    } else {
        n = s->fl & 0xF;
        g_menu_packet_at->d[0] = (u64)(n * 512 + 0x3480) | ((u64)0x61310000 | ((u64)6 << 32)) |
                           ((u64)(n * 4 + 0x3E80) << 37) | ((u64)0x20000000 << 32);
    }
    g_menu_packet_at[0].d[1] = 6;
    g_menu_packet_at[1].d[0] = 0;
    g_menu_packet_at[1].d[1] = 0x14;
    g_menu_packet_at[2].d[0] = 5;
    g_menu_packet_at[2].d[1] = 8;
    g_menu_packet_at[3].d[0] = (u64)0x8001 | ((u64)0xC0AA4000 << 32);
    g_menu_packet_at[3].d[1] = (u64)0x13513513 | ((u64)0x5135 << 32);
    g_menu_packet_at += 4;
    g_menu_packet_at->w[0] = s->u * 16 + 8;
    g_menu_packet_at->w[1] = s->v * 16 + 8;
    g_menu_packet_at->w[2] = 0;
    g_menu_packet_at->w[3] = 0;
    g_menu_packet_at++;
    g_menu_packet_at->w[0] = 0x80;
    g_menu_packet_at->w[1] = 0x80;
    g_menu_packet_at->w[2] = 0x80;
    g_menu_packet_at->w[3] = s->al;
    g_menu_packet_at++;
    g_menu_packet_at->w[0] = s->x[0] * 16 + 0x6C00;
    if (g_options_display.a) {
        y = s->y[0] * 16 + 0x7200;
        y = ((y - 0x8000) * 448 / 480 + 0x8000) & ~15;
    } else {
        y = s->y[0] * 16 + 0x7200;
    }
    g_menu_packet_at->w[1] = y;
    g_menu_packet_at->w[2] = s->z;
    g_menu_packet_at->w[3] = 0;
    g_menu_packet_at++;
    g_menu_packet_at->w[0] = s->u * 16 + 8;
    g_menu_packet_at->w[1] = (s->v + s->dv) * 16;
    g_menu_packet_at->w[2] = 0;
    g_menu_packet_at->w[3] = 0;
    g_menu_packet_at++;
    g_menu_packet_at->w[0] = 0x80;
    g_menu_packet_at->w[1] = 0x80;
    g_menu_packet_at->w[2] = 0x80;
    g_menu_packet_at->w[3] = s->al;
    g_menu_packet_at++;
    g_menu_packet_at->w[0] = s->x[1] * 16 + 0x6C00;
    if (g_options_display.a) {
        y = s->y[1] * 16 + 0x7200;
        y = ((y - 0x8000) * 448 / 480 + 0x8000) & ~15;
    } else {
        y = s->y[1] * 16 + 0x7200;
    }
    g_menu_packet_at->w[1] = y;
    g_menu_packet_at->w[2] = s->z;
    g_menu_packet_at->w[3] = 0;
    g_menu_packet_at++;
    g_menu_packet_at->w[0] = (s->u + s->du) * 16;
    g_menu_packet_at->w[1] = s->v * 16 + 8;
    g_menu_packet_at->w[2] = 0;
    g_menu_packet_at->w[3] = 0;
    g_menu_packet_at++;
    g_menu_packet_at->w[0] = 0x80;
    g_menu_packet_at->w[1] = 0x80;
    g_menu_packet_at->w[2] = 0x80;
    g_menu_packet_at->w[3] = s->al;
    g_menu_packet_at++;
    g_menu_packet_at->w[0] = s->x[2] * 16 + 0x6C00;
    if (g_options_display.a) {
        y = s->y[2] * 16 + 0x7200;
        y = ((y - 0x8000) * 448 / 480 + 0x8000) & ~15;
    } else {
        y = s->y[2] * 16 + 0x7200;
    }
    g_menu_packet_at->w[1] = y;
    g_menu_packet_at->w[2] = s->z;
    g_menu_packet_at->w[3] = 0;
    g_menu_packet_at++;
    g_menu_packet_at->w[0] = (s->u + s->du) * 16;
    g_menu_packet_at->w[1] = (s->v + s->dv) * 16;
    g_menu_packet_at->w[2] = 0;
    g_menu_packet_at->w[3] = 0;
    g_menu_packet_at++;
    g_menu_packet_at->w[0] = 0x80;
    g_menu_packet_at->w[1] = 0x80;
    g_menu_packet_at->w[2] = 0x80;
    g_menu_packet_at->w[3] = s->al;
    g_menu_packet_at++;
    g_menu_packet_at->w[0] = s->x[3] * 16 + 0x6C00;
    if (g_options_display.a) {
        y = s->y[3] * 16 + 0x7200;
        y = ((y - 0x8000) * 448 / 480 + 0x8000) & ~15;
    } else {
        y = s->y[3] * 16 + 0x7200;
    }
    g_menu_packet_at->w[1] = y;
    g_menu_packet_at->w[2] = s->z;
    g_menu_packet_at->w[3] = 0;
    g_menu_packet_at++;
}

/* 0x302AE0 */
void menu_part_draw(R_302AE0 *r, s32 b, s32 c) {
    menu_quad_add(b, c - 16, 0xA833, r->w, r->h, r->x, r->y, r->w, r->h, 255, 0, r->z);
}

/* 0x302BA0 */
void menu_part_draw_alpha(R_302AE0 *r, s32 b, s32 c, s32 d) {
    menu_quad_add(b, c - 16, 0xA833, r->w, r->h, r->x, r->y, r->w, r->h, d, 0, r->z);
}

/* 0x302BF0 */
void menu_part_draw_turned(R_302AE0 *r, s32 b, s32 c, s32 d, s32 e) {
    menu_quad_add_turned(b, c - 16, d, r->w, r->h, r->x, r->y, r->w, r->h, 255, 0, r->z, e);
}

/* 0x302D60 */
void pause_shade_draw(void) {
    menu_quad_add(0, -16, 0xA81F, 0x280, 0x1E0, 0, 0, 0x20, 0x20, 0xA0, 0, 0x40);
}

/* 0x302DB0 */
void pause_shade_draw_2(void) {
    menu_quad_add(0, -16, 0xA81F, 0x280, 0x1E0, 0, 0, 0x20, 0x20, 0xA0, 0, 0x41);
}

/* 0x302E00 */
void menu_part_draw_stretched(R_302AE0 *r, s32 b, s32 c, s32 d, s32 e) {
    menu_quad_add(b, c - 16, 0xA833, d, e, r->x, r->y, r->w, r->h, 255, 0, r->z);
}

/* 0x302E50 */
void menu_part_draw_stretched_alpha(R_302AE0 *r, s32 b, s32 c, s32 d, s32 e, s32 f) {
    menu_quad_add(b, c - 16, 0xA833, d, e, r->x, r->y, r->w, r->h, f, 0, r->z);
}
