/* sx_Int Ver 0.91 (Atomiswave board library): what the board library does on every vertical
 * blank and on every Maple interrupt, and the hooks a game can add to both.
 *
 * Code: 868 bytes, identical outside relocations to KOF XI 0x8C0F5D20 (build of Apr 08 2005)
 * with SHC 5.1 Release 13 and the options in ./options. Not reproduced yet: the module's data.
 * The sy* name is Shinobi's; every sx* name is ours. */
#include "sx_build.h"
typedef unsigned char Uint8;
typedef unsigned long Uint32;
typedef signed long   Sint32;

Sint32 syCallbackGetNestCount(void);

void sxCoinRead(void);
void sxCoinService(void);
Sint32 sxCoinGetError(void);
void sxSysVblank(void);
void sxBackupExec(void);
void sxOutputVblank(void);
void sxBookAddTime(void);
Sint32 sxSmIsActive(void);
void sxBookUpdate(void);
void sxSysReset(void);

#ifdef SXD_SYSTEMX
#define SX_METER_PORT  (*(Uint8 *)0xA0600288)
#else
#define SX_METER_PORT  (*(volatile Uint8 *)0xA0600288)
#endif
#define SX_OUT_PORT    (*(volatile Uint8 *)0xA060028C)

typedef struct {
    Uint8 item[20];
} SX_SYSTEM_SETTING;

/* sx_Credit's work area, as far as this module uses it */
typedef struct {
    Uint8  unk_00[6];
    Uint8  mode;
    Uint8  limit;
    unsigned short unk_08;
    unsigned short total;
    unsigned short unk_0C[2];
    struct {
        Uint8  setting;
        Uint8  unk_01[3];
        unsigned short coins;
        unsigned short unk_06;
    } chute[4];
} SX_CREDIT;

extern SX_CREDIT sxCredit;
extern const Uint8 sxCreditRate[][3];

void sxCreditGetSetting(SX_SYSTEM_SETTING *set);
Sint32 sxCoinIsActive(void);

/* sx_Coin's work area; only its 'active' member is used here */
extern struct {
    Uint8  unk_00[0x28];
    Sint32 active;
} sxCoinWork;
extern Uint8  sxInputTrackCount;
extern Sint32 sxSysCounting;
#ifdef SXD_SYSTEMX
extern volatile Uint32 sxSysCount;
#else
extern Uint32 sxSysCount;
#endif

static const char *const sxIntVer = "\nsx_Int Ver " SXV_INT "\n";

Uint8 sxIntErrorTime = 0;

void (*sxIntVblankFunc)(void);          /* sx_System clears these at start-up */
void (*sxIntPeripheralFunc)(void);
static Uint32 sxIntTime;
static Uint8  sxIntTimeOn;
static Uint8  sxIntUnused[0xC8];        /* no code touches these 200 bytes before sx_System's */

static void sxIntTick(void);
static void sxIntCoinError(void);
static void sxIntOutput(void);

void sxIntVblank(void)
{
#ifndef SXD_SYSTEMX
    /* the 2005 builds run from a syCallback handler, which can nest */
    if (syCallbackGetNestCount() != 1) {
        return;
    }
#endif
    sxCoinRead();
    if (sxCoinWork.active) {
        sxCoinService();
    }
    if (sxCoinGetError()) {
        sxIntCoinError();
    }
    sxSysVblank();
    sxIntTick();
    sxIntOutput();
    sxBackupExec();
    if (sxInputTrackCount == 4) {
        sxOutputVblank();
    }
    if (sxIntVblankFunc) {
        sxIntVblankFunc();
    }
}

void sxIntSetVblankFunc(void (*func)(void))
{
    sxIntVblankFunc = func;
}

void sxIntPeripheral(void)
{
    if (sxIntPeripheralFunc) {
        sxIntPeripheralFunc();
    }
}

void sxIntSetPeripheralFunc(void (*func)(void))
{
    sxIntPeripheralFunc = func;
}

void sxIntTimeStart(void)
{
    sxIntTime = 0;
    sxIntTimeOn = 1;
}

Uint32 sxIntTimeGet(void)
{
    return sxIntTime;
}

Uint32 sxIntTimeStop(void)
{
    sxIntTimeOn = 0;
    return sxIntTime;
}

static void sxIntTick(void)
{
    if (sxIntTimeOn) {
        sxIntTime++;
    }
    if (sxSysCounting) {
        sxSysCount++;
        sxBookAddTime();
    }
    if (!sxSmIsActive()) {
        sxBookUpdate();
    }
}

/* a coin error that lasts 240 frames restarts the board */
static void sxIntCoinError(void)
{
    sxIntErrorTime++;
    if (sxIntErrorTime >= 240) {
        sxSysReset();
    }
}

/* Coin lock-out: bits 2 and 3 of the meter port (and of the output port for chutes 3 and 4)
 * are set while coins may be accepted, and cleared when coins are refused: after a coin
 * error, in free play, or when a chute's credits are at the limit of 99. */
static void sxIntOutput(void)
{
    Uint8 i;
    Uint8 unused;
    Uint8 out;
    SX_SYSTEM_SETTING set;

    sxCreditGetSetting(&set);
    out = SX_METER_PORT;
    out = out | 0x0C;
    if (set.item[15] == 2) {
        SX_OUT_PORT |= 0x0C;
    }
    if (!sxCoinIsActive() || set.item[0] == 1) {
        out = out & 0xF3;
        SX_METER_PORT = out;
        if (set.item[15] == 2) {
            SX_OUT_PORT &= 0xF3;
        }
        return;
    }
    if (sxCredit.mode == 1) {
        for (i = 0; i < 4; i++) {
            if (set.item[15] != 2 && i > 1) {
                continue;
            }
            if (sxCredit.chute[i].coins / sxCreditRate[sxCredit.chute[i].setting][0] >= 99) {
                switch (i) {
                case 0:
                    out = out & 0xFB;
                    break;
                case 1:
                    out = out & 0xF7;
                    break;
                case 2:
                    SX_OUT_PORT &= 0xFB;
                    break;
                case 3:
                    SX_OUT_PORT &= 0xF7;
                    break;
                default:
                    break;
                }
            }
        }
        SX_METER_PORT = out;
    } else {
        if (sxCredit.total >= sxCredit.limit * 99) {
            out = out & 0xF3;
        }
        SX_METER_PORT = out;
    }
    return;
}
