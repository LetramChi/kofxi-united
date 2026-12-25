/* dbgbank.cpp - "BANK SIZE": a window with the size of each bank of the sound memory
 * @base 8C05D44C */
#include "dbgwin.h"

DBGBANK::DBGBANK()
{
}

DBGBANK::DBGBANK(NWCONTROL *owner) : NWFORM(owner)
{
    NWMENU menu = { 1, 1, -1, (NWCONTROL *)0x100, 'U', "&BankSize", 0x1000, 0 };
    NWRECT rect;

    SetCaption("BANK SIZE");
    SetFormStyle(3891);
    rect.x = 300;
    rect.y = 200;
    rect.w = (int)(pGlobal->sx * 320.0f);
    rect.h = (int)(pGlobal->sy * 226.0f);
    SetRectClip(&rect);
    menu.form = this;
    item = nwAddUserMenu(&menu);
}

DBGBANK::~DBGBANK()
{
    nwDelUserMenu(item);
}

int DBGBANK::OnPaint(NWPARAM *param)
{
    int i;
    int x = 8;
    int y = 16;
    int addr;
    int size;

    if (param->sender == this) {
        NWFONT *font = pGlobal->GetCurrentFont();
        font->SetColor(fontColor);
        SetPos((int)((float)(x - 8) * pGlobal->sx), (int)((float)y * pGlobal->sy));
        Printf("%s", "MidiDrmBank");
        y += 10;
        for (i = 0; i < 2; i++) {
            sdSndMemBlockGetMap(MDB, i, &addr, &size);
            SetPos((int)((float)x * pGlobal->sx), (int)((float)y * pGlobal->sy));
            Printf("%x", size);
            y += 10;
        }
        SetPos((int)((float)(x - 8) * pGlobal->sx), (int)((float)y * pGlobal->sy));
        Printf("%s", "MidiSeqBank");
        y += 10;
        for (i = 0; i < 16; i++) {
            sdSndMemBlockGetMap(MSB, i, &addr, &size);
            SetPos((int)((float)x * pGlobal->sx), (int)((float)y * pGlobal->sy));
            Printf("%x", size);
            y += 10;
        }
        x += 80;
        y = 46;
        SetPos((int)((float)(x - 8) * pGlobal->sx), (int)((float)y * pGlobal->sy));
        Printf("%s", "MidiPrgBank");
        y += 10;
        for (i = 0; i < 16; i++) {
            sdSndMemBlockGetMap(MPB, i, &addr, &size);
            SetPos((int)((float)x * pGlobal->sx), (int)((float)y * pGlobal->sy));
            Printf("%x", size);
            y += 10;
        }
        x += 80;
        y = 46;
        SetPos((int)((float)(x - 8) * pGlobal->sx), (int)((float)y * pGlobal->sy));
        Printf("%s", "OneShotBank");
        y += 10;
        for (i = 0; i < 16; i++) {
            sdSndMemBlockGetMap(OSB, i, &addr, &size);
            SetPos((int)((float)x * pGlobal->sx), (int)((float)y * pGlobal->sy));
            Printf("%x", size);
            y += 10;
        }
        x += 80;
        y = 46;
        SetPos((int)((float)(x - 8) * pGlobal->sx), (int)((float)y * pGlobal->sy));
        Printf("%s", "PCM-RingBuf");
        y += 10;
        for (i = 0; i < 16; i++) {
            sdSndMemBlockGetMap(PRB, i, &addr, &size);
            SetPos((int)((float)x * pGlobal->sx), (int)((float)y * pGlobal->sy));
            Printf("%x", size);
            y += 10;
        }
        x = 88;
        y = 16;
        SetPos((int)((float)(x - 8) * pGlobal->sx), (int)((float)y * pGlobal->sy));
        Printf("%s", "FX-OutBank");
        y += 10;
        sdSndMemBlockGetMap(FXO, 0, &addr, &size);
        SetPos((int)((float)x * pGlobal->sx), (int)((float)y * pGlobal->sy));
        Printf("%x", size);
        y += 10;
        x += 80;
        y = 16;
        SetPos((int)((float)(x - 8) * pGlobal->sx), (int)((float)y * pGlobal->sy));
        Printf("%s", "FX-PrgBank");
        y += 10;
        sdSndMemBlockGetMap(FXP, 0, &addr, &size);
        SetPos((int)((float)x * pGlobal->sx), (int)((float)y * pGlobal->sy));
        Printf("%x", size);
        y += 10;
        x += 80;
        y = 16;
        SetPos((int)((float)(x - 8) * pGlobal->sx), (int)((float)y * pGlobal->sy));
        Printf("%s", "FX-PrgWork");
        y += 10;
        sdSndMemBlockGetMap(FXW, 0, &addr, &size);
        SetPos((int)((float)x * pGlobal->sx), (int)((float)y * pGlobal->sy));
        Printf("%x", size);
        y += 10;
    }
    return 0;
}

int DBGBANK::OnShow(NWPARAM *param)
{
    if (param->sender == this) {
        item->SetIconIndex(26);
    }
    return 0;
}

int DBGBANK::OnHide(NWPARAM *param)
{
    if (param->sender == this) {
        item->SetIconIndex(-1);
    }
    return 0;
}

int DBGBANK::OnClick(NWPARAM *param)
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

int DBGBANK::OnKey(NWPARAM *param)
{
    if (param->value & 1024) {
        Hide();
    }
}
