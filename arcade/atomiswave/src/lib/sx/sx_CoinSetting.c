/*
 * sx_CoinSetting - the COIN SETTINGS page of the operator's menu.
 *
 * Matches KOF XI (0x8C0F9FE8, 5544 bytes). Every sx... name here is ours.
 *
 * The page has five layouts: free play, and four for normal play according to whether the
 * cabinet has player modes (the "mode" of the coin settings) and whether the chutes share
 * one setting or have one each. Changing anything drops the credits already paid.
 */
#include "sx_build.h"
typedef unsigned char  Uint8;
typedef signed char    Sint8;
typedef unsigned short Uint16;
typedef signed long    Sint32;
typedef unsigned long  Uint32;

void njPrintSize(Sint32 size);
void njPrintColor(Uint32 color);
void njPrintC(Sint32 loc, const char *str);
void njPrintD(Sint32 loc, Sint32 value, Sint32 digits);

/* one line of text on a menu page */
typedef struct {
    Uint16      size;
    Uint32      color;
    Sint32      loc;
    const char *str;
} SX_MENU_TEXT;

/* the operator's coin settings (sx_Credit) */
typedef struct {
    Uint8 type;         /* 1: free play */
    Uint8 mode;
    Uint8 unk_02;
    Uint8 chute[4];
    Uint8 rate[4];
    Uint8 bonus[4];
    Uint8 chuteType;
    Uint8 unk_10;       /* which chute types the game allows, one bit each */
} SX_SYSTEM_SETTING;

typedef struct {
    Uint8  setting;
    Uint16 fraction;
    Uint16 coins;
    Uint8  unk_06;
} SX_CREDIT_CHUTE;

typedef struct {
    Uint8  type;
    Uint8  flag[4];
    Uint8  unk_05;      /* 0: one setting for both chutes ("common"), 1: one each */
    Uint8  mode;
    Uint8  rate;
    Uint8  bonus;
    Uint16 total;
    Uint16 credit;
    Uint8  unk_0E;
    Uint8  unk_0F;
    SX_CREDIT_CHUTE chute[4];
} SX_CREDIT;

typedef struct {
    Uint8  unk_00;
    Uint8  unk_01;
    Uint8  modeOverride;
    Uint8  fraction[4];
    Uint8  credit;
    Uint32 coins[4];
    Uint32 total;
} SX_CREDIT_SAVE;

Sint32 sxSysGetScreenType(void);
Sint32 sxMenuCursor(Sint32 col, Sint32 row);
SX_SYSTEM_SETTING *sxSystemSettingGet(void);
void sxCreditGetSetting(SX_SYSTEM_SETTING *out);
void sxCreditGet(SX_CREDIT *out);
SX_CREDIT *sxCreditGetPtr(void);
void sxCreditSetType(Uint8 type);
void sxCreditSetMode(Uint8 mode);
void sxCreditSetUnk5(Uint8 value);
Sint32 sxCreditApply(Uint8 chute, Uint8 setting);
void sxBackupSaveSetting(Sint32 what);

extern SX_SYSTEM_SETTING sxSetting;
extern Uint8 sxCreditModeOverride;      /* sx_Credit: 1 or 2 forces the mode */
extern const Uint8 sxCreditRate[][3];       /* coins, credits, coins to continue */
extern const Uint8 sxCreditPair[][12];      /* second-chute settings allowed with each first */
extern const Uint8 sxCreditPairWide[][17];
extern const Uint8 sxCreditStep[18];

extern const SX_MENU_TEXT sxMenuFrameA[];
extern const Sint32 sxMenuFrameACount;
extern const SX_MENU_TEXT sxMenuFrameB[];
extern const Sint32 sxMenuFrameBCount;

#define LOCATION(x, y)  (((x) << 16) | (y))

