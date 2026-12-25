/* actcmd.c - commands of the fighters' action scripts: what each one does to a fighter, and
 * the tables that send a command to its handler for each character
 * @base 8C0BF2B8
 */
#include "kofxi.h"
#include <mathf.h>
#include <math.h>
#include <stdlib.h>
#include <stdarg.h>
#define njAbs(n) ((float)fabsf((float)(n)))

/* reading a script's arguments: they keep to 4-byte words, so a value is skipped over and then
 * read back from where it ended up */
#define SKIP(p, n) ((p) = ((long)((p) + (n)) & 3) ? (p) + 4 : (p) + (n))
#define BACK(p, n) (((long)((p) - (n)) & 3) ? (p) - 4 : (p) - (n))
#define GET16(p) (SKIP(p, 2), *(short *)BACK(p, 2))
#define GET8(p) (SKIP(p, 1), *BACK(p, 1))
#define GET8W(p) (SKIP(p, 2), *BACK(p, 2))     /* a byte kept in a 2-byte slot */

/* where a fighter is in its motion */
typedef struct {
    long l0;
    long l4;
    long l8;                    /* 8: flags */
    short w12;                  /* 12 */
    char unk14[8];
    unsigned char b22;          /* 22 */
    char unk23[2];
    unsigned char b25;          /* 25 */
    char unk26[2];
} MOTST;

/* a command a fighter keeps to send later */
typedef struct {
    short code;
    char unk2[2];
    long a;
    short b;
    short c;
} CMDQ;

/* a hit box of a fighter */
typedef struct {
    char unk0[5];
    unsigned char b5;           /* 5: flags */
    char unk6[4];
} HB10;

/* FTR begin */
typedef struct FTR {
    short x;                 /* 0 */
    short y;                 /* 2 */
    float z;                 /* 4 */
    unsigned char b8;        /* 8 */
    char unk9[1];
    short w10;               /* 10 */
    char unk12[60];
    long l72;                /* 72 */
    long l76;                /* 76 */
    char unk80[60];
    unsigned char b140;      /* 140 */
    char unk141[15];
    char x156[4];            /* 156 */
    char unk160[60];
    unsigned long l220;      /* 220 */
    char unk224[10];
    unsigned short w234;     /* 234 */
    unsigned short w236;     /* 236 */
    char unk238[4];
    unsigned short w242;     /* 242 */
    char unk244[3];
    unsigned char b247;      /* 247 */
    char unk248[366];
    short w614;              /* 614 */
    MOTST mot;               /* 616 */
    char unk644[8];
    char x652[4];            /* 652 */
    char unk656[2];
    unsigned short w658;     /* 658 */
    char unk660[4];
    char b664;               /* 664 */
    char unk665[123];
    HB10 hb[4];              /* 788 */
    char unk828[340];
    unsigned long l1168;     /* 1168 */
    unsigned long l1172;     /* 1172 */
    unsigned long fl2[3];    /* 1176 */
    char unk1188[76];
    unsigned char b1264;     /* 1264 */
    char unk1265[5];
    short w1270;             /* 1270 */
    short w1272;             /* 1272 */
    char unk1274[30];
    struct FTR * l1304;      /* 1304 */
    char unk1308[128];
    unsigned char b1436;     /* 1436 */
    char unk1437[3];
    long l1440;              /* 1440 */
    long l1444;              /* 1444 */
    unsigned char b1448;     /* 1448 */
    char unk1449[3];
    CMDQ q1452[4];           /* 1452 */
    struct HOLD * hold;      /* 1500 */
    unsigned short w1504;    /* 1504 */
    char unk1506[6];
    unsigned char * script;  /* 1512 */
    short w1516;             /* 1516 */
    short w1518;             /* 1518 */
    char unk1520[8];
    char x1528[4];           /* 1528 */
    char unk1532[14];
    unsigned short w1546;    /* 1546 */
} FTR;
/* FTR end */

/* a task of the game's scheduler: its work area at 16 */
typedef struct TASK {
    char unk0[16];
    void *work;                 /* 16 */
} TASK;

/* who holds a fighter */
struct HOLD {
    char unk0[16];
    void *work;                 /* 16 */
    char unk20[8];
    TASK *task;                 /* 28 */
};

/* the flashes of the screen, one for each player */
typedef struct {
    unsigned char b0;
    char unk1[3];
    float f4;
    unsigned char b8;
    char unk9[3];
    long l12;                   /* 12 */
    long l16;                   /* 16 */
    struct TASK *task;          /* 20 */
    long l24;                   /* 24 */
    struct TASK *t28;           /* 28 */
    struct HOLD *hold;          /* 32 */
} FLASH;

extern TASK *g_8C27CC0C[][126];     /* in the player slots: each member's task */
extern unsigned char g_8C27D388;
extern float g_8C27D38C;
typedef unsigned char (*SCRFN)(unsigned char *p, FTR *o);
extern SCRFN g_8C12CA1C[];
typedef TASK *(*ACTFN)(unsigned char k, TASK *t, unsigned char *p);
extern ACTFN g_8C12CA70[];
extern ACTFN g_8C12CAE8[];
extern ACTFN *g_8C12EC94[];

void f_8C082712(FTR *o, TASK *t);
void f_8C082616(FTR *o, TASK *t);
void f_8C0844FC(FTR *o, MOTST *st, char fl);
void f_8C084A34(char *x);
void f_8C0824B8(FTR *o);
void f_8C08258C(FTR *o);
void f_8C08D898(FTR *o);
void f_8C076808(FTR *o);
void f_8C0B1804(FTR *o);
void f_8C078F80(FTR *o);
void f_8C0825E4(long n, MOTST *st);
short f_8C083904(MOTST *st);
short f_8C08392A(MOTST *st);
void njSetBackColor(unsigned long a, unsigned long b, unsigned long c);
void f_8C086F54(long on);
unsigned short f_8C0A4324(unsigned long id);
void f_8C0A4354(unsigned long id, unsigned short v);
unsigned short f_8C0A42C8(unsigned long id);
void f_8C0A42F0(unsigned long id, unsigned short v);
void f_8C079A54(TASK *t);
TASK *f_8C079918(long func, const char *name, long prio, long size, TASK *parent);
void njPushMatrixEx(void);
void njPopMatrixEx(void);
void njTranslate(float *m, float x, float y, float z);
void njDrawPolygon3DExStart(long trans);
void njDrawPolygon3DExSetData(void *p, long n);
void njDrawPolygon3DExEnd(void);
TASK *f_8C0B16D4(TASK *parent, unsigned long fl, void (*fn)(TASK *t), short a, short b, FTR *o);
void f_8C0C6056(TASK *t);
int rand(void);
extern unsigned char g_8C12CA18[];
unsigned char f_8C0A3614(long pl);
void f_8C07BBE0(long a, long b);
struct FTR *f_8C0A3866(long pl);
void f_8C0B1370(struct FTR *o, struct FTR *h);
void f_8C07BBA4(long pl, long b);
extern short g_8C27CB78[5];
extern unsigned char g_8C27CBCC[][504];
/* the player slots, from the byte this file reads */
typedef struct {
    unsigned char b0;
    char unk1[503];
} PS504;
extern PS504 g_8C27CBAB[4];
TASK *f_8C0C6338(unsigned short code, TASK *t, ...);
long f_8C0A377A(unsigned long id);
struct FTR *f_8C0A3836(unsigned long id);
extern unsigned char g_8C12CA64[];
extern unsigned char g_8C12CA66[];
extern unsigned char g_8C12CA68[];
extern unsigned char g_8C12CA6C[];
extern unsigned char g_8C369E19;
void f_8C0C613C(TASK *t);
struct FTR *f_8C0A3806(unsigned long id);
void f_8C0B1788(TASK *t);
void f_8C0B162C(TASK *t);
void f_8C0C62D6(TASK *n, short x, short y);
extern unsigned char g_8C12CA90[];
extern unsigned char g_8C12CA92[];
extern unsigned char g_8C12CA94[];
extern unsigned char g_8C12CA96[];
extern unsigned char g_8C12CA9A[];
extern unsigned char g_8C12CA9C[];
extern unsigned char g_8C12CA9E[];
extern unsigned char g_8C12CAA0[];
extern unsigned char g_8C12CAA2[];
extern unsigned char g_8C12CAA4[];
extern unsigned char g_8C12CAA6[];
extern unsigned char g_8C12CAA8[];
extern unsigned char g_8C12CAAF[];
extern unsigned char g_8C12CAB6[];
extern unsigned char g_8C12CAB9[];
extern unsigned char g_8C12CAC0[];
extern unsigned char g_8C12CAC3[];
extern unsigned char g_8C12CAC5[];
extern unsigned char g_8C12CACF[];
extern unsigned char g_8C12CAD1[];
extern unsigned char g_8C12CAD4[];
extern unsigned char g_8C12CAD9[];
extern unsigned char g_8C12CAE1[];
extern unsigned char g_8C12CC68[];
extern unsigned char g_8C12CC6A[];
extern unsigned char g_8C12CC6C[];
extern unsigned char g_8C12CC74[];
extern unsigned char g_8C12CC76[];
extern unsigned char g_8C12CC78[];
extern unsigned char g_8C12CC7A[];
extern unsigned char g_8C12CC7C[];
extern unsigned char g_8C12CC81[];
extern unsigned char g_8C12CC85[];
extern unsigned char g_8C12CC91[];
void f_8C0CF610(void *a, long b, long c);
extern unsigned char g_8C12A91D;
extern char g_8C27CAD6;
extern short g_8C21797C;
extern short g_8C21797E;
/* the members of the player slots */
typedef struct {
    char unk0[24];
    char b24;                   /* 24 */
    char unk25[7];
} MEMB;
typedef struct {
    MEMB m[3];
    char unk96[408];
} PSLOT;
extern PSLOT g_8C27CCA0[4];
long f_8C0A37B8(unsigned long id);
void f_8C086FE0(long n);
void f_8C0A2060(long n, struct FTR *o);
typedef struct {
    short x0;
    short y0;
} CAMERA;
extern CAMERA g_8C27CAA8;
extern char g_8C12AFEC[];
extern unsigned char g_8C12CC6E[];
extern unsigned char g_8C12CC72[];
void *f_8C0BCA62(unsigned short ch);
void f_8C0939B0(void *a, void *b, void *c);
float f_8C08D170(unsigned long fl, unsigned char row);
extern short g_8C27CAB8;
extern short g_8C27CABA;
extern short g_8C27CAC8;

/* the work of a task that changes a player's input flags */
typedef struct {
    unsigned long id;           /* 0: the player */
    char b4;                    /* 4: what to do */
} PADW;

/* the file's variables, in the order they have in RAM (8C35BD60-8C35BE7C) */
unsigned char g_8C35BD60;
FTR *g_8C35BD64[32];
char g_8C35BDE4[4];
unsigned char g_8C35BDE8;
FLASH g_8C35BDEC[4];

long f_8C0BF2B8(FTR *o, short *x, short *y)
{
    if (!o) {
        return 0;
    }
    if (o->b140 & 2) {
        *x = o->x + *x;
    } else {
        *x = o->x - *x;
    }
    if (o->b140 & 1) {
        *y = o->y + *y;
    } else {
        *y = o->y - *y;
    }
    return 1;
}

void f_8C0BF336(unsigned char mode)
{
    short u20;
    long i;
    long j;
    TASK *t;
    FTR *f;
    long u0;

    switch (mode) {
    case 1:
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                t = g_8C27CC0C[i][j];
                if (t) {
                    f = t->work;
                    f->fl2[0] &= ~256;
                }
            }
        }
        break;
    default:
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                t = g_8C27CC0C[i][j];
                if (t) {
                    f = t->work;
                    f->fl2[0] |= 256;
                }
            }
        }
        break;
    }
}

long f_8C0BF42C(unsigned char *p, FTR *o, TASK *t)
{
    f_8C082712(o, t);
    f_8C082616(o, t);
    f_8C0844FC(o, &o->mot, o->b140);
    f_8C084A34(&o->x1528[0]);
    f_8C0824B8(o);
    f_8C08258C(o);
    return 128;
}

