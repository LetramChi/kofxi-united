/*
 * sx_Output - the board's output port at 0x0060028C (A060028C uncached).
 *
 * Matches KOF XI (0x8C1032F4, 546 bytes), NGBC (0x8C12E034) and NeoWave (0x8C21EDA8).
 * Every sx... name here is ours.
 *
 * Bit 7 is set or cleared alone (a lamp or relay); bits 5-6 are always kept. Bits 0-4 carry a
 * signed level from -15 to 15: 0 clears them, otherwise bits 1-4 hold the size and bit 0 is
 * 1 for a positive level and 0 for a negative one. sxOutputSet records the level wanted;
 * sxOutputVblank moves to it, going through 0 when the sign changes. sx_Int calls that once a
 * frame when four analogue inputs are in use, so this looks like the drive of a motor
 * (force feedback). KOF XI calls nothing else here.
 */
#include "sx_build.h"
typedef unsigned char  Uint8;
typedef signed char    Sint8;
typedef unsigned long  Uint32;
typedef signed long    Sint32;

#define SX_OUTPUT (*(volatile Uint8 *)0xA060028C)

static const char *const sxOutputVer = "\nsx_Output Ver " SXV_OUTPUT "\n";

Sint8 sxOutputWant;
Sint8 sxOutputNow;

void sxOutputWrite(Uint32 value)
{
    SX_OUTPUT = value;
}

Uint8 sxOutputRead(void)
{
    return SX_OUTPUT;
}

void sxOutputSetLow(Uint8 value)
{
    Uint8 keep;

    value = value & 0x1F;
    keep = sxOutputRead() & 0x80;
    sxOutputWrite(value | keep);
}

void sxOutputSetTop(Uint32 on)
{
    Uint8 keep;

    keep = sxOutputRead() & 0x7F;
    switch (on) {
    case 0:
        on = 0;
        break;
    case 1:
        on = 0x80;
        break;
    default:
        return;
    }
    sxOutputWrite(on | keep);
}

void sxOutputSetBit0(Uint32 on)
{
    Uint8 keep;

    on = on & 1;
    keep = sxOutputRead() & 0xFE;
    sxOutputWrite(on | keep);
}

void sxOutputSet(Sint8 value)
{
    if (value <= 15 && value >= -15) {
        sxOutputWant = value;
    } else {
        sxOutputWant = 0;
    }
}

void sxOutputDrive(Sint8 value);

Sint8 sxOutputVblank(void)
{
    if (sxOutputWant == sxOutputNow) {
        return sxOutputNow;
    }
    if (sxOutputNow > 0 && sxOutputWant < 0) {
        sxOutputNow = 0;
        sxOutputDrive(sxOutputNow);
        return sxOutputNow;
    }
    if (sxOutputNow < 0 && sxOutputWant > 0) {
        sxOutputNow = 0;
        sxOutputDrive(sxOutputNow);
        return sxOutputNow;
    }
    sxOutputNow = sxOutputWant;
    if (sxOutputNow > 15 || sxOutputNow < -15) {
        return sxOutputNow;
    }
    sxOutputDrive(sxOutputNow);
    return sxOutputNow;
}

void sxOutputDrive(Sint8 value)
{
    Uint8 keep;
#ifdef SXD_SYSTEMX
    Sint8 v;
#endif

    keep = sxOutputRead() & 0xE0;
    if (value == 0) {
        sxOutputWrite(keep);
        return;
    }
#ifdef SXD_SYSTEMX
    /* the 2003-2004 builds work in a second variable; the 2005 ones change value itself */
    if (value > 0) {
        v = value << 1;
        v = v & 0x1E;
        v = v | 1;
        sxOutputWrite(v | keep);
    } else {
        v = -value;
        v = v << 1;
        v = v & 0x1E;
        sxOutputWrite(v | keep);
    }
#else
    if (value > 0) {
        value <<= 1;
        value = value & 0x1E;
        value = value | 1;
        sxOutputWrite(value | keep);
    } else {
        value = -value;
        value = value << 1;
        value = value & 0x1E;
        sxOutputWrite(value | keep);
    }
#endif
}
