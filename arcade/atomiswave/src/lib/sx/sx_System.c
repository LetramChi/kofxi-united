/* sx_System Ver 0.90 (Atomiswave board library): start-up and shut-down of the board library,
 * which device each Maple port carries, the test switch, running time, video mode and aspect,
 * the board's serial number, software reset, and the wait for the vertical blank.
 *
 * Code: 2592 bytes, identical outside relocations to KOF XI 0x8C0F6084 (build of Jun 10 2005)
 * with SHC 5.1 Release 13 and the options in ./options. Not reproduced yet: the module's data.
 * The sy*, pd*, nj*, km* and sd* names are Sega's, from the Katana SDK; every sx* name is ours
 * (the cable comes from syVideoGetCableType, src/lib/shinobi_aw/syVideo.c). */
typedef unsigned char Uint8;
typedef unsigned long Uint32;
typedef signed long   Sint32;

#ifdef SXD_SYSTEM_SYSTEMX
#define SX_DEVICE_PORT (*(Uint8 *)0xA0600284)
#else
#define SX_DEVICE_PORT (*(volatile Uint8 *)0xA0600284)
#endif

Uint32 syCallbackAddHandler(Uint32 type, void (*func)(void), Sint32 pri, void *arg);
void syCallbackDeleteHandler(Uint32 id);
void pdSetIntFunction(void (*func)(void));

void sxIntVblank(void);
void sxIntPeripheral(void);
Sint32 sxSramSetAppTop(Sint32 top);
void sxSramMakeCrcTable(void);
Sint32 sxSramInit(void);
void sxCreditInit(void);
void sxCoinInit(void);
void sxBackupDisable(void);
void sxBackupClearFlagB(void);
Sint32 sxBackupRestoreTime(Sint32 size);
void sxBackupRestoreConfig(Sint32 size);
void sxBookInit(void);
void sxBackupEnable(void);
void sxBackupSetFlagB(void);

typedef unsigned short Uint16;
typedef signed short   Sint16;

/* from Shinobi (sg_pad.h) */
typedef struct PDS_PERIPHERALINFO PDS_PERIPHERALINFO;
typedef struct {
    Uint32 id;
    Uint32 support;
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
    Uint16 r;
    Uint16 l;
    Sint16 x1;
    Sint16 y1;
    Sint16 x2;
    Sint16 y2;
    char  *name;
    void  *extend;
    Uint32 old;
    PDS_PERIPHERALINFO *info;
} PDS_PERIPHERAL;

const PDS_PERIPHERAL *pdGetPeripheral(Uint32 port);
void pdExecPeripheralServer(void);
void njWaitVBlank(void);
/* SystemX line only: a function of a library not identified yet (FotNS 0x8C15BADC) that replaces
 * a vertical-blank chain handler (syChain 0x900, priority 88); the name is ours */
void sxXSetVSyncFunc(void (*func)(void));
Sint32 syVideoGetCableType(void);
int strlen(const Uint8 *s);
int strcmp(const Uint8 *a, const Uint8 *b);
void *memset(void *dst, int c, Uint32 size);

/* from sx_Input */
typedef struct {
    Uint8  meter;
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
} SX_INPUT_SYSTEM;

SX_INPUT_SYSTEM *sxInputGetSystem(void);

typedef struct {
    Uint32 frame;
    Uint32 over;
} SX_SYSTEM_TIME;

typedef struct {
    Uint32 frame;
    Uint32 over;
    Uint32 count;
} SX_SYSTEM_TIMES;


typedef struct {
    Uint8  second;
    Uint8  minute;
    Uint8  hour;
    Uint16 day;
} SX_PLAYTIME;

typedef signed char Sint8;

typedef struct {
    Sint8 item[8];
} SX_CONFIG;

SX_CONFIG *sxConfigGetPtr(void);
void sdSndSetMasterVol(Sint32 vol);
void njSetAspect(float x, float y);

void kmGetCurrentScanline(Sint32 *line);


static void sxSysCalcPlayTime(SX_PLAYTIME *time);
static Sint32 sxSysGetVideoMode(void);


extern void (*sxIntVblankFunc)(void);
extern void (*sxIntPeripheralFunc)(void);
extern void (*sxGunUser)(void);     /* sx_Gun: the game's light-gun handler */
/* sx_Coin's work area; only its 'active' member is used here */
extern struct {
    Uint8  unk_00[0x28];
    Sint32 active;
} sxCoinWork;