const SX_MENU_TEXT sxCoinTextTitle[] = {
    { 16, 0xFF0000C0, LOCATION(4, 1), "COIN SETTINGS" },
};
const Sint32 sxCoinTextTitleCount = 1;
const SX_MENU_TEXT sxCoinTextNormal[] = {
    { 8, 0xFFC0C0C0, LOCATION(8, 6), "GAME MODE       NORMAL" },
    { 8, 0xFFC0C0C0, LOCATION(8, 7), "COIN CHUTE TYPE COMMON" },
    { 8, 0xFFC0C0C0, LOCATION(8, 11), "COIN CHUTE #A   SETTING #" },
    { 8, 0xFFC0C0C0, LOCATION(8, 14), "COIN CHUTE #B   SETTING #" },
    { 8, 0xFFC0C0C0, LOCATION(8, 21), "PRESET SITUATION" },
    { 8, 0xFFC0C0C0, LOCATION(8, 23), "SAVE&EXIT" },
};
const Sint32 sxCoinTextNormalCount = 6;
const SX_MENU_TEXT sxCoinTextRateA[] = {
    { 8, 0xFFC0C0C0, LOCATION(9, 12), "COIN   CREDIT   COIN CONTINUE" },
};
const Sint32 sxCoinTextRateACount = 1;
const SX_MENU_TEXT sxCoinTextRateANoCont[] = {
    { 8, 0xFFC0C0C0, LOCATION(9, 12), "COIN   CREDIT" },
};
const Sint32 sxCoinTextRateANoContCount = 1;
const SX_MENU_TEXT sxCoinTextRateB[] = {
    { 8, 0xFFC0C0C0, LOCATION(9, 15), "COIN   CREDIT   COIN CONTINUE" },
};
const Sint32 sxCoinTextRateBCount = 1;
const SX_MENU_TEXT sxCoinTextRateBNoCont[] = {
    { 8, 0xFFC0C0C0, LOCATION(9, 15), "COIN   CREDIT" },
};
const Sint32 sxCoinTextRateNoContCount = 1;
const SX_MENU_TEXT sxCoinTextAll[] = {
    { 8, 0xFFC0C0C0, LOCATION(8, 6), "GAME MODE       NORMAL" },
    { 8, 0xFFC0C0C0, LOCATION(8, 7), "COIN CHUTE TYPE INDIVIDUAL" },
    { 8, 0xFFC0C0C0, LOCATION(8, 8), "PLAYER MODE         " },
    { 8, 0xFFC0C0C0, LOCATION(8, 11), "COIN CHUTE ALL  SETTING #" },
    { 8, 0xFFC0C0C0, LOCATION(9, 12), "COIN   CREDIT   COIN CONTINUE" },
    { 8, 0xFFC0C0C0, LOCATION(8, 21), "PRESET SITUATION" },
    { 8, 0xFFC0C0C0, LOCATION(8, 23), "SAVE&EXIT" },
};
const Sint32 sxCoinTextAllCount = 7;
const SX_MENU_TEXT sxCoinTextAllNoCont[] = {
    { 8, 0xFFC0C0C0, LOCATION(8, 6), "GAME MODE       NORMAL" },
    { 8, 0xFFC0C0C0, LOCATION(8, 7), "COIN CHUTE TYPE INDIVIDUAL" },
    { 8, 0xFFC0C0C0, LOCATION(8, 8), "PLAYER MODE         " },
    { 8, 0xFFC0C0C0, LOCATION(8, 11), "COIN CHUTE ALL  SETTING #" },
    { 8, 0xFFC0C0C0, LOCATION(9, 12), "COIN   CREDIT" },
    { 8, 0xFFC0C0C0, LOCATION(8, 21), "PRESET SITUATION" },
    { 8, 0xFFC0C0C0, LOCATION(8, 23), "SAVE&EXIT" },
};
const Sint32 sxCoinTextAllNoContCount = 7;
const SX_MENU_TEXT sxCoinTextFree[] = {
    { 8, 0xFFC0C0C0, LOCATION(8, 6), "GAME MODE       FREE PLAY" },
    { 8, 0xFFC0C0C0, LOCATION(8, 23), "SAVE&EXIT" },
};
const Sint32 sxCoinTextFreeCount = 2;
const SX_MENU_TEXT sxCoinTextCommon[] = {
    { 8, 0xFFC0C0C0, LOCATION(25, 21), "NORMAL" },
};
const SX_MENU_TEXT sxCoinTextIndividual[] = {
    { 8, 0xFFC0C0C0, LOCATION(25, 21), "ADVANCE" },
};
const SX_MENU_TEXT sxCoinTextPlayers[] = {
    { 8, 0xFFC0C0C0, LOCATION(24, 8), "2PLAYERS" },
    { 8, 0xFFC0C0C0, LOCATION(24, 8), "4PLAYERS" },
    { 8, 0xFFC0C0C0, LOCATION(24, 8), "4PLAYERS 4CHUTE" },
};
const SX_MENU_TEXT sxCoinTextChutes0[] = {
    { 8, 0xFFC0C0C0, LOCATION(8, 14), "COIN CHUTE" },
    { 8, 0xFFC0C0C0, LOCATION(9, 15), "COIN CHUTE #A    1P" },
    { 8, 0xFFC0C0C0, LOCATION(9, 16), "COIN CHUTE #B    2P" },
};
const Sint32 sxCoinTextChutes0Count = 3;
const SX_MENU_TEXT sxCoinTextChutes1[] = {
    { 8, 0xFFC0C0C0, LOCATION(8, 14), "COIN CHUTE" },
    { 8, 0xFFC0C0C0, LOCATION(9, 15), "COIN CHUTE #A    1P 2P" },
    { 8, 0xFFC0C0C0, LOCATION(9, 16), "COIN CHUTE #B    3P 4P" },
};
const Sint32 sxCoinTextChutes1Count = 3;
const SX_MENU_TEXT sxCoinTextChutes2[] = {
    { 8, 0xFFC0C0C0, LOCATION(8, 14), "COIN CHUTE" },
    { 8, 0xFFC0C0C0, LOCATION(9, 15), "COIN CHUTE #A    1P" },
    { 8, 0xFFC0C0C0, LOCATION(9, 16), "COIN CHUTE #B    2P" },
    { 8, 0xFFC0C0C0, LOCATION(9, 17), "COIN CHUTE #C    3P" },
    { 8, 0xFFC0C0C0, LOCATION(9, 18), "COIN CHUTE #D    4P" },
};
const Sint32 sxCoinTextChutes2Count = 5;

