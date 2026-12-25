/* 0x33E000-0x33EFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[32];
} M_33E170;
typedef struct {
    s8 p[6];
    u8 on;
    s8 q[0x145];
    M_33E170 m[7];
    s8 r[0x1C];
} T_33E170;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
    s8 p[3];
} R_330D40;
typedef struct {
    s8 id;
    s8 st;
    s16 x;
    s16 y;
    s8 q[2];
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
} W_331CA0;
typedef struct {
    s8 a[16];
    W_331CA0 *w;
} K_331CA0;

extern R_330D40 D_003D37B0[];
extern R_330D40 D_003D37E0;
extern R_330D40 D_003D37EC;
extern R_330D40 D_003D37F8;
extern R_330D40 D_003D3804;
extern R_330D40 D_003D3810;
extern R_330D40 D_003D381C;
extern T_33E170 teams[];
extern s32 D_01DDE7C8;
extern s32 D_01DDE7D0;
extern s32 D_01DDE7E8;
extern s32 D_01DDE808;
extern s32 D_01DDEA60;
extern s32 D_01DDEA64;
extern s32 D_01DDEA68;
extern s32 D_01DDEA6C;
extern s32 D_01DDEA78;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404F08[];
extern u8 D_003D3F08[];
extern u8 D_009CB248;
extern u8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 D_01DDE820;

extern K_331CA0 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern void func_0014B240(void);
extern void func_00155CA0(K_331CA0 *);
extern void func_00302AE0(R_330D40 *, s32, s32);
extern void func_00302BA0(R_330D40 *, s32, s32, s32);
extern void func_00302E00(R_330D40 *, s32, s32, s32, s32);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0030D680(void);
extern void func_00311270(M_33E170 *, u16);
extern void func_0032FCD0(void);
extern void func_0032FF70(void (*)(void), s8, s8, s16, s32, s32);
extern void func_0033DFC0(u32);
extern void func_0033E0B0(u32);
extern void func_0033E170(s32);
extern void func_0033E330(void (*fn)(void), s8, s8, s16, s16, s32, s32, s32, s32, s32);
extern void func_0033E400(void);
extern void func_0033E790(K_331CA0 *);
extern void func_0033EA40(void);
extern void func_0033F940(void);
extern void func_00340870(void);
extern void func_00340E10(void);
extern void func_00341080(void);
extern void task_set(void (*)(void));

/* 0x33E170 */
void func_0033E170(s32 a) {
    switch (D_009CB248 = D_009CB248) {
        T_33E170 *t;
        u8 k;
    case 0:
        func_0014B240();
        break;

    case 1:
        teams[0].on = 0;
        1 [(T_33E170 *)teams].on = 1;
        func_0033DFC0(0);
        func_0014B240();
        break;

    case 2:
        teams[1].on = 0;
        teams[0].on = 1;
        func_0033DFC0(1);
        func_0014B240();
        break;

    case 4:
        if (a != 0) {
            teams[k = ((u8)a) - 1].on = 1;
            teams[k ^ 1].on = 0;
            func_0033DFC0((u8)(k ^ 1));
            func_0014B240();
            break;
        }

    case 3:
        teams[0].on = 0;
        teams[1].on = 0;
        func_00311270(teams[0].m + 0, 0);
        func_00311270(teams[0].m + 1, 1);
        func_00311270(teams[0].m + 2, 2);
        t = teams + 1;
        func_00311270(&t->m[0], 3);
        func_00311270(&1 [t->m], 4);
        func_00311270(t->m + 2, 5);
        func_0033E0B0(0);
        func_0033E0B0(1);
        func_0014B240();
        break;
    }
}

/* 0x33E790 */
void func_0033E790(K_331CA0 *t) {
    W_331CA0 *w;
    s32 x, y, n;
    R_330D40 *r;
    w = t->w;
    x = w->x;
    y = w->y;
    switch (w->st) {
    case 0:
        if (w->vC == 0) {
            x += w->v14;
            if (x >= w->v18) {
                x = w->v18;
                w->st++;
            }
        } else {
            x -= w->v14;
            if (x <= w->v18) {
                x = w->v18;
                w->st++;
                if (w->id == 3) {
                    D_01DDE810 |= 2;
                }
            }
        }
        break;
    case 1:
        if (D_01DDE818 >= 3) {
            w->st++;
        }
        break;
    case 2:
        if (w->vC == 0) {
            x -= 0x30;
            if (x <= -0x120) {
                D_01DDE810 |= 2;
                func_00155CA0(t);
                return;
            }
        } else {
            x += 0x30;
            if (x > 0x280) {
                D_01DDE810 |= 2;
                func_00155CA0(t);
                return;
            }
        }
        break;
    }
    w->x = x;
    w->y = y;
    n = 0xC0;
    if (w->id == 3) {
        n = 0x40;
    }
    if (main_menu_row == w->id) {
        func_00302AE0(&D_003D3804, x, y);
        func_00302E00(&D_003D3810, x + 0x20, y, n, 0x20);
        func_00302AE0(&D_003D381C, x + 0x20 + n, y);
        func_00302AE0(&D_003D37B0[w->id], x, y);
    } else {
        func_00302BA0(&D_003D37E0, x, y, 0xA0);
        r = (R_330D40 *)(s32)&D_003D37EC;
        func_00302EA0(x + 0x20, y - 16, -0x57CD, n, 0x20, r->x, r->y, r->w, r->h, 0xA0, 0, 1);
        func_00302BA0(&D_003D37F8, x + 0x20 + n, y, 0xA0);
        func_00302AE0(&D_003D37B0[w->id], x, y);
    }
}

