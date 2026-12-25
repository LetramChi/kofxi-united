/* 0x334000-0x334FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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
    s32 v1C;
} W_331CA0;
typedef struct {
    s8 a[16];
    W_331CA0 *w;
} K_331CA0;
typedef struct {
    s8 q[0x8B0];
    u8 z;
} G_3347C0;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
} R_302AE0;

extern G_3347C0 *D_01C09BF8;
extern R_302AE0 D_003D1CC0;
extern R_302AE0 D_003D1CCC;
extern R_302AE0 D_003D1CD8;
extern R_302AE0 D_003D1E04;
extern R_302AE0 D_003D1E10;
extern R_302AE0 D_003D1E1C;
extern R_330D40 D_003D1B10[];
extern R_330D40 D_003D1B88;
extern R_330D40 D_003D20D0[];
extern R_330D40 D_003D21C0;
extern R_330D40 D_003D21CC;
extern R_330D40 D_003D21D8;
extern s32 D_01DDE7C8;
extern s32 D_01DDE7D0;
extern s32 D_01DDE808;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_009CB283;
extern s8 D_009CB284;
extern u8 D_003D1E48[];
extern u8 D_003D1E80[];
extern u8 D_003D2218[];
extern u8 D_003D2220[];
extern u8 D_003D2228[];
extern u8 D_003D2288[];
extern u8 D_009CB280;
extern u8 D_009CB281;
extern u8 D_009CB282;
extern u8 D_009CB285;
extern u8 D_009CB286;
extern u8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 D_01DDE820;

extern s32 func_00336AF0(s32, s32);
extern s8 func_00336520(s8, s32);
extern void func_00155CA0(void *);
extern void func_00203940(s32, s32, s32);
extern void func_002076C0(void);
extern void func_00302AE0(R_330D40 *, s32, s32);
extern void func_00302C50(R_302AE0 *, s32, s32, s32);
extern void func_00302CB0(R_330D40 *, s32, s32, s32, s32);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032FCD0(void);
extern void func_0032FF70(void (*)(void), s8, s8, s16, s32, s32);
extern void func_00330010(void (*)(void), s8, s8, s16, s16, s32);
extern void func_00330220(void *);
extern void func_00331760(void);
extern void func_003347C0(K_331CA0 *);
extern void func_00334C10(s32, s32, s32);
extern void func_00334E00(void *);
extern void func_00334F60(void);
extern void func_00335250(void);
extern void func_00335420(void);
extern void task_set(void (*)(void));

/* 0x3347C0 */
void func_003347C0(K_331CA0 *t) {
    R_330D40 *b;
    R_330D40 *r;
    s32 x, y;
    b = (R_330D40 *)(s32)D_003D20D0;
    func_00330220(t);
    x = t->w->x;
    y = t->w->y;
    switch (t->w->id) {
    case 0:
        func_00302AE0(&b[0], x, y);
        break;
    case 1:
        r = (R_330D40 *)(s32)&D_003D21D8;
        func_00302EA0(x, y - 16, -0x57CD, 0x100, 0x120, r->x, r->y, r->w, r->h, 0xFF, 0, 3);
        if (D_01DDE818 == 2) {
            func_00203940(0x1D0, 0x17C, 1);
            D_01C09BF8->z = 0;
            func_002076C0();
        }
        break;
    case 2:
        func_00302AE0(&b[1], x - 0x60, y);
        func_00302AE0(&b[14], x, y);
        func_00302AE0(&b[7], x + 0x20, y);
        func_00302AE0(&b[D_003D2218[D_009CB280]], x + 0x60, y);
        break;
    case 3:
        func_00302AE0(&b[2], x - 0xA0, y);
        func_00302AE0(&b[3], x - 0x20, y);
        func_00302AE0(&b[14], x, y);
        func_00334C10(D_009CB283, x + 0x20, y);
        break;
    case 4:
        func_00302AE0(&b[2], x - 0xA0, y);
        func_00302AE0(&b[4], x - 0x20, y);
        func_00302AE0(&b[14], x, y);
        func_00334C10(D_009CB284, x + 0x20, y);
        break;
    case 5:
        func_00302AE0(&b[5], x - 0x60, y);
        func_00302AE0(&b[14], x, y);
        func_00302AE0(&b[D_003D2220[D_009CB282]], x + 0x20, y);
        break;
    case 6:
        func_00302AE0(&b[6], x - 0xA0, y);
        func_00302AE0(&b[14], x, y);
        func_00302AE0(&b[7], x + 0x20, y);
        func_00302AE0(&D_003D1B10[D_003D1E48[D_009CB281]], x + 0x60, y);
        break;
    case 7:
        func_00302AE0(&b[23], x - 0xA0, y);
        func_00302AE0(&b[14], x, y);
        func_00302AE0(&D_003D1B10[D_003D1E80[D_009CB285]], x + 0x20, y);
        break;
    case 8:
        func_00302AE0(&b[24], x - 0xA0, y);
        func_00302AE0(&b[14], x, y);
        func_00302AE0(&D_003D20D0[D_003D2228[D_009CB286]], x + 0x20, y);
        break;
    case 10:
        func_00302AE0(&b[15], x, y);
        func_00302CB0(&b[19], x, y, -0x57D8, 0xA0);
        r = (R_330D40 *)(s32)&D_003D21C0;
        func_00302EA0(x + 0x20, y - 16, -0x57D8, 0x40, 0x20, r->x, r->y, r->w, r->h, 0xA0, 0, 3);
        func_00302CB0(&D_003D21CC, x + 0x60, y, -0x57D8, 0xA0);
        break;
    case 9:
        func_00302AE0(&D_003D1B88, x, y);
        break;
    }
}

