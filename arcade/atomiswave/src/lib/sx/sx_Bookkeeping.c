/*
 * sx_Bookkeeping - the SUMMARY page of the BOOKKEEPING menu: the total running time, the
 * total play time, the coins taken by each chute, the credits and the games started (normal,
 * continue and the four network starts). The BOOKKEEPING menu itself is sx_BookMenu.c.
 *
 * Matches KOF XI (0x8C1065F0, linked after the C run-time library). Every sx... name here is
 * ours but the module's; the counters come from sx_Credit, the times from sx_System.
 *
 * A key press that is not EXIT counts up; the fifth opens the error log of sx_BookLog, a page
 * kept out of the menu.
 */
#include "sx_build.h"
typedef unsigned char  Uint8;
typedef signed char    Sint8;
typedef unsigned short Uint16;
typedef signed long    Sint32;
typedef unsigned long  Uint32;

void njPrintSize(Uint16 size);
void njPrintColor(Uint32 c);
void njPrintC(Sint32 loc, const char *s);
void njPrintD(Sint32 loc, Sint32 value, Sint32 digits);

typedef struct {
    Uint16      size;
    Uint32      color;
    Sint32      loc;
    const char *str;
} SX_MENU_TEXT;

/* the bookkeeping counters (sx_Credit) */
typedef struct {
    Uint32 item[4];             /* coins per chute */
    Uint32 coinTotal;
    Uint32 coinCredit;
    Uint32 serviceCredit;
    Uint32 totalCredit;
    Uint32 coinGame;            /* NORMAL START */
    Uint32 serviceGame;         /* CONTINUE START */
    Uint32 gameCount[4];        /* NETWORK START1 to 4 */
    Uint32 gameCredit[4];
} SX_BOOKKEEP;

/* a time in days, hours, minutes and seconds (sx_System) */
typedef struct {
    Uint8  second;
    Uint8  minute;
    Uint8  hour;
    Uint16 day;
} SX_PLAYTIME;

typedef struct SX_SYSTEM_SETTING SX_SYSTEM_SETTING;

SX_SYSTEM_SETTING *sxSystemSettingGet(void);
SX_BOOKKEEP *sxBookGetPtr(void);
Sint32 sxSysGetScreenType(void);
void sxSysGetPlayTime(SX_PLAYTIME *time);
void sxSysGetCountTime(SX_PLAYTIME *time);
void sxMenuDraw(const void *text, Sint32 count);
Sint8 sxMenuInput(void);
Sint32 sxBookLogExec(void);

extern const SX_MENU_TEXT sxMenuExitText[];
extern const Sint32 sxMenuExitTextCount;
#define LOCATION(x, y)  (((x) << 16) | (y))

const SX_MENU_TEXT sxBookSummaryTitle[] = {
    { 16, 0xFF0000C0, LOCATION(7, 1), "SUMMARY" },
};
const Sint32 sxBookSummaryTitleCount = 1;

static const char *const sxBookkeepingVer = "\nsx_Bookkeeping Ver " SXV_BOOKKEEPING "\n";

Sint32 sxBookSummaryKeys = 0;      /* key presses on the page; the fifth opens the error log */
Sint32 sxBookSummaryLog = 0;       /* the error log is shown */

static void sxBookSummaryPrint(Uint8 x, Uint8 y, Uint32 value);

/* the SUMMARY page; returns 0 when it is left */
Sint32 sxBookSummaryExec(void)
{
    Sint32 unused3;
    SX_SYSTEM_SETTING *set;
    Sint32 unused1 = 0;
    Sint32 unused4;
    SX_BOOKKEEP *book;
    SX_PLAYTIME total;
    SX_PLAYTIME play;
    Uint8 i;
    Uint8 unused2 = 10;
    Uint8 y;
    char chute[2] = "A";

    if (sxBookSummaryLog == 0) {
        set = sxSystemSettingGet();
        sxMenuDraw(sxMenuExitText, sxMenuExitTextCount);
        sxMenuDraw(sxBookSummaryTitle, sxBookSummaryTitleCount);
        njPrintColor(0xFFC0C0C0);
        njPrintSize(sxSysGetScreenType() * 8);
        book = sxBookGetPtr();
        sxSysGetPlayTime(&total);
        y = 5;
        njPrintC(LOCATION(10, y), "TOTAL TIME");
        njPrintC(LOCATION(10, y + 1), "    D   H   M   S ");
        njPrintD(LOCATION(10, y + 1), total.day, 4);
        njPrintD(LOCATION(16, y + 1), total.hour, 2);
        njPrintD(LOCATION(20, y + 1), total.minute, 2);
        njPrintD(LOCATION(24, y + 1), total.second, 2);
        y += 3;
        sxSysGetCountTime(&play);
        njPrintC(LOCATION(10, y), "TOTAL PLAY TIME");
        njPrintC(LOCATION(10, y + 1), "    D   H   M   S ");
        njPrintD(LOCATION(10, y + 1), play.day, 4);
        njPrintD(LOCATION(16, y + 1), play.hour, 2);
        njPrintD(LOCATION(20, y + 1), play.minute, 2);
        njPrintD(LOCATION(24, y + 1), play.second, 2);
        y += 3;
        for (i = 0; i < 4; i++) {
            njPrintC(LOCATION(10, y + i), "COIN  #");
            njPrintC(LOCATION(17, y + i), chute);
            chute[0]++;
            sxBookSummaryPrint(25, y + i, book->item[i]);
        }
        y += 5;
        njPrintC(LOCATION(10, y), "TOTAL COIN");
        sxBookSummaryPrint(25, y, book->coinTotal);
        njPrintC(LOCATION(10, y + 1), "COIN CREDIT");
        sxBookSummaryPrint(25, y + 1, book->coinCredit);
        njPrintC(LOCATION(10, y + 2), "SERVICE CREDIT");
        sxBookSummaryPrint(25, y + 2, book->serviceCredit);
        njPrintC(LOCATION(10, y + 3), "TOTAL CREDIT");
        sxBookSummaryPrint(25, y + 3, book->totalCredit);
        njPrintC(LOCATION(10, y + 5), "NORMAL START");
        sxBookSummaryPrint(25, y + 5, book->coinGame);
        njPrintC(LOCATION(10, y + 6), "CONTINUE START");
        sxBookSummaryPrint(25, y + 6, book->serviceGame);
        njPrintC(LOCATION(10, y + 7), "NETWORK START1");
        njPrintC(LOCATION(10, y + 8), "NETWORK START2");
        njPrintC(LOCATION(10, y + 9), "NETWORK START3");
        njPrintC(LOCATION(10, y + 10), "NETWORK START4");
        for (i = 0; i < 4; i++) {
            sxBookSummaryPrint(25, y + i + 7, book->gameCount[i]);
        }
        if (sxMenuInput() == 2) {
            sxBookSummaryKeys = 0;
            return 0;
        } else {
            if (sxMenuInput() == 1) {
                if (++sxBookSummaryKeys > 4) {
                    sxBookSummaryLog = 1;
                    sxBookSummaryKeys = 0;
                    sxBookLogExec();
                }
            }
            return 1;
        }
    } else {
        sxBookSummaryLog = sxBookLogExec();
    }
    return 1;
}

/* a counter of eight digits at (x, y), with "+" past the right end once it overflows */
static void sxBookSummaryPrint(Uint8 x, Uint8 y, Uint32 value)
{
    if (value > 99999999) {
        njPrintC(LOCATION(33, y), "+");
    }
    njPrintD((x << 16) | y, value % 100000000, 8);
}
