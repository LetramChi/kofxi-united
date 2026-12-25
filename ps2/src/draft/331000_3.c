/* 0x331000-0x331FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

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
    s8 q[2];
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
} W_3303D0;
typedef struct {
    s8 a[16];
    W_3303D0 *w;
} K_3303D0;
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

extern R_330D40 D_003D1A60[];
extern R_330D40 D_003D1AC0;
extern R_330D40 D_003D1ACC;
extern R_330D40 D_003D1AD8;
extern R_330D40 D_003D1AE4;
extern R_330D40 D_003D1AF0;
extern R_330D40 D_003D1AFC;
extern s32 D_01DDE7C8;
extern s32 D_01DDE7D0;
extern s32 D_01DDE808;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404648[];
extern s8 D_009CB270;
extern s8 D_009CB271;
extern s8 D_009CB272;
extern s8 D_009CB273;
extern s8 D_009CB274;
extern s8 D_009CB275;
extern s8 D_009CB276;
extern s8 D_009CB277;
extern s8 D_009CB278;
extern s8 D_009CB279;
extern s8 D_009CB27A;
extern u8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 D_01DDE820;

extern K_331CA0 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern s32 func_001A3420(s32, s32, s32);
extern s8 func_00336520(s8, s32);
extern s8 func_003367C0(s8, s32);
extern void func_0014E3F0(s32, s32);
extern void func_00302AE0(R_330D40 *, s32, s32);
extern void func_00302BA0(R_330D40 *, s32, s32, s32);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032FCD0(void);
extern void func_0032FF70(void (*)(void), s8, s8, s16, s32, s32);
extern void func_00330010(void (*)(void), s8, s8, s16, s32, s32);
extern void func_00330220(void *);
extern void func_00331760(void);
extern void func_00331AE0(K_3303D0 *);
extern void func_00331CA0(void);
extern void func_003321E0(void);
extern void func_00332800(void);
extern void func_00336C10(void);
extern void task_set(void (*)(void));

/* 0x331AE0 */
void func_00331AE0(K_3303D0 *t) {
    W_3303D0 *w;
    R_330D40 *r;
    s32 x, y, n;
    func_00330220(t);
    w = t->w;
    x = w->x;
    y = w->y;
    n = 0xC0;
    if (w->id == 7) {
        n = 0x40;
    }
    if (main_menu_row == w->id) {
        func_00302AE0(&D_003D1AE4, x, y);
        r = (R_330D40 *)(s32)&D_003D1AF0;
        func_00302EA0(x + 0x20, y - 16, -0x57CD, n, 0x20, r->x, r->y, r->w, r->h, 0xFF, 0, 1);
        func_00302AE0(&D_003D1AFC, x + 0x20 + n, y);
        func_00302AE0(&D_003D1A60[w->id], x, y);
    } else {
        func_00302BA0(&D_003D1AC0, x, y, 0xA0);
        r = (R_330D40 *)(s32)&D_003D1ACC;
        func_00302EA0(x + 0x20, y - 16, -0x57CD, n, 0x20, r->x, r->y, r->w, r->h, 0xA0, 0, 1);
        func_00302BA0(&D_003D1AD8, x + 0x20 + n, y, 0xA0);
        func_00302AE0(&D_003D1A60[w->id], x, y);
    }
}

/* 0x331CA0 */
void func_00331CA0(void) {
    s16 e;
    switch (D_01DDE818) {
    case 0:
        func_0032FCD0();
        D_01DDE808 = main_menu_row;
        D_01DDE818++;
        break;
    case 1:
        if ((D_01DDE7D0 & 1) == 0 && D_01DDE7C8 < 11) {
            switch (D_01DDE7C8) {
            case 0:
                func_0032FF70(func_003321E0, 1, 0, 0x280, 0x30, 0x160);
                D_01DDE7C8++;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                func_0032FF70(func_003321E0, 0, D_01DDE7C8, -0x200, (D_01DDE7C8 - 1) * 32 + 0x50, 0x160);
                D_01DDE7C8++;
                break;
            case 7:
                func_0032FF70(func_003321E0, 0, D_01DDE7C8, -0x200, 0x120, 0x160);
                D_01DDE7C8++;
                break;
            case 8:
                func_0032FF70(func_003321E0, 0, D_01DDE7C8, -0x200, 0x150, 0x160);
                D_01DDE7C8++;
                break;
            case 9:
                func_00330010(func_003321E0, 0, D_01DDE7C8, -0x200, 0x190, 0xC0);
                D_01DDE7C8++;
                break;
            case 10:
                func_0032FF70(func_003321E0, 1, 10, 0x280, 0x190, 0x1E0);
                D_01DDE7C8++;
                break;
            }
        }
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            D_01DDE818++;
            func_00155B50(func_00332800, D_00404648, 0, 0, 0);
        }
        D_01DDE7D0++;
        break;
    case 2:
        e = func_001A3420(2, 0, 0);
        D_01DDE808 = func_00336520(D_01DDE808, 12);
        switch (D_01DDE808) {
        case 0:
            D_009CB270 = func_003367C0(D_009CB270, 2);
            break;
        case 1:
            D_009CB271 = func_003367C0(D_009CB271, 8);
            break;
        case 2:
            D_009CB272 = func_003367C0(D_009CB272, 6);
            break;
        case 3:
            D_009CB274 = func_003367C0(D_009CB274, 3);
            break;
        case 4:
            D_009CB273 = func_003367C0(D_009CB273, 2);
            break;
        case 5:
            D_009CB275 = func_003367C0(D_009CB275, 8);
            break;
        case 6:
            D_009CB276 = func_003367C0(D_009CB276, 8);
            break;
        case 7:
            D_009CB277 = func_003367C0(D_009CB277, 2);
            break;
        case 8:
            D_009CB278 = func_003367C0(D_009CB278, 2);
            break;
        case 9:
            D_009CB279 = func_003367C0(D_009CB279, 2);
            break;
        case 10:
            D_009CB27A = func_003367C0(D_009CB27A, 2);
            break;
        }
        if (e & 1) {
            func_00336C10();
            main_menu_column = 0;
            func_0014E3F0(0x126, 0);
        } else if (((e & 0x2000) && D_01DDE808 == 11) || (e & 0x4000)) {
            if (e & 0x2000) {
                func_0014E3F0(0x126, 0);
            } else {
                func_0014E3F0(0x13E, 0);
            }
            D_01DDE818++;
            D_01DDE810 = 0;
        }
        break;
    case 3:
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            D_01DDE818++;
        }
        break;
    case 4:
        task_set(func_00331760);
        D_01DDE820 = 1;
        D_01DDE818 = 0;
        main_menu_row = 0;
        main_menu_column = 0;
        break;
    }
}
