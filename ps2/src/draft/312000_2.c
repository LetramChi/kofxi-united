/* 0x312000-0x312FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} V_307B90;
typedef struct {
    s32 n;
    V_307B90 v[16];
    s32 pad[3];
    u32 z;
    void (*f)(void);
} E_312B40;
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
    u32 col;
    s32 kC;
    s32 x;
    s32 y;
    s32 flip;
    s32 w;
    s32 h;
    u32 sx;
    u32 sy;
} B_312CB0;
typedef int __attribute__((mode(TI))) s128_1A0F90;

extern E_312B40 D_01DA4DF0[];
extern s32 *D_01DC0370;
extern s32 D_009BE688;
extern s32 D_01D4D920;
extern s32 D_01D4D938;
extern s32 D_01DA29E0;
extern s32 D_700000C0[];
extern s32 D_700000D0[];
extern s32 D_70000190[];
extern s8 *D_01DA4790;
extern s8 D_01DA29C0[];
extern s8 D_01DA29D0[];
extern s8 D_70000060[];
extern u8 D_01D4D940;
extern volatile u16 D_01DFBE92;
extern volatile u8 D_009CB280;

extern s16 func_00312100(u8, u8);
extern s32 func_002741E8(void);
extern s32 func_00312C20(s32);
extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void func_00101150(s32, s32);
extern void func_001014C8(void *, s16, s32, s32, s32, s32, s16, s16);
extern void func_001017F0(void *, void *);
extern void func_00102810(s32, void *);
extern void func_0010CEE0(s32);
extern void func_0011C188(s32);
extern void func_003121B0(void);
extern void func_003122F0(void);
extern void func_00312410(void);
extern void func_00312490(void);
extern void func_00312740(void);
extern void func_00312790(void);
extern void func_00312CB0(B_312CB0 *);
extern void func_00314180(void);
extern void njDrawPolygon2DExSetData(V_307B90 *, s32);
extern void task_set_next(void (*)(void));

static inline s32 adj_312CB0(u32 y) {
    return D_009CB280 ? (((s32)y - 0x8000) * 448 / 480 + 0x8000) & ~0xF : y;
}

/* 0x3121B0 */
void func_003121B0(void) {
    if (D_01D4D938 != 0) {
        D_01D4D938--;
        return;
    }
    D_01D4D938 = D_01D4D920 - 1;
    while (!func_00312100(D_01D4D940, D_01D4D938)) {
        D_01D4D938--;
    }
}

/* 0x312410 */
void func_00312410(void) {
    func_003122F0();
    func_0011C188(0);
    if (func_002741E8()) {
        *(s32 *)1 = 1;
    }
    memset(D_01DA29D0, 0, 16);
    memset(D_01DA29C0, 0, 16);
    task_set_next(func_00312490);
    func_00312490();
}

/* 0x312740 */
void func_00312740(void) {
    D_01DFBE92--;
    if (D_01DFBE92 == 0) {
        task_set_next(func_00312790);
    }
}

/* 0x312B40 */
void njDrawPolygon2DExSetData(V_307B90 *v, s32 n) {
    E_312B40 *e;
    if (D_01DA29E0 >= 400) {
        *(s32 *)1 = 1;
    }
    if (n > 16) {
        *(s32 *)1 = 1;
    }
    e = &D_01DA4DF0[D_01DA29E0++];
    e->z = (u32)(1000.0f * v->z) + 0x80000000;
    e->f = func_00314180;
    e->n = n;
    memcpy((s8 *)e + 4, v, n * 16);
}

/* 0x312CB0 */
void func_00312CB0(B_312CB0 *p) {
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
    B_312CB0 *s;
    s32 x;
    s = (B_312CB0 *)((s32)p + 0);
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
    dx = (tw * s->sx) >> 8;
    u1 = tw * 16;
    x = s->x;
    if (s->flip & 1) {
        dx = -dx;
        x += s->w;
    }
    x0 = x;
    dy = (th * s->sy) >> 8;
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
                        func_001014C8(D_70000060, 0x3480, 4, 2, 0, 0, tw, th);
                        func_0010CEE0(0);
                        func_001017F0(D_70000060, px);
                        func_00101150(0, 0);
                    } else {
                        func_001014C8(D_70000060, 0x3480, 4, 0, 0, 0, tw, th);
                        func_0010CEE0(0);
                        func_001017F0(D_70000060, px);
                        func_00101150(0, 0);
                    }
                    D_01DA4790 = (s8 *)px;
                }
                D_01DC0370 = D_700000D0;
                d = (u64 *)D_01DC0370;
                d[0] = (u64)4 | (u64)0x10000000 << 32;
                d[1] = 0xE;
                d[2] = 0;
                d[3] = 0x3F;
                D_01DC0370 += 8;
                d = (u64 *)D_01DC0370;
                if (t->psm != 2) {
                    d[0] = (u64)0x3480 | (u64)4 << 14 | (u64)2 << 20 | (u64)func_00312C20(tw) << 26 |
                           (u64)func_00312C20(th) << 30 | (u64)1 << 34 | (u64)tfx << 35 | (u64)0 << 37 | (u64)0 << 51 |
                           (u64)0 << 55 | (u64)0 << 56 | (u64)1 << 61;
                } else {
                    d[0] = (u64)0x3480 | (u64)4 << 14 | (u64)0 << 20 | (u64)func_00312C20(tw) << 26 |
                           (u64)func_00312C20(th) << 30 | (u64)1 << 34 | (u64)tfx << 35 | (u64)0 << 37 | (u64)0 << 51 |
                           (u64)0 << 55 | (u64)0 << 56 | (u64)1 << 61;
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
                D_01DC0370[0] = 8;
                D_01DC0370[1] = 8;
                D_01DC0370[2] = 0;
                D_01DC0370[3] = 0;
                D_01DC0370 += 4;
                D_01DC0370[0] = r;
                D_01DC0370[1] = g;
                D_01DC0370[2] = b;
                D_01DC0370[3] = a;
                D_01DC0370 += 4;
                D_01DC0370[0] = x * 16 + 0x6C00;
                D_01DC0370[1] = adj_312CB0((y) * 16 + 0x7100);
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
                D_01DC0370[0] = (x + dx) * 16 + 0x6C00;
                D_01DC0370[1] = D_009CB280
                                    ? (((s32)((u32)((y + dy) * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF
                                    : (y + dy) * 16 + 0x7100;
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
            px += size;
            x += dx;
        }
        y += dy;
    }
}
