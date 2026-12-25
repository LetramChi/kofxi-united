/* continue.c - "cntDemoDirector": the continue screen and its movies, and the choice of the
 * winning pose from the victory table
 * @base 8C0D3524 */
#include "kofxi.h"

typedef struct {
    long unk[4];
    void *work;                 /* 16 */
} TASK;

/* Ninja's NJS_TEXNAME and NJS_TEXLIST */
typedef struct {
    void *filename;
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned long nbTexture;
} NJS_TEXLIST;

/* the board's credit setting, as far as this file reads it */
typedef struct {
    unsigned char b0;
    unsigned char b1;           /* 1: each player has its own credits */
    char unk2[16];
} SX_SETTING;

/* a player's credits (3 bytes) */
typedef struct {
    char b0;
    char b1;
    char b2;                    /* 2: a credit is in */
} SX_CREDITINFO;

/* a line of the victory table vstable.bin (4 bytes), ended by b0 = 255 */
typedef struct {
    unsigned char b0;           /* 0: the character */
    unsigned char b1;           /* 1: the one beaten, 255 for any */
    short w2;                   /* 2: the pose */
} VSLINE;

extern VSLINE *g_8C12F54C;
extern void *g_8C35B158[32];
extern unsigned char g_8C27CAA4;
extern unsigned char g_8C27CB5E;
extern unsigned char g_8C27CB62;
extern unsigned char g_8C27CB70;
extern unsigned char g_8C27CB5D;
extern unsigned char g_8C369E14;
extern char g_8C27CAA2;
extern unsigned char g_8C27CA89;
extern unsigned char g_8C27D384[];
extern unsigned char g_8C27CB6C[];
extern unsigned char g_8C369644;
extern unsigned short g_8C27CB64;
extern unsigned char g_8C369E19;

/* this file's data: the movies' settings, the pictures' files and texture lists */
unsigned long g_8C130458[2] = {
    0x02000200, 0x00400040
};
unsigned long g_8C130460[49] = {
    0x00000000, 0x00000001, 0x00400000, 0x00000040, 0x00000000, 0x00B00148,
    0x00180008, 0x00000000, 0x01580000, 0x000800B0, 0x00000010, 0x00000000,
    0x00E00000, 0x002800F0, 0x00000000, 0x00000000, 0x00500000, 0x00000070,
    0x00000000, 0x00000050, 0x00700050, 0x00000000, 0x00A00000, 0x00500000,
    0x00000070, 0x00000000, 0x000000F0, 0x00700050, 0x00000000, 0x01400000,
    0x00500000, 0x00000070, 0x00000000, 0x00000190, 0x00700050, 0x00000000,
    0x00000000, 0x00500070, 0x00000070, 0x00000000, 0x00700050, 0x00700050,
    0x00000000, 0x00A00000, 0x00500070, 0x00000070, 0x00000000, 0x007000F0,
    0x00700050
};
char *g_8C130524[2] = { "co_000.lz", "co_001.lz" };

/* the file's variables, in the order they have in RAM (8C3695F8-8C369644) */
long g_8C3695F8;
NJS_TEXNAME g_8C3695FC[2];
void *g_8C369614[2];                    /* the two pictures */
char g_8C36961C;
long g_8C369620;
long g_8C369624;
NJS_TEXNAME g_8C369628[1];
void *g_8C369634[2];
char g_8C36963C;
long g_8C369640;

