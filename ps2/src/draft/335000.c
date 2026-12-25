/* 0x335000-0x335FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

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
} W_335250;
typedef struct {
    s8 a[16];
    W_335250 *w;
} K_335250;

extern R_330D40 D_003D1AC0;
extern R_330D40 D_003D1ACC;
extern R_330D40 D_003D1AD8;
extern R_330D40 D_003D1AE4;
extern R_330D40 D_003D1AF0;
extern R_330D40 D_003D1AFC;
extern R_330D40 D_003D2230[];
extern s32 D_01DDE7C8;
extern s32 D_01DDE7D0;
extern s32 D_01DDE808;
extern s32 main_menu_row;
extern u8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 D_01DDE820;

extern s32 func_00336AF0(s32, s32);
extern void func_00302AE0(R_330D40 *, s32, s32);
extern void func_00302BA0(R_330D40 *, s32, s32, s32);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032FCD0(void);
extern void func_0032FF70(void (*)(void), s8, s8, s16, s32, s32);
extern void func_00330010(void (*)(void), s8, s8, s16, s16, s32);
extern void func_00330220(void);
extern void func_00334F60(void);
extern void func_00335250(K_335250 *);
extern void func_00335420(void);
extern void func_003356C0(void);
extern void task_set(void (*)(void));

/* 0x335250 */
void func_00335250(K_335250 *t) {
    W_335250 *w;
    R_330D40 *r;
    s32 x, y, n;
    func_00330220();
    w = t->w;
    x = w->x;
    y = w->y;
    switch (w->id) {
    case 0:
        func_00302AE0(D_003D2230, x, y);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        n = 0xC0;
        if (w->id == 7) {
            n = 0x40;
        }
        if (D_01DDE808 == w->id - 1) {
            func_00302AE0(&D_003D1AE4, x, y);
            r = (R_330D40 *)(s32)&D_003D1AF0;
            func_00302EA0(x + 0x20, y - 16, -0x57CD, n, 0x20, r->x, r->y, r->w, r->h, 0xFF, 0, 1);
            func_00302AE0(&D_003D1AFC, x + 0x20 + n, y);
        } else {
            func_00302BA0(&D_003D1AC0, x, y, 0xA0);
            r = (R_330D40 *)(s32)&D_003D1ACC;
            func_00302EA0(x + 0x20, y - 16, -0x57CD, n, 0x20, r->x, r->y, r->w, r->h, 0xA0, 0, 1);
            func_00302BA0(&D_003D1AD8, x + 0x20 + n, y, 0xA0);
        }
        func_00302AE0(&D_003D2230[w->id], x, y);
        break;
    }
}

/* 0x335420 */
void func_00335420(void) {
    switch (D_01DDE818) {
    case 0:
        func_0032FCD0();
        D_01DDE818++;
        break;
    case 1:
        if ((D_01DDE7D0 & 3) == 0 && D_01DDE7C8 < 12) {
            switch (D_01DDE7C8) {
            case 0:
                func_0032FF70(func_003356C0, 1, 0, -0x80, 0x30, 0x158);
                D_01DDE7C8++;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                func_0032FF70(func_003356C0, 0, D_01DDE7C8, -0x120, (D_01DDE7C8 - 1) * 64 + 0x50, 0x28);
                D_01DDE7C8++;
                break;
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
                func_0032FF70(func_003356C0, 1, D_01DDE7C8, 0x280, (D_01DDE7C8 - 6) * 64 + 0x50, 0x140);
                D_01DDE7C8++;
                break;
            case 11:
                func_00330010(func_003356C0, 1, 11, 0x280, 0x190, 0x1E0);
                D_01DDE7C8++;
                break;
            }
        }
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            D_01DDE818++;
        }
        D_01DDE7D0++;
        break;
    case 2:
        if (func_00336AF0(0x2000, 3)) {
            D_01DDE818 = 4;
            D_01DDE810 = 0;
        } else if (func_00336AF0(0x4000, 3)) {
            D_01DDE818 = 4;
            D_01DDE810 = 0;
        }
        break;
    case 4:
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            task_set(func_00334F60);
            D_01DDE820 = 7;
            main_menu_row = D_01DDE808;
            D_01DDE818 = 0;
        }
        break;
    }
}
