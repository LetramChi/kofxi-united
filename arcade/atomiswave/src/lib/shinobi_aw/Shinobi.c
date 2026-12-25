/*
 * Shinobi - the version module of "Shinobi Library for AtomisWave Version 2.01": the banner,
 * the version string, and the stand-ins for the Dreamcast boot ROM calls the board does not
 * have (sg_sybt's syBtExit and sg_btf_u's syBtFntGetAddr), which the Dreamcast Shinobi keeps
 * in other modules.
 *
 * Matches KOF XI (0x8C04EA64, 24 bytes). sbgShinobiBuild and sbGetVersionString are the names
 * of the Dreamcast module (_0sbver_); syBtExit and syBtFntGetAddr are the Dreamcast names of the
 * routines Nindows calls here.
 */
#pragma section SG

typedef unsigned long  Uint32;
typedef signed short   Sint16;
typedef int            SYE_BT_FNT_FONTSET;

static const char sbBanner[] =
    "\n--------------------------------------------------\n"
    " Shinobi Library for AtomisWave Version 2.01\n"
    " Copyright (C) 1998, 1999, 2000, 2001 SEGA\n"
    " Copyright (C) 2001,2002,2003 SI Electronics\n"
    "--------------------------------------------------\n";

const char *sbgShinobiBuild = "\nShinobi Ver 2.01 Build:Apr 21 2005 14:01:34\n";

const char *sbGetVersionString(void)
{
    return sbgShinobiBuild;
}

/* there is no boot ROM to go back to */
void syBtExit(void)
{
    for (;;) {
    }
}

/* the boot ROM font: the board gives a fixed address */
Uint32 syBtFntGetAddr(SYE_BT_FNT_FONTSET set, Sint16 code)
{
    return 0xAC000000;
}
