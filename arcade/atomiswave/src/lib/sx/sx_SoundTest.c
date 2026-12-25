/*
 * sx_SoundTest - the SOUND TEST page of the operator's menu, and the start-up of Sega's sound
 * library for the board's own menus.
 *
 * Matches KOF XI (0x8C104460, 1,576 bytes), NGBC (0x8C12F1A0) and NeoWave (0x8C21FF14);
 * Hokuto no Ken has another build (44% alike). Every sx... name here is ours.
 *
 * sxSoundTestInit starts the sound library with its built-in driver and downloads
 * TESTSOUND.MLT from the disc; the test tune is MIDI sequence 0 of bank 0. The page has two
 * forms, chosen by the audio mode of the SYSTEM settings: mono (START, STOP, EXIT) and stereo
 * (RIGHT, LEFT, CENTER, STOP, EXIT, panned fully right, fully left or centre).
 * sxSoundTestPlay plays the same tune, centred, for the advertise-sound item of the SYSTEM
 * page.
 *
 * Kept as in the original: "ABC.DAT" is opened and never closed; when the read of the tune
 * times out (-21) the retry reads into the driver's buffer with an uninitialised sector
 * count; and the tune's buffer is freed even when the file was not found.
 */
#include "sx_build.h"
typedef unsigned char  Uint8;
typedef signed char    Sint8;
typedef unsigned short Uint16;
typedef signed long    Sint32;
typedef unsigned long  Uint32;

/* Sega's sound and GD-ROM libraries (sg_sd.h, sg_gd.h, sg_malloc.h) */
typedef struct {
    Uint8 m_Major;
    Uint8 m_Minor;
    Uint8 m_Debug;
    Uint8 rsv;
} SDS_VER;
typedef void *SDMEMBLK;
typedef void *SDMIDI;
typedef void *GDFS;

Sint32 sdLibInit(void *arg1, Sint32 arg2, Sint32 arg3);
Sint32 sdDrvGetBuildinImage(void **drv_ptr, Sint32 *drv_sz, SDS_VER *drv_ver);
Sint32 sdDrvInit(SDMEMBLK handle);
Sint32 sdSysFinish(void);
Sint32 sdMemBlkCreate(SDMEMBLK *handle);
Sint32 sdMemBlkDestroy(SDMEMBLK handle);
Sint32 sdMemBlkSetPrm(SDMEMBLK handle, const void *src_blk_ptr, Sint32 src_blk_sz, void *callback_func, const void *callback_first_arg);
Sint32 sdMltDownload(SDMEMBLK handle);
Sint32 sdMidiOpen(SDMIDI *handle);
Sint32 sdMidiClose(SDMIDI handle);
Sint32 sdMidiSeqPlay(SDMIDI handle, Sint8 bank_num, Sint8 data_num, Sint8 priority);
Sint32 sdMidiSeqStop(SDMIDI handle);
Sint32 sdMidiSetPan(SDMIDI handle, Sint8 pan, Sint32 fade_time);
Sint32 sdSndSetPanMode(Sint32 mode);
Sint32 sdSndSetMasterVol(Sint8 vol);
GDFS gdFsOpen(const char *fname, void *dirrec);
void gdFsClose(GDFS gdfs);
Sint32 gdFsGetFileSize(GDFS gdfs, Sint32 *fsize);
Sint32 gdFsRead(GDFS gdfs, Sint32 nsct, void *buf);
void *syMalloc(Uint32 size);
void syFree(void *ptr);
void syMallocStat(Uint32 *wholeFreeSize, Uint32 *biggestFreeBlockSize);
void *memcpy(void *dst, const void *src, unsigned long size);

void njSetBackColor(Uint32 a, Uint32 b, Uint32 c);

typedef struct {
    Uint16      size;
    Uint32      color;
    Sint32      loc;
    const char *str;
} SX_MENU_TEXT;

typedef struct {
    Uint8 advertise;
    Uint8 area;
    Uint8 language;
    Uint8 audio;        /* 0 mono, 1 stereo */
    Uint8 volume;
} SX_SYSTEM_CONFIG;

void sxMenuDraw(const void *text, Sint32 count);
Sint32 sxMenuCursor(Sint32 x, Sint32 y);
void sxConfigGet(SX_SYSTEM_CONFIG *out);

extern const SX_MENU_TEXT sxMenuFrameA[];
extern const Sint32 sxMenuFrameACount;
extern const SX_MENU_TEXT sxMenuFrameB[];
extern const Sint32 sxMenuFrameBCount;
#define LOCATION(x, y)  (((x) << 16) | (y))

