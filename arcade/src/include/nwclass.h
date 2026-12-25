/* nwclass.h - the classes of Sega's Nindows2, the windows the debug menus are made of. Sega's
 * SDK has the library (Nindows2.lib) but only the C header: this one is written from the names
 * in the library, the tables of virtual functions in the ROM and what the code uses */
#ifndef NWCLASS_H
#define NWCLASS_H

extern "C" {
void *hlMalloc(int size);
void hlFree(void *p);
}

#ifdef KOFXI_PORT
#define NW_NEW inline       /* C++98 does not take a static one */
#else
#define NW_NEW static
#endif

NW_NEW void *operator new(unsigned long size)
{
    return hlMalloc(size);
}

NW_NEW void operator delete(void *p)
{
    hlFree(p);
}

class NWCONTROL;
class NWFORM;

struct NWRECT {
    int x;
    int y;
    int w;
    int h;
};

struct NWMESSAGE {
    int id;
};

/* who an event comes from, and its value */
struct NWPARAM {
    NWCONTROL *sender;          /* 0 */
    int value;                  /* 4: 1024 the button that closes */
};

enum NWCMD { NWC_NONE };
enum NWCHECKSTYLE { NWCS_CHECK };
enum NWCALLBACKCONTEXT { NWCC_INITIALIZE, NWCC_FINALIZE };

class NWCLASS {
public:
    int unk0[5];
    NWCLASS();
    virtual ~NWCLASS();         /* the table of virtual functions is at 20 */
};

class NWCONTROL : public NWCLASS {
public:
    int unk24[17];
    int tag;                    /* 92 */
    int unk96[15];

    NWCONTROL();
    NWCONTROL(NWCONTROL *owner);
    virtual ~NWCONTROL();
    virtual void SetChildRect(int x, int y);
    virtual void AlignChild();
    virtual void Align(NWRECT *rect);
    virtual void Enable();
    virtual void Disable();
    virtual int MsgProc(NWMESSAGE *msg);
    virtual int MsgShortCut(NWMESSAGE *msg);
    virtual int MsgTimer(NWMESSAGE *msg) { return 0; }
    virtual int MsgPaint(NWMESSAGE *msg);
    virtual int MsgMouseDown(NWMESSAGE *msg);
    virtual int MsgMouseUp(NWMESSAGE *msg);
    virtual int MsgMouseMove(NWMESSAGE *msg);
    virtual int Msg13(NWMESSAGE *msg) { return 0; }
    virtual int Msg14(NWMESSAGE *msg) { return 0; }
    virtual int Msg15(NWMESSAGE *msg) { return 0; }
    virtual int Msg16(NWMESSAGE *msg) { return 0; }
    virtual int Msg17(NWMESSAGE *msg) { return 0; }
    virtual int Msg18(NWMESSAGE *msg) { return 0; }

    void SetRect(NWRECT *rect);
    void SetRectClip(NWRECT *rect);
    void Show();
    void Hide();
    int IsVisible();
};

class NWGRAPHIC : public NWCONTROL {
public:
    unsigned long fontColor[4]; /* 156 */
    int unk172[6];

    NWGRAPHIC();
    NWGRAPHIC(NWCONTROL *owner);
    virtual ~NWGRAPHIC();

    void SetPos(int x, int y);
    void Print(const char *str);
    void Printf(const char *fmt, ...);
    void Rectangle(NWRECT *rect, unsigned long *color);
    void DrawBox(NWRECT *rect, unsigned long *color);
};

class NWFORM : public NWGRAPHIC {
public:
    int unk196[75];

    NWFORM();
    NWFORM(NWCONTROL *owner);
    virtual ~NWFORM();
    virtual int MsgProc(NWMESSAGE *msg);
    virtual int MsgPaint(NWMESSAGE *msg);
    virtual int MsgMouseDown(NWMESSAGE *msg);
    virtual int MsgMouseUp(NWMESSAGE *msg);
    virtual int MsgMouseMove(NWMESSAGE *msg);
    virtual int MsgComdProc(NWCMD cmd, NWPARAM *param);
    virtual int MsgSysProc(NWCMD cmd, NWPARAM *param);
    virtual int OnCreate(NWPARAM *param) { return 0; }
    virtual int OnPaint(NWPARAM *param) { return 0; }
    virtual int OnClick(NWPARAM *param) { return 0; }
    virtual int OnKey(NWPARAM *param) { return 0; }
    virtual int On25(NWPARAM *param) { return 0; }
    virtual int On26(NWPARAM *param) { return 0; }
    virtual int On27(NWPARAM *param) { return 0; }
    virtual int On28(NWPARAM *param) { return 0; }
    virtual int OnShow(NWPARAM *param) { return 0; }
    virtual int OnHide(NWPARAM *param) { return 0; }
    virtual int On31(NWPARAM *param) { return 0; }
    virtual int On32(NWPARAM *param) { return 0; }
    virtual int On33(NWPARAM *param) { return 0; }

    void SetCaption(char *str);
    void SetFormStyle(int style);
};

class NWCHECKBOX : public NWGRAPHIC {
public:
    int unk196[5];

    NWCHECKBOX();
    NWCHECKBOX(NWCONTROL *owner);
    virtual ~NWCHECKBOX();
    void SetStyle(NWCHECKSTYLE style);
    void SetChecked(int on);
    int GetChecked();
    void SetGroup(int group);
    void SetIntegralSize(int size);
};

class NWMENUITEM : public NWGRAPHIC {
public:
    NWMENUITEM();
    virtual ~NWMENUITEM();
    void SetIconIndex(int icon);
};

class NWFONT : public NWCLASS {
public:
    NWFONT();
    virtual ~NWFONT();
    void SetColor(unsigned long *color);
};

class NWGLOBAL : public NWCLASS {
public:
    int unk24[28];
    float sx;                   /* 136: how much bigger the screen is than 640 by 480 */
    float sy;                   /* 140 */

    NWGLOBAL();
    virtual ~NWGLOBAL();
    NWFONT *GetCurrentFont();
    void RegistCallback(NWCALLBACKCONTEXT when, void (*func)(NWCALLBACKCONTEXT when, void *arg));
    void UnregistCallback(NWCALLBACKCONTEXT when, void (*func)(NWCALLBACKCONTEXT when, void *arg));
};

/* a line of the user's menu */
typedef struct _MENU_ {
    int type;
    int enable;
    int icon;
    NWCONTROL *form;            /* 12: the window it opens */
    int key;
    char *caption;
    int id;
    struct _MENU_ *sub;
} NWMENU;

extern "C" {
extern NWGLOBAL *pGlobal;
NWMENUITEM *nwAddUserMenu(NWMENU *menu);
void nwDelUserMenu(NWMENUITEM *item);
NWGRAPHIC *nwGetDesktop(void);
void nwRegistForm(NWFORM *form);
void nwUnregistForm(NWFORM *form);
void nwBringToFront(NWFORM *form);
void nwSetActiveForm(NWFORM *form);
}

#endif
