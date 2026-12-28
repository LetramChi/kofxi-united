/* 0x20A000-0x20AFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
    u64 d[2];
    s64 s[2];
} QW_207F10;

extern QW_207F10 *D_01C0A460;
extern QW_207F10 *D_01C0A470;
extern s32 D_0039A850[];
extern s32 D_0039A860[];
extern s32 D_01C0A070;
extern s32 D_01C0A078;
extern volatile u8 g_options_display;

extern f32 sine_degrees(s32);
extern f32 cosine_degrees(s32);
extern u32 menu_texture_page_slot(u8);
extern void menu_sprite_piece_draw_turned(s32, s32, u32, u32, s32, u32, s32, s32, s32, s32, s32, s32);

static int double_seen_20AA20(double x) {
    return x < 0;
}

/* 0x20AA20 */
void menu_sprite_piece_draw_turned(s32 x, s32 y, u32 w, u32 h, s32 a, u32 k, s32 u, s32 v, s32 uw, s32 vh, s32 lay, s32 ang) {
    s32 xs[4];
    s32 ys[4];
    s32 i;
    f32 si;
    f32 co;
    u32 n;
    QW_207F10 *P;
    s32 p;
    s32 q;
    u64 f;
    n = menu_texture_page_slot(k);
    P = (lay == 0) ? (D_01C0A470) : (D_01C0A460);
    si = sine_degrees(ang);
    co = cosine_degrees(ang);
    xs[0] = (xs[1] = x);
    xs[2] = (xs[3] = x + w);
    ys[0] = (ys[2] = y);
    ys[1] = (ys[3] = y + h);
    for (i = 0; i < 4; i++) {
        xs[i] -= x + (w / 2);
        ys[i] -= y + (h / 2);
        p = xs[i];
        q = ys[i];
        xs[i] = 0.5 + ((p * co) - (q * si));
        ys[i] = 0.5 + ((p * si) + (q * co));
        xs[i] += x + (w / 2);
        ys[i] += y + (h / 2);
    }
    P[0].d[0] = (((u64)0x10000000) << 32) | 4;
    P[0].d[1] = 0xE;
    P[1].d[0] = 0;
    P[1].d[1] = 0x3F;
    P[2].d[0] =
        ((D_0039A850[n] | ((((u64)6) << 32) | 0x61310000)) | (((u64)D_0039A860[n]) << 37)) | (((u64)0x20000000) << 32);
    P[2].d[1] = 6;
    f = (g_options_display) ? (1) : (0);
    P[3].d[0] = (f << 5) | (f << 6);
    P[3].d[1] = 0x14;
    P[4].d[0] = 5;
    P[4].d[1] = 8;
    P[5].d[0] = (((u64)0xC0AA4000) << 32) | 0x8001;
    P[5].d[1] = (((u64)0x04134134) << 32) | 0x13413413;
    P[6].w[0] = (u * 16) + 8;
    P[6].w[1] = (v * 16) + 8;
    P[6].w[2] = 0;
    P[6].w[3] = 0;
    P[7].w[0] = 0x80;
    P[7].w[1] = 0x80;
    P[7].w[2] = 0x80;
    P[7].w[3] = a;
    P[8].w[0] = (xs[0] * 16) + 0x6C00;
    P[8].w[1] = (g_options_display) ? ((~0xF) & ((((((s32)((ys[0] * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000))
                             : ((ys[0] * 16) + 0x7100);
    P[8].w[2] = 0xFFFFA833;
    P[8].w[3] = 0;
    P[9].w[0] = u * 16;
    P[9].w[1] = (v + vh) * 16;
    P[9].w[2] = 0;
    P[9].w[3] = 0;
    P[10].w[0] = 0x80;
    P[10].w[1] = 0x80;
    P[10].w[2] = 0x80;
    P[10].w[3] = a;
    P[11].w[0] = (xs[1] * 16) + 0x6C00;
    P[11].w[1] = (g_options_display) ? (((((((s32)((ys[1] * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                              : ((ys[1] * 16) + 0x7100);
    P[11].w[2] = 0xFFFFA833;
    P[11].w[3] = 0;
    P[12].w[0] = (u + uw) * 16;
    P[12].w[1] = v * 16;
    P[12].w[2] = 0;
    P[12].w[3] = 0;
    P[13].w[0] = 0x80;
    P[13].w[1] = 0x80;
    P[13].w[2] = 0x80;
    P[13].w[3] = a;
    P[14].w[0] = (xs[2] * 16) + 0x6C00;
    P[14].w[1] = (g_options_display) ? (((((((s32)((ys[2] * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                              : ((ys[2] * 16) + 0x7100);
    P[14].w[2] = 0xFFFFA833;
    P[14].w[3] = 0;
    P[15].w[0] = (u + uw) * 16;
    P[15].w[1] = (v + vh) * 16;
    P[15].w[2] = 0;
    P[15].w[3] = 0;
    P[16].w[0] = 0x80;
    P[16].w[1] = 0x80;
    P[16].w[2] = 0x80;
    P[16].w[3] = a;
    P[17].w[0] = (xs[3] * 16) + 0x6C00;
    P[17].w[1] = (g_options_display) ? (((((((s32)((ys[3] * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                              : ((ys[3] * 16) + 0x7100);
    P[17].w[2] = 0xFFFFA833;
    P[17].w[3] = 0;
    if (lay == 0) {
        D_01C0A070++;
        D_01C0A470 = P + 18;
    } else {
        D_01C0A078++;
        D_01C0A460 = P + 18;
    }
}