NJS_TEXLIST g_8C13052C = { g_8C3695FC, 2 };
unsigned long g_8C130534[1] = {
    0x02000200
};
unsigned long g_8C130538[95] = {
    0x00000000, 0x00000000, 0x00E00000, 0x00000028, 0x00000000, 0x000000E8,
    0x002800A8, 0x00000000, 0x01980000, 0x00480000, 0x00000010, 0x00000000,
    0x000001E8, 0x00180008, 0x00000000, 0x01F80000, 0x00080000, 0x00000010,
    0x00000000, 0x00300000, 0x003800F8, 0x00000000, 0x00000000, 0x00F80070,
    0x00000038, 0x00000000, 0x00300100, 0x003800F8, 0x00000000, 0x01000000,
    0x00F80070, 0x00000038, 0x00000000, 0x00B00000, 0x003800F8, 0x00000000,
    0x00000000, 0x00F800F0, 0x00000038, 0x00000000, 0x00B00100, 0x003800F8,
    0x00000000, 0x01000000, 0x00F800F0, 0x00000038, 0x00000000, 0x01500000,
    0x003800F8, 0x00000000, 0x00000000, 0x00F80190, 0x00000038, 0x00000000,
    0x01500100, 0x003800F8, 0x00000000, 0x01000000, 0x00F80190, 0x00000038,
    0x00000000, 0x01300000, 0x00180010, 0x00000000, 0x00100000, 0x00100130,
    0x00000018, 0x00000000, 0x01300020, 0x00180010, 0x00000000, 0x00300000,
    0x00100130, 0x00000018, 0x00000000, 0x01300040, 0x00180010, 0x00000000,
    0x00500000, 0x00100130, 0x00000018, 0x00000000, 0x01300060, 0x00180010,
    0x00000000, 0x00700000, 0x00100130, 0x00000018, 0x00000000, 0x01300080,
    0x00180010, 0x00000000, 0x00900000, 0x00100130, 0x00000018
};
char *g_8C1306B4[1] = { "cs_000.lz" };
char *g_8C1306B8[1] = { "ContinueService_Movie.Mdp" };
NJS_TEXLIST g_8C1306BC = { g_8C369628, 1 };

TASK *f_8C079918(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
void f_8C079A54(TASK *t);
void f_8C079B32(void (*func)(TASK *t), TASK *t);
void f_8C079850(void);
void f_8C0950CC(long n);
void f_8C095854(void);
void f_8C095800(void);
void f_8C0A0906(void);
void f_8C0DB304(void);
unsigned short f_8C07A47E(long pad, long kind);
int rand(void);
void f_8C09576C(unsigned char n);
void f_8C060FF2(void);
void f_8C060E54(void);
void f_8C061388(void);
void f_8C06154C(long n, long a, long b);
long f_8C06175A(long n, long a);
void f_8C0A1D8E(void);
void f_8C0A2060(long n, long a);
void sxCreditGetSetting(SX_SETTING *s);
void sxCreditGet(void *c);
void sxCreditGetInfo(unsigned char port, SX_CREDITINFO *info);
long sxCreditIsReady(unsigned char port);
unsigned short f_8C07A52A(long pad, long kind);
void njReleaseTexture(NJS_TEXLIST *tl);
void *f_8C0BD75E(char *name);
void *f_8C0EBEEC(void *p);
void f_8C0BEB70(void **pp);
void f_8C0BEB96(void);
short f_8C0BEBCA(char **p, long n);
long f_8C091E82(void);
void f_8C091F22(NJS_TEXLIST *tl);
void f_8C060B48(void);
void f_8C060BF8(void *a, long b, NJS_TEXLIST *tl, void *c, void *d, long e, long f);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned long index, unsigned long attr);
void f_8C079B50(TASK *t);
void f_8C07A118(void (*func)(TASK *t));
void f_8C0A9CB8(void);
void f_8C0DB380(void);
void f_8C0DB580(void);
void f_8C0CDB98(TASK *t);

void f_8C0D3814(TASK *t);
void f_8C0D384C(TASK *t);
void f_8C0D3A32(TASK *t);
void f_8C0D3A74(TASK *t);
void f_8C0D3AA8(TASK *t);
void f_8C0D3CB4(TASK *t);
void f_8C0D3EE6(void);
void f_8C0D3F34(TASK *t);
void f_8C0D414E(TASK *t);
void f_8C0D44E4(void);

