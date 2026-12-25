/* 0x31B000-0x31BFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 col;
    s32 k18;
} V_31B310;
typedef struct {
    s32 pal;
    s8 *px;
    s32 n;
    s32 kC;
    V_31B310 v[4];
} P_31BDA0;

extern f32 D_009BD9C0;
extern s32 *D_01DC0370;
extern s32 D_009BE688;
extern s32 D_700000C0[];
extern s32 D_700000D0[];
extern s32 D_70000190[];
extern s8 *D_01DA4790;
extern s8 D_70000060[];
extern u8 D_009BD9C8;
extern volatile u8 D_009CB280;

extern s32 func_00312C20(s32);
extern void func_00101150(s32, s32);
extern void func_001014C8(void *, s16, s32, s32, s32, s32, s16, s16);
extern void func_001017F0(void *, void *);
extern void func_00102810(s32, void *);
extern void func_0010CEE0(s32);
extern void func_003034B0(f32 *, f32 *, f32 *);
extern void func_0031BDA0(P_31BDA0 *);

static int double_seen_31BDA0(double x) {
    return x < 0;
}

/* 0x31BDA0 */
void func_0031BDA0(P_31BDA0 *p) {
    s32 c;
    s32 r;
    s32 v0;
    s32 g;
    f32 fa;
    s32 u0;
    s32 v1;
    s32 w;
    s32 x0;
    s32 x1;
    f32 fb;
    s32 u1;
    s32 size[5] = {0, 0, 256, 128, 64};
    s32 y0;
    u32 a;
    s32 y1;
    u32 b;
    s8 *px;
    f32 fc;
    V_31B310 *v;
    w = size[p->n];
    v = p->v;
    px = p->px;
    c = v->col;
    a = (c & 0xFF000000) >> 24;
    r = (c & 0xFF0000) >> 16;
    g = (c & 0xFF00) >> 8;
    b = c & 0xFF;
    a = (s32)(a + 1) >> 1;
    r = (s32)(r + 1) >> 1;
    g = (s32)(g + 1) >> 1;
    b = (s32)(b + 1) >> 1;
    if (D_009BD9C8 & 2) {
        r = g = b = (s32)((1.0 - D_009BD9C0) * 128.0);
    }
    func_003034B0(&fa, &fb, &fc);
    if (fc < 0.999f) {
        x0 = (v[0].x - 0.1) * 16.0;
        x1 = (v[3].x + 0.1) * 16.0;
        y0 = (v[0].y - 0.1) * 16.0;
        y1 = (v[3].y + 0.1) * 16.0;
    } else {
        x0 = v[0].x * 16.0f;
        x1 = v[3].x * 16.0f;
        y0 = v[0].y * 16.0f;
        y1 = v[3].y * 16.0f;
    }
    u0 = v[0].u * w;
    u1 = v[3].u * w;
    v0 = v[0].v * w;
    v1 = v[3].v * w;
    if (px != D_01DA4790) {
        func_001014C8(D_70000060, 0x3480, 4, 0, 0, 0, w, w);
        func_0010CEE0(0);
        func_001017F0(D_70000060, px);
        func_00101150(0, 0);
        D_01DA4790 = px;
    }
    D_01DC0370 = D_700000D0;
    ((u64 *)D_01DC0370)[0] = (u64)4 | (u64)0x10000000 << 32;
    ((u64 *)D_01DC0370)[1] = 0xE;
    ((u64 *)D_01DC0370)[2] = 0;
    ((u64 *)D_01DC0370)[3] = 0x3F;
    D_01DC0370 += 8;
    ((u64 *)D_01DC0370)[0] = (u64)0x3480 | (u64)4 << 14 | (u64)0 << 20 | (u64)func_00312C20(w) << 26 |
                             (u64)func_00312C20(w) << 30 | (u64)1 << 34 | (u64)0 << 35 | (u64)0 << 37 | (u64)0 << 51 |
                             (u64)0 << 55 | (u64)0 << 56 | (u64)1 << 61;
    ((u64 *)D_01DC0370)[1] = 6;
    ((u64 *)D_01DC0370)[2] = 0;
    ((u64 *)D_01DC0370)[3] = 0x14;
    ((u64 *)D_01DC0370)[4] = 5;
    ((u64 *)D_01DC0370)[5] = 8;
    ((u64 *)D_01DC0370)[6] = (u64)0x8001 | (u64)0x60AB4000 << 32;
    ((u64 *)D_01DC0370)[7] = 0x513513;
    D_01DC0370 += 16;
    D_01DC0370[0] = u0 * 16;
    D_01DC0370[1] = v0 * 16;
    D_01DC0370[2] = 0;
    D_01DC0370[3] = 0;
    D_01DC0370 += 4;
    D_01DC0370[0] = r;
    D_01DC0370[1] = g;
    D_01DC0370[2] = b;
    D_01DC0370[3] = a;
    D_01DC0370 += 4;
    D_01DC0370[0] = x0 + 0x8000;
    D_01DC0370[1] = D_009CB280 ? (((s32)((u32)y0 + 0x8000) - 0x8000) * 448 / 480 + 0x8000) & ~0xF : y0 + 0x8000;
    D_01DC0370[2] = -0x57CD;
    D_01DC0370[3] = 0;
    D_01DC0370 += 4;
    D_01DC0370[0] = u1 * 16;
    D_01DC0370[1] = v1 * 16;
    D_01DC0370[2] = 0;
    D_01DC0370[3] = 0;
    D_01DC0370 += 4;
    D_01DC0370[0] = r;
    D_01DC0370[1] = g;
    D_01DC0370[2] = b;
    D_01DC0370[3] = a;
    D_01DC0370 += 4;
    D_01DC0370[0] = x1 + 0x8000;
    D_01DC0370[1] = D_009CB280 ? (((s32)((u32)y1 + 0x8000) - 0x8000) * 448 / 480 + 0x8000) : y1 + 0x8000;
    D_01DC0370[2] = -0x57CD;
    D_01DC0370[3] = 0;
    D_01DC0370 += 4;
    *(s128_1A0F90 *)D_700000C0 = 0;
    D_700000C0[0] = 0x1000000C;
    *(s128_1A0F90 *)D_70000190 = 0;
    D_70000190[0] = 0x70000000;
    func_0010CEE0(0);
    func_00102810(D_009BE688, D_700000C0);
    while (*(volatile s32 *)0x1000A000 & 0x100)
        ;
}
