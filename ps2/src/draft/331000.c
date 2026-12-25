/* 0x331000-0x331FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[8];
    s32 last;
    s32 d;
    s32 pos;
    s32 cnt;
} P_331180;
typedef struct {
    s8 a[16];
    P_331180 *p;
} K_331180;

extern s32 D_01DDE7C8;
extern s32 D_01DDE7D0;
extern s32 D_01DDE808;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_003D1890[];
extern u16 pads[][6];
extern u8 D_003D1E78[];
extern u8 D_009E9480;
extern u8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 D_01DDE820;
extern u8 D_01DFBF18;
extern void (*D_003D1850[])(void);

extern s32 func_002FD160(void);
extern s32 func_00336AF0(u16, s8);
extern s8 func_00336520(s8, s8);
extern void func_00155CA0(void *);
extern void func_00156350(void (*)(void), void (*)(void));
extern void func_002FF690(void);
extern void func_00302BF0(void *, s32, s32, s32, s32);
extern void func_00302D10(void);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0030D4F0(void);
extern void func_0030D680(void);
extern void func_0032FCD0(void);
extern void func_0032FF70(void (*)(void), s32, s8, s32, s32, s32);
extern void func_00330010(void (*)(void), s32, s8, s32, s32, s32);
extern void func_00331180(K_331180 *);
extern void func_00331760(void);
extern void func_00331AE0(void);
extern void task_main_menu(void);
extern void task_set(void (*)(void));

/* 0x331180 */
void func_00331180(K_331180 *t) {
    P_331180 *w = t->p;
    s32 c;
    if (D_01DDE820 == 0 && D_01DDE818 == 10) {
        func_00155CA0(t);
        return;
    }
    if (D_01DDE820 == 0x13 && D_01DDE818 == 10) {
        func_00155CA0(t);
        return;
    }
    if (D_01DDE820 == 0x12) {
        func_00155CA0(t);
        return;
    }
    func_0030D4F0();
    switch (D_01DDE820) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        func_00302EA0(0, 0, -0x57E1, 0x280, 0x1C0, 0, 0, 0x20, 0x20, 0x70, 0, 0);
        break;
    case 0x13:
        if (D_01DFBF18 == 0) {
            func_00302EA0(0, 0, -0x57E1, 0x280, 0x1C0, 0, 0, 0x20, 0x20, 0x70, 0, 0);
        }
        break;
    }
    if (D_01DDE820 != 0x13) {
        func_00302D10();
    } else if (D_01DFBF18 == 0) {
        func_00302D10();
    }
    if (D_01DDE820 == 0 || D_01DDE820 == 1 || D_01DDE820 == 14) {
        if (w->last != D_01DDE808) {
            w->cnt = 5;
            w->last = D_01DDE808;
        }
        if (w->cnt >= 0) {
            if (w->pos >= 0xA6) {
                w->d = -w->d;
            }
            if (w->pos < 0x10) {
                w->d = 1;
            }
            w->pos += w->d;
            w->cnt--;
        }
        func_00302BF0(D_003D1890, 0x1B0, 0x10, -0x57B9, w->pos >= 0x5A ? w->pos - 0x5A : w->pos + 0x10E);
    }
}

/* 0x331760 */
void func_00331760(void) {
    switch (D_01DDE818) {
    case 0:
        func_0032FCD0();
        D_01DDE808 = main_menu_row;
        D_01DDE818++;
        break;
    case 1:
        if ((D_01DDE7D0 & 3) == 0) {
            if (D_01DDE7C8 < 7) {
#ifdef KOFXI_PORT       /* GRAPHIC SETTING, for a television, is not there: those after it go up */
                if (D_01DDE7C8 == 3) {
                    D_01DDE7C8++;
                }
                func_0032FF70(func_00331AE0, 0, D_01DDE7C8, -0x120, (D_01DDE7C8 - (D_01DDE7C8 > 3)) * 32 + 0xA0, 0x20);
#else
                func_0032FF70(func_00331AE0, 0, D_01DDE7C8, -0x120, D_01DDE7C8 * 32 + 0xA0, 0x20);
#endif
                D_01DDE7C8++;
            }
            if (D_01DDE7C8 == 7) {
                func_00330010(func_00331AE0, 1, D_01DDE7C8, 0x280, 0x190, 0x1E0);
                D_01DDE7C8++;
            }
        }
        if (D_01DDE810 & 1 && D_01DDE810 & 2) {
            D_01DDE818++;
        }
        D_01DDE7D0++;
        break;
    case 2:
#ifdef KOFXI_PORT
        D_01DDE808 = main_menu_row;
        main_menu_row = func_00336520(main_menu_row, 8);
        if (main_menu_row == 3) {
            main_menu_row = D_01DDE808 < 3 ? 4 : 2;
        }
        D_01DDE808 = main_menu_row;
#else
        D_01DDE808 = main_menu_row = func_00336520(main_menu_row, 8);
#endif
        if (func_00336AF0(0x2000, 3)) {
            D_009E9480 = !(pads[0][1] & 0x2000);
            D_01DDE818 = 3;
            if (D_01DDE808 == 7) {
                D_01DDE818 = 4;
            }
            D_01DDE810 = 0;
        } else if (func_00336AF0(0x4000, 3)) {
            D_01DDE818 = 4;
            D_01DDE810 = 0;
        }
        if (D_01DDE7D0 < 0x55) {
            D_01DDE7D0++;
            if (D_01DDE7D0 == 0x55) {
                func_0030D680();
            }
        }
        break;
    case 3:
        if (D_01DDE810 & 1 && D_01DDE810 & 2) {
            task_set(D_003D1850[D_01DDE808]);
            D_01DDE820 = D_003D1E78[D_01DDE808];
            D_01DDE818 = 0;
            main_menu_row = 0;
        }
        break;
    case 4:
        if (D_01DDE810 & 1 && D_01DDE810 & 2) {
            task_set(task_main_menu);
            D_01DDE820 = 0;
            D_01DDE818 = 9;
            main_menu_row = 5;
            main_menu_column = 1;
            if (func_002FD160()) {
                func_00156350(func_002FF690, task_main_menu);
            } else {
                task_set(task_main_menu);
            }
        }
        break;
    }
}
