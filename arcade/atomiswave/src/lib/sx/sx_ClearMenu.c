/*
 * sx_ClearMenu - the BACKUP CLEAR page of the operator's menu: high scores, credits,
 * bookkeeping or all three, each after a NO/YES question.
 *
 * Matches KOF XI (0x8C0FB804, 980 bytes). Every sx... name here is ours.
 *
 * High scores belong to the game, which gives the routine that clears them; without it the
 * line is shown but cannot be entered. Holding TEST and SERVICE together on this page for
 * more than 300 frames opens a fifth, hidden question: clear the whole SRAM and restart.
 */
#include "sx_build.h"
typedef unsigned char  Uint8;
typedef unsigned short Uint16;
typedef signed long    Sint32;
typedef unsigned long  Uint32;

void *memset(void *dst, int value, unsigned long size);

/* one line of text on a menu page */
typedef struct {
    Uint16      size;
    Uint32      color;
    Sint32      loc;
    const char *str;
} SX_MENU_TEXT;

typedef struct {
    Uint8  meter;
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
} SX_INPUT_SYSTEM;

SX_INPUT_SYSTEM *sxInputGetSystem(void);
void sxMenuDraw(const SX_MENU_TEXT *text, Sint32 count);
Sint32 sxMenuCursor(Sint32 col, Sint32 row);
void sxCreditClear(void);
void sxBookClear(void);
void sxBookClearAll(void);
void sxBackupDisable(void);
void sxSysReset(void);

extern const SX_MENU_TEXT sxMenuFrameA[];
extern const Sint32 sxMenuFrameACount;
extern const SX_MENU_TEXT sxMenuFrameB[];
extern const Sint32 sxMenuFrameBCount;
#define LOCATION(x, y)  (((x) << 16) | (y))

const SX_MENU_TEXT sxClearMenuText[] = {
    { 16, 0xFF0000C0, LOCATION(4, 1), "BACKUP CLEAR" },
    { 8, 0xFFC0C0C0, LOCATION(12, 6), "HIGH SCORE CLEAR" },
    { 8, 0xFFC0C0C0, LOCATION(12, 8), "CREDIT CLEAR" },
    { 8, 0xFFC0C0C0, LOCATION(12, 10), "BOOKKEEPING CLEAR" },
    { 8, 0xFFC0C0C0, LOCATION(12, 12), "ALL CLEAR" },
    { 8, 0xFFC0C0C0, LOCATION(12, 14), "EXIT" },
};
const Sint32 sxClearMenuTextCount = 6;
const SX_MENU_TEXT sxClearMenuTextNoScore[] = {
    { 16, 0xFF0000C0, LOCATION(4, 1), "BACKUP CLEAR" },
    { 8, 0xFF606060, LOCATION(12, 6), "HIGH SCORE CLEAR" },
    { 8, 0xFFC0C0C0, LOCATION(12, 8), "CREDIT CLEAR" },
    { 8, 0xFFC0C0C0, LOCATION(12, 10), "BOOKKEEPING CLEAR" },
    { 8, 0xFFC0C0C0, LOCATION(12, 12), "ALL CLEAR" },
    { 8, 0xFFC0C0C0, LOCATION(12, 14), "EXIT" },
};
const Sint32 sxClearMenuTextNoScoreCount = 6;
const SX_MENU_TEXT sxClearTextWarning[] = {
    { 8, 0xFFC00000, LOCATION(16, 6), "WARNING!!" },
    { 8, 0xFFC00000, LOCATION(14, 8), "ARE YOU SURE" },
    { 8, 0xFFC00000, LOCATION(11, 10), "YOU WANT TO CLEAR" },
    { 8, 0xFFC0C0C0, LOCATION(15, 17), "NO" },
    { 8, 0xFFC0C0C0, LOCATION(27, 17), "YES" },
};
const Sint32 sxClearTextWarningCount = 5;
const SX_MENU_TEXT sxClearTextSram[] = {
    { 8, 0xFFC00000, LOCATION(16, 6), "WARNING!!" },
    { 8, 0xFFC00000, LOCATION(5, 8), "ALL SRAM DATA WILL BE CLEARED" },
    { 8, 0xFFC00000, LOCATION(12, 10), "AND SYSTEM REBOOT" },
    { 8, 0xFFC0C0C0, LOCATION(15, 17), "NO" },
    { 8, 0xFFC0C0C0, LOCATION(27, 17), "YES" },
};
const Sint32 sxClearTextSramCount = 5;
const SX_MENU_TEXT sxClearTextScore[] = {
    { 8, 0xFFC00000, LOCATION(14, 13), "HIGH SCORE?" },
};
const SX_MENU_TEXT sxClearTextCredit[] = {
    { 8, 0xFFC00000, LOCATION(14, 13), "  CREDIT?" },
};
const SX_MENU_TEXT sxClearTextBook[] = {
    { 8, 0xFFC00000, LOCATION(14, 13), "BOOKKEEPING?" },
};
const SX_MENU_TEXT sxClearTextAll[] = {
    { 8, 0xFFC00000, LOCATION(14, 13), "ALL CLEAR?" },
};
const SX_MENU_TEXT sxClearTextSure[] = {
    { 8, 0xFFC00000, LOCATION(14, 13), "ARE YOU SURE?" },
};
const Sint32 sxClearTextScoreCount = 1;
const Sint32 sxClearTextCreditCount = 1;
const Sint32 sxClearTextBookCount = 1;
const Sint32 sxClearTextAllCount = 1;
const Sint32 sxClearTextSureCount = 1;

