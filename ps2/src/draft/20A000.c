/* 0x20A000-0x20AFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01C0A060;
extern s32 D_01C0A068;
extern s32 D_01C0A070;
extern s32 D_01C0A078;
extern s32 D_01C0A4A0;
extern s32 D_01C0A4A8;
extern s32 D_01C0A4B0;
extern s32 D_01DE4348;
extern s32 D_01DE4378;
extern s8 *D_01C0A460;
extern s8 *D_01C0A468;
extern s8 *D_01C0A470;
extern s8 *D_01C0A478;
extern s8 *D_01C0A480;
extern s8 *D_01C0A488;
extern s8 *next_task;
extern u32 D_009BE680;
extern u8 D_01C0A450;
extern u8 D_01C0A451;
extern u8 D_01C0A452;
extern u8 D_01C0A453;

extern s32 func_0014E3F0(s32, s32);
extern s32 func_0020A360(u16 *);
extern s32 func_0021EDA0(void);
extern s32 func_00225EF8(s32);
extern u16 func_001A3420(u8, s32, s32);
extern void func_00156350(s32, s32);
extern void func_001A47C0(s32);
extern void func_001A48C0(s32);
extern void func_00209830();
extern void func_00209950();
extern void func_002099E0(s32, s32);
extern void func_00209FD0();
extern void func_0020A010(void);
extern void func_0020A0D0(void);
extern void func_0020A120(void);
extern void func_0020A1D0(void);
extern void func_0020A220(void);
extern void func_0020A330(void);
extern void func_0020A3A0(void);
extern void func_0020A3C0(void);
extern void func_0020A3E0(void);
extern void func_0020A400(void);
extern void func_0020A420(u8);
extern void func_0020A460(void);
extern void func_0020A510(u32, s32, s32, s32 *, s32 *, s32 *);
extern void func_0021FC08(void);
extern void func_00344000();
extern void func_003464B0();
extern void func_003472A0();
extern void task_set_next(s8 *);

/* 0x20A010 */
void func_0020A010(void) {
    s32 temp_s0;

    temp_s0 = func_001A3420(3U, 0, 0) & 0xFFFF;
    if (temp_s0 & 0xA0) {
        func_0014E3F0(0x125, 0);
        D_01DE4378 = !D_01DE4378;
    }
    if (temp_s0 & 0x2000) {
        if (D_01DE4378 == 0) {
            func_0014E3F0(0x126, 0);
            func_00156350((s32)func_00209950, (s32)func_003472A0);
        } else {
            func_0014E3F0(0x13E, 0);
            task_set_next((s8 *)func_0020A0D0);
        }
    }
}

/* 0x20A0D0 */
void func_0020A0D0(void) {
    D_01DE4378 = 1;
    func_001A48C0(0x19);
    func_002099E0((s32)func_00344000, 1);
    task_set_next((s8 *)func_0020A120);
}

/* 0x20A120 */
void func_0020A120(void) {
    s32 temp_s0;

    temp_s0 = func_001A3420(3U, 0, 0) & 0xFFFF;
    if (temp_s0 & 0xA0) {
        func_0014E3F0(0x125, 0);
        D_01DE4378 = !D_01DE4378;
    }
    if (temp_s0 & 0x2000) {
        if (D_01DE4378 == 0) {
            func_0014E3F0(0x126, 0);
            task_set_next((s8 *)func_003464B0);
        } else {
            func_0014E3F0(0x13E, 0);
            task_set_next((s8 *)func_00209FD0);
        }
    }
}

/* 0x20A1D0 */
void func_0020A1D0(void) {
    func_00225EF8(0);
    func_001A47C0(0);
    func_002099E0((s32)func_00209830, 1);
    func_0021FC08();
    task_set_next((s8 *)func_0020A220);
    func_0020A220();
}

/* 0x20A330 */
void func_0020A330(void) {
    func_0021EDA0();
    func_00225EF8(0);
    task_set_next(next_task);
}

/* 0x20A360 */
s32 func_0020A360(u16 *s) {
    s32 n = 0;
    while (*s != 0xFFFF) {
        s++;
        n++;
    }
    return n;
}

/* 0x20A3A0 */
void func_0020A3A0(void) {
    D_01C0A060 |= 1;
}

/* 0x20A3C0 */
void func_0020A3C0(void) {
    D_01C0A060 |= 2;
}

/* 0x20A3E0 */
void func_0020A3E0(void) {
    D_01C0A060 |= 0x20;
}

/* 0x20A400 */
void func_0020A400(void) {
    D_01C0A060 |= 0x10;
}

/* 0x20A420 */
void func_0020A420(u8 arg0) {
    if (!arg0) {
        D_01C0A060 |= 4;
    } else {
        D_01C0A060 |= 8;
    }
}

/* 0x20A460 */
void func_0020A460(void) {
    D_01C0A450 = 0;
    D_01C0A451 = 0;
    D_01C0A452 = 0;
    D_01C0A453 = 0;
    D_01C0A4A8 = 0;
    D_01C0A4A0 = 0;
    D_01C0A4B0 = 0x80;
    D_01C0A470 = D_01C0A478 + 16;
    D_01C0A070 = 0;
    D_01C0A460 = D_01C0A468 + 16;
    D_01C0A078 = 0;
    D_01C0A480 = D_01C0A488 + 16;
    D_01C0A068 = 0;
    D_01C0A060 |= 0x80;
}

/* 0x20A510 */
void func_0020A510(u32 mode, s32 p, s32 c, s32 *ox, s32 *oy, s32 *oa) {
    s32 n;
    u32 t;
    *ox = 0;
    *oy = 0;
    *oa = c;
    n = D_01DE4348;
    p = (n >= 0) ? (n - (p * 5)) : (-n);
    if (p < 0) {
        p = 0;
    }
    p *= p + 1;
    switch (mode) {
    case 0:
        break;
    case 1:
        *oy = -p;
        break;
    case 2:
        *oy = p;
        break;
    case 3:
        *ox = -p;
        break;
    case 4:
        *ox = p;
        break;
    case 5:
        if (n >= 0) {
            *oa = ((0x28 - n) * c) / 40;
        } else {
            *oa = ((n + 0x28) * c) / 40;
        }
        break;
    case 6:
        if (n) {
            *oa = 0;
        } else {
            t = D_009BE680 % 96;
            if (t < 32) {
                *oa = 0;
            } else if (t < 64) {
                *oa = c;
            } else {
                *oa = (c * (96 - t)) >> 5;
            }
        }
        break;
    }
}
