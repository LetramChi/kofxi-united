/* rndload.c - loading a round step by step: the next stage's picture, the fighters' and the
 * stage's files, the effects' palette
 * @base 8C0CC818 */
#include "kofxi.h"

typedef struct TASK {
    long unk[4];
    void *work;                 /* 16 */
} TASK;

/* a member of a team (32 bytes) */
typedef struct {
    char b0;
    unsigned char b1;           /* 1: the character */
    char unk2[2];
    unsigned char b4;           /* 4: the character chosen */
    char unk5[3];
    short w8;                   /* 8: its life */
    short w10;                  /* 10: the life shown */
    short w12;                  /* 12 */
    short w14;                  /* 14 */
    char unk16[8];
    char b24;                   /* 24 */
    char b25;                   /* 25 */
    char unk26[6];
} MEMBER;

/* a player's slot (504 bytes) */
typedef struct {
    char unk0;
    char b1;                    /* 1: the member on the floor */
    char unk2;
    unsigned char b3;           /* 3: the member on the floor */
    char unk4;
    unsigned char b5;           /* 5: members in the team */
    char b6;                    /* 6 */
    char b7;                    /* 7: hits in the combo */
    char b8;                    /* 8 */
    char unk9;
    unsigned char b10;          /* 10: 1 for a human, 2 for the CPU */
    char unk11;
    long l12;                   /* 12 */
    char unk16[2];
    short w18;                  /* 18 */
    char unk20[20];
    char b40[3];                /* 40: the team order */
    char unk43[13];
    long l56[2];                /* 56: the two gauges' totals */
    char unk64[4];
    long l68;                   /* 68 */
    long l72;                   /* 72 */
    long l76;                   /* 76 */
    unsigned char b80;          /* 80 */
    char unk81[3];
    TASK *t84;                  /* 84: the member on the floor's task */
    TASK *t88;                  /* 88 */
    TASK *l92[3];               /* 92 */
    TASK *tasks[3];             /* 104: the members' tasks */
    char unk116[12];
    long l128[6];               /* 128 */
    long l152[6];               /* 152 */
    long l176[8];               /* 176 */
    long l208[8];               /* 208 */
    TASK *l240[3];              /* 240 */
    MEMBER team[3];             /* 252 */
    char unk348[150];
    char b498;                  /* 498 */
    char unk499;
    long l500;                  /* 500 */
} PLAYER;

/* a fighter's work area, as far as this file reads it */
typedef struct {
    char unk0[4];
    float f4;                   /* 4 */
    char b8;                    /* 8 */
    char unk9[131];
    char b140;                  /* 140 */
    char unk141[3];
    float f144;                 /* 144 */
    float f148;                 /* 148 */
    char unk152[4];
    char x156[64];              /* 156 */
    long l220;                  /* 220 */
    char unk224[10];
    short w234;                 /* 234: the character */
    short w236;                 /* 236 */
    char unk238[4];
    short w242;                 /* 242 */
    char unk244[2];
    char b246;                  /* 246 */
    char unk247[917];
    long l1164[5];              /* 1164 */
    char unk1184[4];
    char b1188;                 /* 1188 */
    char unk1189[75];
    char b1264;                 /* 1264 */
} FIGHTER;

/* the work area of the member change task */
typedef struct {
    long side;                  /* 0 */
    long member;                /* 4 */
    long step;                  /* 8 */
} CHANGE;

typedef struct {
    void *filename;
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned long nbTexture;
} NJS_TEXLIST;

