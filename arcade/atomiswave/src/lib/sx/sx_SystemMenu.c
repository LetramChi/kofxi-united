/*
 * sx_SystemMenu - the first page of the operator's menu, and what every page shares:
 * drawing lines of text, the cursor, the clock and reading the TEST and SERVICE switches.
 *
 * Matches KOF XI (0x8C0F9398, 2786 bytes). Every sx... name here is ours.
 */
#include "sx_build.h"
typedef unsigned char  Uint8;
typedef signed char    Sint8;
typedef unsigned short Uint16;
typedef signed short   Sint16;
typedef signed long    Sint32;
typedef unsigned long  Uint32;
typedef float          Float;

#include <stdarg.h>

typedef struct {
    Float  x;
    Float  y;
    Float  z;
    Uint32 col;
} NJS_POLYGON_VTX;

typedef struct {
    Uint16 year;
    Uint8  month;
    Uint8  day;
    Uint8  hour;
    Uint8  minute;
    Uint8  second;
    Uint8  dayofweek;
} SYS_RTC_DATE;

void njPrintSize(Sint32 size);
void njPrintColor(Uint32 color);
void njPrintC(Sint32 loc, const char *str);
void njPrintD(Sint32 loc, Sint32 value, Sint32 digits);
void njDrawPolygon(NJS_POLYGON_VTX *v, Sint32 count, Sint32 trans);
void njSetBackColor(Uint32 a, Uint32 b, Uint32 c);
Sint32 syRtcGetDate(SYS_RTC_DATE *date);

typedef struct {
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
} SX_BUTTONS;

typedef struct {
    SX_BUTTONS btn;
    Sint16 x1;
    Sint16 y1;
    Sint16 x2;
    Sint16 y2;
} SX_INPUT_PLAYER;

typedef struct {
    Uint8  meter;
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
} SX_INPUT_SYSTEM;

SX_INPUT_SYSTEM *sxInputGetSystem(void);
SX_INPUT_PLAYER *sxInputGetPlayer(Sint32 no);
Sint8 sxSysGetScreenType(void);

/* one line of text on a menu page */
typedef struct {
    Uint16      size;
    Uint32      color;
    Sint32      loc;
    const char *str;
} SX_MENU_TEXT;

#define LOCATION(x, y)  (((x) << 16) | (y))

const SX_MENU_TEXT sxMenuFrameA[] = {
    { 8, 0xFFC0C0C0, LOCATION(8, 25), "SELECT WITH      SWITCH" },
    { 8, 0xFFC00000, LOCATION(20, 25), "TEST" },
};
const Sint32 sxMenuFrameACount = 2;
const SX_MENU_TEXT sxMenuFrameB[] = {
    { 8, 0xFFC0C0C0, LOCATION(6, 27), "PUSH         SWITCH TO ENTER" },
    { 8, 0xFFC00000, LOCATION(11, 27), "SERVICE" },
};
const Sint32 sxMenuFrameBCount = 2;
const SX_MENU_TEXT sxMenuExitText[] = {
    { 8, 0xFFC0C0C0, LOCATION(7, 27), "PUSH         SWITCH TO EXIT" },
    { 8, 0xFFC00000, LOCATION(12, 27), "SERVICE" },
};
const Sint32 sxMenuExitTextCount = 2;
const SX_MENU_TEXT sxMenuHoldText[] = {
    { 8, 0xFFC0C0C0, LOCATION(8, 27), "AND PUSH         SWITCH" },
    { 8, 0xFFC00000, LOCATION(17, 27), "SERVICE" },
};
const Sint32 sxMenuHoldTextCount = 2;
const SX_MENU_TEXT sxMenuPlayText[] = {
    { 8, 0xFFC0C0C0, LOCATION(7, 27), "PUSH         SWITCH TO PLAY" },
    { 8, 0xFFC00000, LOCATION(12, 27), "SERVICE" },
};
const Sint32 sxMenuPlayTextCount = 2;
const SX_MENU_TEXT sxMenuItem[] = {
    { 16, 0xFFC00000, LOCATION(5, 1), "SYSTEM MENU" },
    { 8, 0xFFC0C0C0, LOCATION(14, 6), "TEST MODE" },
    { 8, 0xFFC0C0C0, LOCATION(14, 8), "COIN SETTINGS" },
    { 8, 0xFFC0C0C0, LOCATION(14, 10), "CONFIGURATION" },
    { 8, 0xFFC0C0C0, LOCATION(14, 12), "BOOKKEEPING" },
    { 8, 0xFFC0C0C0, LOCATION(14, 14), "BACKUP CLEAR" },
    { 8, 0xFFC0C0C0, LOCATION(14, 16), "NETWORK SETTINGS" },
    { 8, 0xFFC0C0C0, LOCATION(14, 18), "EXIT" },
};
const Sint32 sxMenuItemCount = 8;
const SX_MENU_TEXT sxMenuItemOff[] = {
    { 16, 0xFFC00000, LOCATION(5, 1), "SYSTEM MENU" },
    { 8, 0xFF606060, LOCATION(14, 6), "TEST MODE" },
    { 8, 0xFF606060, LOCATION(14, 8), "COIN SETTINGS" },
    { 8, 0xFF606060, LOCATION(14, 10), "CONFIGURATION" },
    { 8, 0xFF606060, LOCATION(14, 12), "BOOKKEEPING" },
    { 8, 0xFF606060, LOCATION(14, 14), "BACKUP CLEAR" },
    { 8, 0xFF606060, LOCATION(14, 16), "NETWORK SETTINGS" },
    { 8, 0xFFC0C0C0, LOCATION(14, 18), "EXIT" },
};
const Sint32 sxMenuItemOffCount = 8;

