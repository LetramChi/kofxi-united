/* 0x314000-0x314FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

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

extern s32 *D_01DC0370;
extern s32 D_009BE688;
extern s32 D_700000C0[];
extern s32 D_700000D0[];
extern s32 D_70000190[];
extern s8 *D_01DA4790;
extern s8 D_70000060[];
extern volatile u8 D_009CB280;

extern s32 func_00312C20(s32);
extern s32 func_00314AB0(s32, s32, f32, f32, f32);
extern void func_00101150(s32, s32);
extern void func_001014C8(void *, s16, s32, s32, s32, s32, s16, s16);
extern void func_001017F0(void *, void *);
extern void func_00102810(s32, void *);
extern void func_0010CEE0(s32);
extern void func_00314DA0(s32, s32, u32, f32 fparg0, f32 fparg1, f32 fparg2);
extern void func_00314E40(S_314E40 *);

/* 0x314DA0 */
void func_00314DA0(s32 arg0, s32 arg1, u32 arg2, f32 fparg0, f32 fparg1, f32 fparg2) {
    s32 temp_a1;
    u32 var_s1;
    s32 var_s0;

    var_s1 = 0;
    var_s0 = arg1;
    if (arg2 != 0) {
        do {
            temp_a1 = var_s0;
            var_s0 += 0x60;
            func_00314AB0(arg0, temp_a1, fparg0, fparg1, fparg2);
            var_s1 += 1;
        } while (var_s1 < arg2);
    }
}

/* 0x314E40 */
void func_00314E40(S_314E40 *s) {
    T_313590 *t = s->t;
    f32 fx = s->x;
    f32 fy = s->y;
    f32 f;
    s32 x0, x1, y0, y1;
    s32 tw = t->w;
    s32 th = t->h;
    s32 psm = t->psm;
    s32 u0, u1, v0, v1;
    u32 r, g, b, a;
    s32 tfx;
    u64 q;
    u64 *d;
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
        y1 = fy - s->oy * s->sy;
        f = fy + s->sy * (s->h - s->oy);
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
    if (t->px != D_01DA4790) {
        if (psm != 2) {
            func_001014C8(D_70000060, 0x3480, 4, 2, 0, 0, tw, th);
            func_0010CEE0(0);
            func_001017F0(D_70000060, t->px);
            func_00101150(0, 0);
        } else {
            func_001014C8(D_70000060, 0x3480, 4, 0, 0, 0, tw, th);
            func_0010CEE0(0);
            func_001017F0(D_70000060, t->px);
            func_00101150(0, 0);
        }
        D_01DA4790 = t->px;
    }
    D_01DC0370 = D_700000D0;
    d = (u64 *)D_01DC0370;
    d[0] = (u64)4 | (u64)0x10000000 << 32;
    d[1] = 0xE;
    d[2] = 0;
    d[3] = 0x3F;
    D_01DC0370 += 8;
    d = (u64 *)D_01DC0370;
    if (psm != 2) {
        d[0] = (u64)0x3480 | (u64)4 << 14 | (u64)2 << 20 | (u64)func_00312C20(tw) << 26 | (u64)func_00312C20(th) << 30 |
               (u64)1 << 34 | (u64)tfx << 35 | (u64)0 << 37 | (u64)0 << 51 | (u64)0 << 55 | (u64)0 << 56 | (u64)1 << 61;
    } else {
        d[0] = (u64)0x3480 | (u64)4 << 14 | (u64)0 << 20 | (u64)func_00312C20(tw) << 26 | (u64)func_00312C20(th) << 30 |
               (u64)1 << 34 | (u64)tfx << 35 | (u64)0 << 37 | (u64)0 << 51 | (u64)0 << 55 | (u64)0 << 56 | (u64)1 << 61;
    }
    d = (u64 *)D_01DC0370;
    d[1] = 6;
    d[2] = 0;
    d[3] = 0x14;
    d[4] = 5;
    d[5] = 8;
    d[6] = (u64)0x8001 | (u64)0x60AB4000 << 32;
    d[7] = 0x513513;
    D_01DC0370 += 16;
    D_01DC0370[0] = u0;
    D_01DC0370[1] = v0;
    D_01DC0370[2] = 0;
    D_01DC0370[3] = 0;
    D_01DC0370 += 4;
    D_01DC0370[0] = r;
    D_01DC0370[1] = g;
    D_01DC0370[2] = b;
    D_01DC0370[3] = a;
    D_01DC0370 += 4;
    D_01DC0370[0] = x0 * 16 + 0x6C00;
    D_01DC0370[1] =
        D_009CB280 ? (((s32)((u32)((y0) * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF : (y0) * 16 + 0x7100;
    D_01DC0370[2] = -0x57CD;
    D_01DC0370[3] = 0;
    D_01DC0370 += 4;
    D_01DC0370[0] = u1;
    D_01DC0370[1] = v1;
    D_01DC0370[2] = 0;
    D_01DC0370[3] = 0;
    D_01DC0370 += 4;
    D_01DC0370[0] = r;
    D_01DC0370[1] = g;
    D_01DC0370[2] = b;
    D_01DC0370[3] = a;
    D_01DC0370 += 4;
    D_01DC0370[0] = x1 * 16 + 0x6C00;
    D_01DC0370[1] =
        D_009CB280 ? (((s32)((u32)((y1) * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) : (y1) * 16 + 0x7100;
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