long f_8C0BF4AC(unsigned char *p, FTR *o)
{
    f_8C08D898(o);
    f_8C076808(o);
    f_8C0B1804(o);
    f_8C078F80(o);
    return 128;
}

long f_8C0BF4F8(unsigned char *p, FTR *o)
{
    if (o->mot.l8 & 0x49200) {
        return 128;
    }
    return 129;
}

long f_8C0BF52C(unsigned char *p, FTR *o)
{
    MOTST *m;

    m = &o->mot;
    f_8C0825E4(*p, m);
    return 2;
}

long f_8C0BF564(unsigned char *p, FTR *o)
{
    MOTST *m;
    long u0[2];

    if (o->mot.l8 & 0x49200) {
        return 128;
    }
    m = &o->mot;
    if (f_8C083904(m)) {
        return 1;
    }
    return 128;
}

long f_8C0BF5C4(unsigned char *p, FTR *o)
{
    TASK *t;
    FTR *f;

    t = o->hold->task;
    f = t->work;
    if (f->fl2[0] & 32) {
        return 1;
    }
    return 128;
}

long f_8C0BF600(unsigned char *p, FTR *o)
{
    TASK *t;
    FTR *f;

    t = o->hold->task;
    f = t->work;
    if (f_8C08392A(&f->mot)) {
        return 1;
    }
    return 128;
}

long f_8C0BF650(unsigned char *p, FTR *o)
{
    long i;
    char ok;
    unsigned char c;

    ok = 1;
    c = *p;
    switch (c) {
    case 1:
        g_8C35BDE4[(o->l220 & 12) >> 2]--;
        break;
    default:
        g_8C35BDE4[(o->l220 & 12) >> 2] = 0;
        break;
    }
    if (g_8C35BDEC[(o->l220 & 12) >> 2].b8 != 0) {
        njSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
        g_8C35BDEC[(o->l220 & 12) >> 2].b8 = 0;
    }
    for (i = 0; i < 4; i++) {
        if (g_8C35BDE4[i] > 0) {
            ok = 0;
            break;
        }
    }
    if (ok) {
        njSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
        f_8C086F54(1);
        f_8C0BF336(1);
        for (i = 0; i < 4; i++) {
            g_8C35BDE4[i] = 0;
            g_8C35BDEC[i].b0 = 0;
            g_8C35BDEC[i].f4 = 0.0f;
            g_8C35BDEC[i].b8 = 0;
        }
    }
    g_8C27D388 = 0;
    for (i = 0; i < 4; i++) {
        if ((g_8C27D388 |= g_8C35BDEC[i].b0) == 0) {
            g_8C27D38C = 0.0f;
        }
    }
    return 2;
}

void f_8C0BF808(unsigned char mode)
{
    switch (mode) {
    case 2:
        njSetBackColor(0xFFFF0000, 0xFFFF0000, 0xFFFF0000);
        break;
    case 1:
        njSetBackColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
        break;
    default:
        njSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
        break;
    }
    f_8C086F54(0);
}

long f_8C0BF874(unsigned char *p, FTR *o)
{
    unsigned char v;

    v = *p;
    g_8C35BDEC[(o->l220 & 12) >> 2].b8 = v;
    switch (v) {
    case 2:
        njSetBackColor(0xFFFF0000, 0xFFFF0000, 0xFFFF0000);
        break;
    case 1:
        njSetBackColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
        o->w614 = 4;
        break;
    default:
        g_8C35BDEC[(o->l220 & 12) >> 2].b8 = 0;
        njSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
        break;
    }
    f_8C086F54(0);
    f_8C0BF336(0);
    g_8C35BDE4[(o->l220 & 12) >> 2]++;
    return 2;
}

void f_8C0BF94E(TASK *t)
{
    short v;
    PADW *w;

    w = t->work;
    switch (w->b4) {
    case 0:
        v = f_8C0A4324(w->id);
        v |= 8;
        f_8C0A4354(w->id, v);
        v = f_8C0A42C8(w->id);
        v |= 4;
        f_8C0A42F0(w->id, v);
        w->b4 = 4;
        break;
    case 1:
        v = f_8C0A4324(w->id);
        v |= 16;
        f_8C0A4354(w->id, v);
        v = f_8C0A42C8(w->id);
        v &= 0xFFFB;
        f_8C0A42F0(w->id, v);
        w->b4 = 4;
        break;
    case 2:
        v = f_8C0A4324(w->id);
        v |= 128;
        f_8C0A4354(w->id, v);
        v = f_8C0A42C8(w->id);
        v |= 128;
        f_8C0A42F0(w->id, v);
        w->b4 = 5;
        break;
    case 3:
        v = f_8C0A4324(w->id);
        v |= 256;
        f_8C0A4354(w->id, v);
        v = f_8C0A42C8(w->id);
        v |= 256;
        f_8C0A42F0(w->id, v);
        w->b4 = 5;
        break;
    case 4:
        v = f_8C0A4324(w->id);
        v &= 0xFFE7;
        f_8C0A4354(w->id, v);
        f_8C079A54(t);
        break;
    case 5:
        v = f_8C0A4324(w->id);
        v &= 0xFE7F;
        f_8C0A4354(w->id, v);
        f_8C079A54(t);
        break;
    default:
        f_8C079A54(t);
        break;
    }
}

void f_8C0BFB58(unsigned long id, char mode)
{
    short v;

    switch (mode) {
    case 0:
        v = f_8C0A4324(id);
        v |= 8;
        f_8C0A4354(id, v);
        v = f_8C0A42C8(id);
        v |= 4;
        f_8C0A42F0(id, v);
        break;
    case 1:
        v = f_8C0A4324(id);
        v |= 16;
        f_8C0A4354(id, v);
        v = f_8C0A42C8(id);
        v &= 0xFFFB;
        f_8C0A42F0(id, v);
        break;
    case 2:
        v = f_8C0A4324(id);
        v |= 128;
        f_8C0A4354(id, v);
        v = f_8C0A42C8(id);
        v |= 128;
        f_8C0A42F0(id, v);
        break;
    case 3:
        v = f_8C0A4324(id);
        v |= 256;
        f_8C0A4354(id, v);
        v = f_8C0A42C8(id);
        v |= 256;
        f_8C0A42F0(id, v);
        break;
    default:
        break;
    }
}

long f_8C0BFCA8(unsigned char *p, FTR *o)
{
    long u8;
    char pl;
    char tm;
    long u0;

    pl = (o->l220 & 12) >> 2;
    tm = (o->l220 & 48) >> 4;
    f_8C0BFB58(o->l220, *p);
    return 2;
}

long f_8C0BFCEC(unsigned char *p, FTR *o)
{
    long u8;
    char pl;
    char tm;
    long u0;

    pl = (o->l220 & 12) >> 2;
    tm = (o->l220 & 48) >> 4;
    f_8C0BFB58(o->l220, *p);
    return 2;
}

long f_8C0BFD30(unsigned char *p, FTR *o)
{
    o->w614 = *p;
    return 2;
}

long f_8C0BFD52(unsigned char *p, FTR *o)
{
    unsigned char c;

    c = *p;
    switch (c) {
    case 0:
        break;
    case 1:
        if (o->mot.l8 & 0x49200) {
            return 128;
        }
        if (g_8C35BDE4[(o->l220 & 12) >> 2] == 0) {
            return 2;
        }
        break;
    case 2:
        if (o->mot.l8 & 0x49200) {
            return 128;
        }
        break;
    default:
        break;
    }
    if (o->w614) {
        o->w614--;
        if (o->w614 <= 0) {
            return 2;
        }
    } else {
        o->w614 = 180;
    }
    return 128;
}

long f_8C0BFE20(unsigned char *p, FTR *o)
{
    long u0[3];

    o->w614--;
    if (o->w614 < 0) {
        return 1;
    }
    return 128;
}

long f_8C0BFE54(unsigned char *p, FTR *o)
{
    unsigned char c;
    TASK *t;
    TASK *n;
    FTR *w;
    FTR *h;

    t = o->hold->task;
    h = t->work;
    if (o->hold != g_8C35BDEC[(h->l220 & 12) >> 2].hold) {
        o->w1504 |= 0x8000;
        return 1;
    } else if (o->b247 != h->w658 - 1) {
        g_8C35BDEC[(h->l220 & 12) >> 2].hold = 0;
        return 1;
    } else if (o->mot.l8 & 0x49200) {
        return 128;
    }
    o->w614--;
    if (o->w614 == 0) {
        n = f_8C0B16D4(0, 0, f_8C0C6056, 0, 0, 0);
        if (n) {
            w = n->work;
            c = o->mot.w12;
            f_8C0825E4(c, &w->mot);
            w->l220 = h->l220 & 63;
            w->l220 |= 0x10000;
            w->script = g_8C12CA18;
            w->b664 = o->b664;
            w->x = h->x + (unsigned char)(rand() * 0.00244140625f) - 40;
            w->y = h->y - (unsigned char)(rand() * 0.0018310546875f) - 40;
            w->w242 = 0xFFFF;
            w->w1504 = 0;
            o->w614 = (short)(rand() * 0.00048828125f) + 1;
        }
    }
    return 128;
}

long f_8C0C004E(unsigned char *p, FTR *o)
{
    float *f;
    unsigned char v;
    unsigned char c;
    TASK *t;
    FTR *h;

    c = p[1];
    switch (c) {
    case 1:
        t = o->hold->task;
        h = t->work;
        if (h->fl2[0] & 32) {
            return 3;
        }
        break;
    default:
        break;
    }
    if (o->w614) {
        if (o->mot.l8 & 0x49200) {
            return 128;
        }
        o->w614--;
        if ((unsigned short)o->w614 <= 0) {
            return 3;
        }
    }
    v = *p;
    f = &g_8C35BDEC[(o->l220 & 12) >> 2].f4;
    if (v) {
        *f += v / 100.0f;
        if (!(*f < 1.0f)) {
            *f = 1.0f;
            if (g_8C27D38C < *f) {
                g_8C27D38C = *f;
            }
            return 3;
        }
    }
    if (g_8C27D38C < *f) {
        g_8C27D38C = *f;
    }
    return 128;
}

long f_8C0C018C(unsigned char *p, FTR *o)
{
    long i;
    unsigned short w;
    long u12;
    TASK *t;
    FTR *h;
    FTR *x;

    t = o->hold->task;
    h = t->work;
    w = p[1] << 8;
    w |= p[0];
    if (w & 4096) {
        f_8C07BBE0(f_8C0A3614((h->l220 & 12) >> 2), 6);
    }
    for (i = 0; i < 16; i++) {
        if (w & (1 << i)) {
            switch (i) {
            case 0:
                if (f_8C083904(&o->mot)) {
                    return 3;
                }
                break;
            case 1:
                if (f_8C083904(&o->mot)) {
                    g_8C35BDEC[(h->l220 & 12) >> 2].l24 = 0;
                    return 3;
                }
                break;
            case 2:
                if (h->mot.l8 & 16) {
                    return 3;
                }
                break;
            case 3:
                if (!(o->mot.l8 & 16) && (h->mot.l8 & 32)) {
                    return 3;
                }
                break;
            case 4:
                if (h->fl2[0] & 32) {
                    return 3;
                }
                break;
            case 5:
                x = f_8C0A3866((h->l220 & 12) >> 2);
                if (x->l1172 & 1) {
                    return 3;
                }
                break;
            case 6:
                if (h->mot.b25 & 128) {
                    return 3;
                }
                break;
            case 7:
                if (!g_8C27CB78[0]) {
                    return 3;
                }
                if (h->b1264 & 128) {
                    return 3;
                }
                break;
            case 8:
                if (!(o->mot.l8 & 0x49200)) {
                    o->w614--;
                    if ((unsigned short)o->w614 <= 0) {
                        o->mot.l8 &= ~0x4000;
                        return 3;
                    }
                }
                break;
            case 9:
                f_8C0B1370(o, h);
                break;
            case 10:
                x = o->l1304;
                f_8C0B1370(o, x);
                if (x->w236 == 87) {
                    o->mot.l8 |= 4;
                } else {
                    o->mot.l8 &= ~4;
                }
                if ((x->b1264 & 128) && (w & 128)) {
                    return 3;
                }
                break;
            case 11:
                o->x = g_8C27CAA8.x0 + o->w1516;
                o->y = g_8C27CAA8.y0 + o->w1518;
                break;
            case 12:
                x = o->l1304;
                if (g_8C27CBCC[(x->l220 & 12) >> 2][0] == (x->l220 & 48) >> 4) {
                    f_8C07BBA4((x->l220 & 12) >> 2, 6);
                }
                break;
            }
        }
    }
    return 128;
}

