/* 0x306000-0x306FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    s8 t[40];
} L_305A00;

extern L_305A00 D_00403430[];
extern f32 D_01DFBF28;
extern s32 D_009BDA40;
extern s32 D_01DDE808;
extern s32 D_01DDE8E0;
extern s32 D_01DDE8E8;
extern s32 D_01DDE8F0;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00403598[];
extern s8 D_004035A0[];
extern s8 D_01DFBED0;
extern s8 main_menu_modes[][6];
extern u16 D_009E9718;
extern u8 D_009BDA58;
extern u8 D_009BDA59;
extern u8 D_009BDAE0;
extern u8 D_009E9730;
extern u8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 game_mode;

extern s32 func_001A3420(s32, s32, s32);
extern s32 func_002FD280(void);
extern s32 func_00336A10(s32, s8);
extern s8 func_003365E0(s8, s32, s8);
extern void *func_00155B50(void (*)(void), void *, s32, s32, s32);
extern void func_0014D1F0(void);
extern void func_0014E3F0(s32, s32);
extern void func_00155A10(void);
extern void func_00156350(void (*)(void), void (*)(void));
extern void func_001A0430(void);
extern void func_001A0530(s32);
extern void func_001A0910(void);
extern void func_001A0B80(s32);
extern void func_001A1C70(void);
extern void func_001A4B00(void);
extern void func_002FF690(void);
extern void func_00301AE0(s32, s32);
extern void func_00301FD0(void);
extern void func_00305940(void);
extern void func_003059E0(void (*)(void));
extern void func_003061F0(void);
extern void func_00306D50(void);
extern void func_00306EC0(void);
extern void func_00306FE0(void);
extern void func_00307110(void);
extern void func_0032C7D0(void);
extern void func_0032FC40(void);
extern void func_00333300(void);
extern void func_003396F0(s32, s32, s8 *, s32);
extern void func_00339E90(s32, s32, s32);
extern void func_00339FD0(void);
extern void func_0033A5F0(void);
extern void func_003530F0(void);
extern void func_003540B0(void);
extern void func_003542F0(void);
extern void func_00358030(void);
extern void njSetBackColor(s32, s32, s32);
extern void task_set(void (*)(void));

/* 0x3061F0 */
void func_003061F0(void) {
    s16 k;
    s16 i;
    if (D_009BDA40 > 0) {
        D_009BDA40 = 300;
    }
    if (func_001A3420(D_009E9730, 0, 8)) {
        func_00301AE0(0, 9);
        func_00305940();
        return;
    }
    k = func_001A3420(D_009E9730, 0, 0);
    if (D_01DDE818 == 0) {
        if (func_001A3420(D_009E9730, 1, 0x6000) == 0) {
            D_01DDE8F0 = func_003365E0(D_01DDE8F0, 6, D_009E9730 + 1);
        }
        if (func_00336A10(0x2000, D_009E9730 + 1) && D_01DDE8F0 == 0) {
            func_00305940();
        } else if (func_00336A10(0x4000, D_009E9730 + 1)) {
            func_0014E3F0(0x13E, 0);
            func_00305940();
        } else if (func_00336A10(0x2000, D_009E9730 + 1)) {
            func_0014E3F0(0x126, 0);
            switch (D_01DDE8F0) {
            case 1:
                func_003059E0(func_00307110);
                break;
            case 2:
                D_01DDE808 = 0;
                D_01DDE818 = 0;
                func_003059E0(func_00333300);
                break;
            case 3:
                func_00301FD0();
                func_00301AE0(D_01DFBED0, 11);
                func_00155B50(func_003530F0, D_004035A0, 0, 0, 0);
                D_01DDE810 = 0;
                D_01DFBF28 = 0.95f;
                D_01DDE818 = 1;
                return;
            case 4:
            case 5:
                D_01DDE818 = 2;
                D_01DDE8E8 = 0;
                break;
            }
        }
    } else if (D_01DDE818 == 1) {
        if ((D_01DDE810 & 2) && (func_00336A10(0x2000, D_009E9730 + 1) || func_00336A10(0x4000, D_009E9730 + 1))) {
            func_00301FD0();
            func_00301AE0(0, 9);
            D_01DDE818 = 0;
        }
        return;
    } else {
        if (k & 0xA0) {
            func_0014E3F0(0x125, 0);
            D_01DDE8E8 = !D_01DDE8E8;
        } else if (func_00336A10(0x2000, D_009E9730 + 1)) {
            if (D_01DDE8E8 == 1) {
                if (D_01DDE8F0 == 4) {
                    func_0014E3F0(0x126, 0);
                    func_003059E0(func_003542F0);
                } else {
                    func_0014E3F0(0x126, 0);
                    func_003059E0(func_00306EC0);
                }
            } else {
                func_0014E3F0(0x13E, 0);
                D_01DDE818 = 0;
            }
        } else if (func_00336A10(0x4000, D_009E9730 + 1)) {
            func_0014E3F0(0x13E, 0);
            D_01DDE818 = 0;
        }
        func_00339E90(0xF8, 0x110, D_01DDE8E8);
    }
    for (i = 0; i < 6; i++) {
        D_01DDE8E0 = D_01DDE8F0 != i;
        func_003396F0(D_00403430[i].x, D_00403430[i].y, ((L_305A00 *)(s32)D_00403430)[i].t, D_01DDE8E0);
        if (D_01DDE8F0 == i) {
            func_003396F0(D_00403430[i].x - 18, D_00403430[i].y, D_00403598, 0);
        }
    }
}

/* 0x306D50 */
void func_00306D50(void) {
    func_00155A10();
    func_0014D1F0();
    func_001A4B00();
    func_0032C7D0();
    func_001A0910();
    func_001A0430();
    func_0033A5F0();
    D_009BDAE0 |= 2;
    D_009BDA58 = 0;
    D_009BDA59 = 0;
    func_001A4B00();
    func_0032C7D0();
    func_001A0B80(0);
    func_001A0B80(1);
    func_00305940();
    func_00339FD0();
    func_001A0910();
    func_001A0530(0x202);
    func_00306FE0();
    func_001A1C70();
    njSetBackColor(0, 0, 0);
    if (func_002FD280()) {
        func_00156350(func_002FF690, func_0032FC40);
    } else {
        func_0032FC40();
    }
}

/* 0x306EC0 */
void func_00306EC0(void) {
    func_00155A10();
    func_0014D1F0();
    func_001A4B00();
    func_0032C7D0();
    func_001A0910();
    func_001A0430();
    func_0033A5F0();
    D_009BDAE0 |= 2;
    D_009BDA58 = 0;
    D_009BDA59 = 0;
    func_001A4B00();
    func_0032C7D0();
    func_001A0B80(0);
    func_001A0B80(1);
    func_001A0530(0x202);
    func_00306FE0();
    func_001A1C70();
    njSetBackColor(0, 0, 0);
    game_mode = 7;
    if (D_009E9718) {
        task_set(func_00358030);
        return;
    }
    if (func_002FD280()) {
        func_00156350(func_002FF690, func_003540B0);
    } else {
        task_set(func_003540B0);
    }
}

/* 0x306FE0 */
void func_00306FE0(void) {
    s32 i, j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 6; j++) {
            if (game_mode == main_menu_modes[i][j]) {
                main_menu_row = j;
                main_menu_column = i;
                return;
            }
        }
    }
}