static const char *const sxMenuVer = "\nsx_SystemMenu Ver " SXV_SYSTEMMENU "\n";


Sint32 sxTestMenuExec(void);
Sint32 sxCoinSettingExec(void);
Sint32 sxConfigMenuExec(void);
Sint32 sxBookkeepingExec(void);
Sint32 sxClearMenuExec(void);
Sint32 sxMenuCallUser(void);

Uint32 sxMenuKeyNext = 0;
Uint32 sxMenuKeyEnter = 0;
Sint32 sxMenuEnableDefault[6] = { 1, 1, 1, 1, 1, 0 };     /* not used by the code */
/* the pages of the menu, in the order of its items; NETWORK SETTINGS is the game's own */
Sint32 (*sxMenuPageFunc[7])(void) = {
    sxTestMenuExec, sxCoinSettingExec, sxConfigMenuExec, sxBookkeepingExec, sxClearMenuExec,
    sxMenuCallUser, 0
};
Sint32 sxMenuEnable[6] = { 1, 1, 1, 1, 1, 0 };
Uint32 sxMenuCursorPos = 0;
Sint32 sxMenuPage = 0;
Uint32 sxMenuHold = 0;
Uint32 sxMenuRepeatCount = 0;
Uint8 sxMenuRepeat = 0;

Sint32 (*sxMenuUser)(void);

typedef struct {
    Uint8 advertise;
    Uint8 area;
    Uint8 language;
    Uint8 audio;
    Uint8 volume;
} SX_SYSTEM_CONFIG;

/* the operator's coin settings (sx_Credit) */
typedef struct {
    Uint8 type;
    Uint8 mode;
    Uint8 unk_02;
    Uint8 chute[4];
    Uint8 rate[4];
    Uint8 bonus[4];
    Uint8 chuteType;
    Uint8 unk_10;
} SX_SYSTEM_SETTING;

void sxConfigGet(SX_SYSTEM_CONFIG *out);
SX_SYSTEM_CONFIG *sxConfigGetPtr(void);
SX_SYSTEM_SETTING *sxSystemSettingGet(void);
void sxBackupSaveConfig(Sint32 what);

/* the areas and the languages of each area the game offers (sxMenuSetLanguages) */
Uint8 sxConfigLanguageTable[4][7];
Uint8 sxConfigLanguageCount[4];
Uint8 sxConfigLanguageIndex;
Uint8 sxConfigAreaTable[4];
Uint8 sxConfigAreaCount;
Uint8 sxConfigAreaIndex;

Sint8 sxMenuInput(void);

void sxMenuDraw(const SX_MENU_TEXT *text, Sint32 count)
{
    Sint32 i;
    Sint32 scale;

    scale = sxSysGetScreenType();
    for (i = 0; i < count; i++) {
        njPrintSize(text[i].size * (Uint16)scale);
        njPrintColor(text[i].color);
        njPrintC(text[i].loc, text[i].str);
    }
}

/* draw the cursor (a triangle) at a text position and return what the switches ask for:
 * 0 nothing, 1 next line, 2 enter */
