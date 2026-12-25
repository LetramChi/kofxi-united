/* dbgwin.h - the debug windows (Nindows2) */
#ifndef DBGWIN_H
#define DBGWIN_H

#include "nwclass.h"

/* "Debug Menu": the switches */
class DBGFLAGS : public NWFORM {
    NWMENUITEM *item;           /* 496: its line in the menu */
    int unk500[2];
    NWCHECKBOX *check[64];      /* 508 */
    int unk764;

public:
    DBGFLAGS();
    DBGFLAGS(NWCONTROL *owner);
    ~DBGFLAGS();
    int OnShow(NWPARAM *param);
    int OnHide(NWPARAM *param);
    int OnClick(NWPARAM *param);
    int OnPaint(NWPARAM *param);
    int PrintFlag(int on);
};

/* "BANK SIZE": how big each bank of the sound memory is */
class DBGBANK : public NWFORM {
    NWMENUITEM *item;           /* 496 */
    int unk500;

public:
    DBGBANK();
    DBGBANK(NWCONTROL *owner);
    ~DBGBANK();
    int OnPaint(NWPARAM *param);
    int OnShow(NWPARAM *param);
    int OnHide(NWPARAM *param);
    int OnClick(NWPARAM *param);
    int OnKey(NWPARAM *param);
};

/* "MEMORY MAP": and where */
class DBGMEM : public NWFORM {
    NWMENUITEM *item;           /* 496 */
    int unk500;

public:
    DBGMEM();
    DBGMEM(NWCONTROL *owner);
    ~DBGMEM();
    int OnPaint(NWPARAM *param);
    int OnShow(NWPARAM *param);
    int OnHide(NWPARAM *param);
    int OnClick(NWPARAM *param);
    int OnKey(NWPARAM *param);
};

/* the banks of the sound driver, by the letters of their name */
#define BANK_ID(a, b, c, d) ((a) | (b) << 8 | (c) << 16 | (d) << 24)
#define MDB BANK_ID('S', 'M', 'D', 'B')
#define MSB BANK_ID('S', 'M', 'S', 'B')
#define MPB BANK_ID('S', 'M', 'P', 'B')
#define OSB BANK_ID('S', 'O', 'S', 'B')
#define PRB BANK_ID('S', 'P', 'S', 'R')
#define FXO BANK_ID('S', 'F', 'O', 'B')
#define FXP BANK_ID('S', 'F', 'P', 'B')
#define FXW BANK_ID('S', 'F', 'P', 'W')

extern "C" int sdSndMemBlockGetMap(int id, int no, int *addr, int *size);

#endif
