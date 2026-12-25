/* 0x33E000-0x33EFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 r0;
    u8 d;
    u8 e;
    u8 f;
    u8 r[25];
} MM_33E0B0;
typedef struct {
    s8 a[0x14C];
    MM_33E0B0 m[7];
    s8 r[0x1C];
} T_33E0B0;
typedef struct {
    s8 a;
    s8 b;
    s16 x;
    s16 y;
    s8 p[6];
    s32 c;
    s32 q;
    s32 v;
    s32 to;
    s32 d;
    s32 g;
    s8 r[8];
    s32 last;
} W_33E330;
typedef struct {
    s8 p[16];
    W_33E330 *w;
} K_33E330;

extern T_33E0B0 teams[];
extern s32 D_01DDE7C8;
extern s32 D_01DDE7D0;
extern s32 D_01DDE808;
extern s32 D_01DDEA60;
extern s32 D_01DDEA68;
extern s32 D_01DDEA78;
extern s32 main_menu_column;
extern s8 D_00404F08[];
extern u32 main_menu_row;
extern u8 D_003D37A0[];
extern u8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 D_01DDE820;
extern void (*D_003D3790[])(void);

extern K_33E330 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern s32 func_00336AF0(u16, s8);
extern s8 func_00336520(s8, s8);
extern u8 func_0013B010(s32, s32);
extern u8 func_0033DE90(void);
extern void func_00301AE0(s32, s32);
extern void func_0030D630(void);
extern void func_0030D680(void);
extern void func_00321410(void *, s32);
extern void func_0032FCD0(void);
extern void func_0032FF70(void (*)(void), s32, s8, s32, s32, s32);
extern void func_0033DDA0(void);
extern void func_0033E0B0(u8);
extern void func_0033E330(void (*fn)(void), s8, s8, s16, s16, s32, s32, s32, s32, s32);
extern void func_0033E400(void);
extern void func_0033E790(void);
extern void func_00340FB0(void);
extern void task_main_menu(void);
extern void task_set(void (*)(void));

/* 0x33E0B0 */
void func_0033E0B0(u8 n) {
    T_33E0B0 *t;
    u8 b, c, p;
    s32 i;
    t = n & 1 ? &teams[1] : &teams[0];
    b = n & 1 ? 3 : 0;
    func_0033DDA0();
    for (i = 0; i < 3; i++) {
        c = func_0033DE90();
        p = func_0013B010(c, 0x100);
        t->m[i].d = c;
        t->m[i].b = c;
        t->m[i].e = p;
        t->m[i].c = p;
        t->m[i].f = p;
        func_00321410(&t->m[i], b + i);
    }
}

/* 0x33E330 */
void func_0033E330(void (*fn)(void), s8 a, s8 b, s16 x, s16 y, s32 to, s32 f, s32 g, s32 h, s32 l) {
    W_33E330 *w = func_00155B50(fn, D_00404F08, 0, 0x34, 0)->w;
    w->c = a;
    w->a = b;
    w->x = x;
    w->y = y;
    w->b = 0;
    w->v = 0x30;
    w->to = to;
    w->g = f;
    w->g = g;
    w->g = h;
    w->last = l;
}

/* 0x33E400 */
void func_0033E400(void) {
    switch (D_01DDE818) {
    case 0:
        func_0032FCD0();
        main_menu_column = (D_01DDE808 = 0);
        func_00340FB0();
        D_01DDE818++;
        break;
    case 1:
        if (((D_01DDE7D0 & 3) == 0) && (D_01DDE7C8 < 4)) {
            switch (D_01DDE7C8) {
            case 0:
            case 1:
            case 2:
                func_0032FF70(func_0033E790, 0, D_01DDE7C8, -0x120, (D_01DDE7C8 * 32) + 0xC0, 0x20);
                D_01DDE7C8++;
                break;
            case 3:
                func_0032FF70(func_0033E790, 1, 3, 0x280, 0x190, 0x1E0);
                ++D_01DDE7C8;
                break;
            }
        }
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            D_01DDE818++;
        }
        if (D_01DDE7D0 <= 84) {
            D_01DDE7D0++;
            if (0x55 == D_01DDE7D0) {
                func_0030D680();
            }
        }
        D_01DDE7D0++;
        break;
    case 2:
        if (((s32)D_01DDE7D0) <= 84) {
            D_01DDE7D0++;
            if (0x55 == D_01DDE7D0) {
                func_0030D680();
            }
        }
        D_01DDE808 = (main_menu_row = func_00336520(main_menu_row, 4));
        if (func_00336AF0(0x2000, 3)) {
            D_01DDE818 = 3;
            if (D_01DDE808 == 3) {
                D_01DDE818 = 4;
            } else {
                func_00301AE0(D_01DDE808, 12);
            }
            D_01DDE810 = 0;
        } else if (func_00336AF0(0x4000, 3)) {
            D_01DDE818 = 4;
            D_01DDE810 = 0;
        }
        break;
    case 3:
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            task_set(D_003D3790[(s32)D_01DDE808]);
            D_01DDE820 = *(D_01DDE808 + D_003D37A0);
            D_01DDEA78 = D_01DDE808;
            D_01DDEA60 = 1;
            D_01DDE818 = (D_01DDEA68 = 0);
        }
        break;
    case 4:
        if ((1 & D_01DDE810) && ((s32)(D_01DDE810 & 2))) {
            task_set(task_main_menu);
            D_01DDE820 = 0;
            main_menu_row = 4;
            main_menu_column = 1;
            D_01DDE818 = 9;
            func_0030D630();
        }
        break;
    }
}