static const char *const sxCoinSettingVer = "\nsx_CoinSetting Ver " SXV_COINSETTING "\n";

Uint32 sxCoinCursor = 0;
Uint8 sxCoinA = 0;
Uint8 sxCoinB = 0;
Uint8 sxCoinPreset = 1;
/* the screen rows the cursor stops on, for each layout of the page */
Sint32 sxCoinRowFree[2] = { 6, 23 };
Sint32 sxCoinRowCommon[7] = { 6, 7, 8, 12, 15, 21, 23 };
Sint32 sxCoinRowCommonMode[6] = { 6, 7, 8, 12, 21, 23 };
Sint32 sxCoinRowIndividual[7] = { 6, 7, 8, 12, 15, 21, 23 };
Sint32 sxCoinRowIndividualMode[6] = { 6, 7, 8, 12, 21, 23 };

SX_SYSTEM_SETTING sxCoinBefore;
Uint8 sxCoinStarted;
Uint8 sxCoinNoContinue;

static void sxCoinDraw(const SX_MENU_TEXT *text, Sint32 count);
static Uint8 sxCoinInputFree(void);
static Uint8 sxCoinInputCommon(void);
static Uint8 sxCoinInputCommonMode(void);
static Uint8 sxCoinInputIndividual(void);
static Uint8 sxCoinInputIndividualMode(void);
static Sint32 sxCoinSame(void);
static void sxCoinClearCredit(void);
static void sxCoinNextChuteType(void);

