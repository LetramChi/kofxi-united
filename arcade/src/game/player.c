/* player.c - a fighter as the player drives it: the action asked for and its handlers, the pad
 * task, tagging a member in and out, the health, guard, stun and power gauges, the moves picked
 * off the pad (normals, throws, rolls, directions), the voice script and a fighter's setup.
 * @base 8C06E348 */
#include "kofxi.h"

/* a task of the game's scheduler: its work area at 16 */
typedef struct TASK {
    long unk[4];
    void *work;                 /* 16 */
    long unk20[2];
    struct TASK *t28;           /* 28: the task it belongs to */
} TASK;

/* a fighter's sprite (152 bytes), as far as this file uses it */
/* @FDRAW */
typedef struct {
    char unk0[73];
    char b73;                   /* 73 */
    char unk74[1];
    char b75;                   /* 75 */
    char unk76[13];
    char b89;                   /* 89 */
    char unk90[1];
    char b91;                   /* 91 */
    char unk92[42];
    short s134;                 /* 134 */
    short s136;                 /* 136 */
    char unk138[1];
    char kind;                  /* 139 */
    char unk140[4];
    unsigned short w144;        /* 144 */
    char unk146[6];
} FDRAW;

/* a fighter (1524 bytes at least), as far as this file uses it */
/* the gauge timers in a fighter at 1190 (74 bytes) */
typedef struct {
    short a0;                   /* 0 */
    short a2;                   /* 2 */
    short a4;                   /* 4: regen countdown */
    short a6;                   /* 6: its reload */
    short a8;                   /* 8: regen amount */
    short a10;                  /* 10 */
    short a12;                  /* 12: recoverable-bar countdown */
    short a14;                  /* 14: its reload */
    short a16;                  /* 16: its amount */
    short a18;                  /* 18 */
    short a20;                  /* 20: how long it cannot be stunned again */
    short a22;                  /* 22: stun damage this frame */
    short a24;                  /* 24: stun regen countdown */
    short a26;                  /* 26: its reload */
    short a28;                  /* 28: its amount */
    short a30;                  /* 30: guard damage this frame */
    short a32;                  /* 32: guard regen countdown */
    short a34;                  /* 34: its reload */
    short a36;                  /* 36: its amount */
    short a38;                  /* 38 */
    short a40;                  /* 40: power countdown */
    short a42;                  /* 42: its reload */
    short a44;                  /* 44: its amount */
    short k;                    /* 46: the tag-in gauge */
    short n;                    /* 48: frames left */
    short reload;               /* 50 */
    short a52[2][3];            /* 52; [0][2] the repeat timer fired */
    char b64;                   /* 64 */
    char b65;                   /* 65 */
    char b66;                   /* 66 */
    char b67;                   /* 67 */
    char b68;                   /* 68 */
    char b69;                   /* 69 */
    short a70;                  /* 70 */
    short a72;                  /* 72 */
} RPT;

/* @OBJ */
typedef struct {
    short w0;                   /* 0 */
    short w2;                   /* 2 */
    char unk4[68];
    long l72;                   /* 72 */
    long l76;                   /* 76 */
    char unk80[60];
    unsigned char b140;         /* 140 */
    char unk141[15];
    long l156;                  /* 156 */
    char unk160[60];
    unsigned long l220;         /* 220: the player: bits 2-3 its port */
    long l224;                  /* 224 */
    long l228;                  /* 228 */
    unsigned short w232;        /* 232 */
    unsigned short w234;        /* 234: the character */
    unsigned short w236;        /* 236: the action */
    unsigned short w238;        /* 238: the action before */
    unsigned short w240;        /* 240: the action asked for */
    unsigned short w242;        /* 242 */
    unsigned short w244;        /* 244 */
    unsigned char b246;         /* 246 */
    char b247;                  /* 247 */
    char unk248[264];
    unsigned char *p512;        /* 512: the voice script */
    char b516;                  /* 516 */
    char unk517[95];
    unsigned char b612;         /* 612 */
    char unk613[3];
    char x616[8];               /* 616 */
    long l624;                  /* 624 */
    char unk628[13];
    unsigned char b641;         /* 641 */
    char unk642[10];
    long l652;                  /* 652 */
    char unk656[2];
    short w658;                 /* 658 */
    short w660;                 /* 660 */
    char unk662[6];
    char x668[8];               /* 668 */
    char unk676[112];
    FDRAW draw;                 /* 788: its sprite */
    char unk940[64];
    unsigned char b1004;        /* 1004 */
    char unk1005[151];
    char x1156[8];              /* 1156 */
    long fl[3];                 /* 1164: flags */
    long fl2[3];                /* 1176: more flags */
    unsigned char b1188;        /* 1188 */
    char unk1189[1];
    RPT g;                      /* 1190: the gauge timers */
    unsigned char b1264;        /* 1264 */
    char unk1265[5];
    short w1270;                /* 1270: voice timer */
    unsigned short w1272;       /* 1272: voice to play */
    short w1274;                /* 1274 */
    short w1276;                /* 1276 */
    short w1278;                /* 1278 */
    short w1280;                /* 1280 */
    short w1282;                /* 1282 */
    char unk1284[3];
    unsigned char b1287;        /* 1287 */
    char unk1288[4];
    short w1292;                /* 1292 */
    char unk1294[42];
    unsigned long l1336;        /* 1336 */
    char unk1340[65];
    char b1405;                 /* 1405 */
    char unk1406[100];
    short w1506;                /* 1506 */
    char unk1508[13];
    char b1521;                 /* 1521 */
    char unk1522[6];
    char x1528[8];              /* 1528 */
} OBJ;

/* a team member's line in the player state (32 bytes) */
typedef struct {
    char unk0;
    unsigned char b1;           /* 1 */
    char unk2[6];
    short w8;                   /* 8: health */
    short w10;                  /* 10: its ceiling */
    short w12;                  /* 12: stun */
    short w14;                  /* 14: guard */
    char b16;                   /* 16: its place in the order */
    char unk17[7];
    char b24;                   /* 24 */
    char b25;                   /* 25 */
    char unk26[6];
} MEMBER;

/* KOF XI's player state (504 bytes) */
/* @PLAYER */
typedef struct {
    char unk0[3];
    unsigned char b3;           /* 3: the member on the floor */
    char unk4[1];
    unsigned char b5;           /* 5: members in the team */
    char unk6[1];
    char b7;                    /* 7 */
    char unk8[4];
    long l12;                   /* 12 */
    unsigned char b16;          /* 16 */
    char unk17[7];
    short w24;                  /* 24 */
    short w26;                  /* 26 */
    char unk28[12];
    unsigned char b40[3];       /* 40: the team order */
    char b43;                   /* 43 */
    short w44;                  /* 44 */
    short w46[3];               /* 46 */
    short w52;                  /* 52 */
    char unk54[6];
    long l60;                   /* 60: the power gauge */
    char unk64[20];
    TASK *t84;                  /* 84 */
    TASK *t88;                  /* 88 */
    TASK *sub[3];               /* 92: the members' second tasks */
    TASK *tasks[3];             /* 104: the members' tasks */
    char unk116[136];
    MEMBER team[3];             /* 252 */
    char unk348[148];
    short w496;                 /* 496: where the team stands */
    char unk498[6];
} PLAYER;

/* the work of the task that reads a player's pad */
typedef struct {
    unsigned char id;           /* 0: port and team bits */
    char pad1[3];
    unsigned char st[3];        /* 4: each member's state */
    char pad7[3];
    unsigned char last[3];      /* 10: the previous pass's inputs */
    char pad13[3];
    unsigned char cur[3];       /* 16 */
    unsigned char b19;          /* 19: facing */
    short w20;                  /* 20 */
    unsigned char b22;          /* 22 */
    char pad23;
    short w24;                  /* 24 */
    short w26;                  /* 26 */
    unsigned short w28;         /* 28 */
    char buf[2];                /* 30 */
} PADW;


extern PLAYER g_8C27CBA4[4];

void f_8C079B32(void (*func)(TASK *t), TASK *t);
void f_8C076808(OBJ *p);
TASK *f_8C0A377A(long player);
TASK *f_8C0D0C60(long player, char b);
OBJ *f_8C0A3836(long player);
OBJ *f_8C0A3806(long player);
void f_8C095D36(OBJ *p);
void f_8C0A4B3C(OBJ *p);
unsigned char f_8C0A3644(unsigned long player);
void f_8C0AB14E(OBJ *p);
void f_8C0DB530(long port, long n);
void f_8C06EF54(OBJ *p);
void f_8C06F114(OBJ *p);

OBJ *f_8C0A3866(short id);
long f_8C07A3E2(long n);
void f_8C07AF22(long obj);
void f_8C0E24E4(OBJ *p);
extern unsigned long g_8C35AB38[];
unsigned short f_8C0A42C8(long id);
void f_8C0A42F0(long id, unsigned short f);
void f_8C0AAB68(TASK *t);
void f_8C0AA934(PADW *w);
PADW *f_8C0A374A(short id);
void f_8C0AAA50(PADW *w);
void f_8C09EB60(void *buf);
void f_8C074AE8(TASK *t);
void f_8C075006(TASK *t);
short f_8C074824(TASK *t);
extern unsigned long g_8C35BF24;
long f_8C0A3BBE(char id);
short f_8C074B5C(PADW *w);
unsigned char f_8C074C20(OBJ *q);
unsigned char f_8C074C4C(OBJ *q);
void f_8C074D20(PADW *w, short r);
TASK *f_8C0A37B8(unsigned long id);
short f_8C075090(PADW *w);
unsigned char f_8C0751B8(OBJ *q);
unsigned char f_8C075216(OBJ *q);
void f_8C075244(PADW *w, short r);
void f_8C075262(PADW *w, short r);
unsigned char f_8C0A3614(long id);
void f_8C0757D4(long id, long a, long b);
void f_8C07587A(long id);
extern short g_8C27CA84;
extern short g_8C27CA86;
void f_8C0DC6B4(OBJ *p);
void f_8C076870(OBJ *p);
void f_8C075952(OBJ *p);
unsigned char f_8C0A4A38(long n);
long f_8C0BCA62(short chr);
short f_8C0A4410(OBJ *p);
PADW *f_8C0A36EA(long id);
short f_8C0A44B4(OBJ *p);
short f_8C083904(void *x);
short f_8C0AE4EE(OBJ *p);
short f_8C09DF02(OBJ *p);
void f_8C0764B8(OBJ *p);
short f_8C0A4518(OBJ *p);
short f_8C0A4580(OBJ *p);
short f_8C0A45E4(OBJ *p);
short f_8C0A466C(OBJ *p);
short f_8C0A46D0(OBJ *p);
short f_8C0A4734(OBJ *p);
extern short g_8C27CAB8;
extern short g_8C27CABA;
void f_8C07F328(OBJ *p);
void f_8C0A5BF0(OBJ *p);
void f_8C087CAA(OBJ *p);
void f_8C0B1A16(OBJ *p);
void f_8C0B1A64(OBJ *p);
void f_8C0B1AB4(OBJ *p);
void f_8C0B1B94(OBJ *p);
void f_8C0773F8(OBJ *p);
void f_8C076EAC(OBJ *p);
void f_8C076EDE(OBJ *p);
void f_8C0A4A78(OBJ *p);
void f_8C07CBD8(void);
extern unsigned char g_8C27CB5D;
void f_8C0958A0(long side);
void f_8C0958D4(long port, long slot);
short f_8C0A557C(short v, long n);
void f_8C0770F8(OBJ *p);
void f_8C076F60(OBJ *p);
void f_8C077108(OBJ *p);
void f_8C07731A(OBJ *p);
void f_8C07720E(OBJ *p);
void f_8C0774C8(OBJ *p);
void f_8C0775C8(OBJ *p);
void f_8C07768C(OBJ *p);
void f_8C07775A(OBJ *p);
void f_8C07782E(OBJ *p);
void f_8C077838(OBJ *p);
unsigned short f_8C080A6C(OBJ *p);
unsigned short f_8C080D84(OBJ *p);
unsigned short f_8C080D10(OBJ *p);
unsigned short f_8C080CD0(OBJ *p);
unsigned short f_8C080842(OBJ *p);
short f_8C077B92(OBJ *p);
unsigned short f_8C07FFD8(OBJ *p);
unsigned short f_8C080034(OBJ *p);
unsigned short f_8C080DD0(OBJ *p);
unsigned short f_8C080E08(OBJ *p);
unsigned short f_8C07A47E(long player, long kind);
unsigned short f_8C0B6440(OBJ *p, long act, long n);
char f_8C077F4E(OBJ *p);
void f_8C0797C4(OBJ *p, long a, long b, long c, long d, long e);
char f_8C0781C4(OBJ *p);
char f_8C0784D0(OBJ *p);
char f_8C078700(OBJ *p);
short f_8C0A4FBC(OBJ *p);
char f_8C0A4B16(OBJ *p);
char f_8C0786B0(OBJ *p, short side);
char f_8C07880C(OBJ *p);
char f_8C0789AC(OBJ *p);
unsigned short f_8C07F6C0(OBJ *p, short act);
void f_8C084038(long a, long b, short c, short d, OBJ *p);
void f_8C079130(OBJ *p);
unsigned short *f_8C0BCC3A(long player, long chr, long n);
short f_8C0BCF8C(long player, long chr, long idx);
long f_8C0CF0D8(unsigned long player);
void f_8C0CF110(void *v, long n);
void f_8C08D9C8(void *v, long n);
void f_8C0823C0(void *v);
void f_8C08408C(OBJ *p);
void f_8C0AAEAC(OBJ *p);
void f_8C0C5FE0(OBJ *p);
void f_8C095B80(OBJ *p);
void f_8C0DC5DC(OBJ *p);
void f_8C0E23BC(OBJ *p);
void f_8C079108(OBJ *p);
void f_8C0B18F4(OBJ *p);
void f_8C079474(OBJ *p);
void f_8C0849A0(void *v);
void f_8C0B6DB0(unsigned long player, long a, long b, long c, long d, long e);
TASK *f_8C07981C(TASK *t);
void f_8C080E40(OBJ *p);
short f_8C077F92(OBJ *p);
void f_8C078F38(OBJ *p);
void f_8C0C7258(OBJ *p);
void f_8C0C70F0(OBJ *p);
void f_8C0CF610(void *a, long b, long c);
void f_8C078EDC(short a, short b, short c, short d, OBJ *p);
void f_8C0A5A80(short chr, long a, long b, OBJ *p);
unsigned char *f_8C0BC976(long player, unsigned short chr, char b);
unsigned char f_8C0BD116(long player, unsigned short chr, char b, unsigned short act, long n);
short f_8C0BCFEE(unsigned short chr, short r, long n);
char f_8C0B6388(long chr, char b, unsigned short act);
void f_8C0A5E94(long port, long n);
void f_8C079176(OBJ *p, unsigned short act);
extern void (*g_8C1294F4[])(TASK *t);
extern void (*g_8C12950C[])(TASK *t);
extern short g_8C1296BC[];
extern short g_8C1296C0[];
extern short g_8C1296C6[];
extern short g_8C1296CC[];
extern short g_8C1296D2[];
extern short (*g_8C1296D8[])(OBJ *p);
extern short (*g_8C129718[])(OBJ *p);
extern short (*g_8C129758[])(OBJ *p);
void f_8C06E3A8(OBJ *p);

