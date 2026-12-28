/* dbgflags.cpp - "Debug Menu": a window with a box for each of the 63 debug switches
 * @base 8C05C7F4 */
#include "dbgwin.h"

extern "C" {
extern unsigned long g_debug_bits[];      /* the switches */
}

/* a switch */
typedef struct {
    int word;
    unsigned long bit;
    char *name;
    int unk12;
} FLAG;

/* the ROM fills in the names when the program starts (the pointer in D_INIT_): what SNK wrote made
 * them no constants for SHC. The comma does it with the same code */
#define NAME(str) (0, str)

const int g_8C10FF4C = 63;

FLAG g_debug_flag_names[63] = {
    { 0, 0x1, NAME("MUTEKI      :"), -1 },
    { 0, 0x2, NAME("No Life     :"), -1 },
    { 0, 0x4, NAME("Death       :"), -1 },
    { 0, 0x8, NAME("Undead      :"), -1 },
    { 0, 0x10, NAME("Time Stop   :"), -1 },
    { 0, 0x20, NAME("Time Down   :"), -1 },
    { 0, 0x40, NAME("Time Over   :"), -1 },
    { 0, 0x80, NAME("Wait        :"), -1 },
    { 0, 0x100, NAME("Pause       :"), -1 },
    { 0, 0x200, NAME("Still       :"), -1 },
    { 0, 0x400, NAME("CP          :"), -1 },
    { 0, 0x800, NAME("Rect        :"), -1 },
    { 0, 0x1000, NAME("P Recovery  :"), -1 },
    { 0, 0x2000, NAME("P Max       :"), -1 },
    { 0, 0x4000, NAME("S Max       :"), -1 },
    { 0, 0x8000, NAME("Seq Stop    :"), -1 },
    { 0, 0x10000, NAME("Watch       :"), -1 },
    { 0, 0x20000, NAME("Soft Reset  :"), -1 },
    { 0, 0x40000, NAME("Vs Reset    :"), -1 },
    { 0, 0x80000, NAME("Cpu Select  :"), -1 },
    { 0, 0x100000, NAME("Stage Select:"), -1 },
    { 0, 0x200000, NAME("Sound Test  :"), -1 },
    { 0, 0x400000, NAME("Hori        :"), -1 },
    { 0, 0x800000, NAME("Status      :"), -1 },
    { 0, 0x2000000, NAME("COMMAND BUFF:"), -1 },
    { 0, 0x80000000, NAME("Debug Disp0 :"), -1 },
    { 0, 0x4000000, NAME("F PARA Disp :"), -1 },
    { 1, 0x1, NAME("ACTION TOOL :"), -1 },
    { 1, 0x2, NAME("CONVERSION  :"), -1 },
    { 1, 0x4, NAME("COKPIT OFF  :"), -1 },
    { 1, 0x8, NAME("DIST ON     :"), -1 },
    { 1, 0x10, NAME("TASK ON     :"), -1 },
    { 1, 0x20, NAME("SEQ DISP    :"), -1 },
    { 1, 0x40, NAME("SEQ TOOL    :"), -1 },
    { 1, 0x80, NAME("PAL TOOL    :"), -1 },
    { 1, 0x100, NAME("FRONT DISP  :"), -1 },
    { 1, 0x200, NAME("SHUTTER OFF :"), -1 },
    { 1, 0x800000, NAME("SURVIVAL    :"), -1 },
    { 1, 0x1000000, NAME("SHADOW      :"), -1 },
    { 1, 0x2000000, NAME("MEM VIEW    :"), -1 },
    { 1, 0x4000000, NAME("QUICK FREE  :"), -1 },
    { 1, 0x8000000, NAME("SAVING FREE :"), -1 },
    { 1, 0x10000000, NAME("NET ST DISP :"), -1 },
    { 1, 0x20000000, NAME("L CMD FREE  :"), -1 },
    { 1, 0x40000000, NAME("MODE TIMEOFF:"), -1 },
    { 1, 0x80000000, NAME("DIR SPRITE  :"), -1 },
    { 2, 0x1, NAME("PS GAI      :"), -1 },
    { 2, 0x2, NAME("PS HAYATE   :"), -1 },
    { 2, 0x4, NAME("PS ADELHIDE :"), -1 },
    { 2, 0x8, NAME("PS SILBER   :"), -1 },
    { 2, 0x10, NAME("PS JAZU     :"), -1 },
    { 2, 0x20, NAME("PS SHION    :"), -1 },
    { 2, 0x40, NAME("PS MAGAKI   :"), -1 },
    { 2, 0x80, NAME("PS SAME     :"), -1 },
    { 2, 0x100, NAME("DAMAGE      :"), -1 },
    { 2, 0x200, NAME("BILINAER 1P :"), -1 },
    { 2, 0x400, NAME("BILINAER 2P :"), -1 },
    { 2, 0x800, NAME("BEAR REVISE :"), -1 },
    { 2, 0x1000, NAME("PIYO MUTEKI :"), -1 },
    { 2, 0x2000, NAME("GRAD MUTEKI :"), -1 },
    { 2, 0x4000, NAME("FIX OFF     :"), -1 },
    { 2, 0x8000, NAME("COMMAND DISP:"), -1 },
    { 2, 0x10000, NAME("COMMAND LIST:"), -1 },
};

