/*
 * sx_Gun - light guns: when to latch the beam position, and turning what the gun reports
 * into screen coordinates.
 *
 * Matches KOF XI (0x8C0FD3E8, 2396 bytes). Every sx... name here is ours.
 *
 * Only one gun can be read per frame (the screen is flashed and the beam position latched),
 * so when both ask in the same frame they take turns. A reading equal to the one before is
 * taken as "no light seen". The raw reading is turned into a screen position by two straight
 * lines through three calibration points; the library has tables for three kinds of screen
 * and the game can give its own.
 */
#include "sx_build.h"
typedef unsigned char  Uint8;
typedef unsigned short Uint16;
typedef signed short   Sint16;
typedef signed long    Sint32;
typedef unsigned long  Uint32;

/* Shinobi */
typedef struct {
    Uint32 id;
    Uint32 support;
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
} PDS_PERIPHERAL;

const PDS_PERIPHERAL *pdGetPeripheral(Uint32 port);
void pdGunEnter(Sint32 mode);
void pdGunSetTrigger(Sint32 port);
void pdGunSetFlashColor(Uint32 color);
void pdGunSetCallback(Sint32 (*func)(void));
Sint32 pdGunGetLatchedPort(void);
void pdGunGetPosition(Sint32 *x, Sint32 *y);

typedef struct {
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
} SX_BUTTONS;

typedef struct {
    SX_BUTTONS btn;
    Sint32 valid;       /* the position below is on the screen */
    Sint32 rawX;        /* as the gun reported it, or -1 */
    Sint32 rawY;
    Sint32 x;           /* screen position, 0 at the middle; 999 when not valid */
    Sint32 y;
    Sint32 latched;     /* a position came in this frame */
    Sint32 trigger;     /* pulled this frame */
    Sint32 hold;        /* held */
} SX_INPUT_GUN;

/* how each gun decides to latch */
typedef struct {
    Sint32 mode;        /* 0: when the trigger is pulled, 1: every "rate" frames while held,
                           2: every "rate" frames */
    Uint32 rate;
    Uint32 count;
} SX_GUN_STATE;

Uint8 sxSysGetDevice(Uint8 port);
Sint32 sxSysGetDeviceNo(Uint32 port);

extern SX_INPUT_GUN sxInputGun[2];

/* calibration: screen and raw gun positions of the three reference points */
const Sint32 sxGunTableScrX[3][3] = { { -320, 0, 320 }, { -312, 0, 312 }, { -156, 0, 156 } };
const Sint32 sxGunTableScrY[3][3] = { { -240, 0, 240 }, { -208, 0, 208 }, { -104, 0, 104 } };
const Sint32 sxGunTableRawX[3][3] = { { 409, 695, 1013 }, { 295, 620, 891 }, { 295, 620, 891 } };
const Sint32 sxGunTableRawY[3][3] = { { 82, 300, 519 }, { 45, 152, 254 }, { 45, 152, 254 } };

static const char *const sxGunVer = "\nsx_Gun Ver " SXV_GUN "\n";

Uint8 sxGunTurn = 0;

Uint32 sxGunFlashColor;
Sint32 sxGunLastX;
Sint32 sxGunLastY;
Sint32 sxGunValue;
Sint32 sxGunBoth;
SX_GUN_STATE sxGunState[2];
const Sint32 *sxGunRawX[2];
const Sint32 *sxGunRawY[2];
const Sint32 *sxGunScrX[2];
const Sint32 *sxGunScrY[2];
Uint8 sxGunOn[2];
Uint8 sxGunFlag;
void (*sxGunUser)(void);


Sint32 sxGunCallback(void);
static Sint32 sxGunScreenIndex(Sint32 screen);

SX_INPUT_GUN *sxGunGet(Sint32 no)
{
    return &sxInputGun[no];
}

void sxGunSetFlashColor(Uint32 color)
{
    sxGunFlashColor = color;
    pdGunSetFlashColor(sxGunFlashColor);
}

