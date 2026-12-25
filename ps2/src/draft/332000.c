/* 0x332000-0x332FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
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
    u16 u;
    u16 v;
    u16 w;
    u16 h;
    s32 k;
} TX_332800;
typedef struct {
    s32 x;
    s32 y;
} XY_332800;
typedef struct {
    u16 k[6];
} K_1A21D0;

extern K_1A21D0 pads[];
extern R_330D40 D_003D1B10[];
extern R_330D40 D_003D1CE4;
extern R_330D40 D_003D1CF0;
extern R_330D40 D_003D1CFC;
extern TX_332800 D_003D1CC0;
extern TX_332800 D_003D1CCC;
extern TX_332800 D_003D1CD8;
extern TX_332800 D_003D1E04;
extern TX_332800 D_003D1E10;
extern TX_332800 D_003D1E1C;
extern XY_332800 D_003D1E90[];
extern s32 D_01DDE7C8;
extern s32 D_01DDE7D0;
extern s32 D_01DDE7F0[];
extern s32 D_01DDE808;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404648[];
extern u8 D_003D1E40[];
extern u8 D_003D1E48[];
extern u8 D_003D1E80[];
extern u8 D_003D1E88[];
extern u8 D_009CB270;
extern u8 D_009CB271;
extern u8 D_009CB272;
extern u8 D_009CB273;
extern u8 D_009CB274;
extern u8 D_009CB275;
extern u8 D_009CB276;
extern u8 D_009CB277;
extern u8 D_009CB278;
extern u8 D_009CB279;
extern u8 D_009CB27A;
extern u8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 D_01DDE820;
extern u8 key_setting_1p[][9];

extern K_331CA0 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern s8 func_003365E0(s8, s32, s8);
extern s8 func_003366D0(s8, s32, s8);
extern void func_0014E3F0(s32, s32);
extern void func_00155CA0(void *);
extern void func_001A2E20(u8);
extern void func_001A30F0(u8, s32);
extern void func_001A3180(void);
extern void func_00302AE0(R_330D40 *, s32, s32);
extern void func_00302C50(TX_332800 *, s32, s32, s32);
extern void func_00302CB0(R_330D40 *, s32, s32, s32, s32);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032FCD0(void);
extern void func_0032FF70(void (*)(void), s8, s8, s16, s32, s32);
extern void func_00330010(void (*)(void), s8, s8, s16, s32, s32);
extern void func_00330220(void *);
extern void func_00331760(void);
extern void func_003321E0(K_331CA0 *);
extern void func_00332800(void *);
extern void func_00332980(void);
extern void func_00332F20(void);
extern void func_00333180(void);
extern void func_00336EA0(void (*)(void), s32, s32, s32, s32, s32);
extern void task_set(void (*)(void));

/* 0x3321E0 */
void func_003321E0(K_331CA0 *t) {
    R_330D40 *b;
    R_330D40 *r;
    s32 x, y;
    s32 y2;
    s32 x3;
    s32 x2;
    b = (R_330D40 *)(s32)D_003D1B10;
    func_00330220(t);
    x = t->w->x;
    y = t->w->y;
    switch (t->w->id) {
    case 0:
        func_00302AE0(&b[0], x, y);
        break;
    case 1:
        func_00302AE0(&b[66], x - 0x88, y);
        func_00302AE0(&b[8], x, y);
        func_00302AE0(&b[D_003D1E88[D_009CB270]], x + 0x20, y);
        break;
    case 2:
        func_00302AE0(&b[1], x - 0x88, y);
        func_00302AE0(&b[8], x, y);
        func_00302AE0(&b[D_003D1E48[D_009CB271]], x + 0x20, y);
        break;
    case 3:
        func_00302AE0(&b[2], x - 0x88, y);
        func_00302AE0(&b[8], x, y);
        switch (D_009CB272) {
        case 0:
            func_00302AE0(&b[32], x + 0x20, y);
            break;
        case 1:
            func_00302AE0(&b[31], x + 0x20, y);
            func_00302AE0(&b[32], x + 0x70, y);
            break;
        case 2:
            func_00302AE0(&b[34], x + 0x20, y);
            break;
        case 3:
            func_00302AE0(&b[31], x + 0x20, y);
            func_00302AE0(&b[33], x + 0x70, y);
            break;
        case 4:
            func_00302AE0(&b[33], x + 0x20, y);
            break;
        case 5:
            func_00302AE0(&b[60], x + 0x20, y);
            break;
        }
        break;
    case 4:
        func_00302AE0(&b[61], x - 0xC0, y);
        func_00302AE0(&b[8], x, y);
        func_00302AE0(&b[D_003D1E48[D_009CB274]], x + 0x20, y);
        break;
    case 5:
        func_00302AE0(&b[67], x - 0x100, y);
        func_00302AE0(&b[8], x, y);
        func_00302AE0(&b[D_003D1E80[D_009CB273]], x + 0x20, y);
        break;
    case 6:
        func_00302AE0(&b[3], x - 0xE0, y);
        x3 = x - 0x20;
        func_00302AE0(&b[6], x3, y);
        func_00302AE0(&b[8], x, y);
        x2 = x + 0x20;
        func_00302AE0(&b[D_003D1E48[D_009CB275]], x2, y);
        y2 = y + 0x18;
        func_00302AE0(&b[7], x3, y2);
        func_00302AE0(&b[8], x, y2);
        func_00302AE0(&b[D_003D1E48[D_009CB276]], x2, y2);
        break;
    case 7:
        func_00302AE0(&b[4], x - 0xE0, y);
        x3 = x - 0x20;
        func_00302AE0(&b[6], x3, y);
        func_00302AE0(&b[8], x, y);
        x2 = x + 0x20;
        func_00302AE0(&b[D_003D1E40[D_009CB277]], x2, y);
        y2 = y + 0x18;
        func_00302AE0(&b[7], x3, y2);
        func_00302AE0(&b[8], x, y2);
        func_00302AE0(&b[D_003D1E40[D_009CB278]], x2, y2);
        break;
    case 8:
        func_00302AE0(&b[5], x - 0xC0, y);
        x3 = x - 0x20;
        func_00302AE0(&b[6], x3, y);
        func_00302AE0(&b[8], x, y);
        x2 = x + 0x20;
        func_00302AE0(&b[D_003D1E40[D_009CB279]], x2, y);
        y2 = y + 0x18;
        func_00302AE0(&b[7], x3, y2);
        func_00302AE0(&b[8], x, y2);
        func_00302AE0(&b[D_003D1E40[D_009CB27A]], x2, y2);
        break;
    case 10:
        func_00302AE0(&b[9], x, y);
        func_00302CB0(&D_003D1CE4, x, y, -0x57D8, 0xA0);
        r = (R_330D40 *)(s32)&D_003D1CF0;
        func_00302EA0(x + 0x20, y - 16, -0x57D8, 0x40, 0x20, r->x, r->y, r->w, r->h, 0xA0, 0, 1);
        func_00302CB0(&D_003D1CFC, x + 0x60, y, -0x57D8, 0xA0);
        break;
    case 9:
        func_00302AE0(&b[10], x, y);
        break;
    }
}