DBGFLAGS::DBGFLAGS()
{
}

DBGFLAGS::DBGFLAGS(NWCONTROL *owner) : NWFORM(owner)
{
    NWMENU menu = { 1, 1, -1, (NWCONTROL *)0x100, 'U', "&Debug Dip", 0x1000, 0 };
    int i;
    int row;
    int col;
    NWCHECKBOX *box;
    NWRECT rect;

    SetCaption("Debug Menu");
    SetFormStyle(3891);
    rect.x = 300;
    rect.y = 200;
    rect.w = (int)((float)((g_8C10FF4C / 20 + 1) * 150) * pGlobal->sx);
    rect.h = (int)(24.0f * pGlobal->sy + pGlobal->sy * (float)(12 * 20) + 20.0f);
    SetRectClip(&rect);
    for (i = 0; i < g_8C10FF4C; i++) {
        col = i % 20;
        row = i / 20;
        check[i] = new NWCHECKBOX(this);
        box = check[i];
        box->SetStyle(NWCS_CHECK);
        box->SetGroup(-1);
        box->SetIntegralSize((int)(pGlobal->sx * 48.0f));
        rect.x = (int)(8.0f * pGlobal->sx + (float)(row * 120) * pGlobal->sx);
        rect.y = (int)(24.0f * pGlobal->sy + pGlobal->sy * (float)col * 12.0f);
        rect.w = (int)(pGlobal->sx * 12.0f);
        rect.h = (int)(pGlobal->sy * 12.0f);
        box->SetRect(&rect);
        box->tag = i + 256;
        box->SetChecked(g_debug_bits[g_debug_flag_names[i].word] & g_debug_flag_names[i].bit);
    }
    unk764 = 0;
    menu.form = this;
    item = nwAddUserMenu(&menu);
}

DBGFLAGS::~DBGFLAGS()
{
    int i;

    nwDelUserMenu(item);
    for (i = 0; i < g_8C10FF4C; i++) {
        if (check[i]) {
            delete check[i];
            check[i] = 0;
        }
    }
}

int DBGFLAGS::OnShow(NWPARAM *param)
{
    if (param->sender == this) {
        item->SetIconIndex(26);
    }
    return 0;
}

int DBGFLAGS::OnHide(NWPARAM *param)
{
    if (param->sender == this) {
        item->SetIconIndex(-1);
    }
    return 0;
}

int DBGFLAGS::OnClick(NWPARAM *param)
{
    NWCHECKBOX *box;
    int i;
    int on;

    if (param->sender == item) {
        if (!IsVisible()) {
            Show();
            nwSetActiveForm(this);
            nwBringToFront(this);
        } else {
            Hide();
        }
    }
    for (i = 0; i < g_8C10FF4C; i++) {
        box = check[i];
        if (param->sender == box) {
            on = box->GetChecked();
            if (on) {
                g_debug_bits[g_debug_flag_names[i].word] |= g_debug_flag_names[i].bit;
            } else {
                g_debug_bits[g_debug_flag_names[i].word] &= ~g_debug_flag_names[i].bit;
            }
        }
    }
    return 0;
}

int DBGFLAGS::PrintFlag(int on)
{
    if (on) {
        Print("On \n");
    } else {
        Print("Off\n");
    }
    return 0;
}

int DBGFLAGS::OnPaint(NWPARAM *param)
{
    int i;
    float y;
    int row;
    int col;

    if (param->sender == this) {
        NWFONT *font = pGlobal->GetCurrentFont();
        font->SetColor(fontColor);
        for (i = 0; i < g_8C10FF4C; i++) {
            col = i % 20;
            row = i / 20;
            y = 24.0f * pGlobal->sy + pGlobal->sy * (float)col * 12.0f;
            SetPos((int)(20.0f * pGlobal->sx + (float)(row * 120) * pGlobal->sx), (int)y);
            Printf("%s", g_debug_flag_names[i].name);
            PrintFlag(g_debug_bits[g_debug_flag_names[i].word] & g_debug_flag_names[i].bit);
        }
    }
    return 0;
}