/* 0x334E00 */
void func_00334E00(void *t) {
    R_302AE0 *r;
    s32 y = D_01DDE808 * 32 + 0xA0;
    if (D_01DDE808 == 7) {
        func_00302C50(&D_003D1CC0, 0x1E0, 0x190, -0x57D7);
        r = (R_302AE0 *)(s32)&D_003D1CCC;
        func_00302EA0(0x200, 0x190 - 16, -0x57D7, 0x40, 0x20, r->x, r->y, r->w, r->h, 255, 0, 1);
        func_00302C50(&D_003D1CD8, 0x240, 0x190, -0x57D7);
    } else {
        func_00302C50(&D_003D1E04, 0x30, y, -0x57D7);
        r = (R_302AE0 *)(s32)&D_003D1E10;
        func_00302EA0(0x50, y - 16, -0x57D7, 0xE8, 0x20, r->x, r->y, r->w, r->h, 255, 0, 3);
        func_00302C50(&D_003D1E1C, 0x138, y, -0x57D7);
    }
    if (D_01DDE818 >= 3) {
        func_00155CA0(t);
    }
}

/* 0x334F60 */
void func_00334F60(void) {
    s32 k;
    switch (D_01DDE818) {
    case 0:
        func_0032FCD0();
        D_01DDE808 = main_menu_row;
        D_01DDE818++;
        break;
    case 1:
        if ((D_01DDE7D0 & 3) == 0 && D_01DDE7C8 < 7) {
            switch (D_01DDE7C8) {
            case 0:
                D_01DDE7C8++;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                func_0032FF70(func_00335250, 0, D_01DDE7C8, -0x120, D_01DDE7C8 * 32 + 0xC0, 0x20);
                D_01DDE7C8++;
                break;
            case 6:
                func_00330010(func_00335250, 1, 6, 0x280, 0x190, 0x1E0);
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
        D_01DDE808 = func_00336520(D_01DDE808, 6);
        if (func_00336AF0(0x2000, 3)) {
            D_01DDE818 = 3;
            if (D_01DDE808 == 5) {
                D_01DDE818 = 4;
            }
            D_01DDE810 = 0;
        } else if (func_00336AF0(0x4000, 3)) {
            D_01DDE818 = 4;
            D_01DDE810 = 0;
        }
        break;
    case 3:
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            task_set(func_00335420);
            D_01DDE820 = D_003D2288[D_01DDE808];
            D_01DDE818 = 0;
            main_menu_row = 0;
        }
        break;
    case 4:
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            task_set(func_00331760);
            D_01DDE820 = 1;
            main_menu_row = 5;
            main_menu_column = 0;
            D_01DDE818 = 0;
        }
        break;
    }
}
