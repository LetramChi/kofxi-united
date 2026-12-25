/* actcmd.c - commands of the fighters' action scripts: what each one does to a fighter, and
 * the tables that send a command to its handler for each character
 */
#include "game/kofxi.h"
#include "game/lib.h"

float njRandom(void);         /* 0 to 1 */
#define njAbs(n) ((float)game_fabsf((float)(n)))

/* reading a script's arguments: they keep to 4-byte words, so a value is skipped over and then
 * read back from where it ended up */
#define GET16(p) (*(short *)(((p) += 8) - 8))      /* an argument takes 8 bytes on the PS2, 4 on the arcade */
#define GET8(p) (*(((p) += 8) - 8))
#define GET8W(p) (*(((p) += 8) - 8))
#define GET8S(p) ((char)*(short *)(((p) += 8) - 8))  /* a byte passed as a short */

/* where a fighter is in its motion */
typedef struct {
    int l0;
    int l4;
    int l8;                    /* 8: flags */
    unsigned short w12;                  /* 12 */
    char unk14[8];
    unsigned char b22;          /* 22 */
    char unk23[2];
    unsigned char b25;          /* 25 */
    char unk26[2];
} MOTST;

/* a command a fighter keeps to send later */
typedef struct {
    unsigned short code;
    char unk2[2];
    int a;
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
    int l72;                /* 72 */
    int l76;                /* 76 */
    char unk80[60];
    unsigned char b140;      /* 140 */
    char unk141[15];
    char x156[4];            /* 156 */
    char unk160[60];
    unsigned int l220;      /* 220 */
    char unk224[10];
    unsigned short w234;     /* 234 */
    unsigned short w236;     /* 236 */
    char unk238[4];
    unsigned short w242;     /* 242 */
    char unk244[3];
    unsigned char b247;      /* 247 */
    char unk248[366];
    unsigned short w614;              /* 614 */
    MOTST mot;               /* 616 */
    char unk644[8];
    char x652[4];            /* 652 */
    char unk656[2];
    unsigned short w658;     /* 658 */
    char unk660[4];
    unsigned char b664;               /* 664 */
    char unk665[123];
    HB10 hb[4];              /* 788 */
    char unk828[340];
    unsigned int l1168;     /* 1168 */
    unsigned int l1172;     /* 1172 */
    unsigned int fl2[3];    /* 1176 */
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
    int l1440;              /* 1440 */
    int l1444;              /* 1444 */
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
    int l12;                   /* 12 */
    int l16;                   /* 16 */
    struct TASK *task;          /* 20 */
    int l24;                   /* 24 */
    struct TASK *t28;           /* 28 */
    struct HOLD *hold;          /* 32 */
} FLASH;

typedef struct {
    char p0[0x78];
    TASK *t[3];                  /* each member's task */
    char p1[0x248 - 0x84];
} PTASK;
typedef struct {
    char p0[0x28];
    unsigned char b40[4];        /* the members, in order */
    char p1[0x248 - 0x2C];
} PMEMB;
/* a side's members in the player state, by the place of the PS2 */
typedef struct {
    char unk0[332];
    struct {
        char unk0[24];
        char b24;               /* 24 */
        char unk25[7];
    } m[3];                     /* 332 */
    char unk428[156];
} PMEM32;
extern PTASK teams[];
extern unsigned char D_009BD9C8;
extern float D_009BD9C0;
typedef unsigned char (*SCRFN)(unsigned char *p, FTR *o);
extern SCRFN D_0035E8D0[];
typedef TASK *(*ACTFN)(unsigned char k, TASK *t, unsigned char *p);
extern ACTFN D_0035E940[];
extern ACTFN D_0035EA20[];
extern ACTFN *D_00360C50[];

void func_0015F0A0(FTR *o, TASK *t);
void func_0015EF80(FTR *o, TASK *t);
void func_001614A0(FTR *o, MOTST *st, unsigned char fl);
void func_00161A40(char *x);
void func_0015EE10(FTR *o);
void func_0015EEF0(FTR *o);
void func_00173920(FTR *o);
void func_00186E10(FTR *o);
void func_00193DE0(FTR *o);
void func_001897F0(FTR *o);
void func_0015EF60(unsigned short n, MOTST *st);
short func_001601A0(MOTST *st);
short func_001601B0(MOTST *st);
void njSetBackColor(unsigned int a, unsigned int b, unsigned int c);
void func_001527B0(int on);
unsigned short func_0018AE50(unsigned int id);
void func_0018AEA0(unsigned int id, unsigned short v);
unsigned short func_0018ADE0(unsigned int id);
void func_0018AE10(unsigned int id, unsigned short v);
void func_00155CA0(TASK *t);
TASK *func_00155B50(int func, const char *name, int prio, int size, TASK *parent);
void njPushMatrixEx(void);
void njPopMatrixEx(void);
void njTranslate(float *m, int x, int y, int z);
void njDrawPolygon3DExStart(int trans);
void njDrawPolygon3DExSetData(void *p, int n);
void njDrawPolygon3DExEnd(void);
TASK *func_00164AA0(TASK *parent, unsigned int fl, void (*fn)(TASK *t), short a, short b, FTR *o);
void func_0015C600(TASK *t);
int rand(void);
extern unsigned char D_0035E8C0[];
unsigned char func_00189E10(int pl);
void func_001732C0(int a, int b);
struct FTR *func_0018A040(int pl);
void func_00164740(struct FTR *o, struct FTR *h);
void func_00173260(int pl, unsigned short b);
extern short D_009BDA60[5];
extern unsigned char g_8C27CBCC[][504];
/* the player slots, from the byte this file reads */
typedef struct {
    unsigned char b0;
    char unk1[583];
} PS504;                       /* 0x248 bytes; a field's name carries its place on the arcade */
extern PS504 D_009BDB57[4];
TASK *func_0015C870(unsigned short code, TASK *t, ...);
int func_00189F20(unsigned int id);
struct FTR *func_0018A010(unsigned int id);
extern unsigned char D_0035E918[];
extern unsigned char D_0035E920[];
extern unsigned char D_0035E928[];
extern unsigned char D_0035E930[];
extern unsigned char D_0092F364;
void func_0015C6F0(TASK *t);
struct FTR *func_00189FE0(unsigned int id);
void func_00164B80(TASK *t);
void func_00164A20(TASK *t);
void func_0015C820(TASK *n, short x, short y);
extern unsigned char D_0035E960[];
extern unsigned char D_0035E968[];
extern unsigned char D_0035E970[];
extern unsigned char D_0035E978[];
extern unsigned char D_0035E980[];
extern unsigned char D_0035E988[];
extern unsigned char D_0035E990[];
extern unsigned char D_0035E998[];
extern unsigned char D_0035E9A0[];
extern unsigned char D_0035E9A8[];
extern unsigned char D_0035E9B0[];
extern unsigned char D_0035E9B8[];
extern unsigned char D_0035E9C0[];
extern unsigned char D_0035E9C8[];
extern unsigned char D_0035E9D0[];
extern unsigned char D_0035E9D8[];
extern unsigned char D_0035E9E0[];
extern unsigned char D_0035E9E8[];
extern unsigned char D_0035E9F8[];
extern unsigned char D_0035EA00[];
extern unsigned char D_0035EA08[];
extern unsigned char D_0035EA10[];
extern unsigned char D_0035EA18[];
extern unsigned char D_0035EBA0[];
extern unsigned char D_0035EBA8[];
extern unsigned char D_0035EBB0[];
extern unsigned char D_0035EBC8[];
extern unsigned char D_0035EBD0[];
extern unsigned char D_0035EBD8[];
extern unsigned char D_0035EBE0[];
extern unsigned char D_0035EBE8[];
extern unsigned char D_0035EBF0[];
extern unsigned char D_0035EBF8[];
extern unsigned char D_0035EC08[];
void func_0012EFA0(void *a, int b, int c);
extern unsigned char D_0092EF50;
extern char g_8C27CAD6;
extern short D_009B4510;
extern short D_009B4508;
/* the members of the player slots */
typedef struct {
    char unk0[24];
    char b24;                   /* 24 */
    char unk25[7];
} MEMB;
typedef struct {
    MEMB m[3];
    char unk96[488];
} PSLOT;
extern PSLOT D_009BDC9C[4];
int func_00189F60_2(unsigned int id);
void func_00152840(int n);
void func_0014E3F0(int n, struct FTR *o);
typedef struct {
    short x0;
    short y0;
} CAMERA;
extern CAMERA camera_ptr;
extern char D_003636E8[];
extern unsigned char D_0035EBB8[];
extern unsigned char D_0035EBC0[];
void *func_0018DA90(unsigned short ch);
void func_00305010(void *a, void *b, void *c);
float func_0012F9C0(unsigned int fl, unsigned char row);
extern short D_009BDB30_2;
extern short D_009BDB32;
extern short D_009BDB40;