void f_8C06E348(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C076808(p);
    return;
}

void f_8C06E370(OBJ *p)
{
    p->w236 = 0;
    p->w242 = 0xFFFF;
    p->w240 = 0;
    f_8C06E3A8(p);
}

/* take the action asked for: its handlers, its flags, the damage it adds */
void f_8C06E3A8(OBJ *p)
{
    TASK *nt = 0;
    OBJ *w = 0;
    FDRAW *draw;
    unsigned short act = 0;
    unsigned char a = 0;
    unsigned char b = 0;
    unsigned char *ptr = 0;
    unsigned long n = 0;
    long unused28;
    long unused24;
    long unused20;
    short unused18;
    unsigned char flags;
    short r;
    OBJ *x = 0;
    unsigned char c;
    long m;

    nt = f_8C0A377A(p->l220);
    w = nt->work;
    draw = &p->draw;
    x = f_8C0A3836(p->l220);
    act = w->w240;
    if (act >= 288) {
        if (p->w1292 == 0xFFFF) {
            p->w1292 = act;
        }
    }
    ptr = f_8C0BC976(p->l220, w->w234, p->b247);
    n = *(unsigned long *)ptr;
    if (act < n) {
        ptr += 4;
        ptr += act * 4;
        a = *ptr++;
        b = *ptr++;
    }
    m = w->fl[0] & 0x1000000;
    f_8C079B32(g_8C1294F4[a], nt);
    draw->kind = draw->kind | 63;
    g_8C12950C[b](nt);
    if (m) {
        m = w->fl[0] & 0x1000000;
        if (!m) {
            p->fl2[0] &= ~0x200;
        }
    }
    w->w238 = w->w236;
    w->w236 = act;
    w->w240 = 0xFFFF;
    w->w242 = 0xFFFF;
    w->w244 = 0xFFFF;
    w->fl2[0] |= 32;
    r = f_8C0BD116(w->l220, w->w234, w->b247, w->w236, 1);
    w->g.a52[0][0] += f_8C0BCFEE(w->w234, r, 10);
    x->g.a52[0][0] += f_8C0BCFEE(w->w234, r, 12);
    flags = f_8C0BD116(w->l220, w->w234, w->b247, w->w236, 0);
    w->fl2[1] &= ~0xC00;
    if (flags & 1) {
        w->fl2[1] |= 1024;
    }
    if (flags & 2) {
        w->fl2[1] |= 2048;
    }
    w->g.b68 = (flags >> 5) & 7;
    if (flags & 8) {
        w->fl[1] |= 1;
    } else {
        w->fl[1] &= ~1;
    }
    c = f_8C0B6388(w->w234, w->b247, w->w236);
    switch (c) {
    case 0:
    case 16:
        w->fl[1] &= ~2;
        break;
    case 32:
    case 48:
    case 64:
    case 80:
    case 96:
        w->fl[1] |= 2;
        break;
    }
    w->b1004 = c;
    f_8C0A5E94((w->l220 & 12) >> 2, f_8C0BCFEE(w->w234, r, 14) * 100);
    f_8C079176(p, act);
}

/* the same for a fighter's other task (f_8C0D0C60) */
void f_8C06E788(OBJ *p)
{
    TASK *nt = 0;
    OBJ *w = 0;
    FDRAW *draw;
    unsigned short act = 0;
    unsigned char a = 0;
    unsigned char b = 0;
    unsigned char *ptr = 0;
    unsigned long n = 0;
    short r;
    OBJ *x = 0;
    unsigned char flags;
    unsigned char c;

    nt = f_8C0D0C60(p->l220, p->b1521);
    w = nt->work;
    x = f_8C0A3836(p->l220);
    draw = &p->draw;
    act = w->w240;
    ptr = f_8C0BC976(p->l220, w->w234, w->b247);
    n = *(unsigned long *)ptr;
    if (act < n) {
        ptr += 4;
        ptr += act * 4;
        a = *ptr++;
        b = *ptr++;
    }
    f_8C079B32(g_8C1294F4[a], nt);
    draw->kind = draw->kind | 63;
    g_8C12950C[b](nt);
    w->w238 = w->w236;
    w->w236 = act;
    w->w240 = 0xFFFF;
    w->w242 = 0xFFFF;
    w->w244 = 0xFFFF;
    w->fl2[0] |= 32;
    r = f_8C0BD116(w->l220, w->w234, w->b247, w->w236, 1);
    w->g.a52[0][0] += f_8C0BCFEE(w->w234, r, 10);
    x->g.a52[0][0] += f_8C0BCFEE(w->w234, r, 12);
    flags = f_8C0BD116(w->l220, w->w234, w->b247, w->w236, 0);
    w->fl2[1] &= ~0xC00;
    if (flags & 1) {
        w->fl2[1] |= 1024;
    }
    if (flags & 2) {
        w->fl2[1] |= 2048;
    }
    w->g.b68 = (flags >> 5) & 7;
    if (flags & 8) {
        w->fl[1] |= 1;
    } else {
        w->fl[1] &= ~1;
    }
    c = f_8C0B6388(w->w234, w->b247, w->w236);
    switch (c) {
    case 0:
    case 16:
        w->fl[1] &= ~2;
        break;
    case 32:
    case 48:
    case 64:
    case 80:
    case 96:
        w->fl[1] |= 2;
        break;
    }
    f_8C0A5E94((w->l220 & 12) >> 2, f_8C0BCFEE(w->w234, r, 14) * 100);
    w->b1004 = c;
    f_8C079176(p, act);
}

/* an action the fighter takes on its own (no handlers): the flags it sets, the damage it adds */
void f_8C06EAE4(OBJ *p)
{
    TASK *nt = 0;
    FDRAW *draw;
    unsigned short act = 0;
    unsigned char a = 0;
    unsigned char b = 0;
    unsigned char *ptr = 0;
    unsigned long n = 0;
    short r;
    OBJ *x = 0;
    OBJ *y = 0;
    unsigned char flags;

    act = p->w240;
    draw = &p->draw;
    y = f_8C0A3806(p->l220);
    x = f_8C0A3836(p->l220);
    ptr = f_8C0BC976(p->l220, p->w234, p->b247);
    n = *(unsigned long *)ptr;
    if (act < n) {
        ptr += 4;
        ptr += act * 4;
        a = *ptr++;
        b = *ptr++;
    }
    draw->kind = draw->kind | 63;
    p->l624 &= 1536;
    f_8C095D36(p);
    p->w238 = p->w236;
    p->w236 = act;
    p->w240 = 0xFFFF;
    p->w242 = 0xFFFF;
    p->w244 = 0xFFFF;
    p->fl2[0] |= 32;
    r = f_8C0BD116(p->l220, p->w234, p->b247, p->w236, 1);
    y->g.a52[0][0] += f_8C0BCFEE(p->w234, r, 10);
    x->g.a52[0][0] += f_8C0BCFEE(p->w234, r, 12);
    flags = f_8C0BD116(p->l220, p->w234, p->b247, p->w236, 0);
    p->fl2[1] &= ~0xC00;
    if (flags & 1) {
        p->fl2[1] |= 1024;
    }
    if (flags & 2) {
        p->fl2[1] |= 2048;
    }
    p->g.b68 = (flags >> 5) & 7;
    if (flags & 8) {
        p->fl[1] |= 1;
    } else {
        p->fl[1] &= ~1;
    }
    p->fl[1] |= 2;
    if (p->fl2[2] & 32) {
        p->b1004 = y->b1004;
    }
    p->fl2[2] &= ~32;
    f_8C0A5E94((y->l220 & 12) >> 2, f_8C0BCFEE(y->w234, r, 14) * 100);
    f_8C079176(p, act);
}

/* the same, for an action with nothing to add */
void f_8C06EDDC(OBJ *p)
{
    TASK *nt = 0;
    FDRAW *draw;
    unsigned short act = 0;
    unsigned char a = 0;
    unsigned char b = 0;
    unsigned char *ptr = 0;
    unsigned long n = 0;
    short r;
    OBJ *x = 0;
    OBJ *y = 0;
    unsigned char flags;

    act = p->w240;
    draw = &p->draw;
    y = f_8C0A3806(p->l220);
    x = f_8C0A3836(p->l220);
    ptr = f_8C0BC976(p->l220, p->w234, p->b247);
    n = *(unsigned long *)ptr;
    if (act < n) {
        ptr += 4;
        ptr += act * 4;
        a = *ptr++;
        b = *ptr++;
    }
    draw->kind = draw->kind | 63;
    p->l624 &= 1536;
    f_8C095D36(p);
    p->w238 = p->w236;
    p->w236 = act;
    p->w240 = 0xFFFF;
    p->w242 = 0xFFFF;
    p->w244 = 0xFFFF;
    p->fl2[0] |= 32;
    p->fl[1] &= ~1;
    p->fl[1] &= ~2;
    p->b1004 = 0;
}

/* the end of an action: the guard and hit states it leaves */
void f_8C06EF54(OBJ *p)
{
    if (p->fl[0] & 1) {
        f_8C0A4B3C(p);
    }
    if (p->fl[2] & 1) {
        switch ((p->l1336 & 0xF0000) >> 16) {
        case 5:
            p->draw.s134 = 2;
            p->draw.s136 = 9;
            p->w1282 = 3;
            break;
        case 8:
            p->draw.s134 = 2;
            p->draw.s136 = 9;
            p->w1282 = 3;
            break;
        case 0:
            p->draw.s134 = 2;
            p->draw.s136 = 6;
            p->w1282 = 3;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        default:
            break;
        }
    }
    switch (p->w238) {
    case 40:
    case 44:
    case 48:
    case 52:
    case 41:
    case 45:
    case 49:
    case 53:
    case 42:
    case 46:
    case 50:
    case 54:
        if (p->fl[2] & 1024) {
            p->draw.s134 = 0;
            p->draw.s136 = 6;
            p->w1282 = 3;
        }
        break;
    case 77:
        p->draw.s134 = 2;
        p->draw.s136 = 9;
        p->w1282 = 0;
        break;
    default:
        break;
    }
    p->fl[2] = p->fl[2] & 0xFDFFF010;
    p->fl[1] = p->fl[1] & ~0x3FF;
    if (!(p->fl[2] & 0x800000)) {
        p->fl[2] &= 0xFEFFFFFF;
    }
    p->w1278 = 0;
}

void f_8C06F114(OBJ *p)
{
    p->fl[2] = p->fl[2] & 0xFDFFF010;
    p->fl[0] = p->fl[0] & 0x80800001;
    if (!(p->fl[2] & 0x800000)) {
        p->fl[2] &= 0xFEFFFFFF;
    }
}

