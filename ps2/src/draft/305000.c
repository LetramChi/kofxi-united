/* 0x305000-0x305FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern char D_00403298[];
extern int D_009BD590;
extern int D_01D11D40;
extern int D_01DDE8E8;
extern int D_01DDE8F0;
extern unsigned char D_009E95C0;
extern unsigned char D_009E95C8;
extern unsigned char D_009E9730;
extern unsigned char D_009E9738;
extern unsigned char D_009E9748;
extern unsigned char D_01DDE818;
extern unsigned char D_01DFBEDB;
extern unsigned char game_mode;
extern unsigned char sides_in_play;
extern unsigned short D_009BEA22;
extern unsigned short D_009BEA2E;

extern /* opens the menu of a paused game, the one that goes with the mode */ void func_003054D0(void);
extern int func_001A3420(int, int, int);
extern void func_0014D0E0(void);
extern void func_00155B50(void (*)(void *), char *, int, int, int);
extern void func_003059E0(void (*)(void *));
extern void func_00305A00(void *);
extern void func_00305DF0(void *);
extern void func_003061F0(void *);
extern void func_00306830(void *);
extern void func_003070A0(void *);
extern void func_00330330(void);
extern void func_00337E70(void *);
extern void func_00339930(int);
extern void func_0033BA50(void *);
extern void func_0033C510(void *);

/* 0x3054D0 */
/* opens the menu of a paused game, the one that goes with the mode */
void func_003054D0(void) {
    if (game_mode != 8) {
        func_0014D0E0();
    }
    if ((D_009BD590 == 0) && (!D_009E9738)) {
        D_009E9738 = 1;
        if (game_mode == 8) {
            if (D_009E95C8) {
                D_009E9738 = 0;
            }
            switch (D_009E95C0) {
            case 0:
                if ((!func_001A3420(D_009E9748, 0, 8)) && D_01D11D40) {
                    D_009E9738 = 0;
                }
                func_00339930(0);
                func_003059E0(func_00337E70);
                break;
            case 9:
                func_003059E0(func_0033C510);
                D_01DDE818 = 0;
                break;
            case 1:
                func_0014D0E0();
                D_009E9730 = 0;
                func_003059E0(func_003070A0);
                break;
            case 2:
                func_0014D0E0();
                D_009E9730 = 1;
                func_003059E0(func_003070A0);
                break;
            case 7:
                D_009E9730 = 0;
                D_01DDE8E8 = 0;
                D_009E9738 = 0;
                func_00155B50(func_0033BA50, D_00403298, 0, 0, 0);
                D_009BD590 = 1;
                break;
            case 8:
                D_009E9730 = 1;
                D_01DDE8E8 = 0;
                D_009E9738 = 0;
                func_00155B50(func_0033BA50, D_00403298, 0, 0, 0);
                D_009BD590 = 1;
                break;
            default:
                func_00339930(0);
                func_003059E0(func_00337E70);
                break;
            }
        } else {
            switch (D_009E95C0) {
            case 1:
                D_009E9730 = 0;
                func_003059E0(func_003070A0);
                return;
            case 2:
                D_009E9730 = 1;
                func_003059E0(func_003070A0);
                return;
            default:
                D_009E9730 = 0;
                switch (game_mode) {
                case 14:
                    if (D_009BEA2E == 8) {
                        D_009E9730 = 1;
                    }
                    func_003059E0(func_00305A00);
                    break;
                case 1:
                case 3:
                case 5:
                    if (func_001A3420(1, 0, 8)) {
                        D_009E9730 = 1;
                    }
                    func_003059E0(func_00306830);
                    break;
                case 7:
                    if (D_01DFBEDB) {
                        D_009E9738 = 0;
                        return;
                    }
                    if (func_001A3420(1, 0, 8)) {
                        D_009E9730 = 1;
                    }
                    func_003059E0(func_003061F0);
                    break;
                default:
                    if (func_001A3420(1, 0, 8) && (sides_in_play & 2)) {
                        D_009E9730 = 1;
                    }
                    func_003059E0(func_00305DF0);
                    break;
                }
                break;
            }
            D_01DDE8E8 = 0;
            D_01DDE8F0 = 0;
            D_01DDE818 = 0;
            func_00330330();
        }
        D_009BEA22 &= ~8;
        D_009BEA2E &= ~8;
    }
}
