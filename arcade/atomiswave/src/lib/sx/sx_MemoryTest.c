/*
 * sx_MemoryTest - the MEMORY TEST page of the operator's menu (texture RAM, frame RAM and
 * wave RAM).
 *
 * Matches KOF XI (0x8C104A88, 944 bytes), NGBC (0x8C12F7C8) and NeoWave (0x8C221A74).
 * Every sx... name here is ours.
 *
 * TEST starts the test; the page then shows GOOD or BAD for each memory until SERVICE.
 * Leaving the page restarts the sound library (sx_SoundTest), as the test stops it.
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
void njInitPrint(Uint32 *texture, Uint32 size, Uint32 attr);
Sint32 sdDrvCheckExecute(void);
Sint32 sdSysFinish(void);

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
Sint8 sxMenuInput(void);
Sint32 sxSysGetScreenType(void);
void sxSoundTestInit(void);

extern const Sint32 sxMenuExitTextCount;
#define LOCATION(x, y)  (((x) << 16) | (y))

const SX_MENU_TEXT sxMemTitle[] = {
    { 16, 0xFF00C000, LOCATION(5, 1), "MEMORY TEST" },
};
const Sint32 sxMemTitleCount = 1;
const SX_MENU_TEXT sxMemItems[] = {
    { 8, 0xFFC0C0C0, LOCATION(12, 6), "TEXTURE RAM:" },
    { 8, 0xFFC0C0C0, LOCATION(12, 8), "FRAME   RAM:" },
    { 8, 0xFFC0C0C0, LOCATION(12, 10), "WAVE    RAM:" },
};
const Sint32 sxMemItemsCount = 3;
const SX_MENU_TEXT sxMemGood[] = {
    { 8, 0xFFC0C0C0, LOCATION(25, 6), "GOOD" },
    { 8, 0xFFC0C0C0, LOCATION(25, 8), "GOOD" },
    { 8, 0xFFC0C0C0, LOCATION(25, 10), "GOOD" },
};
const SX_MENU_TEXT sxMemBad[] = {
    { 8, 0xFFC00000, LOCATION(25, 6), "BAD" },
    { 8, 0xFFC00000, LOCATION(25, 8), "BAD" },
    { 8, 0xFFC00000, LOCATION(25, 10), "BAD" },
};
const Sint32 sxMemBadCount = 3;
const SX_MENU_TEXT sxMemStart[] = {
    { 8, 0xFFC0C0C0, LOCATION(8, 25), "PUSH      SWITCH TO START" },
    { 8, 0xFFC00000, LOCATION(13, 25), "TEST" },
};
const SX_MENU_TEXT sxMemExit[] = {
    { 8, 0xFFC0C0C0, LOCATION(7, 27), "PUSH         SWITCH TO EXIT" },
    { 8, 0xFFC00000, LOCATION(12, 27), "SERVICE" },
};
const Sint32 sxMemStartCount = 2;     /* follows the EXIT lines, but is used for both */

static const char *const sxMemoryTestVer = "\nsx_MemoryTest Ver " SXV_MEMORYTEST "\n";

Uint8 sxMemResult[3] = { 1, 1, 1 };     /* texture RAM, frame RAM, wave RAM: 1 good */
Uint8 sxMemWaiting = 1;                 /* 1 before a test */

static void sxMemDraw(const SX_MENU_TEXT *text, Sint32 count);
void sxMemShowResult(void);
void sxMemoryCheck(void);

/* the MEMORY TEST page; returns 0 on EXIT */
Sint32 sxMemoryTestExec(void)
{
    SX_INPUT_SYSTEM *in;
    Uint8 i;

    in = sxInputGetSystem();
    if (sxMemWaiting) {
        if (sxMenuInput() == 1) {
            sxMemoryCheck();
            sxMemWaiting = 0;
        } else if (sxMenuInput() == 2) {
            for (i = 0; i < 3; i++) {
                sxMemResult[i] = 1;
            }
            sxMemWaiting = 1;
            return 0;
        }
        sxMemDraw(sxMemTitle, sxMemTitleCount);
        sxMemDraw(sxMemItems, sxMemItemsCount);
        sxMemDraw(sxMemStart, sxMemStartCount);
        sxMemDraw(sxMemExit, sxMenuExitTextCount);
        return 1;
    } else {
        if (sxMenuInput() == 2) {
            for (i = 0; i < 3; i++) {
                sxMemResult[i] = 1;
            }
            sxSoundTestInit();
            sxMemWaiting = 1;
            return 0;
        }
        sxMemDraw(sxMemTitle, sxMemTitleCount);
        sxMemDraw(sxMemItems, sxMemItemsCount);
        sxMemDraw(sxMemExit, sxMenuExitTextCount);
        sxMemShowResult();
        return 1;
    }
}

void sxMemShowResult(void)
{
    Uint8 i;

    for (i = 0; i < 3; i++) {
        if (sxMemResult[i] == 1) {
            sxMemDraw(&sxMemGood[i], sxMemTitleCount);
        } else {
            sxMemDraw(&sxMemBad[i], sxMemTitleCount);
        }
    }
}

/* write two patterns to every word of texture RAM and frame RAM and read them back (up to
 * 30 tries a word); the test stops a memory at its first bad word. Wave RAM is in the tables
 * but is not tested. The sound driver is stopped first and the print font is reloaded after. */
void sxMemoryCheck(void)
{
    Uint32 pattern[2] = { 0xAAAAAAAA, 0x55555555 };
    Uint32 *start[3] = { (Uint32 *)0xA4000000, (Uint32 *)0xA5000000, (Uint32 *)0x00800000 };
    Uint32 end[3] = { 0x7FFFFF, 0x7FFFFF, 0x1F4000 };
    Uint32 *p;
    Uint32 value;
    Uint32 n;
    Uint32 k;
    Uint32 j;
    Uint32 ofs;

    value = 0;
    ofs = 0;
    if (sdDrvCheckExecute() != 0x0D000001) {
        sdSysFinish();
    }
    for (n = 0; n < 2; n++) {
        p = start[n];
        while (ofs <= end[n] && sxMemResult[n] == 1) {
            for (k = 0; k < 2; k++) {
                for (j = 0; j < 30; j++) {
                    *p = pattern[k];
                    value = *p;
                    if (value == pattern[k]) {
                        sxMemResult[n] = 1;
                        break;
                    } else {
                        sxMemResult[n] = 0;
                    }
                }
                if (sxMemResult[n] == 0) {
                    break;
                }
            }
            p++;
            ofs += 4;
        }
        ofs = 0;
    }
    njInitPrint(0, 0, 0);
}

static void sxMemDraw(const SX_MENU_TEXT *text, Sint32 count)
{
    Sint32 i;

    for (i = 0; i < count; i++) {
        njPrintSize(text[i].size * (Uint16)sxSysGetScreenType());
        njPrintColor(text[i].color);
        njPrintC(text[i].loc, text[i].str);
    }
}