/* one frame of the page; returns 0 on SAVE&EXIT */
Sint32 sxCoinSettingExec(void)
{
    SX_SYSTEM_SETTING setting;
    SX_CREDIT credit;
    SX_SYSTEM_SETTING *set;
    Uint8 i;
    Uint8 unused1;
    Uint8 unused2;
    Uint8 ret;
    Sint32 unused3;
    Sint32 unused4;

    ret = 1;
    if (sxCoinStarted == 0) {
        sxCoinBefore = sxSetting;
        sxCoinStarted = 1;
        set = sxSystemSettingGet();
        sxCreditGetSetting(&setting);
        if (setting.mode == 0) {
            sxCreditGet(&credit);
            sxCoinA = credit.chute[0].setting;
            sxCoinB = credit.chute[1].setting;
            if (credit.unk_05 == 1) {
                if (sxCoinA >= 45 && sxCoinA <= 52) {
                    sxCoinPreset = sxCoinB;
                } else {
                    for (i = 0; i < 17; i++) {
                        if (sxCreditPairWide[sxCoinA][i] == sxCoinB) {
                            break;
                        }
                    }
                    if (sxCreditPairWide[sxCoinA][i] >= 52) {
                        sxCoinPreset = 0;
                    } else {
                        sxCoinPreset = i + 1;
                    }
                }
            } else {
                if (sxCoinA >= 45 && sxCoinA <= 49) {
                    sxCoinPreset = sxCoinB;
                } else {
                    for (i = 0; i < 12; i++) {
                        if (sxCreditPair[sxCoinA][i] == sxCoinB) {
                            break;
                        }
                    }
                    if (sxCreditPair[sxCoinA][i] >= 49) {
                        sxCoinPreset = 0;
                    } else {
                        sxCoinPreset = i + 1;
                    }
                }
            }
        }
    }
    sxCoinDraw(sxCoinTextTitle, sxCoinTextTitleCount);
    sxCoinDraw(sxMenuFrameA, sxMenuFrameACount);
    sxCoinDraw(sxMenuFrameB, sxMenuFrameBCount);
    sxCreditGetSetting(&setting);
    switch (setting.type) {
    case 1:
        sxCoinDraw(sxCoinTextFree, sxCoinTextFreeCount);
        ret = sxCoinInputFree();
        break;
    case 0:
        if (setting.mode != 0) {
            switch (setting.chuteType) {
            case 0:
                sxCoinDraw(&sxCoinTextPlayers[0], 1);
                break;
            case 1:
                sxCoinDraw(&sxCoinTextPlayers[1], 1);
                break;
            case 2:
                sxCoinDraw(&sxCoinTextPlayers[2], 1);
                break;
            default:
                break;
            }
        }
        sxCreditGet(&credit);
        sxCoinA = credit.chute[0].setting;
        sxCoinB = credit.chute[1].setting;
        if (credit.unk_05 != 0 && credit.unk_05 != 1) {
            sxCreditSetUnk5(0);
            credit.unk_05 = 0;
        }
        if (setting.mode == 0) {
            if (credit.unk_05 == 1) {
                ret = sxCoinInputIndividual();
                sxCoinDraw(sxCoinTextIndividual, sxCoinTextTitleCount);
            } else {
                ret = sxCoinInputCommon();
                sxCoinDraw(sxCoinTextCommon, sxCoinTextTitleCount);
            }
            sxCoinDraw(sxCoinTextNormal, sxCoinTextNormalCount);
            if (sxCoinA < 45) {
                if (sxCoinNoContinue == 0) {
                    sxCoinDraw(sxCoinTextRateA, sxCoinTextRateACount);
                } else {
                    sxCoinDraw(sxCoinTextRateANoCont, sxCoinTextRateNoContCount);
                }
            } else {
                sxCoinDraw(sxCoinTextRateANoCont, sxCoinTextRateNoContCount);
            }
            njPrintD(0x0008000C, sxCreditRate[sxCoinA][0], 1);
            njPrintD(0x000F000C, sxCreditRate[sxCoinA][1], 1);
            if (sxCoinA < 45) {
                if (sxCoinNoContinue == 0) {
                    njPrintD(0x0018000C, sxCreditRate[sxCoinA][2], 1);
                }
            }
            njPrintD(0x0021000B, sxCoinA, 2);
            if (sxCoinB < 45) {
                if (sxCoinNoContinue == 0) {
                    sxCoinDraw(sxCoinTextRateB, sxCoinTextRateBCount);
                } else {
                    sxCoinDraw(sxCoinTextRateBNoCont, sxCoinTextRateNoContCount);
                }
            } else {
                sxCoinDraw(sxCoinTextRateBNoCont, sxCoinTextRateNoContCount);
            }
            njPrintD(0x0008000F, sxCreditRate[sxCoinB][0], 1);
            njPrintD(0x000F000F, sxCreditRate[sxCoinB][1], 1);
            if (sxCoinB < 45) {
                if (sxCoinNoContinue == 0) {
                    njPrintD(0x0018000F, sxCreditRate[sxCoinB][2], 1);
                }
            }
            njPrintD(0x0021000E, sxCoinB, 2);
        } else {
            switch (setting.chuteType) {
            case 0:
                sxCoinDraw(sxCoinTextChutes0, sxCoinTextChutes0Count);
                break;
            case 1:
                sxCoinDraw(sxCoinTextChutes1, sxCoinTextChutes1Count);
                break;
            case 2:
                sxCoinDraw(sxCoinTextChutes2, sxCoinTextChutes2Count);
                break;
            default:
                break;
            }
            if (credit.unk_05 == 1) {
                ret = sxCoinInputIndividualMode();
                sxCoinDraw(sxCoinTextIndividual, sxCoinTextTitleCount);
            } else {
                ret = sxCoinInputCommonMode();
                sxCoinDraw(sxCoinTextCommon, sxCoinTextTitleCount);
            }
            if (sxCoinA < 45) {
                if (sxCoinNoContinue == 0) {
                    sxCoinDraw(sxCoinTextAll, sxCoinTextAllCount);
                    njPrintD(0x0008000C, sxCreditRate[sxCoinA][0], 1);
                    njPrintD(0x000F000C, sxCreditRate[sxCoinA][1], 1);
                    njPrintD(0x0018000C, sxCreditRate[sxCoinA][2], 1);
                    njPrintD(0x0021000B, sxCoinA, 2);
                } else {
                    sxCoinDraw(sxCoinTextAllNoCont, sxCoinTextAllNoContCount);
                    njPrintD(0x0008000C, sxCreditRate[sxCoinA][0], 1);
                    njPrintD(0x000F000C, sxCreditRate[sxCoinA][1], 1);
                    njPrintD(0x0021000B, sxCoinA, 2);
                }
            } else {
                sxCoinDraw(sxCoinTextAllNoCont, sxCoinTextAllNoContCount);
                njPrintD(0x0008000C, sxCreditRate[sxCoinA][0], 1);
                njPrintD(0x000F000C, sxCreditRate[sxCoinA][1], 1);
                njPrintD(0x0021000B, sxCoinA, 2);
            }
        }
        break;
    default:
        break;
    }
    return ret;
}

