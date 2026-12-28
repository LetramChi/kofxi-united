/* 0x19F000-0x19FFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern f32 D_009BD5A0[];
extern s32 D_009BD588;
extern s32 g_network_state;
extern s32 D_01DFBEEC;
extern s32 D_01DFBEF0;
extern s8 g_stage_number;
extern u16 scene_as2;
extern u16 scene;
extern u8 sides_in_play;
extern u8 D_009CB275[];
extern u8 g_player_side;
extern u8 game_mode_as2;
extern u8 game_mode;

extern f32 game_cosf(f32);
extern f32 game_sinf(f32);
extern f32 random_table_next(void);
extern f32 njCos(s32);
extern f32 njRandom(void);
extern f32 njRoundOff(f32);
extern f32 njRoundUp(f32);
extern f32 njSin(s32);
extern s32 func_0019F6C0(void);
extern s32 damage_by_mode_level(s32, s8);
extern s32 damage_in_challenge(s32, s32);
extern s32 rand(void);
extern s32 sxCreditIsReady(void);
extern s32 syTmrDiffCount(s32, s32);
extern s32 syTmrGetCount(void);
extern s32 syTmrMicroToCount(u32);
extern s64 game_udivdi3(s64, s64);
extern s64 timer_bus_clock(void);
extern s8 *memcpy(s8 *, s8 *, s32);
extern s8 *memset(s8 *, s32, s32);
extern u32 network_level_handicap(s32);
extern u32 syTmrCountToMicro(s32);
extern void random_table_make(void);
extern void func_0019F2A0(void);
extern void func_0019F2C0(void);
extern void func_0019F390(void);
extern void func_0019F3E0(void);
extern void func_0019F450(void);
extern void func_0019F560(void);
extern void colors_copy(s8 *, s8 *, s32);
extern void func_0019F6F0(void);
extern void func_0019F700(void);
extern void func_0019F710(void);
extern void func_0019F740(void);
extern void func_0019F770(void);
extern void gdFsOpen(void);
extern void gdFsRead(void);
extern void gdFsSeek(void);
extern void njCalcTexture(void);
extern void njColorBlendingMode(void);
extern void njDrawLine2DExSetList(void);
extern void njDrawLine2DExSetStrip(void);
extern void njDrawLine3DExSetList(void);
extern void njDrawLine3DExSetStrip(void);
extern void njDrawLineExEnd(void);
extern void njDrawLineExStart(void);
extern void njDrawPolygon(void);
extern void njDrawPolygon3DEx(void);
extern void njDrawPolygon3DExEnd(void);
extern void njDrawPolygon3DExSetData(void);
extern void njDrawPolygon3DExStart(void);
extern void njExecuteFade(void);
extern void njFadeDisable(void);
extern void njFadeEnable(void);
extern void njPopMatrixEx(void);
extern void njPrint(s8 *, u8, ...);
extern void njPushMatrixEx(void);
extern void njReleaseTexture(void);
extern void njSetPaletteBankNum(void);
extern void njSetPaletteData(void);
extern void njSetPaletteMode(void);
extern void njSetTexture(void);
extern void njSetTextureInfo(void);
extern void njSetTextureName(void);
extern void njSetTextureNum(void);
extern void njTextureFilterMode(void);
extern void njTranslate(void);
extern void nuLoadPaletteFile(void);
extern void nuLoadTexture(void);
extern void nuLoadTextureReq(void);
extern void nuLoadTextureReqStop(void);
extern void sdShotPlay(void);
extern void sdShotSetDrctLev(void);
extern void sdShotSetVol(void);
extern void sxCreditGetInfo(void);
extern void sxSramUtlSave(void);
extern void sxSysStop(void);
extern void syMemCopy(s8 *, s8 *, s32);
extern void syMemSet(s8 *, s32, s32);
extern void syMemSet2(s8 *, s32, s32);
extern void syMemSet32(s8 *, s32, s32);
extern void syMemSet4(s8 *, s32, s32);

/* 0x19F060 */
f32 njCos(s32 a) {
    return game_cosf(9.58685704972595e-05 * a);
}

/* 0x19F0C0 */
f32 njSin(s32 a) {
    return game_sinf(9.58685704972595e-05 * a);
}

/* 0x19F120 */
f32 njRandom(void) {
    return (f32)(rand() % 1000000) / 1000000.0;
}

/* 0x19F180 */
void random_table_make(void) {
    s32 i;
    for (i = 0; i < 0x100; i++) {
        D_009BD5A0[i] = njRandom();
    }
    D_009BD588 = 0;
}

/* 0x19F1E0 */
f32 random_table_next(void) {
    if (D_009BD588 == 255) {
        D_009BD588 = 0;
    }
    return D_009BD5A0[D_009BD588++];
}

