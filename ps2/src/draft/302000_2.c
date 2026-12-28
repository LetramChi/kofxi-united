/* 0x302000-0x302FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef struct {
    s32 x[4];
    s32 y[4];
    s32 w;
    s32 h;
    s32 u;
    s32 v;
    s32 uw;
    s32 vh;
    s32 z;
    u8 a;
    u8 b;
    u8 c;
    u8 d;
    s32 e;
} Q_303260_302280;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
} R_302AE0;
typedef struct {
    int x[4];
    int y[4];
    int w;
    int h;
    int a;
    int b;
    int c;
    int d;
    int z;
    unsigned char r;
    unsigned char g;
    unsigned char m;
    char k;
    int e;
} Q_302F50;

extern Q_302F50 g_menu_quads[];
extern int g_menu_quads_count;
extern s128_1A0F90 D_01CC2490;
extern s128_1A0F90 D_01CC25C0;
extern s32 g_dma_gif;
extern s8 *D_01CB0CA0;
extern s8 *D_01CB0CB0[];
extern s8 *D_01CB0CD8;
extern s8 *D_01CB0CE0[];
extern s8 D_01CC1DC0[];
extern s8 D_01CC1E20[];
extern s8 D_01CC1E80[][0x60];
extern s8 D_01CC2180[][0x60];
extern s8 D_01DDE910[];
extern s8 D_01DDE970[];

extern float sine_degrees(int);
extern float cosine_degrees(int);
extern void sceGsSyncPath(s32, s32);
extern void sceGsExecLoadImage(void *, void *);
extern void sceDmaSend(s32, s32);
extern void ps2_FlushCache(s32);
extern void menu_font_page_send(void);
extern void menu_own_page_send(Q_303260_302280 *);
extern void menu_page_send(s32);
extern void menu_part_draw_sized(R_302AE0 *, s32, s32, s32, s32, s32, s32);
extern void menu_part_draw_depth(R_302AE0 *, s32, s32, s32);
extern void menu_part_draw_depth_alpha(R_302AE0 *, s32, s32, s32, s32);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_quad_add_turned(int, int, int, unsigned int, unsigned int, int, int, int, int, unsigned char, int,
                          unsigned char, int);

static int double_seen_302F50(double x) {
    return x < 0;
}

/* 0x3021D0 */
void menu_font_page_send(void) {
    ps2_FlushCache(0);
    sceGsExecLoadImage(D_01CC1E20, D_01CB0CA0);
    sceGsSyncPath(0, 0);
    sceGsExecLoadImage(D_01CC1DC0, D_01CB0CD8);
    sceGsSyncPath(0, 0);
    D_01CC2490 = 0;
    *((s32 *)(&D_01CC2490)) = 0x10000012;
    D_01CC25C0 = 0;
    *((s32 *)(&D_01CC25C0)) = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, (s32)(&D_01CC2490));
}

/* 0x302280 */
void menu_own_page_send(Q_303260_302280 *arg0) {
    s32 temp_a1;
    ps2_FlushCache(0);
    sceGsExecLoadImage(D_01DDE910, (void *)arg0->e);
    sceGsSyncPath(0, 0);
    temp_a1 = arg0->e + 0x400;
    arg0->e += 0x400;
    sceGsExecLoadImage(D_01DDE970, (void *)temp_a1);
    sceGsSyncPath(0, 0);
    D_01CC2490 = 0;
    *((s32 *)(&D_01CC2490)) = 0x10000012;
    D_01CC25C0 = 0;
    *((s32 *)(&D_01CC25C0)) = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, (s32)(&D_01CC2490));
}

/* 0x302330 */
void menu_page_send(s32 arg0) {
    ps2_FlushCache(0);
    sceGsExecLoadImage(D_01CC2180[arg0], D_01CB0CB0[arg0]);
    sceGsSyncPath(0, 0);
    sceGsExecLoadImage(D_01CC1E80[arg0], D_01CB0CE0[arg0]);
    sceGsSyncPath(0, 0);
    D_01CC2490 = 0;
    *((s32 *)(&D_01CC2490)) = 0x10000012;
    D_01CC25C0 = 0;
    *((s32 *)(&D_01CC25C0)) = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, (s32)(&D_01CC2490));
}

/* 0x302B40 */
void menu_part_draw_sized(R_302AE0 *r, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    menu_quad_add(b, c - 16, d, e, f, r->x, r->y, r->w, r->h, g, 0, r->z);
}

/* 0x302C50 */
void menu_part_draw_depth(R_302AE0 *r, s32 b, s32 c, s32 d) {
    menu_quad_add(b, c - 16, d, r->w, r->h, r->x, r->y, r->w, r->h, 255, 0, r->z);
}

/* 0x302CB0 */
void menu_part_draw_depth_alpha(R_302AE0 *r, s32 b, s32 c, s32 d, s32 e) {
    menu_quad_add(b, c - 16, d, r->w, r->h, r->x, r->y, r->w, r->h, e, 0, r->z);
}

/* 0x302F50 */
void menu_quad_add_turned(int x, int y, int z, unsigned int w, unsigned int h, int a, int b, int c, int d, unsigned char m,
                   int e, unsigned char r, int ang) {
    Q_302F50 *q = g_menu_quads + g_menu_quads_count;
    int i;
    int cx;
    unsigned int cy;
    float s;
    float n;
    cx = x;
    cy = y;
    q->x[1] = cx;
    q->x[0] = q->x[1];
    q->x[2] = (q->x[3] = x + w);
    q->y[0] = (q->y[2] = cy);
    q->y[1] = (q->y[3] = y + h);
    cx = x + (w / 2);
    cy = y + (h / 2);
    s = sine_degrees(ang);
    n = cosine_degrees(ang);
    for (i = 0; i < 4; i++) {
        int px;
        int py;
        q->x[i] -= cx;
        q->y[i] -= cy;
        px = q->x[i];
        py = q->y[i];
        q->x[i] = ((px * n) - (py * s)) + 0.5;
        q->y[i] = ((px * s) + (py * n)) + 0.5;
        q->x[i] += (unsigned int)cx;
        q->y[i] += cy;
    }
    q->w = w;
    q->h = h;
    q->a = a;
    q->b = b;
    q->c = c;
    q->d = d;
    g_menu_quads_count++;
    q->z = z;
    q->r = (q->g = r);
    q->e = e;
    q->m = m;
}
