/* 0x31C000-0x31CFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 q[0x36];
    u8 k36;
    s8 k37;
    f32 k38;
} A_31C510;
typedef struct {
    s32 x;
    s32 y;
    s32 k8;
    s16 w;
    s16 h;
    s32 k10;
    s16 k14;
    s16 k16;
    s32 k18;
    s32 k1C;
    s32 k20;
    A_31C510 a;
    s32 k60;
    s32 k64;
    f32 sx;
    f32 sy;
    u8 k70;
    s8 q[0x9F];
    u32 z;
    void (*fn)(void);
} S_31C510;
typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef struct {
    u16 c;
    s16 x;
    s16 y;
    s16 k6;
    f32 s;
} C_31C9D0;
typedef struct {
    s8 q[0xC];
    s32 x;
    s32 y;
    s8 q2[0x1C];
    s16 size;
    s8 q3[0xA];
    C_31C9D0 c[1];
} L_31C9D0;
typedef struct {
    s8 q[0x10];
    L_31C9D0 *l;
} W_31C9D0;
typedef struct {
    s32 k0;
    s32 k4;
    s32 pal;
    s32 px;
} F_31C9D0;
typedef struct {
    F_31C9D0 *f;
    u32 n;
    W_31C9D0 *w;
} P_31C9D0;
typedef struct {
    s16 u;
    s16 v;
    s16 k4;
} U_31C9D0;
typedef struct {
    s8 q[0xC];
    U_31C9D0 *u;
} D_31C9D0;

extern D_31C9D0 D_009BD500;
extern S_31C510 D_01DA4DF0[];
extern s32 *D_01DC0370;
extern s32 D_009BE688;
extern s32 D_01DA29E0;
extern s32 D_01DA29F0;
extern s32 D_01DA4794;
extern s32 D_01DA4798;
extern s32 D_01DA479C;
extern s32 D_700000C0[];
extern s32 D_700000D0[];
extern s32 D_70000190[];
extern s8 *D_01DA4780;
extern s8 *D_01DA4790;
extern s8 D_70000000[];
extern s8 D_70000060[];
extern volatile u8 D_009CB280;

extern void *memcpy(void *, void *, u32);
extern void func_00101150(s32, s32);
extern void func_001014C8(void *, s16, s32, s32, s32, s32, s16, s16);
extern void func_001017F0(void *, void *);
extern void func_00102810(s32, void *);
extern void func_0010CEE0(s32);
extern void func_0031C510(f32, f32, f32, s32, s32, s32, s32, s32, u8, s32, s32, s32, A_31C510 *, s32, u32, s32, s32);
extern void func_0031C9D0(P_31C9D0 *);
extern void func_0031CFA0(P_31C9D0 *);
extern void func_0032FA10(void);
extern void func_0032FA80(void);

/* 0x31C510 */
void func_0031C510(f32 sx, f32 sy, f32 z, s32 x, s32 y, s32 k8, s32 w, s32 h, u8 k70, s32 k10, s32 k1C, s32 k18,
                   A_31C510 *a, s32 k60, u32 k20, s32 k14, s32 k64) {
    S_31C510 *e;
    if (D_01DA29F0 == 0 && k10 && k1C && w && h && x <= 640 && (s32)(x + sx * (w * 8)) >= 0 && y <= 640 &&
        (s32)(y + sy * (h * 8)) >= 0) {
        if (D_01DA29E0 >= 399) {
            *(s32 *)1 = 1;
        }
        e = &D_01DA4DF0[D_01DA29E0++];
        e->z = (u32)(1000.0f * z) + 0x80000000;
        e->x = x;
        e->y = y;
        e->k8 = k8;
        e->sx = sx;
        e->sy = sy;
        e->w = w;
        e->h = h;
        e->k10 = k10;
        e->k14 = k14;
        e->k18 = k18;
        e->k1C = k1C;
        e->k20 = k20;
        e->k64 = k64;
        e->k70 = k70;
        memcpy(&e->a, a, 0x3C);
        e->k60 = k60;
        e->fn = func_0032FA10;
        if (a->k36) {
            e = &D_01DA4DF0[D_01DA29E0++];
            e->z = (u32)(1000.0f * a->k38) + 0x80000000;
            e->x = x;
            e->y = y;
            e->k8 = k8;
            e->sx = sx;
            e->sy = sy;
            e->w = w;
            e->h = h;
            e->k10 = k10;
            e->k14 = k14;
            e->k18 = k18;
            e->k1C = k1C;
            e->k20 = k20;
            e->k64 = k64;
            e->k70 = k70;
            memcpy(&e->a, a, 0x3C);
            e->k60 = k60;
            e->fn = func_0032FA80;
        }
    }
}

