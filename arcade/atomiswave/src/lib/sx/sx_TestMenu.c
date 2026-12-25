/*
 * sx_TestMenu - the TEST MODE page of the operator's menu: colour test, cross hatch,
 * I/O test, sound test and memory test.
 *
 * Matches KOF XI (0x8C0F9E7C, 364 bytes). Every sx... name here is ours.
 *
 * The I/O test is not in the library: the game gives its own routine with
 * sxTestMenuSetIoTest, and the line cannot be entered until it has.
 */
#include "sx_build.h"
typedef unsigned char  Uint8;
typedef unsigned short Uint16;
typedef signed long    Sint32;
typedef unsigned long  Uint32;

void njPrint(Sint32 loc, const char *format, ...);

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

const SX_MENU_TEXT sxTestMenuText[] = {
    { 16, 0xFF0000C0, LOCATION(5, 1), "TEST MODE" },
    { 8, 0xFFC0C0C0, LOCATION(14, 6), "COLOR TEST" },
    { 8, 0xFFC0C0C0, LOCATION(14, 8), "CROSS HATCH" },
    { 8, 0xFFC0C0C0, LOCATION(14, 10), "I/O TEST" },
    { 8, 0xFFC0C0C0, LOCATION(14, 12), "SOUND TEST" },
    { 8, 0xFFC0C0C0, LOCATION(14, 14), "MEMORY TEST" },
    { 8, 0xFFC0C0C0, LOCATION(14, 16), "EXIT" },
};
const Sint32 sxTestMenuTextCount = 7;

static const char *const sxTestMenuVer = "\nsx_TestMenu Ver " SXV_TESTMENU "\n";

/* a pointer the game keeps to its build date text, shown at the foot of the page */
extern const char *sxAppBuild;

Sint32 sxColorTestExec(void);
Sint32 sxCrossHatchExec(void);
Sint32 sxTestMenuIoTest(void);
Sint32 sxSoundTestExec(void);
Sint32 sxMemoryTestExec(void);

Sint32 (*sxTestMenuFunc[5])(void) = {
    sxColorTestExec, sxCrossHatchExec, sxTestMenuIoTest, sxSoundTestExec, sxMemoryTestExec
};
Uint32 sxTestMenuCursor = 0;
Sint32 sxTestMenuPage = 0;

Sint32 (*sxTestMenuIo)(void);           /* the game's I/O test page */

Sint32 sxTestMenuIoTest(void)
{
    if (sxTestMenuIo) {
        return sxTestMenuIo();
    }
    return 0;
}

void sxTestMenuSetIoTest(Sint32 (*func)(void))
{
    sxTestMenuIo = func;
}

/* one frame of the page; returns 0 when EXIT is chosen */
Sint32 sxTestMenuExec(void)
{
    if (sxTestMenuPage == 0) {
        sxMenuDraw(sxMenuFrameA, sxMenuFrameACount);
        sxMenuDraw(sxMenuFrameB, sxMenuFrameBCount);
        sxMenuDraw(sxTestMenuText, sxTestMenuTextCount);
        njPrint(0x00070017, sxAppBuild);
        switch (sxMenuCursor(12, sxTestMenuCursor * 2 + 6)) {
        case 1:
            sxTestMenuCursor++;
            if (sxTestMenuCursor > 5) {
                sxTestMenuCursor = 0;
            }
            break;
        case 2:
            if (sxTestMenuCursor == 5) {
                sxTestMenuCursor = 0;
                return 0;
            } else if (sxTestMenuCursor == 2) {
                if (sxTestMenuIo) {
                    if (sxTestMenuFunc[sxTestMenuCursor]) {
                        sxTestMenuPage = 1;
                    }
                }
            } else {
                if (sxTestMenuFunc[sxTestMenuCursor]) {
                    sxTestMenuPage = 1;
                }
            }
            break;
        default:
            break;
        }
    } else {
        sxTestMenuPage = sxTestMenuFunc[sxTestMenuCursor]();
    }
    return 1;
}