void sxGunSetMode(Sint32 no, Sint32 mode)
{
    sxGunState[no].mode = mode;
}

void sxGunSetRate(Sint32 no, Uint32 rate)
{
    sxGunState[no].rate = rate;
    sxGunState[no].count = 0;
}

void sxGunInit(Sint32 screen, Sint32 mode)
{
    Uint8 i;

    pdGunEnter(mode);
    sxGunSetFlashColor(0xFF808080);
    pdGunSetCallback(sxGunCallback);
    screen = sxGunScreenIndex(screen);
    for (i = 0; i < 2; i++) {
        sxGunRawX[i] = sxGunTableRawX[screen];
        sxGunRawY[i] = sxGunTableRawY[screen];
        sxGunScrX[i] = sxGunTableScrX[screen];
        sxGunScrY[i] = sxGunTableScrY[screen];
        sxGunState[i].mode = 1;
        sxGunState[i].rate = 6;
        sxGunState[i].count = 0;
        sxGunOn[i] = 1;
        sxGunFlag = 0;
    }
}

/* straight line through the middle point and one end: raw[] and scr[] are left, middle, right */
/* three calibration points: left or top, middle, right or bottom */
typedef struct {
    Sint32 a, b, c;
} SX_GUN_LINE;
static Sint32 sxGunScale(Sint32 value, SX_GUN_LINE *raw, SX_GUN_LINE *scr)
{
    if ((raw->c > raw->a ? 0 : 1) ^ (raw->b > value ? 0 : 1)) {
        if (raw->c == raw->b) {
            return 0;
        } else {
            return (value - raw->b) * (scr->c - scr->b) / (raw->c - raw->b) + scr->b;
        }
    } else {
        if (raw->a == raw->b) {
            return 0;
        } else {
            return (value - raw->b) * (scr->a - scr->b) / (raw->a - raw->b) + scr->b;
        }
    }
}

static Sint32 sxGunScaleIn(Sint32 value, Sint32 *raw, Sint32 *scr, Sint32 min, Sint32 max, Sint32 *ok)
{
    Sint32 r;

    r = sxGunScale(value, (SX_GUN_LINE *)raw, (SX_GUN_LINE *)scr);
    if (r < min) {
        *ok = 0;
        return 0;
    } else if (r > max) {
        *ok = 0;
        return 0;
    }
    *ok = 1;
    return r;
}

/* once a frame: take the position Shinobi latched, if any */
void sxGunRead(void)
{
    Uint8 i;
    Sint32 port;
    Sint32 x;
    Sint32 y;
    Sint32 no;
    SX_INPUT_GUN *gun;
    Sint32 okX;
    Sint32 okY;
    Sint32 unused;
    Sint32 ports[2] = { 12, 18 };

    for (i = 0; i < 2; i++) {
        sxInputGun[i].latched = 0;
    }
    port = pdGunGetLatchedPort();
    if (port >= 0) {
        no = sxSysGetDeviceNo(port);
        gun = &sxInputGun[no];
        pdGunGetPosition(&x, &y);
        if (x < 200) {
            x += 857;
        }
        gun->latched = 1;
        if (sxGunLastX == x && sxGunLastY == y) {
            gun->valid = 0;
            gun->rawX = -1;
            gun->rawY = -1;
            gun->x = 999;
            gun->y = 999;
        } else {
            gun->rawX = x;
            gun->rawY = y;
            gun->x = sxGunScaleIn(x, sxGunRawX[no], sxGunScrX[no], sxGunScrX[no][0], sxGunScrX[no][2] - 1, &okX);
            gun->y = sxGunScaleIn(y, sxGunRawY[no], sxGunScrY[no], sxGunScrY[no][0], sxGunScrY[no][2] - 1, &okY);
            gun->valid = (okX && okY) ? 1 : 0;
        }
        sxGunLastX = x;
        sxGunLastY = y;
    }
}