/* the work of a task that changes a player's input flags */
typedef struct {
    unsigned int id;           /* 0: the player */
    char b4;                    /* 4: what to do */
} PADW;

/* the file's variables, in the order they have in RAM (8C35BD60-8C35BE7C) */
unsigned char D_009B4060;
FTR *D_009B3FE0[32];
char D_009B4070[4];
char D_009B4074;
FLASH D_009B4078[4];
/* the counts and the flashes, next to each other */
typedef struct {
    char n[4];
    char pad4[4];
    FLASH e[4];
} FLASHES;

int func_001563D0(FTR *o, short *x, short *y)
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

void func_00156450(unsigned char mode)
{
    short u20;
    int i;
    int j;
    TASK *t;
    FTR *f;
    int u0;

    switch (mode) {
    case 1:
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                t = ((PTASK *)teams)[i].t[j];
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
                t = ((PTASK *)teams)[i].t[j];
                if (t) {
                    f = t->work;
                    f->fl2[0] |= 256;
                }
            }
        }
        break;
    }
}

int func_00156520(unsigned char *p, FTR *o, TASK *t)
{
    func_0015F0A0(o, t);
    func_0015EF80(o, t);
    func_001614A0(o, &o->mot, o->b140);
    func_00161A40(&o->x1528[0]);
    func_0015EE10(o);
    func_0015EEF0(o);
    return 128;
}

int func_00156590(unsigned char *p, FTR *o)
{
    func_00173920(o);
    func_00186E10(o);
    func_00193DE0(o);
    func_001897F0(o);
    return 128;
}

int func_001565E0(unsigned char *p, FTR *o)
{
    if (o->mot.l8 & 0x49200) {
        return 128;
    }
    return 129;
}

int func_00156610(unsigned char *p, FTR *o)
{
    MOTST *m;

    m = &o->mot;
    func_0015EF60(*p, m);
    return 2;
}

int func_00156640(unsigned char *p, FTR *o)
{
    MOTST *m;
    int u0[2];

    if (o->mot.l8 & 0x49200) {
        return 128;
    }
    m = &o->mot;
    if (func_001601A0(m)) {
        return 1;
    }
    return 128;
}

int func_00156690(unsigned char *p, FTR *o)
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

int func_001566C0(unsigned char *p, FTR *o)
{
    TASK *t;
    FTR *f;

    t = o->hold->task;
    f = t->work;
    if (func_001601B0(&f->mot)) {
        return 1;
    }
    return 128;
}

typedef struct { char c[4]; char pad[4]; FLASH f[4]; } FLASH_WORK;
extern FLASH_WORK D_009B4070_2;
int func_00156700(unsigned char *p, FTR *o)
{
    int i;
    char ok;
    unsigned char c;
    ok = 1;
    c = *p;
    switch (c) {
    case 1:
        D_009B4070[(o->l220 & 12) >> 2]--;
        break;
    default:
        D_009B4070[(o->l220 & 12) >> 2] = 0;
        break;
    }
    if (D_009B4078[(o->l220 & 12) >> 2].b8 != 0) {
        njSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
        D_009B4078[(o->l220 & 12) >> 2].b8 = 0;
    }
    for (i = 0; i < 4; i++) {
        if (D_009B4070[i] > 0) {
            ok = 0;
            break;
        }
    }
    if (ok) {
        njSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
        func_001527B0(1);
        func_00156450(1);
        for (i = 0; i < 4; i++) {
            D_009B4070[i] = 0;
            D_009B4078[i].b0 = 0;
            D_009B4078[i].f4 = 0.0f;
            D_009B4078[i].b8 = 0;
        }
    }
    D_009BD9C8 = 0;
    for (i = 0; i < 4; i++) {
        if ((D_009BD9C8 |= D_009B4070_2.f[i].b0) == 0) {
            D_009BD9C0 = 0.0f;
        }
    }
    return 2;
}

void func_00156910(unsigned char mode)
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
    func_001527B0(0);
}

int func_00156990(unsigned char *p, FTR *o)
{
    unsigned char v;

    v = *p;
    D_009B4078[(o->l220 & 12) >> 2].b8 = v;
    switch (v) {
    case 2:
        njSetBackColor(0xFFFF0000, 0xFFFF0000, 0xFFFF0000);
        break;
    case 1:
        njSetBackColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
        o->w614 = 4;
        break;
    default:
        D_009B4078[(o->l220 & 12) >> 2].b8 = 0;
        njSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
        break;
    }
    func_001527B0(0);
    func_00156450(0);
    D_009B4070[(o->l220 & 12) >> 2]++;
    return 2;
}

void func_00156A90(unsigned int id, char mode)
{
    unsigned short v;

    switch (mode) {
    case 0:
        v = func_0018AE50(id);
        v |= 8;
        func_0018AEA0(id, v);
        v = func_0018ADE0(id);
        v |= 4;
        func_0018AE10(id, v);
        break;
    case 1:
        v = func_0018AE50(id);
        v |= 16;
        func_0018AEA0(id, v);
        v = func_0018ADE0(id);
        v &= 0xFFFB;
        func_0018AE10(id, v);
        break;
    case 2:
        v = func_0018AE50(id);
        v |= 128;
        func_0018AEA0(id, v);
        v = func_0018ADE0(id);
        v |= 128;
        func_0018AE10(id, v);
        break;
    case 3:
        v = func_0018AE50(id);
        v |= 256;
        func_0018AEA0(id, v);
        v = func_0018ADE0(id);
        v |= 256;
        func_0018AE10(id, v);
        break;
    default:
        break;
    }
}

int func_00156BE0(unsigned char *p, FTR *o)
{
    int u8;
    char pl;
    char tm;
    int u0;

    pl = (o->l220 & 12) >> 2;
    tm = (o->l220 & 48) >> 4;
    func_00156A90(o->l220, *p);
    return 2;
}

int func_00156C10(unsigned char *p, FTR *o)
{
    int u8;
    char pl;
    char tm;
    int u0;

    pl = (o->l220 & 12) >> 2;
    tm = (o->l220 & 48) >> 4;
    func_00156A90(o->l220, *p);
    return 2;
}

int func_00156C40(unsigned char *p, FTR *o)
{
    o->w614 = *p;
    return 2;
}

int func_00156C50(unsigned char *p, FTR *o)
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
        if (D_009B4070[(o->l220 & 12) >> 2] == 0) {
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
        if ((short)o->w614 <= 0) {
            return 2;
        }
    } else {
        o->w614 = 180;
    }
    return 128;
}

int func_00156D20(unsigned char *p, FTR *o)
{
    int u0[3];

    o->w614--;
    if ((short)o->w614 < 0) {
        return 1;
    }
    return 128;
}

int func_00156D50(unsigned char *p, FTR *o)
{
    unsigned char c;
    TASK *t;
    TASK *n;
    FTR *w;
    FTR *h;

    t = o->hold->task;
    h = t->work;
    if (o->hold != D_009B4078[(h->l220 & 12) >> 2].hold) {
        o->w1504 |= 0x8000;
        return 1;
    } else if (o->b247 != h->w658 - 1) {
        D_009B4078[(h->l220 & 12) >> 2].hold = 0;
        return 1;
    } else if (o->mot.l8 & 0x49200) {
        return 128;
    }
    o->w614--;
    if (o->w614 == 0) {
        n = func_00164AA0(0, 0, func_0015C600, 0, 0, 0);
        if (n) {
            w = n->work;
            c = o->mot.w12;
            func_0015EF60(c, &w->mot);
            w->l220 = h->l220 & 63;
            w->l220 |= 0x10000;
            w->script = D_0035E8C0;
            w->b664 = o->b664;
            w->x = h->x + (unsigned char)(njRandom() * 80.0f) - 40;
            w->y = h->y - (unsigned char)(njRandom() * 60.0f) - 40;
            w->w242 = 0xFFFF;
            w->w1504 = 0;
            o->w614 = (unsigned short)(njRandom() * 16.0f) + 1;
        }
    }
    return 128;
}

int func_00156FC0(unsigned char *p, FTR *o)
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
    f = &((FLASHES *)D_009B4070)->e[(o->l220 & 12) >> 2].f4;
    if (v) {
        *f += v / 100.0f;
        if (!(*f < 1.0f)) {
            *f = 1.0f;
            if (D_009BD9C0 < *f) {
                D_009BD9C0 = *f;
            }
            return 3;
        }
    }
    if (D_009BD9C0 < *f) {
        D_009BD9C0 = *f;
    }
    return 128;
}

