/*
 * sx_ConfigMenu - the CONFIGURATION page of the operator's menu: system settings, clock
 * setting, game settings and communication settings.
 *
 * Matches KOF XI (0x8C0FB590, 628 bytes). Every sx... name here is ours.
 *
 * GAME SETTINGS and COMMUNICATION SETTINGS are not in the library: the game gives a routine
 * for each. A routine is called once per frame while its page is open and returns 0 to close.
 */
#include "sx_build.h"
typedef unsigned char  Uint8;
typedef unsigned short Uint16;
typedef signed long    Sint32;
typedef unsigned long  Uint32;

/* one line of text on a menu page */
typedef struct {
    Uint16      size;
    Uint32      color;
    Sint32      loc;
    const char *str;
} SX_MENU_TEXT;

void sxMenuDraw(const SX_MENU_TEXT *text, Sint32 count);
Sint32 sxMenuCursor(Sint32 col, Sint32 row);

extern const SX_MENU_TEXT sxMenuFrameA[];
extern const Sint32 sxMenuFrameACount;
extern const SX_MENU_TEXT sxMenuFrameB[];
extern const Sint32 sxMenuFrameBCount;
#define LOCATION(x, y)  (((x) << 16) | (y))

const SX_MENU_TEXT sxConfigMenuText[] = {
    { 16, 0xFF0000C0, LOCATION(4, 1), "CONFIGURATION" },
    { 8, 0xFFC0C0C0, LOCATION(13, 6), "SYSTEM SETTINGS" },
    { 8, 0xFFC0C0C0, LOCATION(13, 8), "CLOCK SETTING" },
    { 8, 0xFFC0C0C0, LOCATION(13, 10), "GAME SETTINGS" },
    { 8, 0xFFC0C0C0, LOCATION(13, 12), "COMMUNICATION SETTINGS" },
    { 8, 0xFFC0C0C0, LOCATION(13, 14), "EXIT" },
};
const Sint32 sxConfigMenuTextCount = 6;
const SX_MENU_TEXT sxConfigMenuTextOff[] = {
    { 16, 0xFF0000C0, LOCATION(4, 1), "CONFIGURATION" },
    { 8, 0xFF606060, LOCATION(13, 6), "SYSTEM SETTINGS" },
    { 8, 0xFF606060, LOCATION(13, 8), "CLOCK SETTING" },
    { 8, 0xFF606060, LOCATION(13, 10), "GAME SETTINGS" },
    { 8, 0xFF606060, LOCATION(13, 12), "COMMUNICATION SETTINGS" },
    { 8, 0xFFC0C0C0, LOCATION(13, 14), "EXIT" },
};
const Sint32 sxConfigMenuTextOffCount = 6;

static const char *const sxConfigMenuVer = "\nsx_ConfigMenu Ver " SXV_CONFIGMENU "\n";

Sint32 sxSystemSettingExec(void);
Sint32 sxClockSettingExec(void);
Sint32 sxConfigMenuGameSetting(void);
Sint32 sxConfigMenuCommSetting(void);

/* the pages of the menu and which may be chosen (the game turns on its own two) */
Sint32 (*sxConfigMenuFunc[4])(void) = {
    sxSystemSettingExec, sxClockSettingExec, sxConfigMenuGameSetting, sxConfigMenuCommSetting
};
Sint32 sxConfigMenuEnable[4] = { 1, 1, 0, 0 };
Uint32 sxConfigMenuCursor = 0;
Sint32 sxConfigMenuPage = 0;

Sint32 (*sxConfigMenuGame)(void);
Sint32 (*sxConfigNetCheck)(void);       /* the game's: non-zero in network play (sx_ClockSetting) */
Sint32 (*sxConfigMenuComm)(void);
extern void (*sxClearMenuUser)(void);       /* sx_ClearMenu */
extern Sint32 (*sxTestMenuIo)(void);        /* sx_TestMenu */

void sxConfigMenuSetEnable(Sint32 item, Sint32 on)
{
    sxConfigMenuEnable[item] = on;
}

void sxConfigMenuEnableClock(void)
{
    sxConfigMenuSetEnable(1, 1);
}

void sxConfigMenuDisableClock(void)
{
    sxConfigMenuSetEnable(1, 0);
}

void sxConfigMenuSetNetCheck(Sint32 (*func)(void))
{
    sxConfigNetCheck = func;
}

Sint32 sxConfigMenuGameSetting(void)
{
    if (sxConfigMenuGame) {
        return sxConfigMenuGame();
    }
    return 0;
}

void sxConfigMenuSetGameSetting(Sint32 (*func)(void))
{
    sxConfigMenuGame = func;
    sxConfigMenuSetEnable(2, 1);
}

Sint32 sxConfigMenuCommSetting(void)
{
    if (sxConfigMenuComm) {
        return sxConfigMenuComm();
    }
    return 0;
}

void sxConfigMenuSetCommSetting(Sint32 (*func)(void))
{
    sxConfigMenuComm = func;
}

/* forget every routine the game has given to the menu */
void sxConfigMenuClearUser(void)
{
    sxConfigMenuGame = 0;
    sxClearMenuUser = 0;
    sxConfigMenuComm = 0;
    sxTestMenuIo = 0;
    sxConfigNetCheck = 0;
}

/* one frame of the page; returns 0 when EXIT is chosen */
Sint32 sxConfigMenuExec(void)
{
    Sint32 unused;
    Sint32 i;

    if (sxConfigMenuPage == 0) {
        sxMenuDraw(sxMenuFrameA, sxMenuFrameACount);
        sxMenuDraw(sxMenuFrameB, sxMenuFrameBCount);
        sxMenuDraw(sxConfigMenuText, 1);
        for (i = 0; i < 4; i++) {
            if (sxConfigMenuEnable[i] == 1) {
                sxMenuDraw(&sxConfigMenuText[i + 1], 1);
            } else {
                sxMenuDraw(&sxConfigMenuTextOff[i + 1], 1);
            }
        }
        sxMenuDraw(&sxConfigMenuText[5], 1);
        switch (sxMenuCursor(11, sxConfigMenuCursor * 2 + 6)) {
        case 1:
            sxConfigMenuCursor++;
            if (sxConfigMenuCursor > 4) {
                sxConfigMenuCursor = 0;
            }
            break;
        case 2:
            if (sxConfigMenuCursor >= 4) {
                sxConfigMenuCursor = 0;
                return 0;
            }
            if (sxConfigMenuEnable[sxConfigMenuCursor] == 1) {
                sxConfigMenuPage = 1;
            }
            break;
        default:
            break;
        }
    } else {
        sxConfigMenuPage = sxConfigMenuFunc[sxConfigMenuCursor]();
    }
    return 1;
}
