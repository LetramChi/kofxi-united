/* sx_Coin Ver 0.91 (Atomiswave board library): coin switches, coin meters and coin errors.
 *
 * Code: 1848 bytes, identical outside relocations to KOF XI 0x8C0F4B24 (build of Apr 08 2005)
 * and NGBC 0x8C11BB20 (Feb 22 2005) with SHC 5.1 Release 13 and the options in ./options.
 * NeoWave's build (May 18 2004) differs in 27 bytes from 0x8C20DC54. Data: constants, initialised
 * data and work areas in the order and at the places of KOF XI.
 * Every name here is ours. */
#include "sx_build.h"
typedef unsigned char Uint8;
typedef signed char   Sint8;
typedef unsigned long Uint32;
typedef signed long   Sint32;

#define SX_COIN_PORT   (*(volatile Uint8 *)0xA0600280)   /* coin switches, active low */
#define SX_METER_PORT  (*(volatile Uint8 *)0xA0600288)   /* coin meter pulses */
#define SX_OUT_PORT    (*(volatile Uint8 *)0xA060028C)   /* general outputs */

typedef struct {
    Uint8 item[16];
} SX_SYSTEM_SETTING;

SX_SYSTEM_SETTING *sxSystemSettingGet(void);
void sxCreditCoinIn(Uint8 chute);
void sxBookkeepCoinIn(Uint8 chute);
void sxCreditNotify(Uint8 chute, Sint32 kind);

static const char *const sxCoinVer = "\nsx_Coin Ver " SXV_COIN "\n";

/* the module's work area is one structure: the code reloads every member from memory.
 * sx_Int and sx_System read and set 'active'. */
typedef struct {
    Uint8  prev;
    Uint8  now;
    Uint8  on;
    Uint8  off;
    Uint8  onTime[4];
    Uint8  pending[4];
    Uint8  meterPulse[4];
    Uint8  meterWait[4];
    Uint32 count[4];
    Sint32 error;
    Sint32 active;          /* 0 stops the coin handling (sxCoinErrorReset, sx_System) */
    Uint8  serviceArmed[4];
} SX_COIN_WORK;

SX_COIN_WORK sxCoinWork;

#define coinPrev      sxCoinWork.prev
#define coinNow       sxCoinWork.now
#define coinOn        sxCoinWork.on
#define coinOff       sxCoinWork.off
#define coinOnTime    sxCoinWork.onTime
#define coinPending   sxCoinWork.pending
#define meterPulse    sxCoinWork.meterPulse
#define meterWait     sxCoinWork.meterWait
#define coinCount     sxCoinWork.count
#define coinError     sxCoinWork.error
#define coinActive    sxCoinWork.active
/* a second group, in the initialised data */
static Uint8  serviceHold = 0;
static Uint8  testHeld = 0;
static Uint8  coinErrorC = 0;
static unsigned short coinErrorWait = 0;
static Uint8  serviceArmed = 0;

/* from sx_Input: the test and service switches, and a player's buttons */
typedef struct {
    Uint8  meter;
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
} SX_INPUT_SYSTEM;

typedef struct {
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
} SX_BUTTONS;

SX_INPUT_SYSTEM *sxInputGetSystem(void);
SX_BUTTONS *sxInputGetPlayer(Sint32 no);

void sxCoinErrorReset(void);
static void sxCoinServiceCommon(void);
static void sxCoinServiceIndividual(void);

void sxCoinInit(void)
{
    Uint8 i;

    coinPrev = 0;
    coinNow = 0;
    coinOn = 0;
    coinOff = 0;
    for (i = 0; i < 4; i++) {
        coinOnTime[i] = 0;
        coinPending[i] = 0;
        meterPulse[i] = 0;
        meterWait[i] = 0;
        coinCount[i] = 0;
    }
    coinError = 0;
}

void sxCoinRead(void)
{
    coinPrev = coinNow;
    coinNow = SX_COIN_PORT ^ 0xF;
    coinOn = (coinNow ^ coinPrev) & coinNow;
    coinOff = (coinNow ^ coinPrev) & coinPrev;
    coinPrev = coinOn | coinOff;
}

Sint32 sxCoinGetError(void)
{
    return coinError;
}

