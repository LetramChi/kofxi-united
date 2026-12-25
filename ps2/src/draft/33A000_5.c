/* 0x33A000-0x33AFFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    s8 chr;
    u8 b[30];
} M_33AE30;
typedef struct {
    s8 p[3];
    s8 last;
    s8 q[0x148];
    M_33AE30 m[7];
    u8 r[0x1C];
} T_33AE30;
typedef struct {
    u8 a;
    s16 b;
    s8 *c;
    s32 d;
} X_33AE30;

extern T_33AE30 teams[];
extern X_33AE30 D_009E8AF0[];
extern s32 D_009BD590;
extern s32 D_01D4D918;
extern s8 D_009CB290[][49][1202];
extern u32 D_009BDA70;
extern u8 D_009BD9D0;
extern u8 D_009CB240;
extern u8 D_009CB242;
extern u8 D_009E95C0;
extern u8 D_009E9730;
extern u8 D_009E9738;
extern u8 D_009E9748;
extern u8 D_01DFBEDB;
extern u8 game_mode;
extern u8 sides_in_play;

extern s8 func_001A3420(s32, s32, s16);
extern void func_003054D0(void);
extern void func_0033AE30(void);
extern void func_0033B1A0(s32);

/* 0x33AE30 */
void func_0033AE30(void) {
    s8 n;
    switch (game_mode) {
    case 13:
        return;
    }
    if (D_009E9738) {
        return;
    }
    if (D_009BD9D0 == 0xFF) {
        return;
    }
    if (D_01D4D918 & 4) {
        if (D_01D4D918 & 0x20180) {
            return;
        }
        if (game_mode != 8) {
            if ((game_mode == 7) && D_01DFBEDB) {
                return;
            }
            for (n = 0; n < 2; n++) {
                if ((sides_in_play & (1 << n)) && func_001A3420(n, 0, 1)) {
                    D_009E95C0 = (n) ? (2) : (1);
                    func_003054D0();
                    break;
                }
            }
            return;
        } else if (game_mode == 8) {
            switch (D_009CB240) {
            case 0:
                if (func_001A3420(D_009E9748, 0, 1)) {
                    func_0033B1A0(D_009E9748);
                }
                break;
            case 1:
                if (func_001A3420(0, 0, 1)) {
                    if (D_009E95C0 == 9) {
                        if (D_009E9730 == 0) {
                            func_0033B1A0(0);
                        }
                    } else {
                        func_0033B1A0(0);
                    }
                }
                if (func_001A3420(1, 0, 1)) {
                    if (D_009E95C0 == 9) {
                        if (D_009E9730 == 1) {
                            func_0033B1A0(1);
                        }
                    } else {
                        func_0033B1A0(1);
                    }
                }
                break;
            case 2:
                break;
            }
            if (D_009E95C0 == 9) {
                return;
            }
            if (D_009CB240) {
                return;
            }
            if (D_009CB242 != 7) {
                return;
            }
            if (D_009E9738) {
                return;
            }
            switch (D_009BD590) {
            case 0:
                break;
            default:
                return;
            }
            if (D_009BDA70 & 0x7F) {
                return;
            }
            n = D_009E9748 ^ 1;
            if (D_009E8AF0[n].a) {
                return;
            }
            D_009E8AF0[n].a = 3;
            D_009E8AF0[n].b = 0;
            D_009E8AF0[n].c = D_009CB290[n][teams[n].m[teams[n].last].chr];
        }
    }
}
