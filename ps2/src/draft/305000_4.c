/* 0x305000-0x305FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    s8 t[40];
} L_305A00;

extern L_305A00 D_004032A0[];
extern L_305A00 D_00403350[];
extern L_305A00 D_00403540[];
extern s32 D_009BDA40;
extern s32 D_01DDE808;
extern s32 D_01DDE8E0;
extern s32 D_01DDE8E8;
extern s32 D_01DDE8F0;
extern s8 D_00403598[];
extern u8 D_009BD9F8;
extern u8 D_009E9730;
extern u8 D_01DDE818;

extern s32 func_001A3420(s32, s32, s32);
extern s32 func_00336A10(s32, s8);
extern s8 func_003365E0(s8, s32, s8);
extern void func_00130EE0(void);
extern void func_0014D1F0(void);
extern void func_0014E3F0(s32, s32);
extern void func_00155A10(void);
extern void func_0019FFC0(s32);
extern void func_00305940(void);
extern void func_003059E0(void (*)(void));
extern void func_00305A00(void);
extern void func_00305DF0(void);
extern void func_00306D50(void);
extern void func_00306E50(void);
extern void func_00307110(void);
extern void func_00333300(void);
extern void func_003396F0(s32, s32, s8 *, s32);
extern void func_00339FB0(void);
extern void func_00339FD0(void);
extern void task_set(void (*)(void));

/* 0x305A00 */
void func_00305A00(void) {
    s16 k;
    s16 i;
    if (D_009BDA40 > 0) {
        D_009BDA40 = 300;
    }
    if (func_001A3420(D_009E9730, 0, 8)) {
        func_00305940();
        return;
    }
    for (i = 0; i < 5; i++) {
        D_01DDE8E0 = D_01DDE8F0 != i;
        func_003396F0(D_00403350[i].x, D_00403350[i].y, ((L_305A00 *)(s32)D_00403350)[i].t, D_01DDE8E0);
        if (D_01DDE8F0 == i) {
            func_003396F0(D_00403350[i].x - 18, D_00403350[i].y, D_00403598, 0);
        }
    }

    k = func_001A3420(D_009E9730, 0, 0);
    if (D_01DDE818 == 0) {
        if (func_001A3420(D_009E9730, 1, 0x6000) == 0) {
            D_01DDE8F0 = func_003365E0(D_01DDE8F0, 5, D_009E9730 + 1);
        }
        if (func_00336A10(0x2000, D_009E9730 + 1) && D_01DDE8F0 == 0) {
            func_00305940();
            return;
        }
        if (func_00336A10(0x4000, D_009E9730 + 1)) {
            func_0014E3F0(0x13E, 0);
            func_00305940();
            return;
        }
        if (func_00336A10(0x2000, D_009E9730 + 1)) {
            func_0014E3F0(0x126, 0);
            switch (D_01DDE8F0) {
            case 1:
                func_00305940();
                func_00155A10();
                func_0014D1F0();
                func_0019FFC0(0);
                func_0019FFC0(1);
                D_009BD9F8 = 0;
                task_set(func_00130EE0);
                break;
            case 2:
                func_003059E0(func_00307110);
                break;
            case 3:
                D_01DDE808 = 0;
                D_01DDE818 = 0;
                func_003059E0(func_00333300);
                break;
            case 4:
                D_01DDE818 = 1;
                D_01DDE8E8 = 0;
                break;
            }
        }
    } else {
        if (k & 0xA0) {
            func_0014E3F0(0x125, 0);
            D_01DDE8E8 = !D_01DDE8E8;
        } else if (func_00336A10(0x2000, D_009E9730 + 1)) {
            func_0014E3F0(0x126, 0);
            if (D_01DDE8E8 == 1) {
                func_003059E0(func_00306E50);
            } else {
                D_01DDE818 = 0;
            }
        } else if (func_00336A10(0x4000, D_009E9730 + 1)) {
            func_0014E3F0(0x13E, 0);
            D_01DDE818 = 0;
        }
        func_00339FB0();
    }
}

/* 0x305DF0 */
void func_00305DF0(void) {
    s16 k;
    s16 i;
    if (D_009BDA40 > 0) {
        D_009BDA40 = 300;
    }
    if (func_001A3420(D_009E9730, 0, 8)) {
        func_00305940();
        return;
    }
    for (i = 0; i < 4; i++) {
        D_01DDE8E0 = D_01DDE8F0 != i;
        func_003396F0(((L_305A00 *)(s32)D_004032A0)[i].x, ((L_305A00 *)(s32)D_004032A0)[i].y, D_004032A0[i].t,
                      D_01DDE8E0);
        if (D_01DDE8F0 == i) {
            func_003396F0(D_00403350[i].x - 18, D_00403350[i].y, D_00403598, 0);
        }
    }
    func_003396F0(D_00403540[D_009E9730].x, D_00403540[D_009E9730].y, D_00403540[D_009E9730].t, 2);
    k = func_001A3420(D_009E9730, 0, 0);
    if (D_01DDE818 == 0) {
        if (func_001A3420(D_009E9730, 1, 0x6000) == 0) {
            D_01DDE8F0 = func_003365E0(D_01DDE8F0, 4, D_009E9730 + 1);
        }
        if (func_00336A10(0x2000, D_009E9730 + 1) && D_01DDE8F0 == 0) {
            func_00305940();
            return;
        }
        if (func_00336A10(0x4000, D_009E9730 + 1)) {
            func_0014E3F0(0x13E, 0);
            func_00305940();
            return;
        }
        if (func_00336A10(0x2000, D_009E9730 + 1)) {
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
                D_01DDE818 = 1;
                D_01DDE8E8 = 0;
                break;
            }
        }
    } else {
        if (k & 0xA0) {
            func_0014E3F0(0x125, 0);
            D_01DDE8E8 = !D_01DDE8E8;
        } else if (func_00336A10(0x2000, D_009E9730 + 1)) {
            if (D_01DDE8E8 == 1) {
                func_0014E3F0(0x126, 0);
                func_003059E0(func_00306D50);
            } else {
                func_0014E3F0(0x13E, 0);
                D_01DDE818 = 0;
            }
        } else if (func_00336A10(0x4000, D_009E9730 + 1)) {
            func_0014E3F0(0x13E, 0);
            D_01DDE818 = 0;
        }
        func_00339FD0();
    }
}
