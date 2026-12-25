/*
 * sx_ClockSetting - the CLOCK SETTING page of the operator's menu.
 *
 * Matches KOF XI (0x8C103518, 1,444 bytes), NGBC (0x8C12E258), NeoWave (0x8C21EFCC) and
 * Hokuto no Ken (0x8C125904). Every sx... name here is ours.
 *
 * TEST moves the cursor down YEAR, MONTH, DAY, HOUR, MINUTE and SAVE&EXIT; SERVICE steps the
 * value under it, and held for 60 frames it repeats every 9 frames. The year runs from 2002
 * to 2038. Every change is written to the clock at once. A change of month cuts the day to
 * the length of the month. The day, hour and minute are stepped through the clock itself
 * (set, then read back), and whatever the clock carried into the next field is undone from
 * the date read at the start of the frame. When the game says it is in network play the page
 * only says that the clock cannot be set.
 */
#include "sx_build.h"
typedef unsigned char  Uint8;
typedef signed char    Sint8;
typedef unsigned short Uint16;
typedef signed long    Sint32;
typedef unsigned long  Uint32;

typedef struct {
    Uint16 year;
    Uint8  month;
    Uint8  day;
    Uint8  hour;
    Uint8  minute;
    Uint8  second;
    Uint8  dayofweek;
} SYS_RTC_DATE;

Sint32 syRtcGetDate(SYS_RTC_DATE *date);
Sint32 syRtcSetDate(SYS_RTC_DATE *date);
void njPrintD(Sint32 loc, Sint32 value, Sint32 digits);
void njPrint(Sint32 loc, const char *format, ...);

#define LOCATION(x, y)  (((x) << 16) | (y))

typedef struct {
    Uint8  meter;
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
} SX_INPUT_SYSTEM;

SX_INPUT_SYSTEM *sxInputGetSystem(void);
Sint32 sxMenuCursor(Sint32 x, Sint32 y);
void sxMenuDraw(const void *text, Sint32 count);
Sint8 sxMenuInput(void);

typedef struct {
    Uint16      size;
    Uint32      color;
    Sint32      loc;
    const char *str;
} SX_MENU_TEXT;

typedef struct {
    Sint32 x;
    Sint32 y;
} SX_CLOCK_POS;

extern const SX_MENU_TEXT sxMenuFrameA[];
extern const Sint32 sxMenuFrameACount;
extern const SX_MENU_TEXT sxMenuFrameB[];
extern const Sint32 sxMenuFrameBCount;
extern const SX_MENU_TEXT sxMenuExitText[];
extern const Sint32 sxMenuExitTextCount;
const SX_MENU_TEXT sxClockText[] = {
    { 16, 0xFF00C000, LOCATION(3, 1), "CLOCK SETTING" },
    { 8, 0xFFC0C0C0, LOCATION(16, 8), "YEAR   " },
    { 8, 0xFFC0C0C0, LOCATION(16, 10), "MONTH  " },
    { 8, 0xFFC0C0C0, LOCATION(16, 12), "DAY    " },
    { 8, 0xFFC0C0C0, LOCATION(16, 14), "HOUR   " },
    { 8, 0xFFC0C0C0, LOCATION(16, 16), "MINUTE " },
    { 8, 0xFFC0C0C0, LOCATION(16, 18), "SAVE&EXIT" },
};
const Sint32 sxClockTextCount = 7;
const SX_MENU_TEXT sxClockNetText[] = {
    { 8, 0xFFC00000, LOCATION(13, 12), "CLOCK SETTING" },
    { 8, 0xFFC00000, LOCATION(8, 13), "ARE NOT ADJUSTABLE DURING" },
    { 8, 0xFFC00000, LOCATION(12, 14), "NETWORK PLAY MODE." },
};
const Sint32 sxClockNetTextCount = 3;

static const char *const sxClockSettingVer = "\nsx_ClockSetting Ver " SXV_CLOCKSETTING "\n";

extern Sint32 (*sxConfigNetCheck)(void);   /* sx_ConfigMenu: set by the game, non-zero in network play */
Uint32 sxClockCursor = 0;
Sint32 sxClockActive = 0;
Uint32 sxClockFast = 0;

SYS_RTC_DATE sxClockDate;                   /* the date being set */
Uint8 sxClockUnused;
SYS_RTC_DATE sxClockStart;                  /* the date as read at the start of the frame */
Uint32 sxClockHold;
Uint32 sxClockRepeat;

Sint32 sxClockNetwork(void);

