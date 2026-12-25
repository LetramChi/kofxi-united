/* 0x345000-0x345FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[8];
    s8 name[0x100];
    s8 title[0x138];
} R_344D70;
typedef struct {
    s8 a[0x100];
    s8 b[0x1240];
} S2_344D70;

extern R_344D70 *D_003D3F80;
extern R_344D70 *D_003D3FC0;
extern R_344D70 *D_003D4000;
extern S2_344D70 *D_003D4040;
extern s32 D_01DE42E0[];
extern s32 D_01DE42F8;
extern s32 D_01DE42FC;
extern s32 D_01DE4300;
extern s32 D_01DE4378;
extern s32 D_01DFBE80;
extern s8 *D_003D40A8;
extern s8 D_004050A0[];
extern u16 *D_003D4048;
extern u16 *D_003D4050;
extern u16 *D_003D4058;
extern u16 D_01DFBE90;
extern void (*next_task)(void);

extern s32 func_001A80E8(void);
extern s32 func_00221A58(s8 *);
extern s32 strcmp(s8 *, s8 *);
extern u16 func_001A3420(s32, s32, s32);
extern u8 func_00342B80(u8, u8, u16);
extern void func_0014E3F0(s32, s32);
extern void func_00156350(void (*)(void), void (*)(void));
extern void func_001A48C0(s32);
extern void func_001A8108(s32 *);
extern void func_001A8968(s8 *);
extern void func_002099E0(void (*)(void), s32);
extern void func_0020D730(u16 *, s8 *);
extern void func_0020D950(u16 *, s8 *);
extern void func_00343460(void (*)(void));
extern void func_00343580(void (*)(void));
extern void func_00343FF0(void);
extern void func_00344380(void);
extern void func_003445C0(void);
extern void func_00344610(void);
extern void func_003446D0(u16 *);
extern void func_00344840(void);
extern void func_00345020(void);
extern void func_00345220(void);
extern void func_00345420(void);
extern void func_00345570(void);
extern void func_00345690(void);
extern void func_003457E0(void);
extern void func_00345970(void);
extern void func_00345A40(void);
extern void func_00345B20(void);
extern void func_00345DF0(void);
extern void sceMcGetInfo(s32, s32, s32 *, s32 *, s32 *);
extern void sceMcSync(s32, s32, s32 *);
extern void task_set_next(void (*)(void));

/* 0x345020 */
void func_00345020(void) {
    s32 i;
    func_0020D730(D_003D4048, D_003D3F80[D_01DE4378].title);
    func_003446D0(D_003D4048);
    for (i = 0; i < D_01DE42FC; i++) {
        if (strcmp(D_003D3FC0[i].name, D_003D4040[D_01DE4378].a) == 0) {
            break;
        }
    }
    if (i < D_01DE42FC) {
        func_0020D950(D_003D4050, D_003D3FC0[i].title);
        func_003446D0(D_003D4050);
    } else {
        D_003D4050[0] = 0xFFFF;
    }
    for (i = 0; i < D_01DE4300; i++) {
        if (strcmp(D_003D4000[i].name, D_003D4040[D_01DE4378].b) == 0) {
            break;
        }
    }
    if (i < D_01DE4300) {
        func_0020D730(D_003D4058, D_003D4000[i].title);
        func_003446D0(D_003D4058);
    } else {
        D_003D4058[0] = 0xFFFF;
    }
    func_00343460(func_00345420);
}

/* 0x345220 */
void func_00345220(void) {
    s32 i;
    func_0020D730(D_003D4048, D_003D3F80[D_01DE4378].title);
    func_003446D0(D_003D4048);
    for (i = 0; i < D_01DE42FC; i++) {
        if (strcmp(D_003D3FC0[i].name, D_003D4040[D_01DE4378].a) == 0) {
            break;
        }
    }
    if (i < D_01DE42FC) {
        func_0020D950(D_003D4050, D_003D3FC0[i].title);
        func_003446D0(D_003D4050);
    } else {
        D_003D4050[0] = 0xFFFF;
    }
    for (i = 0; i < D_01DE4300; i++) {
        if (strcmp(D_003D4000[i].name, D_003D4040[D_01DE4378].b) == 0) {
            break;
        }
    }
    if (i < D_01DE4300) {
        func_0020D730(D_003D4058, D_003D4000[i].title);
        func_003446D0(D_003D4058);
    } else {
        D_003D4058[0] = 0xFFFF;
    }
    task_set_next(func_00345420);
    func_00345420();
}

