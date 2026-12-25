/* howto.c - the message window ("MESS TASK") and the how-to-play demo ("HowToDirector").
 * @base 8C081530 */
#include "kofxi.h"

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    long unk[4];
    void *work;
} TASK;

/* the message file as loaded: offsets from its start */
typedef struct {
    long l0;
    long l4;
    long l8;
    long l12;                   /* 12: the text */
    long l16;                   /* 16 */
    long l20;                   /* 20: the message window's data */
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
    long l8;                    /* 8 */
    void *p12;                  /* 12 */
    char *p16;                  /* 16 */
    TASK *t20;                  /* 20: the task that waits on it */
    char b24;                   /* 24: how it is drawn */
    unsigned char b25;          /* 25: its slot */
    char unk26[154];
    short w180;                 /* 180 */
    char unk182[2];
    long l184;                  /* 184: flags */
    unsigned char b188;         /* 188 */
    char unk189[27];
} DEMO;

/* Ninja's NJS_TEXNAME, NJS_TEXLIST and the palette file's header */
typedef struct {
    void *filename;
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned long nbTexture;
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

extern MSGHDR *g_8C13076C;
extern char g_8C130D71;
extern unsigned char g_8C27CB5D;
extern char *g_8C35BE8C;
extern SETUP g_8C369E10;
extern unsigned long g_8C369EA0;
extern unsigned char g_8C369E14;   /* the language: 0 Japanese, 1 English, 2 Spanish */
extern unsigned char g_8C27CAA4;
extern long g_8C35B158[];

void syMemSet4(void *p, long v, long n);
void syMemSet(void *p, long v, long n);
void njTextureFilterMode(long mode);
TASK *f_8C079918(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
void f_8C079A54(TASK *t);
void f_8C079B32(void (*func)(TASK *t), TASK *t);
char f_8C0C9BE6(void);
void f_8C0C9590(void);
void f_8C0C75A0(TASK *t);
void f_8C0D6634(void);
short *f_8C0D66D0(DEMO *w);
char f_8C0D7B54(long n);
void f_8C0D7B76(DEMO *w);
char f_8C0D7D80(void);
void f_8C0D7D9C(void);
void f_8C0D7DD4(void);
void f_8C0D8DE4(void);
char f_8C0D8E0C(void);
void f_8C0D8E4E(void);
void *f_8C0D94B8(void);
void f_8C0E07A0(DEMO *w);
void f_8C0E0FA8(DEMO *w);
void f_8C0E1CA0(DEMO *w);
void f_8C0E9028(void);
char f_8C0EBEDA(void);
void f_8C0D94FC(short n);
unsigned short f_8C07A47E(long port, long mode);
void f_8C095854(void);
void f_8C0DB304(void);
void f_8C079850(void);
void f_8C0A0906(void);
void f_8C095800(void);
void f_8C07A118(void (*func)(void));
void f_8C0669EE(void);
void f_8C081620(TASK *t);
void f_8C081C74(TASK *t);
void f_8C081CAC(TASK *t);
void f_8C081CE0(TASK *t);
void f_8C082108(TASK *t);
void f_8C0822CA(void);
void f_8C0DB380(void);
void f_8C079B50(TASK *t);
void njSetBackColor(unsigned long c1, unsigned long c2, unsigned long c3);
void f_8C060B48(void);
long f_8C0BD75E(char *name);
void *f_8C0EBEEC(long h);
void f_8C0BEB70(void *p);
void njSetTextureName(NJS_TEXNAME *texname, void *addr, unsigned long globalIndex, unsigned long attr);
void f_8C091F22(NJS_TEXLIST *tl);
void f_8C0A9CB8(void);
long f_8C091E82(void);
void nuLoadPaletteFile(char *name, NJS_PVPDATA *pvp);
void njSetPaletteMode(unsigned long mode);
void njSetPaletteData(long offset, long count, void *data);
void njSetTexture(NJS_TEXLIST *tl);
void njSetPaletteBankNum(unsigned long bank, long n);
short f_8C0BEBCA(char **p, long n);
void f_8C060D00(long data, long start, NJS_TEXLIST *tl, long slot, long count);
void f_8C0BEB96(void);
void f_8C095750(void);
void f_8C060FF2(void);
TASK *f_8C06154C(long i, long mode, long slot);
long f_8C06175A(long a, long b);
void f_8C0A1D8E(void);
void njReleaseTexture(NJS_TEXLIST *texlist);
void f_8C060E54(void);

void f_8C08164C(TASK *t);
void f_8C081690(TASK *t);
void f_8C0816D8(TASK *t);
void f_8C081738(TASK *t);
void f_8C0817A4(TASK *t);
void f_8C0818B0(TASK *t);

/* the file's variables, in the order they have in RAM (8C217544-8C217924) */
char g_8C217544;
char g_8C217545;
long g_8C217548[20];
unsigned char g_8C217598[180];          /* nothing refers to it */
TASK *g_8C21764C[15];
char g_8C217688;
NJS_TEXNAME g_8C21768C[9];
void *g_8C2176F8[9];
unsigned char g_8C21771C[2];            /* nothing refers to it */
short g_8C21771E;
char g_8C217720;
unsigned char g_8C217721[1];            /* nothing refers to it */
char g_8C217722[514];

/* the message windows are all closed */
void f_8C081530(void)
{
    syMemSet4(g_8C217548, 0, 80);
    g_8C217544 = 0;
    g_8C217688 = 0;
}

/* where the text of the loaded message file is */
void f_8C081550(DEMO *w)
{
    char *p;

    if (!g_8C13076C) {
        return;
    }
    p = (char *)g_8C13076C + g_8C13076C->l12;
    w->p4 = p;
    w->p12 = p;
    p = (char *)g_8C13076C + g_8C13076C->l16;
    w->p16 = p;
}

void f_8C0815AC(TASK *t)
{
    DEMO *w;

    w = t->work;
    f_8C0D8DE4();
    f_8C0D7B76(w);
    if (!f_8C0D7D80()) {
        g_8C217544 = 1;
        g_8C217548[0] = 0;
        f_8C079A54(t);
        return;
    }
    f_8C079B32(f_8C08164C, t);
}

void f_8C081620(TASK *t)
{
    njTextureFilterMode(0);
    f_8C079B32(f_8C0816D8, t);
}

void f_8C08164C(TASK *t)
{
    "DFB Reading";              /* SNK's progress messages, printed by nothing */
    if (f_8C0D8E0C()) {
        f_8C0E9028();
        f_8C0D7D9C();
        f_8C079B32(f_8C081690, t);
    }
}

void f_8C081690(TASK *t)
{
    DEMO *w;

    w = t->work;
    "DFB Extracting";
    if (f_8C0EBEDA()) {
        f_8C0D8E4E();
        f_8C081550(w);
        f_8C079B32(f_8C0817A4, t);
    }
}

void f_8C0816D8(TASK *t)
{
    DEMO *w;
    long n;

    w = t->work;
    "Font Reading";
    n = w->b188;
    if (f_8C0D7B54(n)) {
        f_8C0C9590();
        f_8C079B32(f_8C081738, t);
    } else {
        f_8C079B32(f_8C0815AC, t);
    }
}

void f_8C081738(TASK *t)
{
    if (f_8C0C9BE6() == 1) {
        f_8C079B32(f_8C0815AC, t);
    }
}

void f_8C081768(TASK *t)
{
    if (f_8C0C9BE6() == 1) {
        f_8C0C9590();
        f_8C079B32(f_8C081738, t);
    }
}

void f_8C0817A4(TASK *t)
{
    long l12;
    long l8;
    long l4;
    DEMO *w;

    l4 = 0;
    w = t->work;
    f_8C079B32(f_8C0818B0, t);
}

/* opens the message window over the loaded file */
void f_8C0817D0(void)
{
    TASK *t;
    MESS *w;
    char *x;
    SETUP *q;
    long l4;
    char *p;

    x = 0;
    if (g_8C13076C->l20) {
        g_8C130D71 = 1;
        q = &g_8C369E10;
        p = (char *)g_8C13076C + g_8C13076C->l20;
        x = (char *)g_8C13076C + g_8C13076C->l20;
        g_8C35BE8C = x;
        g_8C369EA0 &= 0x7FFFFFFF;
        t = f_8C079918(f_8C0C75A0, "MESS TASK", 65, 1596, 0);
        w = t->work;
        g_8C21764C[0] = t;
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

void f_8C0818B0(TASK *t)
{
    DEMO *w;
    void *r;

    w = t->work;
    if (!g_8C130D71) {
        r = f_8C0D94B8();
        if (r) {
            w->w180 = 1;
            w->l184 &= ~16;
            w->p12 = r;
            g_8C130D71 = 1;
        }
    }
    f_8C0D7DD4();
    if (w->l184 & 1) {
        g_8C217544 = 1;
        g_8C217548[0] = 0;
        f_8C079A54(t);
    } else {
        f_8C0D66D0(w);
    }
    if (g_8C369EA0 & 0x80000000) {
        f_8C0D6634();
    }
}

/* a message window's task */
void f_8C081954(TASK *t)
{
    short *r;
    TASK *t2;
    DEMO *w2;
    DEMO *w;

    w = t->work;
    r = f_8C0D66D0(w);
    if (!(w->l184 & 64)) {
        switch (w->b24) {
        case 0:
            f_8C0E07A0(w);
            break;
        case 1:
            f_8C0E0FA8(w);
            break;
        case 2:
            f_8C0E1CA0(w);
            break;
        }
    }
    if (w->l184 & 128) {
        w->l184 |= 64;
        w->l184 &= ~128;
    }
    if (*r == 13) {
        t2 = w->t20;
        w2 = t2->work;
        w2->l184 |= 1;
        g_8C217548[w->b25] = 0;
        f_8C079A54(t);
        return;
    }
    if (*r == 12) {
        g_8C217548[w->b25] = 0;
        f_8C079A54(t);
        return;
    }
}

/* starts the demo task for message n; parent waits for it */
void f_8C081A74(TASK *parent, short n)
{
    TASK *t;
    DEMO *w;

    t = f_8C079918(f_8C081620, "DEMO_D_TASK", 0, 216, 0);
    syMemSet(t->work, 0, 216);
    g_8C217548[0] = (long)t;
    w = t->work;
    w->t0 = t;
    w->t20 = parent;
    w->b188 = n;
    f_8C0D94FC(n);
}

/* whether a player in the game holds a button */
long f_8C081AF4(void)
{
    long i;
    long m;

    m = 0;
    for (i = 0; i < 4; i++) {
        if (1 << i & g_8C27CB5D) {
            m |= f_8C07A47E(i, 2);
            m = m & ~0x2000;
        }
    }
    if (m & 0x1F00) {
        return 1;
    }
    return 0;
}

void f_8C081B6C(TASK *t)
{
    f_8C095854();
    f_8C0DB304();
    f_8C079850();
    f_8C0A0906();
    g_8C21771E = 0;
    g_8C217720 = 0;
    f_8C079918(f_8C081CE0, "HowToDirector", 9, 4, 0);
    f_8C079B32(f_8C081C74, t);
}

void f_8C081BE8(TASK *t)
{
    f_8C095854();
    f_8C0DB304();
    f_8C079850();
    f_8C0A0906();
    g_8C21771E = 0;
    g_8C217720 = 0;
    f_8C079918(f_8C081CE0, "HowToDirector", 9, 4, 0);
    f_8C07A118(f_8C0669EE);
    f_8C079B32(f_8C081C74, t);
}

void f_8C081C74(TASK *t)
{
    if (g_8C217720) {
        f_8C095800();
        f_8C079B32(f_8C081CAC, t);
    }
}

/* the end of the demo: free it and hand back */
void f_8C081CAC(TASK *t)
{
    g_8C27CAA4 = 255;
    f_8C0DB380();
    f_8C0822CA();
    f_8C079B50(t);
}

/* the how-to screens of each language */
char *g_8C12A740[9] = {
    "HOW_000.LZ", "HOW_ASH_000.LZ", "HOW_OZ_000.LZ", "HOW_EL_000.LZ", "HOW_ASH_001.LZ",
    "HOW_ASH_002.LZ", "HOW_EFC_000_16.LZ", "HOW_EL_001.LZ", "HOW_EL_002.LZ",
};
char *g_8C12A764[9] = {
    "HOW_001.LZ", "HOW_ASH_000.LZ", "HOW_OZ_000.LZ", "HOW_EL_000.LZ", "HOW_ASH_001.LZ",
    "HOW_ASH_002.LZ", "HOW_EFC_000_16.LZ", "HOW_EL_001.LZ", "HOW_EL_002.LZ",
};
char *g_8C12A788[9] = {
    "HOW_002.LZ", "HOW_ASH_000.LZ", "HOW_OZ_000.LZ", "HOW_EL_000.LZ", "HOW_ASH_001.LZ",
    "HOW_ASH_002.LZ", "HOW_EFC_000_16.LZ", "HOW_EL_001.LZ", "HOW_EL_002.LZ",
};
NJS_TEXLIST g_8C12A7AC = { g_8C21768C, 9 };
NJS_PVPDATA g_8C12A7B4 = { g_8C217722, 0, 0, 0, 0 };

#define HOW_TEX (sizeof(g_8C12A740) / sizeof(g_8C12A740[0]))

/* "HowToDirector": load the screens and their palettes, then the movie, then play it */
void f_8C081CE0(TASK *t)
{
    long i;
    long h;
    char *names[3] = {
        "HowToPlay_J_Movie.Mdp", "HowToPlay_E_Movie.Mdp", "HowToPlay_S_Movie.Mdp",
    };
    char **pp;
    char *pal[4] = {
        "HOW_EFC_000_16.pvp", "HOW_ASH_000.pvp", "HOW_EL_000.pvp", "HOW_OZ_000.pvp",
    };
    short ofs[4] = { 0x80, 0x100, 0x200, 0x300 };
    short bank[9] = { 0, 16, 48, 32, 16, 16, 8, 32, 32 };

    switch (g_8C21771E) {
    case 0:
        njSetBackColor(0, 0, 0);
        for (i = 0; i < HOW_TEX; i++) {
            g_8C2176F8[i] = 0;
        }
        f_8C060B48();
        g_8C21771E = 16;
    case 16:
        for (i = 0; i < HOW_TEX; i++) {
            switch (g_8C369E14) {
            case 0:
                h = f_8C0BD75E(g_8C12A740[i]);
                break;
            case 1:
                h = f_8C0BD75E(g_8C12A764[i]);
                break;
            case 2:
                h = f_8C0BD75E(g_8C12A788[i]);
                break;
            default:
                h = f_8C0BD75E(g_8C12A740[i]);
                break;
            }
            g_8C2176F8[i] = f_8C0EBEEC(h);
            f_8C0BEB70(&h);
        }
        g_8C21771E = 32;
        break;
    case 32:
        for (i = 0; i < HOW_TEX; i++) {
            njSetTextureName(&g_8C21768C[i], g_8C2176F8[i], i + 16, 0x40800000);
        }
        g_8C21771E = 33;
    case 33:
        f_8C091F22(&g_8C12A7AC);
        f_8C0A9CB8();
        g_8C21771E = 34;
        for (i = 0; i < 3; i++) {
            g_8C35B158[i] = 0;
        }
        break;
    case 34:
        if (f_8C091E82()) {
            for (i = 0; i < HOW_TEX; i++) {
                f_8C0BEB70(&g_8C2176F8[i]);
            }
            for (i = 0; i < 4; i++) {
                nuLoadPaletteFile(pal[i], &g_8C12A7B4);
                njSetPaletteMode(g_8C12A7B4.mode);
                njSetPaletteData(ofs[i], g_8C12A7B4.count, g_8C217722);
            }
            njSetTexture(&g_8C12A7AC);
            for (i = 0; i < HOW_TEX; i++) {
                njSetPaletteBankNum(i, bank[i]);
            }
            g_8C21771E = 48;
        }
        break;
    case 48:
        switch (g_8C369E14) {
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
        if (f_8C0BEBCA(pp, 1)) {
            f_8C060D00(g_8C35B158[0], 0, &g_8C12A7AC, 0, 0);
            g_8C21771E = 0;
            f_8C0BEB96();
            f_8C079B32(f_8C082108, t);
        }
        break;
    }
}

/* play the movie on a white background until it ends or a button is pressed */
void f_8C082108(TASK *t)
{
    long l8;
    unsigned short m;
    short w4;
    long n;

    m = 0;
    switch (g_8C369E14) {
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
    switch (g_8C21771E) {
    case 0:
        f_8C095750();
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        f_8C060FF2();
        f_8C06154C(n, 1, 0);
        f_8C06154C(9, 1, 0);
        g_8C21771E = 1;
        break;
    case 1:
        if (g_8C27CB5D & 1) {
            m |= f_8C07A47E(0, 2);
        }
        if (g_8C27CB5D & 2) {
            m |= f_8C07A47E(1, 2);
        }
        if (g_8C27CB5D & 4) {
            m |= f_8C07A47E(2, 2);
        }
        if (g_8C27CB5D & 8) {
            m |= f_8C07A47E(3, 2);
        }
        if (m & 0x1F00) {
            g_8C21771E = 32;
        }
        if (f_8C06175A(n, 0)) {
            g_8C21771E = 32;
        } else {
            break;
        }
    case 32:
        f_8C0A1D8E();
        f_8C06154C(8, 1, 0);
        g_8C21771E = 33;
        break;
    case 33:
        if (f_8C06175A(8, 0)) {
            g_8C21771E = 48;
        } else {
            break;
        }
    case 48:
        njSetBackColor(0, 0, 0);
        g_8C217720 = 1;
        break;
    }
}

/* free what the how-to loaded */
void f_8C0822CA(void)
{
    f_8C079850();
    njReleaseTexture(&g_8C12A7AC);
    f_8C060E54();
}
