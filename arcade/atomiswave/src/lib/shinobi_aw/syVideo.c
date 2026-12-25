/*
 * syVideo - the video output of the board: which cable is fitted (read from the AICA's video
 * register through the G2 bus, and from the SH-4 port), the broadcast type and the video mode,
 * and the border colour. The Atomiswave build of the Dreamcast sg_video module.
 *
 * Matches KOF XI (0x8C0224F4, 664 bytes). The public names are those of sg_video.h; the
 * variables and the static helpers are named here.
 */
#pragma section SG

typedef unsigned short Uint16;
typedef signed long    Sint32;
typedef unsigned long  Uint32;

typedef union {
    Uint32 dwPacked;
} KMPACKEDARGB;

Sint32 kmyWaitVBlank(void);
Sint32 kmSetBorderColor(KMPACKEDARGB color);
Sint32 syG2Read(void *g2, void *mem, Sint32 width, Sint32 count, Sint32 g2mode, Sint32 memmode);
Sint32 syG2Write(void *mem, void *g2, Sint32 width, Sint32 count, Sint32 memmode, Sint32 g2mode);

#define SYD_VIDEO_INIT_OK           (0)
#define SYD_VIDEO_INIT_NG           (-1)
#define SYD_VIDEO_MODE_VGA          (0)
#define SYD_VIDEO_MODE_NTSC         (1)
#define SYD_VIDEO_MODE_PAL          (2)
#define SYD_VIDEO_MODE_ERROR        (-1)
#define SYD_VIDEO_BROAD_TYPE_NTSC   (0)
#define SYD_VIDEO_BROAD_TYPE_PAL    (1)
#define SYD_VIDEO_BROAD_TYPE_PALM   (2)
#define SYD_VIDEO_BROAD_TYPE_PALN   (3)
#define SYD_VIDEO_CABLE_TYPE_VGA    (0)
#define SYD_VIDEO_CABLE_TYPE_RGB    (2)
#define SYD_VIDEO_CABLE_TYPE_VBS    (3)

#define AICA_VIDEO_REG  ((void *)0xA0702C00)    /* bits 8-9: the video output */
#define SH4_PDTRA       (*(volatile Uint16 *)0xFF800030)

const char *sygVideoBuild = "\nsyVideo Ver 2.10 Build:Nov 27 2004 09:55:49\n";
Sint32 syVideoReady = 0;
Sint32 syVideoCable = -1;
Sint32 syVideoBroadcast = -1;
Sint32 syVideoMode = -1;

static Sint32 syVideoReadCable(void);
static void syVideoWriteCable(Sint32 type);
static Sint32 syVideoReadPort(void);

Sint32 syVideoInit(void)
{
    Sint32 unused1;
    Sint32 unused2;

    if (syVideoReady) {
        return SYD_VIDEO_INIT_NG;
    }
    switch (syVideoReadCable()) {
    case 0:
        syVideoCable = SYD_VIDEO_CABLE_TYPE_VGA;
        break;
    case 2:
        syVideoCable = SYD_VIDEO_CABLE_TYPE_RGB;
        break;
    case 3:
        if (syVideoReadPort() == 2) {
            syVideoCable = SYD_VIDEO_CABLE_TYPE_RGB;
            syVideoWriteCable(2);
        } else {
            syVideoCable = SYD_VIDEO_CABLE_TYPE_VBS;
        }
        break;
    default:
        return SYD_VIDEO_INIT_NG;
    }
    syVideoBroadcast = SYD_VIDEO_BROAD_TYPE_NTSC;
    if (syVideoCable == SYD_VIDEO_CABLE_TYPE_VGA) {
        syVideoMode = SYD_VIDEO_MODE_VGA;
    } else if (syVideoBroadcast == SYD_VIDEO_BROAD_TYPE_NTSC || syVideoBroadcast == SYD_VIDEO_BROAD_TYPE_PALN) {
        syVideoMode = SYD_VIDEO_MODE_NTSC;
    } else if (syVideoBroadcast == SYD_VIDEO_BROAD_TYPE_PAL || syVideoBroadcast == SYD_VIDEO_BROAD_TYPE_PALM) {
        syVideoMode = SYD_VIDEO_MODE_PAL;
    } else {
        syVideoMode = SYD_VIDEO_MODE_ERROR;
    }
    syVideoReady = 1;
    return SYD_VIDEO_INIT_OK;
}

Sint32 syVideoExit(void)
{
    if (syVideoReady != 1) {
        return -1;
    }
    syVideoReady = 0;
    syVideoBroadcast = -1;
    syVideoMode = -1;
    return 0;
}

Sint32 syVideoGetCableType(void)
{
    if (syVideoReady != 1) {
        return -1;
    } else {
        return syVideoCable;
    }
}

Sint32 syVideoGetBroadcastType(void)
{
    if (syVideoReady != 1) {
        return -1;
    } else {
        return syVideoBroadcast;
    }
}

Sint32 syVideoGetVideoMode(void)
{
    if (syVideoReady != 1) {
        return -1;
    } else {
        return syVideoMode;
    }
}

/* the video output bits of the AICA register */
static Sint32 syVideoReadCable(void)
{
    Uint32 reg;

    syG2Read(AICA_VIDEO_REG, &reg, 4, 1, 0, 0);
    reg = (reg >> 8) & 3;
    return reg;
}

static void syVideoWriteCable(Sint32 type)
{
    Uint32 reg;

    type = (type &= 3) << 8;
    syG2Read(AICA_VIDEO_REG, &reg, 4, 1, 0, 0);
    reg &= ~0x300;
    reg |= type;
    syG2Write(&reg, AICA_VIDEO_REG, 4, 1, 0, 0);
}

/* the cable bits of the SH-4 port */
static Sint32 syVideoReadPort(void)
{
    Sint32 type;
    Uint16 port;

    port = SH4_PDTRA;
    type = (port >> 8) & 3;
    return type;
}

void syVideoWaitVBlankSetBorderColor(Uint32 color)
{
    KMPACKEDARGB c;

    c.dwPacked = color;
    kmyWaitVBlank();
    kmSetBorderColor(c);
}

void syVideoSetBorderColor(Uint32 color)
{
    KMPACKEDARGB c;

    c.dwPacked = color;
    kmSetBorderColor(c);
}