long f_8C0C04E4(unsigned char *p, FTR *o)
{
    TASK *t;
    FTR *f;
    short d;
    long i;
    long j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            t = g_8C27CC0C[i][j];
            if (t) {
                f = t->work;
                f->x -= g_8C27CAC8;
                f->w10 = f->x;
            }
        }
    }
    if (njAbs(o->w1516) >= 8.0f) {
        d = o->w1516 / njAbs(o->w1516) * 8.0f;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                t = g_8C27CC0C[i][j];
                if (t) {
                    f = t->work;
                    f->x -= d;
                    f->w10 = f->x;
                }
            }
        }
        g_8C27CAB8 = -400;
        g_8C27CABA = 400;
        o->w1516 -= d;
    } else {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                t = g_8C27CC0C[i][j];
                if (t) {
                    f = t->work;
                    f->x -= o->w1516;
                    f->w10 = f->x;
                }
            }
        }
        g_8C27CAC8 = 0;
        g_8C27CAB8 = -400;
        g_8C27CABA = 400;
        o->w1516 = 0;
        return 1;
    }
    return 128;
}

long f_8C0C06D6(unsigned char *p, FTR *o)
{
    TASK *t;
    FTR *h;
    TASK *n;
    FTR *w;

    t = o->hold->task;
    h = t->work;
    o->mot.l8 &= ~1024;
    if ((h->fl2[0] & 32) || (unsigned short)o->w614-- == 0) {
        return 1;
    }
    if (o->y < g_8C27CAA8.y0 - 256) {
        n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
        if (n) {
            w = n->work;
            w->w234 = 49;
            f_8C0939B0(w->x156, g_8C12AFEC, f_8C0BCA62(49));
            f_8C0825E4(o->mot.w12, &w->mot);
            w->l220 = h->l220 & 63;
            w->l220 |= 0x10000;
            w->script = g_8C12CC6E;
            w->b140 = h->b140;
            if (w->b140 & 2) {
                w->x = o->x - 336;
            } else {
                w->x = o->x + 336;
            }
            w->y = o->y + 1024;
            w->l72 = o->l72;
            w->l76 = o->l76;
            w->w242 = 0xFFFF;
            w->w1504 = 0;
            w->b8 = 10;
            w->z = f_8C08D170(w->l220, w->b8);
            w->mot.l8 |= 1024;
            w->w614 = o->w614 + 1;
        }
        return 1;
    }
    return 128;
}

long f_8C0C08DA(unsigned char *p, FTR *o)
{
    TASK *t;
    FTR *h;
    TASK *n;
    FTR *w;

    t = o->hold->task;
    h = t->work;
    o->mot.l8 &= ~1024;
    if (!(h->l1168 & 8192) || (unsigned short)o->w614-- == 0) {
        f_8C086F54(1);
        return 1;
    }
    if (o->y > g_8C27CAA8.y0 + 736) {
        n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
        if (n) {
            w = n->work;
            w->w234 = 49;
            f_8C0939B0(w->x156, g_8C12AFEC, f_8C0BCA62(49));
            f_8C0825E4(o->mot.w12, &w->mot);
            w->l220 = h->l220 & 63;
            w->l220 |= 0x10000;
            w->script = g_8C12CC72;
            w->b140 = h->b140;
            w->x = o->x;
            w->y = o->y - 1024;
            w->l72 = o->l72;
            w->l76 = o->l76;
            w->w242 = 0xFFFF;
            w->w1504 = 0;
            w->b8 = 10;
            w->z = f_8C08D170(w->l220, w->b8);
            w->mot.l8 |= 1024;
            w->w614 = o->w614 + 1;
        }
        return 1;
    }
    return 128;
}

long f_8C0C0ACC(char a, long b, long c)
{
    return 0;
}

TASK *f_8C0C0AE6(char mode, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *o2;
    FTR *w;
    short x0;
    short y0;
    unsigned char b15;
    unsigned char b14;
    unsigned char b13;
    long i;
    char pl;
    long x;

    f = 0;
    o2 = 0;
    if (t) {
        f = t->work;
        o2 = f_8C0A3836(f->l220);
        pl = (f->l220 & 12) >> 2;
        f->l1440 = -1;
        if (f->b1436 & 1) {
            for (i = 0; i < f->b1448; i++) {
                f_8C0C6338(f->q1452[i].code, (void *)f->q1452[i].a, f->q1452[i].b, f->q1452[i].c);
            }
        }
        f_8C0C6338(261, (void *)f_8C0A377A(f->l220), 0);
    }
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n) {
        w = n->work;
        x0 = GET16(p);
        y0 = GET16(p);
        b15 = GET8(p);
        b13 = GET8(p);
        b14 = GET8(p);
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        switch (g_8C27CBAB[(f->l220 & 12) >> 2].b0 % 4) {
        case 1:
            break;
        case 2:
            w->b140 ^= 2;
            w->b140 ^= 1;
            break;
        case 3:
            w->b140 ^= 1;
            break;
        case 0:
            w->b140 ^= 2;
            break;
        default:
            break;
        }
        switch (b14) {
        case 1:
        case 2:
        case 3:
            if ((b15 & 3) == 3) {
                f_8C0825E4(2, &w->mot);
            } else {
                f_8C0825E4((b15 & 3), &w->mot);
            }
            x = 269;
            g_8C35BDEC[(f->l220 & 12) >> 2].l16 = 274;
            f_8C0C6338(262, t, (unsigned short)x >> 16, (unsigned short)x);
            break;
        case 4:
            f_8C0825E4(8, &w->mot);
            x = 270;
            g_8C35BDEC[(f->l220 & 12) >> 2].l16 = 271;
            f_8C0C6338(262, t, (unsigned short)x >> 16, (unsigned short)x);
            break;
        default:
            switch (b13) {
            case 1:
            if ((b15 & 3) == 3) {
                f_8C0825E4(6, &w->mot);
            } else {
                f_8C0825E4((b15 & 3) + 4, &w->mot);
            }
            f_8C0C6338(259, t, x0, y0, b15);
            switch (b15 % 4) {
            case 0:
                x = 266;
                break;
            case 1:
                x = 267;
                break;
            case 2:
                x = 267;
                break;
            case 3:
                x = 267;
                break;
            }
            g_8C35BDEC[(f->l220 & 12) >> 2].l16 = 271;
            f_8C0C6338(262, t, (unsigned short)x >> 16, (unsigned short)x);
            break;
            case 3:
            if ((b15 & 3) == 3) {
                f_8C0825E4(2, &w->mot);
            } else {
                f_8C0825E4((b15 & 3), &w->mot);
            }
            switch (b15 % 4) {
            case 0:
                x = 300;
                break;
            case 1:
                x = 301;
                break;
            case 2:
                x = 301;
                break;
            case 3:
                x = 301;
                break;
            }
            g_8C35BDEC[(f->l220 & 12) >> 2].l16 = 271;
            f_8C0C6338(262, t, (unsigned short)x >> 16, (unsigned short)x);
            break;
            case 0:
            case 2:
            case 4:
            if ((b15 & 3) == 3) {
                f_8C0825E4(2, &w->mot);
            } else {
                f_8C0825E4((b15 & 3), &w->mot);
            }
            switch (b15) {
            case 0:
                x = 257;
                break;
            case 1:
                x = 259;
                break;
            case 2:
                x = 259;
                break;
            case 3:
                x = 265;
                break;
            case 4:
                x = 261;
                break;
            case 5:
                x = 263;
                break;
            case 6:
                x = 263;
                break;
            case 7:
                x = 265;
                break;
            default:
                x = 257;
                break;
            }
            g_8C35BDEC[(f->l220 & 12) >> 2].l16 = 271;
            f_8C0C6338(262, t, (unsigned short)x >> 16, (unsigned short)x);
            break;
            }
            break;
        }
        w->x = x0;
        w->y = y0;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x40000;
        w->script = g_8C12CA64;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    return n;
}

TASK *f_8C0C1214(char mode, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    FTR *h;
    short x0;
    short y0;
    unsigned char b3;
    unsigned char b2;

    f = t->work;
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n) {
        w = n->work;
        x0 = GET16(p);
        y0 = GET16(p);
        b3 = GET8(p);
        b2 = GET8(p);
        switch (b2) {
        case 1:
            f_8C0825E4(72, &w->mot);
            f_8C0A2060(309, 0);
            if (g_8C35BDEC[(f->l220 & 12) >> 2].task) {
                h = g_8C35BDEC[(f->l220 & 12) >> 2].task->work;
                if (h->w1546 & 256) {
                    if ((h->w1546 & 255) == 1) {
                        h->w1504 |= 0x8000;
                    }
                }
                g_8C35BDEC[(f->l220 & 12) >> 2].task = 0;
            }
            break;
        default:
            if ((b3 & 3) == 3) {
                f_8C0825E4(17, &w->mot);
            } else {
                f_8C0825E4((b3 & 3) + 15, &w->mot);
            }
            if (f->w234 == 28) {
                f_8C0A2060(769, f);
            } else {
                switch (b3) {
                case 0:
                    f_8C0A2060(286, 0);
                    break;
                case 1:
                    f_8C0A2060(286, 0);
                    break;
                case 2:
                    f_8C0A2060(287, 0);
                    break;
                case 3:
                    f_8C0A2060(287, 0);
                    break;
                case 4:
                    f_8C0A2060(286, 0);
                    break;
                case 5:
                    f_8C0A2060(286, 0);
                    break;
                case 6:
                    f_8C0A2060(287, 0);
                    break;
                case 7:
                    f_8C0A2060(287, 0);
                    break;
                }
            }
        }
        w->x = x0;
        w->y = y0;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x40000;
        w->script = g_8C12CA66;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    g_8C35BDEC[(f->l220 & 12) >> 2].task = n;
    return n;
}

