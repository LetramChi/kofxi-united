/* sx_Input Ver 0.90 (Atomiswave board library): players' controls, mice, guns and analogue
 * inputs. Shinobi's peripheral library does the Maple work; this module keeps the board's own
 * records: buttons remapped through a table to one layout, the test and service switches, and
 * for each frame only the buttons that stayed down on every Maple sample.
 *
 * Code: 2756 bytes, identical outside relocations to KOF XI 0x8C0F525C (build of Apr 08 2005)
 * and NGBC 0x8C11C258 (Mar 24 2005); NeoWave's build (May 18 2004) is different code. Built
 * with SHC 5.1 Release 13 and the options in ./options. Not reproduced yet: the module's data
 * (button tables, version string). The pd* names and structures are Shinobi's own, from the
 * Katana SDK; every sx* name is ours. In KOF XI: sxSysGetDevice 0x8C0F6184, sxSysGetPlayerNo
 * 0x8C0F6206, sxSysGetDeviceNo 0x8C0F624E, sxGunInit 0x8C0FD484, sxIntPeripheral 0x8C0F5DC4. */
#include "sx_build.h"
typedef unsigned char  Uint8;
typedef signed char    Sint8;
typedef unsigned short Uint16;
typedef unsigned long  Uint32;
typedef signed long    Sint32;

#define SX_DEVICE_PORT (*(volatile Uint8 *)0xA0600284)   /* what is on Maple ports 2 and 3 */
#define SX_METER_PORT  (*(volatile Uint8 *)0xA0600288)   /* coin meters */

typedef signed short Sint16;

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
const PDS_PERIPHERAL *pdGetPeripheralDirect(Uint32 port, PDS_PERIPHERAL *buf, void *rawdata, void *rawinfo);

/* test and service switches: the top four bits of the first controller's buttons */
typedef struct {
    Uint8  meter;
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
} SX_INPUT_SYSTEM;

/* buttons in the board's own layout; every input record starts with these four words */
typedef struct {
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
} SX_BUTTONS;

typedef struct {
    SX_BUTTONS btn;
    Sint16 x1;
    Sint16 y1;
    Sint16 x2;
    Sint16 y2;
} SX_INPUT_PLAYER;

typedef struct {
    SX_BUTTONS btn;
    Sint16 x;
    Sint16 y;
} SX_INPUT_MOUSE;

typedef struct {
    SX_BUTTONS btn;
    Uint32 item[8];
} SX_INPUT_GUN;

typedef struct {
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
    Sint16 x1;
    Sint16 y1;
    Sint16 x2;
    Sint16 unk_16;
} SX_INPUT_ANALOG;

/* one line of a button table: a Maple button bit and the board's bit for it */
typedef struct {
    Uint16 from;
    Uint16 to;
} SX_BUTTON_MAP;

/* from Shinobi (sg_pdms.h) */
typedef struct {
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
    Uint32 old;
    Uint8  connect;
    Uint8  opt;
    Uint8  reserved[2];
} PDS_MOUSE_BUTTON;

typedef struct {
    Uint8  over;
    Uint8  reserved;
    Sint16 x;
    Sint16 y;
    Sint16 z;
    Sint16 axis[5];
} PDS_MOUSE_AXIS;

const PDS_MOUSE_BUTTON *pdMouseGetButton(Uint32 port);
const PDS_MOUSE_AXIS *pdMouseGetAxis(Uint32 port);
void pdExecPeripheralServer(void);
void pdMouseExecServer(void);

Uint8 sxSysGetDevice(Uint8 port);
Sint32 sxSysGetPlayerNo(Uint32 port);
Sint32 sxSysGetDeviceNo(Uint32 port);
void sxGunRead(void);
void sxGunFrame(void);
void sxGunReadTrigger(void);

/* Maple buttons (from) to the board's player bits (to); the analogue map leaves out
 * the buttons an analogue device does not have */
SX_BUTTON_MAP sxInputMap[10] = {
    { 0x0008, 0x8000 },
    { 0x0004, 0x0010 },
    { 0x0002, 0x0020 },
    { 0x0001, 0x0040 },
    { 0x0400, 0x0080 },
    { 0x0200, 0x0100 },
    { 0x0010, 0x0001 },
    { 0x0020, 0x0002 },
    { 0x0040, 0x0004 },
    { 0x0080, 0x0008 }
};
SX_BUTTON_MAP sxInputMapAnalog[10] = {
    { 0x0008, 0x8000 },
    { 0x0004, 0x0010 },
    { 0x0002, 0x0020 },
    { 0x0001, 0x0000 },
    { 0x0400, 0x0000 },
    { 0x0200, 0x0000 },
    { 0x0010, 0x0001 },
    { 0x0020, 0x0002 },
    { 0x0040, 0x0000 },
    { 0x0080, 0x0000 }
};

void *memset(void *dst, int c, Uint32 size);
void pdInitPeripheral(Sint32 logic, void *recvbuf, void *sendbuf);
void pdMouseInit(void);
void sxGunInit(Sint32 arg, Uint32 ports);
void pdSetIntFunction(void (*func)(void));