int func_00157120(unsigned char *p, FTR *o)
{
    int i;
    unsigned short w;
    int u12;
    TASK *t;
    FTR *h;
    FTR *x;

    t = o->hold->task;
    h = t->work;
    w = p[1] << 8;
    w |= p[0];
    if (w & 4096) {
        func_001732C0(func_00189E10((h->l220 & 12) >> 2), 6);
    }
    for (i = 0; i < 16; i++) {
        if (w & (1 << i)) {
            switch (i) {
            case 0:
                if (func_001601A0(&o->mot)) {
                    return 3;
                }
                break;
            case 1:
                if (func_001601A0(&o->mot)) {
                    D_009B4078[(h->l220 & 12) >> 2].l24 = 0;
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
                x = func_0018A040((h->l220 & 12) >> 2);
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
                if (!D_009BDA60[0]) {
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
                func_00164740(o, h);
                break;
            case 10:
                x = o->l1304;
                func_00164740(o, x);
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
                o->x = camera_ptr.x0 + o->w1516;
                o->y = camera_ptr.y0 + o->w1518;
                break;
            case 12:
                x = o->l1304;
                if (((PMEMB *)teams)[(x->l220 & 12) >> 2].b40[0] == (x->l220 & 48) >> 4) {
                    func_00173260((x->l220 & 12) >> 2, 6);
                }
                break;
            }
        }
    }
    return 128;
}

int func_00157460(unsigned char *p, FTR *o)
{
    TASK *t;
    FTR *f;
    short d;
    int i;
    int j;
    PTASK *q;

    for (i = 0, q = (PTASK *)teams; i < 4; i++, q++) {
        for (j = 0; j < 3; j++) {
            t = q->t[j];
            if (t) {
                f = t->work;
                f->x -= D_009BDB40;
                f->w10 = f->x;
            }
        }
    }
    if (njAbs(o->w1516) >= 8.0f) {
        d = o->w1516 / njAbs(o->w1516) * 8.0f;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                t = ((PTASK *)teams)[i].t[j];
                if (t) {
                    f = t->work;
                    f->x -= d;
                    f->w10 = f->x;
                }
            }
        }
        D_009BDB30_2 = -400;
        D_009BDB32 = 400;
        o->w1516 -= d;
    } else {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                t = ((PTASK *)teams)[i].t[j];
                if (t) {
                    f = t->work;
                    f->x -= o->w1516;
                    f->w10 = f->x;
                }
            }
        }
        D_009BDB40 = 0;
        D_009BDB30_2 = -400;
        D_009BDB32 = 400;
        o->w1516 = 0;
        return 1;
    }
    return 128;
}

/* a fighter held falls below the screen: another comes in from the top */
int func_00157660(unsigned char *p, FTR *o)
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
    if (o->y < camera_ptr.y0 - 256) {
        n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
        if (n) {
            w = n->work;
            w->w234 = 49;
            func_00305010(w->x156, D_003636E8, func_0018DA90(49));
            func_0015EF60(o->mot.w12, &w->mot);
            w->l220 = h->l220 & 63;
            w->l220 |= 0x10000;
            w->script = D_0035EBB8;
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
            w->z = func_0012F9C0(w->l220, w->b8);
            w->mot.l8 |= 1024;
            w->w614 = o->w614 + 1;
        }
        return 1;
    }
    return 128;
}

int func_001577F0(unsigned char *p, FTR *o)
{
    TASK *t;
    FTR *h;
    TASK *n;
    FTR *w;

    t = o->hold->task;
    h = t->work;
    o->mot.l8 &= ~1024;
    if (!(h->l1168 & 8192) || (unsigned short)o->w614-- == 0) {
        func_001527B0(1);
        return 1;
    }
    if (o->y > camera_ptr.y0 + 736) {
        n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
        if (n) {
            w = n->work;
            w->w234 = 49;
            func_00305010(w->x156, D_003636E8, func_0018DA90(49));
            func_0015EF60(o->mot.w12, &w->mot);
            w->l220 = h->l220 & 63;
            w->l220 |= 0x10000;
            w->script = D_0035EBC0;
            w->b140 = h->b140;
            w->x = o->x;
            w->y = o->y - 1024;
            w->l72 = o->l72;
            w->l76 = o->l76;
            w->w242 = 0xFFFF;
            w->w1504 = 0;
            w->b8 = 10;
            w->z = func_0012F9C0(w->l220, w->b8);
            w->mot.l8 |= 1024;
            w->w614 = o->w614 + 1;
        }
        return 1;
    }
    return 128;
}

int func_00157970(char a, int b, int c)
{
    return 0;
}

TASK *func_00157980(char mode, TASK *t, unsigned char *p)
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
    int i;
    char pl;
    int x;

    f = 0;
    o2 = 0;
    if (t) {
        f = t->work;
        o2 = func_0018A010(f->l220);
        pl = (f->l220 & 12) >> 2;
        f->l1440 = -1;
        if (f->b1436 & 1) {
            for (i = 0; i < f->b1448; i++) {
                func_0015C870(f->q1452[i].code, (void *)f->q1452[i].a, f->q1452[i].b, f->q1452[i].c);
            }
        }
        func_0015C870(261, (void *)func_00189F20(f->l220), 0);
    }
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n) {
        w = n->work;
        x0 = GET16(p);
        y0 = GET16(p);
        b15 = GET8(p);
        b13 = GET8(p);
        b14 = GET8(p);
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        switch (D_009BDB57[(f->l220 & 12) >> 2].b0 % 4) {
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
                func_0015EF60(2, &w->mot);
            } else {
                func_0015EF60((b15 & 3), &w->mot);
            }
            x = 269;
            D_009B4078[(f->l220 & 12) >> 2].l16 = 274;
            func_0015C870(262, t, (unsigned short)x >> 16, (unsigned short)x);
            break;
        case 4:
            func_0015EF60(8, &w->mot);
            x = 270;
            D_009B4078[(f->l220 & 12) >> 2].l16 = 271;
            func_0015C870(262, t, (unsigned short)x >> 16, (unsigned short)x);
            break;
        default:
            switch (b13) {
            case 1:
            if ((b15 & 3) == 3) {
                func_0015EF60(6, &w->mot);
            } else {
                func_0015EF60((b15 & 3) + 4, &w->mot);
            }
            func_0015C870(259, t, x0, y0, b15);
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
            D_009B4078[(f->l220 & 12) >> 2].l16 = 271;
            func_0015C870(262, t, (unsigned short)x >> 16, (unsigned short)x);
            break;
            case 3:
            if ((b15 & 3) == 3) {
                func_0015EF60(2, &w->mot);
            } else {
                func_0015EF60((b15 & 3), &w->mot);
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
            D_009B4078[(f->l220 & 12) >> 2].l16 = 271;
            func_0015C870(262, t, (unsigned short)x >> 16, (unsigned short)x);
            break;
            case 0:
            case 2:
            case 4:
            if ((b15 & 3) == 3) {
                func_0015EF60(2, &w->mot);
            } else {
                func_0015EF60((b15 & 3), &w->mot);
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
            D_009B4078[(f->l220 & 12) >> 2].l16 = 271;
            func_0015C870(262, t, (unsigned short)x >> 16, (unsigned short)x);
            break;
            }
            break;
        }
        w->x = x0;
        w->y = y0;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x40000;
        w->script = D_0035E918;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    return n;
}

TASK *func_00157F40(char mode, TASK *t, unsigned char *p)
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
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n) {
        w = n->work;
        x0 = GET16(p);
        y0 = GET16(p);
        b3 = GET8(p);
        b2 = GET8(p);
        switch (b2) {
        case 1:
            func_0015EF60(72, &w->mot);
            func_0014E3F0(309, 0);
            if (D_009B4078[(f->l220 & 12) >> 2].task) {
                h = D_009B4078[(f->l220 & 12) >> 2].task->work;
                if (h->w1546 & 256) {
                    if ((h->w1546 & 255) == 1) {
                        h->w1504 |= 0x8000;
                    }
                }
                D_009B4078[(f->l220 & 12) >> 2].task = 0;
            }
            break;
        default:
            if ((b3 & 3) == 3) {
                func_0015EF60(17, &w->mot);
            } else {
                func_0015EF60((b3 & 3) + 15, &w->mot);
            }
            if (f->w234 == 28) {
                func_0014E3F0(769, f);
            } else {
                switch (b3) {
                case 0:
                    func_0014E3F0(286, 0);
                    break;
                case 1:
                    func_0014E3F0(286, 0);
                    break;
                case 2:
                    func_0014E3F0(287, 0);
                    break;
                case 3:
                    func_0014E3F0(287, 0);
                    break;
                case 4:
                    func_0014E3F0(286, 0);
                    break;
                case 5:
                    func_0014E3F0(286, 0);
                    break;
                case 6:
                    func_0014E3F0(287, 0);
                    break;
                case 7:
                    func_0014E3F0(287, 0);
                    break;
                }
            }
        }
        w->x = x0;
        w->y = y0;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x40000;
        w->script = D_0035E920;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    D_009B4078[(f->l220 & 12) >> 2].task = n;
    return n;
}

