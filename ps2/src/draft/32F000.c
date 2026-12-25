/* 0x32F000-0x32FFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef struct {
    u64 g[12];
    s32 v[6][4];
} K_32E0F0;
typedef struct {
    s32 x;
    s32 y;
    s32 k8;
    u16 w;
    u16 h;
    s8 q[0x4A];
    u8 k5A;
    s8 q2[5];
    s32 k60;
    s32 k64;
    f32 sx;
    f32 sy;
    u8 fl;
} S_32F6E0;
typedef struct {
    s32 x;
    s32 y;
    s8 q[4];
    u16 w;
    u16 h;
    s8 *pal;
    s16 al;
    s8 q2[2];
    void *t;
    s8 *img;
    s8 q3[0x3A];
    u8 b5A;
    s8 q4[5];
    s32 k60;
    u32 k64;
    f32 sx;
    f32 sy;
    u8 fl;
} O_32F4B0;

extern K_32E0F0 D_01DDE510[];
extern f32 D_009B4534;
extern s16 D_009BDB2C;
extern s32 D_009BE688;
extern s32 D_01DA4794;
extern s32 D_01DA4798;
extern s32 D_01DA479C;
extern s32 D_01DA47A0;
extern s32 D_01DDE500[];
extern s32 D_01DDE5D0[];
extern s32 D_01DDE7D8;
extern s32 D_01DDE7E8;
extern s32 D_01DDE808;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404648;
extern s8 D_01DDE818;
extern s8 D_01DDE820;
extern s8 game_mode;
extern u8 D_009B4530;
extern volatile u8 D_009CB280;

extern s32 func_0014BC30(s32);
extern s32 func_0014CC60();
extern s32 func_0014E3F0(s32, s32);
extern s32 func_001A0530(s32);
extern s32 func_001A0910();
extern s32 func_00301AE0(s32, s32);
extern s32 func_00301FD0();
extern s32 func_0032FD40(void);
extern s32 task_set(s8 *);
extern s8 *func_00155B50(s8 *, s8 *, s32, s32, s8 *);
extern u8 func_00162D30(s16);
extern void func_00102810(s32, void *);
extern void func_0010CEE0(s32);
extern void func_00301600(s32);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032DC80(void *, u32);
extern void func_0032DEE0(u16, u16, void *, void *);
extern void func_0032E0F0(s32, s32, s32, s32, s32, s32, s32, s32, u32, u32, u32, u32);
extern void func_0032F250(s32, s32, s32, s32, s32, s32, s32, s32, u32, u32, u32, u32);
extern void func_0032F4B0(O_32F4B0 *);
extern void func_0032F6E0(S_32F6E0 *);
extern void func_0032FA10(O_32F4B0 *);
extern void func_0032FAF0(void);
extern void func_0032FBA0(void);
extern void func_0032FC40(void);
extern void func_0032FCD0(void);
extern void func_003302F0(void);
extern void func_00330970();
extern void task_main_menu();

/* 0x32F250 */
void func_0032F250(s32 x0, s32 y0, s32 x1, s32 y1, s32 u0, s32 v0, s32 u1, s32 v1, u32 r, u32 g, u32 b, u32 a) {
    K_32E0F0 *k = (K_32E0F0 *)(s32)D_01DDE510;
    k[0].g[0] = (u64)4 | (u64)0x10000000 << 32;
    k[0].g[1] = 0xE;
    k[0].g[2] = 0;
    k[0].g[3] = 0x3F;
    k[0].g[4] = (u64)0x3480 | (u64)8 << 14 | (u64)0x14 << 20 | (u64)9 << 26 | (u64)9 << 30 | (u64)1 << 34 |
                (u64)0 << 35 | (u64)0x3E80 << 37 | (u64)0 << 51 | (u64)0 << 55 | (u64)0 << 56 | (u64)1 << 61;
    k[0].g[5] = 6;
    k[0].g[6] = 0;
    k[0].g[7] = 0x14;
    k[0].g[8] = 5;
    k[0].g[9] = 8;
    k[0].g[10] = (u64)0x8001 | (u64)0x60AB4000 << 32;
    k[0].g[11] = 0x513513;
    k[0].v[0][0] = u0;
    k[0].v[0][1] = v0;
    k[0].v[0][2] = 0;
    k[0].v[0][3] = 0;
    k[0].v[1][0] = r;
    k[0].v[1][1] = g;
    k[0].v[1][2] = b;
    k[0].v[1][3] = a;
    k[0].v[2][0] = x0 * 16 + 0x6C00;
    k[0].v[2][1] =
        D_009CB280 ? (((s32)((u32)(y0 * 16) + 0x7000) - 0x8000) * 448 / 480 + 0x8000) & ~0xF : y0 * 16 + 0x7000;
    k[0].v[2][2] = -0x57CD;
    k[0].v[2][3] = 0;
    k[0].v[3][0] = u1;
    k[0].v[3][1] = v1;
    k[0].v[3][2] = 0;
    k[0].v[3][3] = 0;
    k[0].v[4][0] = r;
    k[0].v[4][1] = g;
    k[0].v[4][2] = b;
    k[0].v[4][3] = a;
    k[0].v[5][0] = x1 * 16 + 0x6C00;
    k[0].v[5][1] =
        D_009CB280 ? (((s32)((u32)(y1 * 16) + 0x7000) - 0x8000) * 448 / 480 + 0x8000) & ~0xF : y1 * 16 + 0x7000;
    k[0].v[5][2] = -0x57CD;
    k[0].v[5][3] = 0;
    *(s128_1A0F90 *)D_01DDE500 = 0;
    D_01DDE500[0] = 0x1000000C;
    *(s128_1A0F90 *)D_01DDE5D0 = 0;
    D_01DDE5D0[0] = 0x70000000;
    func_0010CEE0(0);
    func_00102810(D_009BE688, D_01DDE500);
    while (*(volatile s32 *)0x1000A000 & 0x100)
        ;
}

