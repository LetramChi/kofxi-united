/* 0x353000-0x353FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[2];
    s8 ED2;
    u8 b;
    f32 ED4;
    u8 ED8;
    u8 ED9;
    u8 EDA;
    u8 EDB;
    s32 EDC;
    s32 EE0;
    s32 EE4;
    s32 EE8;
    s32 EEC;
    s32 EF0;
    s32 EF4;
    s32 EF8;
    u8 EFC;
    s8 c[3];
    u8 F00;
    s8 d;
    s16 F02;
    u8 e[6];
    s16 F0A;
    s16 F0C[2];
    s8 f[4];
    u8 F14;
    s8 F15;
    u8 F16;
} M_353F20;

extern M_353F20 D_01DFBED0;
extern f32 D_01DFBF28;
extern s16 D_01DFBF02;
extern s32 D_01DFBED4;
extern s32 D_01DFBEDC;
extern s32 D_01DFBEE0;
extern s32 D_01DFBEE4;
extern s32 D_01DFBEE8;
extern s32 D_01DFBEEC;
extern s32 D_01DFBEF0;
extern s32 D_01DFBEF4;
extern s32 D_01DFBEF8;
extern s8 D_01DFBED1;
extern s8 D_01DFBED2;
extern s8 D_01DFBED8;
extern s8 D_01DFBED9;
extern s8 D_01DFBEDA;
extern s8 D_01DFBEDB;
extern s8 D_01DFBF14;
extern u16 D_009E9718;
extern u16 save_challenges_all;
extern u8 D_009BDA58;
extern u8 D_009BDA59;
extern u8 D_009BDAE0;
extern u8 D_009E9738;
extern u8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 game_mode;
extern u8 save_challenges;

extern s32 func_0012EFA0(s8 *, s32, s32);
extern s32 func_00353C00(void);
extern s32 func_00353F20(void *);
extern s32 func_00357EC0(s32);
extern s8 *func_0018A040(s32);
extern void func_0014D1F0(void);
extern void func_00155A10(void);
extern void func_00155CA0(void *);
extern void func_00155DA0(void (*)(void), void *);
extern void func_00156350(void (*)(void), void (*)(void));
extern void func_001A0430(void);
extern void func_001A0530(s32);
extern void func_001A0910(void);
extern void func_001A0B80(s32);
extern void func_001A1C70(void);
extern void func_001A4B00(void);
extern void func_002FF690(void);
extern void func_00302F50(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032C7D0(void);
extern void func_0033A5F0(void);
extern void func_00352210(void);
extern void func_003530F0(void *);
extern void func_00353470(void);
extern void func_00353C40(void);
extern void func_00353CE0(void);
extern void func_00353EC0(void);
extern void func_00353FC0(void);
extern void func_003540B0(void);
extern void func_00358030(void);
extern void njSetBackColor(s32, u16, u16);
extern void task_set(void (*)(void));

/* 0x3530F0 */
void func_003530F0(void *t) {
    s32 w;
    s32 h;
    s32 yy;
    s32 x;
    s32 y;
    f32 k;
    if (D_01DDE818 != 1 || D_009E9738 == 0) {
        func_00155CA0(t);
        return;
    }
    if (D_01DFBF28 >= 0.05f) {
        D_01DFBF28 = D_01DFBF28 - 0.05f;
    } else {
        D_01DDE810 = 2;
        D_01DFBF28 = 0;
    }
    k = 1.0f - D_01DFBF28;
    h = 192.0f * k;
    w = 512.0f * k;
    y = 0xF0 - w / 2;
    yy = y - 16;
    x = 0x140 - h / 2;
    func_00302F50(x, yy, -0x57CD, h, w, 0x20, 0, 0xC0, 0x200, 0xD0, 0, 0, 0x5A);
    func_00302F50(x, yy, -0x57CD, h, w, 0x20, 0, 0xC0, 0x200, 0xFF, 0, 1, 0x5A);
}

/* 0x353470 */
void func_00353470(void) {
    D_01DFBED1 = 0;
    D_01DFBED2 = 0;
    D_01DFBEDB = 0;
    D_01DFBED8 = 0;
    D_01DFBED9 = 0;
    D_01DFBED4 = 0;
    D_01DFBEDA = 0;
    D_01DFBEDC = 0;
    D_01DFBEE0 = 0;
    D_01DFBEE4 = 0;
    D_01DFBEE8 = 0;
    D_01DFBEEC = 0;
    D_01DFBEF0 = 0;
    D_01DFBEF4 = 0;
    D_01DFBEF8 = 0;
    D_01DFBF02 = 0;
    D_01DFBF14 = 0;
}

/* 0x353C00 */
s32 func_00353C00(void) {
    s32 var_a0;
    u8 *var_v1;

    var_a0 = 0;
    var_v1 = &save_challenges;
loop_1:
    if (*var_v1 == 0) {
        return 0;
    }
    var_a0 += 1;
    var_v1 += 1;
    if (var_a0 >= 0x28) {
        return 1;
    }
    goto loop_1;
    return 0;
}

/* 0x353C40 */
void func_00353C40(void) {
    if ((s32)save_challenges_all >= 0x64) {
        func_00357EC0(0x2000);
    }
    if ((s32)save_challenges_all >= 0x96) {
        func_00357EC0(0x80);
    }
    if ((s32)save_challenges_all >= 0xC8) {
        func_00357EC0(0x20);
        func_00357EC0(0x40);
        func_00357EC0(0x100);
        func_00357EC0(0x800);
        func_00357EC0(0x1000);
        func_00357EC0(0x200);
        func_00357EC0(0x400);
    }
}

/* 0x353EC0 */
void func_00353EC0(void) {
    s8 *temp_v0;
    s8 *temp_v0_2;

    temp_v0 = func_0018A040(0);
    FIELD(temp_v0, s32, 0x49C) = (s32)(FIELD(temp_v0, s32, 0x49C) | 0x1FF);
    func_0012EFA0(temp_v0 + 0x28C, 0, 0x28);
    temp_v0_2 = func_0018A040(1);
    FIELD(temp_v0_2, s32, 0x49C) = (s32)(FIELD(temp_v0_2, s32, 0x49C) | 0x1FF);
    func_0012EFA0(temp_v0_2 + 0x28C, 0, 0x28);
}

/* 0x353F20 */
s32 func_00353F20(void *t) {
    s8 w5039 = 0;
    if (D_01DFBED0.EDB & 3) {
        func_00352210();
        func_00155DA0(func_00353CE0, t);
        njSetBackColor(w5039 = w5039, w5039, w5039 = w5039);
        return 1;
    }
    if (D_01DFBED0.ED8 != w5039) {
        if (D_01DFBED0.EDA == w5039) {
            func_00352210();
            func_00155DA0(func_00353CE0, t);
            return 1;
        }
        return w5039;
    }
    return w5039;
}

/* 0x353FC0 */
void func_00353FC0(void) {
    func_00155A10();
    func_0014D1F0();
    func_001A1C70();
    func_001A4B00();
    func_0032C7D0();
    func_001A0910();
    func_001A0430();
    func_0033A5F0();
    D_009BDAE0 |= 2;
    D_009BDA58 = 0;
    D_009BDA59 = 0;
    func_001A1C70();
    func_001A4B00();
    func_0032C7D0();
    func_001A0B80(0);
    func_001A0B80(1);
    func_001A0530(0x202);
    game_mode = 7;
    if (D_009E9718) {
        task_set(func_00358030);
    } else {
        func_00156350(func_002FF690, func_003540B0);
    }
}