/* 0x33EA40 */
void func_0033EA40(void) {
    s32 n;
    switch (D_01DDE818) {
    case 0:
        func_0032FCD0();
        D_01DDE808 = 0;
        main_menu_row = 0;
        main_menu_column = 0;
        D_01DDE818++;
        break;
    case 1:
        if ((D_01DDE7D0 & 3) == 0) {
            switch (D_01DDE7C8) {
            case 0:
                func_0032FF70(func_0033F940, 1, D_01DDE7C8, 0x280, 0x50, 0x140);
                D_01DDE7C8++;
                break;
            case 1:
            case 2:
                n = (D_01DDE7C8 - 1) * 3;
                func_0033E330(func_0033F940, 0, D_01DDE7C8, -0x120, 0x80, 0, n, n + 1, n + 2, 0);
                func_0033E330(func_0033F940, 1, D_01DDE7C8 + 1, 0x260, 0x80, 0x140, n + 3, n + 4, n + 5, 0);
                D_01DDE7C8 += 2;
                break;
            case 3:
            case 4:
                n = (D_01DDE7C8 - 1) * 3;
                func_0033E330(func_0033F940, 0, D_01DDE7C8, -0x120, 0xD8, 0x18, n, n + 1, n + 2, 0);
                func_0033E330(func_0033F940, 1, D_01DDE7C8 + 1, 0x260, 0xD8, 0x158, n + 3, n + 4, n + 5, 0);
                D_01DDE7C8 += 2;
                break;
            case 5:
            case 6:
                n = (D_01DDE7C8 - 1) * 3;
                func_0033E330(func_0033F940, 0, D_01DDE7C8, -0x120, 0x130, 0, n, n + 1, n + 2, 0);
                func_0033E330(func_0033F940, 1, D_01DDE7C8 + 1, 0x260, 0x130, 0x140, n + 3, n + 4, n + 5, 1);
                D_01DDE7C8 += 2;
                break;
            case 7:
                func_0032FF70(func_0033F940, 0, 7, -0x120, 0x190, 0x40);
                D_01DDE7C8++;
                break;
            case 8:
                func_0032FF70(func_0033F940, 1, 8, 0x280, 0x190, 0x1E0);
                D_01DDE7C8++;
                break;
            }
        }
        if (D_01DDE810 & 1 && D_01DDE810 & 2 && D_01DDE7C8 >= 9) {
            func_00155B50(func_00340870, D_00404F08, 0, 0, 0);
            D_01DDE810 = 0;
            D_01DDE818++;
        }
        D_01DDE7D0++;
        break;
    case 2:
        if (D_01DDE7D0 < 0x55) {
            D_01DDE7D0++;
            if (D_01DDE7D0 == 0x55) {
                func_0030D680();
            }
        }
        break;
    case 3:
        if (D_01DDE810 & 2) {
            D_01DDEA64 += D_01DDEA6C;
            if (D_01DDEA64 < 0) {
                D_01DDEA64 = D_003D3F08[D_01DDEA78] - 1;
            } else if (D_01DDEA64 >= D_003D3F08[D_01DDEA78]) {
                D_01DDEA64 = 0;
            }
            D_01DDEA68 = 0;
            D_01DDE810 = 0;
            D_01DDE7D0 = 0;
            D_01DDE7C8 = 0;
            D_01DDE818 = 4;
        }
        break;
    case 4:
        if ((D_01DDE7D0++ & 3) == 0) {
            switch (D_01DDE7C8) {
            case 1:
            case 2:
                n = (D_01DDE7C8 - 1) * 3;
                func_0033E330(func_0033F940, 0, D_01DDE7C8, -0x120, 0x80, 0, n, n + 1, n + 2, 0);
                func_0033E330(func_0033F940, 1, D_01DDE7C8 + 1, 0x260, 0x80, 0x140, n + 3, n + 4, n + 5, 0);
                D_01DDE7C8 += 2;
                break;
            case 3:
            case 4:
                n = (D_01DDE7C8 - 1) * 3;
                func_0033E330(func_0033F940, 0, D_01DDE7C8, -0x120, 0xD8, 0x18, n, n + 1, n + 2, 0);
                func_0033E330(func_0033F940, 1, D_01DDE7C8 + 1, 0x260, 0xD8, 0x158, n + 3, n + 4, n + 5, 0);
                D_01DDE7C8 += 2;
                break;
            case 5:
            case 6:
                n = (D_01DDE7C8 - 1) * 3;
                func_0033E330(func_0033F940, 0, D_01DDE7C8, -0x120, 0x130, 0, n, n + 1, n + 2, 0);
                func_0033E330(func_0033F940, 1, D_01DDE7C8 + 1, 0x260, 0x130, 0x140, n + 3, n + 4, n + 5, 1);
                D_01DDE7C8 += 2;
                break;
            case 0:
            case 7:
            case 8:
                D_01DDE7C8++;
                break;
            }
        }
        if (D_01DDE810 & 2) {
            func_00155B50(func_00340870, D_00404F08, 0, 0, 0);
            D_01DDE810 = 0;
            D_01DDE818 = 2;
        }
        break;
    case 9:
        if (D_01DDE810 & 1 && D_01DDE810 & 2 && D_01DDE810 & 4) {
            D_01DDEA60 = 2;
            task_set(func_00340E10);
            D_01DDE818 = 0;
            func_00302EA0(0, -0x10, -1, 0x280, 0x1E0, 0, 0, 16, 16, (u8)D_01DDE7E8, 0, 0);
            D_01DDE820 = 18;
        }
        break;
    case 10:
        if (D_01DDE810 & 1 && D_01DDE810 & 2) {
            task_set(func_0033E400);
            D_01DDE820 = 14;
            D_01DDE818 = 0;
            main_menu_row = 1;
            if (D_01DDEA78 == 0) {
                main_menu_row = 0;
            }
            func_00341080();
        }
        break;
    }
}