void f_8C0CCA80(void);
long f_8C0CCAA0(void);
void f_8C0859A4(void);
void f_8C0DB690(void);
void f_8C0AAD5A(void);
void f_8C0AFDA8(void);
void f_8C0C5DA4(void);
void f_8C060FF2(void);
void f_8C061084(long a, long b, float x, float y);
extern PLAYER g_8C27CBA4[4];
void f_8C0BEB70(void *p);
void f_8C0BEB96(void);
void njReleaseTexture(void *tl);
void f_8C0BEC9C(void);
void f_8C0CCA2A(void);
extern long g_8C35C130;
short f_8C0BEBCA(void *p, long a);
extern char *g_8C12F2B4[];
extern char *g_8C12F2B8[];
extern void *g_8C35B158[];
void *f_8C0EBEEC(void *p);
void njSetTextureName(NJS_TEXNAME *t, void *addr, long n, unsigned long attr);
extern NJS_TEXLIST g_8C12F2BC;
extern short g_8C12F15C[][2];
extern CLIPDEF g_8C12F164[];
void f_8C091F22(void *tl);
long f_8C091E82(void);
void f_8C0A9CB8(void);
void f_8C060BF8(void *p, long a, void *b, void *c, void *d, long e, long f);
unsigned short f_8C061514(long a, long b);
void f_8C06154C(long a, long b, long c);
extern char g_8C2179A0;
void f_8C060B48(void);
void f_8C0BBDE4(void);
void f_8C0857F4(void);
extern char g_8C3599DC;
extern char g_8C12B09C;
void f_8C095750(void);
#ifdef KOFXI_PORT             /* what it is; SHC gives the ROM's code with the other */
short f_8C0886AC(void);
#else
long f_8C0886AC(void);
#endif
long f_8C0A611C(void);
long f_8C0BC190(void);
long f_8C0CF40A(void);
long f_8C0BC034(void);
long f_8C0CCE08(unsigned char *step);
long njCalcTexture(long a);
long f_8C0CD1CC(unsigned char ch);
long f_8C0BDC70(long n);
void syMallocStat(unsigned long *a, unsigned long *b);
unsigned char f_8C0CD0DC(MEMBER *m, char n);
long f_8C0BCA62(long ch);
void njSetTextureInfo(void *info, void *tex, long attr, long w, long h);
extern char g_8C21B1D0[];
extern NJS_TEXNAME g_8C2181D0[1024];
extern NJS_TEXLIST g_8C12AFEC;
void nuLoadTexture(NJS_TEXLIST *tl);
extern long g_8C12B0A4;
long f_8C0CF324(MEMBER *m, char n);
long f_8C0D06A6(long ch, long a);
void f_8C0BE740(long ch, void *tl, void *a, void *b, long size);
extern NJS_TEXLIST g_8C12F154;
void f_8C0BED72(long ch);
long f_8C091D88(const char *name);
unsigned char f_8C0A3614(long side);
void f_8C0CC184(MEMBER *m, char n);
unsigned char f_8C06796C(long side);
extern long g_8C35BF24;
void f_8C07961E(long attr, short ch, FIGHTER *f);
void f_8C0840AC(FIGHTER *f, void *data, long size);
extern void *g_8C12968C[][3];
float f_8C08D170(long attr, char b);
short f_8C0BD284(short ch);
void f_8C07929A(long attr, short ch, FIGHTER *f, long side, long member);
void f_8C0939B0(void *p, void *q, long n);
void f_8C079A54(TASK *t);
unsigned char f_8C0A3B50(void);
unsigned char f_8C0A39C8(void);
unsigned char f_8C0A3AF0(void);
void f_8C0CECEC(void);
void f_8C0CED80(void);
void f_8C095814(void);
void f_8C079B50(TASK *t);
void f_8C095568(void);
void f_8C079B32(void (*func)(TASK *t), TASK *t);
void f_8C0CA038(TASK *t);
void f_8C0D1D60(TASK *t);
void f_8C0CEC3C(char a);
void f_8C0CEC4A(char a);
void f_8C0D1E14(TASK *t);
void f_8C0D3754(TASK *t);
void f_8C095600(void);
void f_8C0D73F8(TASK *t);
void f_8C095668(void);
void f_8C0E9B0C(TASK *t);
void f_8C0EAD2C(TASK *t);
unsigned short f_8C0CD84C(void);
long f_8C06175A(long a, long b);

/* the file's variables, in the order they have in RAM (8C35C138-8C3651B0) */
long g_8C35C138;
char g_8C35C13C[9216];
char g_8C35E53C[27656];
NJS_TEXNAME g_8C365144[1];
unsigned char g_8C365150[36];           /* nothing refers to it */
void *g_8C365174[1];
unsigned char g_8C365178;
unsigned char g_8C365179;
unsigned char g_8C36517A;
unsigned char g_8C36517B;
MEMBER *g_8C36517C[6];
long g_8C365194[6];
long g_8C3651AC;

void f_8C0CC818(void)
{
    g_8C365178 = 0;
}

