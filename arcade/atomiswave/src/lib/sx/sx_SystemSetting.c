/*
 * sx_SystemSetting - the SYSTEM SETTINGS page of the operator's menu: area, language,
 * advertise sound, audio mode and sound volume, plus the hidden board id screen.
 *
 * Matches KOF XI (0x8C0F8D04, 1684 bytes). Every sx... name here is ours.
 *
 * Holding TEST and SERVICE together for 300 frames on this page shows the 64 bytes of
 * board data ("BootID") until TEST is pressed.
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
void njPrintH(Sint32 loc, Sint32 value, Sint32 digits);
void njPrint(Sint32 loc, const char *format, ...);
void sdSndSetPanMode(Sint32 mode);
void sdSndSetMasterVol(Sint8 vol);

#define LOCATION(x, y)  (((x) << 16) | (y))

typedef struct {
    Uint8  meter;
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
} SX_INPUT_SYSTEM;

SX_INPUT_SYSTEM *sxInputGetSystem(void);
Sint32 sxSysGetScreenType(void);
void sxSysGetBoardData(Uint8 *out);
Sint32 sxMenuCursor(Sint32 count, Sint32 row);
void sxMenuDraw(const void *text, Sint32 count);
void sxBackupSaveConfig(Sint32 what);
void sxSoundTestPlay(Sint32 on);     /* really takes a byte; the caller widens it */

/* one line of text on a menu page */
typedef struct {
    Uint16      size;
    Uint32      color;
    Sint32      loc;
    const char *str;
} SX_MENU_TEXT;

typedef struct {
    Uint8 advertise;    /* 0 on, 1 off */
    Uint8 area;         /* 0 Japan, 1 North America, 2 Europe, 3 other */
    Uint8 language;     /* 0 to 6 */
    Uint8 audio;        /* 0 mono, 1 stereo */
    Uint8 volume;       /* 0 to 15 */
} SX_SYSTEM_CONFIG;

const SX_MENU_TEXT sxSettingTitle[] = {
    { 16, 0xFF00C000, LOCATION(3, 1), "SYSTEM SETTINGS" },
};
const Sint32 sxSettingTitleCount = 1;
const SX_MENU_TEXT sxSettingItem[] = {
    { 8, 0xFFC0C0C0, LOCATION(8, 6), "AREA" },
    { 8, 0xFFC0C0C0, LOCATION(8, 8), "LANGUAGE" },
    { 8, 0xFFC0C0C0, LOCATION(8, 10), "ADVERTISE SOUND" },
    { 8, 0xFFC0C0C0, LOCATION(8, 12), "AUDIO MODE" },
    { 8, 0xFFC0C0C0, LOCATION(8, 14), "SOUND VOLUME" },
    { 8, 0xFFC0C0C0, LOCATION(8, 16), "SAVE&EXIT" },
};
const Sint32 sxSettingItemCount = 6;
const SX_MENU_TEXT sxSettingArea[] = {
    { 8, 0xFFC0C0C0, LOCATION(25, 6), "JAPAN" },
    { 8, 0xFFC0C0C0, LOCATION(25, 6), "NORTH AMERICA" },
    { 8, 0xFFC0C0C0, LOCATION(25, 6), "EUROPE" },
    { 8, 0xFFC0C0C0, LOCATION(25, 6), "OTHER" },
};
const SX_MENU_TEXT sxSettingLanguage[] = {
    { 8, 0xFFC0C0C0, LOCATION(25, 8), "JAPANESE" },
    { 8, 0xFFC0C0C0, LOCATION(25, 8), "ENGLISH" },
    { 8, 0xFFC0C0C0, LOCATION(25, 8), "SPANISH" },
    { 8, 0xFFC0C0C0, LOCATION(25, 8), "PORTUGUESE" },
    { 8, 0xFFC0C0C0, LOCATION(25, 8), "ITALIAN" },
    { 8, 0xFFC0C0C0, LOCATION(25, 8), "CHINESE SIMPLE" },
    { 8, 0xFFC0C0C0, LOCATION(25, 8), "CHINESE TRAD" },
};
const SX_MENU_TEXT sxSettingAdvertise[] = {
    { 8, 0xFFC0C0C0, LOCATION(25, 10), "ON" },
    { 8, 0xFFC0C0C0, LOCATION(25, 10), "OFF" },
};
const SX_MENU_TEXT sxSettingAudio[] = {
    { 8, 0xFFC0C0C0, LOCATION(25, 12), "MONO" },
    { 8, 0xFFC0C0C0, LOCATION(25, 12), "STEREO" },
};
const SX_MENU_TEXT sxSettingVolume[] = {
    { 8, 0xFFC0C0C0, LOCATION(25, 14), "0" },
    { 8, 0xFFC0C0C0, LOCATION(25, 14), "1" },
    { 8, 0xFFC0C0C0, LOCATION(25, 14), "2" },
    { 8, 0xFFC0C0C0, LOCATION(25, 14), "3" },
    { 8, 0xFFC0C0C0, LOCATION(25, 14), "4" },
    { 8, 0xFFC0C0C0, LOCATION(25, 14), "5" },
    { 8, 0xFFC0C0C0, LOCATION(25, 14), "6" },
    { 8, 0xFFC0C0C0, LOCATION(25, 14), "7" },
    { 8, 0xFFC0C0C0, LOCATION(25, 14), "8" },
    { 8, 0xFFC0C0C0, LOCATION(25, 14), "9" },
    { 8, 0xFFC0C0C0, LOCATION(25, 14), "10" },
    { 8, 0xFFC0C0C0, LOCATION(25, 14), "11" },
    { 8, 0xFFC0C0C0, LOCATION(25, 14), "12" },
    { 8, 0xFFC0C0C0, LOCATION(25, 14), "13" },
    { 8, 0xFFC0C0C0, LOCATION(25, 14), "14" },
    { 8, 0xFFC0C0C0, LOCATION(25, 14), "15" },
};