static void sxCoinDraw(const SX_MENU_TEXT *text, Sint32 count)
{
    Sint32 i;

    for (i = 0; i < count; i++) {
        njPrintSize(text[i].size * (Uint16)sxSysGetScreenType());
        njPrintColor(text[i].color);
        njPrintC(text[i].loc, text[i].str);
    }
}

static Uint8 sxCoinInputFree(void)
{
    Uint8 ret;

    ret = 1;
    switch (sxMenuCursor(6, sxCoinRowFree[sxCoinCursor])) {
    case 1:
        sxCoinCursor++;
        if (sxCoinCursor >= 2) {
            sxCoinCursor = 0;
        }
        break;
    case 2:
        if (sxCoinCursor == 0) {
            sxCreditSetType(0);
        } else if (sxCoinCursor == 1) {
            sxCoinCursor = 0;
            ret = 0;
            if (!sxCoinSame()) {
                sxCoinClearCredit();
            }
            sxCoinStarted = 0;
            sxBackupSaveSetting(0x120);
        }
        break;
    default:
        break;
    }
    return ret;
}

/* one setting for both chutes, cabinet without player modes */
static Uint8 sxCoinInputCommon(void)
{
    SX_CREDIT credit;
    Uint8 ret;
    Uint8 j;

    ret = 1;
    j = 0;
    switch (sxMenuCursor(6, sxCoinRowCommon[sxCoinCursor])) {
    case 1:
        if (sxCoinCursor == 1) {
            sxCoinCursor++;
        }
        sxCoinCursor++;
        if (sxCoinCursor >= 7) {
            sxCoinCursor = 0;
        }
        break;
    case 2:
        if (sxCoinCursor == 0) {
            sxCreditSetType(1);
        } else if (sxCoinCursor == 1) {
            if (sxCreditModeOverride != 1 && sxCreditModeOverride != 2) {
                sxCreditSetMode(1);
                sxCreditApply(0, sxCoinA);
                sxCoinPreset = 1;
            }
        } else if (sxCoinCursor == 2) {
            sxCoinNextChuteType();
        } else if (sxCoinCursor == 3) {
            if (sxCoinNoContinue == 0) {
                sxCoinA++;
                if (sxCoinA == 10) {
                    sxCoinA = 45;
                }
                if (sxCoinA > 49) {
                    sxCoinA = 0;
                }
            } else {
                while (1) {
                    if (sxCreditStep[j] == sxCoinA) {
                        break;
                    }
                    j++;
                    if (j >= 18) {
                        j = 0;
                        break;
                    }
                }
                j++;
                if (sxCreditStep[j] == 14) {
                    j = 9;
                }
                if (sxCreditStep[j] >= 50) {
                    j = 0;
                }
                sxCoinA = sxCreditStep[j];
            }
            sxCreditApply(0, sxCoinA);
            if (sxCoinA >= 45 && sxCoinA <= 49) {
                sxCreditApply(1, 0);
            } else {
                sxCreditApply(1, sxCreditPair[sxCoinA][0]);
            }
            sxCoinPreset = 1;
        } else if (sxCoinCursor == 4) {
            if (sxCoinA >= 45 && sxCoinA <= 49) {
                if (!sxCoinNoContinue) {
                    sxCoinPreset++;
                    if (sxCoinPreset == 10) {
                        sxCoinPreset = 45;
                    }
                    if (sxCoinPreset > 49) {
                        sxCoinPreset = 0;
                    }
                    sxCreditApply(1, sxCoinPreset);
                } else {
                    while (1) {
                        if (sxCreditStep[j] == sxCoinB) {
                            break;
                        }
                        j++;
                        if (j >= 18) {
                            j = 0;
                            break;
                        }
                    }
                    j++;
                    if (sxCreditStep[j] == 14) {
                        j = 9;
                    }
                    if (sxCreditStep[j] >= 50) {
                        j = 0;
                    }
                    sxCoinB = sxCreditStep[j];
                    sxCreditApply(1, sxCoinB);
                }
            } else {
                if (sxCreditPair[sxCoinA][sxCoinPreset] == 49) {
                    sxCreditApply(1, sxCreditPair[sxCoinA][sxCoinPreset]);
                    sxCoinPreset = 0;
                } else {
                    sxCreditApply(1, sxCreditPair[sxCoinA][sxCoinPreset]);
                    sxCoinPreset++;
                }
            }
        } else if (sxCoinCursor == 5) {
            sxCreditSetUnk5(1);
            sxCoinPreset = 1;
        } else if (sxCoinCursor == 6) {
            sxCoinCursor = 0;
            ret = 0;
            if (!sxCoinSame()) {
                sxCoinClearCredit();
            }
            sxCoinStarted = 0;
            sxBackupSaveSetting(0x120);
        }
        break;
    default:
        break;
    }
    return ret;
}