Uint8 sxInputMouseCount;
Uint8 sxInputGunCount;
Uint8 sxInputTrackCount;
Uint8 sxInputRecvBuf[0xC020];       /* Maple receive and send buffers for pdInitPeripheral */
Uint8 sxInputSendBuf[0xC020];

SX_INPUT_PLAYER sxInputPlayer[4];
SX_INPUT_MOUSE  sxInputMouse[2];
SX_INPUT_GUN    sxInputGun[2];
SX_INPUT_ANALOG sxInputAnalog;
SX_INPUT_SYSTEM sxInputSystem;
Uint32 sxInputHold[4];
Uint32 sxInputHoldFirst;
PDS_PERIPHERAL sxInputPer[4];

/* Maple port numbers of the four players (PDD_PORT_A0, B0, C0, D0) */
static const Uint32 sxInputPort[4] = { 0, 6, 12, 18 };

static const char *const sxInputVer = "\nsx_Input Ver " SXV_INPUT "\n";

static void sxInputClear(void);
void sxIntPeripheral(void);

SX_INPUT_SYSTEM *sxInputGetSystem(void)
{
    return &sxInputSystem;
}

SX_INPUT_PLAYER *sxInputGetPlayer(Sint32 no)
{
    return &sxInputPlayer[no];
}

SX_INPUT_MOUSE *sxInputGetMouse(Sint32 no)
{
    return &sxInputMouse[no];
}

SX_INPUT_ANALOG *sxInputGetAnalog(void)
{
    return &sxInputAnalog;
}

/* type[]: what each of the four players has: 1 stick, 2 mouse or trackball, 3 gun, 4 another
 * device. Players 3 and 4 are on Maple ports 2 and 3, whose device type the board must be told. */
void sxInputInit(Uint8 *type, Sint32 arg)
{
    Uint8 i;
    Uint32 gunPorts = 0;
    Uint32 bit[4] = { 1, 2, 4, 8 };

    pdInitPeripheral(0, (void *)((Uint32)(sxInputRecvBuf + 31) & -32), (void *)((Uint32)(sxInputSendBuf + 31) & -32));
    sxInputMouseCount = 0;
    sxInputGunCount = 0;
    sxInputTrackCount = 0;
    for (i = 0; i < 4; i++) {
        switch (type[i]) {
        case 1:
            break;
        case 2:
            if (i == 2) {
                SX_DEVICE_PORT |= 0x20;
            }
            if (i == 3) {
                SX_DEVICE_PORT |= 0x80;
            }
            sxInputMouseCount++;
            break;
        case 3:
            if (i == 2) {
                SX_DEVICE_PORT |= 0x10;
            }
            if (i == 3) {
                SX_DEVICE_PORT |= 0x40;
            }
            gunPorts |= bit[i];
            sxInputGunCount++;
            break;
        case 4:
            sxInputTrackCount++;
            break;
        case 0:
        default:
            break;
        }
    }
    if (sxInputMouseCount) {
        pdMouseInit();
    }
    if (sxInputGunCount) {
        sxGunInit(arg, gunPorts);
    }
    pdSetIntFunction(sxIntPeripheral);
    sxInputClear();
}

static void sxInputClear(void)
{
    Uint8 i;

    for (i = 0; i < 4; i++) {
        memset(&sxInputPlayer[i], 0, 24);
    }
    for (i = 0; i < 2; i++) {
        memset(&sxInputMouse[i], 0, 20);
        memset(&sxInputGun[i], 0, 48);
    }
    memset(&sxInputAnalog, 0, 24);
}

/* Called on every Maple interrupt: keeps, for each player, the buttons held on every sample
 * since the last frame (the first sample after a frame starts the set). */
void sxInputSample(void)
{
    Uint8 i;
    PDS_PERIPHERAL per;

    for (i = 0; i < 4; i++) {
        pdGetPeripheralDirect(sxInputPort[i], &per, 0, 0);
        if (sxInputHoldFirst) {
            sxInputHold[i] = per.on;
        } else {
            sxInputHold[i] &= per.on;
        }
    }
    sxInputHoldFirst = 0;
}

void sxInputUpdatePer(void)
{
    Uint8 i;
    Uint32 old;
    Uint32 now;
    const PDS_PERIPHERAL *per = 0;

    for (i = 0; i < 4; i++) {
        old = sxInputPer[i].on;
        now = sxInputHold[i];
        sxInputPer[i].on = now;
        sxInputPer[i].off = ~now;
        sxInputPer[i].press = (old ^ now) & now;
        sxInputPer[i].release = (old ^ now) & old;
        per = pdGetPeripheral(sxInputPort[i]);
        sxInputPer[i].id = per->id;
        sxInputPer[i].support = per->support;
        sxInputPer[i].r = per->r;
        sxInputPer[i].l = per->l;
        sxInputPer[i].x1 = per->x1;
        sxInputPer[i].y1 = per->y1;
        sxInputPer[i].x2 = per->x2;
        sxInputPer[i].y2 = per->y2;
        sxInputPer[i].name = per->name;
        sxInputPer[i].extend = per->extend;
        sxInputPer[i].old = per->old;
        sxInputPer[i].info = per->info;
    }
}

