/*
 * sbRomBoard - sbInitRomBoard: reads the first words of the four banks of the cartridge through
 * the G1 ROM-board port (offset 0x7FFF selects the bank, 0x100/0x200/0x300 are read), once
 * after reset, before the cartridge file system is started. Called by sbInitSystemAw.
 *
 * KOF XI 0x8C05A7AC-0x8C05A8FC (336 bytes), built with the folder options (-optimize=0). It has
 * to be a file of its own: in the same file as sbInitSystemAw it is called with bsr and the
 * registers of the next function shift by one. The names are ours.
 */
#pragma section SG

typedef unsigned short Uint16;

#define AW_ROM_OFFSETH  (*(volatile Uint16 *)0xA05F7000)
#define AW_ROM_OFFSETL  (*(volatile Uint16 *)0xA05F7004)
#define AW_ROM_DATA     (*(volatile Uint16 *)0xA05F7080)

void sbInitRomBoard(void)
{
    Uint16 dummy[12];

    AW_ROM_OFFSETH = 0xFFFF;
    AW_ROM_OFFSETL = 0x7F;
    AW_ROM_DATA = 0;
    AW_ROM_OFFSETH = 0;
    AW_ROM_OFFSETL = 0x100;
    dummy[0] = AW_ROM_DATA;
    AW_ROM_OFFSETH = 0;
    AW_ROM_OFFSETL = 0x200;
    dummy[1] = AW_ROM_DATA;
    AW_ROM_OFFSETH = 0;
    AW_ROM_OFFSETL = 0x300;
    dummy[2] = AW_ROM_DATA;

    AW_ROM_OFFSETH = 0xFFFF;
    AW_ROM_OFFSETL = 0x7F;
    AW_ROM_DATA = 1;
    AW_ROM_OFFSETH = 0;
    AW_ROM_OFFSETL = 0x100;
    dummy[3] = AW_ROM_DATA;
    AW_ROM_OFFSETH = 0;
    AW_ROM_OFFSETL = 0x200;
    dummy[4] = AW_ROM_DATA;
    AW_ROM_OFFSETH = 0;
    AW_ROM_OFFSETL = 0x300;
    dummy[5] = AW_ROM_DATA;

    AW_ROM_OFFSETH = 0xFFFF;
    AW_ROM_OFFSETL = 0x7F;
    AW_ROM_DATA = 2;
    AW_ROM_OFFSETH = 0;
    AW_ROM_OFFSETL = 0x100;
    dummy[6] = AW_ROM_DATA;
    AW_ROM_OFFSETH = 0;
    AW_ROM_OFFSETL = 0x200;
    dummy[7] = AW_ROM_DATA;
    AW_ROM_OFFSETH = 0;
    AW_ROM_OFFSETL = 0x300;
    dummy[8] = AW_ROM_DATA;

    AW_ROM_OFFSETH = 0xFFFF;
    AW_ROM_OFFSETL = 0x7F;
    AW_ROM_DATA = 3;
    AW_ROM_OFFSETH = 0;
    AW_ROM_OFFSETL = 0x100;
    dummy[9] = AW_ROM_DATA;
    AW_ROM_OFFSETH = 0;
    AW_ROM_OFFSETL = 0x200;
    dummy[10] = AW_ROM_DATA;
    AW_ROM_OFFSETH = 0;
    AW_ROM_OFFSETL = 0x300;
    dummy[11] = AW_ROM_DATA;

    AW_ROM_OFFSETH = 0xFFFF;
    AW_ROM_OFFSETL = 0x7F;
    AW_ROM_DATA = 0;
}