/* 0x345420 */
void func_00345420(void) {
    s32 old = D_01DE4378;
    u16 k = func_001A3420(3, 2, 0);
    if (k & 0x2000) {
        func_0014E3F0(0x126, 0);
        func_00343580(func_00345570);
        return;
    }
    if (k & 0x4000) {
        func_0014E3F0(0x13E, 0);
        func_00343580(func_00344380);
    } else {
        D_01DE4378 = func_00342B80(D_01DE42F8, D_01DE4378, k);
        while (D_01DE42E0[D_01DE4378]) {
            if (old == D_01DE4378) {
                D_01DE4378++;
            }
            D_01DE4378 = func_00342B80(D_01DE42F8, D_01DE4378, k);
        }
        if (D_01DE4378 != old) {
            task_set_next(func_00345220);
        }
    }
}

/* 0x345690 */
void func_00345690(void) {
    s32 type, fmt, r;
    s32 n = 0;
    u16 say = D_01DFBE90;
    while (1) {
        sceMcGetInfo(0, 0, &type, 0, &fmt);
        sceMcSync(0, 0, &r);
        switch (r) {
        case -1:
            say = 0x35;
            break;
        case 0:
        case -2:
            if (type == 2) {
                if (fmt == 0) {
                    n++;
                    if (n < 5) {
                        continue;
                    }
                }
                break;
            }
        default:
            say = 0x25;
            break;
        }
        break;
    }
    func_001A48C0(say);
    func_002099E0(func_00343FF0, 1);
    func_00156350(func_003445C0, func_00344840);
}

/* 0x345970 */
void func_00345970(void) {
    s32 type, fmt, r;
    sceMcGetInfo(0, 0, &type, 0, &fmt);
    sceMcSync(0, 0, &r);
    if (type != 2 || r == -1) {
        func_001A48C0(0x39);
        func_002099E0(func_00343FF0, 1);
        func_00156350(func_003445C0, func_00344840);
    } else {
        func_001A48C0(0x32);
        func_002099E0(func_00343FF0, 1);
        func_001A8968(D_004050A0);
        task_set_next(func_00345A40);
    }
}

/* 0x345A40 */
void func_00345A40(void) {
    s32 b[0xC4];
    if (func_001A80E8()) {
        return;
    }
    func_001A8108(b);
    if (b[0] < 0) {
        func_001A48C0(0x33);
        func_002099E0(func_00343FF0, 1);
        func_00156350(func_003445C0, func_00344840);
    } else {
        func_001A48C0(0x34);
        func_002099E0(func_00343FF0, 1);
        func_00156350(func_00344610, func_00344840);
    }
}

/* 0x345B20 */
void func_00345B20(void) {
    s32 b[0xC4];
    if (func_001A80E8()) {
        return;
    }
    func_001A8108(b);
    if (b[0] < 0) {
        switch (b[0]) {
        case -15:
            D_01DFBE90 = 0x2E;
            func_00156350(func_003457E0, func_00344380);
            break;
        case -1:
        case -14:
            D_01DFBE90 = 0x30;
            func_00156350(func_003457E0, func_00344380);
            break;
        case -100:
            D_01DFBE90 = 0x24;
            func_00156350(func_00345690, func_00344380);
            break;
        case -21:
            D_01DFBE80 = 0;
            task_set_next(next_task);
            break;
        case -9:
        case -10:
        case -11:
            D_01DFBE90 = 0x37;
            func_00156350(func_00345690, func_00344380);
            break;
        case -8:
            D_01DFBE90 = 0x37;
            func_00156350(func_00345690, func_00344380);
            break;
        default:
            D_01DFBE90 = 0x35;
            func_00156350(func_00345690, func_00344380);
            break;
        }
    } else {
        D_01DFBE80 = b[0];
        task_set_next(next_task);
    }
}

/* 0x345DF0 */
void func_00345DF0(void) {
    func_00221A58(D_003D40A8);
}
