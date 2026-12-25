/* sx_Sram Ver 0.90 (Atomiswave board library): access to the 128 KB battery-backed RAM.
 *
 * The RAM is at 0xA0200000. The application's area starts at an offset set once, and its
 * routines add that offset. Nothing is touched while the cartridge DMA is running.
 *
 * Code: 912 bytes, identical outside relocations to KOF XI 0x8C0FD058, NGBC 0x8C127D98,
 * NeoWave 0x8C218BD8 and Dolphin Blue 0x8C0E7D28 (builds from May 2003 to June 2005: the source
 * did not change), with SHC 5.1 Release 13 and the options in ./options. Whether the CRC
 * routines at the end belong to this module or to a neighbour without a version string is not
 * settled. Every name here is ours. */
#include "sx_build.h"
typedef unsigned char Uint8;
typedef signed char   Sint8;
typedef unsigned long Uint32;
typedef signed long   Sint32;

#define SX_SRAM_TOP   0xA0200000
#define SX_SRAM_SIZE  0x20000

void *memcpy(void *dst, const void *src, Uint32 size);

static const char *const sxSramVer = "\nsx_Sram Ver " SXV_SRAM "\n";

Sint32 sxSramAppTop = 0x2000;       /* where the game's part of the SRAM starts */
static Sint32 sxSramUnused = 0;

Sint32 sxSramCheckBusy(void);
Sint32 sxSramGetAppTop(void);

Sint32 sxSramSetAppTop(Sint32 top)
{
    if (top < 0) {
        top = 0;
    }
    sxSramAppTop = top;
    return 0;
}

Sint32 sxSramInit(void)
{
    return 0;
}

Sint32 sxSramReadAbs(Uint32 ofs, void *buf, Sint32 size)
{
    if (ofs > SX_SRAM_SIZE) {
        return -2;
    }
    if (buf == 0) {
        return -128;
    }
    if (size < 0 || ofs + size >= SX_SRAM_SIZE) {
        return -128;
    }
#ifdef SXD_SYSTEMX
    if (sxSramCheckBusy() != 0 || (*(volatile Uint8 *)0xA05F7818 & 1)) {  /* also the AICA DMA */
#else
    if (sxSramCheckBusy() != 0) {
#endif
        return -1;
    }
    memcpy(buf, (void *)(ofs + SX_SRAM_TOP), size);
    return 0;
}

Sint32 sxSramWriteAbs(Uint32 ofs, void *buf, Sint32 size)
{
    if (ofs > SX_SRAM_SIZE) {
        return -2;
    }
    if (buf == 0) {
        return -128;
    }
    if (size < 0 || ofs + size >= SX_SRAM_SIZE) {
        return -128;
    }
#ifdef SXD_SYSTEMX
    if (sxSramCheckBusy() != 0 || (*(volatile Uint8 *)0xA05F7818 & 1)) {  /* also the AICA DMA */
#else
    if (sxSramCheckBusy() != 0) {
#endif
        return -1;
    }
    memcpy((void *)(ofs + SX_SRAM_TOP), buf, size);
    return 0;
}

Sint32 sxSramVerifyAbs(Uint32 ofs, void *buf, Sint32 size)
{
    Sint32 i;
    Sint32 unused;
    Sint8 *p;
    Sint8 *q;

    if (ofs > SX_SRAM_SIZE) {
        return -2;
    }
    if (buf == 0) {
        return -128;
    }
    if (size < 0 || ofs + size >= SX_SRAM_SIZE) {
        return -128;
    }
#ifdef SXD_SYSTEMX
    if (sxSramCheckBusy() != 0 || (*(volatile Uint8 *)0xA05F7818 & 1)) {  /* also the AICA DMA */
#else
    if (sxSramCheckBusy() != 0) {
#endif
        return -1;
    }
    p = (Sint8 *)(ofs + SX_SRAM_TOP);
    q = buf;
    for (i = 0; i < size; i++) {
        if (*p++ != *q++) {
            return -128;
        }
    }
    return 0;
}

Sint32 sxSramRead(Uint32 ofs, void *buf, Sint32 size)
{
    return sxSramReadAbs(ofs + sxSramGetAppTop(), buf, size);
}

Sint32 sxSramWrite(Uint32 ofs, void *buf, Sint32 size)
{
    return sxSramWriteAbs(ofs + sxSramGetAppTop(), buf, size);
}

Sint32 sxSramVerify(Uint32 ofs, void *buf, Sint32 size)
{
    return sxSramVerifyAbs(ofs + sxSramGetAppTop(), buf, size);
}

Sint32 sxSramGetAppTop(void)
{
    return sxSramAppTop;
}

Sint32 sxSramGetAppSize(void)
{
    return SX_SRAM_SIZE - sxSramAppTop;
}

Sint32 sxSramCheckBusy(void)
{
    return *(volatile Sint8 *)0xA05F7418 ? -1 : 0;
}

/* CRC-32 (polynomial 0xEDB88320), used for the checksums of the backup data */
Uint32 sxSramCrcTable[256];

void sxSramMakeCrcTable(void)
{
    Uint32 c;
    unsigned short i;
    unsigned short j;

    for (i = 0; i < 256; i++) {
        c = i;
        for (j = 0; j < 8; j++) {
            if (c & 1) {
                c = (c >> 1) ^ 0xEDB88320;
            } else {
                c = c >> 1;
            }
        }
        sxSramCrcTable[i] = c;
    }
}

Uint32 sxSramCrc(Uint8 *data, unsigned short size)
{
    Uint32 c;
    unsigned short i;
    unsigned short j;

    c = 0xFFFFFFFF;
    for (i = 0; i < size; i++) {
        c = sxSramCrcTable[(data[i] ^ c) & 0xFF] ^ (c >> 8);
    }
    return ~c;
}