/* loads the next stage's picture, a step a frame; 1 once it is in */
long f_8C0CC822(void)
{
    unsigned long i;
    void *p;

    switch (g_8C365178) {
    case 0:
        f_8C0BEB96();
        g_8C365178 = 16;
        g_8C35C130 = 0;
    case 16:
        if (f_8C0BEBCA(g_8C12F2B4, 1)) {
            for (i = 0; i < 1; i++) {
                p = g_8C35B158[i];
                g_8C365174[i] = f_8C0EBEEC(p);
            }
            f_8C0BEC9C();
            g_8C365178 = 32;
        }
        break;
    case 32:
        for (i = 0; i < 1; i++) {
            njSetTextureName(&g_8C365144[i], g_8C365174[i], i + 48, 0x40800000);
        }
        g_8C365178 = 33;
    case 33:
        f_8C091F22(&g_8C12F2BC);
        g_8C365178 = 34;
        break;
    case 34:
        if (!f_8C091E82()) {
            break;
        }
        f_8C0BEB96();
        for (i = 0; i < 1; i++) {
            f_8C0BEB70(&g_8C365174[i]);
        }
        f_8C0A9CB8();
        g_8C365178 = 48;
        break;
    case 48:
        if (f_8C0BEBCA(g_8C12F2B8, 1)) {
            for (i = 0; i < 1; i++) {
                f_8C060BF8(g_8C35B158[i], 0, &g_8C12F2BC, g_8C12F15C, g_8C12F164, 0, 384);
            }
            f_8C0BEB96();
            g_8C365178 = 64;
        }
        break;
    case 64:
        return 1;
    }
    return 0;
}

/* frees the next stage's picture */
void f_8C0CCA2A(void)
{
    unsigned long i;

    for (i = 0; i < 1; i++) {
        f_8C0BEB70(&g_8C365174[i]);
    }
    njReleaseTexture(&g_8C12F2BC);
}

void f_8C0CCA80(void)
{
    g_8C36517A = 0;
}

/* loads what a round needs, a step a frame; 1 once all is in */
long f_8C0CCAA0(void)
{
    long u72[64];
    long size[6];
    long i;
    long k;
    long n;
    long tbl[9] = { 5, 6, 7, 8, 9, 10, 11, 12, 13 };

    if (f_8C061514(0, 0) != 0xFFFF) {
        f_8C06154C(tbl[g_8C2179A0], 1, 0);
    }
    switch (g_8C36517A) {
    case 0:
        f_8C060B48();
        f_8C060FF2();
        f_8C0AAD5A();
        f_8C0AFDA8();
        f_8C0C5DA4();
        f_8C0A9CB8();
        f_8C0BBDE4();
        f_8C0857F4();
        f_8C0CC818();
        g_8C3599DC = 0;
        g_8C365179 = 0;
        g_8C12B09C = 0;
        g_8C35C138 = 1;
        for (i = 0; i < 2; i++) {
            for (k = 0; k < 3; k++) {
                n = i * 3 + k;
                g_8C365194[n] = n;
                g_8C36517C[n] = &g_8C27CBA4[i].team[k];
                size[n] = f_8C0CC068(g_8C27CBA4[i].team[k].b1);
            }
        }
        g_8C36517A++;
        break;
    case 1:
        f_8C095750();
        if (f_8C0CC822()) {
            f_8C061084(256, 383, 2.6f, 0.0001f);
            f_8C061084(384, 511, 15.0f, 0.01f);
            f_8C06154C(1, 1, 0);
            f_8C06154C(0, 1, 0);
            g_8C36517A++;
        }
        break;
    case 2:
        if (f_8C0886AC()) {
            g_8C36517A++;
        }
        break;
    case 3:
        f_8C0859A4();
        f_8C0DB690();
        g_8C36517A++;
        break;
    case 4:
        if (f_8C0A611C()) {
            g_8C36517A++;
        }
        break;
    case 5:
        if (f_8C0BC190()) {
            g_8C36517A++;
        }
        break;
    case 6:
        if (f_8C0CF40A()) {
            g_8C36517A++;
        }
        break;
    case 7:
        if (f_8C0BC034()) {
            g_8C36517A++;
        }
        break;
    case 8:
        if (f_8C0CCE08(&g_8C365179)) {
            g_8C36517A++;
        }
        break;
    case 9:
        f_8C06154C(14, 1, 0);
        g_8C36517A++;
    case 10:
        if (f_8C06175A(14, 0)) {
            g_8C36517A++;
        }
        break;
    case 11:
        g_8C35C138 = 0;
        return 1;
    }
    return 0;
}