static const char *const sxSettingVer = "\nsx_SystemSetting Ver " SXV_SYSTEMSETTING "\n";

extern const SX_MENU_TEXT sxMenuFrameA[];
extern const Sint32 sxMenuFrameACount;
extern const SX_MENU_TEXT sxMenuFrameB[];
extern const Sint32 sxMenuFrameBCount;
extern const SX_MENU_TEXT sxMenuExitText[];
extern const Sint32 sxMenuExitTextCount;

Sint32 sxSettingBootId = 0;
Uint8 sxSettingCursor = 0;
Uint8 sxSettingSound = 0;

SX_SYSTEM_CONFIG sxConfig;
Uint8 sxSoundAdvertise;             /* sx_SoundTest: the advertise sound is playing */
Sint32 sxSettingHold;
extern Uint8 sxConfigLanguageTable[][7];
extern Uint8 sxConfigLanguageCount[];
extern Uint8 sxConfigLanguageIndex;
extern Uint8 sxConfigAreaTable[];
extern Uint8 sxConfigAreaCount;
extern Uint8 sxConfigAreaIndex;

void sxSettingDraw(const SX_MENU_TEXT *text, Sint32 count);
static Uint8 sxSettingInput(void);
static Sint32 sxSettingShowBootId(void);

Sint32 sxSystemSettingExec(void)
{
    Uint8 unused;
    Uint8 ret;
    SX_INPUT_SYSTEM *in;

    ret = 1;
    if (sxSettingBootId == 0) {
        sxSettingDraw(sxSettingTitle, sxSettingTitleCount);
        sxSettingDraw(sxSettingItem, sxSettingItemCount);
        sxSettingDraw(sxMenuFrameA, sxMenuFrameACount);
        sxSettingDraw(sxMenuFrameB, sxMenuFrameBCount);
        ret = sxSettingInput();
        sxSettingDraw(&sxSettingAdvertise[sxConfig.advertise], sxSettingTitleCount);
        sxSettingDraw(&sxSettingArea[sxConfig.area], sxSettingTitleCount);
        sxSettingDraw(&sxSettingLanguage[sxConfig.language], sxSettingTitleCount);
        sxSettingDraw(&sxSettingAudio[sxConfig.audio], sxSettingTitleCount);
        sxSettingDraw(&sxSettingVolume[sxConfig.volume], sxSettingTitleCount);
        in = sxInputGetSystem();
        if ((in->on & 0x2000) && (in->on & 0x4000)) {
            sxSettingHold++;
            if (sxSettingHold == 300) {
                sxSettingHold = 0;
                sxSettingBootId = 1;
                sxSettingShowBootId();
            }
        } else {
            sxSettingHold = 0;
        }
        return ret;
    } else {
        sxSettingBootId = sxSettingShowBootId();
        return 1;
    }
}

void sxSettingDraw(const SX_MENU_TEXT *text, Sint32 count)
{
    Sint32 i;

    for (i = 0; i < count; i++) {
        njPrintSize(text[i].size * (Uint16)sxSysGetScreenType());
        njPrintColor(text[i].color);
        njPrintC(text[i].loc, text[i].str);
    }
}