PDS_PERIPHERAL *sxInputGetPer(Uint8 port)
{
    switch (port) {
    case 0:
        return &sxInputPer[0];
    case 6:
        return &sxInputPer[1];
    case 12:
        return &sxInputPer[2];
    case 18:
        return &sxInputPer[3];
    }
}

void sxInputUpdateSystem(void)
{
    const PDS_PERIPHERAL *per = 0;

    per = pdGetPeripheral(0);
    sxInputSystem.meter = SX_METER_PORT;
    sxInputSystem.on = per->on & 0xF000;
    sxInputSystem.off = per->off & 0xF000;
    sxInputSystem.press = per->press & 0xF000;
    sxInputSystem.release = per->release & 0xF000;
}

/* One Maple port: turn what Shinobi read into the board's own records */
void sxInputUpdatePort(Uint8 port)
{
    const PDS_PERIPHERAL *per = 0;
    SX_BUTTONS *btn;
    SX_INPUT_PLAYER *pl;
    SX_INPUT_MOUSE *ms;
    SX_INPUT_ANALOG *an;
    SX_INPUT_ANALOG *anBtn;
    const PDS_MOUSE_AXIS *axis;
    const PDS_MOUSE_BUTTON *button;
    SX_INPUT_GUN *gun;
    Uint8 i;

    per = pdGetPeripheral(port);
    switch (sxSysGetDevice(port)) {
    case 1:
        pl = &sxInputPlayer[sxSysGetPlayerNo(port)];
        btn = (SX_BUTTONS *)pl;
        btn->on = 0;
        btn->off = 0;
        btn->press = 0;
        btn->release = 0;
        for (i = 0; i < 10; i++) {
            if (per->on & sxInputMap[i].from) {
                btn->on |= sxInputMap[i].to;
            }
            if (per->off & sxInputMap[i].from) {
                btn->off |= sxInputMap[i].to;
            }
            if (per->press & sxInputMap[i].from) {
                btn->press |= sxInputMap[i].to;
            }
            if (per->release & sxInputMap[i].from) {
                btn->release |= sxInputMap[i].to;
            }
        }
        if (port == 12 || port == 18) {
            pl->x1 = per->x1;
            pl->y1 = per->y1;
            pl->x2 = per->x2;
            pl->y2 = per->y2;
        }
        if (sxInputTrackCount == 4) {
            an = &sxInputAnalog;
            if (port == 0) {
                (anBtn = an)->on = 0;
                anBtn->off = 0;
                anBtn->press = 0;
                anBtn->release = 0;
                for (i = 0; i < 10; i++) {
                    if (per->on & sxInputMapAnalog[i].from) {
                        anBtn->on |= sxInputMapAnalog[i].to;
                    }
                    if (per->off & sxInputMapAnalog[i].from) {
                        anBtn->off |= sxInputMapAnalog[i].to;
                    }
                    if (per->press & sxInputMapAnalog[i].from) {
                        anBtn->press |= sxInputMapAnalog[i].to;
                    }
                    if (per->release & sxInputMapAnalog[i].from) {
                        anBtn->release |= sxInputMapAnalog[i].to;
                    }
                }
            }
            if (port == 12) {
                an->x1 = per->x1;
                an->y1 = per->y1;
                an->x2 = per->x2;
            }
        }
        break;
    case 2:
        ms = &sxInputMouse[sxSysGetDeviceNo(port)];
        btn = (SX_BUTTONS *)ms;
        axis = pdMouseGetAxis(port);
        ms->x = axis->x;
        ms->y = axis->y;
        button = pdMouseGetButton(port);
        if (button->on & 1) {
            btn->on |= 0x8000;
        }
        if (button->on & 4) {
            btn->on |= 0x10;
        }
        if (button->on & 2) {
            btn->on |= 0x20;
        }
        break;
    case 3:
        gun = &sxInputGun[sxSysGetDeviceNo(port)];
        btn = (SX_BUTTONS *)gun;
        btn->on = 0;
        btn->off = 0;
        btn->press = 0;
        btn->release = 0;
        for (i = 0; i < 6; i++) {
            if (per->on & sxInputMap[i].from) {
                btn->on |= sxInputMap[i].to;
            }
            if (per->off & sxInputMap[i].from) {
                btn->off |= sxInputMap[i].to;
            }
            if (per->press & sxInputMap[i].from) {
                btn->press |= sxInputMap[i].to;
            }
            if (per->release & sxInputMap[i].from) {
                btn->release |= sxInputMap[i].to;
            }
        }
        break;
    }
}

/* Once a frame */
void sxInputExec(void)
{
    Uint8 i;

    pdExecPeripheralServer();
    sxInputUpdateSystem();
    if (sxInputMouseCount) {
        pdMouseExecServer();
    }
    if (sxInputGunCount) {
        sxGunRead();
        sxGunFrame();
        sxGunReadTrigger();
    }
    for (i = 0; i < 4; i++) {
        sxInputUpdatePort(sxInputPort[i]);
    }
    sxInputHoldFirst = 1;
}