/* loads the fighters' files and the effects' textures, a step a frame; 1 once all is in */
long f_8C0CCE08(unsigned char *step)
{
    long i;
    long u28[2];
    long x;
    long u16[2];
    long *p;
    unsigned long a;
    unsigned long b;
    long t;

    switch (*step) {
    case 0:
        t = njCalcTexture(1);
        if (f_8C0CD1CC(48)) {
            *step = 3;
        }
        t = njCalcTexture(1);
        break;
    case 3:
        if (f_8C0BDC70(49)) {
            syMallocStat(&a, &b);
            g_8C35C130 = a;
            g_8C36517B = 0;
            (*step)++;
        }
        break;
    case 4:
        if (f_8C0CD0DC(g_8C36517C[0], g_8C365194[0])) {
            g_8C36517B = 0;
            (*step)++;
        }
        break;
    case 5:
        if (f_8C0CD0DC(g_8C36517C[1], g_8C365194[1])) {
            g_8C36517B = 0;
            (*step)++;
        }
        break;
    case 6:
        if (f_8C0CD0DC(g_8C36517C[2], g_8C365194[2])) {
            g_8C36517B = 0;
            (*step)++;
        }
        break;
    case 7:
        if (f_8C0CD0DC(g_8C36517C[3], g_8C365194[3])) {
            g_8C36517B = 0;
            (*step)++;
        }
        break;
    case 8:
        if (f_8C0CD0DC(g_8C36517C[4], g_8C365194[4])) {
            g_8C36517B = 0;
            (*step)++;
        }
        break;
    case 9:
        if (f_8C0CD0DC(g_8C36517C[5], g_8C365194[5])) {
            g_8C36517B = 0;
            (*step)++;
        }
        break;
    case 10:
        syMallocStat(&a, &b);
        p = (long *)f_8C0BCA62(g_8C27CBA4[0].team[0].b1);
        x = *p;
        njSetTextureInfo(g_8C21B1D0, 0, 1280, 8, 128);
        for (i = 0; i < 1024; i++) {
            njSetTextureName(&g_8C2181D0[i], g_8C21B1D0, i + 256, 0x08800000);
        }
        g_8C12AFEC.nbTexture = 1024;
        nuLoadTexture(&g_8C12AFEC);
        *step = 11;
        break;
    case 11:
        if (f_8C091E82()) {
            (*step)++;
        } else {
            break;
        }
    case 12:
        return 1;
    case 13:
        break;
    }
    return 0;
}

/* loads a member's files, a step a frame; 1 once they are in */
unsigned char f_8C0CD0DC(MEMBER *m, char n)
{
    unsigned short ch;

    if (m->b1 == 255) {
        m->b1 = 0;
    }
    ch = m->b1;
    switch (g_8C36517B) {
    case 0:
        if (f_8C0BDC70(ch)) {
            g_8C36517B++;
        }
        break;
    case 1:
        if (g_8C12B0A4 != -1) {
            break;
        }
        if (f_8C0CF324(m, n)) {
            g_8C36517B++;
        }
        break;
    case 2:
        if (f_8C0D06A6(ch, 0)) {
            g_8C36517B++;
        }
        break;
    case 3:
        if (f_8C0D06A6(ch, 1)) {
            g_8C36517B = 0;
            return 1;
        }
        break;
    }
    return 0;
}

/* loads the effects of a character: their textures, then their palette */
long f_8C0CD1CC(unsigned char ch)
{
    long u;

    switch (g_8C12B09C) {
    case 0:
        if (f_8C0BDC70(ch)) {
            f_8C0BE740(ch, &g_8C12F154, g_8C35C13C, g_8C35E53C, 16384);
            g_8C12B09C++;
        }
        break;
    case 1:
        f_8C091F22(&g_8C12F154);
        g_8C12B09C++;
        break;
    case 2:
        if (g_8C12B0A4 != -1) {
            break;
        }
        f_8C0BED72(ch);
        g_8C12B09C++;
        break;
    case 3:
        if (f_8C091D88("EFC.PAL")) {
            g_8C12B09C++;
        }
        break;
    case 4:
        g_8C12B09C = 0;
        return 1;
    default:
        g_8C12B09C = 0;
        break;
    }
    return 0;
}