/* the winning pose of character ch over character vs: the one the table gives, the one the
 * buttons held pick (A to D, with E four further), or one of the four at random */
short f_8C0D3524(long pad, unsigned char ch, unsigned char vs, char fixed)
{
    short base;
    short u32;
    long u28;
    unsigned short key;
    short u24;
    long sel;
    short u18;
    short res;
    short found;
    short u12;
    long u8;
    VSLINE *p;
    VSLINE *q;

    base = 0;
    sel = -1;
    res = -1;
    found = 0;
    p = g_8C12F54C;
    PORT_ONLY(port_speakers(&ch, &vs);)
    if (fixed) {
        res = 506;
    } else {
        while (p->b0 != 255) {
            if (p->b0 == ch) {
                found = 1;
                q = p;
                break;
            }
            p++;
        }
        if (found) {
            while (p->b0 == ch) {
                if (p->b1 == vs) {
                    res = p->w2;
                    break;
                }
                if (p->b1 == 255) {
                    base = p->w2;
                }
                p++;
            }
        }
        key = f_8C07A47E(pad, 1);
        if (key & 0xF00) {
            if (key & 0x100) {
                sel = 0;
            } else if (key & 0x200) {
                sel = 1;
            } else if (key & 0x400) {
                sel = 2;
            } else if (key & 0x800) {
                sel = 3;
            }
            if (key & 0x1000) {
                sel += 4;
            }
            res = base + (short)sel;
        }
        if (res == -1) {
            res = base + rand() * 0.000244140625f;
        }
    }
    return res;
}

/* starts the continue screen */
void f_8C0D36B0(TASK *t)
{
    f_8C095854();
    f_8C0DB304();
    f_8C079850();
    f_8C0A0906();
    njSetBackColor(0, 0, 0);
    f_8C0950CC(772);
    f_8C095800();
    g_8C369624 = 0;
    g_8C36961C = 0;
    f_8C079918(f_8C0D3AA8, "cntDemoDirector", 9, 0, 0);
    f_8C079B32(f_8C0D3814, t);
}

/* the same, going on to f_8C0CDB98 */
void f_8C0D3754(TASK *t)
{
    njSetBackColor(0, 0, 0);
    f_8C095854();
    f_8C0DB304();
    f_8C079850();
    f_8C0A0906();
    f_8C0A9CB8();
    f_8C0950CC(772);
    f_8C07A118(f_8C0CDB98);
    f_8C095800();
    g_8C36961C = 0;
    g_8C369624 = 0;
    f_8C079918(f_8C0D3AA8, "cntDemoDirector", 9, 0, 0);
    f_8C079B32(f_8C0D3814, t);
}

/* waits for the continue screen to be done */
void f_8C0D3814(TASK *t)
{
    if (g_8C36961C) {
        f_8C095800();
        f_8C079B32(f_8C0D384C, t);
    }
}

void f_8C0D384C(TASK *t)
{
    g_8C27CAA4 = 255;
    f_8C0DB380();
    f_8C0D3EE6();
    f_8C079B50(t);
}

/* starts the continue movie */
void f_8C0D3880(TASK *t)
{
    TASK *tk;
    long *w;

    f_8C095854();
    f_8C0DB304();
    f_8C079850();
    f_8C0A0906();
    njSetBackColor(0, 0, 0);
    f_8C0950CC(773);
    g_8C36963C = 0;
    tk = f_8C079918(f_8C0D3F34, "cntDemoDirector", 9, 4, 0);
    w = tk->work;
    g_8C369640 = 0;
    *w = -1;
    f_8C079B32(f_8C0D3A32, t);
    return;
}

