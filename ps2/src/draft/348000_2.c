/* 0x348000-0x348FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 on;
    s8 r[0x5F];
} Q_3480E0;
typedef struct {
    s32 on;
    s32 b;
    s8 name[32];
} R_348830;

extern Q_3480E0 *D_003D4060;
extern R_348830 *D_003D4068;
extern s32 D_003D64A0[];
extern s32 D_01DDEAB0;
extern s32 D_01DE4378;
extern s32 D_01DEDD90;
extern s32 D_01DEDDC0[];
extern s32 D_01DFBE80;
extern s32 D_01DFBE84;
extern s8 *D_003D40A0;
extern s8 *D_01DDEAB8;
extern s8 *D_01DDEAD0;
extern s8 D_003D4310[];
extern s8 D_003D4AA0[];
extern s8 D_003D58D0[];
extern s8 D_003D5900[];
extern s8 D_01DDFF04[];
extern s8 D_01DE1158[];
extern u8 D_009E94F0;
extern u8 D_009E94F8;
extern u8 D_01DFBEA8;
extern u8 D_01DFBEA9;
extern u8 D_01DFBEAA;
extern u8 D_01DFBEAB;
extern u8 game_mode;

extern s32 func_00156350(s8 *, s8 *);
extern s32 func_002099E0(s8 *, s32);
extern u16 func_001A3420(s32, s32, s32);
extern u8 func_00342A40(void *, u8, u16);
extern u8 func_00342AF0(s32, u8, u16);
extern void func_0014E3F0(s32, s32);
extern void func_00209AB0();
extern void func_002FEC10(void);
extern void func_002FF1F0(void);
extern void func_003433F0();
extern void func_00343580(void (*)(void));
extern void func_00343700(void (*)(void), void (*)(void));
extern void func_00346F30();
extern void func_003474F0(void);
extern void func_00347A30(void);
extern void func_00347E30(void);
extern void func_00347FB0(void);
extern void func_003480E0(void);
extern void func_00348250(void);
extern void func_00348340(void);
extern void func_00348550(void);
extern void func_00348590(void);
extern void func_003485E0();
extern void func_003486D0(void);
extern void func_00348740(void);
extern void func_003487C0(void);
extern void func_00348960(void);
extern void func_00348AF0(void);
extern void func_00348D40(void);
extern void func_00348D80(void);
extern void func_00348DF0(void);
extern void func_00349160(void);
extern void func_00349200(void);
extern void func_0034B120(void);
extern void func_0034B3E0(void);
extern void func_0034CD10(void);
extern void task_set_next(void (*)(void));

/* 0x3480E0 */
void func_003480E0(void) {
    u16 e = func_001A3420(3, 2, 0);
    D_01DE4378 = func_00342A40(D_003D4AA0, D_01DE4378, e);
    if (e & 0x4000) {
        func_0014E3F0(0x13E, 0);
        func_00343580(func_00347FB0);
    }
    if (e & 0x2000) {
        func_0014E3F0(0x126, 0);
        if (D_01DE4378 < 5) {
            if (D_003D4060[D_01DE4378].on != 'H') {
                D_01DFBE84 = 0;
                func_00343700(func_00348340, func_003474F0);
                D_01DFBE80 = D_01DE4378;
                func_00343580(func_00347A30);
            } else {
                func_00343580(func_00348250);
            }
        } else if (D_01DE4378 < 10) {
            if (D_003D4060[D_01DE4378 - 5].on == 'H') {
                func_00343580(func_00347E30);
            }
        } else {
            func_00343580(func_00347FB0);
        }
    }
}

/* 0x348550 */
void func_00348550(void) {
    func_002099E0((s8 *)func_003433F0, 0);
    func_00156350((s8 *)func_00209AB0, (s8 *)func_00348590);
}

/* 0x348590 */
void func_00348590(void) {
    D_01DDEAB8 = D_01DDFF04;
    D_01DDEAD0 = D_003D4310;
    D_003D40A0 = D_01DE1158;
    func_00156350((s8 *)func_00346F30, (s8 *)func_003485E0);
}

