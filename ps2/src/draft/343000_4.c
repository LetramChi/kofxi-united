/* 0x343000-0x343FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 a;
    u16 type;
    u8 b[7];
    s8 err;
    u8 c[4];
} HD_343980;
typedef struct {
    u8 a[0x20];
    s8 name[0x20];
    s32 st;
    s32 b44;
    s32 flags;
    s32 cnt;
} MS_343980;

extern HD_343980 D_01DDFE70;
extern s32 D_01DDEAC8;
extern s32 D_01DDFE58;
extern s32 D_01DDFE60;
extern s32 D_01DEDD90;
extern s32 D_01DFBDC8;
extern s8 D_004050F0[];
extern s8 D_009E9530[];
extern s8 D_009E9570[];
extern u32 D_009E9478;
extern u8 D_009E9490;
extern u8 D_009E9500;
extern u8 D_01DE4308;
extern u8 D_01DEDDA0[];
extern u8 D_01DEDDC0[0x2000];
extern u8 D_01DFBEA8;
extern u8 D_01DFBEA9;
extern u8 D_01DFBEAB;
extern void *D_01DDEAC0;

extern s32 func_0010F948(s8 *, ...);
extern s32 func_0020F2A8(void *);
extern s32 func_0020FEA0(void *, void *, void *, s32);
extern s32 func_002ECE10(s32 *, s32 *);
extern s32 func_00343020(void *, void *);
extern s32 func_00343100(void);
extern s8 *strcpy(s8 *, s8 *);
extern u8 func_0034A590(s8 *);
extern void *memset(void *, s32, u32);
extern void func_001010B8(s32);
extern void func_0014CC60(void);
extern void func_0014D1F0(void);
extern void func_00193980(void);
extern void func_0020D6C0(s8 *, s8 *);
extern void func_0020ED98(void *);
extern void func_00210BE0(void *, s32 *, void *, s32);
extern void func_00210D58(void *);
extern void func_002249A0(void);
extern void func_00305940(void);
extern void func_00343330(void);
extern void func_00343740(s32);
extern void func_003437A0(void);
extern void func_00343880(void);
extern void func_00343980(void);
extern void func_00346C60(s32);
extern void func_0034DFA0(void);
extern void func_0034F5E0(void);
extern void func_0034F690(void);
extern void func_003507B0(void);
extern void func_00350850(void);
extern void func_00350950(void);
extern void task_set_next(void (*)(void));

/* 0x343980 */
void func_00343980(void) {
    u8 buf[0x400];
    s32 err;
    MS_343980 *m;
    s32 k;
    u8 lo;
    u8 hi;
    if (D_009E9478 == 0) {
        return;
    }
    func_002249A0();
    func_0020ED98(&D_01DDEAC0);
    if (D_01DDEAC0) {
        switch (D_01DDEAC8 = func_0020F2A8(D_01DDEAC0)) {
        case 3:
            memset(&D_01DDFE70, 0, 0x10);
            memset(D_01DEDDC0, 0, 0x2000);
            func_0020FEA0(D_01DDEAC0, &D_01DDFE70, D_01DEDDC0, 0x2000);
            func_00210D58(D_01DDEAC0);
            if ((D_009E9478 & 0x7F0000) && D_01DFBDC8) {
                switch (D_01DDFE70.type) {
                case 0x1111:
                    func_00343880();
                    D_01DFBDC8 = 0;
                    break;
                case 0x1141:
                    func_003437A0();
                    break;
                }
            }
            break;
        case 4:
            memset(&D_01DDFE70, 0, 0x10);
            memset(D_01DEDDC0, 0, 0x2000);
            func_0020FEA0(D_01DDEAC0, &D_01DDFE70, D_01DEDDC0, 0x2000);
            func_00210D58(D_01DDEAC0);
            if (D_01DDFE70.err) {
                if (D_009E9478 & 0x7F0000) {
                    func_00346C60(14);
                } else {
                    func_00346C60(15);
                }
            } else if (D_009E9478 & 0x7F0000) {
                switch (D_01DDFE70.type) {
                case 0x1142:
                    m = D_01DEDDC0;
                    if (D_009E9490 == 0) {
                        if (func_00343020(D_01DEDDA0, m)) {
                            if (m->st == 0) {
                                strcpy(D_009E9570, m->name);
                                D_009E9500 = m->cnt;
                                if (D_009E9500 <= 0) {
                                    D_009E9500 = 1;
                                }
                                if (D_01DEDD90 && (D_009E9500 > 99)) {
                                    D_009E9500 = 99;
                                }
                                func_0020D6C0(D_009E9530, D_009E9570);
                                k = func_0034A590(D_009E9530);
                                if (D_01DEDD90 && D_01DFBEA9) {
                                    if (((u8)k) & 1) {
                                        func_00343740(D_01DFBDC8 = 1);
                                        break;
                                    }
                                    if ((D_01DFBEAB == 3) && (!(((u8)k) & 2))) {
                                        func_00343740(D_01DFBDC8 = 1);
                                        break;
                                    }
                                }
                                D_01DE4308 = D_01DFBEA8;
                                hi = m->flags >> 8;
                                lo = m->flags;
                                if ((D_01DEDD90 && (D_01DFBEA9 == 1)) && (hi == 2)) {
                                    D_01DE4308 = lo;
                                }
                                func_00305940();
                                func_0014D1F0();
                                func_0014CC60();
                                func_00343330();
                                task_set_next(func_00193980);
                            }
                        }
                    } else {
                        if (D_01DFBEA9) {
                            switch (m->st) {
                            case 0:
                                task_set_next(func_003507B0);
                                break;
                            default:
                                task_set_next(func_0034F690);
                                break;
                            }
                        } else {
                            if (m->st == 0) {
                                task_set_next(func_003507B0);
                            } else {
                                task_set_next(func_0034F5E0);
                            }
                        }
                    }
                    break;
                case 0x1152:
                    task_set_next(func_00350850);
                    break;
                case 0x1212:
                    task_set_next(func_00350950);
                    break;
                case 0x1162:
                    if (D_009E9478 & 0x100000) {
                        task_set_next(func_0034DFA0);
                    }
                    break;
                }
            }
            break;
        case -2:
            func_00210BE0(D_01DDEAC0, &err, buf, 0x400);
            func_00210D58(D_01DDEAC0);
            func_00346C60(13);
            break;
        case 5:
            memset(buf, 0, 0x400);
            func_00210BE0(D_01DDEAC0, &err, buf, 0x400);
            func_00210D58(D_01DDEAC0);
            func_00346C60(15);
            break;
        case -1:
            memset(buf, 0, 0x400);
            func_00210BE0(D_01DDEAC0, &err, buf, 0x400);
            func_00210D58(D_01DDEAC0);
            func_00346C60(15);
            break;
        }
    }
    if ((D_009E9478 & 0x7F0000) && (func_00343100() < 0)) {
        func_00346C60(16);
    }
    if (func_002ECE10(&D_01DDFE60, &D_01DDFE58) == 7) {
        for (k = 0; D_01DDFE60 == 7;) {
            k++;
            func_001010B8(0);
            func_002249A0();
            func_0020ED98(&D_01DDEAC0);
            func_002ECE10(&D_01DDFE60, &D_01DDFE58);
            func_0010F948(D_004050F0, k);
            if (k >= 900) {
                func_00346C60(9);
                break;
            }
        }
    }
}
