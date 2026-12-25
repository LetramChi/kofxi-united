/* 0x334000-0x334FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
} R_302AE0;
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
typedef struct {
    s32 a;
    s8 q[0x60];
    u8 b;
} G_3342D0;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
    u8 z2[3];
} R_334C10;

extern G_3342D0 *D_01C09BF8;
extern R_302AE0 D_003D1CC0;
extern R_302AE0 D_003D1CCC;
extern R_302AE0 D_003D1CD8;
extern R_302AE0 D_003D1E04;
extern R_302AE0 D_003D1E10;
extern R_302AE0 D_003D1E1C;
extern R_334C10 D_003D1B10[];
extern R_334C10 D_003D2160;
extern R_334C10 D_003D216C;
extern s32 D_01DDE7C8;
extern s32 D_01DDE7D0;
extern s32 D_01DDE808;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404648[];
extern s8 D_009CB280;
extern s8 D_009CB281;
extern s8 D_009CB282;
extern s8 D_009CB283;
extern s8 D_009CB284;
extern s8 D_009CB285;
extern s8 D_009CB286;
extern u8 D_003D1E58[];
extern u8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 D_01DDE820;

extern K_331CA0 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern s32 func_001A3420(s32, s32, s32);
extern s32 func_00336920(s32, s32);
extern s32 rand(void);
extern s8 func_00336520(s8, s32);
extern s8 func_003367C0(s8, s32);
extern void func_0014E3F0(s32, s32);
extern void func_00155CA0(void *);
extern void func_001A4610(s32);
extern void func_001A4950(void);
extern void func_00203EA0(s32);
extern void func_002041A0(void);
extern void func_00205410(void);
extern void func_00302AE0(R_334C10 *, s32, s32);
extern void func_00302C50(R_302AE0 *, s32, s32, s32);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032FCD0(void);
extern void func_0032FF70(void (*)(void), s8, s8, s16, s32, s32);
extern void func_00330010(void (*)(void), s8, s8, s16, s32, s32);
extern void func_00331760(void);
extern void func_00334170(void *);
extern void func_003342D0(void);
extern void func_003347C0(void);
extern void func_00334C10(s8, s32, u32);
extern void func_00334E00(void);
extern void func_00336CA0(void);
extern void task_set(void (*)(void));

static inline void two_334C10(s32 n, s32 x, s32 y) {
    func_00302AE0(&D_003D1B10[D_003D1E58[n / 10]], x + 0x20, y);
    func_00302AE0(&D_003D1B10[D_003D1E58[n % 10]], x + 0x38, y);
}

/* 0x334170 */
void func_00334170(void *t) {
    R_302AE0 *r;
    s32 y = D_01DDE808 * 32 + 0x90;
    if (D_01DDE808 == 5) {
        func_00302C50(&D_003D1CC0, 0x1E0, 0x190, -0x57D7);
        r = (R_302AE0 *)(s32)&D_003D1CCC;
        func_00302EA0(0x200, 0x190 - 16, -0x57D7, 0x40, 0x20, r->x, r->y, r->w, r->h, 255, 0, 1);
        func_00302C50(&D_003D1CD8, 0x240, 0x190, -0x57D7);
    } else {
        func_00302C50(&D_003D1E04, 0x80, y, -0x57D7);
        r = (R_302AE0 *)(s32)&D_003D1E10;
        func_00302EA0(0xA0, y - 16, -0x57D7, 0x140, 0x20, r->x, r->y, r->w, r->h, 255, 0, 3);
        func_00302C50(&D_003D1E1C, 0x1E0, y, -0x57D7);
    }
    if (D_01DDE818 >= 3) {
        func_00155CA0(t);
    }
}

/* 0x3342D0 */
void func_003342D0(void) {
    s16 e;
    switch (D_01DDE818) {
    case 0:
        func_0032FCD0();
        D_01DDE808 = 0;
        D_01DDE818++;
        func_001A4610(1);
        func_001A4950();
        D_01C09BF8->a = rand() % 32;
        D_01C09BF8->b = 0;
        func_002041A0();
        func_00203EA0(D_01C09BF8->a);
        func_00205410();
        break;
    case 1:
        if ((D_01DDE7D0 & 3) == 0 && D_01DDE7C8 < 11) {
            switch (D_01DDE7C8) {
            case 0:
                func_0032FF70(func_003347C0, 1, 0, 0x280, 0x30, 0x168);
                D_01DDE7C8++;
                break;
            case 1:
                func_0032FF70(func_003347C0, 1, 1, 0x280, 0x60, 0x158);
                D_01DDE7C8++;
                break;
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                func_0032FF70(func_003347C0, 0, D_01DDE7C8, -0x160, (D_01DDE7C8 - 2) * 32 + 0xA0, 0xC8);
                D_01DDE7C8++;
                break;
            case 9:
                func_00330010(func_003347C0, 0, 9, -0x160, 0x190, 0xC8);
                D_01DDE7C8++;
                break;
            case 10:
                func_0032FF70(func_003347C0, 1, 10, 0x280, 0x190, 0x1E0);
                D_01DDE7C8++;
                break;
            }
        }
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            D_01DDE818++;
            D_01DDE810 = 0;
            func_00155B50(func_00334E00, D_00404648, 0, 0, 0);
        }
        D_01DDE7D0++;
        break;
    case 2:
        e = func_001A3420(2, 0, 0);
        D_01DDE808 = func_00336520(D_01DDE808, 8);
        switch (D_01DDE808) {
        case 0:
            D_009CB280 = func_003367C0(D_009CB280, 2);
            break;
        case 1:
            main_menu_column = D_009CB283 + 0x18;
            main_menu_column = func_00336920(main_menu_column, 0x30);
            D_009CB283 = main_menu_column - 0x18;
            break;
        case 2:
            main_menu_column = D_009CB284 + 0x18;
            main_menu_column = func_00336920(main_menu_column, 0x30);
            D_009CB284 = main_menu_column - 0x18;
            break;
        case 3:
            D_009CB282 = func_003367C0(D_009CB282, 2);
            break;
        case 4:
            D_009CB281 = func_003367C0(D_009CB281, 6);
            break;
        case 5:
            D_009CB285 = func_003367C0(D_009CB285, 2);
            break;
        case 6:
            D_009CB286 = func_003367C0(D_009CB286, 3);
            break;
        }
        if (e & 1) {
            func_00336CA0();
            func_0014E3F0(0x126, 0);
        }
        if (((e & 0x2000) && D_01DDE808 == 7) || (e & 0x4000)) {
            if (e & 0x2000) {
                func_0014E3F0(0x126, 0);
            } else {
                func_0014E3F0(0x13E, 0);
            }
            D_01DDE818++;
        }
        break;
    case 3:
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            task_set(func_00331760);
            D_01DDE820 = 1;
            main_menu_row = 3;
            main_menu_column = 0;
            D_01DDE818 = 0;
        }
        break;
    }
}

/* 0x334C10 */
void func_00334C10(s8 k, s32 x, u32 y) {
    if (k == 0) {
        two_334C10(0, x, y);
    } else if (k > 0) {
        func_00302AE0(&D_003D2160, x, y);
        two_334C10(k, x, y);
    } else {
        func_00302AE0(&D_003D216C, x, y);
        two_334C10(-k, x, y);
    }
}