/* 0x3486D0 */
void func_003486D0(void) {
    s32 *z = (s32 *)(s32)D_01DEDDC0;
    D_01DDEAB0 = z[23];
    D_009E94F8 = z[24];
    D_009E94F0 = z[22];
    if (D_009E94F8 <= 0) {
        D_009E94F8 = 1;
    }
    if (D_009E94F8 >= 100) {
        D_009E94F8 = 99;
    }
    task_set_next(func_00348740);
}

/* 0x348960 */
void func_00348960(void) {
    u16 k = func_001A3420(3, 2, 0);
    s8 *t;
    u8 i = D_01DEDD90 + 4;
    t = D_003D58D0;
    if (D_003D4068[5].on) {
        t = D_003D5900;
    }
    D_01DEDD90 = func_00342A40(t, i, k) - 4;
    if (k & 0x4000) {
        func_0014E3F0(0x13E, 0);
        func_00343580(func_0034B120);
        return;
    }
    if (k & 0x2000) {
        if (D_01DEDD90 < 0) {
            func_0014E3F0(0x126, 0);
            if (D_01DEDD90 == (-4)) {
                func_00343580(func_00348D40);
            }
            if ((-3) == D_01DEDD90) {
                func_00343580(func_0034B3E0);
            }
            if (D_01DEDD90 == (-2)) {
                func_00343580(func_0034CD10);
            }
            if (D_01DEDD90 == (-1)) {
                func_00343580(func_0034B120);
            }
            return;
        }
        if ((*(D_01DEDD90 + D_003D4068)).on) {
            func_0014E3F0(0x126, 0);
            func_00343580(func_00348AF0);
        }
        return;
    }
}

/* 0x348DF0 */
void func_00348DF0(void) {
    u16 e = (u16)func_001A3420(3, 2, 0);
    if (D_01DFBEA9) {
        D_01DE4378 = func_00342AF0(7, D_01DE4378, e);
    } else {
        D_01DE4378 = D_003D64A0[func_00342AF0(7, D_01DE4378, e)];
    }
    if (e & 0x20) {
        switch (D_01DE4378) {
        case 0:
            func_0014E3F0(0x125, 0);
            D_01DFBEA9 = D_01DFBEA9 == 2 ? 0 : D_01DFBEA9 + 1;
            break;
        case 1:
            func_0014E3F0(0x125, 0);
            D_01DFBEA8 = D_01DFBEA8 == 4 ? 0 : D_01DFBEA8 + 1;
            break;
        case 2:
            func_0014E3F0(0x125, 0);
            D_01DFBEAA = D_01DFBEAA == 2 ? 0 : D_01DFBEAA + 1;
            break;
        case 3:
            func_0014E3F0(0x125, 0);
            D_01DFBEAB = D_01DFBEAB == 3 ? 0 : D_01DFBEAB + 1;
            break;
        }
    } else if (e & 0x80) {
        switch (D_01DE4378) {
        case 0:
            func_0014E3F0(0x125, 0);
            D_01DFBEA9 = D_01DFBEA9 == 0 ? 2 : D_01DFBEA9 - 1;
            break;
        case 1:
            func_0014E3F0(0x125, 0);
            D_01DFBEA8 = D_01DFBEA8 == 0 ? 4 : D_01DFBEA8 - 1;
            break;
        case 2:
            func_0014E3F0(0x125, 0);
            D_01DFBEAA = D_01DFBEAA == 0 ? 2 : D_01DFBEAA - 1;
            break;
        case 3:
            func_0014E3F0(0x125, 0);
            D_01DFBEAB = D_01DFBEAB == 0 ? 3 : D_01DFBEAB - 1;
            break;
        }
    }
    if (e & 0x4000) {
        func_0014E3F0(0x13E, 0);
        func_00343580(func_003487C0);
    } else if (e & 0x2000) {
        switch (D_01DE4378) {
        case 4:
            func_0014E3F0(0x126, 0);
            func_00343580(func_00349200);
            break;
        case 5:
            func_0014E3F0(0x126, 0);
            game_mode = 15;
            func_00343700(func_002FEC10, func_00348D80);
            func_00343580(func_00349160);
            break;
        case 6:
            func_0014E3F0(0x126, 0);
            game_mode = 15;
            func_00343700(func_002FF1F0, func_00348D80);
            func_00343580(func_00349160);
            break;
        }
    }
}
