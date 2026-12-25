/*
 * sg_exck - syExtChk: find what is connected to the expansion ports at start-up (the modem
 * through its ID at 0xA0600000, and sync devices answering "GAPS" in the G2 external areas),
 * and switch their interrupts off again. The Atomiswave build of the Dreamcast Shinobi module
 * sg_exck_ (2.04 against R2.00J's 2.02): it checks two more G2 areas, 0xA1001400 and
 * 0xA1001800, and syExtChkConnect answers for them as devices 4 and 6.
 *
 * Matches KOF XI (0x8C052670, 1080 bytes), built with -size. syExtChkConnectSyncDev needs the
 * layout of the 2000 source: the address copied to a pointer local after the time-out is
 * cleared, and the checks nested under a successful read. That layout was found in the matching
 * Sonic Adventure 2 decompilation (https://github.com/reshaped/sonic-adventure-2,
 * sdk/shinobi/sg_exchk.c, the same syExtChk 2.04 build); this file copies none of its text. The
 * names are those of the
 * Dreamcast module; the two flags the board build adds are named here.
 */
#pragma section SG

typedef unsigned char  Uint8;
typedef unsigned long  Uint32;
typedef signed long    Sint32;

#include <machine.h>

#define HOLLY_ISTERR    (*(Uint32 *)0xA05F6908)
#define SYD_EXCK_G2TO   0x08000000      /* G2 time-out bit of ISTERR */
#define SYD_EXCK_GAPS   0x53504147      /* "GAPS" */

#define SYD_EXCK_MODEM_ID     0xA0600004
#define SYD_EXCK_MODEM_INFO   0xA0600000
#define SYD_EXCK_AREA_USB     0xA1000400
#define SYD_EXCK_AREA_LAN     0xA1000800
#define SYD_EXCK_AREA_EXT4    0xA1001400
#define SYD_EXCK_AREA_EXT6    0xA1001800

Sint32 syG2Read(void *g2, void *mem, Sint32 width, Sint32 count, Sint32 g2mode, Sint32 memmode);
Sint32 syG2Write(void *mem, void *g2, Sint32 width, Sint32 count, Sint32 memmode, Sint32 g2mode);

void syExtChkClearG2TimeOut(void);
Sint32 syExtChkConnectSyncDev(Uint32 adr);
Sint32 syExtChkDisableInterrupt(Uint32 adr);
Sint32 syExtChkDisableSyncDev(Uint32 adr);

const char *sygExtChkBuild = "\nsyExtChk Ver 2.04 Build:Dec 14 2000 15:49:52\n";
Sint32 sygExtChkInitFlg = 0;
Sint32 sygExtChkModemSpeed = -2;
Sint32 sygExtChkModemCountry = -2;
Sint32 sygExtChkConnectModem = 0;
Sint32 sygExtChkConnectMMBZip = 0;
Sint32 sygExtChkConnectMMBUSB = 0;
Sint32 sygExtChkConnectLAN = 0;
Sint32 sygExtChkConnectExt4 = 0;
Sint32 sygExtChkConnectExt6 = 0;

Sint32 syExtChkInit(void)
{
    Uint8 info;
    Uint8 id;
    Uint8 spd;
    Uint8 cty;
    Sint32 ret;

    if (sygExtChkInitFlg != 0) {
        return -1;
    }
    syExtChkClearG2TimeOut();
    ret = syG2Read((void *)SYD_EXCK_MODEM_ID, &id, 1, 1, 0, 0);
    if (ret != 0) {
        return -1;
    }
    ret = syG2Read((void *)SYD_EXCK_MODEM_INFO, &info, 1, 1, 0, 0);
    if (ret != 0) {
        return -1;
    }
    if (id == 0x10) {
        sygExtChkConnectModem = -1;
        spd = info & 0xC0;
        if (spd == 0x00) {
            sygExtChkModemSpeed = 1;
        } else if (spd == 0x40) {
            sygExtChkModemSpeed = 2;
        } else {
            sygExtChkModemSpeed = -1;
        }
        cty = info & 0x0F;
        if (cty == 0) {
            sygExtChkModemCountry = 1;
        } else if (cty == 2) {
            sygExtChkModemCountry = 2;
        } else if (cty == 6) {
            sygExtChkModemCountry = 3;
        } else if (cty == 13) {
            sygExtChkModemCountry = 4;
        } else {
            sygExtChkModemCountry = -1;
        }
    }
    if (id == 0x12) {
        sygExtChkConnectMMBZip = -1;
    }
    if (syExtChkConnectSyncDev(SYD_EXCK_AREA_USB) == 1) {
        syExtChkDisableInterrupt(SYD_EXCK_AREA_USB);
        syExtChkDisableSyncDev(SYD_EXCK_AREA_USB);
        sygExtChkConnectMMBUSB = -1;
    }
    if (syExtChkConnectSyncDev(SYD_EXCK_AREA_LAN) == 1) {
        syExtChkDisableInterrupt(SYD_EXCK_AREA_LAN);
        syExtChkDisableSyncDev(SYD_EXCK_AREA_LAN);
        sygExtChkConnectLAN = -1;
    }
    if (syExtChkConnectSyncDev(SYD_EXCK_AREA_EXT4) == 1) {
        syExtChkDisableInterrupt(SYD_EXCK_AREA_EXT4);
        syExtChkDisableSyncDev(SYD_EXCK_AREA_EXT4);
        sygExtChkConnectExt4 = -1;
    }
    if (syExtChkConnectSyncDev(SYD_EXCK_AREA_EXT6) == 1) {
        syExtChkDisableInterrupt(SYD_EXCK_AREA_EXT6);
        syExtChkDisableSyncDev(SYD_EXCK_AREA_EXT6);
        sygExtChkConnectExt6 = -1;
    }
    syExtChkClearG2TimeOut();
    sygExtChkInitFlg = -1;
    return 0;
}