/* one setting for all chutes, cabinet with player modes */
static Uint8 sxCoinInputCommonMode(void)
{
    SX_CREDIT credit;
    Uint8 ret;
    Uint8 j;

    ret = 1;
    j = 0;
    switch (sxMenuCursor(6, sxCoinRowCommonMode[sxCoinCursor])) {
    case 1:
        sxCoinCursor++;
        if (sxCoinCursor >= 6) {
            sxCoinCursor = 0;
        }
        break;
    case 2:
        if (sxCoinCursor == 0) {
            sxCreditSetType(1);
        } else if (sxCoinCursor == 1) {
            if (sxCreditModeOverride != 1 && sxCreditModeOverride != 2) {
                sxCreditSetMode(0);
                sxCreditApply(0, sxCoinA);
                if (sxCoinA >= 45 && sxCoinA <= 49) {
                    sxCreditApply(1, 0);
                } else {
                    sxCreditApply(1, sxCreditPair[sxCoinA][0]);
                }
            }
        } else if (sxCoinCursor == 2) {
            sxCoinNextChuteType();
        } else if (sxCoinCursor == 3) {
            if (sxCoinNoContinue == 0) {
                sxCoinA++;
                if (sxCoinA == 10) {
                    sxCoinA = 45;
                }
                if (sxCoinA > 49) {
                    sxCoinA = 0;
                }
            } else {
                while (1) {
                    if (sxCreditStep[j] == sxCoinA) {
                        break;
                    }
                    j++;
                    if (j >= 18) {
                        j = 0;
                        break;
                    }
                }
                j++;
                if (sxCreditStep[j] == 14) {
                    j = 9;
                }
                if (sxCreditStep[j] >= 50) {
                    j = 0;
                }
                sxCoinA = sxCreditStep[j];
            }
            sxCreditApply(0, sxCoinA);
        } else if (sxCoinCursor == 4) {
            sxCreditSetUnk5(1);
        } else if (sxCoinCursor == 5) {
            sxCoinCursor = 0;
            ret = 0;
            if (!sxCoinSame()) {
                sxCoinClearCredit();
            }
            sxCoinStarted = 0;
            sxBackupSaveSetting(0x120);
        }
        break;
    default:
        break;
    }
    return ret;
}