Sint32 sxMenuCursor(Sint32 col, Sint32 row)
{
    NJS_POLYGON_VTX v[3];
    Sint32 i;
    Sint32 x;
    Sint32 y;
    SX_INPUT_SYSTEM *in;

    for (i = 0; i < 3; i++) {
        v[i].col = 0xFFC00000;
        v[i].z = 4.0f;
    }
    x = col * sxSysGetScreenType() * 8;
    y = row * sxSysGetScreenType() * 8;
    v[0].x = x;
    v[0].y = y;
    v[2].x = x;
    v[2].y = sxSysGetScreenType() * 8 + y;
    v[1].x = sxSysGetScreenType() * 8 + x;
    v[1].y = sxSysGetScreenType() * 4 + y;
    njDrawPolygon(v, 3, 1);
    in = sxInputGetSystem();
    return sxMenuInput();
}

/* the date and time on one text row */
static void sxMenuDrawClock(Sint32 row)
{
    Sint32 unused;
    SYS_RTC_DATE date;

    syRtcGetDate(&date);
    njPrintD(row | 0x000C0000, date.year, 4);
    njPrintD(row | 0x00110000, date.month, 2);
    njPrintC(row | 0x00130000, "/");
    njPrintD(row | 0x00140000, date.day, 2);
    njPrintD(row | 0x00170000, date.hour, 2);
    njPrintC(row | 0x00190000, ":");
    njPrintD(row | 0x001A0000, date.minute, 2);
    njPrintC(row | 0x001C0000, ":");
    njPrintD(row | 0x001D0000, date.second, 2);
}

/* one frame of the menu; returns 0 when EXIT is chosen */
Sint32 sxSystemMenuExec(void)
{
    Sint32 i;

    njSetBackColor(0, 0, 0);
    if (sxMenuPage == 0) {
        sxMenuDraw(sxMenuFrameA, sxMenuFrameACount);
        sxMenuDraw(sxMenuFrameB, sxMenuFrameBCount);
        sxMenuDraw(sxMenuItem, 1);
        for (i = 0; i < 6; i++) {
            if (sxMenuEnable[i] == 1) {
                sxMenuDraw(&sxMenuItem[i + 1], 1);
            } else {
                sxMenuDraw(&sxMenuItemOff[i + 1], 1);
            }
        }
        sxMenuDraw(&sxMenuItem[7], 1);
        sxMenuDrawClock(22);
        switch (sxMenuCursor(12, sxMenuCursorPos * 2 + 6)) {
        case 1:
            sxMenuCursorPos++;
            if (sxMenuCursorPos > 6) {
                sxMenuCursorPos = 0;
            }
            break;
        case 2:
            if (sxMenuCursorPos >= 6) {
                sxMenuCursorPos = 0;
                return 0;
            }
            if (sxMenuEnable[sxMenuCursorPos] == 1) {
                sxMenuPage = 1;
            }
            break;
        case 3:
            if (sxMenuCursorPos == 6) {
                sxMenuCursorPos = 0;
                return 0;
            }
            break;
        default:
            break;
        }
    } else {
        sxMenuPage = sxMenuPageFunc[sxMenuCursorPos]();
    }
    return 1;
}

/* also used by the bookkeeping pages of sx_SystemBackup */
Sint8 sxMenuInput(void)
{
    SX_INPUT_SYSTEM *sys;
    SX_INPUT_PLAYER *pl;

    pl = sxInputGetPlayer(0);
    sys = sxInputGetSystem();
    if ((pl->btn.release & 0x8000) && sxMenuRepeat == 0) {
        return 1;
    }
    if (pl->btn.on & 0x8000) {
        sxMenuHold++;
        if (sxMenuHold < 60) {
            return 0;
        }
        sxMenuRepeat = 1;
        sxMenuRepeatCount++;
        if (sxMenuRepeatCount == 1) {
            return 2;
        }
        if (sxMenuRepeatCount % 20 == 0 && sxMenuRepeatCount > 60) {
            sxMenuRepeatCount = 60;
            return 2;
        }
        return 0;
    }
    sxMenuRepeat = 0;
    sxMenuHold = 0;
    sxMenuRepeatCount = 0;
    if (sys->release & 0x4000) {
        return 1;
    }
    if (sys->release & 0x2000) {
        return 2;
    }
    if (sxMenuKeyNext && (pl->btn.release & sxMenuKeyNext)) {
        return 1;
    }
    if (sxMenuKeyEnter && (pl->btn.release & sxMenuKeyEnter)) {
        return 2;
    }
    return 0;
}

/* player-one buttons that also move the cursor and enter (0: none) */
void sxMenuSetKeyNext(Uint32 key)
{
    sxMenuKeyNext = key;
}

void sxMenuSetKeyEnter(Uint32 key)
{
    sxMenuKeyEnter = key;
}

