/*
 * sx_BookMenu - the BOOKKEEPING menu of the operator's menu: SUMMARY, DAILY PLAY, MONTHLY
 * PLAY, DAILY COIN, MONTHLY COIN and EXIT. Choosing a page runs it from a table of functions
 * (sx_BackupBook has the four record pages, sx_Bookkeeping the SUMMARY page) until it
 * returns 0.
 *
 * Matches KOF XI (0x8C1054B4, 296 bytes), NGBC, NeoWave and Hokuto no Ken. The file name and
 * every sx... name here are ours: the file has no version string; the "sx_Bookkeeping Ver
 * 0.90" string belongs to the SUMMARY page, linked after the C library at 0x8C1065F0.
 */
typedef unsigned char  Uint8;
typedef signed char    Sint8;
typedef unsigned short Uint16;
typedef signed long    Sint32;
typedef unsigned long  Uint32;

void njPrintSize(Uint16 size);
void njPrintColor(Uint32 c);
void njPrintC(Sint32 loc, const char *s);
void njPrintD(Sint32 loc, Sint32 value, Sint32 digits);
void njPrint(Sint32 loc, const char *format, ...);
void njSetBackColor(Uint32 a, Uint32 b, Uint32 c);
void *syMalloc(Uint32 size);
void syFree(void *ptr);

typedef struct {
    Uint8  meter;
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
} SX_INPUT_SYSTEM;

typedef struct {
    Uint16      size;
    Uint32      color;
    Sint32      loc;
    const char *str;
} SX_MENU_TEXT;

SX_INPUT_SYSTEM *sxInputGetSystem(void);
Sint32 sxSysGetScreenType(void);
Sint32 sxMenuCursor(Sint32 x, Sint32 y);
void sxMenuDraw(const void *text, Sint32 count);

extern const SX_MENU_TEXT sxMenuFrameA[];
extern const Sint32 sxMenuFrameACount;
extern const SX_MENU_TEXT sxMenuFrameB[];
extern const Sint32 sxMenuFrameBCount;
#define LOCATION(x, y)  (((x) << 16) | (y))

const SX_MENU_TEXT sxBookMenuText[] = {
    { 16, 0xFF0000C0, LOCATION(5, 1), "BOOKKEEPING" },
    { 8, 0xFFC0C0C0, LOCATION(13, 6), "SUMMARY" },
    { 8, 0xFFC0C0C0, LOCATION(13, 8), "DAILY PLAY" },
    { 8, 0xFFC0C0C0, LOCATION(13, 10), "MONTHLY PLAY" },
    { 8, 0xFFC0C0C0, LOCATION(13, 12), "DAILY COIN" },
    { 8, 0xFFC0C0C0, LOCATION(13, 14), "MONTHLY COIN" },
    { 8, 0xFFC0C0C0, LOCATION(13, 16), "EXIT" },
};
const Sint32 sxBookMenuTextCount = 7;

Sint32 sxBookSummaryExec(void);         /* sx_Bookkeeping, the SUMMARY page */
Sint32 sxBookMenuDailyPlay(void);       /* the record pages */
Sint32 sxBookMenuMonthlyPlay(void);
Sint32 sxBookMenuDailyCoin(void);
Sint32 sxBookMenuMonthlyCoin(void);

/* the page each item opens; a page returns 0 when it is left */
Sint32 (*sxBookPages[5])(void) = {
    sxBookSummaryExec, sxBookMenuDailyPlay, sxBookMenuMonthlyPlay, sxBookMenuDailyCoin, sxBookMenuMonthlyCoin
};
Uint32 sxBookMenuCursor = 0;
Sint32 sxBookMenuPage = 0;

/* the BOOKKEEPING menu: SUMMARY, the four record pages and EXIT */
Sint32 sxBookkeepingExec(void)
{
    if (sxBookMenuPage == 0) {
        sxMenuDraw(sxMenuFrameA, sxMenuFrameACount);
        sxMenuDraw(sxMenuFrameB, sxMenuFrameBCount);
        sxMenuDraw(sxBookMenuText, sxBookMenuTextCount);
        switch (sxMenuCursor(11, sxBookMenuCursor * 2 + 6)) {
        case 1:
            if (++sxBookMenuCursor > 5) {
                sxBookMenuCursor = 0;
            }
            break;
        case 2:
            switch (sxBookMenuCursor) {
            case 0:
                sxBookMenuPage = 1;
                break;
            case 1:
                sxBookMenuPage = 1;
                break;
            case 2:
                sxBookMenuPage = 1;
                break;
            case 3:
                sxBookMenuPage = 1;
                break;
            case 4:
                sxBookMenuPage = 1;
                break;
            case 5:
                sxBookMenuCursor = 0;
                return 0;
            }
            break;
        default:
            break;
        }
    } else {
        sxBookMenuPage = sxBookPages[sxBookMenuCursor]();
    }
    return 1;
}