/* a setting for each chute, cabinet without player modes */
static Uint8 sxCoinInputIndividual(void)
{
    SX_CREDIT credit;
    Uint8 ret;
    Uint8 j;

    ret = 1;
    j = 0;
    switch (sxMenuCursor(6, sxCoinRowIndividual[sxCoinCursor])) {
    case 1:
        if (sxCoinCursor == 1) {
            sxCoinCursor++;
        }
        sxCoinCursor++;
        if (sxCoinCursor >= 7) {
            sxCoinCursor = 0;
        }
        break;
    case 2:
        if (sxCoinCursor == 0) {
            sxCreditSetType(1);
        } else if (sxCoinCursor == 1) {
            if (sxCreditModeOverride != 1 && sxCreditModeOverride != 2) {
                sxCreditSetMode(1);
                sxCreditApply(0, sxCoinA);
                sxCoinPreset = 1;
            }
        } else if (sxCoinCursor == 2) {
            sxCoinNextChuteType();
        } else if (sxCoinCursor == 3) {
            if (sxCoinNoContinue == 0) {
                sxCoinA++;
                if (sxCoinA > 52) {
                    sxCoinA = 0;
                }
            } else {
                while (1) {
                    if (sxCreditStep[j] == sxCoinA) {
                        break;
                    }
                    j++;
                    if (j >= 18) {
                        j = 0;
                        break;
                    }
                }
                j++;
                if (j >= 17) {
                    j = 0;
                }
                sxCoinA = sxCreditStep[j];
            }
            sxCreditApply(0, sxCoinA);
            if (sxCoinA >= 45 && sxCoinA <= 52) {
                sxCreditApply(1, 0);
            } else {
                sxCreditApply(1, sxCreditPairWide[sxCoinA][0]);
            }
            sxCoinPreset = 1;
        } else if (sxCoinCursor == 4) {
            if (sxCoinA >= 45 && sxCoinA <= 52) {
                if (!sxCoinNoContinue) {
                    sxCoinPreset++;
                    if (sxCoinPreset > 52) {
                        sxCoinPreset = 0;
                    }
                    sxCreditApply(1, sxCoinPreset);
                } else {
                    while (1) {
                        if (sxCreditStep[j] == sxCoinB) {
                            break;
                        }
                        j++;
                        if (j >= 18) {
                            j = 0;
                            break;
                        }
                    }
                    j++;
                    if (j >= 17) {
                        j = 0;
                    }
                    sxCoinB = sxCreditStep[j];
                    sxCreditApply(1, sxCoinB);
                }
            } else {
                if (sxCreditPairWide[sxCoinA][sxCoinPreset] == 52) {
                    sxCreditApply(1, sxCreditPairWide[sxCoinA][sxCoinPreset]);
                    sxCoinPreset = 0;
                } else {
                    sxCreditApply(1, sxCreditPairWide[sxCoinA][sxCoinPreset]);
                    sxCoinPreset++;
                }
            }
        } else if (sxCoinCursor == 5) {
            sxCreditSetUnk5(0);
            sxCoinPreset = 1;
        } else if (sxCoinCursor == 6) {
            sxCoinCursor = 0;
            ret = 0;
            if (!sxCoinSame()) {
                sxCoinClearCredit();
            }
            sxCoinStarted = 0;
            sxBackupSaveSetting(0x120);
        }
        break;
    default:
        break;
    }
    return ret;
}