TASK *func_00158220(char mode, TASK *t, unsigned char *p)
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
    n = func_00164AA0(t, 0, func_0015C6F0, 0, 0, 0);
    if (n) {
        if (D_009B4078[(f->l220 & 12) >> 2].hold) {
            h = D_009B4078[(f->l220 & 12) >> 2].hold->work;
            if (h->w1546 & 256) {
                if ((h->w1546 & 255) == 2) {
                    h->w1504 |= 0x8000;
                }
            }
            D_009B4078[(f->l220 & 12) >> 2].hold = 0;
        }
        w = n->work;
        w->w614 = (unsigned short)(njRandom() * 4.0f) + 1;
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
        w->script = D_0035E928;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    D_009B4078[(f->l220 & 12) >> 2].hold = (struct HOLD *)n;
    return n;
}

TASK *func_00158480(char mode, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    unsigned char b3;

    if (D_0092F364 & 1) {
        f = t->work;
        x0 = GET16(p);
        y0 = GET16(p);
        b3 = GET8(p);
        n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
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
            func_0015EF60(v, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x40000;
        w->script = D_0035E930;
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

int func_001585B0(char mode, TASK *t, unsigned char *p)
{
    FTR *f;
    short hi;
    short lo;
    int v;

    f = t->work;
    hi = GET16(p);
    lo = GET16(p);
    v = (hi << 16) + lo;
    f->l1440 = v;
    return 0;
}

void func_001585D0(TASK *t)
{
    FTR *o;
    FTR *f;

    f = t->work;
    o = func_00189FE0(f->l220);
    if (o->mot.l8 & 16) {
        o->b1436 &= ~24;
        func_00164B80(t);
    }
}

TASK *func_00158620(char mode, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;

    f = t->work;
    if (!(f->b1436 & 16)) {
        n = func_00164AA0(t, 0, func_001585D0, 0, 0, 0);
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

void func_001586B0(TASK *t)
{
    FTR *o;
    FTR *f;

    f = t->work;
    o = func_0018A010(f->l220);
    if (o->b1264 & 128) {
        func_0014E3F0(D_009B4078[(f->l220 & 12) >> 2].l16, o);
        switch ((unsigned char)D_009B4078[(f->l220 & 12) >> 2].l16) {
        case 15:
            func_0014E3F0(272, o);
            break;
        case 18:
            func_0014E3F0(275, o);
            break;
        }
    } else if (f->l1440 == -1) {
        func_0014E3F0(D_009B4078[(f->l220 & 12) >> 2].l12, o);
    } else {
        func_0014E3F0(f->l1440, func_00189FE0(f->l220));
    }
    func_00164B80(t);
}

TASK *func_00158800(char mode, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;
    short hi;
    short lo;
    int v;

    f = t->work;
    hi = GET16(p);
    lo = GET16(p);
    v = (hi << 16) + lo;
    n = func_00164AA0(t, 0, func_001586B0, 0, 0, 0);
    if (n) {
        w = n->work;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        D_009B4078[(w->l220 & 12) >> 2].l12 = v;
        w->l1440 = f->l1440;
    }
    return n;
}

int func_001588B0(char mode, TASK *t, unsigned char *p)
{
    FTR *f;
    short hi;
    short lo;
    int v;

    f = t->work;
    hi = GET16(p);
    lo = GET16(p);
    v = (hi << 16) + lo;
    func_0014E3F0(v, f);
    return 0;
}

TASK *func_001588E0(unsigned char k, TASK *t, unsigned char *p)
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
    int x;

    f = t->work;
    o2 = func_0018A010(f->l220);
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!func_001563D0(f, &x0, &y0)) {
        return 0;
    }
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n) {
        w = n->work;
        sel = (f->mot.b22 & 112) >> 4;
        switch (sel) {
        case 0:
            func_0015EF60(k % 3, &w->mot);
            if (k == 3) {
                func_0015EF60(2, &w->mot);
            } else {
                func_0015EF60(k % 3, &w->mot);
            }
            break;
        case 1:
            func_0015EF60(k % 3, &w->mot);
            if (k == 3) {
                func_0015EF60(6, &w->mot);
            } else {
                func_0015EF60(k % 3 + 4, &w->mot);
            }
            break;
        case 2:
            func_0015EF60(k % 3, &w->mot);
            if (k == 3) {
                func_0015EF60(2, &w->mot);
            } else {
                func_0015EF60(k % 3, &w->mot);
            }
            break;
        case 3:
            func_0015EF60(k % 3, &w->mot);
            if (k == 3) {
                func_0015EF60(2, &w->mot);
            } else {
                func_0015EF60(k % 3, &w->mot);
            }
            break;
        }
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = D_0035E960;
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
                    D_009B4078[(f->l220 & 12) >> 2].l16 = 271;
                    func_0015C870(262, t, (unsigned short)x >> 16, (unsigned short)x);
                    break;
                case 1:
                    x = 266;
                    D_009B4078[(f->l220 & 12) >> 2].l16 = 271;
                    func_0015C870(262, t, (unsigned short)x >> 16, (unsigned short)x);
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
                    D_009B4078[(f->l220 & 12) >> 2].l16 = 271;
                    func_0015C870(262, t, (unsigned short)x >> 16, (unsigned short)x);
                    break;
                case 1:
                    x = 267;
                    D_009B4078[(f->l220 & 12) >> 2].l16 = 271;
                    func_0015C870(262, t, (unsigned short)x >> 16, (unsigned short)x);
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
                    D_009B4078[(f->l220 & 12) >> 2].l16 = 271;
                    func_0015C870(262, t, (unsigned short)x >> 16, (unsigned short)x);
                    break;
                case 1:
                    x = 267;
                    D_009B4078[(f->l220 & 12) >> 2].l16 = 271;
                    func_0015C870(262, t, (unsigned short)x >> 16, (unsigned short)x);
                    break;
                }
                break;
            default:
                break;
            }
        }
        if (k > 5) {
            func_0015C870(50, t, 0, 0);
        }
    }
    func_0015C820(n, sx, sy);
    return n;
}