/* handler 6: back to standing; the member's two hit counts cleared */
void f_8C06F170(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->w1278 = 0;
    p->w1280 = 0;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C0DB530((p->l220 & 12) >> 2, 0);
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* handler 1 */
void f_8C06F288(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xA0800002;
    p->fl[0] = p->fl[0] | 0x20000002;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 2 */
void f_8C06F320(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xC0800000;
    p->fl[0] = p->fl[0] | 0x40000002;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 3 */
void f_8C06F3B8(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x84800000;
    p->fl[0] = p->fl[0] | 0x4000000;
    p->w1278 = 60;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 4 */
void f_8C06F458(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800004;
    p->fl[0] = p->fl[0] | 4;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 5 */
void f_8C06F4E8(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->w1278 = 0;
    p->w1280 = 0;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 6 */
void f_8C06F58C(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800010;
    p->fl[0] = p->fl[0] | 16;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 7 */
void f_8C06F61C(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800020;
    p->fl[0] = p->fl[0] | 32;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
    p->b612 = 0;
}

/* handler 8 */
void f_8C06F6B8(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xA0B80020;
    p->fl[0] = p->fl[0] | 0x20000020;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
    p->b612 = 0;
}

/* handler 9 */
void f_8C06F758(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xC0800020;
    p->fl[0] = p->fl[0] | 0x40000020;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
    p->b612 = 0;
}

/* handler 10 */
void f_8C06F7F8(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800080;
    p->fl[0] = p->fl[0] | 128;
    f_8C0A5A80(p->w234, 0, 0, p);
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 11 */
void f_8C06F8B0(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xA0800080;
    p->fl[0] = p->fl[0] | 0x20000080;
    f_8C0A5A80(p->w234, 1, 0, p);
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 12 */
void f_8C06F96C(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xA0800080;
    p->fl[0] = p->fl[0] | 0x40000080;
    f_8C0A5A80(p->w234, 2, 0, p);
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 13 */
void f_8C06FA28(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800100;
    p->fl[0] = p->fl[0] | 256;
    f_8C0A5A80(p->w234, 0, 1, p);
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 14 */
void f_8C06FAE4(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xA0800100;
    p->fl[0] = p->fl[0] | 0x20000100;
    f_8C0A5A80(p->w234, 1, 1, p);
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 15 */
void f_8C06FBA0(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xC0800000;
    p->fl[0] = p->fl[0] | 0x40000100;
    f_8C0A5A80(p->w234, 2, 1, p);
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 16 */
void f_8C06FC5C(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800200;
    p->fl[0] = p->fl[0] | 512;
    f_8C0A5A80(p->w234, 0, 2, p);
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 17 */
void f_8C06FD18(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xA0800200;
    p->fl[0] = p->fl[0] | 0x20000200;
    f_8C0A5A80(p->w234, 1, 2, p);
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 18 */
void f_8C06FDD4(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xC0800200;
    p->fl[0] = p->fl[0] | 0x40000200;
    f_8C0A5A80(p->w234, 2, 2, p);
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 19 */
void f_8C06FE90(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800400;
    p->fl[0] = p->fl[0] | 1024;
    f_8C0A5A80(p->w234, 0, 3, p);
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 20 */
void f_8C06FF4C(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xA0800400;
    p->fl[0] = p->fl[0] | 0x20000400;
    f_8C0A5A80(p->w234, 1, 3, p);
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 21 */
void f_8C070010(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xC0800400;
    p->fl[0] = p->fl[0] | 0x40000400;
    f_8C0A5A80(p->w234, 2, 3, p);
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 22 */
void f_8C0700D4(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80801000;
    p->fl[0] = p->fl[0] | 4096;
    p->w1280 = 1;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 23 */
void f_8C070178(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xA0801000;
    p->fl[0] = p->fl[0] | 0x20001000;
    p->w1280 = 1;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 24 */
void f_8C070220(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xC0801000;
    p->fl[0] = p->fl[0] | 0x40001000;
    p->w1280 = 1;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 25 */
void f_8C0702C8(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xA0880000;
    p->fl[0] = p->fl[0] | 0x20080000;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 26 */
void f_8C070364(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xA0900000;
    p->fl[0] = p->fl[0] | 0x20100000;
    p->w1276 = 10;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 27 */
void f_8C07040C(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xA0A00000;
    p->fl[0] = p->fl[0] | 0x20200000;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 28 */
void f_8C0704A8(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xC0C00000;
    p->fl[0] = p->fl[0] | 0x40400000;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 29 */
void f_8C070544(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800041;
    p->fl[0] = p->fl[0] | 64;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 95 */
void f_8C0705DC(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800801;
    p->fl[0] |= 2048;
    p->fl[0] |= 0x20000000;
    f_8C0A5A80(p->w234, 1, 4, p);
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 30 */
void f_8C0706A0(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl[0] |= 1;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 31 */
void f_8C070734(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800009;
    p->fl[0] |= 9;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 32 */
void f_8C0707C8(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* handler 33 */
void f_8C0708CC(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* handler 34 */
void f_8C0709D0(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 1536;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* handler 35 */
void f_8C070AD4(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* handler 36 */
void f_8C070BD8(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* handler 37 */
void f_8C070CF4(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* handler 38 */
void f_8C070E10(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 1536;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* handler 39 */
void f_8C070F2C(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* handler 40 */
void f_8C071048(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* handler 41 */
void f_8C07114C(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* handler 42 */
void f_8C071250(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 1536;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* handler 43 */
void f_8C071354(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* handler 44 */
void f_8C071458(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* handler 45 */
void f_8C071574(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* handler 46 */
void f_8C071690(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 1536;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* handler 47 */
void f_8C0717AC(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* handler 48 */
void f_8C0718C8(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x81800001;
    p->fl[0] = p->fl[0] | 0x1000000;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 49 */
void f_8C071964(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] | 0x2000000;
    p->fl[0] = p->fl[0] & 0x82800001;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 50 */
void f_8C071A00(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x91800001;
    p->fl[0] = p->fl[0] | 0x11000000;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 51 */
void f_8C071A9C(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x92800001;
    p->fl[0] = p->fl[0] | 0x12000000;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler: the fighter is out (the next member comes in) */
void f_8C071B38(TASK *t)
{
    unsigned char port;
    TASK *nt;
    void *q;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    p->fl[0] = p->fl[0] | 8192;
    port = (p->l220 & 12) >> 2;
    nt = g_8C27CBA4[port].t88;
    q = nt->work;
    f_8C078F38(p);
    g_8C27CBA4[port].w52 = 600;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    p->b140 |= 60;
    f_8C0AB14E(p);
    if (g_8C27CBA4[(p->l220 & 12) >> 2].w46[(p->l220 & 48) >> 4]) {
        p->g.k = 0;
    } else {
        p->g.k = p->g.k / 2;
    }
    f_8C095D36(p);
    g_8C27CBA4[(p->l220 & 12) >> 2].l12 |= 32;
}

/* handler: the fighter is out for good (the round's last member) */
void f_8C071CB4(TASK *t)
{
    long port;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 8192;
    p->b140 &= 195;
    p->w2 = 672;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C0DB530((p->l220 & 12) >> 2, 0);
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* handler 54, 58 */
void f_8C071E08(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80804001;
    p->fl[0] = p->fl[0] | 16384;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler: the fighter is knocked down and out */
void f_8C071EA4(TASK *t)
{
    long port;
    unsigned short a = 0xF300;
    short b = 0;
    short c = 3072;
    unsigned short d = 0xF600;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80804001;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 16384;
    f_8C078EDC(a, b, c, d, p);
    p->b140 |= 60;
    p->draw.w144 |= 128;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    f_8C0AB14E(p);
    p->fl2[0] &= ~0x18000;
    if (!p->b1287) {
        p->fl2[0] |= 0x8000;
    } else if (p->b1287 == 1) {
        p->fl2[0] |= 0x10000;
    }
    p->b1287 = 255;
    g_8C27CBA4[port].w26++;
    g_8C27CBA4[(p->l220 & 12) >> 2].w46[(p->l220 & 48) >> 4] = 1200;
    p->g.k = 0;
    f_8C095D36(p);
}

/* handler: the fighter is out (the next member comes in) */
void f_8C072084(TASK *t)
{
    unsigned char port;
    TASK *nt;
    void *q;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    p->fl[0] = p->fl[0] | 8192;
    port = (p->l220 & 12) >> 2;
    nt = g_8C27CBA4[port].t88;
    q = nt->work;
    f_8C078F38(p);
    g_8C27CBA4[port].w52 = 600;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    p->b140 |= 60;
    f_8C0AB14E(p);
    f_8C095D36(p);
    g_8C27CBA4[(p->l220 & 12) >> 2].l12 |= 128;
}

/* handler: the fighter is out for good (the round's last member) */
void f_8C0721B0(TASK *t)
{
    long port;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 8192;
    p->b140 &= 195;
    p->w2 = 672;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C0DB530((p->l220 & 12) >> 2, 0);
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* a handler: knocked down */
void f_8C072304(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80804001;
    p->fl[0] = p->fl[0] | 16384;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    p->fl2[0] &= ~0x60000;
    if (!p->b1287) {
        p->fl2[0] |= 0x20000;
    } else if (p->b1287 == 1) {
        p->fl2[0] |= 0x40000;
    }
    p->b1287 = 255;
    f_8C095D36(p);
}

/* handler: the fighter is knocked down and out */
void f_8C072408(TASK *t)
{
    long port;
    unsigned short a = 0xF300;
    short b = 0;
    short c = 3072;
    unsigned short d = 0xF600;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80804001;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 16384;
    f_8C078EDC(a, b, c, d, p);
    p->b140 |= 60;
    p->draw.w144 |= 128;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler: the fighter is out (the next member comes in) */
void f_8C072534(TASK *t)
{
    unsigned char port;
    TASK *nt;
    void *q;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    p->fl[0] = p->fl[0] | 8192;
    port = (p->l220 & 12) >> 2;
    nt = g_8C27CBA4[port].t88;
    q = nt->work;
    f_8C078F38(p);
    g_8C27CBA4[port].w52 = 600;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    p->b140 |= 60;
    f_8C0AB14E(p);
    f_8C095D36(p);
    g_8C27CBA4[(p->l220 & 12) >> 2].l12 |= 256;
}

/* handler: the fighter is out for good (the round's last member) */
void f_8C072660(TASK *t)
{
    long port;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 8192;
    p->b140 &= 195;
    p->w2 = 672;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C0DB530((p->l220 & 12) >> 2, 0);
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* a handler: knocked down */
void f_8C0727B4(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80804001;
    p->fl[0] = p->fl[0] | 16384;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    p->fl2[0] &= ~0x180000;
    if (!p->b1287) {
        p->fl2[0] |= 0x80000;
    } else if (p->b1287 == 1) {
        p->fl2[0] |= 0x100000;
    }
    p->b1287 = 255;
    f_8C0CF610(&p->l652, 1, 0);
    f_8C095D36(p);
}

/* handler: the fighter is knocked down and out */
void f_8C0728CC(TASK *t)
{
    long port;
    unsigned short a = 0xF300;
    short b = 0;
    short c = 3072;
    unsigned short d = 0xF600;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80804001;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 16384;
    f_8C078EDC(a, b, c, d, p);
    p->b140 |= 60;
    p->draw.w144 |= 128;
    g_8C27CBA4[port].w52 = 600;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler: the fighter is out (the next member comes in) */
void f_8C072A0C(TASK *t)
{
    unsigned char port;
    TASK *nt;
    void *q;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    p->fl[0] = p->fl[0] | 8192;
    port = (p->l220 & 12) >> 2;
    nt = g_8C27CBA4[port].t88;
    q = nt->work;
    f_8C078F38(p);
    g_8C27CBA4[port].w52 = 600;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    p->b140 |= 60;
    p->draw.s134 = 600;
    p->draw.s136 = 600;
    f_8C0AB14E(p);
    if (g_8C27CBA4[(p->l220 & 12) >> 2].w46[(p->l220 & 48) >> 4]) {
        p->g.k = 0;
    } else {
        p->g.k = p->g.k / 2;
    }
    f_8C095D36(p);
}

/* handler: the fighter is out for good (the round's last member) */
void f_8C072B7C(TASK *t)
{
    long port;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 8192;
    p->b140 &= 195;
    p->w2 = 672;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->draw.s134 = 4;
    p->draw.s136 = 4;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* a handler: knocked down where the fighter stands */
void f_8C072C6C(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x8080C001;
    port = (p->l220 & 12) >> 2;
    p->fl[0] = p->fl[0] | 0xC000;
    p->b140 |= 60;
    p->draw.w144 |= 128;
    g_8C27CBA4[port].w52 = 600;
    p->l624 = 4;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* a handler: blown away, the fighter is out */
void f_8C072D24(TASK *t)
{
    short a = 3072;
    short b = 0;
    short c = 3072;
    unsigned short d = 0xF0A8;
    unsigned char port;
    TASK *nt;
    void *q;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80812001;
    p->fl[0] = p->fl[0] | 0x12000;
    port = (p->l220 & 12) >> 2;
    nt = g_8C27CBA4[port].t88;
    q = nt->work;
    f_8C078EDC(a, b, c, d, p);
    g_8C27CBA4[port].w52 = 600;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    g_8C27CBA4[port].w44 = 1200;
    p->l624 |= 16384;
    p->b140 |= 60;
    f_8C0AB14E(p);
    f_8C0C70F0(p);
    f_8C095D36(p);
}

/* a handler: blown away, out for good */
void f_8C072E7C(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80812001;
    p->fl[0] = p->fl[0] | 0x12000;
    p->b140 |= 60;
    p->w2 = 672;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w44 = 1200;
    g_8C27CBA4[(p->l220 & 12) >> 2].w46[(p->l220 & 48) >> 4] = 1200;
    p->g.k = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* a handler: thrown */
void f_8C072F8C(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80844001;
    p->fl[0] = p->fl[0] | 0x44000;
    p->b140 |= 60;
    p->draw.w144 |= 128;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w44 = 1200;
    f_8C0AB14E(p);
    p->b140 |= 60;
    f_8C0DB530((p->l220 & 12) >> 2, 0);
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    g_8C27CBA4[port].w46[(p->l220 & 48) >> 4] = 0;
    p->g.k = 1200;
    f_8C0C7258(p);
    f_8C095D36(p);
}

/* a handler: thrown and out */
void f_8C073134(TASK *t)
{
    unsigned short a = 0xF300;
    short b = 0;
    short c = 3072;
    unsigned short d = 0xF600;
    unsigned char port;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80844001;
    p->fl[0] = p->fl[0] | 0x44000;
    f_8C078EDC(a, b, c, d, p);
    p->draw.w144 |= 128;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w44 = 1200;
    p->l624 |= 16384;
    f_8C0AB14E(p);
    p->b140 |= 60;
    p->b140 |= 128;
    f_8C0DB530((p->l220 & 12) >> 2, 0);
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    f_8C095D36(p);
}

/* a handler: blown away */
void f_8C0732E8(TASK *t)
{
    short a = 3072;
    short b = 0;
    short c = 3072;
    unsigned short d = 0xF0A8;
    unsigned char port;
    TASK *nt;
    void *q;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80812001;
    p->fl[0] = p->fl[0] | 0x12000;
    port = (p->l220 & 12) >> 2;
    nt = g_8C27CBA4[port].t88;
    q = nt->work;
    f_8C078EDC(a, b, c, d, p);
    g_8C27CBA4[port].w52 = 600;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    p->b140 |= 60;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 77 */
void f_8C07341C(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80812001;
    p->fl[0] = p->fl[0] | 0x12000;
    p->b140 &= 195;
    p->w2 = 672;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].w44 = 1200;
    g_8C27CBA4[(p->l220 & 12) >> 2].w46[(p->l220 & 48) >> 4] = 1200;
    p->g.k = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 78 */
void f_8C073528(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80844001;
    p->fl[0] = p->fl[0] | 0x44000;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* a handler: thrown down */
void f_8C0735C4(TASK *t)
{
    unsigned char port;
    unsigned short a = 0xF300;
    short b = 0;
    short c = 3072;
    unsigned short d = 0xF600;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80844001;
    p->fl[0] = p->fl[0] | 0x44000;
    f_8C078EDC(a, b, c, d, p);
    p->b140 |= 60;
    p->draw.w144 |= 128;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->l624 |= 16384;
    f_8C0AB14E(p);
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w46[(p->l220 & 48) >> 4] = 0;
    p->g.k = 1200;
    f_8C095D36(p);
}

/* handler 67 */
void f_8C073704(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06F114(p);
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 68 */
void f_8C073774(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06F114(p);
    p->l624 = 0;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 71 */
void f_8C0737E0(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06F114(p);
    p->l624 &= 1536;
    p->l624 |= 2048;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* a handler: caught by a grab */
void f_8C073860(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    f_8C06F114(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl[0] = p->fl[0] | 0x20000;
    p->b140 &= 195;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w44 = 1200;
    g_8C27CBA4[port].w46[(p->l220 & 48) >> 4] = 1200;
    p->g.k = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* a handler: caught by a grab while down */
void f_8C073970(TASK *t)
{
    unsigned char port;
    long unused8;
    long unused4;
    OBJ *p;

    p = t->work;
    f_8C06F114(p);
    p->fl[0] = p->fl[0] | 0x20000;
    p->b140 &= 195;
    p->fl2[0] = p->fl2[0] | 0x800000;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w44 = 1200;
    g_8C27CBA4[port].w46[(p->l220 & 48) >> 4] = 1200;
    p->g.k = 0;
    g_8C27CBA4[port].w24++;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* a handler: grabbed */
void f_8C073A90(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    f_8C06F114(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl[0] = p->fl[0] | 0x20000;
    p->b140 |= 60;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w44 = 1200;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* a handler: grabbed and held */
void f_8C073B6C(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    f_8C06F114(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl[0] = p->fl[0] | 0x20000;
    p->b140 &= 195;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w52 = 600;
    g_8C27CBA4[port].w44 = 1200;
    g_8C27CBA4[port].w46[(p->l220 & 48) >> 4] = 1200;
    p->g.k = 0;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* a handler: grabbed and held while down */
void f_8C073C94(TASK *t)
{
    unsigned char port;
    long unused8;
    long unused4;
    OBJ *p;

    p = t->work;
    f_8C06F114(p);
    p->fl[0] = p->fl[0] | 0x20000;
    p->b140 &= 195;
    p->fl2[0] |= 0x1000000;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w52 = 600;
    g_8C27CBA4[port].w44 = 1200;
    g_8C27CBA4[port].w46[(p->l220 & 48) >> 4] = 1200;
    p->g.k = 0;
    g_8C27CBA4[port].w24++;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* a handler: held again */
void f_8C073DC8(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    f_8C06F114(p);
    p->fl[0] = p->fl[0] | 0x20000;
    p->b140 &= 195;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w52 = 600;
    g_8C27CBA4[port].w44 = 1200;
    g_8C27CBA4[port].w46[(p->l220 & 48) >> 4] = 1200;
    p->g.k = 0;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* a handler that does nothing */
void f_8C073EBE(TASK *t)
{
}

/* a handler: let go */
void f_8C073ED4(TASK *t)
{
    long unused4;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    f_8C06F114(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl[0] = p->fl[0] | 0x10000;
    p->b140 |= 60;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* a handler: grabbed, the fighter stands */
void f_8C073F8C(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    f_8C06F114(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl[0] = p->fl[0] | 0x20000;
    p->b140 &= 195;
    p->w2 = 672;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w52 = 600;
    g_8C27CBA4[port].w44 = 1200;
    g_8C27CBA4[port].w46[(p->l220 & 48) >> 4] = 1200;
    p->g.k = 0;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* a handler: thrown far */
void f_8C0740BC(TASK *t)
{
    unsigned char port;
    long unused8;
    long unused4;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    p->fl[0] = p->fl[0] | 0x40000;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w52 = 600;
    g_8C27CBA4[port].w46[(p->l220 & 48) >> 4] = 0;
    p->g.k = 1200;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    p->b140 |= 60;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* a handler: stunned */
void f_8C0741C0(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    f_8C06F114(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl2[0] |= 0x10000000;
    port = (p->l220 & 12) >> 2;
    g_8C27CBA4[port].w52 = 600;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* a handler */
void f_8C07428C(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xA0880000;
    p->fl[0] = p->fl[0] | 0x20880000;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* a handler */
void f_8C074328(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xA0900000;
    p->fl[0] = p->fl[0] | 0x20900000;
    p->w1276 = 10;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* a handler */
void f_8C0743D0(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0xA0A00000;
    p->fl[0] = p->fl[0] | 0x20A00000;
    p->l624 &= 1536;
    g_8C27CBA4[f_8C0A3644(p->l220)].b7 = 0;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

/* handler 70 */
void f_8C07446C(TASK *t)
{
    OBJ *p;

    p = t->work;
    f_8C06EF54(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->w1278 = 0;
    p->w1280 = 0;
    p->l624 &= 1536;
    f_8C0AB14E(p);
    f_8C095D36(p);
}

#ifdef KOFXI_PORT
long dummy_plays(long id);               /* port/src/dummy.c: it stands there, in training */
#endif

/* the fighter's own task: re-reads the pad unless the game is frozen */
void f_8C0744E0(TASK *t)
{
    OBJ *x;
    PADW *pl;
    long unused16;
    long unused12;
    long unused8;
    short *id;
    long obj;

    id = t->work;
    if ((pl = f_8C0A374A(*id)) != 0 && (x = f_8C0A3866(*id)) != 0 && (x->l220 & 512)) {
        if (!(g_8C35AB38[0] & 0x8000)) {
            switch (pl->st[(x->l220 & 48) >> 4]) {
            case 0:
            case 2:
            case 3:
            case 4:
            case 10:
            case 11:
            case 12:
            case 13:
                if (!(x->fl2[1] & 0x08000100)) {
#ifdef KOFXI_PORT
                    if (dummy_plays(x->l220)) {
                        break;
                    }
#endif
                    f_8C0E24E4(x);
                }
                obj = f_8C07A3E2(x->l220);
                f_8C07AF22(obj);
                break;
            case 1:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                break;
            }
        }
    }
}

/* moves the pad's one-shot bits on to their held counterparts */
void f_8C0745C8(TASK *t)
{
    unsigned short f;
    unsigned char *id;
    long port;

    id = t->work;
    port = (*id & 12) >> 2;
    f = f_8C0A42C8(*id);
    if (f & 16) {
        f &= 0xFFCB;
        f_8C0A42F0(*id, f);
    }
    if (f & 8) {
        f &= 0xFFF7;
        f |= 32;
        f_8C0A42F0(*id, f);
    }
    if (f & 256) {
        f &= 0xFCBF;
        f_8C0A42F0(*id, f);
    }
    if (f & 128) {
        f &= 0xFF7F;
        f |= 512;
        f_8C0A42F0(*id, f);
    }
    if (f & 4096) {
        f &= 0xCBFF;
        f_8C0A42F0(*id, f);
    }
    if (f & 2048) {
        f &= 0xF7FF;
        f |= 8192;
        f_8C0A42F0(*id, f);
    }
    g_8C27CBA4[port].l12 = 0;
}

/* clears a draw bit on the fighter the player's task holds */
void f_8C074710(TASK *t)
{
    TASK *nt;
    unsigned char *id;
    OBJ *q;

    id = t->work;
    nt = g_8C27CBA4[*id].t84;
    q = nt->work;
    q->draw.w144 = q->draw.w144 & 0xFFDF;
    f_8C0AAB68(t);
}

/* a pass of the pad task: keeps last pass's inputs, then reads anew */
void f_8C074768(TASK *t)
{
    long i;
    PADW *w;
    short r;

    w = t->work;
    g_8C27CBA4[w->id].b16 = 0;
    f_8C0AA934(w);
    for (i = 0; i < g_8C27CBA4[w->id].b5; i++) {
        w->last[i] = w->cur[i];
        w->cur[i] = 255;
    }
    f_8C09EB60(w->buf);
    f_8C074AE8(t);
    f_8C075006(t);
    f_8C0AAA50(w);
    r = f_8C074824(t);
}

/* has the round's lead-in finished for this player: everyone on the bench ready,
   or the member on the floor back at rest */
short f_8C074824(TASK *t)
{
    long i;
    unsigned char st;
    PADW *w;
    TASK *mt;
    OBJ *q;

    w = t->work;
    if (!(g_8C35BF24 & 0x30000)) {
        return 0;
    }
    st = w->st[g_8C27CBA4[w->id].b3];
    if (g_8C35BF24 & 0x10000) {
        mt = g_8C27CBA4[w->id].tasks[g_8C27CBA4[w->id].b40[0]];
        q = mt->work;
        if (q->b1264 & 128) {
            for (i = 1; i < g_8C27CBA4[w->id].b5; i++) {
                mt = g_8C27CBA4[w->id].tasks[g_8C27CBA4[w->id].b40[i]];
                q = mt->work;
                if (!(q->b1264 & 128)) {
                    return 0;
                }
            }
        }
    }
    if (st == 9) {
        mt = g_8C27CBA4[w->id].tasks[g_8C27CBA4[w->id].b40[0]];
        q = mt->work;
        if (q->b1264 & 128) {
            for (i = 1; i < g_8C27CBA4[w->id].b5; i++) {
                mt = g_8C27CBA4[w->id].tasks[g_8C27CBA4[w->id].b40[i]];
                q = mt->work;
                if (!(q->b1264 & 128)) {
                    return 0;
                }
            }
        }
        f_8C0AAB68(t);
        return 1;
    }
    if (st == 2) {
        mt = g_8C27CBA4[w->id].tasks[g_8C27CBA4[w->id].b3];
        q = mt->work;
        if (q->w236 == 0 && q->w234 == g_8C27CBA4[w->id].team[g_8C27CBA4[w->id].b3].b1) {
            f_8C0AAB68(t);
            return 1;
        }
    }
    return 0;
}

/* once every member has been read, hands the result on */
void f_8C074AE8(TASK *t)
{
    long n;
    short r;
    PADW *w;

    w = t->work;
    if ((r = f_8C074B5C(w)) < 0) {
        return;
    }
    n = f_8C0A3BBE(w->id);
    if (n == g_8C27CBA4[w->id].b5) {
        f_8C074D20(w, r);
        return;
    }
    return;
}

/* the floor member's pending stance change, or -1 */
short f_8C074B5C(PADW *w)
{
    unsigned char a;
    unsigned char b;
    short r;
    unsigned char m;
    TASK *mt;
    OBJ *q;

    m = g_8C27CBA4[w->id].b3;
    mt = g_8C27CBA4[w->id].tasks[m];
    q = mt->work;
    r = -1;
    if (mt == 0) {
        return r;
    }
    if (q == 0) {
        return r;
    }
    if (q->fl2[0] & 0x01800000) {
        a = f_8C074C20(q);
        b = f_8C074C4C(q);
        r = a | b;
        q->fl2[0] = q->fl2[0] & 0xFE7FFFFF;
        return r;
    }
    return r;
}

unsigned char f_8C074C20(OBJ *q)
{
    if (q->fl2[0] & 0x800000) {
        return 0;
    }
    return 16;
}

/* is this the first team member with the stance bit set */
unsigned char f_8C074C4C(OBJ *p)
{
    long i;
    long unused12;
    unsigned char m;
    TASK *mt;
    OBJ *q;

    if (p->fl2[0] & 0x800000) {
        for (i = 0; i < g_8C27CBA4[(p->l220 & 12) >> 2].b5; i++) {
            m = g_8C27CBA4[(p->l220 & 12) >> 2].b40[i];
            if ((mt = g_8C27CBA4[(p->l220 & 12) >> 2].tasks[m]) != 0) {
                q = mt->work;
                if (q->fl2[0] & 0x800000) {
                    switch (i) {
                    case 0:
                        return 1;
                    case 1:
                        return 0;
                    }
                    break;
                }
            }
        }
    }
    return 1;
}

/* swaps the member on the floor for the one the stance change asks for */
void f_8C074D20(PADW *w, short r)
{
    long unused52;
    short d;
    short unused48;
    short unused46;
    unsigned char cur;
    unsigned char nxt;
    unsigned char lo;
    unsigned char hi;
    TASK *ct;
    TASK *ct2;
    OBJ *a;
    OBJ *qc;
    TASK *nt;
    TASK *nt2;
    OBJ *b;
    OBJ *qn;
    TASK *ot;
    short *x;

    hi = (r & 240) >> 4;
    lo = r & 15;
    cur = g_8C27CBA4[w->id].b3;
    nxt = g_8C27CBA4[w->id].b40[lo];
    ct = g_8C27CBA4[w->id].sub[cur];
    a = ct->work;
    ct2 = g_8C27CBA4[w->id].tasks[cur];
    qc = ct2->work;
    nt = g_8C27CBA4[w->id].sub[nxt];
    b = nt->work;
    nt2 = g_8C27CBA4[w->id].tasks[nxt];
    qn = nt2->work;
    if (nt == 0) {
        return;
    }
    if (nt2 == 0) {
        return;
    }
    w->last[nxt] = 7;
    qn->w242 = g_8C1296BC[hi];
    qn->draw.w144 = qn->draw.w144 | 32;
    qn->draw.w144 &= 0xFFDF;
    qn->draw.w144 = qn->draw.w144 & 0xFF7F;
    qn->draw.b73 = 0;
    qn->draw.b75 = 0;
    qn->draw.b89 = 0;
    qn->draw.b91 = 0;
    ot = f_8C0A37B8(qn->l220);
    x = ot->work;
    w->b19 = qc->b140;
    w->w20 = *x;
    d = -1248;
    if (w->b19 & 2) {
        d = -d;
    }
    qn->w0 = w->w20 + d;
    qn->w2 = 672;
    qn->l72 = 0;
    qn->l76 = 0;
    w->b19 = w->b19 ^ 2;
    qn->b140 = w->b19;
    if (w->b22 & 2) {
        w->last[nxt] = 6;
        qn->w242 = w->w28;
        if (!(qc->b140 & 2)) {
            w->w24 = -w->w24;
        }
        if (!(qc->b140 & 1)) {
            w->w26 = -w->w26;
        }
        qn->w0 = qc->w0 + w->w24;
        qn->w2 = qc->w2 + w->w26;
        qn->l72 = 0;
        qn->l76 = 0;
    }
}

/* the same for the floor member's other pending change */
void f_8C075006(TASK *t)
{
    long n;
    short r;
    PADW *w;

    w = t->work;
    if ((r = f_8C075090(w)) < 0) {
        return;
    }
    if ((n = f_8C0A3BBE(w->id)) > 0) {
        if (n == g_8C27CBA4[w->id].b5) {
            f_8C075262(w, r);
            return;
        }
        f_8C075244(w, r);
        return;
    }
    return;
}

/* the floor member's pending move, or -1; notes its kind in the player state */
short f_8C075090(PADW *w)
{
    unsigned char m;
    unsigned char a;
    unsigned char b;
    short r;
    TASK *mt;
    OBJ *q;

    m = g_8C27CBA4[w->id].b3;
    mt = g_8C27CBA4[w->id].tasks[m];
    q = mt->work;
    r = -1;
    if (mt == 0) {
        return r;
    }
    if (q == 0) {
        return r;
    }
    if (q->fl2[0] & 0x7F8000) {
        g_8C27CBA4[w->id].b16 = 1;
        if (q->fl2[0] & 0x150000) {
            g_8C27CBA4[w->id].b16 = 2;
        }
        if (q->fl2[0] & 0x600000) {
            g_8C27CBA4[w->id].b16 = 3;
        }
        a = f_8C0751B8(q);
        b = f_8C075216(q);
        r = a | b;
        q->fl2[0] = q->fl2[0] & 0xFF807FFF;
        return r;
    }
    return r;
}

unsigned char f_8C0751B8(OBJ *q)
{
    if (q->fl2[0] & 0x18000) {
        return 0;
    }
    if (q->fl2[0] & 0x60000) {
        return 16;
    }
    if (q->fl2[0] & 0x180000) {
        return 32;
    }
    return 48;
}

unsigned char f_8C075216(OBJ *q)
{
    if (q->fl2[0] & 0x2A8000) {
        return 0;
    }
    return 1;
}

void f_8C075244(PADW *w, short r)
{
    f_8C075262(w, r);
}

/* tags the floor member out and the next one in */
void f_8C075262(PADW *w, short r)
{
    long unused96;
    short d;
    short unused92;
    unsigned char cur;
    unsigned char nxt;
    unsigned char lo;
    unsigned char hi;
    TASK *tn1;
    TASK *tn2;
    OBJ *bn;
    OBJ *qn;
    TASK *tc1;
    TASK *tc2;
    OBJ *ac;
    OBJ *qc;
    TASK *ot;
    short *x;
    short tA[4] = {64, 83, 72, 76};
    long tB[4] = {3, 10, 12, 3};
    long tC[4] = {4, 11, 13, 9};
    PLAYER *pa;
    PLAYER *pb;

    pa = &g_8C27CBA4[w->id];
    pb = &g_8C27CBA4[f_8C0A3614(w->id)];
    hi = (r & 240) >> 4;
    lo = (r & 15) + 1;
    cur = g_8C27CBA4[w->id].b3;
    nxt = g_8C27CBA4[w->id].b40[lo];
    tc1 = g_8C27CBA4[w->id].sub[cur];
    ac = tc1->work;
    tc2 = g_8C27CBA4[w->id].tasks[cur];
    qc = tc2->work;
    tn1 = g_8C27CBA4[w->id].sub[nxt];
    bn = tn1->work;
    tn2 = g_8C27CBA4[w->id].tasks[nxt];
    qn = tn2->work;
    ot = f_8C0A37B8(qn->l220);
    x = ot->work;
    if (tc1 == 0) {
        return;
    }
    if (tc2 == 0) {
        return;
    }
    if (tn1 == 0) {
        return;
    }
    if (tn2 == 0) {
        return;
    }
    w->last[cur] = tC[hi];
    qc->draw.w144 = qc->draw.w144 | 32;
    qc->draw.b73 = 0;
    qc->draw.b75 = 0;
    qc->draw.b89 = 0;
    qc->draw.b91 = 0;
    w->last[nxt] = tB[hi];
    qn->w242 = tA[hi];
    qn->draw.w144 = qn->draw.w144 & 0xFFDF;
    qn->draw.w144 = qn->draw.w144 & 0xFF7F;
    qn->draw.b73 = 0;
    qn->draw.b75 = 0;
    qn->draw.b89 = 0;
    qn->draw.b91 = 0;
    w->b19 = qc->b140;
    tn1 = g_8C27CBA4[w->id].sub[nxt];
    switch (hi) {
    case 0:
    case 2:
        w->w20 = pa->w496;
        d = 820;
        if (w->b19 & 2) {
            d = -d;
        }
        qn->w0 = w->w20 + d;
        qn->b140 = w->b19;
        break;
    case 1:
        w->w20 = pb->w496;
        d = 820;
        if (w->b19 & 2) {
            d = -d;
        }
        qn->w0 = w->w20 + d;
        qn->b140 = w->b19;
        break;
    case 3:
        d = 820;
        qn->b140 = w->b19 & 253;
        if (qc->w0 < pb->w496) {
            w->w20 = g_8C27CA84;
            qn->w0 = w->w20 - d;
            qn->b140 |= 2;
        } else {
            w->w20 = g_8C27CA86;
            qn->w0 = w->w20 + d;
        }
        break;
    default:
        w->w20 = pa->w496;
        d = 820;
        if (w->b19 & 2) {
            d = -d;
        }
        qn->w0 = w->w20 + d;
        qn->b140 = w->b19;
        break;
    }
    qn->w2 = 672;
    qn->l72 = 0;
    qn->l76 = 0;
    g_8C27CBA4[w->id].t84 = tn2;
    g_8C27CBA4[w->id].b3 = nxt;
    g_8C27CBA4[w->id].w52 = 600;
    if (hi == 3) {
        f_8C07587A(w->id);
    } else {
        f_8C0757D4(w->id, 0, lo);
    }
}

/* swaps two places in the team order */
void f_8C0757D4(long id, long a, long b)
{
    long x;
    long y;

    x = g_8C27CBA4[id].b40[a];
    y = g_8C27CBA4[id].b40[b];
    g_8C27CBA4[id].b40[a] = y;
    g_8C27CBA4[id].b40[b] = x;
    g_8C27CBA4[id].team[x].b16 = b;
    g_8C27CBA4[id].team[y].b16 = a;
}

/* rotates the team order: the first member goes to the back */
void f_8C07587A(long id)
{
    long unused12;
    long i;
    long unused4;
    long m;

    m = g_8C27CBA4[id].b40[0];
    for (i = 1; i < 3; i++) {
        g_8C27CBA4[id].b40[i - 1] = g_8C27CBA4[id].b40[i];
    }
    g_8C27CBA4[id].b40[2] = m;
    for (i = 0; i < 3; i++) {
        m = g_8C27CBA4[id].b40[i];
        g_8C27CBA4[id].team[m].b16 = i;
    }
}

void f_8C075936(TASK *t)
{
    return;
}

void f_8C075952(OBJ *p)
{
    f_8C0DC6B4(p);
    return;
}

/* notes in the player state which way the fighter came in */
void f_8C075974(OBJ *p)
{
    long unused0;

    switch (p->b1004) {
    case 0:
    case 16:
    case 32:
    case 48:
        g_8C27CBA4[(p->l220 & 12) >> 2].b43 = 0;
        break;
    case 64:
        g_8C27CBA4[(p->l220 & 12) >> 2].b43 = 1;
        break;
    case 80:
        g_8C27CBA4[(p->l220 & 12) >> 2].b43 = 2;
        break;
    case 96:
        g_8C27CBA4[(p->l220 & 12) >> 2].b43 = 3;
        break;
    }
}

/* a fighter task pass: takes up a pending character change, then the next action */
void f_8C075A2C(TASK *t)
{
    long port;
    short act;
    OBJ *a;
    OBJ *q;
    TASK *nt;
    unsigned short pad;

    a = t->work;
    port = (a->l220 & 12) >> 2;
    nt = f_8C0A377A(a->l220);
    q = nt->work;
    if (q->fl2[0] & 0x08000000) {
        if (q->w236 == 0) {
            q->l228 = q->l224;
            q->w234 = f_8C0A4A38(q->l228);
            q->l156 = f_8C0BCA62(q->w234);
            q->fl2[0] &= 0xF7FFFFFF;
            q->w240 = q->w232;
            f_8C06E3A8(q);
        }
    }
    f_8C076870(q);
    g_8C27CBA4[port].w496 = q->w0;
    if ((act = f_8C0A4410(q)) != -1) {
        pad = f_8C0A42C8(q->l220);
        if (pad & 8224) {
            q->w244 = act;
        } else {
            q->w240 = act;
            f_8C06E3A8(q);
        }
    }
    f_8C075952(q);
    return;
}

/* a fighter task pass while the team is being tagged */
void f_8C075B82(TASK *t)
{
    long port;
    long unused44;
    short act;
    long unused36;
    long unused32;
    PADW *pw;
    OBJ *a;
    OBJ *q;
    OBJ *fl;
    char go;
    long unused8;
    TASK *nt;
    TASK *tt;

    go = 1;
    a = t->work;
    nt = f_8C0A377A(a->l220);
    q = nt->work;
    pw = f_8C0A36EA(q->l220);
    port = (a->l220 & 12) >> 2;
    tt = g_8C27CBA4[port].t84;
    fl = tt->work;
    f_8C076870(q);
    if (q->w236 == 81) {
        q->b246 = 8;
    } else if (q->w236 == 159 || (q->fl2[0] & 0x10000000)) {
        if (fl == q) {
            q->b246 = 2;
            q->w240 = 0;
            f_8C06E3A8(q);
            q->fl2[0] &= 0xEFFFFFFF;
            pw->b22 &= 252;
            go = 0;
        } else {
            q->fl2[0] &= 0xEFFFFFFF;
            q->b246 = 8;
            go = 0;
        }
    } else if (q->w236 == 0) {
        if (fl == q) {
            q->b246 = 2;
            pw->b22 &= 252;
        } else {
            q->fl2[0] &= 0xEFFFFFFF;
            q->b246 = 8;
            go = 0;
        }
    } else if (q->w236 == 5) {
        if (fl == q) {
            q->b246 = 2;
            pw->b22 &= 252;
        } else {
            q->fl2[0] &= 0xEFFFFFFF;
            q->b246 = 8;
            go = 0;
        }
    } else if (q->fl[2] & 1) {
        q->b246 = 2;
        pw->b22 &= 252;
    } else if (q->fl[2] & 512) {
        q->b246 = 2;
        pw->b22 &= 252;
    }
    if (go) {
        if ((act = f_8C0A44B4(q)) != -1) {
            q->w240 = act;
            f_8C06E3A8(q);
        }
    }
    f_8C075952(q);
    return;
}

/* a fighter task pass in a round: the move asked for, a special, then a queued action */
void f_8C075DC8(TASK *t)
{
    long port;
    long unused36;
    short act;
    long unused28;
    long unused24;
    long unused20;
    OBJ *a;
    OBJ *q;
    long unused8;
    TASK *nt;
    char go;

    go = 1;
    a = t->work;
    nt = f_8C0A377A(a->l220);
    q = nt->work;
    port = (a->l220 & 12) >> 2;
    f_8C076870(q);
    if (q->w236 == 80 && f_8C083904(q->x616) > 0) {
        q->b246 = 6;
        q->w240 = 149;
        f_8C06E3A8(q);
        go = 0;
    }
    if (go) {
        if ((act = f_8C0AE4EE(q)) != -1) {
            q->w240 = act;
            f_8C06E3A8(q);
            go = 0;
        }
    }
    if (go) {
        if ((act = f_8C09DF02(q)) != -1) {
            q->w240 = act;
            f_8C06E3A8(q);
            go = 0;
        }
    }
    if (go) {
        if (q->w242 != 0xFFFF) {
            q->w240 = q->w242;
            f_8C06E3A8(q);
            go = 0;
        }
    }
    f_8C075952(q);
    return;
}

/* the same pass for a fighter that falls back on its idle choice */
void f_8C075F0C(TASK *t)
{
    long port;
    long unused36;
    short act;
    long unused28;
    long unused24;
    long unused20;
    OBJ *a;
    OBJ *q;
    long unused8;
    TASK *nt;
    char go;

    go = 1;
    a = t->work;
    nt = f_8C0A377A(a->l220);
    q = nt->work;
    port = (a->l220 & 12) >> 2;
    f_8C076870(q);
    if ((act = f_8C0AE4EE(q)) != -1) {
        q->w240 = act;
        f_8C06E3A8(q);
        go = 0;
    }
    if (go) {
        if ((act = f_8C09DF02(q)) != -1) {
            q->w240 = act;
            f_8C06E3A8(q);
            go = 0;
        }
    }
    if (go) {
        if (q->w242 != 0xFFFF) {
            q->w240 = q->w242;
            f_8C06E3A8(q);
            go = 0;
        }
    }
    if (go) {
        f_8C0764B8(q);
    }
    f_8C075952(q);
}

/* a fighter task pass while it gets back up */
void f_8C076004(TASK *t)
{
    long unused36;
    short act;
    long unused28;
    long unused24;
    long unused20;
    OBJ *a;
    OBJ *q;
    long unused8;
    TASK *nt;
    char go;

    go = 1;
    a = t->work;
    nt = f_8C0A377A(a->l220);
    q = nt->work;
    f_8C076870(q);
    if (q->w236 == 65) {
        if (f_8C083904(q->x616) > 0) {
            q->b246 = 2;
        }
    } else if (q->w236 == 69) {
        if (f_8C083904(q->x616) > 0) {
            q->b246 = 2;
        }
    } else if (q->w236 == 77) {
        if (f_8C083904(q->x616) > 0) {
            q->b246 = 2;
        }
    } else if (q->w236 == 0) {
        q->b246 = 2;
    } else if (q->w236 == 5) {
        q->b246 = 2;
    } else if (q->fl[2] & 512) {
        q->b246 = 2;
    }
    if ((act = f_8C0A4518(q)) != -1) {
        q->w240 = act;
        f_8C06E3A8(q);
    }
    f_8C075952(q);
}

/* a pass for a fighter on the bench */
void f_8C076154(TASK *t)
{
    short act;
    OBJ *a;
    OBJ *q;
    char go;

    go = 1;
    a = t->work;
    q = f_8C0A3806(a->l220);
    f_8C076870(q);
    if ((act = f_8C0A4580(q)) != -1) {
        q->w240 = act;
        f_8C06E3A8(q);
    }
    f_8C0764B8(q);
    f_8C075952(q);
}

/* a pass for a fighter coming in on a tag */
void f_8C0761C0(TASK *t)
{
    short act;
    OBJ *a;
    OBJ *q;
    char unused3;

    a = t->work;
    q = f_8C0A3806(a->l220);
    f_8C076870(q);
    if (q->w236 == 84) {
        if (f_8C083904(q->x616)) {
            q->b140 &= 195;
            q->b246 = 2;
        }
    } else if (q->w236 == 0) {
        q->b140 &= 195;
        q->b246 = 2;
    } else if (q->w236 == 5) {
        q->b140 &= 195;
        q->b246 = 2;
    } else if (q->fl[2] & 512) {
        q->b140 &= 195;
        q->b246 = 2;
    } else if (q->fl[1] & 2) {
        q->b140 &= 195;
        q->b246 = 2;
    }
    if ((act = f_8C0A45E4(q)) != -1) {
        q->w240 = act;
        f_8C06E3A8(q);
    }
    f_8C075952(q);
}

/* a pass for a fighter waiting to come in */
void f_8C076304(TASK *t)
{
    short act;
    OBJ *a;
    OBJ *q;

    a = t->work;
    q = f_8C0A3806(a->l220);
    f_8C076870(q);
    if ((act = f_8C0A466C(q)) != -1) {
        q->w240 = act;
        f_8C06E3A8(q);
    }
    f_8C0764B8(q);
    f_8C075952(q);
}

/* a pass for a fighter leaving on a tag */
void f_8C07636C(TASK *t)
{
    short act;
    OBJ *a;
    OBJ *q;
    char unused3;

    a = t->work;
    q = f_8C0A3806(a->l220);
    f_8C076870(q);
    if (q->w236 == 73) {
        if (f_8C083904(q->x616)) {
            q->b246 = 2;
        }
    } else if (q->w236 == 0) {
        q->b246 = 2;
    } else if (q->w236 == 5) {
        q->b246 = 2;
    } else if (q->fl[2] & 512) {
        q->b246 = 2;
    }
    if ((act = f_8C0A46D0(q)) != -1) {
        q->w240 = act;
        f_8C06E3A8(q);
    }
    f_8C075952(q);
}

/* a pass for a fighter out of the round */
void f_8C076450(TASK *t)
{
    short act;
    OBJ *a;
    OBJ *q;

    a = t->work;
    q = f_8C0A3806(a->l220);
    f_8C076870(q);
    if ((act = f_8C0A4734(q)) != -1) {
        q->w240 = act;
        f_8C06E3A8(q);
    }
    f_8C0764B8(q);
    f_8C075952(q);
}

/* a fighter that drifts off the screen's edge walks back in */
void f_8C0764B8(OBJ *p)
{
    short *pos;
    short lo;
    short hi;

    lo = g_8C27CAB8 - 128;
    hi = g_8C27CABA + 128;
    pos = &p->w0;
    p->b140 |= 48;
    if (*pos < lo) {
        p->b246 = 5;
        p->w240 = 87;
        f_8C06E3A8(p);
        return;
    }
    if (*pos > hi) {
        p->b246 = 5;
        p->w240 = 87;
        f_8C06E3A8(p);
        return;
    }
}

/* a pass for a fighter in its win pose: kept on the screen */
void f_8C07655C(TASK *t)
{
    short act;
    OBJ *a;
    OBJ *q;
    char go;

    go = 1;
    a = t->work;
    q = f_8C0A3806(a->l220);
    f_8C076870(q);
    q->draw.w144 |= 32;
    f_8C07F328(q);
    q->l624 |= 4;
    if (q->w0 < g_8C27CAB8) {
        q->w0 = g_8C27CAB8 - 320;
    } else if (q->w0 > g_8C27CABA) {
        q->w0 = g_8C27CABA + 320;
    }
    if (q->fl2[0] & 0x08000000) {
        q->l228 = q->l224;
        q->w234 = f_8C0A4A38(q->l228);
        q->l156 = f_8C0BCA62(q->w234);
        q->fl2[0] &= 0xF7FFFFFF;
        q->w240 = q->w232;
        f_8C06E3A8(q);
        go = 0;
    }
    if (go) {
        if ((act = f_8C0AE4EE(q)) != -1) {
            q->w240 = act;
            f_8C06E3A8(q);
            go = 0;
        }
    }
    if (go) {
        if ((act = f_8C09DF02(q)) != -1) {
            q->w240 = act;
            f_8C06E3A8(q);
            go = 0;
        }
    }
    if (go) {
        if (q->w242 != 0xFFFF) {
            q->w240 = q->w242;
            f_8C06E3A8(q);
            go = 0;
        }
    }
    f_8C075952(q);
}

/* a pass for a fighter in its lose pose */
void f_8C076728(TASK *t)
{
    short unused14;
    OBJ *a;
    OBJ *q;
    char go;

    go = 1;
    a = t->work;
    q = f_8C0A3806(a->l220);
    f_8C076870(q);
    q->draw.w144 |= 32;
    f_8C07F328(q);
    q->l624 |= 4;
    q->b140 |= 60;
    if (q->w0 < g_8C27CAB8) {
        q->w0 = g_8C27CAB8 - 320;
    } else if (q->w0 > g_8C27CABA) {
        q->w0 = g_8C27CABA + 320;
    }
    if (q->w242 != 0xFFFF) {
        q->w240 = q->w242;
        f_8C06E3A8(q);
    }
    f_8C075952(q);
}

/* runs a fighter's per-frame systems */
void f_8C076808(OBJ *p)
{
    if (p->l220 & 768) {
        f_8C0A5BF0(p);
    }
    f_8C087CAA(p);
    f_8C0B1A16(p);
    f_8C0B1A64(p);
    f_8C0B1AB4(p);
    f_8C0B1B94(p);
}

/* the start of a fighter pass: clears last frame's flags, reads its input */
void f_8C076870(OBJ *p)
{
    p->fl2[0] &= 0xBFFFFFFF;
    if (p->fl2[0] & 32) {
        p->fl2[0] |= 0x40000000;
    }
    p->fl2[0] &= 0x7FFFFFFF;
    p->fl2[0] &= ~32;
    p->fl2[0] &= ~64;
    p->fl2[0] &= ~128;
    p->fl2[1] &= 0xFBFFFFFF;
    p->w660 = p->w658;
    p->fl[2] &= 0xFF7BFFFF;
    if (0) {
    }
    if (0) {
    }
    if (0) {
    }
    f_8C0773F8(p);
    f_8C076EAC(p);
    f_8C076EDE(p);
    p->fl2[1] = p->fl2[1] | 256;
    if (!(g_8C35BF24 & 0x10100)) {
        if (g_8C35BF24 & 4) {
            p->fl2[1] = p->fl2[1] & ~256;
        }
    }
    p->fl2[1] &= 0xF7FFFFFF;
    if (p->fl2[0] & 0x08000000) {
        p->fl2[1] |= 0x08000000;
    }
    f_8C0A4A78(p);
    f_8C09EB60(&p->x1156[0]);
    f_8C07CBD8();
    if (!(p->l624 & 0xDB600)) {
        p->w1282--;
    }
    if (p->w1282 <= 0) {
        p->w1282 = 0;
    }
}

/* holds the fighter's input while a pad timer runs down */
void f_8C076A18(OBJ *p)
{
    unsigned long port;

    p->fl2[1] = p->fl2[1] | 16384;
    if (p->fl2[1] & 0x08000100) {
        return;
    }
    if (g_8C35AB38[1] & 1024) {
        return;
    }
    port = (p->l220 & 12) >> 2;
    if (g_8C35AB38[0] & 16384) {
        g_8C27CBA4[port].w44 = 0;
    }
    if (g_8C27CBA4[port].w44) {
        g_8C27CBA4[port].w44--;
        return;
    }
    p->fl2[1] = p->fl2[1] & ~16384;
}

/* counts down a repeat timer and reloads it */
void f_8C076ACA(OBJ *p)
{
    RPT *s;

    if (p->fl2[1] & 16384) {
        return;
    }
    s = &p->g;
    if (s->n) {
        s->n--;
        return;
    }
    s->n = s->reload;
    s->a52[0][2] = 1;
}

/* holds the bench timer for the member that comes in next */
void f_8C076B22(OBJ *p)
{
    long port;
    long slot;

    p->fl2[1] = p->fl2[1] | 0x8000;
    if (p->fl2[1] & 0x08000100) {
        return;
    }
    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    if (g_8C27CBA4[port].b40[1] == slot) {
        if (g_8C27CBA4[port].team[slot].w8 == -1) {
            g_8C27CBA4[port].w46[slot] = 1200;
        } else if (g_8C27CBA4[port].b5 == 1) {
            g_8C27CBA4[port].w46[slot] = 1200;
        }
    }
    p->fl2[1] = p->fl2[1] & 0xFFFF7FFF;
}

/* the tag-in gauge: runs down on the floor member, builds up on the bench */
void f_8C076C02(OBJ *p)
{
    unsigned long port;
    long slot;
    RPT *r;

    if (p->fl2[1] & 0x8000) {
        return;
    }
    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    r = &p->g;
    if (g_8C27CBA4[port].b40[0] == slot) {
        if (r->k != 0) {
            r->k--;
            if (r->k == 0) {
                g_8C27CBA4[port].w46[slot] = 1200;
            }
            if (r->k < 0) {
                r->k = 0;
            }
        }
    } else if (g_8C27CBA4[port].team[slot].w8 == -1) {
        r->k = 0;
        g_8C27CBA4[port].w46[slot] = 1200;
    } else if (g_8C27CBA4[port].w46[slot] != 1200) {
        r->k++;
        if (r->k > 2400) {
            r->k = 2400;
        }
    }
}

/* the next member's tag-in: waits on the bench timer */
void f_8C076D44(OBJ *p)
{
    long port;
    unsigned char m;
    TASK *t1;
    TASK *t2;
    OBJ *q1;
    OBJ *q2;
    RPT *r;

    p->fl2[1] = p->fl2[1] | 0x10000;
    port = (p->l220 & 12) >> 2;
    t1 = g_8C27CBA4[port].tasks[g_8C27CBA4[port].b3];
    if (t1 == 0) {
        return;
    }
    m = g_8C27CBA4[port].b40[1];
    t2 = g_8C27CBA4[port].tasks[m];
    if (t2 == 0) {
        return;
    }
    q1 = t1->work;
    if (q1 == p) {
        return;
    }
    q2 = t2->work;
    r = &q2->g;
    if (p->fl2[1] & 0x08000100) {
        return;
    }
    if (g_8C35BF24 & 0x10100) {
        return;
    }
    if (q2->b1264 & 128) {
        return;
    }
    if (!(q2->fl[0] & 0x8000)) {
        return;
    }
    if (g_8C27CBA4[port].w52) {
        g_8C27CBA4[port].w52--;
        return;
    }
    p->fl2[1] = p->fl2[1] & 0xFFFEFFFF;
}

void f_8C076EAC(OBJ *p)
{
    if (p->w1278 > 0) {
        p->w1278--;
    }
    if (p->w1278 <= 0) {
        p->w1278 = 0;
    }
}

void f_8C076EDE(OBJ *p)
{
    if (p->w1280 > 0) {
        p->w1280--;
    }
    if (p->w1280 <= 0) {
        p->w1280 = 0;
    }
}

#ifdef KOFXI_PORT                       /* port/src/training.c. The sides are of who is hit */
int training_no_stun(long side);
int training_no_death(long side);
void training_fighter(long side, long member, long action);
void training_damage(long side, long damage);
void training_stun(long side, long stun);
#endif

/* a fighter's gauges after the frame: health, then the rest */
void f_8C076F10(OBJ *p)
{
#ifdef KOFXI_PORT
    training_fighter((p->l220 & 12) >> 2, (p->l220 & 48) >> 4, p->w242);
#endif
    f_8C0770F8(p);
    f_8C076F60(p);
    f_8C077108(p);
    f_8C07731A(p);
    f_8C07720E(p);
    f_8C0774C8(p);
    f_8C0775C8(p);
    f_8C07768C(p);
    f_8C07775A(p);
    f_8C07782E(p);
    f_8C077838(p);
}

/* takes the frame's damage off the member's health; at zero, the member is out */
void f_8C076F60(OBJ *p)
{
    short dmg;
    long port;
    long slot;
    long m;
    PLAYER *pl;
    MEMBER *mb;

    if (p->b1264 & 128) {
        return;
    }
    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    pl = &g_8C27CBA4[port];
    mb = &pl->team[slot];
    m = pl->b3;
    dmg = p->g.a2;
    p->g.a2 = 0;
    if (g_8C35BF24 & 0x10100) {
        return;
    }
    if (dmg != 0) {
#ifdef KOFXI_PORT
        training_damage(port, -dmg);
#endif
        mb->w8 += dmg;
        if (dmg > 0 && mb->w8 >= mb->w10) {
            mb->w8 = mb->w10;
        }
        if (mb->w8 > 112) {
            mb->w8 = 112;
        }
        if (mb->w8 < 0) {
#ifdef KOFXI_PORT
            if (training_no_death(port)) {
                mb->w8 = 0;
                return;
            }
#endif
            if (p->g.b69) {
                mb->w8 = 0;
                return;
            }
            mb->w8 = -1;
            p->b1264 |= 128;
            p->g.a52[0][0] += 112;
            if ((g_8C27CB5D & 3) != 3) {
                f_8C0958A0(f_8C0A3614(port));
                f_8C0958D4(port, slot);
            }
        }
        if (p->b1264 & 128) {
            p->g.a70 -= 32;
            p->g.a72 = f_8C0A557C(p->g.a72, 4);
        }
    }
}

void f_8C0770F8(OBJ *p)
{
    return;
}

/* health regenerates on the bench */
void f_8C077108(OBJ *p)
{
    short rg;
    long port;
    long slot;
    long m;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    if (g_8C35BF24 & 0x10100) {
        return;
    }
    if (p->b1264 & 128) {
        return;
    }
    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    pl = &g_8C27CBA4[port];
    mb = &pl->team[slot];
    s = &p->g;
    m = pl->b3;
    if (m != slot) {
        if (p->fl2[1] & 0x10000) {
            return;
        }
        if (mb->w10 == mb->w8) {
            pl->w52 = 600;
            return;
        }
        rg = s->a8;
        s->a4--;
        if (s->a4 < 0) {
            s->a4 = s->a6;
            mb->w8 += rg;
            if (mb->w8 > mb->w10) {
                mb->w8 = mb->w10;
            }
        }
    }
}

/* the recoverable part of the health bar follows the damage */
void f_8C07720E(OBJ *p)
{
    short g;
    long port;
    long slot;
    long m;
    PLAYER *pl;
    MEMBER *mb;
    long unused0;

    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    pl = &g_8C27CBA4[port];
    mb = &pl->team[slot];
    m = pl->b3;
    g = p->g.a10;
    p->g.a10 = 0;
    if (mb->w8 < 0) {
        mb->w10 = -1;
        return;
    }
    if (p->b1264 & 128) {
        mb->w10 = mb->w8;
        return;
    }
    if (g_8C35BF24 & 0x10100) {
        mb->w10 = mb->w8;
        return;
    }
    if (m == slot && g) {
        mb->w10 += g;
        if (mb->w10 <= mb->w8) {
            mb->w10 = mb->w8;
        }
        if (mb->w10 > 112) {
            mb->w10 = 112;
        }
        if (mb->w10 < 0) {
            mb->w10 = -1;
            return;
        }
    }
}

/* the recoverable bar grows back on the bench */
void f_8C07731A(OBJ *p)
{
    long port;
    long slot;
    short rg;
    MEMBER *mb;
    RPT *s;

    if (p->b1264 & 128) {
        return;
    }
    if (g_8C35BF24 & 0x10100) {
        return;
    }
    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    mb = &g_8C27CBA4[port].team[slot];
    s = &p->g;
    rg = s->a16;
    s->a12--;
    if (s->a12 < 0) {
        s->a12 = s->a14;
        mb->w10 += rg;
        if (mb->w10 <= mb->w8) {
            mb->w10 = mb->w8;
        }
        if (mb->w10 > 112) {
            mb->w10 = 112;
        }
        if (mb->w10 < 0) {
            mb->w10 = -1;
        }
    }
}

/* the guard-break timer */
void f_8C0773F8(OBJ *p)
{
    long unused20;
    long port;
    long slot;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    pl = &g_8C27CBA4[port];
    mb = &pl->team[slot];
    s = &p->g;
    if (p->b1264 & 128) {
        return;
    }
    if (g_8C35BF24 & 0x10100) {
        return;
    }
    p->fl2[1] |= 512;
    if (s->a20) {
        s->a20--;
    }
    if (p->b1264 & 192) {
        return;
    }
    if (s->a20 == 0) {
        p->fl2[1] &= ~512;
    }
}

/* takes the frame's stun damage; at zero the fighter is dizzy */
void f_8C0774C8(OBJ *p)
{
    short v;
    long port;
    long slot;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    pl = &g_8C27CBA4[port];
    mb = &pl->team[slot];
    s = &p->g;
    v = p->g.a22;
    p->g.a22 = 0;
#ifdef KOFXI_PORT
    if (v && !(p->b1264 & 128) && !(g_8C35BF24 & 0x10100) && !(p->fl2[1] & 512)) {
        training_stun(port, -v);
    }
    if (training_no_stun(port)) {           /* SNK's switch for this, PIYO MUTEKI, is not looked at anywhere */
        mb->w12 = 112;
        return;
    }
#endif
    if (p->b1264 & 128) {
        return;
    }
    if (g_8C35BF24 & 0x10100) {
        return;
    }
    if (v != 0) {
        if (p->fl2[1] & 512) {
            return;
        }
        mb->w12 += v;
        if (mb->w12 < 0) {
            mb->w12 = 0;
            p->b1264 |= 64;
            g_8C27CBA4[(p->l220 & 12) >> 2].l12 |= 64;
        }
    }
}

/* the stun gauge fills back up */
void f_8C0775C8(OBJ *p)
{
    short v;
    long port;
    long slot;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    pl = &g_8C27CBA4[port];
    mb = &pl->team[slot];
    s = &p->g;
    if (p->b1264 & 128) {
        return;
    }
    if (g_8C35BF24 & 0x10100) {
        return;
    }
    v = s->a28;
    if (mb->w12 < 112) {
        s->a24--;
        if (s->a24 < 0) {
            s->a24 = s->a26;
            mb->w12 += v;
            if (mb->w12 > 112) {
                mb->w12 = 112;
            }
        }
    }
}

/* takes the frame's guard damage; at zero the guard breaks */
void f_8C07768C(OBJ *p)
{
    short v;
    long port;
    long slot;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    pl = &g_8C27CBA4[port];
    mb = &pl->team[slot];
    s = &p->g;
    v = s->a30;
    s->a30 = 0;
    if (v) {
        if (g_8C35BF24 & 0x10100) {
            return;
        }
        if (!(p->fl[2] & 512)) {
            return;
        }
        if (p->b1264 & 160) {
            return;
        }
        mb->w14 += v;
        if (mb->w14 < 0) {
            mb->w14 = 0;
            p->b1264 |= 32;
        }
    }
}

/* the guard gauge fills back up */
void f_8C07775A(OBJ *p)
{
    short v;
    long port;
    long slot;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    pl = &g_8C27CBA4[port];
    mb = &pl->team[slot];
    s = &p->g;
    if (p->b1264 & 128) {
        return;
    }
    if (g_8C35BF24 & 0x10100) {
        return;
    }
    if (mb->w14 < 112) {
        v = s->a36;
        s->a32--;
        if (s->a32 < 0) {
            s->a32 = s->a34;
            mb->w14 += v;
            if (mb->w14 > 112) {
                mb->w14 = 112;
            }
        }
    }
}

void f_8C07782E(OBJ *p)
{
}

/* the power gauge fills by itself, at half speed past one stock */
void f_8C077838(OBJ *p)
{
    short v;
    long port;
    long slot;
    long m;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    pl = &g_8C27CBA4[port];
    mb = &pl->team[slot];
    s = &p->g;
    m = pl->b3;
    if (p->b1264 & 128) {
        return;
    }
    if (!(g_8C35BF24 & 4)) {
        return;
    }
    if (g_8C35BF24 & 0x10100) {
        return;
    }
    if (m != slot) {
        return;
    }
    if (pl->l60 >= 112) {
        v = s->a44 / 2;
    } else {
        v = s->a44;
    }
    if (pl->l60 < 224) {
        s->a40--;
        if (s->a40 < 0) {
            s->a40 = s->a42;
            pl->l60 += v;
            if (pl->l60 > 224) {
                pl->l60 = 224;
            }
        }
    }
}

/* hands over the action queued in w242, or -1 */
short f_8C07794C(OBJ *p)
{
    short a;

    if (!(p->fl[2] & 0x08000000)) {
        if (p->w242 != 0xFFFF) {
            a = p->w242;
            p->w242 = 0xFFFF;
            return a;
        }
    }
    return -1;
}

/* hands over the action queued in w244, or -1 */
short f_8C07799C(OBJ *p)
{
    short a;

    if (!(p->fl[2] & 0x08000000)) {
        if (p->w244 != 0xFFFF) {
            a = p->w244;
            p->w244 = 0xFFFF;
            return a;
        }
    }
    return -1;
}

/* the action f_8C080A6C picks, or -1 while the fighter is frozen */
short f_8C0779EC(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = f_8C080A6C(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

/* the action f_8C080D84 picks, or -1 while the fighter is frozen */
short f_8C077A44(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = f_8C080D84(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

/* the action f_8C080D10 picks, or -1 while the fighter is frozen */
short f_8C077A9C(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = f_8C080D10(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

/* a throw taken out of a grab, or -1 */
short f_8C077AF4(OBJ *p)
{
    short r;
    short a;
    PADW *pw;

    pw = f_8C0A36EA(p->l220);
    if ((r = f_8C077B92(p)) != 0) {
        return -1;
    }
    if ((pw->b22 & 1) && (pw->b22 & 2)) {
        p->b246 = 6;
        return -1;
    }
    if (f_8C083904(p->x616) == 0) {
        return -1;
    }
    p->b246 = 6;
    a = 148;
    return a;
}

/* may the grab be broken now: 0 yes, -1 no */
short f_8C077B92(OBJ *p)
{
    PADW *pw;

    pw = f_8C0A36EA(p->l220);
    if (p->w236 == 78) {
        return 0;
    }
    if ((pw->b22 & 1) && (pw->b22 & 2)) {
        return 0;
    }
    return -1;
}

short f_8C077BFC(OBJ *p)
{
    long unused4;
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = f_8C080CD0(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

short f_8C077C4E(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = f_8C080842(p)) == 0xFFFF) {
        return -1;
    }
    p->b246 = 2;
    p->b1405 = 0;
    return a;
}

short f_8C077CB6(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = f_8C07FFD8(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

short f_8C077D12(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if (p->fl[2] & 1) {
        return -1;
    }
    if ((a = f_8C080034(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

short f_8C077D82(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = f_8C080DD0(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

/* a turn-around, or the dash the pad asks for */
short f_8C077DE4(OBJ *p)
{
    unsigned short a;
    unsigned short pad;
    unsigned short pad2;
    long face;
    long obj;

    pad = 0;
    face = 0;
    if (!(p->fl2[1] & 0x08000100) && (a = f_8C080E08(p)) != 0xFFFF) {
        return a;
    }
    if (p->fl2[1] & 0x08000100) {
        pad = 0;
    } else {
        obj = f_8C07A3E2(p->l220);
        pad = f_8C07A47E(obj, 1);
    }
    if (f_8C077F4E(p)) {
        return -1;
    }
    if (p->fl[0] & 0x100000) {
        if (p->w1276 >= 0) {
            p->w1276--;
        }
        if (p->w1276 < 0) {
            obj = f_8C07A3E2(p->l220);
            pad2 = f_8C07A47E(obj, 4);
            if (!(pad2 & 1)) {
                face = 2;
            }
            if ((p->b140 ^ face) & 2) {
                if (!(pad & 4)) {
                    if (f_8C0B6440(p, 31, 0)) {
                        return 31;
                    }
                }
            } else {
                if (!(pad & 8)) {
                    if (f_8C0B6440(p, 31, 0)) {
                        return 31;
                    }
                }
            }
        }
    }
    return -1;
}

/* is the fighter free to move: 0, or -1 */
char f_8C077F4E(OBJ *p)
{
    if (p->fl[1] & 3) {
        return -1;
    }
    if (p->fl[2] & 0x08000400) {
        return -1;
    }
    return 0;
}

short f_8C077F92(OBJ *p)
{
    if (!(p->fl2[0] & 2)) {
        return 0;
    }
    f_8C0797C4(p, 2, 2, 15, 5, 0);
    return 0;
}

/* a normal attack: which one depends on the strength held and the stance */
short f_8C077FDC(OBJ *p)
{
    char c;
    short act;
    long lv;
    unsigned short pad;
    long obj;

    pad = 0;
    if (!(p->fl2[1] & 0x08000100)) {
        obj = f_8C07A3E2(p->l220);
        pad = f_8C07A47E(obj, 1);
    }
    if (p->fl[2] & 1) {
        return -1;
    }
    if ((c = f_8C0781C4(p)) != 0) {
        return -1;
    }
    if (f_8C083904(p->x616) == 0) {
        return -1;
    }
    lv = 0;
    if (p->fl[0] & 0x20000000) {
        lv = 1;
    }
    if (p->fl[0] & 0x40000000) {
        lv = 2;
    }
    p->b612++;
    p->fl2[1] |= 0x40000;
    f_8C080E40(p);
    if (p->fl[0] & 0x380000) {
        act = g_8C1296CC[lv];
        if (pad & 1) {
            act = g_8C1296D2[lv];
        }
        p->fl2[0] |= 2;
        f_8C077F92(p);
        p->fl2[0] &= ~2;
        return act;
    }
    act = g_8C1296C0[lv];
    if (pad & 1) {
        if (p->fl2[0] & 2) {
            act = g_8C1296D2[lv];
            f_8C077F92(p);
        }
        p->fl2[0] &= ~2;
        return act;
    }
    act = g_8C1296C6[lv];
    if (p->fl2[0] & 2) {
        act = g_8C1296CC[lv];
        f_8C077F92(p);
    }
    p->fl2[0] &= ~2;
    return act;
}

/* may a normal attack start now: 0, or -1 */
char f_8C0781C4(OBJ *p)
{
    if (p->fl[1] & 3) {
        return -1;
    }
    if (p->fl[2] & 0x08000400) {
        return -1;
    }
    if (p->fl[0] & 2112) {
        return -1;
    }
    if (p->fl[0] & 32) {
        return 0;
    }
    return -1;
}

/* a command normal: the strength comes from the direction held, toward or away */
short f_8C07822E(OBJ *p)
{
    char c;
    short act;
    long lv;
    unsigned short pad;
    long obj;
    short unused2;
    unsigned char held;
    unsigned char face;

    act = -1;
    pad = 0;
    obj = f_8C07A3E2(p->l220);
    if (!(p->fl2[1] & 0x08000100)) {
        obj = f_8C07A3E2(p->l220);
        pad = f_8C07A47E(obj, 1);
    }
    if (p->fl[2] & 1) {
        return -1;
    }
    if ((c = f_8C0784D0(p)) != 0) {
        return -1;
    }
    if (!pad) {
        p->fl2[1] &= 0xFFFBFFFF;
    }
    if (!(p->fl2[1] & 0x40000)) {
        if (p->b612 < 2) {
            if (pad & 1) {
                p->fl[0] &= 0x9FFFFFFF;
                lv = 0;
                face = 0;
                held = 0;
                if (p->b140 & 2) {
                    face = 1;
                }
                if (f_8C07A47E(obj, 4)) {
                    held = 1;
                }
                if (face ^ held) {
                    if (pad == 5) {
                        p->fl[0] |= 0x40000000;
                        lv = 2;
                    } else if (pad == 9) {
                        p->fl[0] |= 0x20000000;
                        lv = 1;
                    }
                } else {
                    if (pad == 5) {
                        p->fl[0] |= 0x20000000;
                        lv = 1;
                    } else if (pad == 9) {
                        p->fl[0] |= 0x40000000;
                        lv = 2;
                    }
                }
                p->b612++;
                p->fl2[1] |= 0x40000;
                f_8C080E40(p);
                if (p->fl[0] & 128) {
                    act = g_8C1296C0[lv];
                } else if (p->fl[0] & 256) {
                    act = g_8C1296C6[lv];
                } else if (p->fl[0] & 512) {
                    act = g_8C1296CC[lv];
                    f_8C0797C4(p, 0, 2, 15, 5, 0);
                } else if (p->fl[0] & 1024) {
                    act = g_8C1296D2[lv];
                    f_8C0797C4(p, 0, 2, 15, 5, 0);
                }
            }
        }
    }
    return act;
}

/* may a command normal start now: 0, or -1 */
char f_8C0784D0(OBJ *p)
{
    if (!(p->b1188 & 64)) {
        return -1;
    }
    if (p->fl[1] & 3) {
        return -1;
    }
    if (p->fl[2] & 0x08000400) {
        return -1;
    }
    if (p->fl[0] & 2112) {
        return -1;
    }
    if (p->fl[0] & 1920) {
        return 0;
    }
    return -1;
}

/* a throw: forward or back on the pad, toward the opponent's side */
short f_8C078556(OBJ *p)
{
    char c;
    short side;
    char c2;
    short *pos;
    short fwd;
    short back;
    short tmp;
    long obj;
    short unused2;
    short pad;

    fwd = 5;
    back = 9;
    pad = 0;
    if (!(p->fl2[1] & 0x08000100)) {
        obj = f_8C07A3E2(p->l220);
        pad = f_8C07A47E(obj, 1);
    }
    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if (p->fl[2] & 1) {
        return -1;
    }
    if ((c = f_8C078700(p)) != 0) {
        return -1;
    }
    if ((side = f_8C0A4FBC(p)) == 0) {
        return -1;
    }
    pos = &p->w0;
    if (pos[1] > 608) {
        return -1;
    }
    if (!(p->b140 & 2)) {
        tmp = fwd;
        fwd = back;
        back = tmp;
    }
    if (side == -1) {
        tmp = fwd;
        fwd = back;
        back = tmp;
    }
    if (f_8C0A4B16(p)) {
        tmp = fwd;
        fwd = back;
        back = tmp;
    }
    if (pad != fwd) {
        return -1;
    }
    if ((c2 = f_8C0786B0(p, side)) != 0) {
        p->b140 = p->b140 ^ 2;
    }
    return 36;
}

/* is the throw toward the opponent: 0, or -1 */
char f_8C0786B0(OBJ *p, short side)
{
    if (side == -1) {
        if (p->b140 & 2) {
            return 0;
        }
        return -1;
    }
    if (p->b140 & 2) {
        return -1;
    }
    return 0;
}

/* may a throw start now: 0, or -1 */
char f_8C078700(OBJ *p)
{
    long unused0;

    if (p->fl[0] & 2112) {
        return -1;
    }
    if (p->fl[1] & 3) {
        return -1;
    }
    if (p->fl[2] & 0x08000400) {
        return -1;
    }
    if (p->b1188 & 128) {
        return 0;
    }
    return -1;
}

/* a roll, forward or back */
short f_8C078768(OBJ *p)
{
    long unused0;

    if (f_8C07880C(p) < 0) {
        return -1;
    }
    if (!f_8C0A4B16(p)) {
        return -1;
    }
    if (p->fl[0] & 8) {
        if (f_8C0B6440(p, 38, 0)) {
            return 38;
        }
        return -1;
    }
    if (f_8C0B6440(p, 37, 0)) {
        return 37;
    }
    return -1;
}

/* may a roll start now: 0, or -1 */
char f_8C07880C(OBJ *p)
{
    if (p->fl[0] & 0x1F787FE1) {
        return -1;
    }
    if (p->fl[1] & 3) {
        return -1;
    }
    if (p->fl[2] & 0x08000400) {
        return -1;
    }
    return 0;
}

/* a move off the direction pressed this frame: walk, jump, crouch... */
short f_8C078868(OBJ *p)
{
    unsigned short dir;
    char c;
    short act;
    short unused16;
    unsigned short held;
    unsigned short pad;
    long obj;
    long face;
    short (**tbl)(OBJ *p);

    held = 0;
    pad = 0;
    face = 0;
    act = p->w236;
    if (!(p->fl2[1] & 0x08000100)) {
        obj = f_8C07A3E2(p->l220);
        pad = f_8C07A47E(obj, 1);
        held = f_8C07A47E(obj, 4);
    }
    if (p->fl[2] & 1) {
        return -1;
    }
    if ((c = f_8C0789AC(p)) == -1) {
        return -1;
    }
    dir = (unsigned char)pad;
    if (p->fl[0] & 0x380000) {
        if (!(held & 1)) {
            face = 2;
        }
        if ((p->b140 ^ face) & 2) {
            tbl = g_8C129758;
        } else {
            tbl = g_8C129718;
        }
    } else {
        tbl = g_8C1296D8;
    }
    act = tbl[dir](p);
    if ((p->fl[0] & 8) && !(pad & 2)) {
        act = 6;
    }
    if (f_8C07F6C0(p, act)) {
        return act;
    }
    return -1;
}

/* may the fighter act on the pad now: 0, or -1 */
char f_8C0789AC(OBJ *p)
{
    if (p->fl[1] & 3) {
        return -1;
    }
    if (p->fl[2] & 0x08000400) {
        return -1;
    }
    return 0;
}

/* no direction: stand */
short f_8C0789EC(OBJ *p)
{
    if (p->fl[0] & 8160) {
        return -1;
    }
    if (p->fl[0] & 0x380001) {
        return -1;
    }
    if (p->fl[0] & 0x04000000) {
        return -1;
    }
    if (f_8C0B6440(p, 0, 0)) {
        return 0;
    }
    return -1;
}

/* forward */
short f_8C078A74(OBJ *p)
{
    if (p->fl[0] & 1) {
        return -1;
    }
    if (p->w1278) {
        return -1;
    }
    if (f_8C0B6440(p, 4, 0)) {
        return 4;
    }
    return -1;
}

/* forward, not while crouching */
short f_8C078AD8(OBJ *p)
{
    if (p->fl[0] & 0x380000) {
        return -1;
    }
    if (p->fl[2] & 512) {
        return -1;
    }
    if (p->fl[0] & 1) {
        return -1;
    }
    if (p->w1278) {
        return -1;
    }
    if (f_8C0B6440(p, 4, 0)) {
        return 4;
    }
    return -1;
}

/* forward from a crouch */
short f_8C078B6E(OBJ *p)
{
    if (p->fl[2] & 512) {
        return -1;
    }
    if (p->fl[0] & 1) {
        return -1;
    }
    if (p->w1278) {
        return -1;
    }
    if (f_8C0B6440(p, 4, 0)) {
        return 4;
    }
    return -1;
}

/* back */
short f_8C078BEA(OBJ *p)
{
    if (p->fl[0] & 0x380000) {
        return -1;
    }
    if (p->w1278) {
        return -1;
    }
    if (f_8C0B6440(p, 1, 0)) {
        return 1;
    }
    return -1;
}

/* down */
short f_8C078C56(OBJ *p)
{
    if (p->fl[0] & 0x380000) {
        return -1;
    }
    if (p->fl[2] & 512) {
        return -1;
    }
    if (p->w1278) {
        return -1;
    }
    if (f_8C0B6440(p, 2, 0)) {
        return 2;
    }
    return -1;
}

/* up: a jump straight up */
short f_8C078CE4(OBJ *p)
{
    if (p->fl[0] & 4064) {
        return -1;
    }
    if (p->fl[0] & 0x380000) {
        return -1;
    }
    if (p->fl[1] & 8192) {
        return -1;
    }
    if (p->w1280) {
        return -1;
    }
    if (p->w1278) {
        return -1;
    }
    if (f_8C0B6440(p, 8, 0)) {
        return 8;
    }
    return -1;
}

/* up-forward: a jump forward */
short f_8C078D92(OBJ *p)
{
    if (p->fl[0] & 4064) {
        return -1;
    }
    if (p->fl[1] & 8192) {
        return -1;
    }
    if (p->w1280) {
        return -1;
    }
    if (p->w1278) {
        return -1;
    }
    if (f_8C0B6440(p, 9, 0)) {
        return 9;
    }
    return -1;
}

/* up-back: a jump back */
short f_8C078E30(OBJ *p)
{
    if (p->fl[0] & 4064) {
        return -1;
    }
    if (p->fl[1] & 8192) {
        return -1;
    }
    if (p->w1280) {
        return -1;
    }
    if (p->w1278) {
        return -1;
    }
    if (f_8C0B6440(p, 10, 0)) {
        return 10;
    }
    return -1;
}

/* a direction that does nothing */
short f_8C078ECA(OBJ *p)
{
    return -1;
}

/* sets the two hit boxes of a pose */
void f_8C078EDC(short a, short b, short c, short d, OBJ *p)
{
    f_8C084038(1, 3, a, b, p);
    f_8C084038(2, 4, c, d, p);
    return;
}

void f_8C078F38(OBJ *p)
{
    short a;
    short b;
    short c;
    unsigned short d;

    a = 4096;
    b = 0;
    c = 3072;
    d = 0xF092;
    f_8C078EDC(a, b, c, d, p);
    return;
}

/* plays the voice the fighter queued, then counts its timer down */
void f_8C078F80(OBJ *p)
{
    long unused4;
    volatile long t;

    switch (p->w1272) {
    case 1:
        f_8C0CF610(&p->l652, 2, 24);
        break;
    case 2:
        f_8C0CF610(&p->l652, 2, 25);
        break;
    case 3:
        f_8C0CF610(&p->l652, 2, 26);
        break;
    case 4:
        f_8C0CF610(&p->l652, 2, 27);
        break;
    case 5:
        f_8C0CF610(&p->l652, 2, 29);
        break;
    case 6:
        f_8C0CF610(&p->l652, 2, 28);
        break;
    case 7:
        f_8C0CF610(&p->l652, 2, 34);
        break;
    case 8:
        f_8C0CF610(&p->l652, 2, 35);
        break;
    case 9:
        f_8C0CF610(&p->l652, 2, 36);
        break;
    case 10:
        f_8C0CF610(&p->l652, 2, 37);
        break;
    case 11:
        f_8C0CF610(&p->l652, 2, 38);
        break;
    case 12:
        f_8C0CF610(&p->l652, 2, 39);
        break;
    case 0:
        f_8C0CF610(&p->l652, 2, 0);
        break;
    default:
        break;
    }
    t = p->w1270;
    if (p->w1270) {
        p->w1270--;
    } else {
        f_8C079130(p);
    }
}

void f_8C079108(OBJ *p)
{
    p->w1272 = 0;
    p->w1274 = 0;
    p->w1270 = 0;
}

void f_8C079130(OBJ *p)
{
    p->w1272 = 0;
    p->w1270 = 0;
}

/* queues a voice for a while */
void f_8C07914E(OBJ *p, short v, short n)
{
    p->w1272 = v;
    p->w1270 = n;
}

/* starts an action's voice script */
void f_8C079176(OBJ *p, unsigned short act)
{
    long n;
    unsigned short *tb;
    unsigned short off;

    tb = f_8C0BCC3A(p->l220, p->w234, (unsigned char)p->b247);
    p->p512 = 0;
    p->b516 = 0;
    if (tb) {
        n = tb[0];
        if (act < n) {
            off = tb[act + 1];
            p->p512 = (unsigned char *)tb + off;
            p->b516 = *p->p512;
        }
    } else {
        p->p512 = 0;
        p->b516 = 0;
    }
    p->fl2[0] |= 128;
}

/* steps the voice script on a frame that asks for it */
void f_8C079230(OBJ *p)
{
    long unused8;
    long unused4;
    long unused0;

    if ((p->b641 & 8) && (p->l624 & 32)) {
        if (p->p512) {
            p->p512++;
            p->b516 = *p->p512;
        } else {
            p->b516 = 0;
        }
        p->fl2[0] |= 128;
    }
}

/* loads a member's gauge rates from the character's table */
void f_8C07929A(long player, unsigned short chr, OBJ *p, char c)
{
    long unused12;
    long unused8;
    long unused4;
    RPT *r;

    r = &p->g;
    r->a0 = 300;
    r->a2 = 0;
    r->a10 = 0;
    r->a22 = 0;
    r->a30 = 0;
    r->a52[0][0] = 0;
    r->a52[0][1] = 0;
    r->a52[0][2] = 0;
    r->a52[1][0] = 0;
    r->a52[1][1] = 0;
    r->a52[1][2] = 0;
    r->a18 = 5;
    r->a6 = f_8C0BCF8C(player, chr, 10);
    r->a8 = f_8C0BCF8C(player, chr, 11);
    r->a26 = f_8C0BCF8C(player, chr, 6);
    r->a28 = f_8C0BCF8C(player, chr, 7);
    r->a34 = f_8C0BCF8C(player, chr, 3);
    r->a36 = f_8C0BCF8C(player, chr, 4);
    r->a42 = f_8C0BCF8C(player, chr, 8);
    r->a44 = f_8C0BCF8C(player, chr, 9);
    r->b64 = f_8C0BCF8C(player, chr, 0);
    r->b65 = f_8C0BCF8C(player, chr, 1);
    r->b66 = f_8C0BCF8C(player, chr, 5);
    r->b67 = f_8C0BCF8C(player, chr, 2);
    r->k = 0;
    r->reload = 60;
    r->b69 = 0;
    r->a14 = 1;
    r->a16 = -1;
}

/* clears a fighter's gauge timers */
void f_8C079474(OBJ *p)
{
    long i;
    long j;

    p->g.a0 = 0;
    p->g.a2 = 0;
    p->g.a4 = 0;
    p->g.a6 = 0;
    p->g.a8 = 0;
    p->g.a10 = 0;
    p->g.a12 = 0;
    p->g.a14 = 0;
    p->g.a16 = 0;
    p->g.a18 = 0;
    p->g.a20 = 0;
    p->g.a22 = 0;
    p->g.a24 = 0;
    p->g.a26 = 0;
    p->g.a28 = 0;
    p->g.a30 = 0;
    p->g.a32 = 0;
    p->g.a34 = 0;
    p->g.a36 = 0;
    p->g.a38 = 0;
    p->g.a40 = 0;
    p->g.a42 = 0;
    p->g.a44 = 0;
    p->g.k = 0;
    p->g.n = 0;
    p->g.reload = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            p->g.a52[i][j] = 0;
        }
    }
    p->g.b64 = 0;
    p->g.b65 = 0;
    p->g.b66 = 0;
    p->g.b67 = 0;
    p->g.b68 = 0;
    p->g.b69 = 0;
    p->g.a70 = 0;
    p->g.a72 = 0;
}

/* sets a fighter up for a player and character */
void f_8C07961E(unsigned long player, unsigned short chr, OBJ *p)
{
    long i;

    p->l220 = player;
    p->w234 = chr;
    p->w236 = 0;
    p->w240 = 0xFFFF;
    p->w242 = 0xFFFF;
    p->w244 = 0xFFFF;
    p->b246 = 255;
    p->b247 = 0;
    p->w1506 = 0;
    for (i = 0; i < 3; i++) {
        p->fl[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        p->fl2[i] = 0;
    }
    p->b1264 = 0;
    f_8C07F328(p);
    f_8C0CF110(&p->l652, f_8C0CF0D8(p->l220));
    f_8C08D9C8(p->x668, 3);
    f_8C0823C0(p->x616);
    f_8C08408C(p);
    f_8C0AAEAC(p);
    f_8C0C5FE0(p);
    f_8C095B80(p);
    f_8C0DC5DC(p);
    f_8C0E23BC(p);
    f_8C079108(p);
    f_8C0B18F4(p);
    f_8C079474(p);
    f_8C0849A0(&p->x1528[0]);
}

/* starts a sound effect for the fighter, unless it is muted */
void f_8C0797C4(OBJ *p, long a, long b, long c, long d, long e)
{
    if (!(p->fl2[0] & 0x20000000)) {
        f_8C0B6DB0(p->l220, a, b, c, d, e);
        p->fl2[0] |= 512;
    }
}

TASK *f_8C07981C(TASK *t)
{
    return t->t28;
}

/* the work of the task a task belongs to */
void *f_8C079830(TASK *t)
{
    TASK *o;

    o = f_8C07981C(t);
    return o->work;
}

/* the data */

void f_8C096074(TASK *t);
void f_8C0AF238(TASK *t);
void f_8C0AF3EC(TASK *t);
void f_8C0B0894(TASK *t);

/* what the fighter task does on a pass, by the pass kind */
void (*g_8C1294F4[6])(TASK *t) = {
    f_8C096074, f_8C096074, f_8C0AF3EC,
    f_8C0B0894, f_8C06E348, 0,
};

/* the handlers for the action asked for, by its class */
void (*g_8C12950C[96])(TASK *t) = {
    f_8C06F170, f_8C06F288, f_8C06F320,
    f_8C06F3B8, f_8C06F458, f_8C06F4E8,
    f_8C06F58C, f_8C06F61C, f_8C06F6B8,
    f_8C06F758, f_8C06F7F8, f_8C06F8B0,
    f_8C06F96C, f_8C06FA28, f_8C06FAE4,
    f_8C06FBA0, f_8C06FC5C, f_8C06FD18,
    f_8C06FDD4, f_8C06FE90, f_8C06FF4C,
    f_8C070010, f_8C0700D4, f_8C070178,
    f_8C070220, f_8C0702C8, f_8C070364,
    f_8C07040C, f_8C0704A8, f_8C070544,
    f_8C0706A0, f_8C070734, f_8C0707C8,
    f_8C0708CC, f_8C0709D0, f_8C070AD4,
    f_8C070BD8, f_8C070CF4, f_8C070E10,
    f_8C070F2C, f_8C071048, f_8C07114C,
    f_8C071250, f_8C071354, f_8C071458,
    f_8C071574, f_8C071690, f_8C0717AC,
    f_8C0718C8, f_8C071964, f_8C071A00,
    f_8C071A9C, f_8C071B38, f_8C071CB4,
    f_8C071E08, f_8C071EA4, f_8C071B38,
    f_8C071CB4, f_8C071E08, f_8C071EA4,
    f_8C072534, f_8C072660, f_8C0727B4,
    f_8C0728CC, f_8C072A0C, f_8C072B7C,
    f_8C072C6C, f_8C073704, f_8C073774,
    f_8C0AF238, f_8C07446C, f_8C0737E0,
    f_8C072D24, f_8C072E7C, f_8C072F8C,
    f_8C073134, f_8C0732E8, f_8C07341C,
    f_8C073528, f_8C0735C4, f_8C073860,
    f_8C073970, f_8C073A90, f_8C073B6C,
    f_8C073C94, f_8C073DC8, f_8C073EBE,
    f_8C073ED4, f_8C073F8C, f_8C0740BC,
    f_8C0741C0, f_8C072084, f_8C0721B0,
    f_8C072304, f_8C072408, f_8C0705DC,
};

/* used by the stage code: positions for the members coming in */
long g_8C12968C[2][6] = {
    0x260, 0x2b0, 0x210, 0x3a0, 0x350, 0x3f0,
    0x260, 0x2b0, 0x210, 0x3a0, 0x350, 0x3f0,
};

/* hit reactions by strength (f_8C074D20) and the normals, by strength */
short g_8C1296BC[2] = {79, 79};
short g_8C1296C0[3] = {11, 12, 13};
short g_8C1296C6[3] = {14, 15, 16};
short g_8C1296CC[3] = {17, 18, 19};
short g_8C1296D2[3] = {20, 21, 22};

/* the move for the direction pressed (f_8C078868), standing, crouching toward and away */
short (*g_8C1296D8[16])(OBJ *p) = {
    f_8C0789EC, f_8C078CE4, f_8C078A74, f_8C078ECA,
    f_8C078C56, f_8C078E30, f_8C078B6E, f_8C078ECA,
    f_8C078BEA, f_8C078D92, f_8C078AD8, f_8C078ECA,
    f_8C078ECA, f_8C078ECA, f_8C078ECA, f_8C078ECA,
};
short (*g_8C129718[16])(OBJ *p) = {
    f_8C078ECA, f_8C078ECA, f_8C078ECA, f_8C078ECA,
    f_8C078ECA, f_8C078ECA, f_8C078ECA, f_8C078ECA,
    f_8C078ECA, f_8C078D92, f_8C078ECA, f_8C078ECA,
    f_8C078ECA, f_8C078ECA, f_8C078ECA, f_8C078ECA,
};
short (*g_8C129758[16])(OBJ *p) = {
    f_8C078ECA, f_8C078ECA, f_8C078ECA, f_8C078ECA,
    f_8C078ECA, f_8C078E30, f_8C078ECA, f_8C078ECA,
    f_8C078ECA, f_8C078ECA, f_8C078ECA, f_8C078ECA,
    f_8C078ECA, f_8C078ECA, f_8C078ECA, f_8C078ECA,
};