/* the same, when the game asks for it and the side is not out of credits */
void f_8C0D3930(TASK *t)
{
    unsigned char c;
    TASK *tk;
    long *w;

    f_8C0DB304();
    f_8C095854();
    f_8C079850();
    f_8C0A0906();
    njSetBackColor(0, 0, 0);
    f_8C0950CC(773);
    f_8C07A118(f_8C0CDB98);
    g_8C36963C = 0;
    c = g_8C27CB5E;
    c &= 3;
    f_8C095800();
    if (g_8C369E19 & 8) {
        if (c != 3) {
            tk = f_8C079918(f_8C0D3F34, "cntDemoDirector", 9, 4, 0);
            w = tk->work;
            g_8C369640 = 0;
            *w = -1;
            f_8C079B32(f_8C0D3A32, t);
            return;
        }
    }
    f_8C079B32(f_8C0D3A74, t);
    return;
}

/* waits for the movie to be done */
void f_8C0D3A32(TASK *t)
{
    if (g_8C36963C) {
        f_8C095800();
        f_8C079B32(f_8C0D3A74, t);
    }
    f_8C0DB580();
}

void f_8C0D3A74(TASK *t)
{
    g_8C27CAA4 = 255;
    f_8C0DB380();
    f_8C0D44E4();
    f_8C079B50(t);
}

/* the director: loads the pictures and the movie, then plays it */
void f_8C0D3AA8(TASK *t)
{
    long i;
    void *p;
    char *names[1] = { "Continue_Movie.Mdp" };

    switch (g_8C369624) {
    case 0:
        for (i = 0; i < 2; i++) {
            g_8C369614[i] = 0;
        }
        f_8C060B48();
        g_8C3695F8 = 20;
        g_8C369620 = 0;
        g_8C369624 = 16;
    case 16:
        p = f_8C0BD75E(g_8C130524[0]);
        g_8C369614[0] = f_8C0EBEEC(p);
        f_8C0BEB70(&p);
        g_8C369624 = 17;
        break;
    case 17:
        p = f_8C0BD75E(g_8C130524[1]);
        g_8C369614[1] = f_8C0EBEEC(p);
        f_8C0BEB70(&p);
        g_8C369624 = 32;
        break;
    case 32:
        for (i = 0; i < 2; i++) {
            njSetTextureName(&g_8C3695FC[i], g_8C369614[i], i + 16, 0x40800000);
        }
        g_8C369624 = 33;
    case 33:
        f_8C091F22(&g_8C13052C);
        f_8C0A9CB8();
        g_8C369624 = 34;
        for (i = 0; i < 3; i++) {
            g_8C35B158[i] = 0;
        }
        break;
    case 34:
        if (f_8C091E82()) {
            g_8C369624 = 48;
        }
        break;
    case 48:
        if (f_8C0BEBCA(names, 1)) {
            f_8C060BF8(g_8C35B158[0], 0, &g_8C13052C, g_8C130458, g_8C130460, 0, 0);
            g_8C369624 = 0;
            f_8C0BEB96();
            f_8C079B32(f_8C0D3CB4, t);
        }
        break;
    }
}

/* after the movie: the countdown, the voice and the buttons that buy a continue */
void f_8C0D3CB4(TASK *t)
{
    long u8;
    unsigned short key;
    unsigned char i;
    long side;

    for (i = 0; i < g_8C27CB70; i++) {
        if ((1 << i) & g_8C27CB5E) {
            side = i;
        }
    }
    switch (g_8C369624) {
    case 0:
        f_8C095800();
        f_8C09576C(side);
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        f_8C060FF2();
        f_8C06154C(0, 1, 0);
        g_8C369624 = 1;
        break;
    case 1:
        if (f_8C06175A(0, 0)) {
            f_8C061388();
            g_8C369624 = 16;
        } else {
            break;
        }
    case 16:
        key = f_8C07A47E(side, 2);
        if ((1 << side) & g_8C27CB62) {
            g_8C369620 = 0;
            g_8C3695F8 = 20;
        }
        if ((key & 0x1F00) && g_8C3695F8 <= 17) {
            g_8C369620 = 0;
            g_8C3695F8--;
        }
        if (g_8C369620 >= 60) {
            g_8C369620 = 0;
            g_8C3695F8--;
        }
        if (g_8C3695F8 < 0) {
            f_8C061388();
            g_8C369624 = 32;
            g_8C3695F8 = 0;
        } else {
            if (!g_8C369620) {
                f_8C061388();
                f_8C060FF2();
                f_8C06154C(1, 1, 0);
            }
            g_8C369620++;
            break;
        }
    case 32:
        f_8C0A1D8E();
        f_8C060FF2();
        f_8C06154C(2, 1, 0);
        g_8C369624 = 33;
        break;
    case 33:
        if (f_8C06175A(2, 0)) {
            g_8C369624 = 48;
        }
        break;
    case 48:
        g_8C36961C = 1;
        break;
    }
}

