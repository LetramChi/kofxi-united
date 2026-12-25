/* 0x154000-0x154FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_0092F348;
extern s16 D_009BDB20;
extern s16 D_009BDB22;
extern s16 D_009BDB3C;
extern s16 D_009BDB3E;
extern s32 D_009BDA20;
extern s32 D_009BDA48;
extern s32 D_01D4D918;
extern s8 D_003DD148[];
extern s8 D_009BDA08;
extern u16 D_0092F108;
extern u16 D_0092F10A;
extern u16 D_009BDAB0;
extern u8 D_0092F340;
extern u8 D_009BD9C8;
extern u8 D_009BD9D0;
extern u8 D_009BDAA0;
extern u8 D_009BDAE0;
extern u8 D_009BDAF8;
extern u8 D_009BDB10;
extern u8 D_009E95C0;
extern u8 D_009E9730;
extern u8 D_009E9780;
extern void *D_01D31E50;

extern s32 func_001745F0(u8);
extern s32 sprintf(s8 *, s8 *, ...);
extern void *syMalloc(s32);
extern void func_00130130(void);
extern void func_00130800(void);
extern void func_001395B0(void);
extern void func_00152B10(void);
extern void func_00154310(s32);
extern void func_00154AB0(void);
extern void func_00155780(u8);
extern void func_00156340(void (*)(void));
extern void func_0015DBF0(void);
extern void func_00163C10(void);
extern void func_00170AE0(void);
extern void func_00170B20(void);
extern void func_0017B3D0(void);
extern void func_0017B4E0(void);
extern void func_0017B6B0(void);
extern void func_0017B830(void);
extern void func_0017BAA0(void);
extern void func_0017BCA0(void);
extern void func_00193980(void);
extern void func_001A0790(void);
extern void func_001A0870(u8);
extern void func_001A08B0(u8);
extern void func_001A0900(void);
extern void func_001A0CF0(void);
extern void func_001A0D40(void);
extern void func_001A3DB0(s8 *, void *);
extern void func_001A4B00(void);
extern void func_003054D0(void);
extern void func_00309710(void);
extern void func_00310DD0(void);
extern void func_00329310(void);
extern void func_00329560(void);
extern void func_003297D0(void);
extern void func_0032C7D0(void);
extern void func_0032FAF0(void);
extern void njSetBackColor(s32, s32, s32);
extern void task_set(void (*)(void));

/* 0x154310 */
void func_00154310(s32 n) {
    s8 b[64];
    void *p;
    func_001A4B00();
    func_0032C7D0();
    njSetBackColor(0, 0, 0);
    D_0092F340 = 9;
    D_009BDA20 = 1;
    func_00152B10();
    D_009BDB3C = D_0092F108 - 0x140;
    D_009BDB3E = D_0092F10A - 0xF0;
    D_009BDB20 = 0x1C0;
    D_009BDB22 = 0xE0;
    D_0092F348 = 0;
    D_009BD9C8 = 0;
    sprintf(b, D_003DD148, n);
    p = syMalloc(0x380000);
    D_01D31E50 = p;
    func_001A3DB0(b, p);
    func_00309710();
}