/* called by Shinobi each frame: decide which gun, if any, gets the beam this frame */
Sint32 sxGunCallback(void)
{
    Sint32 ports[2] = { 12, 18 };
    Sint32 i;
    const PDS_PERIPHERAL *per;
    Uint8 fire[4];
    Uint8 unused;

    unused = 0;
    for (i = 0; i < 2; i++) {
        fire[i] = 0;
        if (sxSysGetDevice(ports[i]) != 3) {
            continue;
        }
        if (!sxGunOn[i]) {
            continue;
        }
        per = pdGetPeripheral(ports[i]);
        switch (sxGunState[i].mode) {
        case 1:
            if (per->on & 4) {
                if (sxGunState[i].count++ >= sxGunState[i].rate) {
                    sxGunState[i].count = 0;
                    fire[i] = 1;
                }
            }
            break;
        case 2:
            if (sxGunBoth == 0) {
                sxGunState[i].count++;
            }
            if (sxGunState[i].count >= sxGunState[i].rate) {
                fire[i] = 1;
            }
            break;
        case 0:
        default:
            if (per->press & 4) {
                fire[i] = 1;
            }
            break;
        }
    }
    if (fire[0] == 1 && fire[1] == 1) {
        if (sxGunBoth == 0) {
            sxGunTurn = sxGunTurn ^ 1;
        }
        pdGunSetTrigger(ports[sxGunTurn]);
        sxGunBoth++;
    } else {
        if (fire[0] == 1) {
            pdGunSetTrigger(ports[0]);
        }
        if (fire[1] == 1) {
            pdGunSetTrigger(ports[1]);
        }
    }
    if (sxGunUser) {
        sxGunUser();
    }
    return 0;
}

/* the game's own calibration: three raw readings and the three screen positions they stand for */
void sxGunSetTables(Sint32 no, Sint32 *rawX, Sint32 *rawY, Sint32 *scrX, Sint32 *scrY)
{
    sxGunRawX[no] = rawX;
    sxGunRawY[no] = rawY;
    sxGunScrX[no] = scrX;
    sxGunScrY[no] = scrY;
}

static Sint32 sxGunScreenIndex(Sint32 screen)
{
    switch (screen) {
    case 1:
        return 0;
    case 0:
        return 1;
    default:
        return 1;
    }
}

void sxGunSetUser(void (*func)(void))
{
    sxGunUser = func;
}

Sint32 sxGunEnable(Uint32 no)
{
    if (no > 2 || no < 0) {
        return -1;
    }
    sxGunOn[no] = 1;
    return 0;
}

Sint32 sxGunDisable(Uint32 no)
{
    if (no > 2 || no < 0) {
        return -1;
    }
    sxGunOn[no] = 0;
    return 0;
}

void sxGunSetValue(Sint32 value)
{
    sxGunValue = value;
}

/* once a frame: the triggers */
void sxGunReadTrigger(void)
{
    Sint32 ports[2] = { 12, 18 };
    const PDS_PERIPHERAL *per;
    Uint32 i;
    SX_INPUT_GUN *gun;

    for (i = 0; i < 2; i++) {
        sxInputGun[i].trigger = 0;
        sxInputGun[i].hold = 0;
    }
    for (i = 0; i < 2; i++) {
        per = pdGetPeripheral(ports[i]);
        if (per->press & 4) {
            gun = &sxInputGun[i];
            gun->trigger = 1;
        }
        if (per->on & 4) {
            gun = &sxInputGun[i];
            gun->hold = 1;
        }
    }
}

void sxGunSetLast(Sint32 x, Sint32 y)
{
    sxGunLastX = x;
    sxGunLastY = y;
    return;
}

void sxGunFrame(void)
{
    Uint32 i;

    sxGunBoth = 0;
    for (i = 0; i < 2; i++) {
        if (sxGunState[i].count >= sxGunState[i].rate) {
            sxGunState[i].count = 0;
        }
    }
    return;
}