/* frees the pictures and the movie */
void f_8C0D3EE6(void)
{
    f_8C079850();
    njReleaseTexture(&g_8C13052C);
    f_8C060E54();
    f_8C0BEB70(&g_8C369614[0]);
    f_8C0BEB70(&g_8C369614[1]);
}

/* the director of the continue-service movie */
void f_8C0D3F34(TASK *t)
{
    long i;
    void *p;
    long *w;

    w = t->work;
    switch (g_8C369640) {
    case 0:
        for (i = 0; i < 2; i++) {
            g_8C369634[i] = 0;
        }
        f_8C060B48();
        g_8C369640 = 16;
    case 16:
        p = f_8C0BD75E(g_8C1306B4[0]);
        g_8C369634[0] = f_8C0EBEEC(p);
        f_8C0BEB70(&p);
        g_8C369640 = 32;
    case 32:
        for (i = 0; i < 1; i++) {
            njSetTextureName(&g_8C369628[i], g_8C369634[i], i + 16, 0x40800000);
        }
        g_8C369640 = 33;
    case 33:
        f_8C091F22(&g_8C1306BC);
        f_8C0A9CB8();
        g_8C369640 = 34;
        for (i = 0; i < 2; i++) {
            g_8C35B158[i] = 0;
            f_8C0BEB70(&g_8C369634[i]);
        }
        break;
    case 34:
        if (f_8C091E82()) {
            g_8C369640 = 48;
            f_8C0A9CB8();
            f_8C0BEB96();
            f_8C060B48();
        }
        break;
    case 48:
        if (f_8C0BEBCA(g_8C1306B8, 1)) {
            for (i = 0; i < sizeof g_8C1306B8 / sizeof g_8C1306B8[0]; i++) {
                f_8C060BF8(g_8C35B158[i], 0, &g_8C1306BC, g_8C130534, g_8C130538, 0, 0);
            }
            f_8C0BEB96();
            g_8C369640 = 0;
            f_8C079B32(f_8C0D414E, t);
        }
        break;
    }
}