/* 0x19F270 */
void gdFsOpen(void) {
    *(s32 *)1 = 1;
}

/* 0x19F280 */
void gdFsSeek(void) {
}

/* 0x19F290 */
void njTextureFilterMode(void) {
}

/* 0x19F2A0 */
void func_0019F2A0(void) {
}

/* 0x19F2B0 */
void njColorBlendingMode(void) {
}

/* 0x19F2C0 */
void func_0019F2C0(void) {
}

/* 0x19F2D0 */
void njPushMatrixEx(void) {
}

/* 0x19F2E0 */
void njPopMatrixEx(void) {
}

/* 0x19F2F0 */
void njTranslate(void) {
}

/* 0x19F300 */
void njReleaseTexture(void) {
}

/* 0x19F310 */
void njSetPaletteBankNum(void) {
}

/* 0x19F320 */
void njSetPaletteData(void) {
}

/* 0x19F330 */
void njSetPaletteMode(void) {
}

/* 0x19F340 */
void njSetTexture(void) {
}

/* 0x19F350 */
void njSetTextureInfo(void) {
}

/* 0x19F360 */
void njSetTextureName(void) {
}

/* 0x19F370 */
void njSetTextureNum(void) {
}

/* 0x19F380 */
void njCalcTexture(void) {
}

/* 0x19F390 */
void func_0019F390(void) {
}

/* 0x19F3A0 */
void njDrawPolygon(void) {
}

/* 0x19F3B0 */
void njDrawLineExStart(void) {
}

/* 0x19F3C0 */
void njDrawLine2DExSetStrip(void) {
}

/* 0x19F3D0 */
void njDrawLineExEnd(void) {
}

/* 0x19F3E0 */
void func_0019F3E0(void) {
}

/* 0x19F3F0 */
void njDrawPolygon3DEx(void) {
}

/* 0x19F400 */
void njDrawPolygon3DExSetData(void) {
}

/* 0x19F410 */
void njDrawLine3DExSetStrip(void) {
}

/* 0x19F420 */
void njDrawPolygon3DExEnd(void) {
}

/* 0x19F430 */
void njDrawPolygon3DExStart(void) {
}

/* 0x19F440 */
void njDrawLine3DExSetList(void) {
}

/* 0x19F450 */
void func_0019F450(void) {
}

/* 0x19F460 */
void njDrawLine2DExSetList(void) {
}

/* 0x19F470 */
f32 njRoundUp(f32 x) {
    s32 n;
    if (x >= 0.0f) {
        n = x;
        if ((f32)n != x) {
            n++;
        }
    } else {
        n = x;
        if ((f32)n != x) {
            n--;
        }
    }
    return n;
}

/* 0x19F4D0 */
f32 njRoundOff(f32 x) {
    return (s32)x;
}

/* 0x19F4E0 */
void njExecuteFade(void) {
}

/* 0x19F4F0 */
void njFadeDisable(void) {
}

/* 0x19F500 */
void njFadeEnable(void) {
}

/* 0x19F510 */
void njPrint(s8 *s, u8 n, ...) {
}

/* 0x19F540 */
void nuLoadTextureReqStop(void) {
}

/* 0x19F550 */
void nuLoadTextureReq(void) {
}

/* 0x19F560 */
void func_0019F560(void) {
}

/* 0x19F570 */
void gdFsRead(void) {
}

/* 0x19F580 */
void syMemCopy(s8 *arg0, s8 *arg1, s32 arg2) {
    memcpy(arg0, arg1, arg2);
}

/* 0x19F590 */
void syMemSet(s8 *arg0, s32 arg1, s32 arg2) {
    memset(arg0, arg1 & 0xFF, arg2);
}

/* 0x19F5A0 */
void syMemSet2(s8 *arg0, s32 arg1, s32 arg2) {
    memset(arg0, arg1 & 0xFFFF, arg2 * 2);
}

/* 0x19F5B0 */
void syMemSet4(s8 *arg0, s32 arg1, s32 arg2) {
    memset(arg0, arg1, arg2 * 4);
}

/* 0x19F5C0 */
void syMemSet32(s8 *arg0, s32 arg1, s32 arg2) {
    memset(arg0, arg1, arg2 << 5);
}

/* 0x19F5D0 */
u32 syTmrCountToMicro(s32 arg0) {
    return (u32)(arg0 * 0x64) >> 7;
}

/* 0x19F5F0 */
s32 syTmrDiffCount(s32 arg0, s32 arg1) {
    return arg1 - arg0;
}

/* 0x19F600 */
s32 syTmrGetCount(void) {
    return (((u32)game_udivdi3(timer_bus_clock() * 1000000, 147456000)) * 100) >> 7;
}