void sxMenuClearKeys(void)
{
    sxMenuKeyNext = 0;
    sxMenuKeyEnter = 0;
}

/* the page a game adds to the menu (GAME SETTINGS) */
Sint32 sxMenuCallUser(void)
{
    if (sxMenuUser) {
        return sxMenuUser();
    }
    return 0;
}

void sxMenuSetEnable(Sint32 item, Sint32 on)
{
    sxMenuEnable[item] = on;
}

void sxMenuSetUser(Sint32 (*func)(void))
{
    sxMenuUser = func;
    sxMenuSetEnable(5, 1);
}

void sxMenuEnableItem1(void)
{
    sxMenuSetEnable(1, 1);
}

void sxMenuDisableItem1(void)
{
    sxMenuSetEnable(1, 0);
}

/*
 * The routines from here on (0x8C0F99E0 in KOF XI) have no data of their own. They are kept in
 * this file because nothing shows they were a separate one: the next file starts at 0x8C0F9E7C,
 * where the code is padded to a multiple of four.
 */

/* which areas the operator may choose: a count, then that many area numbers (0 to 3) */
Sint32 sxConfigSetAreas(Uint8 count, ...)
{
    Uint8 i;
    Uint8 unused1;
    Uint8 unused2;
    Uint8 found;
    va_list ap;
    SX_SYSTEM_CONFIG config;
    SX_SYSTEM_CONFIG *p;

    found = 0;
    sxConfigAreaIndex = 0;
    va_start(ap, count);
    sxConfigAreaCount = 0;
    if (count > 4) {
        return -1;
    }
    sxConfigAreaCount = count;
    for (i = 0; i < count; i++) {
        sxConfigAreaTable[i] = va_arg(ap, Uint8);
        if (sxConfigAreaTable[i] > 3) {
            return -2;
        }
    }
    sxConfigGet(&config);
    for (i = 0; i < 3; i++) {
        if (config.area == sxConfigAreaTable[i]) {
            found = 1;
        }
    }
    if (found == 0) {
        p = sxConfigGetPtr();
        p->area = sxConfigAreaTable[0];
        sxBackupSaveConfig(0x240);
    }
    sxConfigGet(&config);
    for (i = 0; i < 4; i++) {
        if (config.area == sxConfigAreaTable[i]) {
            break;
        }
        sxConfigAreaIndex++;
    }
}

/* which languages an area offers: the area, a count, then that many languages (0 to 6) */
Sint32 sxConfigSetLanguages(Uint8 area, Uint8 count, ...)
{
    Uint8 i;
    Uint8 unused1;
    Uint8 unused2;
    Uint8 found;
    va_list ap;
    SX_SYSTEM_CONFIG config;
    SX_SYSTEM_CONFIG *p;

    found = 0;
    sxConfigLanguageIndex = 0;
    va_start(ap, count);
    if (area > 4) {
        return -3;
    }
    sxConfigLanguageCount[area] = 0;
    if (count > 7) {
        return -1;
    }
    sxConfigLanguageCount[area] = count;
    for (i = 0; i < count; i++) {
        sxConfigLanguageTable[area][i] = va_arg(ap, Uint8);
        if (sxConfigLanguageTable[area][i] > 6) {
            return -2;
        }
    }
    sxConfigGet(&config);
    for (i = 0; i < 6; i++) {
        if ((Sint8)config.language == (Sint8)sxConfigLanguageTable[area][i]) {
            found = 1;
        }
    }
    if (found == 0) {
        p = sxConfigGetPtr();
        p->language = sxConfigLanguageTable[area][0];
        sxBackupSaveConfig(0x240);
    }
    sxConfigGet(&config);
    for (i = 0; i < 7; i++) {
        if ((Sint8)config.language == (Sint8)sxConfigLanguageTable[area][i]) {
            break;
        }
        sxConfigLanguageIndex++;
    }
}

/* a count, then that many numbers (0 to 2); each sets one bit of the last coin setting byte */
Sint32 sxSettingSetMask(Uint8 count, ...)
{
    SX_SYSTEM_SETTING *set;
    Sint16 i;
    va_list ap;
    Uint8 value;

    va_start(ap, count);
    set = sxSystemSettingGet();
    set->unk_10 = 0;
    for (i = 0; i < count; i++) {
        value = va_arg(ap, Uint8);
        if (value > 2) {
            set->unk_10 = 3;
            return -2;
        }
        set->unk_10 |= 1 << value;
    }
    return 0;
}