/* names a player may not enter */
Uint8 *sxSysBadName[] = { "SEX", "KKK", "XXX", "XX ", " XX", "XX", "X X" };

#if defined(SXD_SYSTEM_SYSTEMX_2005_03)
static const char *const sxSysVer = "\nsx_System Ver 0.90 Build:Mar 24 2005 15:08:38\n";
#elif defined(SXD_SYSTEM_SYSTEMX_2003_12)
static const char *const sxSysVer = "\nsx_System Ver 0.90 Build:Dec 01 2003 13:46:23\n";
#elif defined(SXD_SYSTEM_2004_05)
static const char *const sxSysVer = "\nsx_System Ver 0.90 Build:May 28 2004 09:18:06\n";
#elif defined(SXD_SYSTEM_2005_03)
static const char *const sxSysVer = "\nsx_System Ver 0.90 Build:Mar 24 2005 15:04:50\n";
#else
static const char *const sxSysVer = "\nsx_System Ver 0.90 Build:Jun 10 2005 15:09:49\n";
#endif

Uint8 sxSysTestLock = 0;
#ifndef SXD_SYSTEM_SYSTEMX_2003_12
void (*sxSysWaitFunc)(void) = 0;
Uint16 sxSysWaitLine = 400;
#endif
Uint8 sxSysTestHold = 0;
Uint8 sxSysTestAsked = 0;

SX_SYSTEM_TIME sxSysTime;
Uint32 sxSysCount;
Sint32 sxSysCounting;
Sint32 sxSysVideoMode;
float sxSysAspectX;
float sxSysAspectY;
Sint32 sxSysBackupId;
static Sint32 sxSysUnused;
Uint32 sxSysVblankId;

void sxSysStop(void);

void sxSysInit(void)
{
    Sint32 unused;

    sxBackupDisable();
    sxBackupClearFlagB();
#ifdef SXD_SYSTEM_SYSTEMX
    sxXSetVSyncFunc(sxIntVblank);       /* the SystemX line hooks the vertical blank elsewhere */
#ifdef SXD_SYSTEM_SYSTEMX_2003_12
    pdSetIntFunction(sxIntPeripheral);
#endif
#else
    sxSysVblankId = 0;
    sxSysVblankId = syCallbackAddHandler(0x900, sxIntVblank, 16, 0);
#endif
#ifdef SXD_SYSTEM_2004_05
    pdSetIntFunction(sxIntPeripheral);  /* moved to sxInputInit in the 2005 builds */
#endif
    sxIntVblankFunc = 0;
    sxIntPeripheralFunc = 0;
    sxGunUser = 0;
    sxCoinWork.active = 1;
    sxSramSetAppTop(0x2000);
    sxSramMakeCrcTable();
    sxCreditInit();
    sxCoinInit();
    sxSysBackupId = sxBackupRestoreTime(0xE0);
    sxBackupRestoreConfig(0x240);
    sxBookInit();
    sxBackupEnable();
    sxBackupSetFlagB();
#ifdef SXD_SYSTEM_SYSTEMX_2005_03
    pdExecPeripheralServer();
#endif
}

void sxSysExit(void)
{
    sxSysStop();
    pdSetIntFunction(0);
#ifdef SXD_SYSTEM_SYSTEMX
    sxXSetVSyncFunc(0);
#else
    syCallbackDeleteHandler(sxSysVblankId);
#endif
    sxSramInit();
}

/* 1 stick, 2 mouse or trackball, 3 gun. Only ports 2 and 3 can carry something else than a
 * stick, and the board's device register says what. */
Uint8 sxSysGetDevice(Uint8 port)
{
    Uint8 dev = SX_DEVICE_PORT;

    if (port == 12) {
        if (dev & 0x20) {
            return 2;
        }
        if (dev & 0x10) {
            return 3;
        }
    }
    if (port == 18) {
        if (dev & 0x80) {
            return 2;
        }
        if (dev & 0x40) {
            return 3;
        }
    }
    return 1;
}

Sint32 sxSysGetPlayerNo(Uint32 port)
{
    switch (port) {
    case 0:
        return 0;
    case 6:
        return 1;
    case 12:
        return 2;
    case 18:
        return 3;
    default:
        return -1;
    }
}

Sint32 sxSysGetDeviceNo(Uint32 port)
{
    switch (port) {
    case 12:
        return 0;
    case 18:
        return 1;
    default:
        return -1;
    }
}

Sint32 sxSysIsCableOk(void)
{
    switch (syVideoGetCableType()) {
#ifdef SXD_SYSTEM_SYSTEMX
    case 1:
        return 1;
    case 0:
#else
    case 0:
        return 1;
    case 3:
#endif
    default:
        return 0;
    }
}