/* a setting for each chute, cabinet with player modes */
static Uint8 sxCoinInputIndividualMode(void)
{
    SX_CREDIT credit;
    Uint8 ret;
    Uint8 j;

    ret = 1;
    j = 0;
    switch (sxMenuCursor(6, sxCoinRowIndividualMode[sxCoinCursor])) {
    case 1:
        sxCoinCursor++;
        if (sxCoinCursor >= 6) {
            sxCoinCursor = 0;
        }
        break;
    case 2:
        if (sxCoinCursor == 0) {
            sxCreditSetType(1);
        } else if (sxCoinCursor == 1) {
            if (sxCreditModeOverride != 1 && sxCreditModeOverride != 2) {
                sxCreditSetMode(0);
                sxCreditApply(0, sxCoinA);
                if (sxCoinA >= 45 && sxCoinA <= 52) {
                    sxCreditApply(1, 0);
                } else {
                    sxCreditApply(1, sxCreditPairWide[sxCoinA][0]);
                }
            }
        } else if (sxCoinCursor == 2) {
            sxCoinNextChuteType();
        } else if (sxCoinCursor == 3) {
            if (sxCoinNoContinue == 0) {
                sxCoinA++;
                if (sxCoinA > 52) {
                    sxCoinA = 0;
                }
            } else {
                while (1) {
                    if (sxCreditStep[j] == sxCoinA) {
                        break;
                    }
                    j++;
                    if (j >= 18) {
                        j = 0;
                        break;
                    }
                }
                j++;
                if (j >= 17) {
                    j = 0;
                }
                sxCoinA = sxCreditStep[j];
            }
            sxCreditApply(0, sxCoinA);
        } else if (sxCoinCursor == 4) {
            sxCreditSetUnk5(0);
        } else if (sxCoinCursor == 5) {
            sxCoinCursor = 0;
            ret = 0;
            if (!sxCoinSame()) {
                sxCoinClearCredit();
            }
            sxCoinStarted = 0;
            sxBackupSaveSetting(0x120);
        }
        break;
    default:
        break;
    }
    return ret;
}

/* has anything changed since the page was opened? */
static Sint32 sxCoinSame(void)
{
    Uint8 unused;
    Uint8 i;

    if (sxCoinBefore.type != sxSetting.type) {
        return 0;
    }
    if (sxCoinBefore.mode != sxSetting.mode) {
        return 0;
    }
    if (sxCoinBefore.unk_02 != sxSetting.unk_02) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (sxCoinBefore.chute[i] != sxSetting.chute[i]) {
            return 0;
        }
        if (sxCoinBefore.rate[i] != sxSetting.rate[i]) {
            return 0;
        }
        if (sxCoinBefore.bonus[i] != sxSetting.bonus[i]) {
            return 0;
        }
    }
    return 1;
}

/* credits and part-paid coins are dropped when the settings change */
static void sxCoinClearCredit(void)
{
    Uint8 i;
    SX_CREDIT *credit;

    credit = sxCreditGetPtr();
    for (i = 0; i < 4; i++) {
        credit->chute[i].coins = 0;
    }
    credit->total = 0;
    credit->credit = 0;
}

/* the next chute type the game allows */
static void sxCoinNextChuteType(void)
{
    SX_SYSTEM_SETTING *set;

    set = sxSystemSettingGet();
    while (1) {
        set->chuteType++;
        if (set->chuteType > 2) {
            set->chuteType = 0;
        }
        if ((1 << set->chuteType) & set->unk_10) {
            break;
        }
    }
}

/* 1: the rates have no "coins to continue" column and step through a shorter list */
void sxCoinSettingSetNoContinue(Uint8 on)
{
    if (on != 0 && on != 1) {
        return;
    }
    sxCoinNoContinue = on;
    return;
}