TASK *f_8C0C1578(char mode, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    FTR *h;
    unsigned char c;

    f = t->work;
    c = GET8(p);
    if (c > 4) {
        return 0;
    }
    if (c == 3) {
        return 0;
    }
    n = f_8C0B16D4(t, 0, f_8C0C613C, 0, 0, 0);
    if (n) {
        if (g_8C35BDEC[(f->l220 & 12) >> 2].hold) {
            h = g_8C35BDEC[(f->l220 & 12) >> 2].hold->work;
            if (h->w1546 & 256) {
                if ((h->w1546 & 255) == 2) {
                    h->w1504 |= 0x8000;
                }
            }
            g_8C35BDEC[(f->l220 & 12) >> 2].hold = 0;
        }
        w = n->work;
        w->w614 = (short)(rand() * 0.0001220703125f) + 1;
        w->b247 = c;
        switch (c) {
        case 1:
            w->mot.w12 = 41;
            break;
        case 2:
            w->b664 += 3;
            w->mot.w12 = 41;
            break;
        case 3:
        case 4:
        default:
            w->mot.w12 = 44;
            break;
        }
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = g_8C12CA68;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    g_8C35BDEC[(f->l220 & 12) >> 2].hold = (struct HOLD *)n;
    return n;
}

TASK *f_8C0C17C8(char mode, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    unsigned char b3;

    if (g_8C369E19 & 1) {
        f = t->work;
        x0 = GET16(p);
        y0 = GET16(p);
        b3 = GET8(p);
        n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
        if (n) {
            w = n->work;
            switch (b3 & 3) {
            case 0:
            case 1:
            case 2:
                v = (b3 & 3) + 26;
                break;
            default:
                v = 26;
                break;
            }
            f_8C0825E4(v, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x40000;
        w->script = g_8C12CA6C;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
            w->x = x0;
            w->y = y0;
            w->w242 = 0xFFFF;
            w->w1504 = 0;
        }
        return n;
    }
    return 0;
}

long f_8C0C1980(char mode, TASK *t, unsigned char *p)
{
    FTR *f;
    short hi;
    short lo;
    long v;

    f = t->work;
    hi = GET16(p);
    lo = GET16(p);
    v = (hi << 16) + lo;
    f->l1440 = v;
    return 0;
}

void f_8C0C1A12(TASK *t)
{
    FTR *o;
    FTR *f;

    f = t->work;
    o = f_8C0A3806(f->l220);
    if (o->mot.l8 & 16) {
        o->b1436 &= ~24;
        f_8C0B1788(t);
    }
}

TASK *f_8C0C1A60(char mode, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;

    f = t->work;
    if (!(f->b1436 & 16)) {
        n = f_8C0B16D4(t, 0, f_8C0C1A12, 0, 0, 0);
        if (n) {
            w = n->work;
            w->l220 = f->l220 & 63;
            w->l220 |= 0x10000;
            f->b1436 |= 24;
        }
        return n;
    }
    return 0;
}

void f_8C0C1AFA(TASK *t)
{
    FTR *o;
    FTR *f;

    f = t->work;
    o = f_8C0A3836(f->l220);
    if (o->b1264 & 128) {
        f_8C0A2060(g_8C35BDEC[(f->l220 & 12) >> 2].l16, o);
        switch ((unsigned char)g_8C35BDEC[(f->l220 & 12) >> 2].l16) {
        case 15:
            f_8C0A2060(272, o);
            break;
        case 18:
            f_8C0A2060(275, o);
            break;
        }
    } else if (f->l1440 == -1) {
        f_8C0A2060(g_8C35BDEC[(f->l220 & 12) >> 2].l12, o);
    } else {
        f_8C0A2060(f->l1440, f_8C0A3806(f->l220));
    }
    f_8C0B1788(t);
}

TASK *f_8C0C1C04(char mode, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;
    short hi;
    short lo;
    long v;

    f = t->work;
    hi = GET16(p);
    lo = GET16(p);
    v = (hi << 16) + lo;
    n = f_8C0B16D4(t, 0, f_8C0C1AFA, 0, 0, 0);
    if (n) {
        w = n->work;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        g_8C35BDEC[(w->l220 & 12) >> 2].l12 = v;
        w->l1440 = f->l1440;
    }
    return n;
}

long f_8C0C1D14(char mode, TASK *t, unsigned char *p)
{
    FTR *f;
    short hi;
    short lo;
    long v;

    f = t->work;
    hi = GET16(p);
    lo = GET16(p);
    v = (hi << 16) + lo;
    f_8C0A2060(v, f);
    return 0;
}

TASK *f_8C0C1DB0(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *o2;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;
    short sel;
    long x;

    f = t->work;
    o2 = f_8C0A3836(f->l220);
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!f_8C0BF2B8(f, &x0, &y0)) {
        return 0;
    }
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n) {
        w = n->work;
        sel = (f->mot.b22 & 112) >> 4;
        switch (sel) {
        case 0:
            f_8C0825E4(k % 3, &w->mot);
            if (k == 3) {
                f_8C0825E4(2, &w->mot);
            } else {
                f_8C0825E4(k % 3, &w->mot);
            }
            break;
        case 1:
            f_8C0825E4(k % 3, &w->mot);
            if (k == 3) {
                f_8C0825E4(6, &w->mot);
            } else {
                f_8C0825E4(k % 3 + 4, &w->mot);
            }
            break;
        case 2:
            f_8C0825E4(k % 3, &w->mot);
            if (k == 3) {
                f_8C0825E4(2, &w->mot);
            } else {
                f_8C0825E4(k % 3, &w->mot);
            }
            break;
        case 3:
            f_8C0825E4(k % 3, &w->mot);
            if (k == 3) {
                f_8C0825E4(2, &w->mot);
            } else {
                f_8C0825E4(k % 3, &w->mot);
            }
            break;
        }
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = g_8C12CA90;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        if (!(f->b1436 & 4)) {
            f->l1440 = -1;
            switch (k) {
            case 3:
            case 9:
                switch (sel) {
                case 0:
                case 2:
                case 3:
                    x = 257;
                    g_8C35BDEC[(f->l220 & 12) >> 2].l16 = 271;
                    f_8C0C6338(262, t, (unsigned short)x >> 16, (unsigned short)x);
                    break;
                case 1:
                    x = 266;
                    g_8C35BDEC[(f->l220 & 12) >> 2].l16 = 271;
                    f_8C0C6338(262, t, (unsigned short)x >> 16, (unsigned short)x);
                    break;
                }
                break;
            case 4:
            case 10:
                switch (sel) {
                case 0:
                case 2:
                case 3:
                    x = 259;
                    g_8C35BDEC[(f->l220 & 12) >> 2].l16 = 271;
                    f_8C0C6338(262, t, (unsigned short)x >> 16, (unsigned short)x);
                    break;
                case 1:
                    x = 267;
                    g_8C35BDEC[(f->l220 & 12) >> 2].l16 = 271;
                    f_8C0C6338(262, t, (unsigned short)x >> 16, (unsigned short)x);
                    break;
                }
                break;
            case 5:
            case 11:
                switch (sel) {
                case 0:
                case 2:
                case 3:
                    x = 265;
                    g_8C35BDEC[(f->l220 & 12) >> 2].l16 = 271;
                    f_8C0C6338(262, t, (unsigned short)x >> 16, (unsigned short)x);
                    break;
                case 1:
                    x = 267;
                    g_8C35BDEC[(f->l220 & 12) >> 2].l16 = 271;
                    f_8C0C6338(262, t, (unsigned short)x >> 16, (unsigned short)x);
                    break;
                }
                break;
            default:
                break;
            }
        }
        if (k > 5) {
            f_8C0C6338(50, t, 0, 0);
        }
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

TASK *f_8C0C2354(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!f_8C0BF2B8(f, &x0, &y0)) {
        return 0;
    }
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n) {
        w = n->work;
        f_8C0825E4(10, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = g_8C12CA92;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

long f_8C0C24CC(unsigned char k, TASK *t, unsigned char *p)
{
    long i;
    FTR *f;

    if (t) {
        f = t->work;
        for (i = 0; i < 4; i++) {
            f->hb[i].b5 |= 8;
        }
    }
    return 0;
}

long f_8C0C2524(unsigned char k, TASK *t, unsigned char *p)
{
    long i;
    FTR *f;

    if (t) {
        f = t->work;
        for (i = 0; i < 4; i++) {
            f->hb[i].b5 |= 16;
        }
        g_8C35BDEC[f_8C0A3614((f->l220 & 12) >> 2)].task = 0;
    }
    return 0;
}

TASK *f_8C0C25B4(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!f_8C0BF2B8(f, &x0, &y0)) {
        return 0;
    }
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n) {
        w = n->work;
        f_8C0825E4(k + 0xFFFE, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = g_8C12CA94;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        if (!(f->b1436 & 4)) {
            f_8C0A2060((k + 11) | 256, 0);
        }
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

TASK *f_8C0C2758(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!f_8C0BF2B8(f, &x0, &y0)) {
        return 0;
    }
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n) {
        w = n->work;
        f_8C0825E4((k - 16) % 3 + 15, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = g_8C12CA96;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        if (!(f->b1436 & 4)) {
            switch (k) {
            case 19:
                f_8C0A2060(286, 0);
                break;
            case 20:
                f_8C0A2060(287, 0);
                break;
            case 21:
                f_8C0A2060(287, 0);
                break;
            default:
                break;
            }
        }
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

long f_8C0C2954(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;

    f = t->work;
    f_8C086FE0(k - 22);
    if (!(f->b1436 & 4)) {
    }
    return 0;
}

TASK *f_8C0C299C(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!f_8C0BF2B8(f, &x0, &y0)) {
        return 0;
    }
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n) {
        w = n->work;
        v = k + 250;
        f_8C0825E4(v, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = g_8C12CA9A;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

TASK *f_8C0C2B24(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    TASK *n2;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    n2 = 0;
    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!f_8C0BF2B8(f, &x0, &y0)) {
        return 0;
    }
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n) {
        w = n->work;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = g_8C12CA9C;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        switch (k) {
        case 28:
            if (!(f->b1436 & 4)) {
                f_8C0A2060(1288, f);
            }
        case 27:
            v = 22;
            break;
        case 30:
            if (!(f->b1436 & 4)) {
                f_8C0A2060(1288, f);
            }
        case 29:
            v = 23;
            break;
        }
    }
    f_8C0825E4(v, &w->mot);
    w->x = x0;
    w->y = y0;
    w->b8 = 10;
    w->z = f_8C08D170(w->l220, w->b8);
    w->w242 = 0xFFFF;
    w->w1504 = 0;
    if (k >= 29) {
        n2 = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
        if (n2) {
            w = n2->work;
            v = 24;
            f_8C0825E4(v, &w->mot);
            w->l220 = f->l220 & 63;
            w->l220 |= 0x10000;
            w->script = g_8C12CA9C;
            w->b140 &= ~2;
            w->b140 |= f->b140 & 2;
            w->x = x0;
            w->y = y0;
            w->b8 = 9;
            w->z = f_8C08D170(w->l220, w->b8);
            w->w242 = 0xFFFF;
            w->w1504 = 0;
        } else {
            f_8C0B1788(n);
            n = 0;
        }
    }
    f_8C0C62D6(n, sx, sy);
    f_8C0C62D6(n2, sx, sy);
    return n;
}

TASK *f_8C0C2E58(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    if (g_8C369E19 & 1) {
        f = t->work;
        x0 = GET16(p);
        y0 = GET16(p);
        sx = x0;
        sy = y0;
        if (!f_8C0BF2B8(f, &x0, &y0)) {
            return 0;
        }
        n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
        if (n) {
            w = n->work;
            switch (k) {
            case 31:
            case 32:
            case 33:
                v = k + 251;
                break;
            case 34:
            case 35:
            case 36:
                v = k + 248;
                break;
            case 37:
            case 38:
                v = k + 4;
            }
            f_8C0825E4(v, &w->mot);
            w->l220 = f->l220 & 63;
            w->l220 |= 0x10000;
            w->script = g_8C12CA9E;
            w->b140 &= ~2;
            w->b140 |= f->b140 & 2;
            w->x = x0;
            w->y = y0;
            w->w242 = 0xFFFF;
            w->w1504 = 0;
        }
        f_8C0C62D6(n, sx, sy);
        return n;
    }
    return 0;
}

TASK *f_8C0C3044(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!f_8C0BF2B8(f, &x0, &y0)) {
        return 0;
    }
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n) {
        w = n->work;
        v = k + 249;
        f_8C0825E4(v, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = g_8C12CAA0;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

TASK *f_8C0C31CC(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!f_8C0BF2B8(f, &x0, &y0)) {
        return 0;
    }
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n) {
        w = n->work;
        switch (k) {
        case 41:
        case 42:
        case 43:
            v = k + 250;
            break;
        case 78:
        case 79:
        case 80:
            w->b664 += 3;
            v = k + 213;
            break;
        case 81:
            w->b664 += 3;
        default:
            v = 39;
            break;
        }
        f_8C0825E4(v, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = g_8C12CAA2;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        if (!(f->b1436 & 4)) {
            f_8C0A2060(276, 0);
        }
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

TASK *f_8C0C33D4(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!f_8C0BF2B8(f, &x0, &y0)) {
        return 0;
    }
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n) {
        w = n->work;
        if (k < 82) {
            v = k + 252;
        } else {
            w->b664 += 3;
            v = k + 215;
        }
        f_8C0825E4(v, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = g_8C12CAA4;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

TASK *f_8C0C3584(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!f_8C0BF2B8(f, &x0, &y0)) {
        return 0;
    }
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n) {
        w = n->work;
        v = k + 253;
        f_8C0825E4(v, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = g_8C12CAA6;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

TASK *f_8C0C3710(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;

    if (g_8C369E19 & 2) {
        f = t->work;
        n = f_8C0B16D4(t, 0, f_8C0C613C, 0, 0, 0);
        if (n) {
            w = n->work;
            w->l220 = f->l220 & 63;
            w->l220 |= 0x10000;
            w->script = g_8C12CAA8;
            w->w242 = 0xFFFF;
            w->w1504 = 0;
            f_8C0BF808(1);
            w->w614 = 4;
        }
        return n;
    }
    return 0;
}

TASK *f_8C0C37DC(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short c;

    f = t->work;
    c = GET16(p);
    c /= 2;
    n = f_8C0B16D4(t, 0, f_8C0C613C, 0, 0, 0);
    if (n) {
        w = n->work;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        switch (k) {
        case 51:
            w->script = g_8C12CAAF;
            f_8C0BF808(0);
            break;
        case 52:
            w->script = g_8C12CAB6;
            break;
        case 53:
            w->script = g_8C12CAB9;
            break;
        case 54:
            f = t->work;
            w->script = g_8C12CAB9;
            f_8C0C6338(53, (void *)f_8C0A37B8(f->l220), c, 0);
            break;
        case 55:
            w->script = g_8C12CAC0;
            break;
        default:
            w->script = g_8C12CAB6;
            break;
        }
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->w614 = c;
    }
    return n;
}

TASK *f_8C0C3960(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    long u12;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!f_8C0BF2B8(f, &x0, &y0)) {
        return 0;
    }
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n) {
        w = n->work;
        f_8C0825E4((k + 0xFFC8) * 2 + 63, &w->mot);
        w->script = g_8C12CAC3;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->x = x0;
        w->y = y0;
        w->b8 = 9;
        w->z = f_8C08D170(w->l220, w->b8);
    } else {
        return 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

TASK *f_8C0C3B34(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n1;
    TASK *n2;
    FTR *f;
    long u16;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;
    long u0;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!f_8C0BF2B8(f, &x0, &y0)) {
        return 0;
    }
    n1 = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n1) {
        w = n1->work;
        if (k == 74) {
            f_8C0825E4(67, &w->mot);
        } else {
            w->w234 = 49;
            f_8C0939B0(w->x156, g_8C12AFEC, f_8C0BCA62(49));
            f_8C0825E4((k + 0xFFC6) * 3, &w->mot);
        }
        w->script = g_8C12CAC5;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->x = x0;
        w->y = y0;
        w->b8 = 10;
        w->z = f_8C08D170(w->l220, w->b8);
    } else {
        return 0;
    }
    n2 = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n2) {
        w = n2->work;
        if (k == 74) {
            f_8C0825E4(68, &w->mot);
        } else {
            w->w234 = 49;
            f_8C0939B0(w->x156, g_8C12AFEC, f_8C0BCA62(49));
            f_8C0825E4((k + 0xFFC6) * 3 + 1, &w->mot);
        }
        w->script = g_8C12CAC5;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->x = x0;
        w->y = y0;
        w->b8 = 9;
        w->z = f_8C08D170(w->l220, w->b8);
        f_8C0BF808(0);
    } else {
        f_8C0B1788(n1);
        return 0;
    }
    if (!(f->b1436 & 4)) {
        f_8C0A2060((k - 23) | 256, 0);
    }
    f_8C0C62D6(n1, sx, sy);
    f_8C0C62D6(n2, sx, sy);
    return n1;
}

TASK *f_8C0C3F04(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!f_8C0BF2B8(f, &x0, &y0)) {
        return 0;
    }
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n) {
        w = n->work;
        v = k + 250;
        f_8C0825E4(v, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        switch (k) {
        case 60:
            w->script = g_8C12CACF;
            break;
        default:
            w->script = g_8C12CAD1;
            break;
        }
        w->x = x0;
        w->y = 672;
        w->b8 = 10;
        w->z = f_8C08D170(w->l220, w->b8);
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    return n;
}

TASK *f_8C0C40D0(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    if (!f) {
        return 0;
    }
    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!f_8C0BF2B8(f, &x0, &y0)) {
        return 0;
    }
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n) {
        w = n->work;
        v = k + 252;
        if (f->l220 & 512) {
            v += 2;
        } else if ((f->l220 & 12) >> 2) {
            v += 1;
        }
        f_8C0825E4(v, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = g_8C12CAD4;
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

void f_8C0C4278(unsigned char k, TASK *t, unsigned char *p)
{
}

long f_8C0C428A(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;

    f = t->work;
    g_8C27CBAB[(f->l220 & 12) >> 2].b0++;
    return 0;
}

TASK *f_8C0C42CC(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;

    f = t->work;
    n = f_8C0B16D4(t, 0, f_8C0C613C, 0, 0, 0);
    if (n) {
        w = n->work;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = g_8C12CAD9;
        switch (k - 65) {
        case 0:
            w->w614 = GET16(p);
            break;
        default:
            w->w614 = 600;
            break;
        }
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    return n;
}

void f_8C0C43C0(unsigned char k, TASK *t, unsigned char *p)
{
}

TASK *f_8C0C43D2(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    if (!f) {
        return 0;
    }
    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!f_8C0BF2B8(f, &x0, &y0)) {
        return 0;
    }
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n) {
        w = n->work;
        v = (k + 181) * 2 + 70;
        f_8C0825E4(v, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = g_8C12CAE1;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

long f_8C0C4576(unsigned char k, TASK *t, unsigned char *p)
{
    long i;
    FTR *f;

    if (t) {
        f = t->work;
        for (i = 0; i < 4; i++) {
            f->hb[i].b5 |= 128;
        }
    }
    return 0;
}

TASK *f_8C0C45D0(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *a;
    FTR *b;
    short u6;
    short x;
    short y;

    a = t->work;
    if (!a) {
        return 0;
    }
    b = t->work;
    a = f_8C0A3836(b->l220);
    x = GET16(p);
    y = GET16(p);
    f_8C0CF610(a->x652, 1, y + 2);
    f_8C0C6338(258, (void *)f_8C0A377A(a->l220), y);
    return n;
}

long f_8C0C46C0(unsigned char k, TASK *t, unsigned char *p)
{
    long u12;
    FTR *a;
    FTR *b;
    short v;

    a = t->work;
    if (!a) {
        return 0;
    }
    b = t->work;
    a = f_8C0A3836(b->l220);
    v = GET16(p);
    v = v + 1;
    b->w1272 = v;
    b->w1270 = 8;
    return 0;
}

long f_8C0C4756(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;

    f = t->work;
    g_8C12A91D = GET8W(p);
    g_8C12A91D >>= 1;
    g_8C12A91D &= 3;
    if (f->b140 & 2) {
        g_8C12A91D = 4 - g_8C12A91D;
        g_8C12A91D &= 3;
    }
    g_8C27CAD6 = GET8W(p);
    g_8C27CAD6 /= 2;
    g_8C27CAD6 &= 3;
    g_8C27CCA0[(f->l220 & 12) >> 2].m[(f->l220 & 48) >> 4].b24 = 5;
    f_8C0C6338(51, t, 60, 0);
    return 0;
}

long f_8C0C4884(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    short v;

    f = t->work;
    v = GET16(p) / 2;
    switch (v) {
    case 0:
        g_8C21797C = -f->x + 768;
        break;
    case 1:
        if (f->b140 & 2) {
            g_8C21797C = -f->x + 1504;
        } else {
            g_8C21797C = -f->x + 32;
        }
        break;
    case 2:
        if (f->b140 & 2) {
            g_8C21797C = -f->x + 32;
        } else {
            g_8C21797C = -f->x + 1504;
        }
        break;
    }
    g_8C21797E = 0;
    return 0;
}

TASK *f_8C0C496E(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if ((n = f_8C0B16D4(t, 0, f_8C0C6056, x0, y0, f)) != 0) {
        w = n->work;
        f_8C0825E4(240, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 4096;
        w->script = g_8C12CC68;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 9;
        w->z = f_8C08D170(w->l220, w->b8);
    } else {
        return 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

TASK *f_8C0C4ACE(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if ((n = f_8C0B16D4(t, 0, f_8C0C6056, x0, y0, f)) != 0) {
        w = n->work;
        f_8C0825E4(257, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 4096;
        w->script = g_8C12CC6A;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 9;
        w->z = f_8C08D170(w->l220, w->b8);
    } else {
        return 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

TASK *f_8C0C4C32(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if ((n = f_8C0B16D4(t, 0, f_8C0C6056, x0, y0, f)) != 0) {
        w = n->work;
        f_8C0825E4(256, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 4096;
        w->script = g_8C12CC6C;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 9;
        w->z = f_8C08D170(w->l220, w->b8);
    } else {
        return 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

TASK *f_8C0C4D9C(unsigned char k, TASK *t, unsigned char *p)
{
    long i;
    long j;
    TASK *n[4];
    FTR *f;
    FTR *w;
    short x;
    short y;

    f = t->work;
    x = g_8C27CAA8.x0 + 320;
    y = g_8C27CAA8.y0 + 230;
    for (i = 0; i < 4; i++) {
        n[i] = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
        if (n[i]) {
            w = n[i]->work;
            w->w234 = 49;
            f_8C0939B0(w->x156, g_8C12AFEC, f_8C0BCA62(49));
            f_8C0825E4(k + 6, &w->mot);
            w->l220 = f->l220 & 63;
            w->l220 |= 0x10000;
            w->script = g_8C12CC6E;
            w->b140 = f->b140;
            w->x = x;
            w->y = y;
            w->w242 = 0xFFFF;
            w->w1504 = 0;
            w->b8 = 10;
            w->z = f_8C08D170(w->l220, w->b8);
            f_8C0BF808(0);
            w->w614 = 60;
        } else {
            for (j = i; j > 0; j--) {
                f_8C0B1788(n[j]);
            }
            return 0;
        }
        if (w->b140 & 2) {
            x -= 84;
        } else {
            x += 84;
        }
        y += 256;
    }
    return n[0];
}

TASK *f_8C0C4F9C(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    TASK *n2;
    FTR *f;
    FTR *w;
    short x;
    short y;

    f = t->work;
    x = g_8C27CAA8.x0 + 320;
    y = g_8C27CAA8.y0 + 230;
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n) {
        w = n->work;
        w->w234 = 49;
        f_8C0939B0(w->x156, g_8C12AFEC, f_8C0BCA62(49));
        f_8C0825E4(k + 8, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = g_8C12CC72;
        w->b140 = f->b140;
        w->x = x;
        w->y = y;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 10;
        w->z = f_8C08D170(w->l220, w->b8);
        w->w614 = 300;
    } else {
        return 0;
    }
    n2 = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, 0);
    if (n2) {
        w = n2->work;
        w->w234 = 49;
        f_8C0939B0(w->x156, g_8C12AFEC, f_8C0BCA62(49));
        f_8C0825E4(k + 8, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = g_8C12CC72;
        w->b140 = f->b140;
        w->x = x;
        w->y = y - 512;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 10;
        w->z = f_8C08D170(w->l220, w->b8);
        w->w614 = 300;
    } else {
        f_8C0B1788(n);
        return 0;
    }
    return n;
}

TASK *f_8C0C5238(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    n = f_8C0B16D4(t, 0, f_8C0C6056, x0, y0, 0);
    if (n) {
        w = n->work;
        w->w234 = 49;
        f_8C0939B0(w->x156, g_8C12AFEC, f_8C0BCA62(49));
        f_8C0825E4(k + 4, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = g_8C12CC74;
        w->b140 = f->b140;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 10;
        w->z = f_8C08D170(w->l220, w->b8);
    } else {
        return 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

TASK *f_8C0C53E0(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    n = f_8C0B16D4(t, 0, f_8C0C6056, x0, y0, 0);
    if (n) {
        w = n->work;
        w->w234 = 49;
        f_8C0939B0(w->x156, g_8C12AFEC, f_8C0BCA62(49));
        f_8C0825E4(k + 6, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = g_8C12CC76;
        w->b140 = f->b140;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 10;
        w->z = f_8C08D170(w->l220, w->b8);
    } else {
        return 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

TASK *f_8C0C5588(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if ((n = f_8C0B16D4(t, 0, f_8C0C6056, x0, y0, f)) != 0) {
        w = n->work;
        f_8C0825E4(k + 146, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 4096;
        w->script = g_8C12CC78;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 9;
        w->z = f_8C08D170(w->l220, w->b8);
    } else {
        return 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

TASK *f_8C0C56F4(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if ((n = f_8C0B16D4(t, 0, f_8C0C6056, x0, y0, f)) != 0) {
        w = n->work;
        f_8C0825E4(208, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 4096;
        w->script = g_8C12CC7A;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 9;
        w->z = f_8C08D170(w->l220, w->b8);
    } else {
        return 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

TASK *f_8C0C5854(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    short m;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!f_8C0BF2B8(f, &x0, &y0)) {
        return 0;
    }
    if ((n = f_8C0B16D4(t, 0, f_8C0C6056, sx, sy, f)) != 0) {
        w = n->work;
        m = k + 202;
        f_8C0825E4(m, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 4096;
        switch (k) {
        case 1:
            w->script = g_8C12CC81;
            break;
        case 0:
        case 2:
        default:
            w->script = g_8C12CC7C;
            break;
        }
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

TASK *f_8C0C59E0(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x;
    short y;

    f = t->work;
    x = g_8C27CAA8.x0 + 320;
    y = g_8C27CAA8.y0 + 424;
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, f);
    if (n) {
        w = n->work;
        f_8C0825E4(170, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 4096;
        w->script = g_8C12CC85;
        w->x = x;
        w->y = y;
        if (w->b140 & 2) {
            w->w1516 = 310;
        } else {
            w->w1516 = 330;
        }
        w->w1518 = 424;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 10;
        w->z = f_8C08D170(w->l220, w->b8);
    }
    g_8C35BDEC[(f->l220 & 12) >> 2].t28 = n;
    return n;
}

long f_8C0C5B42(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *h;

    f = t->work;
    if (g_8C35BDEC[(f->l220 & 12) >> 2].t28) {
        h = g_8C35BDEC[(f->l220 & 12) >> 2].t28->work;
        h->w1504 |= 0x8000;
        f_8C086F54(1);
        g_8C35BDE4[(f->l220 & 12) >> 2] = 0;
        g_8C35BDEC[(f->l220 & 12) >> 2].b0 = 0;
        g_8C35BDEC[(f->l220 & 12) >> 2].f4 = 0.0f;
        g_8C35BDEC[(f->l220 & 12) >> 2].t28 = 0;
    }
    return 0;
}

TASK *f_8C0C5C38(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    f->b247 = 0;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if ((n = f_8C0B16D4(t, 0, f_8C0C6056, x0, y0, f)) != 0) {
        w = n->work;
        f_8C0825E4(205, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 4096;
        w->script = g_8C12CC91;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 9;
        w->z = f_8C08D170(w->l220, w->b8);
    } else {
        return 0;
    }
    f_8C0C62D6(n, sx, sy);
    return n;
}

void f_8C0C5DA4(void)
{
    long i;

    g_8C27D388 = 0;
    g_8C27D38C = 0.0f;
    g_8C35BD60 = 0;
    for (i = 0; i < 32; i++) {
        g_8C35BD64[i] = 0;
    }
    g_8C35BDE8 = 0;
    for (i = 0; i < 4; i++) {
        g_8C35BDE4[i] = 0;
        g_8C35BDEC[i].b0 = 0;
        g_8C35BDEC[i].f4 = 0.0f;
        g_8C35BDEC[i].b8 = 0;
        g_8C35BDEC[i].task = 0;
        g_8C35BDEC[i].l24 = 0;
        g_8C35BDEC[i].t28 = 0;
        g_8C35BDEC[i].hold = 0;
    }
}

void f_8C0C5EB8(void)
{
    long i;

    g_8C27D388 = 0;
    g_8C27D38C = 0.0f;
    g_8C35BD60 = 0;
    for (i = 0; i < 32; i++) {
        g_8C35BD64[i] = 0;
    }
    g_8C35BDE8 = 0;
    for (i = 0; i < 4; i++) {
        g_8C35BDE4[i] = 0;
        g_8C35BDEC[i].b0 = 0;
        g_8C35BDEC[i].f4 = 0.0f;
        g_8C35BDEC[i].b8 = 0;
        g_8C35BDEC[i].task = 0;
        g_8C35BDEC[i].l24 = 0;
        g_8C35BDEC[i].t28 = 0;
        g_8C35BDEC[i].hold = 0;
    }
}

void f_8C0C5FE0(FTR *f);

void f_8C0C5FCC(FTR *f)
{
    long u;

    f_8C0C5FE0(f);
}

void f_8C0C5FE0(FTR *f)
{
    long i;

    f->b1436 &= 24;
    f->b1448 = 0;
    for (i = 0; i < 4; i++) {
        f->q1452[i].code = 255;
    }
    f->l1440 = -1;
    f->b1436 &= ~2;
    f->l1444 = 0;
}

void f_8C0C6056(TASK *t)
{
    unsigned char *p;
    FTR *w;
    unsigned char r;
    unsigned short c;

    w = t->work;
    p = w->script;
    f_8C0BF42C(p, w, t);
    while (1) {
        c = *p;
        if (c == 255 || (w->w1504 & 0x8000)) {
            if (w->l220 & 0x73000) {
                f_8C0B1788(t);
            } else {
                f_8C0B162C(t);
            }
            return;
        }
        r = g_8C12CA1C[c](p + 1, w);
        p += r & ~128;
        if (r & 128) {
            break;
        }
    }
    f_8C0BF4AC(p, w);
    w->script = p;
    return;
}

void f_8C0C613C(TASK *t)
{
    unsigned char *p;
    FTR *w;
    unsigned char r;
    unsigned short c;

    w = t->work;
    p = w->script;
    f_8C082712(w, t);
    while (1) {
        c = *p;
        if (c == 255) {
            if (w->l220 & 0x73000) {
                f_8C0B1788(t);
            } else {
                f_8C0B162C(t);
            }
            return;
        }
        r = g_8C12CA1C[c](p + 1, w);
        p += r & ~128;
        if (r & 128) {
            break;
        }
    }
    w->script = p;
    return;
}

void f_8C0C6200(short code, TASK *t, short b, short c)
{
    unsigned char pl;
    unsigned char i;
    FTR *w;

    if (t) {
        w = t->work;
        if (w->b1448 < 3) {
            pl = (w->l220 & 12) >> 2;
            i = w->b1448;
            w->b1436 |= 1;
            w->q1452[i].code = code;
            w->q1452[i].a = (long)t;
            w->q1452[i].b = b;
            w->q1452[i].c = c;
            w->b1448++;
        }
    }
}

void f_8C0C62D6(TASK *n, short x, short y)
{
    FTR *w;

    if (n) {
        w = n->work;
        if (g_8C35BD60 < 32) {
            g_8C35BD64[g_8C35BD60] = w;
            g_8C35BD60++;
        }
        w->w1516 = x;
        w->w1518 = y;
    }
}

TASK *f_8C0C6338(unsigned short code, TASK *t, ...)
{
    long u;                     /* never used; the ROM's frame has it */
    TASK *r;
    FTR *f;
    FTR *w;
    unsigned short k;
    unsigned short hi;
    unsigned short j;
    va_list ap;
    short a;
    short b;

    r = 0;
    j = k = (unsigned char)code;
    hi = code & 0xFF00;
    va_start(ap, t);
    if (hi & 0x1000) {
        a = va_arg(ap, short);
        b = va_arg(ap, short);
        code &= 0xEFFF;
        f_8C0C6200(code, t, a, b);
    } else {
        switch (hi & 256) {
        case 256:
            r = g_8C12CA70[k](k, t, (unsigned char *)ap);
            break;
        default:
            f = t->work;
            if (k < 224) {
                if (hi & 2048) {
                    f->b1436 |= 4;
                }
                if (k < 96) {
                    r = g_8C12CAE8[k](k, t, (unsigned char *)ap);
                }
                f->b1436 &= ~4;
            } else {
                k -= 224;
                r = g_8C12EC94[f->w234][k](k, t, (unsigned char *)ap);
            }
            break;
        }
    }
    if (r) {
        w = r->work;
        w->w1546 = code;
    }
    return r;
}

/* four floats, the last one also read as a long */
typedef struct {
    float x;
    float y;
    float z;
    long w;
} V4;

V4 f_8C0C64FE(float x, float y, float z, long w)
{
    V4 v;

    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

void f_8C0C6550(unsigned char k, unsigned char *o, V4 *v)
{
    long i;
    unsigned char flip;

    flip = 0;
    switch (k) {
    case 0:
        flip = 1;
    case 1:
        if (v[0].y < v[3].y) {
            if (v[1].y < v[2].y) {
                o[0] = 1;
                o[1] = 1;
            } else {
                o[0] = 1;
                o[2] = 1;
            }
        } else {
            if (v[1].y < v[2].y) {
                o[3] = 1;
                o[1] = 1;
            } else {
                o[3] = 1;
                o[2] = 1;
            }
        }
        break;
    case 2:
        flip = 1;
    case 3:
        if (v[0].x < v[3].x) {
            if (v[1].x < v[2].x) {
                o[0] = 1;
                o[1] = 1;
            } else {
                o[0] = 1;
                o[2] = 1;
            }
        } else {
            if (v[1].x < v[2].x) {
                o[3] = 1;
                o[1] = 1;
            } else {
                o[3] = 1;
                o[2] = 1;
            }
        }
        break;
    }
    if (flip) {
        for (i = 0; i < 4; i++) {
            if (o[i]) {
                o[i] = 0;
            } else {
                o[i] = 1;
            }
        }
    }
}

unsigned char f_8C0C66A8(V4 *v, char a, unsigned char k, long bits)
{
    long j;
    long i;
    unsigned char b[4];
    unsigned short s[4];
    unsigned char o[4] = {0, 0, 0, 0};
    unsigned char res;

    res = 0;
    for (i = 0; i < 4; i++) {
        b[i] = bits >> (i * 8);
    }
    f_8C0C6550(k, o, v);
    for (j = 0; j < 4; j++) {
        if (o[j]) {
            for (i = 0; i < 4; i++) {
                s[i] = (unsigned char)((unsigned long)v[j].w >> (i * 8));
            }
            if (a > 0) {
                for (i = 0; i < 4; i++) {
                    s[i] += b[i];
                    if (s[i] & 0xFF00) {
                        s[i] = 255;
                        res = 1;
                    }
                }
            } else {
                for (i = 0; i < 4; i++) {
                    s[i] -= b[i];
                    if (s[i] & 0xFF00) {
                        s[i] = 0;
                        res = 1;
                    }
                }
            }
            v[j].w = 0;
            for (i = 0; i < 4; i++) {
                v[j].w += s[i] << (i * 8);
            }
        }
    }
    return res;
}

void f_8C0C6894(V4 *d, V4 *s, unsigned char k)
{
    long i;
    long n0 = 0;
    long n1 = 0;
    unsigned char o[4] = {0, 0, 0, 0};
    float fa[2];
    float fb[2];
    long u;                     /* never used; the ROM's frame has it */

    switch (k) {
    case 1:
        f_8C0C6550(1, o, s);
        for (i = 0; i < 4; i++) {
            if (o[i]) {
                fb[n1] = s[i].y;
                n1++;
            } else {
                fa[n0] = s[i].y;
                n0++;
            }
        }
        n0 = 0;
        n1 = 0;
        break;
    case 0:
    default:
        break;
    }
    for (i = 0; i < 4; i++) {
        switch (o[i]) {
        case 1:
            d[i].x = s[i].x;
            d[i].y = fa[n0] + fa[n0] - fb[n0];
            n0++;
            d[i].z = s[i].z;
            d[i].w = s[i].w;
            break;
        case 0:
        default:
            d[i].x = s[i].x;
            d[i].y = s[i].y;
            d[i].z = s[i].z;
            d[i].w = s[i].w;
            break;
        }
    }
}

/* the back of the tool screen: a quad that slides and fades */
typedef struct {
    V4 v[4];
    char c64;
    char unk65[3];
    float f68;
    unsigned char b72;
    char c73;
    char c74;
} TBACK;

void f_8C0C6C14(float f, char dir);

void f_8C0C6A8A(TASK *t)
{
    long i;
    TBACK *w;
    unsigned char r;

    if (g_8C35BDE8) {
        w = t->work;
        for (i = 0; i < 4; i++) {
            if (w->b72) {
                w->v[i].x -= w->c64;
            } else {
                w->v[i].x += w->c64;
            }
        }
        if (w->b72) {
            r = f_8C0C66A8(w->v, w->c74, 3, 0x20000000);
        } else {
            r = f_8C0C66A8(w->v, w->c74, 2, 0x20000000);
        }
        if (r) {
            w->c74 *= -1;
        }
        njPushMatrixEx();
        njTranslate(0, (g_8C27CABA + g_8C27CAB8) / 2, 0.0f, 0.0f);
        njDrawPolygon3DExStart(1);
        njDrawPolygon3DExSetData(w->v, 4);
        njDrawPolygon3DExEnd();
        njPopMatrixEx();
        if (w->c73-- < 0) {
            f_8C079A54(t);
        }
        if (w->c73 == 5) {
            f_8C0C6C14(w->f68, w->b72);
        }
    } else {
        g_8C35BDE8 = 0;
        f_8C079A54(t);
    }
}

void f_8C0C6C14(float f, char dir)
{
    TASK *n;
    TBACK *w;

    n = f_8C079918((long)f_8C0C6A8A, "TOOL_BACK", 57, 76, 0);
    if (n) {
        w = n->work;
        w->f68 = f;
        w->c64 = 40;
        w->c73 = 800 / w->c64;
        w->c74 = -1;
        w->b72 = dir;
        switch (dir) {
        case 0:
            w->v[0] = f_8C0C64FE(-(w->c64 * w->c73 / 2) - 256, f + -544.0f, 2.9000001f, 255);
            w->v[1] = f_8C0C64FE(-(w->c64 * w->c73 / 2), f + -544.0f, 2.9000001f, 0x800000FF);
            w->v[2] = f_8C0C64FE(-(w->c64 * w->c73 / 2) - 384, f + -536.0f, 2.9000001f, 255);
            w->v[3] = f_8C0C64FE(-(w->c64 * w->c73 / 2) - 128, f + -536.0f, 2.9000001f, 0x800000FF);
            break;
        case 1:
            w->v[0] = f_8C0C64FE(w->c64 * w->c73 / 2 + 256, f + -544.0f, 2.9000001f, 255);
            w->v[1] = f_8C0C64FE(w->c64 * w->c73 / 2, f + -544.0f, 2.9000001f, 0x800000FF);
            w->v[2] = f_8C0C64FE(w->c64 * w->c73 / 2 + 384, f + -536.0f, 2.9000001f, 255);
            w->v[3] = f_8C0C64FE(w->c64 * w->c73 / 2 + 128, f + -536.0f, 2.9000001f, 0x800000FF);
            break;
        }
    }
}

void f_8C0C6EE6(TASK *t)
{
    V4 a[4];
    V4 b[4];
    float tab[7] = {69.0f, 133.0f, 197.0f, 260.0f, 325.0f, 389.0f, 453.0f};
    long u2;                    /* never used either */
    TBACK *w;
    unsigned char r;
    long u;                     /* never used; the ROM's frame has it */

    if (g_8C35BDE8) {
        w = t->work;
        r = f_8C0C66A8(w->v, w->c64, 1, 16);
        r = f_8C0C66A8(w->v, -w->c64, 0, 16);
        if (r) {
            w->c64 *= -1;
        }
        f_8C0C6894(a, w->v, 0);
        f_8C0C6894(b, w->v, 1);
        njPushMatrixEx();
        njTranslate(0, (g_8C27CABA + g_8C27CAB8) / 2, 0.0f, 0.0f);
        njDrawPolygon3DExStart(0);
        njDrawPolygon3DExSetData(a, 4);
        njDrawPolygon3DExSetData(b, 4);
        njDrawPolygon3DExEnd();
        njPopMatrixEx();
        if (w->c73-- < 0) {
            w->c73 = 4;
            switch (w->c74) {
            case 0:
                w->c74++;
                f_8C0C6C14(tab[3], w->b72);
                break;
            case 1:
                w->c74++;
                f_8C0C6C14(tab[2], w->b72);
                f_8C0C6C14(tab[4], w->b72);
                break;
            case 2:
                w->c74++;
                f_8C0C6C14(tab[1], w->b72);
                f_8C0C6C14(tab[5], w->b72);
                break;
            case 3:
                w->c74++;
                f_8C0C6C14(tab[0], w->b72);
                f_8C0C6C14(tab[6], w->b72);
                break;
            default:
                break;
            }
        }
    } else {
        g_8C35BDE8 = 0;
        f_8C079A54(t);
    }
}

void f_8C0C70F0(FTR *f)
{
    TASK *n;
    TBACK *w;

    if (g_8C35BDE8 == 0) {
        n = f_8C079918((long)f_8C0C6EE6, "TOOL_BACK", 57, 76, 0);
        if (n) {
            f_8C0C6338(51, (void *)f_8C0A377A(f->l220), 0, 0);
            g_8C35BDE4[(f->l220 & 12) >> 2] += 4;
            g_8C35BDE8 = 1;
            w = n->work;
            w->v[0] = f_8C0C64FE(-400.0f, -564.0f, 3.0f, 0xFF000000);
            w->v[1] = f_8C0C64FE(400.0f, -564.0f, 3.0f, 0xFF000000);
            w->v[2] = f_8C0C64FE(-400.0f, -264.0f, 3.0f, 0xFF0000FF);
            w->v[3] = f_8C0C64FE(400.0f, -264.0f, 3.0f, 0xFF0000FF);
            w->c64 = 1;
            w->c73 = 4;
            w->c74 = 0;
            if (f->b140 & 2) {
                w->b72 = 1;
            } else {
                w->b72 = 0;
            }
        }
    }
}

void f_8C0C7258(FTR *f)
{
    g_8C35BDE4[(f->l220 & 12) >> 2] = 0;
    g_8C35BDEC[(f->l220 & 12) >> 2].b0 = 0;
    g_8C35BDEC[(f->l220 & 12) >> 2].f4 = 0.0f;
    g_8C35BDEC[(f->l220 & 12) >> 2].b8 = 0;
    f_8C0C6338(52, (void *)f_8C0A377A(f->l220), 0, 0);
    g_8C35BDE8 = 0;
}

/* ---- data (D section, 0x8C12CA18-0x8C12ED94) ---- */
/* the small action scripts: a command byte, its arguments, 0xFF ends */
unsigned char g_8C12CA18[4] = {0x02, 0xFF, 0x00, 0x00};

SCRFN g_8C12CA1C[18] = {
    (SCRFN)f_8C0BF4F8,
    (SCRFN)f_8C0BF52C,
    (SCRFN)f_8C0BF564,
    (SCRFN)f_8C0BF5C4,
    (SCRFN)f_8C0BF600,
    (SCRFN)f_8C0BF650,
    (SCRFN)f_8C0BF874,
    (SCRFN)f_8C0BFCA8,
    (SCRFN)f_8C0BFCEC,
    (SCRFN)f_8C0BFD30,
    (SCRFN)f_8C0BFD52,
    (SCRFN)f_8C0BFE20,
    (SCRFN)f_8C0BFE54,
    (SCRFN)f_8C0C004E,
    (SCRFN)f_8C0C018C,
    (SCRFN)f_8C0C04E4,
    (SCRFN)f_8C0C06D6,
    (SCRFN)f_8C0C08DA,
};

unsigned char g_8C12CA64[2] = {0x02, 0xFF};
unsigned char g_8C12CA66[2] = {0x02, 0xFF};
unsigned char g_8C12CA68[4] = {0x00, 0x0C, 0x00, 0xFF};
unsigned char g_8C12CA6C[4] = {0x02, 0xFF, 0x00, 0x00};

ACTFN g_8C12CA70[8] = {
    (ACTFN)f_8C0C0AE6,
    (ACTFN)f_8C0C1214,
    (ACTFN)f_8C0C1578,
    (ACTFN)f_8C0C17C8,
    (ACTFN)f_8C0C1980,
    (ACTFN)f_8C0C1A60,
    (ACTFN)f_8C0C1C04,
    (ACTFN)f_8C0C1D14,
};

unsigned char g_8C12CA90[2] = {0x02, 0xFF};
unsigned char g_8C12CA92[2] = {0x02, 0xFF};
unsigned char g_8C12CA94[2] = {0x02, 0xFF};
unsigned char g_8C12CA96[4] = {0x02, 0xFF, 0x0B, 0xFF};
unsigned char g_8C12CA9A[2] = {0x02, 0xFF};
unsigned char g_8C12CA9C[2] = {0x02, 0xFF};
unsigned char g_8C12CA9E[2] = {0x02, 0xFF};
unsigned char g_8C12CAA0[2] = {0x02, 0xFF};
unsigned char g_8C12CAA2[2] = {0x02, 0xFF};
unsigned char g_8C12CAA4[2] = {0x02, 0xFF};
unsigned char g_8C12CAA6[2] = {0x02, 0xFF};
unsigned char g_8C12CAA8[7] = {0x06, 0x01, 0x0A, 0x01, 0x05, 0x01, 0xFF};
unsigned char g_8C12CAAF[7] = {0x06, 0x00, 0x0A, 0x01, 0x05, 0x01, 0xFF};
unsigned char g_8C12CAB6[3] = {0x05, 0x00, 0xFF};
unsigned char g_8C12CAB9[7] = {0x07, 0x00, 0x0A, 0x00, 0x08, 0x01, 0xFF};
unsigned char g_8C12CAC0[3] = {0x08, 0x01, 0xFF};
unsigned char g_8C12CAC3[2] = {0x02, 0xFF};
unsigned char g_8C12CAC5[10] = {0x06, 0x00, 0x07, 0x00, 0x02, 0x05, 0x01, 0x08, 0x01, 0xFF};
unsigned char g_8C12CACF[2] = {0x02, 0xFF};
unsigned char g_8C12CAD1[3] = {0x00, 0x04, 0xFF};
unsigned char g_8C12CAD4[5] = {0x0E, 0x01, 0x02, 0xFF, 0xFF};
unsigned char g_8C12CAD9[8] = {0x07, 0x02, 0x0A, 0x00, 0x08, 0x03, 0xFF, 0xFF};
unsigned char g_8C12CAE1[7] = {0x02, 0xFF, 0x02, 0xFF, 0x00, 0x00, 0x00};

ACTFN g_8C12CAE8[96] = {
    (ACTFN)f_8C0C1DB0,
    (ACTFN)f_8C0C1DB0,
    (ACTFN)f_8C0C1DB0,
    (ACTFN)f_8C0C1DB0,
    (ACTFN)f_8C0C1DB0,
    (ACTFN)f_8C0C1DB0,
    (ACTFN)f_8C0C1DB0,
    (ACTFN)f_8C0C1DB0,
    (ACTFN)f_8C0C1DB0,
    (ACTFN)f_8C0C1DB0,
    (ACTFN)f_8C0C1DB0,
    (ACTFN)f_8C0C1DB0,
    (ACTFN)f_8C0C2354,
    (ACTFN)f_8C0C24CC,
    (ACTFN)f_8C0C25B4,
    (ACTFN)f_8C0C25B4,
    (ACTFN)f_8C0C2758,
    (ACTFN)f_8C0C2758,
    (ACTFN)f_8C0C2758,
    (ACTFN)f_8C0C2758,
    (ACTFN)f_8C0C2758,
    (ACTFN)f_8C0C2758,
    (ACTFN)f_8C0C2954,
    (ACTFN)f_8C0C2954,
    (ACTFN)f_8C0C2954,
    (ACTFN)f_8C0C299C,
    (ACTFN)f_8C0C299C,
    (ACTFN)f_8C0C2B24,
    (ACTFN)f_8C0C2B24,
    (ACTFN)f_8C0C2B24,
    (ACTFN)f_8C0C2B24,
    (ACTFN)f_8C0C2E58,
    (ACTFN)f_8C0C2E58,
    (ACTFN)f_8C0C2E58,
    (ACTFN)f_8C0C2E58,
    (ACTFN)f_8C0C2E58,
    (ACTFN)f_8C0C2E58,
    (ACTFN)f_8C0C2E58,
    (ACTFN)f_8C0C2E58,
    (ACTFN)f_8C0C3044,
    (ACTFN)f_8C0C3044,
    (ACTFN)f_8C0C31CC,
    (ACTFN)f_8C0C31CC,
    (ACTFN)f_8C0C31CC,
    (ACTFN)f_8C0C31CC,
    (ACTFN)f_8C0C33D4,
    (ACTFN)f_8C0C33D4,
    (ACTFN)f_8C0C33D4,
    (ACTFN)f_8C0C33D4,
    (ACTFN)f_8C0C3584,
    (ACTFN)f_8C0C3710,
    (ACTFN)f_8C0C37DC,
    (ACTFN)f_8C0C37DC,
    (ACTFN)f_8C0C37DC,
    (ACTFN)f_8C0C37DC,
    (ACTFN)f_8C0C37DC,
    (ACTFN)f_8C0C3960,
    (ACTFN)f_8C0C3960,
    (ACTFN)f_8C0C3B34,
    (ACTFN)f_8C0C3B34,
    (ACTFN)f_8C0C3F04,
    (ACTFN)f_8C0C3F04,
    (ACTFN)f_8C0C3F04,
    (ACTFN)f_8C0C40D0,
    (ACTFN)f_8C0C428A,
    (ACTFN)f_8C0C42CC,
    (ACTFN)f_8C0C42CC,
    (ACTFN)f_8C0C43C0,
    (ACTFN)f_8C0C4756,
    (ACTFN)f_8C0C0ACC,
    (ACTFN)f_8C0C0ACC,
    (ACTFN)f_8C0C0ACC,
    (ACTFN)f_8C0C0ACC,
    (ACTFN)f_8C0C0ACC,
    (ACTFN)f_8C0C3B34,
    (ACTFN)f_8C0C43D2,
    (ACTFN)f_8C0C43D2,
    (ACTFN)f_8C0C43D2,
    (ACTFN)f_8C0C31CC,
    (ACTFN)f_8C0C31CC,
    (ACTFN)f_8C0C31CC,
    (ACTFN)f_8C0C31CC,
    (ACTFN)f_8C0C33D4,
    (ACTFN)f_8C0C33D4,
    (ACTFN)f_8C0C33D4,
    (ACTFN)f_8C0C4576,
    (ACTFN)f_8C0C45D0,
    (ACTFN)f_8C0C46C0,
    (ACTFN)f_8C0C2524,
    (ACTFN)f_8C0C4884,
    (ACTFN)f_8C0C0ACC,
    (ACTFN)f_8C0C0ACC,
    (ACTFN)f_8C0C0ACC,
    (ACTFN)f_8C0C0ACC,
    (ACTFN)f_8C0C0ACC,
    (ACTFN)f_8C0C0ACC,
};

unsigned char g_8C12CC68[2] = {0x02, 0xFF};
unsigned char g_8C12CC6A[2] = {0x02, 0xFF};
unsigned char g_8C12CC6C[2] = {0x02, 0xFF};
unsigned char g_8C12CC6E[4] = {0x06, 0x00, 0x10, 0xFF};
unsigned char g_8C12CC72[2] = {0x11, 0xFF};
unsigned char g_8C12CC74[2] = {0x02, 0xFF};
unsigned char g_8C12CC76[2] = {0x02, 0xFF};
unsigned char g_8C12CC78[2] = {0x02, 0xFF};
unsigned char g_8C12CC7A[2] = {0x02, 0xFF};
unsigned char g_8C12CC7C[5] = {0x0E, 0x01, 0x00, 0x00, 0xFF};
unsigned char g_8C12CC81[4] = {0x0E, 0x08, 0x00, 0xFF};
unsigned char g_8C12CC85[12] = {0x06, 0x00, 0x0E, 0x00, 0x08, 0x00, 0x0E, 0x10, 0x08, 0x05, 0x00, 0xFF};
unsigned char g_8C12CC91[3] = {0x02, 0xFF, 0x00};

#ifdef KOFXI_PORT
/* the PS2 version's Geese and EX Kyo (kofxi-ps2, src/game/newchars.c) */
extern short g_8C27CAB4, g_8C27CAB6;
extern ACTFN g_8C12CC94[64][32];
static unsigned char port_script40[] = { 0x0E,0x00,0x01,0x01,0xAE,0x09,0x1E,0x0A,0x02,0xFF };
static unsigned char port_script38[] = { 0x0D,0x00,0x00,0x0A,0x01,0x05,0x00,0xFF };
static unsigned char port_script30[] = { 0x0D,0x0A,0x01,0x03,0x05,0x00,0xFF };
static unsigned char port_script20[] = { 0x0E,0x00,0x01,0x01,0xAD,0x09,0x1E,0x0A,0x02,0xFF };
static unsigned char port_script10[] = { 0x06,0x01,0x09,0x2D,0x0A,0x01,0x05,0x00,0xFF };
/* Geese's command 0: an effect that comes in from the left, half a screen outside, and the screen darkens */
TASK *port_geese0(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *m;
    TASK *n;
    short mx;
    FTR *f;
    short y;
    FTR *w;
    short x;

    f = t->work;
    y = (g_8C27CAB4 + g_8C27CAB6) / 2;
    mx = (g_8C27CAB8 + g_8C27CABA) / 2;
    x = mx - 480;
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, f);
    if (n) {
        w = n->work;
        f_8C0825E4(173, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x1000;
        w->script = port_script20;
        w->x = x;
        w->y = y;
        w->w614 = 15;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 10;
        w->z = f_8C08D170(w->l220, w->b8);
        w->b140 &= ~2;
        f_8C084038(1, 3, 0xF000, 0, w);
        f_8C084038(2, 1, 0, 0, w);
        w->mot.l8 |= 0x4000;
    }
    m = f_8C0B16D4(t, 0, f_8C0C613C, 0, 0, f);
    if (m) {
        w = m->work;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x1000;
        w->script = port_script10;
        f_8C0BF808(1);
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->w614 = 80;
    }
    return n;
}

/* EX Kyo's command 0: a black flash */
TASK *port_exkyo0(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;

    f = t->work;
    n = f_8C0B16D4(t, 0, f_8C0C613C, 0, 0, 0);
    if (n) {
        w = n->work;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x1000;
        w->script = port_script30;
        g_8C35BDEC[(w->l220 & 12) >> 2].b0 = 2;
        g_8C27D388 |= g_8C35BDEC[(w->l220 & 12) >> 2].b0;
        g_8C35BDEC[(w->l220 & 12) >> 2].f4 = 0.0f;
        w->w614 = 0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    return n;
}

/* EX Kyo's command 1: a white flash, for as long as the script says */
TASK *port_exkyo1(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;
    short life;

    f = t->work;
    life = *(short *)p;
    n = f_8C0B16D4(t, 0, f_8C0C613C, 0, 0, 0);
    if (n) {
        w = n->work;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x1000;
        w->script = port_script38;
        g_8C35BDEC[(w->l220 & 12) >> 2].b0 = 2;
        g_8C27D388 |= g_8C35BDEC[(w->l220 & 12) >> 2].b0;
        f_8C086F54(1);
        g_8C35BDEC[(w->l220 & 12) >> 2].f4 = 1.0f;
        w->w614 = life;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    return n;
}

/* Geese's command 1: the same effect from the right */
TASK *port_geese1(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    short y;
    short x;
    FTR *f;
    short mx;
    FTR *w;

    f = t->work;
    y = (g_8C27CAB4 + g_8C27CAB6) / 2;
    mx = (g_8C27CAB8 + g_8C27CABA) / 2;
    x = mx + 480;
    n = f_8C0B16D4(t, 0, f_8C0C6056, 0, 0, f);
    if (n) {
        w = n->work;
        f_8C0825E4(174, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x1000;
        w->script = port_script40;
        w->x = x;
        w->y = y;
        w->w614 = 15;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 10;
        w->z = f_8C08D170(w->l220, w->b8);
        w->b140 &= ~2;
        f_8C084038(1, 3, 0x1000, 0, w);
        f_8C084038(2, 1, 0, 0, w);
        w->mot.l8 |= 0x4000;
    }
    return n;
}

/* before the first fight: the tables below have an empty place for each */
void port_guest_commands(void)
{
    g_8C12CC94[44][0] = (ACTFN)port_geese0;
    g_8C12CC94[44][1] = (ACTFN)port_geese1;
    g_8C12CC94[47][0] = (ACTFN)port_exkyo0;
    g_8C12CC94[47][1] = (ACTFN)port_exkyo1;
}
#endif

/* each character's own commands (224 and up), 32 to a character */
ACTFN g_8C12CC94[64][32] = {
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C496E, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C4ACE, (ACTFN)f_8C0C4C32, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C4D9C, (ACTFN)f_8C0C4D9C, (ACTFN)f_8C0C4F9C, (ACTFN)f_8C0C4F9C,
        (ACTFN)f_8C0C5238, (ACTFN)f_8C0C5238, (ACTFN)f_8C0C53E0, (ACTFN)f_8C0C53E0,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C5588, (ACTFN)f_8C0C5588, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C56F4, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C5854, (ACTFN)f_8C0C5854, (ACTFN)f_8C0C5854, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C59E0, (ACTFN)f_8C0C5B42, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C5C38, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
    {
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
        (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC, (ACTFN)f_8C0C0ACC,
    },
};

ACTFN *g_8C12EC94[64] = {
    g_8C12CC94[0], g_8C12CC94[1], g_8C12CC94[2], g_8C12CC94[3],
    g_8C12CC94[4], g_8C12CC94[5], g_8C12CC94[6], g_8C12CC94[7],
    g_8C12CC94[8], g_8C12CC94[9], g_8C12CC94[10], g_8C12CC94[11],
    g_8C12CC94[12], g_8C12CC94[13], g_8C12CC94[14], g_8C12CC94[15],
    g_8C12CC94[16], g_8C12CC94[17], g_8C12CC94[18], g_8C12CC94[19],
    g_8C12CC94[20], g_8C12CC94[21], g_8C12CC94[22], g_8C12CC94[23],
    g_8C12CC94[24], g_8C12CC94[25], g_8C12CC94[26], g_8C12CC94[27],
    g_8C12CC94[28], g_8C12CC94[29], g_8C12CC94[30], g_8C12CC94[31],
    g_8C12CC94[32], g_8C12CC94[33], g_8C12CC94[34], g_8C12CC94[35],
    g_8C12CC94[36], g_8C12CC94[37], g_8C12CC94[38], g_8C12CC94[39],
    g_8C12CC94[40], g_8C12CC94[41], g_8C12CC94[42], g_8C12CC94[43],
    g_8C12CC94[44], g_8C12CC94[45], g_8C12CC94[46], g_8C12CC94[47],
    g_8C12CC94[48], g_8C12CC94[49], g_8C12CC94[50], g_8C12CC94[51],
    g_8C12CC94[52], g_8C12CC94[53], g_8C12CC94[54], g_8C12CC94[55],
    g_8C12CC94[56], g_8C12CC94[57], g_8C12CC94[58], g_8C12CC94[59],
    g_8C12CC94[60], g_8C12CC94[61], g_8C12CC94[62], g_8C12CC94[63],
};
