/* 0x333000-0x333FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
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
    s8 p[0x1C];
    s32 k;
} W_333180;
typedef struct {
    s8 p[16];
    W_333180 *w;
} K_333180;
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

extern R_302AE0 D_003D204C;
extern R_302AE0 D_003D2058;
extern R_302AE0 D_003D2064;
extern R_302AE0 D_003D20A0;
extern R_302AE0 D_003D20AC;
extern R_302AE0 D_003D20B8;
extern s32 D_01DDE7C8;
extern s32 D_01DDE7D0;
extern s32 D_01DDE7F0[];
extern s32 D_01DDE808;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404648[];
extern s8 D_009CB268;
extern s8 D_009CB269;
extern s8 D_009CB26A;
extern u8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 D_01DDE820;

extern K_331CA0 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern s32 func_001A3420(s32, s32, s32);
extern s32 func_003369A0(s32, s32);
extern s8 func_00336520(s8, s32);
extern s8 func_003367C0(s8, s32);
extern void func_0014CAF0(s32);
extern void func_0014CC60(void);
extern void func_0014E3F0(s32, s32);
extern void func_00155CA0(K_333180 *);
extern void func_00302C50(R_302AE0 *, s32, s32, s32);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032FCD0(void);
extern void func_0032FF70(void (*)(void), s8, s8, s16, s32, s32);
extern void func_00330010(void (*)(void), s8, s8, s16, s32, s32);
extern void func_00331760(void);
extern void func_00333180(K_333180 *);
extern void func_00333930(void);
extern void func_00333D60(void);
extern void func_00334170(void);
extern void func_00336880(void);
extern void func_00336D00(void);
extern void task_set(void (*)(void));

/* 0x333180 */
void func_00333180(K_333180 *t) {
    R_302AE0 *r;
    s32 x = t->w->k ? 0x154 : 0x54;
    s32 y = D_01DDE7F0[t->w->k] * 32 + 0x6F;
    if (D_01DDE7F0[t->w->k] == 9) {
        func_00302C50(&D_003D204C, 0x1E0, 0x190, -0x57D7);
        r = (R_302AE0 *)(s32)&D_003D2058;
        func_00302EA0(0x200, 0x190 - 16, -0x57D7, 0x40, 0x20, r->x, r->y, r->w, r->h, 255, 0, 1);
        func_00302C50(&D_003D2064, 0x240, 0x190, -0x57D7);
    } else {
        func_00302C50(&D_003D20A0, x, y, -0x57D7);
        r = (R_302AE0 *)(s32)&D_003D20AC;
        func_00302EA0(x + 0x20, y - 16, -0x57D7, 0xB0, 0x20, r->x, r->y, r->w, r->h, 255, 0, 1);
        func_00302C50(&D_003D20B8, x + 0xD0, y, -0x57D7);
    }
    if (D_01DDE818 >= 3) {
        func_00155CA0(t);
    }
}

/* 0x333930 */
void func_00333930(void) {
    s16 e;
    switch (D_01DDE818) {
    case 0:
        func_0032FCD0();
        D_01DDE808 = main_menu_row;
        D_01DDE818++;
        break;
    case 1:
        if ((D_01DDE7D0 & 3) == 0 && D_01DDE7C8 < 8) {
            switch (D_01DDE7C8) {
            case 0:
                func_0032FF70(func_00333D60, 1, 0, 0x280, 0x40, 0x160);
                D_01DDE7C8++;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                func_0032FF70(func_00333D60, 0, D_01DDE7C8, -0x200, (D_01DDE7C8 - 1) * 32 + 0x90, 0x12C);
                D_01DDE7C8++;
                break;
            case 6:
                func_00330010(func_00333D60, 0, 6, -0x200, 0x190, 0xC0);
                D_01DDE7C8++;
                break;
            case 7:
                func_0032FF70(func_00333D60, 1, 7, 0x280, 0x190, 0x1E0);
                D_01DDE7C8++;
                break;
            }
        }
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            D_01DDE818++;
            D_01DDE810 = 0;
            func_00155B50(func_00334170, D_00404648, 0, 0, 0);
        }
        D_01DDE7D0++;
        break;
    case 2:
        e = func_001A3420(2, 0, 0);
        D_01DDE808 = func_00336520(D_01DDE808, 6);
        switch (D_01DDE808) {
        case 0:
            D_009CB268 = func_003367C0(D_009CB268, 2);
            break;
        case 1:
            D_009CB269 = func_003367C0(D_009CB269, 2);
            break;
        case 2:
            D_009CB26A = func_003367C0(D_009CB26A, 8);
            break;
        case 3:
            func_00336880();
            break;
        case 4:
            main_menu_column = func_003367C0(main_menu_column, 0x2F);
            if (func_003369A0(0x2000, 3)) {
                func_0014CAF0(main_menu_column);
            }
            break;
        }
        if (e & 1) {
            func_00336D00();
            main_menu_column = 0;
            func_0014E3F0(0x126, 0);
        } else if (((e & 0x2000) && D_01DDE808 == 5) || (e & 0x4000)) {
            if (e & 0x2000) {
                func_0014E3F0(0x126, 0);
            } else {
                func_0014E3F0(0x13E, 0);
            }
            func_0014CC60();
            D_01DDE818++;
        }
        break;
    case 3:
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            task_set(func_00331760);
            D_01DDE820 = 1;
            main_menu_row = 2;
            main_menu_column = 0;
            D_01DDE818 = 0;
        }
        break;
    }
}