static const char *const sxClearMenuVer = "\nsx_ClearMenu Ver " SXV_CLEARMENU "\n";

Uint32 sxClearMenuCursor = 0;
Sint32 sxClearMenuPage = 0;
Uint32 sxClearMenuYes = 0;
Uint8 sxClearMenuArmed = 0;

void (*sxClearMenuUser)(void);          /* the game's high-score clear */
Uint32 sxClearMenuHold;

static Sint32 sxClearMenuConfirm(Uint32 item);
void sxClearMenuHighScore(void);
void sxClearMenuAll(void);
void sxClearMenuSram(void);

/* one frame of the page; returns 0 when EXIT is chosen */
Sint32 sxClearMenuExec(void)
{
    SX_INPUT_SYSTEM *in;

    if (sxClearMenuPage == 0) {
        sxMenuDraw(sxMenuFrameA, sxMenuFrameACount);
        sxMenuDraw(sxMenuFrameB, sxMenuFrameBCount);
        if (sxClearMenuUser) {
            sxMenuDraw(sxClearMenuText, sxClearMenuTextCount);
        } else {
            sxMenuDraw(sxClearMenuTextNoScore, sxClearMenuTextNoScoreCount);
        }
        switch (sxMenuCursor(10, sxClearMenuCursor * 2 + 6)) {
        case 1:
            sxClearMenuCursor++;
            if (sxClearMenuCursor > 4) {
                sxClearMenuCursor = 0;
            }
            break;
        case 2:
            if (sxClearMenuCursor == 4) {
                sxClearMenuCursor = 0;
                return 0;
            } else if (sxClearMenuCursor == 0) {
                if (sxClearMenuUser) {
                    sxClearMenuConfirm(sxClearMenuCursor);
                    sxClearMenuPage = 1;
                }
            } else {
                if (sxClearMenuConfirm(sxClearMenuCursor)) {
                    sxClearMenuPage = 1;
                }
            }
            break;
        default:
            break;
        }
        in = sxInputGetSystem();
        if ((in->on & 0x6000) == 0x6000) {
            sxClearMenuHold++;
        }
        if (sxClearMenuHold > 300) {
            sxClearMenuCursor = 4;
            sxClearMenuHold = 0;
            sxClearMenuPage = 1;
        }
    } else {
        sxClearMenuPage = sxClearMenuConfirm(sxClearMenuCursor);
    }
    return 1;
}

/* the NO/YES question for one item; returns 0 when it has been answered */
static Sint32 sxClearMenuConfirm(Uint32 item)
{
    void (*func[5])(void) = {
        sxClearMenuHighScore, sxCreditClear, sxBookClear, sxClearMenuAll, sxClearMenuSram
    };

    sxMenuDraw(sxMenuFrameA, sxMenuFrameACount);
    sxMenuDraw(sxMenuFrameB, sxMenuFrameBCount);
    switch (item) {
    case 0:
        sxMenuDraw(sxClearTextWarning, sxClearTextWarningCount);
        sxMenuDraw(sxClearTextScore, sxClearTextScoreCount);
        break;
    case 1:
        sxMenuDraw(sxClearTextWarning, sxClearTextWarningCount);
        sxMenuDraw(sxClearTextCredit, sxClearTextCreditCount);
        break;
    case 2:
        sxMenuDraw(sxClearTextWarning, sxClearTextWarningCount);
        sxMenuDraw(sxClearTextBook, sxClearTextBookCount);
        break;
    case 3:
        sxMenuDraw(sxClearTextWarning, sxClearTextWarningCount);
        sxMenuDraw(sxClearTextAll, sxClearTextAllCount);
        break;
    case 4:
        sxMenuDraw(sxClearTextSram, sxClearTextSramCount);
        sxMenuDraw(sxClearTextSure, sxClearTextSureCount);
        break;
    default:
        break;
    }
    switch (sxMenuCursor(sxClearMenuYes * 12 + 14, 17)) {
    case 1:
        sxClearMenuYes++;
        if (sxClearMenuYes > 1) {
            sxClearMenuYes = 0;
        }
        break;
    case 2:
        if (sxClearMenuArmed == 0) {
            sxClearMenuArmed = 1;
            break;
        }
        if (sxClearMenuYes == 1) {
            func[item]();
            sxClearMenuYes = 0;
        }
        sxClearMenuArmed = 0;
        return 0;
        break;
    default:
        break;
    }
    return 1;
}

void sxClearMenuHighScore(void)
{
    if (sxClearMenuUser) {
        sxClearMenuUser();
    }
}

void sxClearMenuSetHighScore(void (*func)(void))
{
    sxClearMenuUser = func;
}

void sxClearMenuAll(void)
{
    sxClearMenuHighScore();
    sxCreditClear();
    sxBookClear();
    sxBookClearAll();
}

/* wipe the 128 KB of SRAM and restart the board */
void sxClearMenuSram(void)
{
    sxBackupDisable();
    memset((void *)0xA0200000, 0, 0x20000);
    sxSysReset();
}