/* 0x31C9D0 */
void func_0031C9D0(P_31C9D0 *p) {
    s8 *pal;
    F_31C9D0 *f;
    u16 q;
    s32 size;
    u32 i;
    L_31C9D0 *l;
    s32 v0;
    s8 *px;
    s32 u0;
    s32 x1;
    s32 x;
    U_31C9D0 *u;
    D_31C9D0 *d;
    s32 y;
    s32 sz;
    u32 u1;
    C_31C9D0 *c;
    s32 v1;
    s32 y1;
    d = &D_009BD500;
    l = p->w->l;
    f = p->f;
    px = (s8 *)f + f->px;
    pal = (s8 *)f + f->pal;
    if (pal != D_01DA4780) {
        func_001014C8(D_70000000, 0x3E80, 1, 2, 0, 0, 8, 2);
        func_0010CEE0(0);
        func_001017F0(D_70000000, pal);
        func_00101150(0, 0);
        D_01DA4780 = pal;
    }
    if (px != D_01DA4790) {
        func_001014C8(D_70000060, 0x3480, 16, 0x14, 0, 0, 0x400, 0x200);
        func_0010CEE0(0);
        func_001017F0(D_70000060, px);
        func_00101150(0, 0);
        D_01DA4790 = px;
        D_01DA4794 = 0;
        D_01DA4798 = 0;
        D_01DA479C = 0;
    }
    for (i = 0; i < p->n; i++) {
        q = l->c[i].c;
        u = d->u;
        u += q;
        x = l->c[i].x + (s16)(l->x >> 16);
        size = l->size;
        sz = size * l->c[i].s;
        y = l->c[i].y + (s16)(l->y >> 16);
        x1 = x + sz;
        if (D_009CB280) {
            y = y * 448 / 480;
        } else {
            y -= 16;
        }
        y1 = y + sz;
        u0 = u->u;
        u1 = u0 + (s16)size;
        v0 = u->v;
        v1 = v0 + (s16)size;
        if (v0 < 512) {
            if (v1 > 512) {
                y1 -= v1 - 512;
                v1 = 512;
            }
            D_01DC0370 = D_700000D0;
            ((u64 *)D_01DC0370)[0] = (u64)4 | (u64)0x10000000 << 32;
            ((u64 *)D_01DC0370)[1] = 0xE;
            ((u64 *)D_01DC0370)[2] = 0;
            ((u64 *)D_01DC0370)[3] = 0x3F;
            ((u64 *)D_01DC0370)[4] = (u64)0x3480 | (u64)16 << 14 | (u64)0x14 << 20 | (u64)10 << 26 | (u64)9 << 30 |
                                     (u64)1 << 34 | (u64)1 << 35 | (u64)0x3E80 << 37 | (u64)2 << 51 | (u64)0 << 55 |
                                     (u64)0 << 56 | (u64)1 << 61;
            ((u64 *)D_01DC0370)[5] = 6;
            ((u64 *)D_01DC0370)[6] = 0;
            ((u64 *)D_01DC0370)[7] = 0x14;
            ((u64 *)D_01DC0370)[8] = 5;
            ((u64 *)D_01DC0370)[9] = 8;
            ((u64 *)D_01DC0370)[10] = (u64)0x8001 | (u64)0x60AB4000 << 32;
            ((u64 *)D_01DC0370)[11] = 0x513513;
            D_01DC0370 += 24;
            D_01DC0370[0] = u0 * 16 + 8;
            D_01DC0370[1] = v0 * 16 + 8;
            D_01DC0370[2] = 0;
            D_01DC0370[3] = 0;
            D_01DC0370 += 4;
            D_01DC0370[0] = 0x80;
            D_01DC0370[1] = 0x80;
            D_01DC0370[2] = 0x80;
            D_01DC0370[3] = 0x80;
            D_01DC0370 += 4;
            D_01DC0370[0] = x * 16 + 0x6C00;
            D_01DC0370[1] = y * 16 + 0x7200;
            D_01DC0370[2] = -0x57CD;
            D_01DC0370[3] = 0;
            D_01DC0370 += 4;
            D_01DC0370[0] = u1 * 16;
            D_01DC0370[1] = v1 * 16;
            D_01DC0370[2] = 0;
            D_01DC0370[3] = 0;
            D_01DC0370 += 4;
            D_01DC0370[0] = 0x80;
            D_01DC0370[1] = 0x80;
            D_01DC0370[2] = 0x80;
            D_01DC0370[3] = 0x80;
            D_01DC0370 += 4;
            D_01DC0370[0] = x1 * 16 + 0x6C00;
            D_01DC0370[1] = y1 * 16 + 0x7200;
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
    }
}

/* 0x31CFA0 */
void func_0031CFA0(P_31C9D0 *p) {
    s8 *pal;
    F_31C9D0 *f;
    u16 q;
    s32 size;
    u32 i;
    L_31C9D0 *l;
    s32 v0;
    s8 *px;
    s32 u0;
    s32 x1;
    s32 x;
    U_31C9D0 *u;
    D_31C9D0 *d;
    s32 y;
    s32 sz;
    u32 u1;
    C_31C9D0 *c;
    s32 v1;
    s32 y1;
    d = &D_009BD500;
    l = p->w->l;
    f = p->f;
    px = (s8 *)f + f->px;
    pal = (s8 *)f + f->pal;
    if (pal != D_01DA4780) {
        func_001014C8(D_70000000, 0x3E80, 1, 2, 0, 0, 8, 2);
        func_0010CEE0(0);
        func_001017F0(D_70000000, pal);
        func_00101150(0, 0);
        D_01DA4780 = pal;
    }
    if (px + 0x40000 != D_01DA4790) {
        func_001014C8(D_70000060, 0x3480, 16, 0x14, 0, 0, 0x400, 0x200);
        func_0010CEE0(0);
        func_001017F0(D_70000060, px + 0x40000);
        func_00101150(0, 0);
        D_01DA4790 = px + 0x40000;
        D_01DA4794 = 0;
        D_01DA4798 = 0;
        D_01DA479C = 0;
    }
    for (i = 0; i < p->n; i++) {
        q = l->c[i].c;
        u = d->u;
        u += q;
        x = l->c[i].x + (s16)(l->x >> 16);
        size = l->size;
        sz = size * l->c[i].s;
        y = l->c[i].y + (s16)(l->y >> 16);
        x1 = x + sz;
        if (D_009CB280) {
            y = y * 448 / 480;
        } else {
            y -= 16;
        }
        y1 = y + sz;
        u0 = u->u;
        u1 = u0 + (s16)size;
        v0 = u->v;
        v1 = v0 + (s16)size;
        if (v1 > 512) {
            if (v0 < 512) {
                y += 512 - v0;
                v0 = 512;
            }
            D_01DC0370 = D_700000D0;
            ((u64 *)D_01DC0370)[0] = (u64)4 | (u64)0x10000000 << 32;
            ((u64 *)D_01DC0370)[1] = 0xE;
            ((u64 *)D_01DC0370)[2] = 0;
            ((u64 *)D_01DC0370)[3] = 0x3F;
            ((u64 *)D_01DC0370)[4] = (u64)0x3480 | (u64)16 << 14 | (u64)0x14 << 20 | (u64)10 << 26 | (u64)9 << 30 |
                                     (u64)1 << 34 | (u64)1 << 35 | (u64)0x3E80 << 37 | (u64)2 << 51 | (u64)0 << 55 |
                                     (u64)0 << 56 | (u64)1 << 61;
            ((u64 *)D_01DC0370)[5] = 6;
            ((u64 *)D_01DC0370)[6] = 0;
            ((u64 *)D_01DC0370)[7] = 0x14;
            ((u64 *)D_01DC0370)[8] = 5;
            ((u64 *)D_01DC0370)[9] = 8;
            ((u64 *)D_01DC0370)[10] = (u64)0x8001 | (u64)0x60AB4000 << 32;
            ((u64 *)D_01DC0370)[11] = 0x513513;
            D_01DC0370 += 24;
            D_01DC0370[0] = u0 * 16 + 8;
            D_01DC0370[1] = (v0 - 512) * 16 + 8;
            D_01DC0370[2] = 0;
            D_01DC0370[3] = 0;
            D_01DC0370 += 4;
            D_01DC0370[0] = 0x80;
            D_01DC0370[1] = 0x80;
            D_01DC0370[2] = 0x80;
            D_01DC0370[3] = 0x80;
            D_01DC0370 += 4;
            D_01DC0370[0] = x * 16 + 0x6C00;
            D_01DC0370[1] = y * 16 + 0x7200;
            D_01DC0370[2] = -0x57CD;
            D_01DC0370[3] = 0;
            D_01DC0370 += 4;
            D_01DC0370[0] = u1 * 16;
            D_01DC0370[1] = (v1 - 512) * 16;
            D_01DC0370[2] = 0;
            D_01DC0370[3] = 0;
            D_01DC0370 += 4;
            D_01DC0370[0] = 0x80;
            D_01DC0370[1] = 0x80;
            D_01DC0370[2] = 0x80;
            D_01DC0370[3] = 0x80;
            D_01DC0370 += 4;
            D_01DC0370[0] = x1 * 16 + 0x6C00;
            D_01DC0370[1] = y1 * 16 + 0x7200;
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
    }
}