/* 0x154AB0 */
void func_00154AB0(void) {
    u8 i;
    u8 m = 0;
    s32 r;
    u16 hi;
    for (i = 0; i < D_009BDAA0; i++) {
        r = func_001745F0(i);
        if (r == 0) {
            continue;
        }
        hi = D_009BDAB0 & 0xFF00;
        if (D_009E9780 == 14) {
            if (hi != 0x300) {
                return;
            }
            if (D_009BDAB0 != 0x303) {
                return;
            }
            if (D_009BD9D0 == 0xFF) {
                return;
            }
            if (!(D_01D4D918 & 4)) {
                return;
            }
            if (D_01D4D918 & 0x20180) {
                break;
            }
            func_003054D0();
            return;
        }
        switch (hi) {
        case 0:
            switch (D_009BDAB0) {
            case 0:
            case 1:
                break;
            case 2:
                if (m != 1) {
                    if (r & 1) {
                        func_00156340(func_0017B6B0);
                        m = 1;
                    } else {
                        func_00156340(func_0017B4E0);
                        m = 2;
                    }
                    if (D_009BD9D0 != 0xFF) {
                        func_001A0CF0();
                        task_set(func_00163C10);
                    }
                }
                break;
            case 4:
                if (m != 1) {
                    if (r & 1) {
                        func_00156340(func_0017B6B0);
                        m = 1;
                    } else {
                        func_00156340(func_0017B4E0);
                        m = 2;
                    }
                    if (D_009BD9D0 != 0xFF) {
                        func_001A0CF0();
                        task_set(func_0017BAA0);
                    }
                }
                break;
            case 3:
            case 5:
            case 6:
            case 7:
                break;
            case 8:
                if (m != 1) {
                    if (r & 1) {
                        func_00156340(func_0017B6B0);
                        m = 1;
                    } else {
                        func_00156340(func_0017B4E0);
                        m = 2;
                    }
                    if (D_009BD9D0 != 0xFF) {
                        func_001A0CF0();
                        task_set(func_003297D0);
                    }
                }
                break;
            }
            break;
        case 0x100:
            switch (D_009BDAB0) {
            case 0x100:
                if (m != 1) {
                    if (r & 1) {
                        func_00156340(func_0017B6B0);
                        m = 1;
                        if (D_009BD9D0 != 0xFF) {
                            func_001A0CF0();
                            task_set(func_0017BCA0);
                        }
                    } else {
                        func_00156340(func_0017B4E0);
                        func_00156340(func_0032FAF0);
                        m = 2;
                        if (D_009BD9D0 != 0xFF) {
                            func_001A0CF0();
                            task_set(func_0017BCA0);
                        }
                    }
                }
                break;
            case 0x104:
                if (m != 1) {
                    if (r & 1) {
                        func_00156340(func_0017B6B0);
                        m = 1;
                        if (D_009BD9D0 != 0xFF) {
                            D_009BDA48 = 0;
                            func_001A0CF0();
                            task_set(func_001395B0);
                        }
                    } else {
                        func_00156340(func_0017B4E0);
                        m = 2;
                        if (D_009BD9D0 != 0xFF) {
                            D_009BDA48 = 0;
                            func_001A0CF0();
                            task_set(func_001395B0);
                        }
                    }
                }
                break;
            case 0x102:
                if (m != 1) {
                    if (r & 1) {
                        func_00156340(func_0017B6B0);
                        m = 1;
                        if (D_009BD9D0 != 0xFF) {
                            D_009BDA48 = 0;
                            func_001A0CF0();
                            task_set(func_00310DD0);
                        }
                    } else {
                        func_00156340(func_0017B4E0);
                        m = 2;
                        if (D_009BD9D0 != 0xFF) {
                            D_009BDA48 = 0;
                            func_001A0CF0();
                            task_set(func_00310DD0);
                        }
                    }
                }
                break;
            case 0x103:
                if (m != 1) {
                    if (r & 1) {
                        func_00156340(func_0017B6B0);
                        m = 1;
                        if (D_009BD9D0 != 0xFF) {
                            func_001A0CF0();
                            task_set(func_00130130);
                        }
                    } else {
                        func_00156340(func_0017B4E0);
                        m = 2;
                        if (D_009BD9D0 != 0xFF) {
                            func_001A0CF0();
                            task_set(func_00130130);
                        }
                    }
                }
                break;
            case 0x101:
            case 0x105:
                break;
            case 0x106:
                if (m != 1) {
                    if (r & 1) {
                        func_00156340(func_0017B6B0);
                        m = 1;
                    } else {
                        func_00156340(func_0017B4E0);
                        m = 2;
                    }
                }
                break;
            }
            break;
        case 0x200:
            switch (D_009BDAB0) {
            case 0x201:
                D_009BDAE0 |= 2;
                func_00156340(func_0032FAF0);
                if (D_009BD9D0 != 0xFF) {
                    task_set(func_0017B830);
                }
                break;
            case 0x202:
                break;
            }
            break;
        case 0x300:
            if (D_009E9780 == 6) {
                if (!(D_009BDB10 & (1 << i))) {
                    break;
                }
            }
            if (D_009E9780 == 7) {
                if (!(D_009BDB10 & (1 << i))) {
                    break;
                }
            }
            if (D_009E9780 == 8) {
                if (!(D_009BDB10 & (1 << i))) {
                    break;
                }
                if ((D_009E95C0 == 9) && (D_009E9730 != i)) {
                    break;
                }
            }
            if (D_009E9780 == 13) {
                if (!(D_009BDB10 & (1 << i))) {
                    break;
                }
            }
            if (D_009E9780 == 14) {
                if (!(D_009BDB10 & (1 << i))) {
                    break;
                }
            }
            switch (D_009BDAB0 & 0xFFFF) {
            case 0x302:
                if (r == 5) {
                    if (!(D_009BDB10 & (1 << i))) {
                        func_00155780(i);
                        func_001A0870(i);
                        D_009BDAF8 = 0;
                        D_009BDAF8 |= 1 << i;
                        func_00156340(func_00193980);
                        if (D_009BD9D0 != 0xFF) {
                            D_009BDA48 = 0;
                            func_001A0CF0();
                            task_set(func_001395B0);
                        }
                    }
                }
                break;
            case 0x303:
                if (r == 5) {
                    if (!(D_009BDB10 & (1 << i))) {
                        njSetBackColor(0xFF0000, 0xFF0000, 0xFF0000);
                        func_00155780(i);
                        func_001A0870(i);
                        D_009BDAF8 = 0;
                        D_009BDAF8 |= 1 << i;
                        func_00156340(func_00193980);
                        if (D_009BD9D0 != 0xFF) {
                            D_009BDA48 = 0;
                            func_001A0CF0();
                            task_set(func_00310DD0);
                        }
                    } else if (((D_009BD9D0 != 0xFF) && (D_01D4D918 & 4)) && (!(D_01D4D918 & 0x20180))) {
                        func_003054D0();
                    }
                }
                break;
            case 0x307:
                if (r == 5) {
                    switch (D_009BDA08) {
                    case 0:
                        break;
                    case 10:
                        if (!(D_009BDB10 & (1 << i))) {
                            func_00155780(i);
                            func_001A0870(i);
                            D_009BDAF8 = 0;
                            D_009BDAF8 |= 1 << i;
                            D_009BDA08 = 8;
                            func_00156340(func_00193980);
                            if (D_009BD9D0 != 0xFF) {
                                func_001A0CF0();
                                task_set(func_00329560);
                            }
                        }
                        break;
                    case 11:
                        if (!(D_009BDB10 & (1 << i))) {
                            func_00155780(i);
                            func_001A0870(i);
                            D_009BDAF8 = 0;
                            D_009BDAF8 |= 1 << i;
                            D_009BDA08 = 6;
                            func_00156340(func_00193980);
                            if (D_009BD9D0 != 0xFF) {
                                func_001A0CF0();
                                task_set(func_00329310);
                            }
                        }
                        break;
                    case 12:
                        if (!(D_009BDB10 & (1 << i))) {
                            func_00155780(i);
                            func_001A0870(i);
                            D_009BDAF8 = 0;
                            D_009BDAF8 |= 1 << i;
                            D_009BDA08 = 7;
                            func_00156340(func_00193980);
                            if (D_009BD9D0 != 0xFF) {
                                func_001A0CF0();
                                task_set(func_0017B3D0);
                            }
                        }
                        break;
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 13:
                    case 14:
                    case 15:
                    case 16:
                        break;
                    }
                }
                break;
            case 0x308:
                if (r == 5) {
                    if (!(D_009BDB10 & (1 << i))) {
                        func_00155780(i);
                        func_001A0870(i);
                        D_009BDA48 = 0;
                        D_009BDAF8 = 0;
                        D_009BDAF8 |= 1 << i;
                        func_00156340(func_00193980);
                        if (D_009BD9D0 != 0xFF) {
                            func_001A0CF0();
                            task_set(func_0015DBF0);
                        }
                    }
                }
                break;
            case 0x300:
            case 0x309:
                if (r == 5) {
                    if (!(D_009BDB10 & (1 << i))) {
                        func_00155780(i);
                        func_001A0870(i);
                        func_001A0D40();
                    }
                }
                break;
            case 0x301:
                if (r == 5) {
                    if (!(D_009BDB10 & (1 << i))) {
                        func_00155780(i);
                        func_001A0870(i);
                        func_001A0D40();
                        func_00130800();
                    }
                }
                break;
            case 0x304:
                if (r == 5) {
                    if (!(D_009BDB10 & (1 << i))) {
                        func_00155780(i);
                        func_001A0870(i);
                        func_001A08B0(i);
                        func_00156340(func_00170B20);
                        if (D_009BD9D0 != 0xFF) {
                            func_001A0CF0();
                            task_set(func_00170AE0);
                        }
                    }
                }
                break;
            case 0x305:
            case 0x306:
            case 0x30A:
            case 0x30B:
            case 0x30C:
            case 0x30D:
            case 0x30E:
            case 0x30F:
                break;
            }
            break;
        case 0xFF00:
            break;
        }
    }
    func_001A0900();
    func_001A0790();
}