/* 0x332800 */
void func_00332800(void *t) {
    s32 x = (*(D_003D1E90 + D_01DDE808)).x;
    s32 y = (*(D_01DDE808 + D_003D1E90)).y;
    if (D_01DDE808 == 11) {
        func_00302C50(&D_003D1CC0, x, y, -0x57D7);
        {
            TX_332800 *q = (TX_332800 *)(&D_003D1CCC);
            func_00302EA0(x + 0x20, y - 0x10, -0x57D7, 0x40, 0x20, q->u, q->v, q->w, q->h, 0xFF, 0, 1);
        }
        func_00302C50(&D_003D1CD8, x + 0x60, y, -0x57D7);
    } else {
        func_00302C50(&D_003D1E04, x, y, -0x57D7);
        {
            TX_332800 *q = (TX_332800 *)(&D_003D1E10);
            func_00302EA0(x + 0x20, y - 0x10, -0x57D7, 0x1C0, 0x20, q->u, q->v, q->w, q->h, 0xFF, 0, 3);
        }
        func_00302C50(&D_003D1E1C, x + 0x1E0, y, -0x57D7);
    }
    if (D_01DDE818 >= 3) {
        func_00155CA0(t);
    }
}

/* 0x332980 */
void func_00332980(void) {
    u16 i;
    u16 e;
    switch (D_01DDE818) {
    case 0:
        func_0032FCD0();
        D_01DDE7F0[1] = 0;
        D_01DDE7F0[0] = 0;
        D_01DDE818++;
        break;
    case 1:
        if ((D_01DDE7D0 & 1) == 0 && D_01DDE7C8 < 13) {
            for (i = 0; i < 2; i++) {
                switch (D_01DDE7C8) {
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                    func_00155B50(func_00332F20, D_00404648, 0, 0x34, 0);
                    if (i == 0) {
                        func_00336EA0(func_00332F20, i, D_01DDE7C8, -0xC0, (D_01DDE7C8 - 1) * 32 + 0x50, 0x60);
                    } else {
                        func_00336EA0(func_00332F20, i, D_01DDE7C8, 0x280, (D_01DDE7C8 - 1) * 32 + 0x50, 0x160);
                        D_01DDE7C8++;
                    }
                    break;
                case 0:
                    break;
                }
            }
            switch (D_01DDE7C8) {
            case 0:
                func_0032FF70(func_00332F20, 1, 0, 0x280, 0x30, 0x160);
                D_01DDE7C8++;
                break;
            case 11:
                func_00330010(func_00332F20, 0, 11, -0x200, 0x190, 0xC0);
                D_01DDE7C8++;
                break;
            case 12:
                func_0032FF70(func_00332F20, 1, 12, 0x280, 0x190, 0x1E0);
                D_01DDE7C8++;
                break;
            }
        }
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            D_01DDE818++;
            D_01DDE810 = 0;
            for (i = 0; i < 2; i++) {
                K_331CA0 *k = func_00155B50(func_00333180, D_00404648, 0, 0x34, 0);
                k->w->v1C = i;
            }
        }
        D_01DDE7D0++;
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            e = pads[i].k[1];
            D_01DDE7F0[i] = func_003365E0(D_01DDE7F0[i], 10, i + 1);
            if (e & 1) {
                func_0014E3F0(0x126, 0);
                func_001A2E20(i);
            } else if (D_01DDE7F0[i] < 8) {
                key_setting_1p[i][D_01DDE7F0[i]] = func_003366D0(key_setting_1p[i][D_01DDE7F0[i]], 13, i + 1);
            } else if (D_01DDE7F0[i] == 8) {
                if (e & 0xA0) {
                    key_setting_1p[i][8] = func_003366D0(key_setting_1p[i][8], 2, i + 1);
                    if (key_setting_1p[i][8]) {
                        func_001A30F0(i, 20);
                    }
                } else if (e & 0x2000) {
                    func_0014E3F0(0x125, 0);
                    key_setting_1p[i][8] ^= 1;
                    if (key_setting_1p[i][8]) {
                        func_001A30F0(i, 20);
                    }
                }
            }
            if (((e & 0x2000) && D_01DDE7F0[i] == 9) || (e & 0x4000)) {
                func_001A3180();
                if (e & 0x2000) {
                    func_0014E3F0(0x126, 0);
                } else {
                    func_0014E3F0(0x13E, 0);
                }
                D_01DDE818 = 3;
            }
        }
        break;
    case 3:
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            task_set(func_00331760);
            D_01DDE820 = 1;
            main_menu_row = 1;
            main_menu_column = 0;
            D_01DDE818 = 0;
        }
        break;
    }
}
