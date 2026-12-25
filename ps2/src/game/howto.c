/* howto.c - the message window ("MESS TASK") and the how-to-play demo ("HowToDirector").
 * From kofxi-atomiswave's src/game/howto.c, the same game on another board. */
#include "game/kofxi.h"

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    int unk[4];
    void *work;
} TASK;

/* the message file as loaded: offsets from its start */
typedef struct {
    int l0;
    int l4;
    int l8;
    int l12;                   /* 12: the text */
    int l16;                   /* 16 */
    int l20;                   /* 20: the message window's data */
} MSGHDR;

/* a message window's work area (1596 bytes) */
typedef struct {
    short w0;                   /* 0: x */
    short w2;                   /* 2: y */
    char unk4[34];
    short w38;                  /* 38 */
    char unk40[1556];
} MESS;

/* the demo task's work area (216 bytes) */
typedef struct {
    TASK *t0;                   /* 0: its own task */
    char *p4;                   /* 4 */
    int l8;                    /* 8 */
    void *p12;                  /* 12 */
    char *p16;                  /* 16 */
    TASK *t20;                  /* 20: the task that waits on it */
    char b24;                   /* 24: how it is drawn */
    unsigned char b25;          /* 25: its slot */
    char unk26[154];
    short w180;                 /* 180 */
    char unk182[2];
    int l184;                  /* 184: flags */
    unsigned char b188;         /* 188 */
    char unk189[27];
} DEMO;

/* Ninja's NJS_TEXNAME, NJS_TEXLIST and the palette file's header */
typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned int nbTexture;
} NJS_TEXLIST;

typedef struct {
    void *palette;
    unsigned short mode;
    short bank;
    short offset;
    short count;
} NJS_PVPDATA;

typedef struct {
    unsigned char b0[4];
    unsigned char b4;           /* 4 */
} SETUP;

extern MSGHDR *D_009BAF68;
extern char D_009BB578;
extern unsigned char sides_in_play;
extern char *D_009BD510;
extern SETUP D_0092F35B_2;
extern unsigned int D_009BAE00;
extern unsigned char game_language;   /* the language: 0 Japanese, 1 English, 2 Spanish */
extern unsigned char D_009BD9D0;
extern int D_009BBB70[];