/* The test switch: -1 once when the test menu is asked for */
Sint32 sxSysCheckTest(void)
{
    SX_INPUT_SYSTEM *sys;
    char unused[32];

    if (sxSysTestAsked == 1) {
        sxSysTestAsked = 0;
        return 0;
    }
    sys = sxInputGetSystem();
    if (sys->on & 0x2000) {
        sxSysTestHold = 1;
        return 0;
    } else if (sys->release & 0x2000) {
        if (sys->on & 0x4000) {
            sxSysTestHold = 1;
        } else {
            sxSysTestHold = 0;
        }
        return 0;
    } else if (sys->release & 0x4000) {
        if (sxSysTestHold == 0 && sxSysTestLock == 0) {
            sxSysTestAsked = 1;
            return -1;
        } else {
            sxSysTestHold = 0;
            return 0;
        }
    }
    return 0;
}

Sint32 sxSysCheckButton(void)
{
    const PDS_PERIPHERAL *per = 0;

#ifdef SXD_SYSTEM_SYSTEMX
    pdExecPeripheralServer();
    pdExecPeripheralServer();
    pdExecPeripheralServer();
#else
    pdExecPeripheralServer();
    njWaitVBlank();
#endif
    per = pdGetPeripheral(6);
    if (per->on & 0x100) {
        return 0;
    }
    return 1;
}

static void sxSysToUpper(Uint8 *dst, Uint8 *src)
{
    Uint32 i;
    Uint32 len;

    len = strlen(src);
    for (i = 0; i < len; i++) {
        if (src[i] > 0x60 && src[i] < 0x7B) {
            dst[i] = src[i] + 0xE0;
        } else {
            dst[i] = src[i];
        }
    }
}

Sint32 sxSysIsBadName(Uint8 *name)
{
    Uint8 buf[4];
    Uint8 i;
    Uint8 count = 7;

    memset(buf, 0, 4);
    sxSysToUpper(buf, name);
    if (strlen(buf) > 3) {
        return -1;
    }
    for (i = 0; i < count; i++) {
        if (!strcmp(buf, sxSysBadName[i])) {
            return 1;
        }
    }
    return 0;
}

/* a 64-bit frame count */
void sxSysVblank(void)
{
    if (sxSysTime.frame == 0xFFFFFFFF) {
        if (sxSysTime.over < 0xFFFFFFFF) {
            sxSysTime.over++;
            sxSysTime.frame = 0;
            return;
        }
        return;
    }
    sxSysTime.frame++;
}

SX_SYSTEM_TIME *sxSysGetTime(void)
{
    return &sxSysTime;
}

void sxSysGetPlayTime(SX_PLAYTIME *time)
{
    sxSysCalcPlayTime(time);
}

/* the picture's layout, from the video mode kept by sxSysSetVideoMode */
Sint32 sxSysGetScreenType(void)
{
    switch (sxSysGetVideoMode()) {
    case 0x38:
        return 2;
    case 0:
        return 1;
    case 0x30:
        return 2;
    case 0x10030:
        return 2;
    case 0x10038:
        return 2;
    case 0x10000:
        return 1;
    case 0x31:
        return 2;
    default:
        return 1;
    }
}

static Sint32 sxSysGetVideoMode(void)
{
    return sxSysVideoMode;
}

void sxSysSetVideoMode(Sint32 mode)
{
    sxSysVideoMode = mode;
}

/* software reset through Holly's reset register */
void sxSysReset(void)
{
    *(volatile Uint32 *)0xA05F6890 = 0x7611;
}

void sxSysSetAspect(float x, float y)
{
    sxSysAspectX = x;
    sxSysAspectY = y;
    njSetAspect(x, y);
}

float sxSysGetAspectX(void)
{
    return sxSysAspectX;
}

float sxSysGetAspectY(void)
{
    return sxSysAspectY;
}

/* frames since power-on as days, hours, minutes and seconds (5,184,000 frames a day) */
static void sxSysCalcPlayTime(SX_PLAYTIME *time)
{
    Uint32 lo;
    Uint32 hi;
    Uint32 rest = 0;
    Uint32 days = 0;

    lo = sxSysTime.frame;
    hi = sxSysTime.over;
    while (1) {
        days += lo / 5184000;
        rest += lo % 5184000;
        if (!hi) {
            break;
        }
        hi--;
        lo = 0xFFFFFFFF;
    }
    time->day = rest / 5184000 + days;
    if (time->day > 9999) {
        time->day = 9999;
    }
    rest = rest % 5184000;
    lo = rest / 216000;
    rest = rest % 216000;
    time->hour = lo;
    lo = rest / 3600;
    rest = rest % 3600;
    time->minute = lo;
    lo = rest / 60;
    time->second = lo;
}