Sint32 syExtChkExit(void)
{
    if (sygExtChkInitFlg != -1) {
        return -1;
    }
    if (sygExtChkConnectMMBUSB == -1) {
        syExtChkDisableInterrupt(SYD_EXCK_AREA_USB);
        syExtChkDisableSyncDev(SYD_EXCK_AREA_USB);
    }
    if (sygExtChkConnectLAN == -1) {
        syExtChkDisableInterrupt(SYD_EXCK_AREA_LAN);
        syExtChkDisableSyncDev(SYD_EXCK_AREA_LAN);
    }
    if (sygExtChkConnectExt4 == -1) {
        syExtChkDisableInterrupt(SYD_EXCK_AREA_EXT4);
        syExtChkDisableSyncDev(SYD_EXCK_AREA_EXT4);
    }
    if (sygExtChkConnectExt6 == -1) {
        syExtChkDisableInterrupt(SYD_EXCK_AREA_EXT6);
        syExtChkDisableSyncDev(SYD_EXCK_AREA_EXT6);
    }
    syExtChkClearG2TimeOut();
    sygExtChkInitFlg = 0;
    sygExtChkModemSpeed = -2;
    sygExtChkModemCountry = -2;
    sygExtChkConnectModem = 0;
    sygExtChkConnectMMBZip = 0;
    sygExtChkConnectMMBUSB = 0;
    sygExtChkConnectLAN = 0;
    sygExtChkConnectExt4 = 0;
    sygExtChkConnectExt6 = 0;
    return 0;
}

Sint32 syExtChkConnect(Sint32 dev)
{
    if (sygExtChkInitFlg != -1) {
        return -2;
    }
    if (dev == 1) {
        if (sygExtChkConnectModem == -1) {
            return 0;
        } else {
            return -1;
        }
    } else if (dev == 5) {
        if (sygExtChkConnectMMBZip == -1) {
            return 0;
        } else {
            return -1;
        }
    } else if (dev == 2) {
        if (sygExtChkConnectMMBUSB == -1) {
            return 0;
        } else {
            return -1;
        }
    } else if (dev == 3) {
        if (sygExtChkConnectLAN == -1) {
            return 0;
        } else {
            return -1;
        }
    } else if (dev == 4) {
        if (sygExtChkConnectExt4 == -1) {
            return 0;
        } else {
            return -1;
        }
    } else if (dev == 6) {
        if (sygExtChkConnectExt6 == -1) {
            return 0;
        } else {
            return -1;
        }
    }
    return -2;
}

Sint32 syExtChkModemCountry(void)
{
    return sygExtChkModemCountry;
}

Sint32 syExtChkModemSpeed(void)
{
    return sygExtChkModemSpeed;
}

void syExtChkClearG2TimeOut(void)
{
    Uint32 imask;
    Uint32 val;

    imask = get_imask();
    set_imask(15);
    val = HOLLY_ISTERR;
    val |= SYD_EXCK_G2TO;
    HOLLY_ISTERR = val;
    set_imask(imask);
}

Sint32 syExtChkConnectSyncDev(Uint32 adr)
{
    Uint32 data;
    Uint32 imask;
    Uint32 stat;
    Sint32 ret;
    void *g2;

    data = 0;
    syExtChkClearG2TimeOut();
    g2 = (void *)adr;
    ret = syG2Read(g2, &data, 4, 1, 1, 1);
    if (ret == 0) {
        imask = get_imask();
        set_imask(15);
        stat = HOLLY_ISTERR;
        set_imask(imask);
        if (stat & SYD_EXCK_G2TO) {
            syExtChkClearG2TimeOut();
            return 0;
        }
        if (data == SYD_EXCK_GAPS) {
            return 1;
        }
    }
    return 0;
}

Sint32 syExtChkDisableInterrupt(Uint32 adr)
{
    Uint32 data;
    Uint32 imask;
    Sint32 ret;

    data = 0;
    imask = get_imask();
    set_imask(15);
    ret = syG2Write(&data, (void *)(adr + 0x14), 4, 1, 1, 1);
    set_imask(imask);
    if (ret == 0) {
        return 1;
    }
    return 0;
}

Sint32 syExtChkDisableSyncDev(Uint32 adr)
{
    Uint32 data;
    Uint32 imask;
    Sint32 ret;

    data = ((adr & 0xFF00) << 8) | 0x5A00A500;
    imask = get_imask();
    set_imask(15);
    ret = syG2Write(&data, (void *)(adr + 0x18), 4, 1, 1, 1);
    set_imask(imask);
    if (ret == 0) {
        return 1;
    }
    return 0;
}