/* 0x32F6E0 */
void func_0032F6E0(S_32F6E0 *s) {
    s32 x;
    s32 y;
    s32 x1;
    s32 y1;
    s32 u0;
    s32 u1;
    s32 v0;
    s32 v1;
    s32 h;
    s32 top;
    u32 r;
    u32 g;
    u32 b;
    u32 a;
    u32 fl;
    u32 m;
    s32 w;
    x = s->x;
    w = s->w * 8;
    y = s->y;
    x1 = x + s->sx * w;
    y1 = y + s->sy * (s->h * 8);
    fl = s->fl;
    if (fl & 2) {
        u0 = w * 16 - 8;
        u1 = 0;
    } else {
        u0 = 8;
        u1 = w * 16;
    }
    if (s->k5A) {
        top = y1 + D_009BDB2C;
        h = y1 - y;
        switch (D_009B4530) {
        case 0:
        case 2:
            y1 = 672.0f + (top - 672) * D_009B4534;
            y = y1 - h * D_009B4534;
            m = fl;
            break;
        case 1:
        case 3:
            y = 672.0f - (top - 672) * D_009B4534;
            y1 = y + h * D_009B4534;
            m = fl ^ 1;
            break;
        }
        y -= D_009BDB2C;
        y1 -= D_009BDB2C;
#ifdef KOFXI_PORT
        y += 16, y1 += 16;      /* as func_0032F4B0 */
#endif
        switch (D_009B4530) {
        case 0:
        case 1:
            r = g = b = 0;
            a = (func_00162D30(top) + 1) >> 1;
            break;
        case 2:
        case 3:
            r = g = b = 0x80;
            a = (func_00162D30(top) + 1) >> 1;
            break;
        }
        if (m & 1) {
            v0 = s->h * 8 * 16 - 8;
            v1 = 0;
        } else {
            v0 = 8;
            v1 = s->h * 8 * 16;
        }
        if (s->k60 == 0x2000) {
            func_0032E0F0(x, y, x1, y1, u0, v0, u1, v1, r, g, b, a);
        } else {
            func_0032F250(x, y, x1, y1, u0, v0, u1, v1, r, g, b, a);
        }
    }
}

/* 0x32FA10 */
void func_0032FA10(O_32F4B0 *o) {
    D_01DA47A0 = 0;
    D_01DA479C = 0;
    D_01DA4798 = 0;
    D_01DA4794 = 0;
    func_0032DC80(o->pal, o->k64);
    func_0032DEE0(o->w, o->h, o->t, o->img);
    func_0032F4B0(o);
}

/* 0x32FAF0 */
void func_0032FAF0(void) {
    game_mode = 0;
    D_01DDE820 = 0;
    main_menu_row = 0;
    main_menu_column = 0;
    D_01DDE808 = 0;
    D_01DDE818 = 0;
    D_01DDE7E8 = 0;
    D_01DDE7D8 = 8;
    func_001A0530(0x202);
    task_set((s8 *)task_main_menu);
    func_0014CC60();
    func_0014E3F0(0x126, 0);
    func_00301FD0();
    func_00301AE0(0, 6);
    func_00301AE0(0, 9);
    func_0014BC30(1);
}

/* 0x32FBA0 */
void func_0032FBA0(void) {
    game_mode = 0;
    D_01DDE820 = 0;
    main_menu_row = 3;
    main_menu_column = 1;
    D_01DDE808 = 7;
    D_01DDE818 = 0;
    D_01DDE7E8 = 0;
    D_01DDE7D8 = 8;
    func_001A0530(0x202);
    task_set((s8 *)task_main_menu);
    func_0014CC60();
    func_00301FD0();
    func_00301AE0(0, 6);
    func_00301AE0(0, 9);
}

/* 0x32FC40 */
void func_0032FC40(void) {
    game_mode = 0;
    D_01DDE820 = 0;
    D_01DDE808 = 0;
    D_01DDE818 = 0;
    D_01DDE7E8 = 0;
    D_01DDE7D8 = 8;
    func_001A0910();
    func_001A0530(0x202);
    task_set((s8 *)task_main_menu);
    func_0014CC60();
    func_00301FD0();
    func_00301AE0(0, 6);
    func_00301AE0(0, 9);
}

/* 0x32FCD0 */
void func_0032FCD0(void) {
    s8 *temp_a0;

    func_00301AE0(0, 0);
    func_00301AE0(0, 1);
    func_00301600(4);
    func_003302F0();
    temp_a0 = FIELD(func_00155B50((s8 *)func_00330970, &D_00404648, 0, 0x34, 0), s8 *, 0x10);
    FIELD(temp_a0, s16, 2) = 0;
    FIELD(temp_a0, s16, 4) = -0x40;
    FIELD(temp_a0, s8, 1) = 0;
}

/* 0x32FD40 */
s32 func_0032FD40(void) {
    D_01DDE7E8 -= 8;
    if (D_01DDE7E8 <= 0) {
        D_01DDE7E8 = 0;
        return 1;
    }
    func_00302EA0(0, -16, -1, 0x280, 0x1E0, 0, 0, 16, 16, (u8)D_01DDE7E8, 0, 0);
    return 0;
}
