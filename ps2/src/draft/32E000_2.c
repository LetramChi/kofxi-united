/* 0x32E000-0x32EFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef struct {
    u64 g[14];
    s32 v[6][4];
} K_32E360;

extern K_32E360 D_01DDE510;
extern s32 g_dma_gif;
extern s32 D_01DDE500[];
extern s32 D_01DDE5E0[];
extern volatile u8 g_options_display;

extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void cell_quad_colored(s32, s32, s32, s32, s32, s32, s32, s32, u32, u32, u32, u32);

/* 0x32E360 */
void cell_quad_colored(s32 x0, s32 y0, s32 x1, s32 y1, s32 u0, s32 v0, s32 u1, s32 v1, u32 r, u32 g, u32 b, u32 a) {
    K_32E360 *k = (K_32E360 *)(s32)&D_01DDE510;
    r += 8;
    g += 8;
    b += 8;
    k->g[0] = (u64)5 | (u64)0x10000000 << 32;
    k->g[1] = 0xE;
    k->g[2] = 0;
    k->g[3] = 0x3F;
    k->g[4] = (u64)0x3480 | (u64)8 << 14 | (u64)0x14 << 20 | (u64)9 << 26 | (u64)9 << 30 | (u64)1 << 34 | (u64)0 << 35 |
              (u64)0x3E80 << 37 | (u64)0 << 51 | (u64)0 << 55 | (u64)0 << 56 | (u64)1 << 61;
    k->g[5] = 6;
    k->g[6] = 0x60;
    k->g[7] = 0x14;
    k->g[8] = 5;
    k->g[9] = 8;
    k->g[10] = 1;
    k->g[11] = 0x46;
    k->g[12] = (u64)0x8001 | (u64)0x60AB4000 << 32;
    k->g[13] = 0x513513;
    k->v[0][0] = u0;
    k->v[0][1] = v0;
    k->v[0][2] = 0;
    k->v[0][3] = 0;
    k->v[1][0] = r;
    k->v[1][1] = g;
    k->v[1][2] = b;
    k->v[1][3] = a;
    k->v[2][0] = x0 * 16 + 0x6C00;
    k->v[2][1] =
        g_options_display ? (((s32)((u32)(y0 * 16) + 0x7000) - 0x8000) * 448 / 480 + 0x8000) & ~0xF : y0 * 16 + 0x7000;
    k->v[2][2] = -0x57CD;
    k->v[2][3] = 0;
    k->v[3][0] = u1;
    k->v[3][1] = v1;
    k->v[3][2] = 0;
    k->v[3][3] = 0;
    k->v[4][0] = r;
    k->v[4][1] = g;
    k->v[4][2] = b;
    k->v[4][3] = a;
    k->v[5][0] = x1 * 16 + 0x6C00;
    k->v[5][1] =
        g_options_display ? (((s32)((u32)(y1 * 16) + 0x7000) - 0x8000) * 448 / 480 + 0x8000) & ~0xF : y1 * 16 + 0x7000;
    k->v[5][2] = -0x57CD;
    k->v[5][3] = 0;
    *(s128_1A0F90 *)D_01DDE500 = 0;
    D_01DDE500[0] = 0x1000000D;
    *(s128_1A0F90 *)D_01DDE5E0 = 0;
    D_01DDE5E0[0] = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, D_01DDE500);
    while (*(volatile s32 *)0x1000A000 & 0x100)
        ;
}