TASK *func_00158E30(unsigned char k, TASK *t, unsigned char *p)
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
    if (!func_001563D0(f, &x0, &y0)) {
        return 0;
    }
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n) {
        w = n->work;
        func_0015EF60(10, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = D_0035E968;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    func_0015C820(n, sx, sy);
    return n;
}

int func_00158F60(unsigned char k, TASK *t, unsigned char *p)
{
    int i;
    FTR *f;

    if (t) {
        f = t->work;
        for (i = 0; i < 4; i++) {
            f->hb[i].b5 |= 8;
        }
    }
    return 0;
}

int func_00158FB0(unsigned char k, TASK *t, unsigned char *p)
{
    int i;
    FTR *f;

    if (t) {
        f = t->work;
        for (i = 0; i < 4; i++) {
            f->hb[i].b5 |= 16;
        }
        D_009B4078[func_00189E10((f->l220 & 12) >> 2)].task = 0;
    }
    return 0;
}

TASK *func_00159030(unsigned char k, TASK *t, unsigned char *p)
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
    if (!func_001563D0(f, &x0, &y0)) {
        return 0;
    }
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n) {
        w = n->work;
        func_0015EF60(k - 2, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = D_0035E970;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        if (!(f->b1436 & 4)) {
            func_0014E3F0((k + 11) | 256, 0);
        }
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    func_0015C820(n, sx, sy);
    return n;
}

TASK *func_00159190(unsigned char k, TASK *t, unsigned char *p)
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
    if (!func_001563D0(f, &x0, &y0)) {
        return 0;
    }
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n) {
        w = n->work;
        func_0015EF60((k - 16) % 3 + 15, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = D_0035E978;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        if (!(f->b1436 & 4)) {
            switch (k) {
            case 19:
                func_0014E3F0(286, 0);
                break;
            case 20:
                func_0014E3F0(287, 0);
                break;
            case 21:
                func_0014E3F0(287, 0);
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
    func_0015C820(n, sx, sy);
    return n;
}

int func_00159350(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;

    f = t->work;
    func_00152840(k - 22);
    if (!(f->b1436 & 4)) {
    }
    return 0;
}

TASK *func_00159380(unsigned char k, TASK *t, unsigned char *p)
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
    if (!func_001563D0(f, &x0, &y0)) {
        return 0;
    }
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n) {
        w = n->work;
        v = k + -6;
        func_0015EF60(v, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = D_0035E980;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    func_0015C820(n, sx, sy);
    return n;
}

TASK *func_001594C0(unsigned char k, TASK *t, unsigned char *p)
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
    if (!func_001563D0(f, &x0, &y0)) {
        return 0;
    }
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n) {
        w = n->work;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = D_0035E988;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        switch (k) {
        case 28:
            if (!(f->b1436 & 4)) {
                func_0014E3F0(1288, f);
            }
        case 27:
            v = 22;
            break;
        case 30:
            if (!(f->b1436 & 4)) {
                func_0014E3F0(1288, f);
            }
        case 29:
            v = 23;
            break;
        }
    }
    func_0015EF60(v, &w->mot);
    w->x = x0;
    w->y = y0;
    w->b8 = 10;
    w->z = func_0012F9C0(w->l220, w->b8);
    w->w242 = 0xFFFF;
    w->w1504 = 0;
    if (k >= 29) {
        n2 = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
        if (n2) {
            w = n2->work;
            v = 24;
            func_0015EF60(v, &w->mot);
            w->l220 = f->l220 & 63;
            w->l220 |= 0x10000;
            w->script = D_0035E988;
            w->b140 &= ~2;
            w->b140 |= f->b140 & 2;
            w->x = x0;
            w->y = y0;
            w->b8 = 9;
            w->z = func_0012F9C0(w->l220, w->b8);
            w->w242 = 0xFFFF;
            w->w1504 = 0;
        } else {
            func_00164B80(n);
            n = 0;
        }
    }
    func_0015C820(n, sx, sy);
    func_0015C820(n2, sx, sy);
    return n;
}

TASK *func_00159790(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    if (D_0092F364 & 1) {
        f = t->work;
        x0 = GET16(p);
        y0 = GET16(p);
        sx = x0;
        sy = y0;
        if (!func_001563D0(f, &x0, &y0)) {
            return 0;
        }
        n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
        if (n) {
            w = n->work;
            switch (k) {
            case 31:
            case 32:
            case 33:
                v = k + -5;
                break;
            case 34:
            case 35:
            case 36:
                v = k + -8;
                break;
            case 37:
            case 38:
                v = k + 4;
            }
            func_0015EF60(v, &w->mot);
            w->l220 = f->l220 & 63;
            w->l220 |= 0x10000;
            w->script = D_0035E990;
            w->b140 &= ~2;
            w->b140 |= f->b140 & 2;
            w->x = x0;
            w->y = y0;
            w->w242 = 0xFFFF;
            w->w1504 = 0;
        }
        func_0015C820(n, sx, sy);
        return n;
    }
    return 0;
}

TASK *func_00159930(unsigned char k, TASK *t, unsigned char *p)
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
    if (!func_001563D0(f, &x0, &y0)) {
        return 0;
    }
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n) {
        w = n->work;
        v = k - 7;
        func_0015EF60(v, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = D_0035E998;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    func_0015C820(n, sx, sy);
    return n;
}

TASK *func_00159A70(unsigned char k, TASK *t, unsigned char *p)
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
    if (!func_001563D0(f, &x0, &y0)) {
        return 0;
    }
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n) {
        w = n->work;
        switch (k) {
        case 41:
        case 42:
        case 43:
            v = k + -6;
            break;
        case 78:
        case 79:
        case 80:
            w->b664 += 3;
            v = k + -43;
            break;
        case 81:
            w->b664 += 3;
        default:
            v = 39;
            break;
        }
        func_0015EF60(v, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = D_0035E9A0;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        if (!(f->b1436 & 4)) {
            func_0014E3F0(276, 0);
        }
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    func_0015C820(n, sx, sy);
    return n;
}

TASK *func_00159C50(unsigned char k, TASK *t, unsigned char *p)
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
    if (!func_001563D0(f, &x0, &y0)) {
        return 0;
    }
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n) {
        w = n->work;
        if (k < 82) {
            v = k - 4;
        } else {
            w->b664 += 3;
            v = k - 41;
        }
        func_0015EF60(v, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = D_0035E9A8;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    func_0015C820(n, sx, sy);
    return n;
}

TASK *func_00159DB0(unsigned char k, TASK *t, unsigned char *p)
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
    if (!func_001563D0(f, &x0, &y0)) {
        return 0;
    }
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n) {
        w = n->work;
        v = k - 3;
        func_0015EF60(v, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = D_0035E9B0;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    func_0015C820(n, sx, sy);
    return n;
}

TASK *func_00159EF0(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;

    if (D_0092F364 & 2) {
        f = t->work;
        n = func_00164AA0(t, 0, func_0015C6F0, 0, 0, 0);
        if (n) {
            w = n->work;
            w->l220 = f->l220 & 63;
            w->l220 |= 0x10000;
            w->script = D_0035E9B8;
            w->w242 = 0xFFFF;
            w->w1504 = 0;
            func_00156910(1);
            w->w614 = 4;
        }
        return n;
    }
    return 0;
}

TASK *func_00159FA0(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short c;

    f = t->work;
    c = GET16(p);
    c /= 2;
    n = func_00164AA0(t, 0, func_0015C6F0, 0, 0, 0);
    if (n) {
        w = n->work;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        switch (k) {
        case 51:
            w->script = D_0035E9C0;
            func_00156910(0);
            break;
        case 52:
            w->script = D_0035E9C8;
            break;
        case 53:
            w->script = D_0035E9D0;
            break;
        case 54:
            f = t->work;
            w->script = D_0035E9D0;
            func_0015C870(53, (void *)func_00189F60_2(f->l220), c, 0);
            break;
        case 55:
            w->script = D_0035E9D8;
            break;
        default:
            w->script = D_0035E9C8;
            break;
        }
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->w614 = c;
    }
    return n;
}

TASK *func_0015A150(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    int u12;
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
    if (!func_001563D0(f, &x0, &y0)) {
        return 0;
    }
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n) {
        w = n->work;
        func_0015EF60((k - 56) * 2 + 63, &w->mot);
        w->script = D_0035E9E0;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->x = x0;
        w->y = y0;
        w->b8 = 9;
        w->z = func_0012F9C0(w->l220, w->b8);
    } else {
        return 0;
    }
    func_0015C820(n, sx, sy);
    return n;
}

/* two pictures one over the other, thrown from a place given in the script */
TASK *func_0015A2B0(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n1;
    TASK *n2;
    FTR *f;
    int u16;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;
    int u0;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!func_001563D0(f, &x0, &y0)) {
        return 0;
    }
    n1 = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n1) {
        w = n1->work;
        if (k == 74) {
            func_0015EF60(67, &w->mot);
        } else {
            w->w234 = 49;
            func_00305010(w->x156, D_003636E8, func_0018DA90(49));
            func_0015EF60((k + -58) * 3, &w->mot);
        }
        w->script = D_0035E9E8;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->x = x0;
        w->y = y0;
        w->b8 = 10;
        w->z = func_0012F9C0(w->l220, w->b8);
    } else {
        return 0;
    }
    n2 = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n2) {
        w = n2->work;
        if (k == 74) {
            func_0015EF60(68, &w->mot);
        } else {
            w->w234 = 49;
            func_00305010(w->x156, D_003636E8, func_0018DA90(49));
            func_0015EF60((k + -58) * 3 + 1, &w->mot);
        }
        w->script = D_0035E9E8;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->x = x0;
        w->y = y0;
        w->b8 = 9;
        w->z = func_0012F9C0(w->l220, w->b8);
        func_00156910(0);
    } else {
        func_00164B80(n1);
        return 0;
    }
    if (!(f->b1436 & 4)) {
        func_0014E3F0((k - 23) | 256, 0);
    }
    func_0015C820(n1, sx, sy);
    func_0015C820(n2, sx, sy);
    return n1;
}