/* move the cursor and change the value under it; returns 0 on SAVE&EXIT */
static Uint8 sxSettingInput(void)
{
    Sint32 unused;
    Sint32 row[6] = { 6, 8, 10, 12, 14, 16 };
    Uint8 a;
    Uint8 b;
    Uint8 ret;
    SX_INPUT_SYSTEM *in;

    ret = 1;
    switch (sxMenuCursor(6, row[sxSettingCursor])) {
    case 1:
        if (++sxSettingCursor >= 6) {
            sxSettingCursor = 0;
        }
        break;
    case 2:
        if (sxSettingCursor == 0) {
            if (sxConfigAreaCount) {
                if (++sxConfigAreaIndex >= sxConfigAreaCount) {
                    sxConfigAreaIndex = 0;
                }
                sxConfig.area = sxConfigAreaTable[sxConfigAreaIndex];
            } else {
                sxConfig.area++;
                if (sxConfig.area == 3) {
                    sxConfig.area = 0;
                }
            }
            sxSettingSound = 0;
            sxConfigLanguageIndex = 0;
            sxConfig.language = sxConfigLanguageTable[sxConfig.area][sxConfigLanguageIndex];
        } else if (sxSettingCursor == 1) {
            if (sxConfigLanguageCount[sxConfig.area]) {
                sxConfigLanguageIndex++;
                if (sxConfigLanguageIndex >= sxConfigLanguageCount[sxConfig.area]) {
                    sxConfigLanguageIndex = 0;
                }
                sxConfig.language = sxConfigLanguageTable[sxConfig.area][sxConfigLanguageIndex];
            } else {
                sxConfig.language++;
                if (sxConfig.language == 7) {
                    sxConfig.language = 0;
                }
            }
            sxSettingSound = 0;
        } else if (sxSettingCursor == 2) {
            if (sxConfig.advertise == 1) {
                sxConfig.advertise = 0;
                sxSettingSound = 0;
            } else {
                sxConfig.advertise++;
                sxSettingSound = 0;
            }
        } else if (sxSettingCursor == 3) {
            if (sxConfig.audio == 1) {
                sxConfig.audio = 0;
                sdSndSetPanMode(0);
                sxSettingSound = 1;
            } else {
                sxConfig.audio++;
                sdSndSetPanMode(1);
                sxSettingSound = 1;
            }
        } else if (sxSettingCursor == 4) {
            if (sxConfig.volume == 15) {
                sxConfig.volume = 0;
                sdSndSetMasterVol(sxConfig.volume);
                sxSettingSound = 1;
            } else {
                sxConfig.volume++;
                sdSndSetMasterVol(sxConfig.volume);
                sxSettingSound = 1;
            }
        } else if (sxSettingCursor == 5) {
            sxSettingCursor = 0;
            sxSettingSound = 0;
            ret = 0;
            sxBackupSaveConfig(0x240);
        }
        break;
    default:
        break;
    }
    sxSoundTestPlay(sxSettingSound);
    return ret;
}

void sxConfigGet(SX_SYSTEM_CONFIG *out)
{
    out->advertise = sxConfig.advertise;
    out->area = sxConfig.area;
    out->language = sxConfig.language;
    out->audio = sxConfig.audio;
    out->volume = sxConfig.volume;
}

SX_SYSTEM_CONFIG *sxConfigGetPtr(void)
{
    return &sxConfig;
}

static Sint32 sxSettingShowBootId(void)
{
    Uint8 data[64];
    Uint8 i;
    Uint8 ret;
    SX_INPUT_SYSTEM *in;

    ret = 0;
    njPrintColor(0xFFC0C0C0);
    sxSysGetBoardData(data);
    njPrint(LOCATION(4, 12), "BootID");
    for (i = 0; i < 16; i++) {
        njPrintH(LOCATION(i * 2 + 4, 14), data[i], 2);
    }
    for (i = 16; i < 32; i++) {
        njPrintH(LOCATION((i - 16) * 2 + 4, 15), data[i], 2);
    }
    for (i = 32; i < 48; i++) {
        njPrintH(LOCATION((i - 32) * 2 + 4, 16), data[i], 2);
    }
    for (i = 48; i < 64; i++) {
        njPrintH(LOCATION((i - 48) * 2 + 4, 17), data[i], 2);
    }
    sxMenuDraw(sxMenuExitText, sxMenuExitTextCount);
    if ((in = sxInputGetSystem())->press == 0x2000) {
        return 0;
    }
    return 1;
}
