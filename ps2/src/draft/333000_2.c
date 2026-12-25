/* 0x333000-0x333FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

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
    u16 k[6];
} K_1A21D0;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
    s8 p[3];
} R_330D40;

extern K_1A21D0 pads[];
extern R_330D40 D_003D1B10[];
extern R_330D40 D_003D1CE4;
extern R_330D40 D_003D1CF0;
extern R_330D40 D_003D1CFC;
extern s32 D_01DDE7C8;
extern s32 D_01DDE7D0;
extern s32 D_01DDE7F0[];
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404650[];
extern u8 D_0035E068;
extern u8 D_003D1E58[];
extern u8 D_003D1E68[];
extern u8 D_009CB268;
extern u8 D_009CB269;
extern u8 D_009CB26A;
extern u8 D_009CB26B;
extern u8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 game_mode;
extern u8 key_setting_1p[][9];

extern K_331CA0 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern s32 func_00336A10(s32, s8);
extern s8 func_003365E0(s8, s32, s8);
extern s8 func_003366D0(s8, s32, s8);
extern void func_0014E3F0(s32, s32);
extern void func_001A2E20(u8);
extern void func_001A30F0(u8, s32);
extern void func_001A3180(void);
extern void func_00301AE0(s32, s32);
extern void func_00302AE0(R_330D40 *, s32, s32);
extern void func_00302CB0(R_330D40 *, s32, s32, s32, s32);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003059E0(void (*)(void));
extern void func_00306C90(void);
extern void func_00330220(void *);
extern void func_003302F0(void);
extern void func_00332F20(void);
extern void func_00333180(void);
extern void func_00333300(void);
extern void func_00333D60(K_331CA0 *);
extern void func_00336EA0(void (*)(void), s32, s32, s32, s32, s32);
extern void func_00336F40(void (*)(void), s32, s32, s32, s32, s32);
extern void func_00337E70(void);
extern void func_00339930(void);

/* 0x333300 */
void func_00333300(void) {
    u16 i;
    u16 e;
    switch (D_01DDE818) {
    case 0:
        if (game_mode != 8) {
            func_00301AE0(0, 5);
        } else {
            func_00301AE0(0, 4);
        }
        D_01DDE7F0[1] = 0;
        D_01DDE7F0[0] = 0;
        func_003302F0();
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
                func_00336EA0(func_00332F20, 1, 0, 0x280, 0x30, 0x160);
                D_01DDE7C8++;
                break;
            case 11:
                func_00336F40(func_00332F20, 0, 11, -0x200, 0x190, 0xC0);
                D_01DDE7C8++;
                break;
            case 12:
                func_00336EA0(func_00332F20, 1, 12, 0x280, 0x190, 0x1E0);
                D_01DDE7C8++;
                break;
            }
        }
        if (D_01DDE7D0 > 0x32) {
            D_01DDE818++;
            D_01DDE810 = 0;
            for (i = 0; i < 2; i++) {
                K_331CA0 *k = func_00155B50(func_00333180, D_00404650, 0, 0x34, 0);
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
            if ((func_00336A10(0x2000, i + 1) && D_01DDE7F0[i] == 9) || func_00336A10(0x4000, i + 1)) {
                if (func_00336A10(0x2000, i + 1) && D_01DDE7F0[i] == 9) {
                    func_0014E3F0(0x126, 0);
                } else {
                    func_0014E3F0(0x13E, 0);
                }
                func_001A3180();
                func_003302F0();
                D_01DDE818 = 9;
            }
        }
        break;
    case 9:
        if (D_01DDE7D0++ > 0x1E) {
            func_003302F0();
            main_menu_row = 2;
            main_menu_column = 0;
            D_01DDE818 = 1;
            if (game_mode == 8) {
                func_00339930();
                func_003059E0(func_00337E70);
                func_00301AE0(0, 3);
                func_003302F0();
                D_01DDE810 |= 1;
                D_01DDE818 = 1;
            } else {
                func_003059E0(func_00306C90);
                D_01DDE810 |= 1;
            }
        }
        break;
    }
}

/* 0x333D60 */
void func_00333D60(K_331CA0 *t) {
    R_330D40 *b;
    R_330D40 *r;
    s32 x, y;
    b = (R_330D40 *)(s32)D_003D1B10;
    func_00330220(t);
    x = t->w->x;
    y = t->w->y;
    switch (t->w->id) {
    case 0:
        func_00302AE0(&b[42], x, y);
        break;
    case 1:
        func_00302AE0(&b[43], x - 0x80, y);
        func_00302AE0(&b[8], x, y);
        if (D_009CB268) {
            func_00302AE0(&b[47], x + 0x20, y);
        } else {
            func_00302AE0(&b[48], x + 0x20, y);
        }
        break;
    case 2:
        func_00302AE0(&b[49], x - 0x40, y);
        func_00302AE0(&b[8], x, y);
        if (D_009CB269) {
            func_00302AE0(&b[50], x + 0x20, y);
        } else {
            func_00302AE0(&b[51], x + 0x20, y);
        }
        break;
    case 3:
        func_00302AE0(&b[44], x - 0xA0, y);
        func_00302AE0(&b[8], x, y);
        func_00302AE0(&b[D_003D1E58[D_009CB26A]], x + 0x20, y);
        break;
    case 4:
        func_00302AE0(&b[45], x - 0x80, y);
        func_00302AE0(&b[8], x, y);
        func_00302AE0(&b[D_003D1E58[D_009CB26B]], x + 0x20, y);
        break;
    case 5:
        func_00302AE0(&b[46], x - 0xA0, y);
        func_00302AE0(&b[8], x, y);
        if (main_menu_column != D_0035E068) {
            func_00302AE0(&b[D_003D1E58[(main_menu_column + 1) / 10]], x + 0x20, y);
            func_00302AE0(&b[D_003D1E58[(main_menu_column + 1) % 10]], x + 0x34, y);
        } else {
            func_00302AE0(&b[D_003D1E68[(main_menu_column + 1) / 10]], x + 0x20, y);
            func_00302AE0(&b[D_003D1E68[(main_menu_column + 1) % 10]], x + 0x34, y);
        }
        break;
    case 7:
        func_00302AE0(&b[9], x, y);
        func_00302CB0(&D_003D1CE4, x, y, -0x57D8, 0xA0);
        r = (R_330D40 *)(s32)&D_003D1CF0;
        func_00302EA0(x + 0x20, y - 16, -0x57D8, 0x40, 0x20, r->x, r->y, r->w, r->h, 0xA0, 0, 1);
        func_00302CB0(&D_003D1CFC, x + 0x60, y, -0x57D8, 0xA0);
        break;
    case 6:
        func_00302AE0(&b[10], x, y);
        break;
    }
}