const SX_MENU_TEXT sxSoundMonoText[] = {
    { 16, 0xFF00C000, LOCATION(5, 1), "SOUND TEST" },
    { 8, 0xFFC0C0C0, LOCATION(18, 8), "START" },
    { 8, 0xFFC0C0C0, LOCATION(18, 10), "STOP" },
    { 8, 0xFFC0C0C0, LOCATION(18, 12), "EXIT" },
};
const Sint32 sxSoundMonoTextCount = 4;
const SX_MENU_TEXT sxSoundStereoText[] = {
    { 16, 0xFF00C000, LOCATION(5, 1), "SOUND TEST" },
    { 8, 0xFFC0C0C0, LOCATION(18, 8), "RIGHT" },
    { 8, 0xFFC0C0C0, LOCATION(18, 10), "LEFT" },
    { 8, 0xFFC0C0C0, LOCATION(18, 12), "CENTER" },
    { 8, 0xFFC0C0C0, LOCATION(18, 14), "STOP" },
    { 8, 0xFFC0C0C0, LOCATION(18, 16), "EXIT" },
};
const Sint32 sxSoundStereoTextCount = 6;

static const char *const sxSoundTestVer = "\nsx_SoundTest Ver " SXV_SOUNDTEST "\n";

Uint32 sxSoundMonoCursor = 0;
Uint32 sxSoundStereoCursor = 0;

SDMIDI sxSoundMidi;
Sint32 sxSoundWant;                 /* 1 play, 0 stop */
Uint8 sxSoundSide;                  /* 0 right, 1 left, 2 centre */
Uint8 sxSoundPlaying;
Uint8 sxSoundPanDone;
Uint8 sxSoundModeSet;
extern Uint8 sxSoundAdvertise;      /* the SYSTEM page's advertise sound is playing */

Sint32 sxSoundTestMono(void);
Sint32 sxSoundTestStereo(void);
void sxSoundTestUpdate(void);
Sint32 sxSoundTestBytes(Sint32 size);

/* the SOUND TEST page, mono or stereo as the SYSTEM settings say; returns 0 on EXIT */
Sint32 sxSoundTestExec(void)
{
    Sint32 ret;
    SX_SYSTEM_CONFIG config;

    njSetBackColor(0, 0, 0);
    sxMenuDraw(sxMenuFrameA, sxMenuFrameACount);
    sxMenuDraw(sxMenuFrameB, sxMenuFrameBCount);
    sxConfigGet(&config);
    switch (config.audio) {
    case 0:
        if (!sxSoundModeSet) {
            sdSndSetPanMode(0);
            sxSoundModeSet = 1;
        }
        ret = sxSoundTestMono();
        break;
    case 1:
        if (!sxSoundModeSet) {
            sdSndSetPanMode(1);
            sxSoundModeSet = 1;
        }
        ret = sxSoundTestStereo();
        break;
    default:
        return 0;
    }
    sxSoundTestUpdate();
    return ret;
}

/* START, STOP, EXIT */
Sint32 sxSoundTestMono(void)
{
    sxMenuDraw(sxSoundMonoText, sxSoundMonoTextCount);
    switch (sxMenuCursor(16, sxSoundMonoCursor * 2 + 8)) {
    case 1:
        if (++sxSoundMonoCursor > 2) {
            sxSoundMonoCursor = 0;
        }
        break;
    case 2:
        if (sxSoundMonoCursor == 2) {
            sxSoundMonoCursor = 0;
            sxSoundWant = 0;
            sxSoundModeSet = 0;
            return 0;
        } else {
            switch (sxSoundMonoCursor) {
            case 0:
                sxSoundWant = 1;
                break;
            case 1:
                sxSoundWant = 0;
                break;
            }
        }
        break;
    default:
        break;
    }
    return 1;
}

/* RIGHT, LEFT, CENTER, STOP, EXIT */
Sint32 sxSoundTestStereo(void)
{
    sxMenuDraw(sxSoundStereoText, sxSoundStereoTextCount);
    switch (sxMenuCursor(16, sxSoundStereoCursor * 2 + 8)) {
    case 1:
        if (++sxSoundStereoCursor > 4) {
            sxSoundStereoCursor = 0;
        }
        break;
    case 2:
        if (sxSoundStereoCursor == 4) {
            sxSoundStereoCursor = 0;
            sxSoundWant = 0;
            sxSoundModeSet = 0;
            return 0;
        } else {
            switch (sxSoundStereoCursor) {
            case 0:
                sxSoundWant = 1;
                sxSoundSide = 0;
                sxSoundPanDone = 0;
                break;
            case 1:
                sxSoundWant = 1;
                sxSoundSide = 1;
                sxSoundPanDone = 0;
                break;
            case 2:
                sxSoundWant = 1;
                sxSoundSide = 2;
                sxSoundPanDone = 0;
                break;
            case 3:
                sxSoundWant = 0;
                sxSoundSide = 2;
                sxSoundPanDone = 0;
                break;
            }
        }
        break;
    default:
        break;
    }
    return 1;
}