TASK *func_0015A5A0(unsigned char k, TASK *t, unsigned char *p)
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
    if (!func_001563D0(f, &x0, &y0)) {
        return 0;
    }
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n) {
        w = n->work;
        v = k - 6;
        func_0015EF60(v, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        switch (k) {
        case 60:
            w->script = D_0035E9F8;
            break;
        default:
            w->script = D_0035EA00;
            break;
        }
        w->x = x0;
        w->y = 672;
        w->b8 = 10;
        w->z = func_0012F9C0(w->l220, w->b8);
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    return n;
}

TASK *func_0015A6F0(unsigned char k, TASK *t, unsigned char *p)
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
    sx = x0;
    y0 = GET16(p);
    sy = y0;
    if (!func_001563D0(f, &x0, &y0)) {
        return 0;
    }
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n) {
        w = n->work;
        v = k - 4;
        if (f->l220 & 512) {
            v += 2;
        } else if ((f->l220 & 12) >> 2) {
            v += 1;
        }
        func_0015EF60(v, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = D_0035EA08;
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    func_0015C820(n, sx, sy);
    return n;
}

int func_0015A850(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;

    f = t->work;
    D_009BDB57[(f->l220 & 12) >> 2].b0++;
    return 0;
}

TASK *func_0015A8A0(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;

    f = t->work;
    n = func_00164AA0(t, 0, func_0015C6F0, 0, 0, 0);
    if (n) {
        w = n->work;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = D_0035EA10;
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

void func_0015A960(unsigned char k, TASK *t, unsigned char *p)
{
}

TASK *func_0015A970(unsigned char k, TASK *t, unsigned char *p)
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
    sx = x0;
    y0 = GET16(p);
    sy = y0;
    if (!func_001563D0(f, &x0, &y0)) {
        return 0;
    }
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n) {
        w = n->work;
        v = (k - 75) * 2 + 70;
        func_0015EF60(v, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = D_0035EA18;
        w->b140 &= ~2;
        w->b140 |= f->b140 & 2;
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    func_0015C820(n, sx, sy);
    return n;
}

int func_0015AAC0(unsigned char k, TASK *t, unsigned char *p)
{
    int i;
    FTR *f;

    if (t) {
        f = t->work;
        for (i = 0; i < 4; i++) {
            f->hb[i].b5 |= 128;
        }
    }
    return 0;
}

TASK *func_0015AB10(unsigned char k, TASK *t, unsigned char *p)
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
    a = func_0018A010(b->l220);
    x = GET16(p);
    y = GET16(p);
    func_0012EFA0(a->x652, 1, y + 2);
    func_0015C870(258, (void *)func_00189F20(a->l220), y);
    return n;
}

short func_0015AB90(unsigned char k, TASK *t, unsigned char *p)
{
    unsigned int v;
    FTR *a;
    FTR *b;
    unsigned short u12;

    a = t->work;
    if (!a) {
        return 0;
    }
    b = t->work;
    a = func_0018A010(b->l220);
    v = GET16(p);
    v = v + 1;
    b->w1272 = v;
    b->w1270 = 8;
    return 0;
}

typedef struct { short w0; char turn; char b3; } TURN;
extern TURN D_009BDB4C_2;
int func_0015ABF0(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    f = t->work;
    D_0092EF50 = (*(((p) += 8) - 8));
    D_0092EF50 >>= 1;
    D_0092EF50 &= 3;
    if (f->b140 & 2) {
        D_0092EF50 = 4 - D_0092EF50;
        D_0092EF50 &= 3;
    }
    D_009BDB4C_2.turn = (*(short *)(((p) += 8) - 8));
    D_009BDB4C_2.turn /= 2;
    D_009BDB4C_2.turn &= 3;
    D_009BDC9C[(f->l220 & 12) >> 2].m[(f->l220 & 48) >> 4].b24 = 5;
    func_0015C870(51, t, 60, 0);
    return 0;
}

int func_0015ACE0(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    short v;

    v = GET16(p) / 2;
    f = t->work;
    switch (v) {
    case 0:
        D_009B4510 = -f->x + 768;
        break;
    case 1:
        if (f->b140 & 2) {
            D_009B4510 = -f->x + 1504;
        } else {
            D_009B4510 = -f->x + 32;
        }
        break;
    case 2:
        if (f->b140 & 2) {
            D_009B4510 = -f->x + 32;
        } else {
            D_009B4510 = -f->x + 1504;
        }
        break;
    }
    D_009B4508 = 0;
    return 0;
}

TASK *func_0015ADC0(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;
    short x0;
    short y0;
    short sx;
    short sy;

    x0 = GET16(p);
    f = t->work;
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    n = func_00164AA0(t, 0, func_0015C600, x0, y0, f);
    if (n) {
        w = n->work;
        func_0015EF60(240, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 4096;
        w->script = D_0035EBA0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 9;
        w->z = func_0012F9C0(w->l220, w->b8);
        func_0015C820(n, sx, sy);
        return n;
    }
    return 0;
}

TASK *func_0015AEA0(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;
    short x0;
    short y0;
    short sx;
    short sy;

    x0 = GET16(p);
    f = t->work;
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    n = func_00164AA0(t, 0, func_0015C600, x0, y0, f);
    if (n) {
        w = n->work;
        func_0015EF60(257, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 4096;
        w->script = D_0035EBA8;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 9;
        w->z = func_0012F9C0(w->l220, w->b8);
        func_0015C820(n, sx, sy);
        return n;
    }
    return 0;
}

TASK *func_0015AF80(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;
    short x0;
    short y0;
    short sx;
    short sy;

    x0 = GET16(p);
    f = t->work;
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    n = func_00164AA0(t, 0, func_0015C600, x0, y0, f);
    if (n) {
        w = n->work;
        func_0015EF60(256, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 4096;
        w->script = D_0035EBB0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 9;
        w->z = func_0012F9C0(w->l220, w->b8);
        func_0015C820(n, sx, sy);
        return n;
    }
    return 0;
}

TASK *func_0015B060(unsigned char k, TASK *t, unsigned char *p)
{
    int i;
    int j;
    TASK *n[4];
    FTR *f;
    FTR *w;
    short x;
    short y;

    f = t->work;
    x = camera_ptr.x0 + 320;
    y = camera_ptr.y0 + 230;
    for (i = 0; i < 4; i++) {
        n[i] = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
        if (n[i]) {
            w = n[i]->work;
            w->w234 = 49;
            func_00305010(w->x156, D_003636E8, func_0018DA90(49));
            func_0015EF60(k + 6, &w->mot);
            w->l220 = f->l220 & 63;
            w->l220 |= 0x10000;
            w->script = D_0035EBB8;
            w->b140 = f->b140;
            w->x = x;
            w->y = y;
            w->w242 = 0xFFFF;
            w->w1504 = 0;
            w->b8 = 10;
            w->z = func_0012F9C0(w->l220, w->b8);
            func_00156910(0);
            w->w614 = 60;
        } else {
            for (j = i; j > 0; j--) {
                func_00164B80(n[j]);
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

TASK *func_0015B250(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    TASK *n2;
    FTR *f;
    FTR *w;
    short x;
    short y;

    f = t->work;
    x = camera_ptr.x0 + 320;
    y = camera_ptr.y0 + 230;
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n) {
        w = n->work;
        w->w234 = 49;
        func_00305010(w->x156, D_003636E8, func_0018DA90(49));
        func_0015EF60(k + 8, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = D_0035EBC0;
        w->b140 = f->b140;
        w->x = x;
        w->y = y;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 10;
        w->z = func_0012F9C0(w->l220, w->b8);
        w->w614 = 300;
    } else {
        return 0;
    }
    n2 = func_00164AA0(t, 0, func_0015C600, 0, 0, 0);
    if (n2) {
        w = n2->work;
        w->w234 = 49;
        func_00305010(w->x156, D_003636E8, func_0018DA90(49));
        func_0015EF60(k + 8, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = D_0035EBC0;
        w->b140 = f->b140;
        w->x = x;
        w->y = y - 512;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 10;
        w->z = func_0012F9C0(w->l220, w->b8);
        w->w614 = 300;
    } else {
        func_00164B80(n);
        return 0;
    }
    return n;
}

TASK *func_0015B470(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    x0 = GET16(p);
    f = t->work;
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    n = func_00164AA0(t, 0, func_0015C600, x0, y0, 0);
    if (n) {
        w = n->work;
        w->w234 = 49;
        func_00305010(w->x156, D_003636E8, func_0018DA90(49));
        func_0015EF60(k + 4, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = D_0035EBC8;
        w->b140 = f->b140;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 10;
        w->z = func_0012F9C0(w->l220, w->b8);
    } else {
        return 0;
    }
    func_0015C820(n, sx, sy);
    return n;
}

TASK *func_0015B590(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    x0 = GET16(p);
    f = t->work;
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    n = func_00164AA0(t, 0, func_0015C600, x0, y0, 0);
    if (n) {
        w = n->work;
        w->w234 = 49;
        func_00305010(w->x156, D_003636E8, func_0018DA90(49));
        func_0015EF60(k + 6, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x10000;
        w->script = D_0035EBD0;
        w->b140 = f->b140;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 10;
        w->z = func_0012F9C0(w->l220, w->b8);
    } else {
        return 0;
    }
    func_0015C820(n, sx, sy);
    return n;
}

TASK *func_0015B6B0(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    unsigned short y0;
    unsigned char sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sy = y0;
    n = func_00164AA0(t, 0, func_0015C600, x0, y0, f);
    if (n) {
        w = n->work;
        func_0015EF60(k + 146, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 4096;
        w->script = D_0035EBD8;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 9;
        w->z = func_0012F9C0(w->l220, w->b8);
        func_0015C820(n, (x0), sy);
        return n;
    }
    return 0;
}

TASK *func_0015B7A0(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;
    short x0;
    short y0;
    short sx;
    short sy;

    x0 = GET16(p);
    f = t->work;
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    n = func_00164AA0(t, 0, func_0015C600, x0, y0, f);
    if (n) {
        w = n->work;
        func_0015EF60(208, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 4096;
        w->script = D_0035EBE0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 9;
        w->z = func_0012F9C0(w->l220, w->b8);
        func_0015C820(n, sx, sy);
        return n;
    }
    return 0;
}

TASK *func_0015B880(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned short m;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    sx = x0;
    y0 = GET16(p);
    sy = y0;
    if (!func_001563D0(f, &x0, &y0)) {
        return 0;
    }
    n = func_00164AA0(t, 0, func_0015C600, sx, sy, f);
    if (n) {
        w = n->work;
        m = k + 202;
        func_0015EF60(m, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 4096;
        switch (k) {
        case 1:
            w->script = D_0035EBF0;
            break;
        case 0:
        case 2:
        default:
            w->script = D_0035EBE8;
            break;
        }
        w->x = x0;
        w->y = y0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    func_0015C820(n, sx, sy);
    return n;
}

TASK *func_0015B9D0(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x;
    short y;

    f = t->work;
    x = camera_ptr.x0 + 320;
    y = camera_ptr.y0 + 424;
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, f);
    if (n) {
        w = n->work;
        func_0015EF60(170, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 4096;
        w->script = D_0035EBF8;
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
        w->z = func_0012F9C0(w->l220, w->b8);
    }
    D_009B4078[(f->l220 & 12) >> 2].t28 = n;
    return n;
}

int func_0015BB20(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *h;

    f = t->work;
    if (D_009B4078[(f->l220 & 12) >> 2].t28) {
        h = D_009B4078[(f->l220 & 12) >> 2].t28->work;
        h->w1504 |= 0x8000;
        func_001527B0(1);
        func_00156450(1);
        D_009B4070[(f->l220 & 12) >> 2] = 0;
        D_009B4078[(f->l220 & 12) >> 2].b0 = 0;
        D_009B4078[(f->l220 & 12) >> 2].f4 = 0.0f;
        D_009B4078[(f->l220 & 12) >> 2].t28 = 0;
    }
    return 0;
}

TASK *func_0015BC30(unsigned short k, TASK *t, unsigned char *p)
{
    FTR *w;
    TASK *n;
    short x0;
    FTR *f;
    short sx;
    short y0;
    short sy;

    f = t->work;
    f->b247 = 0;
    x0 = GET16(p);
    y0 = GET16(p);
    sy = y0;
    sx = x0;
    n = func_00164AA0(t, 0, func_0015C600, x0, y0, f);
    if (n) {
        w = n->work;
        func_0015EF60(205, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 4096;
        w->script = D_0035EC08;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->b8 = 9;
        w->z = func_0012F9C0(w->l220, w->b8);
        func_0015C820(n, sx, sy);
        return n;
    }
    return 0;
}

void func_0015C2F0(void)
{
    int i;

    D_009BD9C8 = 0;
    D_009BD9C0 = 0.0f;
    D_009B4060 = 0;
    for (i = 0; i < 32; i++) {
        D_009B3FE0[i] = 0;
    }
    D_009B4074 = 0;
    for (i = 0; i < 4; i++) {
        D_009B4070[i] = 0;
        D_009B4078[i].b0 = 0;
        D_009B4078[i].f4 = 0.0f;
        D_009B4078[i].b8 = 0;
        D_009B4078[i].task = 0;
        D_009B4078[i].l24 = 0;
        D_009B4078[i].t28 = 0;
        D_009B4078[i].hold = 0;
    }
}

void func_0015C450(void)
{
    int i;

    D_009BD9C8 = 0;
    D_009BD9C0 = 0.0f;
    D_009B4060 = 0;
    for (i = 0; i < 32; i++) {
        D_009B3FE0[i] = 0;
    }
    D_009B4074 = 0;
    for (i = 0; i < 4; i++) {
        D_009B4070[i] = 0;
        D_009B4078[i].b0 = 0;
        D_009B4078[i].f4 = 0.0f;
        D_009B4078[i].b8 = 0;
        D_009B4078[i].task = 0;
        D_009B4078[i].l24 = 0;
        D_009B4078[i].t28 = 0;
        D_009B4078[i].hold = 0;
    }
}

void func_0015C5C0(FTR *f);

void func_0015C5B0(FTR *f)
{
    int u;

    func_0015C5C0(f);
}

void func_0015C5C0(FTR *f)
{
    int i;

    f->b1436 &= 24;
    f->b1448 = 0;
    for (i = 0; i < 4; i++) {
        f->q1452[i].code = 255;
    }
    f->l1440 = -1;
    f->b1436 &= ~2;
    f->l1444 = 0;
}

void func_0015C600(TASK *t)
{
    unsigned char *p;
    FTR *w;
    unsigned char r;
    unsigned short c;

    w = t->work;
    p = w->script;
    func_00156520(p, w, t);
    while (1) {
        c = *p;
        if (c == 255 || (w->w1504 & 0x8000)) {
            if (w->l220 & 0x73000) {
                func_00164B80(t);
            } else {
                func_00164A20(t);
            }
            return;
        }
        r = D_0035E8D0[c](p + 1, w);
        p += r & ~128;
        if (r & 128) {
            break;
        }
    }
    func_00156590(p, w);
    w->script = p;
    return;
}

void func_0015C6F0(TASK *t)
{
    unsigned char *p;
    FTR *w;
    unsigned char r;
    unsigned short c;

    w = t->work;
    p = w->script;
    func_0015F0A0(w, t);
    while (1) {
        c = *p;
        if (c == 255) {
            if (w->l220 & 0x73000) {
                func_00164B80(t);
            } else {
                func_00164A20(t);
            }
            return;
        }
        r = D_0035E8D0[c](p + 1, w);
        p += r & ~128;
        if (r & 128) {
            break;
        }
    }
    w->script = p;
    return;
}

void func_0015C7C0(unsigned short code, TASK *t, short b, short c)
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
            w->q1452[i].a = (int)t;
            w->q1452[i].b = b;
            w->q1452[i].c = c;
            w->b1448++;
        }
    }
}

void func_0015C820(TASK *n, short x, short y)
{
    FTR *w;

    if (n) {
        w = n->work;
        if (D_009B4060 < 32) {
            D_009B3FE0[D_009B4060] = w;
            D_009B4060++;
        }
        w->w1516 = x;
        w->w1518 = y;
    }
}

TASK *func_0015C870(unsigned short code, TASK *t, ...)
{
    int u;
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
    j = k = code & 0xFF;
    hi = code & 0xFF00;
    (ap = (char *)__builtin_next_arg(t) -
          (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8));
    if (hi & 0x1000) {
        a = (*(short *)((ap += 8) - 8));
        b = (*(short *)((ap += 8) - 8));
        code &= 0xEFFF;
        func_0015C7C0(code, t, a, b);
    } else {
        switch (hi & 256) {
        case 256:
            r = D_0035E940[k](k, t, (unsigned char *)ap);
            break;
        default:
            f = t->work;
            if (k < 224) {
                if (hi & 2048) {
                    f->b1436 |= 4;
                }
                if (k < 96) {
                    r = D_0035EA20[k](k, t, (unsigned char *)ap);
                }
                f->b1436 &= ~4;
            } else {
                k -= 224;
                r = D_00360C50[f->w234][k](k, t, (unsigned char *)ap);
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
    int w;
} V4;

V4 func_0015CA40(float x, float y, float z, int w)
{
    V4 v;

    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

void func_0015CA80(unsigned char k, unsigned char *o, V4 *v)
{
    int i;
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

char func_0015CBE0(V4 *v, char a, unsigned int k, int bits)
{
    int j;
    int i;
    unsigned char b[4];
    unsigned short s[4];
    unsigned char o[4] = {0, 0, 0, 0};
    unsigned char res;

    res = 0;
    for (i = 0; i < 4; i++) {
        b[i] = bits >> (i * 8);
    }
    func_0015CA80(k, o, v);
    for (j = 0; j < 4; j++) {
        if (o[j]) {
            for (i = 0; i < 4; i++) {
                s[i] = (unsigned char)((unsigned int)v[j].w >> (i * 8));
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

void func_0015CDE0(V4 *d, V4 *s, unsigned char k)
{
    int i;
    int n0 = 0;
    int n1 = 0;
    unsigned char o[4] = {0, 0, 0, 0};
    float fa[2];
    float fb[2];
    int u;                     /* never used; the ROM's frame has it */

    switch (k) {
    case 1:
        func_0015CA80(1, o, s);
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
            d[i].y = fa[n0] - fb[n0] + fa[n0];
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
    char b72;
    char c73;
    char c74;
} TBACK;

void func_0015D110(float f, char dir);

void func_0015CF70(TASK *t)
{
    int i;
    TBACK *w;
    unsigned char r;

    if (D_009B4074) {
        w = t->work;
        for (i = 0; i < 4; i++) {
            if (w->b72) {
                w->v[i].x -= w->c64;
            } else {
                w->v[i].x += w->c64;
            }
        }
        if (w->b72) {
            r = func_0015CBE0(w->v, w->c74, 3, 0x20000000);
        } else {
            r = func_0015CBE0(w->v, w->c74, 2, 0x20000000);
        }
        if (r) {
            w->c74 *= -1;
        }
        njPushMatrixEx();
        njTranslate(0, (D_009BDB32 + D_009BDB30_2) / 2, 0, 0);
        njDrawPolygon3DExStart(1);
        njDrawPolygon3DExSetData(w->v, 4);
        njDrawPolygon3DExEnd();
        njPopMatrixEx();
        if (w->c73-- < 0) {
            func_00155CA0(t);
        }
        if (w->c73 == 5) {
            func_0015D110(w->f68, w->b72);
        }
    } else {
        D_009B4074 = 0;
        func_00155CA0(t);
    }
}

void func_0015D110(float f, char dir)
{
    TASK *n;
    TBACK *w;

    n = func_00155B50((int)func_0015CF70, "TOOL_BACK", 57, 76, 0);
    if (n) {
        w = n->work;
        w->f68 = f;
        w->c64 = 40;
        w->c73 = 800 / w->c64;
        w->c74 = -1;
        w->b72 = dir;
        switch (dir) {
        case 0:
            w->v[0] = func_0015CA40(-(w->c64 * w->c73 / 2) - 256, f - 544.0f, 2.9000001f, 255);
            w->v[1] = func_0015CA40(-(w->c64 * w->c73 / 2), f - 544.0f, 2.9000001f, 0x800000FF);
            f = 8.0f + (f - 544.0f);
            w->v[2] = func_0015CA40(-(w->c64 * w->c73 / 2) - 384, f, 2.9000001f, 255);
            w->v[3] = func_0015CA40(-(w->c64 * w->c73 / 2) - 128, f, 2.9000001f, 0x800000FF);
            break;
        case 1:
            w->v[0] = func_0015CA40(w->c64 * w->c73 / 2 + 256, f - 544.0f, 2.9000001f, 255);
            w->v[1] = func_0015CA40(w->c64 * w->c73 / 2, f - 544.0f, 2.9000001f, 0x800000FF);
            f = 8.0f + (f - 544.0f);
            w->v[2] = func_0015CA40(w->c64 * w->c73 / 2 + 384, f, 2.9000001f, 255);
            w->v[3] = func_0015CA40(w->c64 * w->c73 / 2 + 128, f, 2.9000001f, 0x800000FF);
            break;
        }
    }
}

void func_0015D550(TASK *t)
{
    V4 a[4];
    V4 b[4];
    float tab[7] = {69.0f, 133.0f, 197.0f, 260.0f, 325.0f, 389.0f, 453.0f};
    int u2;                    /* never used either */
    TBACK *w;
    unsigned char r;
    int u;                     /* never used; the ROM's frame has it */

    if (D_009B4074) {
        w = t->work;
        r = func_0015CBE0(w->v, w->c64, 1, 16);
        r = func_0015CBE0(w->v, -w->c64, 0, 16);
        if (r) {
            w->c64 *= -1;
        }
        func_0015CDE0(a, w->v, 0);
        func_0015CDE0(b, w->v, 1);
        njPushMatrixEx();
        njTranslate(0, (D_009BDB32 + D_009BDB30_2) / 2, 0, 0);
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
                func_0015D110(tab[3], w->b72);
                break;
            case 1:
                w->c74++;
                func_0015D110(tab[2], w->b72);
                func_0015D110(tab[4], w->b72);
                break;
            case 2:
                w->c74++;
                func_0015D110(tab[1], w->b72);
                func_0015D110(tab[5], w->b72);
                break;
            case 3:
                w->c74++;
                func_0015D110(tab[0], w->b72);
                func_0015D110(tab[6], w->b72);
                break;
            default:
                break;
            }
        }
    } else {
        D_009B4074 = 0;
        func_00155CA0(t);
    }
}

void func_0015D790(FTR *f)
{
    TASK *n;
    TBACK *w;
    if (D_009B4070[4]) {
        return;
    }
    n = func_00155B50((int)func_0015D550, "TOOL_BACK", 57, 76, 0);
    if (!n) {
        return;
    }
    func_0015C870(51, (void *)func_00189F20(f->l220), 0, 0);
    D_009B4070[(f->l220 & 12) >> 2] += 4;
    D_009B4070[4] = 1;
    w = n->work;
    w->v[0] = func_0015CA40(-400.0f, -564.0f, 3.0f, 0xFF000000);
    w->v[1] = func_0015CA40(400.0f, -564.0f, 3.0f, 0xFF000000);
    w->v[2] = func_0015CA40(-400.0f, -264.0f, 3.0f, 0xFF0000FF);
    w->v[3] = func_0015CA40(400.0f, -264.0f, 3.0f, 0xFF0000FF);
    w->c64 = 1;
    w->c73 = 4;
    w->c74 = 0;
    if (f->b140 & 2) {
        w->b72 = 1;
    } else {
        w->b72 = 0;
    }
}

void func_0015D980(FTR *f)
{
    D_009B4070[(f->l220 & 12) >> 2] = 0;
    D_009B4078[(f->l220 & 12) >> 2].b0 = 0;
    D_009B4078[(f->l220 & 12) >> 2].f4 = 0.0f;
    D_009B4078[(f->l220 & 12) >> 2].b8 = 0;
    func_0015C870(52, (void *)func_00189F20(f->l220), 0, 0);
    D_009B4074 = 0;
}

/* ---- data (D section, 0x8C12CA18-0x8C12ED94) ---- */
/* the small action scripts: a command byte, its arguments, 0xFF ends */
unsigned char D_0035E8C0[4] = {0x02, 0xFF, 0x00, 0x00};

int func_00156700(unsigned char *p, FTR *o);
int func_00157660(unsigned char *p, FTR *o);

SCRFN D_0035E8D0[18] = {
    (SCRFN)func_001565E0,
    (SCRFN)func_00156610,
    (SCRFN)func_00156640,
    (SCRFN)func_00156690,
    (SCRFN)func_001566C0,
    (SCRFN)func_00156700,
    (SCRFN)func_00156990,
    (SCRFN)func_00156BE0,
    (SCRFN)func_00156C10,
    (SCRFN)func_00156C40,
    (SCRFN)func_00156C50,
    (SCRFN)func_00156D20,
    (SCRFN)func_00156D50,
    (SCRFN)func_00156FC0,
    (SCRFN)func_00157120,
    (SCRFN)func_00157460,
    (SCRFN)func_00157660,
    (SCRFN)func_001577F0,
};

unsigned char D_0035E918[2] = {0x02, 0xFF};
unsigned char D_0035E920[2] = {0x02, 0xFF};
unsigned char D_0035E928[4] = {0x00, 0x0C, 0x00, 0xFF};
unsigned char D_0035E930[4] = {0x02, 0xFF, 0x00, 0x00};

extern ACTFN D_0035E940[8];

unsigned char D_0035E960[2] = {0x02, 0xFF};
unsigned char D_0035E968[2] = {0x02, 0xFF};
unsigned char D_0035E970[2] = {0x02, 0xFF};
extern unsigned char D_0035E978[4];
unsigned char D_0035E980[2] = {0x02, 0xFF};
unsigned char D_0035E988[2] = {0x02, 0xFF};
unsigned char D_0035E990[2] = {0x02, 0xFF};
unsigned char D_0035E998[2] = {0x02, 0xFF};
unsigned char D_0035E9A0[2] = {0x02, 0xFF};
unsigned char D_0035E9A8[2] = {0x02, 0xFF};
unsigned char D_0035E9B0[2] = {0x02, 0xFF};
unsigned char D_0035E9B8[7] = {0x06, 0x01, 0x0A, 0x01, 0x05, 0x01, 0xFF};
unsigned char D_0035E9C0[7] = {0x06, 0x00, 0x0A, 0x01, 0x05, 0x01, 0xFF};
unsigned char D_0035E9C8[3] = {0x05, 0x00, 0xFF};
unsigned char D_0035E9D0[7] = {0x07, 0x00, 0x0A, 0x00, 0x08, 0x01, 0xFF};
unsigned char D_0035E9D8[3] = {0x08, 0x01, 0xFF};
unsigned char D_0035E9E0[2] = {0x02, 0xFF};
extern unsigned char D_0035E9E8[10];
unsigned char D_0035E9F8[2] = {0x02, 0xFF};
unsigned char D_0035EA00[3] = {0x00, 0x04, 0xFF};
extern unsigned char D_0035EA08[5];
extern unsigned char D_0035EA10[8];
extern unsigned char D_0035EA18[7];

extern ACTFN D_0035EA20[96];

unsigned char D_0035EBA0[2] = {0x02, 0xFF};
unsigned char D_0035EBA8[2] = {0x02, 0xFF};
unsigned char D_0035EBB0[2] = {0x02, 0xFF};
unsigned char D_0035EBB8[4] = {0x06, 0x00, 0x10, 0xFF};
unsigned char D_0035EBC0[2] = {0x11, 0xFF};
unsigned char D_0035EBC8[2] = {0x02, 0xFF};
unsigned char D_0035EBD0[2] = {0x02, 0xFF};
unsigned char D_0035EBD8[2] = {0x02, 0xFF};
unsigned char D_0035EBE0[2] = {0x02, 0xFF};
unsigned char D_0035EBE8[5] = {0x0E, 0x01, 0x00, 0x00, 0xFF};
unsigned char D_0035EBF0[4] = {0x0E, 0x08, 0x00, 0xFF};
unsigned char D_0035EBF8[12] = {0x06, 0x00, 0x0E, 0x00, 0x08, 0x00, 0x0E, 0x10, 0x08, 0x05, 0x00, 0xFF};
unsigned char D_0035EC08[3] = {0x02, 0xFF, 0x00};

extern ACTFN *D_00360C50[64];