/* the CLOCK SETTING page; returns 0 on SAVE&EXIT */
Sint32 sxClockSettingExec(void)
{
    SX_CLOCK_POS pos[6] = { { 14, 8 }, { 14, 10 }, { 14, 12 }, { 14, 14 }, { 14, 16 }, { 14, 18 } };
    Sint32 key;
    SX_INPUT_SYSTEM *in;

    if (sxConfigNetCheck && sxConfigNetCheck()) {
        return sxClockNetwork();
    }
    sxMenuDraw(sxMenuFrameA, sxMenuFrameACount);
    sxMenuDraw(sxMenuFrameB, sxMenuFrameBCount);
    sxMenuDraw(sxClockText, sxClockTextCount);
    syRtcGetDate(&sxClockStart);
    sxClockActive = 1;
    syRtcGetDate(&sxClockDate);
    njPrintD(LOCATION(8, 6), sxClockDate.year, 4);
    njPrintD(LOCATION(13, 6), sxClockDate.month, 2);
    njPrintD(LOCATION(16, 6), sxClockDate.day, 2);
    njPrintD(LOCATION(19, 6), sxClockDate.hour, 2);
    njPrintD(LOCATION(22, 6), sxClockDate.minute, 2);
    njPrintD(LOCATION(25, 6), sxClockDate.second, 2);
    switch (sxClockDate.dayofweek) {
    case 0:
        njPrint(LOCATION(28, 6), "SUN");
        break;
    case 1:
        njPrint(LOCATION(28, 6), "MON");
        break;
    case 2:
        njPrint(LOCATION(28, 6), "TUE");
        break;
    case 3:
        njPrint(LOCATION(28, 6), "WED");
        break;
    case 4:
        njPrint(LOCATION(28, 6), "THURS");
        break;
    case 5:
        njPrint(LOCATION(28, 6), "FRI");
        break;
    case 6:
        njPrint(LOCATION(28, 6), "SAT");
    }
    njPrint(LOCATION(15, 6), "/     :");
    key = sxMenuCursor(pos[sxClockCursor].x, pos[sxClockCursor].y);
    in = sxInputGetSystem();
    if (in->on & 0x2000) {
        if (++sxClockHold >= 60) {
            sxClockHold = 60;
            if (++sxClockRepeat > 8) {
                key = 2;
                sxClockRepeat = 0;
            }
        }
    } else {
        sxClockFast = 0;
        sxClockHold = 0;
        sxClockRepeat = 0;
    }
    switch (key) {
    case 1:
        sxClockCursor++;
        if (sxClockCursor > 5) {
            sxClockCursor = 0;
        }
        break;
    case 2:
        sxClockFast = 1;
        switch (sxClockCursor) {
        case 0:
            sxClockDate.year++;
            if (sxClockDate.year > 2038) {
                sxClockDate.year = 2002;
            }
            break;
        case 1:
            sxClockDate.month++;
            if (sxClockDate.month > 12) {
                sxClockDate.month = 1;
            }
            switch (sxClockDate.month) {
            case 4:
            case 6:
            case 9:
            case 11:
                if (sxClockDate.day > 30) {
                    sxClockDate.day = 30;
                }
                break;
            case 2:
                /* a leap year: every fourth, but not every hundredth unless every 400th */
                if (sxClockDate.year % 400 == 0) {
                    if (sxClockDate.day > 29) {
                        sxClockDate.day = 29;
                    }
                    break;
                } else if (sxClockDate.year % 100 == 0) {
                    if (sxClockDate.day > 28) {
                        sxClockDate.day = 28;
                    }
                    break;
                } else if (sxClockDate.year % 4 == 0) {
                    if (sxClockDate.day > 29) {
                        sxClockDate.day = 29;
                    }
                    break;
                }
                if (sxClockDate.day > 28) {
                    sxClockDate.day = 28;
                }
                break;
            }
            syRtcSetDate(&sxClockDate);
            break;
        case 2:
            sxClockDate.day++;
            if (sxClockDate.day == 32) {
                sxClockDate.day = 1;
            }
            syRtcSetDate(&sxClockDate);
            syRtcGetDate(&sxClockDate);
            sxClockDate.month = sxClockStart.month;
            break;
        case 3:
            sxClockDate.hour++;
            if (sxClockDate.hour == 24) {
                sxClockDate.hour = 0;
            }
            syRtcSetDate(&sxClockDate);
            syRtcGetDate(&sxClockDate);
            sxClockDate.day = sxClockStart.day;
            break;
        case 4:
            sxClockDate.minute++;
            if (sxClockDate.minute == 60) {
                sxClockDate.minute = 0;
            }
            syRtcSetDate(&sxClockDate);
            syRtcGetDate(&sxClockDate);
            sxClockDate.second = 0;
            sxClockDate.hour = sxClockStart.hour;
            break;
        case 5:
            syRtcSetDate(&sxClockDate);
            sxClockCursor = 0;
            sxClockActive = 0;
            return 0;
        }
        break;
    }
    syRtcSetDate(&sxClockDate);
    return 1;
}

/* in network play the clock cannot be set: say so and wait for EXIT */
Sint32 sxClockNetwork(void)
{
    Uint8 ret;

    ret = 1;
    sxMenuDraw(sxClockNetText, sxClockNetTextCount);
    sxMenuDraw(sxMenuExitText, sxMenuExitTextCount);
    if (sxMenuInput() == 2) {
        ret = 0;
    }
    return ret;
}