void sxCoinService(void)
{
    Uint8 i;
    Uint8 chuteBit[4] = { 1, 2, 4, 8 };
    Uint8 meter = 0;
    Uint8 unused = 0;
    Uint8 meterBit[4] = { 1, 2, 1, 2 };
    Uint8 outBit[4] = { 1, 2, 1, 2 };
    SX_SYSTEM_SETTING *set = sxSystemSettingGet();

    for (i = 0; i < 4; i++) {
        if (set->item[15] != 2 && i > 1) {
            continue;
        }
        if (chuteBit[i] & coinNow) {
            if (coinOnTime[i]++ >= 30) {
                coinError = 1;
                sxCoinErrorReset();
            }
        } else {
            coinOnTime[i] = 0;
        }
        if (chuteBit[i] & coinOff) {
            coinPending[i]++;
            sxCreditCoinIn(i);
            sxBookkeepCoinIn(i);
            sxCreditNotify(i, 0);
        }
        if (meterPulse[i]) {
            if (set->item[15] == 2 && i >= 2) {
                SX_OUT_PORT |= outBit[i];
            } else {
                meter |= meterBit[i];
            }
            meterPulse[i]--;
            if (!meterPulse[i]) {
                meterWait[i] = 6;
            }
        } else if (meterWait[i]) {
            meterWait[i]--;
        } else {
            if (set->item[15] == 2 && i >= 2) {
                SX_OUT_PORT &= ~outBit[i];
            }
            if (coinPending[i]) {
                meterPulse[i] = 6;
                coinPending[i]--;
            }
        }
    }
    if (set->item[15] == 2 && set->item[1] == 1) {
        sxCoinServiceIndividual();
    } else {
        sxCoinServiceCommon();
    }
    SX_METER_PORT = meter;
}

/* also called by the operator's menu loop */
void sxCoinErrorReset(void)
{
    coinActive = 0;
    serviceHold = 0;
    testHeld = 0;
    coinErrorC = 1;
}

static void sxCoinErrorStart(void)
{
    if (!coinError) {
        coinActive = 1;
    }
}

Sint32 sxCoinIsMeterBusy(void)
{
    Uint8 i;

    for (i = 0; i < 4; i++) {
        if (meterPulse[i]) {
            return 1;
        }
    }
    return 0;
}

Sint32 sxCoinGetSwitch(Uint8 chute)
{
    Uint8 shift[4] = { 0, 1, 2, 3 };

    return (coinNow >> shift[chute - 1]) & 1;
}

void sxCoinErrorCount(void)
{
    if (++coinErrorWait >= 240) {
        coinError = 0;
        coinActive = 1;
        coinErrorWait = 0;
        sxCoinErrorStart();
    }
}

/* One service switch for the cabinet. In the system word, 0x2000 and 0x4000 are the test and
 * service switches (which is which is not settled); letting go of one while the other is not
 * held gives a service credit. */
static void sxCoinServiceCommon(void)
{
    SX_INPUT_SYSTEM *sys;

    if (!coinError) {
        sys = sxInputGetSystem();
        if (sys->on & 0x2000) {
            if ((sys->release & 0x4000) && serviceArmed == 1) {
                sxCreditNotify(1, 1);
                serviceHold = 1;
                serviceArmed = 0;
            } else if (sys->on & 0x4000) {
                serviceHold = 1;
            }
            testHeld = 1;
        }
        if (sys->release & 0x2000) {
            if (serviceHold == 1) {
                serviceHold = 0;
            } else if (testHeld == 1) {
                sxCreditNotify(0, 1);
            }
            testHeld = 0;
        }
        if (sys->on & 0x4000) {
            if (sys->release & 0x2000) {
                testHeld = 0;
            }
            serviceHold = 1;
            serviceArmed = 1;
        } else if (sys->release & 0x4000) {
            if (sys->on & 0x2000) {
                serviceHold = 1;
            } else {
                serviceHold = 0;
            }
        }
    }
}

/* Service switches, one per player (bit 0x8000 of each player's input word) */
static void sxCoinServiceIndividual(void)
{
    SX_INPUT_SYSTEM *sys;
    SX_BUTTONS *pad[4];
    Sint8 i;

    if (!coinError) {
        sys = sxInputGetSystem();
        for (i = 0; i < 4; i++) {
            pad[i] = sxInputGetPlayer(i);
            if (sys->on & 0x2000) {
                if ((pad[i]->release & 0x8000) && sxCoinWork.serviceArmed[i] == 1) {
                    sxCreditNotify(i, 1);
                    serviceHold = 1;
                    sxCoinWork.serviceArmed[i] = 0;
                } else if (pad[i]->on & 0x8000) {
                    serviceHold = 1;
                }
            }
            if (pad[i]->on & 0x8000) {
                if (sys->release & 0x2000) {
                    sxCoinWork.serviceArmed[i] = 0;
                }
                serviceHold = 1;
                sxCoinWork.serviceArmed[i] = 1;
            } else if (pad[i]->release & 0x8000) {
                if (sys->on & 0x2000) {
                    serviceHold = 1;
                } else {
                    serviceHold = 0;
                }
            }
        }
    }
}

Sint32 sxCoinIsActive(void)
{
    return coinActive;
}
