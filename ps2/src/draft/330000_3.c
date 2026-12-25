/* 0x330000-0x330FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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
} W_3303D0;
typedef struct {
    s8 a[16];
    W_3303D0 *w;
} K_3303D0;

extern s32 D_01DDE7C0;
extern s32 D_01DDE7C8;
extern s32 D_01DDE7D0;
extern s32 D_01DDE7E8;
extern s32 D_01DDE808;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404648[];
extern s8 main_menu_modes[][6];
extern u8 D_009E9720;
extern u8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 game_mode;

extern K_3303D0 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern s32 func_001A3210(void);
extern s32 func_003369A0(s32, s32);
extern s8 func_00336520(s8, s32);
extern s8 func_003367C0(s8, s32);
extern void func_0014CB80(s32);
extern void func_0014CC60(void);
extern void func_0014E3F0(s32, s32);
extern void func_00153870(void);
extern void func_001A1C70(void);
extern void func_001A4B00(void);
extern void func_0030D630(void);
extern void func_0030D680(void);
extern void func_0031F300(void);
extern void func_0032C7D0(void);
extern void func_0032FCD0(void);
extern void func_0032FE70(void);
extern void func_0032FF70(void (*)(void), s8, s8, s16, s32, s32);
extern void func_00330010(void (*)(void), s8, s8, s16, s32, s32);
extern void func_003302F0(void);
extern void func_00330D40(void);
extern void func_00331180(void);
extern void func_00331460(s8);
extern void task_main_menu(void);

#ifdef KOFXI_PORT
/* port/src/mainmenu.c: ATOMISWAVE over NETPLAY, the console's NETWORK MATCH */
extern int port_arcade_here;
extern void window_arcade(void);
extern void port_menu_move(int, s8 (*)(s8, s8), int);
#endif

/* 0x3303D0 */
void task_main_menu(void) {
    W_3303D0 *w;
    s32 k;
    switch (D_01DDE818) {
    case 0:
        func_0032FCD0();
        D_01DDE808 = main_menu_modes[main_menu_column][main_menu_row];
        D_01DDE7C0 = 3;
        w = func_00155B50(func_00331180, D_00404648, 0, 0x34, 0)->w;
        w->v8 = D_01DDE808;
        w->v10 = 0x5A;
        w->vC = 1;
        w->v10 = 0;
        w->v14 = 0;
        w->v18 = 0;
        func_0030D680();
        D_01DDE818++;
        func_0014CB80(15);
        break;
    case 9:
        func_0032FCD0();
        D_01DDE808 = main_menu_modes[main_menu_column][main_menu_row];
        D_01DDE7C0 = 3;
        func_0030D630();
        D_01DDE818 = 1;
        func_0014CB80(15);
        break;
    case 1:
        if ((D_01DDE7D0 & 3) == 0 && D_01DDE7C8 < 6) {
            if (D_01DDE7C8 == 5) {
                func_00330010(func_00330D40, 0, D_01DDE7C8, -0x120, D_01DDE7C8 * 32 + 0xC0, 0x20);
            } else {
                func_0032FF70(func_00330D40, 0, D_01DDE7C8, -0x120, D_01DDE7C8 * 32 + 0xC0, 0x20);
            }
            D_01DDE7C8++;
        }
        if ((D_01DDE7D0 & 3) == 0) {
            D_01DDE7C0--;
#ifdef KOFXI_PORT
            if (D_01DDE7C0 == -1) {
                func_0032FF70(func_00330D40, 1, 9, 0x280, 0x100, 0x160);
            }
#endif
            if (D_01DDE7C0 >= 0) {
                func_0032FF70(func_00330D40, 1, D_01DDE7C0 + 6, 0x280, D_01DDE7C0 * 32 + 0x120, 0x160);
            }
        }
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            D_01DDE818++;
        }
        D_01DDE7D0++;
        break;
    case 2:
#ifdef KOFXI_PORT
        k = main_menu_row;
        main_menu_row = func_00336520(main_menu_row, 6);
        port_menu_move(k, (s8 (*)(s8, s8))func_003367C0, func_001A3210());
        D_01DDE808 = port_arcade_here ? 20 : main_menu_modes[main_menu_column][main_menu_row];
        if (main_menu_row < 3 && func_001A3210() && !port_arcade_here) {
#else
        main_menu_row = func_00336520(main_menu_row, 6);
        main_menu_column = func_003367C0(main_menu_column, 2);
        D_01DDE808 = main_menu_modes[main_menu_column][main_menu_row];
        if (main_menu_row < 3 && func_001A3210()) {
#endif
            main_menu_column = 0;
            D_01DDE808 = main_menu_modes[0][main_menu_row];
        }
        k = 0;
        if (func_003369A0(0x2000, 1)) {
            k = 1;
        } else if (func_003369A0(0x2000, 2)) {
            k = 2;
        } else if (func_003369A0(0x4000, 3)) {
            D_01DDE818++;
            func_0014E3F0(0x13E, 0);
            func_00153870();
            func_001A1C70();
            func_001A4B00();
            func_0032C7D0();
            func_0031F300();
            func_0014CC60();
            break;
        }
        if (k == 0) {
            break;
        }
        if ((D_01DDE808 == 1 || D_01DDE808 == 3 || D_01DDE808 == 5) && func_001A3210()) {
            break;
        }
        func_0014E3F0(0x126, 0);
#ifdef KOFXI_PORT
        if (port_arcade_here) {
            window_arcade();
            break;
        }
        if (D_01DDE808 == 12) {
            break;      /* NETPLAY: nothing behind it yet */
        }
#endif
        func_0014CC60();
        D_009E9720 = k - 1;
        func_003302F0();
        func_0030D630();
        if (!(D_01DDE808 == 11 || D_01DDE808 == 7 || D_01DDE808 == 10)) {
            func_00155B50(func_0032FE70, D_00404648, 0, 0, 0);
            D_01DDE7E8 = 0;
            D_01DDE818 = 4;
        } else {
            D_01DDE818 = 5;
        }
        break;
    case 4:
        if (D_01DDE810 & 0xC) {
            game_mode = D_01DDE808;
            func_00331460(D_009E9720);
            main_menu_row = 0;
            main_menu_column = 0;
            D_01DDE818 = 10;
        }
        break;
    case 5:
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            game_mode = D_01DDE808;
            func_00331460(D_009E9720);
            D_01DDE818 = 0;
        }
        break;
    }
}