/* after the continue-service movie: the voices, then a button picks the service */
void f_8C0D414E(TASK *t)
{
    long u96;
    unsigned short key = 0;
    short u92;
    long kind;
    long *w;
    long tbl[3][7] = {
        { 1, 0, 2, 3, 4, 5, 0 },
        { 7, 6, 8, 9, 10, 11, 0 },
        { 13, 12, 14, 15, 16, 17, 0 }
    };

    w = t->work;
    switch (g_8C369E14) {
    case 0:
        kind = 0;
        break;
    case 1:
        kind = 1;
        break;
    case 2:
        kind = 2;
        break;
    default:
        kind = 0;
        break;
    }
    switch (g_8C369640) {
    case 0:
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        f_8C060FF2();
        *w = tbl[kind][0];
        f_8C06154C(*w, 1, 0);
        g_8C369620 = 60;
        g_8C3695F8 = 9;
        g_8C369640 = 1;
    case 1:
        if (f_8C06175A(*w, 0)) {
            f_8C061388();
            g_8C369640 = 16;
        } else {
            break;
        }
    case 16:
        f_8C060FF2();
        *w = tbl[kind][1];
        f_8C06154C(*w, 1, 0);
        g_8C369640 = 17;
    case 17:
        if (g_8C27CB5D & 1) {
            key = f_8C07A47E(0, 2);
        } else if (g_8C27CB5D & 2) {
            key = f_8C07A47E(1, 2);
        } else if (g_8C27CB5D & 4) {
            key = f_8C07A47E(2, 2);
        } else if (g_8C27CB5D & 8) {
            key = f_8C07A47E(3, 2);
        }
        if (g_8C369620 < 0) {
            g_8C369620 = 60;
            g_8C3695F8--;
        }
        g_8C369620--;
        if (g_8C3695F8 < 0) {
            key |= 0x800;
            g_8C3695F8 = 0;
        }
        if (key & 0x700) {
            if (key & 0x100) {
                g_8C27CAA2 = 1;
                *w = tbl[kind][2];
            } else if (key & 0x200) {
                g_8C27CAA2 = 2;
                *w = tbl[kind][3];
            } else if (key & 0x400) {
                g_8C27CAA2 = 4;
                *w = tbl[kind][4];
            }
            g_8C369640 = 32;
        } else if (key & 0x800) {
            g_8C27CAA2 = 0;
            *w = tbl[kind][5];
            g_8C369640 = 32;
        }
        break;
    case 32:
        f_8C0A2060(294, 0);
        f_8C0A1D8E();
        f_8C06154C(*w, 1, 0);
        g_8C369640 = 33;
        break;
    case 33:
        if (f_8C06175A(*w, 0)) {
            njSetBackColor(0, 0, 0);
            g_8C369640 = 48;
        }
        break;
    case 48:
        g_8C36963C = 1;
        break;
    }
}

/* frees the continue-service movie */
void f_8C0D44E4(void)
{
    f_8C079850();
    njReleaseTexture(&g_8C1306BC);
    f_8C060E54();
}

/* whether side may continue now: 0 no, 1 or 2 by the first rule, 3 or 4 by the second,
 * 5 or 6 by its start button */
char f_8C0D4510(unsigned char side)
{
    long r;
    unsigned short key;
    SX_SETTING set;
    unsigned char cr[48];
    SX_INPUT_SYSTEM *sys;
    SX_CREDITINFO info[2];

    sxCreditGetSetting(&set);
    sxCreditGet(cr);
    if (!set.b1) {
        sxCreditGetInfo(0, &info[side]);
    } else {
        sxCreditGetInfo(side, &info[side]);
    }
    if (!((1 << side) & g_8C27CA89)) {
        if (!(g_8C27D384[side] & 3)) {
            if (g_8C27CB6C[side] == 0 || g_8C27CB6C[side] == 2) {
                sys = sxInputGetSystem();
                if (g_8C369644 == 1) {
                    if (sxCreditIsReady(side) == 1) {
                        return 1;
                    } else {
                        return 2;
                    }
                } else if (g_8C369644 == 2) {
                    if (sxCreditIsReady(side) == 1) {
                        return 3;
                    } else {
                        return 4;
                    }
                }
                if (sys->off & 0x2000) {
                    key = f_8C07A52A(side, 2);
                    if (sxCreditIsReady(side) == 1) {
                        if (key & 0x2000) {
                            r = sxCreditIsReady(side);
                            if (r == 1) {
                                return 5;
                            } else {
                                return 6;
                            }
                        }
                    } else {
                        if (g_8C27CB64 != 512 && g_8C27CB64 != 513) {
                            if (cr[7] != 1 && info[side].b2 && (key & 0x2000)) {
                                return 6;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

/* whether side, not playing, has a credit: 1 or 2, else 0 */
char f_8C0D4720(unsigned char side)
{
    long r;
    long u4;
    long u0;

    if (!g_8C27CB6C[side]) {
        if (sxCreditIsReady(side) == 1) {
            r = sxCreditIsReady(side);
            if (r == 1) {
                return 1;
            } else {
                return 2;
            }
        }
    }
    return 0;
}