void syMemSet4(void *p, int v, int n);
void syMemSet(void *p, int v, int n);
void njTextureFilterMode(int mode);
TASK *func_00155B50(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void func_00155CA0(TASK *t);
void func_00155DA0(void (*func)(TASK *t), TASK *t);
char func_0019C100_2(void);
void func_0019B970(void);
void func_0019ADF0(TASK *t);
void func_0017A590(void);
short *func_0017A650(DEMO *w);
char func_00176DA0(short n);
void func_00176DB0(DEMO *w);
char func_001770C0(void);
void f_8C0D7D9C(void);
void func_001770D0(void);
void func_00177F30(void);
char f_8C0D8E0C(void);
void func_00177F70(void);
void *func_00178560(void);
void func_001789E0(DEMO *w);
void func_00178CF0(DEMO *w);
void func_0017A260(DEMO *w);
void func_00163D70(void);
char func_00198390(void);
void func_001785C0(int n);
unsigned short func_00171B30(int port, int mode);
void func_001A0D40(void);
void func_001558C0(void);
void func_00155A10(void);
void func_0014D1F0(void);
void func_001A0CC0(void);
void func_00156340(void (*func)(void));
void func_00130EE0(void);
void func_001763F0(TASK *t);
void func_003298D0(TASK *t);
void func_00329920(TASK *t);
void func_00329960(TASK *t);
void func_00329D90(TASK *t);
void func_00329FC0(void);
void func_00155940(void);
void func_00155DC0(TASK *t);
void njSetBackColor(unsigned int c1, unsigned int c2, unsigned int c3);
void func_00322030(void);
int func_0018E750(char *name);
void *func_001983B0(int h);
void func_0018F420(void *p);
void njSetTextureName(NJS_TEXNAME *texname, void *addr, unsigned int globalIndex, unsigned int attr);
void func_003036D0(NJS_TEXLIST *tl);
void func_00197FF0(void);
int func_003036A0(void);
void nuLoadPaletteFile(char *name, NJS_PVPDATA *pvp);
void njSetPaletteMode(unsigned int mode);
void njSetPaletteData(int offset, int count, void *data);
void njSetTexture(NJS_TEXLIST *tl);
void njSetPaletteBankNum(unsigned int bank, int n);
short func_0018F4B0(char **p, int n);
void func_003225E0(int data, int start, NJS_TEXLIST *tl, int slot, int count);
void func_0018F460(void);
void func_001A0C00(void);
void func_00322B60(void);
TASK *func_00323890(int i, int mode, int slot);
int func_00323B40(int a, int b);
void func_0014E340(void);
void njReleaseTexture(NJS_TEXLIST *texlist);
void func_00322A70(void);

void func_00176430(TASK *t);
void f_8C081690(TASK *t);
void func_00176480(TASK *t);
void func_001764F0(TASK *t);
void f_8C0817A4(TASK *t);
void func_00176690(TASK *t);

/* the file's variables, in the order they have in RAM (8C217544-8C217924) */
char D_009BA220;
int D_009BA240[20];
TASK *D_009BA344[15];
char D_009BA230;
NJS_TEXNAME D_01DCF2E0[9];
void *D_01DCF2B0[9];
short D_01DCF2A8;
char D_01DCF2A0;
char D_01DCF0A0[514];

/* the message windows are all closed */
void func_001762F0(void)
{
    syMemSet4(D_009BA240, 0, 80);
    D_009BA220 = 0;
    D_009BA230 = 0;
}

/* where the text of the loaded message file is */
void func_00176330(DEMO *w)
{
    char *p;

    if (!D_009BAF68) {
        return;
    }
    p = (char *)D_009BAF68 + D_009BAF68->l12;
    w->p4 = p;
    w->p12 = p;
    p = (char *)D_009BAF68 + D_009BAF68->l16;
    w->p16 = p;
}

void func_00176370(TASK *t)
{
    DEMO *w;

    w = t->work;
    func_00177F30();
    func_00176DB0(w);
    if (!func_001770C0()) {
        D_009BA220 = 1;
        D_009BA240[0] = 0;
        func_00155CA0(t);
        return;
    }
    func_00155DA0(func_00176430, t);
}

void func_001763F0(TASK *t)
{
    njTextureFilterMode(0);
    func_00155DA0(func_00176480, t);
}

#ifdef NON_MATCHING
/* 0x176430, not matching yet */
void func_00176430(TASK *t)
{
    "DFB Reading";              /* SNK's progress messages, printed by nothing */
    if (f_8C0D8E0C()) {
        func_00155DA0(f_8C081690, t);
    }
}
#endif

void func_00176480(TASK *t)
{
    DEMO *w;
    int n;

    w = t->work;
    "Font Reading";
    n = w->b188;
    if (func_00176DA0(n)) {
        func_0019B970();
        func_00155DA0(func_001764F0, t);
    } else {
        func_00155DA0(func_00176370, t);
    }
}

void func_001764F0(TASK *t)
{
    if (func_0019C100_2() == 1) {
        func_00155DA0(func_00176370, t);
    }
}

#ifdef NON_MATCHING
/* probably 0x350940, not matching yet */
void f_8C0817A4(TASK *t)
{
    int l12;
    int l8;
    int l4;
    DEMO *w;

    l4 = 0;
    w = t->work;
    func_00155DA0(func_00176690, t);
}
#endif

/* opens the message window over the loaded file */
void func_001765D0(void)
{
    TASK *t;
    MESS *w;
    char *x;
    SETUP *q;
    int l4;
    char *p;

    x = 0;
    if (D_009BAF68->l20) {
        D_009BB578 = 1;
        q = &D_0092F35B_2;
        p = (char *)D_009BAF68 + D_009BAF68->l20;
        x = (char *)D_009BAF68 + D_009BAF68->l20;
        D_009BD510 = x;
        D_009BAE00 &= 0x7FFFFFFF;
        t = func_00155B50(func_0019ADF0, "MESS TASK", 65, 1596, 0);
        w = t->work;
        D_009BA344[0] = t;
        w->w0 = 16;
        w->w2 = 380;
        switch (q->b4) {
        case 0:
            w->w38 = 1;
            break;
        case 1:
            w->w38 = 0;
            break;
        case 2:
            w->w38 = 2;
            break;
        }
    }
}

void func_00176690(TASK *t)
{
    DEMO *w;
    void *r;

    w = t->work;
    if (!D_009BB578) {
        r = func_00178560();
        if (r) {
            w->w180 = 1;
            w->l184 &= ~16;
            w->p12 = r;
            D_009BB578 = 1;
        }
    }
    func_001770D0();
    if (w->l184 & 1) {
        D_009BA220 = 1;
        D_009BA240[0] = 0;
        func_00155CA0(t);
    } else {
        func_0017A650(w);
    }
    if (D_009BAE00 & 0x80000000) {
        func_0017A590();
    }
}

/* a message window's task */
void func_00176760(TASK *t)
{
    short *r;
    TASK *t2;
    DEMO *w2;
    DEMO *w;

    w = t->work;
    r = func_0017A650(w);
    if (!(w->l184 & 64)) {
        switch (w->b24) {
        case 0:
            func_001789E0(w);
            break;
        case 1:
            func_00178CF0(w);
            break;
        case 2:
            func_0017A260(w);
            break;
        }
    }
    if (w->l184 & 128) {
        w->l184 = w->l184 | 64;
        w->l184 &= ~128;
    }
    if (*r == 13) {
        t2 = w->t20;
        w2 = t2->work;
        w2->l184 |= 1;
        D_009BA240[w->b25] = 0;
        func_00155CA0(t);
        return;
    }
    if (*r == 12) {
        D_009BA240[w->b25] = 0;
        func_00155CA0(t);
        return;
    }
}

/* starts the demo task for message n; parent waits for it */
void func_001768A0(TASK *parent, short n)
{
    TASK *t;
    DEMO *w;

    t = func_00155B50(func_001763F0, "DEMO_D_TASK", 0, 216, 0);
    syMemSet(t->work, 0, 216);
    D_009BA240[0] = (int)t;
    w = t->work;
    w->t0 = t;
    w->t20 = parent;
    w->b188 = n;
    func_001785C0(n);
}

/* whether a player in the game holds a button */
int func_00176930(void)
{
    int i;
    int m;

    m = 0;
    for (i = 0; i < 4; i++) {
        if (sides_in_play & (1 << i)) {
            m |= func_00171B30(i, 2);
            m = m & ~0x2000;
        }
    }
    if (m & 0x1F00) {
        return 1;
    }
    return 0;
}

void func_00329840(TASK *t)
{
    func_001A0D40();
    func_001558C0();
    func_00155A10();
    func_0014D1F0();
    D_01DCF2A8 = 0;
    D_01DCF2A0 = 0;
    func_00155B50(func_00329960, "HowToDirector", 9, 4, 0);
    func_00156340(func_00130EE0);
    func_00155DA0(func_003298D0, t);
}

void func_003298D0(TASK *t)
{
    if (D_01DCF2A0) {
        func_001A0CC0();
        func_00155DA0(func_00329920, t);
    }
}

/* the end of the demo: free it and hand back */
void func_00329920(TASK *t)
{
    D_009BD9D0 = 255;
    func_00155940();
    func_00329FC0();
    func_00155DC0(t);
}

/* the how-to screens of each language */
char *D_003D1630[9] = {
    "HOW_000.LZ", "HOW_ASH_000.LZ", "HOW_OZ_000.LZ", "HOW_EL_000.LZ", "HOW_ASH_001.LZ",
    "HOW_ASH_002.LZ", "HOW_EFC_000_16.LZ", "HOW_EL_001.LZ", "HOW_EL_002.LZ",
};
char *D_003D1660[9] = {
    "HOW_001.LZ", "HOW_ASH_000.LZ", "HOW_OZ_000.LZ", "HOW_EL_000.LZ", "HOW_ASH_001.LZ",
    "HOW_ASH_002.LZ", "HOW_EFC_000_16.LZ", "HOW_EL_001.LZ", "HOW_EL_002.LZ",
};
char *D_003D1690[9] = {
    "HOW_002.LZ", "HOW_ASH_000.LZ", "HOW_OZ_000.LZ", "HOW_EL_000.LZ", "HOW_ASH_001.LZ",
    "HOW_ASH_002.LZ", "HOW_EFC_000_16.LZ", "HOW_EL_001.LZ", "HOW_EL_002.LZ",
};
NJS_TEXLIST D_003D16B8 = { D_01DCF2E0, 9 };
NJS_PVPDATA D_003D16C0 = { D_01DCF0A0, 0, 0, 0, 0 };
#define HOW_TEX (sizeof(D_003D1630) / sizeof(D_003D1630[0]))

/* "HowToDirector": load the screens and their palettes, then the movie, then play it */
void func_00329960(TASK *t)
{
    int i;
    int h;
    char *names[3] = {
        "HowToPlay_J_Movie.Mdp", "HowToPlay_E_Movie.Mdp", "HowToPlay_S_Movie.Mdp",
    };
    char **pp;
    char *pal[4] = {
        "HOW_EFC_000_16.pvp", "HOW_ASH_000.pvp", "HOW_EL_000.pvp", "HOW_OZ_000.pvp",
    };
    short ofs[4] = { 0x80, 0x100, 0x200, 0x300 };
    short bank[9] = { 0, 16, 48, 32, 16, 16, 8, 32, 32 };

    switch (D_01DCF2A8) {
    case 0:
        njSetBackColor(0, 0, 0);
        for (i = 0; i < HOW_TEX; i++) {
            D_01DCF2B0[i] = 0;
        }
        func_00322030();
        D_01DCF2A8 = 16;
    case 16:
        for (i = 0; i < HOW_TEX; i++) {
            switch (game_language) {
            case 0:
                h = func_0018E750(D_003D1630[i]);
                break;
            case 1:
                h = func_0018E750(D_003D1660[i]);
                break;
            case 2:
                h = func_0018E750(D_003D1690[i]);
                break;
            default:
                h = func_0018E750(D_003D1630[i]);
                break;
            }
            D_01DCF2B0[i] = func_001983B0(h);
            func_0018F420(&h);
        }
        D_01DCF2A8 = 32;
        break;
    case 32:
        for (i = 0; i < HOW_TEX; i++) {
            njSetTextureName(&D_01DCF2E0[i], D_01DCF2B0[i], i + 16, 0x40800000);
            PORT_ONLY(((void **)&D_01DCF2E0[i])[2] = D_01DCF2B0[i];)      /* as gameover.c: the function above is empty here (Vans) */
        }
        D_01DCF2A8 = 33;
    case 33:
        func_003036D0(&D_003D16B8);
        func_00197FF0();
        D_01DCF2A8 = 34;
        for (i = 0; i < 3; i++) {
            D_009BBB70[i] = 0;
        }
        break;
    case 34:
        if (func_003036A0()) {
#ifndef KOFXI_PORT      /* they are drawn from there (Vans); the select frees everything */
            for (i = 0; i < HOW_TEX; i++) {
                func_0018F420(&D_01DCF2B0[i]);
            }
#endif
            for (i = 0; i < 4; i++) {
                nuLoadPaletteFile(pal[i], &D_003D16C0);
                njSetPaletteMode(D_003D16C0.mode);
                njSetPaletteData(ofs[i], D_003D16C0.count, D_01DCF0A0);
            }
            njSetTexture(&D_003D16B8);
            for (i = 0; i < HOW_TEX; i++) {
                njSetPaletteBankNum(i, bank[i]);
            }
            D_01DCF2A8 = 48;
        }
        break;
    case 48:
        switch (game_language) {
        case 0:
            pp = &names[0];
            break;
        case 1:
            pp = &names[1];
            break;
        case 2:
            pp = &names[2];
            break;
        default:
            pp = &names[0];
            break;
        }
        if (func_0018F4B0(pp, 1)) {
            func_003225E0(D_009BBB70[0], 0, &D_003D16B8, 0, 0);
            D_01DCF2A8 = 0;
            func_0018F460();
            func_00155DA0(func_00329D90, t);
        }
        break;
    }
}

/* play the movie on a white background until it ends or a button is pressed */
void func_00329D90(TASK *t)
{
    int l8;
    unsigned short m;
    short w4;
    int n;

    m = 0;
    switch (game_language) {
    case 0:
        n = 6;
        break;
    case 1:
        n = 6;
        break;
    case 2:
        n = 6;
        break;
    default:
        n = 6;
        break;
    }
    switch (D_01DCF2A8) {
    case 0:
        func_001A0C00();
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        func_00322B60();
        func_00323890(n, 1, 0);
        func_00323890(9, 1, 0);
        D_01DCF2A8 = 1;
        break;
    case 1:
        if (sides_in_play & 1) {
            m |= func_00171B30(0, 2);
        }
        if (sides_in_play & 2) {
            m |= func_00171B30(1, 2);
        }
        if (sides_in_play & 4) {
            m |= func_00171B30(2, 2);
        }
        if (sides_in_play & 8) {
            m |= func_00171B30(3, 2);
        }
        if (m & 0x1F00) {
            D_01DCF2A8 = 32;
        }
        if (func_00323B40(n, 0)) {
            D_01DCF2A8 = 32;
        } else {
            break;
        }
    case 32:
        func_0014E340();
        func_00323890(8, 1, 0);
        D_01DCF2A8 = 33;
        break;
    case 33:
        if (func_00323B40(8, 0)) {
            D_01DCF2A8 = 48;
        } else {
            break;
        }
    case 48:
        njSetBackColor(0, 0, 0);
        D_01DCF2A0 = 1;
        break;
    }
}

/* free what the how-to loaded */
void func_00329FC0(void)
{
    func_00155A10();
    njReleaseTexture(&D_003D16B8);
    func_00322A70();
}
