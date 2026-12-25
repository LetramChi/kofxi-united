/* dbgmem.cpp - "MEMORY MAP": a window with the sound memory in four columns of 512 KB, and a box
 * for each bank
 * @base 8C05DF9C */
#include "dbgwin.h"

#define COLUMN 0x80000

/* a bank: its box, in two pieces when it goes on in the next column, and its address */
#define BANK(id, no, fmt) \
    sdSndMemBlockGetMap(id, no, &addr, &size); \
    if (addr > 0) { \
        rect.x = column[addr / COLUMN]; \
        rect.y = (int)((float)(addr % COLUMN * 400 / COLUMN + 20) * pGlobal->sy); \
        rect.h = (int)((float)((addr + size) % COLUMN * 400 / COLUMN + 20) * pGlobal->sy - (float)rect.y + 1.0f); \
        x = (unsigned short)(34.0f * pGlobal->sx + (float)rect.x); \
        if (rect.h < 0) { \
            rect.h = (int)(pGlobal->sy * 420.0f - (float)rect.y); \
            Rectangle(&rect, color); \
            DrawBox(&rect, edge); \
            rect.x = column[(int)(addr / COLUMN + 1)]; \
            rect.y = (int)(pGlobal->sy * 20.0f); \
            rect.h = (int)((float)((addr + size) % COLUMN * 400 / COLUMN) * pGlobal->sy + 1.0f); \
            Rectangle(&rect, color); \
            DrawBox(&rect, edge); \
        } else { \
            Rectangle(&rect, color); \
            DrawBox(&rect, edge); \
        } \
        y = addr % COLUMN * 400 / COLUMN + 14; \
        SetPos(x, (int)((float)y * pGlobal->sy)); \
        Printf(fmt, addr); \
    }

#define COLOR(c) \
    for (k = 0; k < 4; k++) { \
        color[k] = c; \
    }

DBGMEM::DBGMEM()
{
}

DBGMEM::DBGMEM(NWCONTROL *owner) : NWFORM(owner)
{
    NWMENU menu = { 1, 1, -1, (NWCONTROL *)0x100, 'U', "&MemoryMap", 0x1000, 0 };
    NWRECT rect;

    SetCaption("MEMORY MAP");
    SetFormStyle(3891);
    rect.x = 30;
    rect.y = 20;
    rect.w = (int)(pGlobal->sx * 400.0f);
    rect.h = (int)(pGlobal->sy * 426.0f);
    SetRectClip(&rect);
    menu.form = this;
    item = nwAddUserMenu(&menu);
}

DBGMEM::~DBGMEM()
{
    nwDelUserMenu(item);
}

int DBGMEM::OnPaint(NWPARAM *param)
{
    int i;
    unsigned short x;
    unsigned short y;
    unsigned short column[4] = {
        (unsigned short)(pGlobal->sx * 0.0f),
        (unsigned short)(pGlobal->sx * 100.0f),
        (unsigned short)(pGlobal->sx * 200.0f),
        (unsigned short)(pGlobal->sx * 300.0f),
    };
    NWRECT rect;
    int k;
    unsigned long color[4] = { 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000 };
    unsigned long edge[4] = { 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000 };
    int addr;
    int size;

    if (param->sender == this) {
        NWFONT *font = pGlobal->GetCurrentFont();
        font->SetColor(fontColor);
        rect.y = (int)(pGlobal->sy * 20.0f);
        rect.w = (int)(pGlobal->sx * 30.0f);
        rect.h = (int)(pGlobal->sy * 400.0f);
        for (i = 0; i < 4; i++) {
            rect.x = column[i];
            DrawBox(&rect, edge);
            x = (unsigned short)(34.0f * pGlobal->sx + (float)column[i]);
            y = 14;
            SetPos(x, (int)((float)y * pGlobal->sy));
            Printf("%x", i * COLUMN);
            y += 400;
            SetPos(x, (int)((float)y * pGlobal->sy));
            Printf("%x", i * COLUMN + COLUMN);
        }
        for (i = 0; i < 2; i++) {
            COLOR(0xFF0000FF)
            BANK(MDB, i, "MDB:%x")
        }
        for (i = 0; i < 16; i++) {
            COLOR(0xFF00FF00)
            BANK(MSB, i, "MSB:%x")
        }
        for (i = 0; i < 16; i++) {
            COLOR(0xFF00FFFF)
            BANK(MPB, i, "MPB:%x")
        }
        for (i = 0; i < 16; i++) {
            COLOR(0xFFFF0000)
            BANK(OSB, i, "OSB:%x")
        }
        for (i = 0; i < 16; i++) {
            COLOR(0xFFFF00FF)
            BANK(PRB, i, "PRB:%x")
        }
        COLOR(0xFFFFFF00)
        BANK(FXO, 0, "FXO:%x")
        BANK(FXP, 0, "FXP:%x")
        BANK(FXW, 0, "FXW:%x")
    }
    return 0;
}

int DBGMEM::OnShow(NWPARAM *param)
{
    if (param->sender == this) {
        item->SetIconIndex(26);
    }
    return 0;
}

int DBGMEM::OnHide(NWPARAM *param)
{
    if (param->sender == this) {
        item->SetIconIndex(-1);
    }
    return 0;
}

int DBGMEM::OnClick(NWPARAM *param)
{
    if (param->sender == item) {
        if (!IsVisible()) {
            Show();
            nwSetActiveForm(this);
            nwBringToFront(this);
        } else {
            Hide();
        }
    }
    return 0;
}

int DBGMEM::OnKey(NWPARAM *param)
{
    if (param->value & 1024) {
        Hide();
    }
}