void sxSysSetVolume(void)
{
    SX_CONFIG *config;

    config = sxConfigGetPtr();
    sdSndSetMasterVol(config->item[4]);
}

void sxSysCountStart(void)
{
    sxSysCounting = 1;
}

void sxSysStop(void)
{
    sxSysCounting = 0;
}

Sint32 sxSysIsCounting(void)
{
    return sxSysCounting;
}

void sxSysGetTimes(SX_SYSTEM_TIMES *out)
{
#ifdef SXD_SYSTEM_SYSTEMX
    SX_SYSTEM_TIMES *t = (SX_SYSTEM_TIMES *)&sxSysTime;  /* the time and the count as one block */

    out->frame = t->frame;
    out->over = t->over;
    out->count = t->count;
#else
    out->frame = sxSysTime.frame;
    out->over = sxSysTime.over;
    out->count = sxSysCount;
#endif
}

/* twelve bytes from the boot flash ROM at 0xA001A000 */
void sxSysGetBoardId(Uint8 *out)
{
    Uint8 i;

    for (i = 0; i < 12; i++) {
        out[i] = *(volatile Uint8 *)(0xA001A000 + i);
    }
}

static void sxSysCalcCountTime(SX_PLAYTIME *time)
{
    Uint32 lo;
    Uint32 hi;
    Uint32 rest = 0;
    Uint32 days = 0;

    lo = sxSysCount;
    days = lo / 5184000;
    rest = lo % 5184000;
    time->day = rest / 5184000 + days;
    if (time->day > 9999) {
        time->day = 9999;
    }
    rest = rest % 5184000;
    lo = rest / 216000;
    rest = rest % 216000;
    time->hour = lo;
    lo = rest / 3600;
    rest = rest % 3600;
    time->minute = lo;
    lo = rest / 60;
    time->second = lo;
}

void sxSysGetCountTime(SX_PLAYTIME *time)
{
    sxSysCalcCountTime(time);
}

/* sixty-four bytes from the boot flash ROM at 0xA0018000 */
void sxSysGetBoardData(Uint8 *out)
{
    Uint8 i;

    for (i = 0; i < 64; i++) {
        out[i] = *(volatile Uint8 *)(0xA0018000 + i);
    }
}

void sxSysTestUnlock(void)
{
    sxSysTestLock = 0;
}

void sxSysTestLockOn(void)
{
    sxSysTestLock = 1;
}

/* Wait for the vertical blank; a game can have a routine of its own called in the meantime,
 * until a given scan line. */
#ifndef SXD_SYSTEM_SYSTEMX_2003_12
/* the December 2003 build (Isuka) has no wait for a scan line */
void sxSysWaitVBlank(void)
{
    Sint32 line;

    if (sxSysWaitFunc) {
        do {
            sxSysWaitFunc();
            kmGetCurrentScanline(&line);
        } while (line < sxSysWaitLine);
    }
    njWaitVBlank();
}

void sxSysSetWaitFunc(void (*func)(void), Uint16 line)
{
    sxSysWaitFunc = func;
    sxSysWaitLine = line;
}
#endif

/* The board's serial number as text: "ABBS" and seven hexadecimal digits from the board id */
#if !defined(SXD_SYSTEM_2005_03) && !defined(SXD_SYSTEM_2004_05) && !defined(SXD_SYSTEM_SYSTEMX)
/* added in the June 2005 build (KOF XI); the March build (NGBC) ends with sxSysSetWaitFunc */
void sxSysGetSerial(Uint8 *out)
{
    Uint8 hex[] = "0123456789ABCDEF";
    Uint8 *id = (Uint8 *)0xA001A000;

    out[0] = 'A';
    out[1] = 'B';
    out[2] = 'B';
    out[3] = 'S';
    out[4] = hex[id[0] & 0xF];
    out[5] = hex[id[1] & 0xF];
    out[6] = hex[id[5] & 0xF];
    out[7] = hex[(id[6] >> 4) & 0xF];
    out[8] = hex[id[6] & 0xF];
    out[9] = hex[(id[7] >> 4) & 0xF];
    out[10] = hex[id[7] & 0xF];
}
#endif