/* a member change: loads the new member's files and puts it on its slot */
void f_8C0CD2C8(TASK *t)
{
    long i;
    long u36[9];
    FIGHTER *f2;
    long attr;
    unsigned short ch;
    short u24;
    TASK *tk;
    CHANGE *w;
    FIGHTER *f;
    PLAYER *p;
    unsigned short old;
    short u4;
    long ok;

    w = t->work;
    switch (w->step) {
    case 0:
        p = &g_8C27CBA4[w->side];
        tk = p->tasks[w->member];
        f = tk->work;
        f->b1264 |= 8;
        g_8C3651AC = w->side * 3 + w->member;
        g_8C365194[g_8C3651AC] = g_8C3651AC;
        g_8C36517C[g_8C3651AC] = &g_8C27CBA4[w->side].team[w->member];
        old = p->team[w->member].b4;
        ok = 1;
        for (i = 0; i < 3; i++) {
            if (g_8C27CBA4[f_8C0A3614(w->side)].team[i].b4 == old) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            f_8C0CC184(g_8C36517C[g_8C3651AC], g_8C365194[g_8C3651AC]);
        }
        p->team[w->member].b4 = f_8C06796C(w->side);
        p->team[w->member].b1 = p->team[w->member].b4;
        w->step++;
        break;
    case 1:
        if (f_8C0CD0DC(g_8C36517C[g_8C3651AC], g_8C365194[g_8C3651AC])) {
            w->step++;
        }
        break;
    case 2:
        p = &g_8C27CBA4[w->side];
        tk = p->tasks[w->member];
        f = tk->work;
        f->b1264 &= 247;
        if (!(g_8C35BF24 & 0x10100)) {
            p->team[w->member].w8 = 112;
            p->team[w->member].w10 = p->team[w->member].w8;
            p->team[w->member].w12 = 112;
            p->team[w->member].w14 = 112;
            attr = w->side & 3 | w->side << 2 & 12 | w->member << 4 & 48 | 512;
            ch = p->team[w->member].b1;
            tk = p->l92[w->member];
            f2 = tk->work;
            f2->l220 = attr;
            f2->w234 = ch;
            f2->b246 = 5;
            f2->w236 = 5;
            tk = p->tasks[w->member];
            f = tk->work;
            f_8C07961E(attr, ch, f);
            f_8C0840AC(f, g_8C12968C[w->side][w->member], 672);
            f->b8 = 0;
            f->f4 = f_8C08D170(f->l220, f->b8);
            f->f144 = 2.0f;
            f->f148 = 2.0f;
            f->l1164[4] |= 256;
            f->b1188 = f_8C0BD284(f->w234) >> 8;
            f_8C07929A(attr, ch, f, w->side, w->member);
            f->b140 = 60;
            if (!w->side) {
                f->b140 |= 2;
            }
            f_8C0939B0(&f->x156[0], &g_8C12AFEC, f_8C0BCA62(p->team[w->member].b1));
            f->b1264 = 0;
            f->w242 = 87;
            f->w236 = 87;
        }
        w->step++;
        break;
    case 3:
        f_8C079A54(t);
        break;
    }
}

/* the data */
NJS_TEXLIST g_8C12F154 = { g_8C35C13C, 1 };
short g_8C12F15C[][2] = { { 512, 256 }, { 1536, 704 } };
CLIPDEF g_8C12F164[] = {
    { 0, 0, 0, 0, 0, 352, 112 }, { 0, 0, 0, 352, 0, 88, 88 }, { 0, 0, 0, 440, 0, 56, 56 },
    { 0, 0, 0, 0, 112, 176, 80 }, { 0, 0, 0, 176, 112, 144, 72 },
    { 0, 0, 0, 176, 184, 56, 24 }, { 0, 0, 0, 232, 184, 88, 24 },
    { 0, 0, 0, 320, 184, 56, 24 }, { 0, 0, 0, 376, 184, 128, 24 }, { 0, 0, 0, 0, 208, 80, 24 },
    { 0, 0, 0, 80, 208, 136, 24 }, { 0, 0, 0, 216, 208, 120, 24 },
    { 0, 0, 0, 336, 208, 152, 24 }, { 0, 0, 0, 0, 232, 232, 24 },
    { 0, 0, 0, 320, 112, 56, 24 }, { 0, 0, 0, 376, 112, 64, 24 },
    { 0, 0, 0, 440, 112, 72, 24 }, { 0, 0, 0, 320, 136, 64, 24 },
    { 0, 0, 0, 384, 136, 64, 24 }, { 0, 0, 0, 448, 136, 64, 24 },
    { 0, 0, 0, 320, 160, 56, 24 }, { 0, 0, 0, 376, 160, 64, 24 },
    { 0, 0, 0, 440, 160, 40, 24 }, { 0, 0, 1, 0, 0, 1536, 704 }
};
char *g_8C12F2B4[] = { "next_stage.lz" };
char *g_8C12F2B8[] = { "Load_Movie.Mdp" };
NJS_TEXLIST g_8C12F2BC = { g_8C365144, 1 };
