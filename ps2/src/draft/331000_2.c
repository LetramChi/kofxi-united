/* 0x331000-0x331FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_009E9718;
extern s32 D_01DDE808;
extern s32 jtbl_01D11D40;
extern s32 main_menu_column;
extern s8 D_009E8AE9;
extern s8 D_009E8AEA;
extern s8 D_009E9748;
extern s8 D_01DDE820;
extern s8 D_01DFBF18;
extern u32 main_menu_row;
extern u8 D_009BDAE0;
extern u8 D_009CB240;
extern u8 D_009CB241;
extern u8 D_009CB242;
extern u8 D_009CB243;
extern u8 D_009CB244;
extern u8 D_009CB245;
extern u8 D_009CB246;
extern u8 D_009CB247;
extern u8 D_009CB248;
extern u8 D_009CB249;
extern u8 D_009CB24A;
extern u8 D_009E8AE0;
extern u8 D_009E8AE1;
extern u8 D_009E8AE2;
extern u8 D_009E8AE3;
extern u8 D_009E8AE4;
extern u8 D_009E8AE5;
extern u8 D_009E8AE6;
extern u8 D_009E8AE7;
extern u8 D_009E8AE8;
extern u8 D_009E95C8;
extern u8 D_009E9740;
extern u8 D_01DDE818;

extern void func_00130B80(void);
extern void func_00153870(void);
extern void func_00154800(void);
extern void func_00155780(s8);
extern void func_002FD0B0(void);
extern void func_002FD260(void);
extern void func_00301890(void);
extern void func_00301AE0(s32, s8);
extern void func_00331460(u8);
extern void func_00331760(void);
extern void func_0033DDA0(void);
extern void func_0033E400(void);
extern void func_003441D0(void);
extern void func_00352240(void);
extern void func_00353470(void);
extern void task_set(void (*)(void));

/* 0x331460 */
void func_00331460(u8 n) {
    switch (D_01DDE808) {
    case 0:

    case 2:

    case 4:

    case 6:
        func_00301890();
        func_00154800();
        func_00155780(n);
        D_009BDAE0 |= 2;
        D_009E9718 = 0;
        func_00153870();
        func_002FD260();
        func_00301AE0(0, 9);
        task_set(func_00130B80);
        break;

    case 1:

    case 3:

    case 5:

    case 8:
        func_00301890();
        func_00155780(0);
        func_00155780(1);
        D_009BDAE0 |= 2;
        D_009E9748 = n;
        D_009E8AE0 = D_009CB240;
        D_009E8AE1 = D_009CB241;
        D_009E8AE2 = D_009CB242;
        D_009E8AE3 = D_009CB243;
        D_009E8AE4 = D_009CB244;
        D_009E8AE5 = D_009CB245;
        D_009E8AE6 = D_009CB246;
        D_009E8AE7 = D_009CB247;
        D_009E8AE8 = D_009CB248;
        D_009E8AE9 = D_009CB249;
        D_009E8AEA = D_009CB24A;
        jtbl_01D11D40 = 0;
        D_009E9740 = 0;
        D_009E95C8 = 0;
        func_00153870();
        func_002FD260();
        task_set(func_00130B80);
        if (D_01DDE808 == 8) {
            func_0033DDA0();
            func_00301AE0(0, 3);
        } else {
            func_00301AE0(0, 9);
        }
        break;

    case 7:
        D_01DDE818 = 0;
        main_menu_row = 0;
        main_menu_column = 0;
        D_01DDE820 = 0x13;
        func_00353470();
        D_01DFBF18 = 0;
        func_002FD260();
        func_00301AE0(0, 9);
        task_set(func_00352240);
        break;

    case 11:
        D_01DDE818 = 0;
        main_menu_row = 0;
        main_menu_column = 0;
        D_01DDE820 = 1;
        func_002FD0B0();
        task_set(func_00331760);
        break;

    case 10:
        D_01DDE818 = 0;
        main_menu_row = 0;
        main_menu_column = 0;
        D_01DDE820 = 14;
        task_set(func_0033E400);
        break;

    case 12:
        func_00301890();
        D_009BDAE0 |= 2;
        func_00153870();
        func_002FD260();
        task_set(func_003441D0);
        break;
    }
}