/* 0x19F660 */
s32 syTmrMicroToCount(u32 arg0) {
    return (arg0 << 7) / 100;
}

/* 0x19F680 */
void colors_copy(s8 *arg0, s8 *arg1, s32 arg2) {
    memcpy(arg0, arg1, arg2 * 2);
}

/* 0x19F690 */
void sdShotPlay(void) {
}

/* 0x19F6A0 */
void sdShotSetDrctLev(void) {
}

/* 0x19F6B0 */
void sdShotSetVol(void) {
}

/* 0x19F6C0 */
s32 func_0019F6C0(void) {
    return 0;
}

/* 0x19F6D0 */
s32 sxCreditIsReady(void) {
    return 1;
}

/* 0x19F6E0 */
void sxCreditGetInfo(void) {
}

/* 0x19F6F0 */
void func_0019F6F0(void) {
}

/* 0x19F700 */
void func_0019F700(void) {
}

/* 0x19F710 */
void func_0019F710(void) {
}

/* 0x19F720 */
void sxSramUtlSave(void) {
}

/* 0x19F730 */
void sxSysStop(void) {
}

/* 0x19F740 */
void func_0019F740(void) {
}

/* 0x19F750 */
void nuLoadPaletteFile(void) {
}

/* 0x19F760 */
void nuLoadTexture(void) {
}

/* 0x19F770 */
void func_0019F770(void) {
}

/* 0x19F780 */
s32 damage_by_mode_level(s32 n, s8 side) {
    s32 k;
    if (((s16)n) > 0) {
        return n;
    }
    if ((game_mode_as2 == 6) || (game_mode_as2 == 14)) {
        if (sides_in_play & (1 << side)) {
            return n;
        }
        k = g_stage_number / 16;
        if (k > 3) {
            k = 3;
        }
        switch (k) {
        case 0:
            n = (s16)(n * 2);
            break;
        case 1:
            n *= 1.5;
            n = (s16)n;
            break;
        case 2:
            n *= 1.2;
            n = (s16)n;
            break;
        case 3:
            break;
        case 4:
            n *= 0.875;
            n = (s16)n;
            break;
        case 5:
            n *= 0.75;
            n = (s16)n;
            break;
        case 6:
            n *= 0.625;
            n = (s16)n;
            break;
        case 7:
            n = (s16)(n / 2);
            break;
        }
        if (((s16)n) >= 0) {
            n = -1;
        }
        return n;
    }
    if (game_mode_as2 == 7) {
        if ((side == (g_player_side ^ 1)) && (D_01DFBEF0 > 0)) {
            n = (s16)(n / ((s16)D_01DFBEF0));
        }
        return n;
    }
    if (game_mode_as2 == 13) {
        switch (network_level_handicap(side)) {
        case 0:
            n = (s16)(n * 2);
            break;
        case 1:
            n *= 1.5;
            n = (s16)n;
            break;
        case 2:
            n *= 1.2;
            n = (s16)n;
            break;
        case 3:
            break;
        case 4:
            n *= 0.875;
            n = (s16)n;
            break;
        case 5:
            n *= 0.75;
            n = (s16)n;
            break;
        case 6:
            n *= 0.625;
            n = (s16)n;
            break;
        case 7:
            n = (s16)(n / 2);
            break;
        }
        if (((s16)n) >= 0) {
            n = -1;
        }
        return n;
    }
    if ((g_network_state & 0xFF000000) || (((u32)(game_mode_as2 - 6)) < 3)) {
        return n;
    }
    if ((scene_as2 & 0xFF00) == 0x100) {
        return n;
    }
    switch (D_009CB275[side]) {
    case 0:
        n = (s16)(n * 2);
        break;
    case 1:
        n *= 1.5;
        n = (s16)n;
        break;
    case 2:
        n *= 1.2;
        n = (s16)n;
        break;
    case 3:
        break;
    case 4:
        n *= 0.875;
        n = (s16)n;
        break;
    case 5:
        n *= 0.75;
        n = (s16)n;
        break;
    case 6:
        n *= 0.625;
        n = (s16)n;
        break;
    case 7:
        n = (s16)(n / 2);
        break;
    }
    if (((s16)n) >= 0) {
        n = -1;
    }
    return n;
}

/* 0x19FD20 */
s32 damage_in_challenge(s32 arg0, s32 arg1) {
    if (((s16)arg0) < 0) {
        return arg0;
    }
    if (game_mode != 7) {
        return arg0;
    }
    if (((arg1 & 0xC) >> 2) != g_player_side) {
        return arg0;
    }
    if ((scene & 0xFF00) == 0x100) {
        return arg0;
    }
    if (D_01DFBEEC > 0) {
        arg0 = (s16)(arg0 * ((s16)D_01DFBEEC));
    }
    return arg0;
}