/* start the sound library with its built-in driver and load TESTSOUND.MLT from the disc */
void sxSoundTestInit(void)
{
    void *drv;
    void *drvCopy;
    void *data;
    Sint32 unusedSize;
    Sint32 drvSize;
    Sint32 fileSize;
    Sint32 bytes;
    GDFS gdfs;
    SDMEMBLK blk;
    Sint32 err;
    SX_SYSTEM_CONFIG config;
    SDS_VER ver;
    Uint32 freeSize;
    Uint32 bigSize;

    drv = 0;
    gdfs = gdFsOpen("ABC.DAT", 0);
    sdLibInit(0, 0, 0);
    sdDrvGetBuildinImage(&drv, &drvSize, &ver);
    drvCopy = syMalloc(drvSize + 32);
    memcpy(drvCopy, drv, drvSize);
    sdMemBlkCreate(&blk);
    sdMemBlkSetPrm(blk, drvCopy, drvSize, (void *)-1, 0);
    sdDrvInit(blk);
    gdfs = gdFsOpen("TESTSOUND.MLT", 0);
    if (gdfs) {
        gdFsGetFileSize(gdfs, &fileSize);
        bytes = sxSoundTestBytes(fileSize);
        syMallocStat(&freeSize, &bigSize);
        data = syMalloc(bytes);
        err = gdFsRead(gdfs, bytes / 2048, data);
        if (err == -21) {
            gdFsRead(gdfs, unusedSize / 2048, drvCopy);
        }
        sdMemBlkSetPrm(blk, data, fileSize, (void *)-1, 0);
        sdMltDownload(blk);
        gdFsClose(gdfs);
    }
    sdMemBlkDestroy(blk);
    syFree(drvCopy);
    syFree(data);
    sdMidiOpen(&sxSoundMidi);
    sxSoundWant = 0;
    sxSoundPanDone = 0;
    sxSoundPlaying = 0;
    sxSoundModeSet = 0;
    sxSoundAdvertise = 0;
    sxConfigGet(&config);
    sdSndSetPanMode(config.audio);
    sdSndSetMasterVol(config.volume);
}

void sxSoundTestExit(void)
{
    sdMidiClose(sxSoundMidi);
    sdSysFinish();
}

/* once a frame from the page: start, stop and pan the test tune */
void sxSoundTestUpdate(void)
{
    if (sxSoundWant == 1 && sxSoundPlaying == 0) {
        sdMidiSeqPlay(sxSoundMidi, 0, 0, 0);
        sxSoundPlaying = 1;
    }
    if (sxSoundWant == 0) {
        sdMidiSeqStop(sxSoundMidi);
        sxSoundPlaying = 0;
    }
    if (sxSoundPanDone == 0) {
        switch (sxSoundSide) {
        case 0:
            sdMidiSetPan(sxSoundMidi, 127, 0);
            sxSoundPanDone = 1;
            break;
        case 1:
            sdMidiSetPan(sxSoundMidi, -127, 0);
            sxSoundPanDone = 1;
            break;
        case 2:
            sdMidiSetPan(sxSoundMidi, 0, 0);
            sxSoundPanDone = 1;
            break;
        default:
            sxSoundPanDone = 1;
            break;
        }
    }
}

/* a file size rounded up to whole 2048-byte sectors */
Sint32 sxSoundTestBytes(Sint32 size)
{
    Sint32 sectors;

    sectors = (size + 2047) / 2048;
    return sectors * 2048;
}

/* the SYSTEM page's advertise sound: play (1) or stop (0) the test tune, centred */
void sxSoundTestPlay(Uint8 on)
{
    Sint32 unused;

    if (on == 1 && sxSoundAdvertise == 0) {
        sdMidiSetPan(sxSoundMidi, 0, 0);
        sdMidiSeqPlay(sxSoundMidi, 0, 0, 0);
        sxSoundAdvertise = 1;
    }
    if (on == 0) {
        sdMidiSeqStop(sxSoundMidi);
        sxSoundAdvertise = 0;
    }
}

void sxSoundTestNop(void)
{
}
