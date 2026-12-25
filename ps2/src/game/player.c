/* player.c - a fighter as the player drives it: the action asked for and its handlers, the pad
 * task, tagging a member in and out, the health, guard, stun and power gauges, the moves picked
 * off the pad (normals, throws, rolls, directions), the voice script and a fighter's setup.
 * From kofxi-atomiswave's src/game/player.c, the same game on another board. */
#include "game/kofxi.h"

/* a task of the game's scheduler: its work area at 16 */
typedef struct TASK {
    int unk[4];
    void *work;                 /* 16 */
    int unk20[2];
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
    unsigned char kind;                  /* 139 */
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
    short a20;                  /* 20: guard-break timer */
    short a22;                  /* 22 */
    short a24;                  /* 24: guard regen countdown */
    short a26;                  /* 26: its reload */
    short a28;                  /* 28: its amount */
    short a30;                  /* 30: stun damage this frame */
    short a32;                  /* 32: stun regen countdown */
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
    int l72;                   /* 72 */
    int l76;                   /* 76 */
    char unk80[60];
    unsigned char b140;         /* 140 */
    char unk141[15];
    int l156;                  /* 156 */
    char unk160[60];
    unsigned int l220;         /* 220: the player: bits 2-3 its port */
    int l224;                  /* 224 */
    int l228;                  /* 228 */
    unsigned short w232;        /* 232 */
    unsigned short w234;        /* 234: the character */
    unsigned short w236;        /* 236: the action */
    unsigned short w238;        /* 238: the action before */
    unsigned short w240;        /* 240: the action asked for */
    unsigned short w242;        /* 242 */
    unsigned short w244;        /* 244 */
    unsigned char b246;         /* 246 */
    unsigned char b247;                  /* 247 */
    char unk248[264];
    unsigned char *p512;        /* 512: the voice script */
    char b516;                  /* 516 */
    char unk517[95];
    unsigned char b612;         /* 612 */
    char unk613[3];
    char x616[8];               /* 616 */
    int l624;                  /* 624 */
    char unk628[13];
    unsigned char b641;         /* 641 */
    char unk642[10];
    int l652;                  /* 652 */
    char unk656[2];
    unsigned short w658;                 /* 658 */
    short w660;                 /* 660 */
    char unk662[6];
    char x668[8];               /* 668 */
    char unk676[112];
    FDRAW draw;                 /* 788: its sprite */
    char unk940[64];
    unsigned char b1004;        /* 1004 */
    char unk1005[151];
    char x1156[8];              /* 1156 */
    int fl[3];                 /* 1164: flags */
    int fl2[3];                /* 1176: more flags */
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
    unsigned int l1336;        /* 1336 */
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
    short w12;                  /* 12: guard */
    short w14;                  /* 14: stun */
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
    unsigned char b3;            /* 3: the member on the floor */
    char unk4[1];
    unsigned char b5;            /* 5: members in the team */
    char unk6[1];
    char b7;                     /* 7 */
    char unk8[4];
    int l12;                     /* 12 */
    unsigned char b16;           /* 16 */
    char unk11[7];
    unsigned short w24;                   /* 24 */
    unsigned short w26;                   /* 26 */
    char unk1C[12];
    unsigned char b40[3];        /* 40: the team order */
    char b43;                    /* 43 */
    char unk2C[2];
    short w44;                   /* 44 */ /* +0x2E here */
    short w46[3];                /* 46 */ /* +0x30 here */
    short w52;                   /* 52 */ /* +0x36 here */
    char unk38[4];
    int l60;                     /* 60: the power gauge */
    char unk40[36];
    TASK *t84;                   /* 84 */ /* +0x64 here */
    TASK *t88;                   /* 88 */ /* +0x68 here */
    TASK *sub[3];                /* 92: the members' second tasks */ /* +0x6C here */
    TASK *tasks[3];              /* 104: the members' tasks */ /* +0x78 here */
    char unk84[200];
    MEMBER team[3];              /* 252 */ /* +0x14C here */
    char unk1AC[148];
    short w496;                  /* 496: where the team stands */ /* +0x240 here */
    char unk242[6];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */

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

extern PLAYER teams[4];

void func_00155DA0(void (*func)(TASK *t), TASK *t);
void func_00186E10(OBJ *p);
TASK *func_00189F20(int player);
TASK *func_001635F0(int player, unsigned char b);
OBJ *func_0018A010(int player);
OBJ *func_00189FE0(int player);
void func_00141B90(OBJ *p);
void func_0018B580(OBJ *p);
unsigned char func_00189E50(unsigned int player);
void func_0017EC50(OBJ *p);
void func_0031F460(int port, int n);
void func_0016B500(OBJ *p);
void func_0016B700(OBJ *p);

OBJ *func_0018A040(short id);
int func_00171AB0(int n);
void func_001726F0(int obj);
void func_0013B910(OBJ *p);
extern unsigned int D_009BA208[];
unsigned short func_0018ADE0(int id);
void func_0018AE10(int id, unsigned short f);
void func_0017DAC0(TASK *t);
void func_0017D830(PADW *w);
PADW *func_00189EF0(short id);
void func_0017D950(PADW *w);
void func_0014A8F0(void *buf);
void func_001852A0(TASK *t);
void func_00185720(TASK *t);
short func_00185050(TASK *t);
extern unsigned int D_01D4D918;
int func_0018A520(unsigned char id);
short func_00185330(PADW *w);
unsigned char func_00185400(OBJ *q);
unsigned char func_00185420(OBJ *q);
void func_001854F0(PADW *w, short r);
TASK *func_00189F60_2(unsigned int id);
short func_001857C0(PADW *w);
unsigned char func_00185970(OBJ *q);
int func_001859C0(OBJ *q);
void func_001859E0(PADW *w, short r);
void func_001859F0(PADW *w, short r);
unsigned char func_00189E10(int id);
void func_00185EB0(int id, int a, int b);
void func_00185F10(int id);
extern short D_009BDB1C;
extern short g_8C27CA86;
void func_00184840(OBJ *p);
void func_00186E70(OBJ *p);
void func_00185FB0(OBJ *p);
unsigned char func_0018B4B0(int n);
int func_0018DA90(unsigned short chr);
short func_0018AFA0(OBJ *p);
PADW *func_00189EC0(int id);
short func_0018B070(OBJ *p);
short func_001601A0(void *x);
short func_00181AC0(OBJ *p);
short func_00149DF0(OBJ *p);
void func_00186B00(OBJ *p);
short func_0018B0F0(OBJ *p);
short func_0018B170(OBJ *p);
short func_0018B1F0(OBJ *p);
short func_0018B2A0(OBJ *p);
short func_0018B320(OBJ *p);
short func_0018B3A0(OBJ *p);
extern short D_009BDB30_2;
extern short D_009BDB32;
void func_001681E0(OBJ *p);
void func_0018CE80(OBJ *p);
void func_00153520(OBJ *p);
void func_00193F30(OBJ *p);
void func_00193F70(OBJ *p);
void func_00193FB0(OBJ *p);
void func_00194050(OBJ *p);
void func_001879A0(OBJ *p);
void func_00187000(OBJ *p);
void func_00187030(OBJ *p);
void func_0018B4F0(OBJ *p);
void func_00165950(void);
extern unsigned char sides_in_play;
void func_001A0DC0(int side);
void func_001A0E00(int port, int slot);
short func_0018C750(short v, int n);
void func_001873F0(OBJ *p);
void func_001870E0(OBJ *p);
void func_001876A0(OBJ *p);
void func_001878B0(OBJ *p);
void func_001877A0(OBJ *p);
void func_00187A20(OBJ *p);
void func_00187B50(OBJ *p);
void func_00187C20(OBJ *p);
void func_00187CE0(OBJ *p);
void func_00187E20(OBJ *p);
void func_00187E30(OBJ *p);
unsigned short func_00169CD0(OBJ *p);
unsigned short func_00169F60(OBJ *p);
unsigned short func_00169ED0(OBJ *p);
unsigned short func_00169EA0(OBJ *p);
unsigned short func_001699C0(OBJ *p);
short func_00188220(OBJ *p);
unsigned short func_00168E10(OBJ *p);
unsigned short func_00168E60(OBJ *p);
unsigned short func_00169FA0(OBJ *p);
unsigned short func_00169FD0(OBJ *p);
unsigned short func_00171B30(int player, int kind);
unsigned short func_00164C60(OBJ *p, unsigned short act, int n);
char func_00188680(OBJ *p);
void func_00189DC0(OBJ *p, int a, int b, int c, int d, int e);
char func_00188930(OBJ *p);
char func_00188CE0(OBJ *p);
char func_00188F90(OBJ *p);
short func_0018BC20(OBJ *p);
char func_0018B570(OBJ *p);
char func_00188F40(OBJ *p, short side);
char func_001890A0(OBJ *p);
char func_001892E0(OBJ *p);
unsigned short func_00168470(OBJ *p, unsigned short act);
void func_00160F80(int a, int b, unsigned short c, unsigned short d, OBJ *p);
void func_001899A0(OBJ *p);
unsigned short *func_0018DB40(unsigned int player, int chr, int n);
short func_0018DED0(int player, int chr, int idx);
int func_0012E8C0(unsigned int player);
void func_0012E8F0(void *v, int n);
void func_00173AC0(void *v, int n);
void func_0015ED70(void *v);
void func_00160FD0(OBJ *p);
void func_0017E9C0(OBJ *p);
void func_0015C5C0(OBJ *p);
void func_00141A70(OBJ *p);
void func_00184700(OBJ *p);
void func_0013B890(OBJ *p);
void func_00189990(OBJ *p);
void func_00193EA0(OBJ *p);
void func_00189C20(OBJ *p);
void func_001619B0(void *v);
void func_00161F40(unsigned int player, int a, int b, int c, int d, int e);
TASK *func_001559E0(TASK *t);
void func_0016A000(OBJ *p);
short func_001886C0(OBJ *p);
void func_001897D0(OBJ *p);
void func_0015D980(OBJ *p);
void func_0015D790(OBJ *p);
void func_0012EFA0(void *a, int b, int c);
void func_00189760(unsigned short a, unsigned short b, unsigned short c, unsigned short d, OBJ *p);
void func_0018CC50(unsigned short chr, int a, int b, OBJ *p);
unsigned char *func_0018D960(int player, unsigned short chr, unsigned char b);
char func_0018E180(int player, unsigned short chr, unsigned char b, unsigned short act, int n);
short func_0018E020(unsigned short chr, unsigned char r, int n);
char func_00164B90(int chr, unsigned char b, unsigned short act);
void func_0018D3E0(int port, int n);
void func_001899C0(OBJ *p, unsigned short act);
extern void (*D_003631A0[])(TASK *t);
extern void (*D_003631C0[])(TASK *t);
extern unsigned short D_00363E90[];
extern short D_00363EC0[];
extern short D_00363EC8[];
extern short D_00363ED0[];
extern short D_00363ED8[];
extern short (*D_00363EE0[])(OBJ *p);
extern short (*D_00363F20[])(OBJ *p);
extern short (*D_00363F60[])(OBJ *p);
void func_0016ABF0(OBJ *p);
extern unsigned char D_0092F35A;
extern unsigned char D_009E9780;
extern int D_01DFBEE4;
extern unsigned char D_01DFBEDB;

extern unsigned char D_009E9720;       /* PRACTICE: the side of the dummy */
extern int D_01DFBEDC;
extern int D_01DFBEE0;
void func_0031F460_2(int side, int n);

extern char D_01DFBED0;

void func_001732C0(unsigned char side, int n);

extern struct { unsigned char b0; char unk1[11]; } D_009E8AF0[];

int func_00342EE0();

extern unsigned char D_009E9748;
extern unsigned char D_009CB244;
extern unsigned char D_009CB240;
extern unsigned char D_009CB241;

void func_0016ABE0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_00186E10(p);
    return;
}

/* take the action asked for: its handlers, its flags, the damage it adds */
void func_0016ABF0(OBJ *p)
{
    TASK *nt = 0;
    OBJ *w = 0;
    FDRAW *draw;
    unsigned short act = 0;
    unsigned char a = 0;
    unsigned char b = 0;
    unsigned char *ptr = 0;
    unsigned int n = 0;
    int unused28;
    int unused24;
    int unused20;
    short unused18;
    unsigned char flags;
    unsigned char r;
    OBJ *x = 0;
    unsigned char c;
    int m;

    nt = func_00189F20(p->l220);
    w = nt->work;
    draw = &p->draw;
    x = func_0018A010(p->l220);
    act = w->w240;
    if (act >= 288) {
        if (p->w1292 == 0xFFFF) {
            p->w1292 = act;
        }
    }
    ptr = func_0018D960(p->l220, w->w234, p->b247);
    n = *(unsigned int *)ptr;
    if (act < n) {
        ptr += 4;
        ptr += act * 4;
        a = *ptr++;
        b = *ptr++;
    }
    m = w->fl[0] & 0x1000000;
    func_00155DA0(D_003631A0[a], nt);
    draw->kind = draw->kind | 63;
    D_003631C0[b](nt);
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
    r = func_0018E180(w->l220, w->w234, w->b247, w->w236, 1);
    w->g.a52[0][0] += func_0018E020(w->w234, r, 10);
    x->g.a52[0][0] += func_0018E020(w->w234, r, 12);
    flags = func_0018E180(w->l220, w->w234, w->b247, w->w236, 0);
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
    c = func_00164B90(w->w234, w->b247, w->w236);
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
    func_0018D3E0((w->l220 & 12) >> 2, func_0018E020(w->w234, r, 14) * 100);
    func_001899C0(p, act);
}

/* the same for a fighter's other task (func_001635F0) */
void func_0016AF30(OBJ *p)
{
    TASK *nt = 0;
    OBJ *w = 0;
    FDRAW *draw;
    unsigned short act = 0;
    unsigned char a = 0;
    unsigned char b = 0;
    unsigned char *ptr = 0;
    unsigned int n = 0;
    unsigned char r;
    OBJ *x = 0;
    unsigned char flags;
    unsigned char c;

    nt = func_001635F0(p->l220, *(unsigned char *)&p->b1521);
    w = nt->work;
    x = func_0018A010(p->l220);
    draw = &p->draw;
    act = w->w240;
    ptr = func_0018D960(p->l220, w->w234, w->b247);
    n = *(unsigned int *)ptr;
    if (act < n) {
        ptr += 4;
        ptr += act * 4;
        a = *ptr++;
        b = *ptr++;
    }
    func_00155DA0(D_003631A0[a], nt);
    draw->kind = draw->kind | 63;
    D_003631C0[b](nt);
    w->w238 = w->w236;
    w->w236 = act;
    w->w240 = 0xFFFF;
    w->w242 = 0xFFFF;
    w->w244 = 0xFFFF;
    w->fl2[0] |= 32;
    r = func_0018E180(w->l220, w->w234, w->b247, w->w236, 1);
    w->g.a52[0][0] += func_0018E020(w->w234, r, 10);
    x->g.a52[0][0] += func_0018E020(w->w234, r, 12);
    flags = func_0018E180(w->l220, w->w234, w->b247, w->w236, 0);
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
    c = func_00164B90(w->w234, w->b247, w->w236);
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
    func_0018D3E0((w->l220 & 12) >> 2, func_0018E020(w->w234, r, 14) * 100);
    w->b1004 = c;
    func_001899C0(p, act);
}

/* an action the fighter takes on its own (no handlers): the flags it sets, the damage it adds */
void func_0016B220(OBJ *p)
{
    TASK *nt = 0;
    FDRAW *draw;
    unsigned short act = 0;
    unsigned char a = 0;
    unsigned char b = 0;
    unsigned char *ptr = 0;
    unsigned int n = 0;
    unsigned char r;
    OBJ *x = 0;
    OBJ *y = 0;
    unsigned char flags;

    act = p->w240;
    draw = &p->draw;
    y = func_00189FE0(p->l220);
    x = func_0018A010(p->l220);
    ptr = func_0018D960(p->l220, p->w234, p->b247);
    n = *(unsigned int *)ptr;
    if (act < n) {
        ptr += 4;
        ptr += act * 4;
        a = *ptr++;
        b = *ptr++;
    }
    draw->kind = draw->kind | 63;
    p->l624 &= 1536;
    func_00141B90(p);
    p->w238 = p->w236;
    p->w236 = act;
    p->w240 = 0xFFFF;
    p->w242 = 0xFFFF;
    p->w244 = 0xFFFF;
    p->fl2[0] |= 32;
    r = func_0018E180(p->l220, p->w234, p->b247, p->w236, 1);
    y->g.a52[0][0] += func_0018E020(p->w234, r, 10);
    x->g.a52[0][0] += func_0018E020(p->w234, r, 12);
    flags = func_0018E180(p->l220, p->w234, p->b247, p->w236, 0);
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
    func_0018D3E0((y->l220 & 12) >> 2, func_0018E020(y->w234, r, 14) * 100);
    func_001899C0(p, act);
}

/* the same, for an action with nothing to add */
void func_0016B440(OBJ *p)
{
    TASK *nt = 0;
    FDRAW *draw;
    unsigned short act = 0;
    unsigned char a = 0;
    unsigned char b = 0;
    unsigned char *ptr = 0;
    unsigned int n = 0;
    short r;
    OBJ *x = 0;
    OBJ *y = 0;
    unsigned char flags;

    act = p->w240;
    draw = &p->draw;
    y = func_00189FE0(p->l220);
    x = func_0018A010(p->l220);
    ptr = func_0018D960(p->l220, p->w234, p->b247);
    n = *(unsigned int *)ptr;
    if (act < n) {
        ptr += 4;
        ptr += act * 4;
        a = *ptr++;
        b = *ptr++;
    }
    draw->kind = draw->kind | 63;
    p->l624 &= 1536;
    func_00141B90(p);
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
void func_0016B500(OBJ *p)
{
    if (p->fl[0] & 1) {
        func_0018B580(p);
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

void func_0016B700(OBJ *p)
{
    p->fl[2] = p->fl[2] & 0xFDFFF010;
    p->fl[0] = p->fl[0] & 0x80800001;
    if (!(p->fl[2] & 0x800000)) {
        p->fl[2] &= 0xFEFFFFFF;
    }
}

/* handler 6: back to standing; the member's two hit counts cleared */
void func_0016B760(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->w1278 = 0;
    p->w1280 = 0;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_0031F460_2((p->l220 & 12) >> 2, 0);
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
    if (D_009E9780 == 7) {
        if ((p->l220 & 12) >> 2 == D_009E9720) {
            D_01DFBEDC = 0;
        } else if ((p->l220 & 12) >> 2 == (D_009E9720 ^ 1)) {
            D_01DFBEE0 = 0;
        }
    }
}

/* handler 1 */
void func_0016B8D0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0xA0800002;
    p->fl[0] = p->fl[0] | 0x20000002;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 2 */
void func_0016B970(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0xC0800000;
    p->fl[0] = p->fl[0] | 0x40000002;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 3 */
void func_0016BA10(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x84800000;
    p->fl[0] = p->fl[0] | 0x4000000;
    p->w1278 = 60;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 4 */
void func_0016BAB0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800004;
    p->fl[0] = p->fl[0] | 4;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 5 */
void func_0016BB40(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->w1278 = 0;
    p->w1280 = 0;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 6 */
void func_0016BBE0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800010;
    p->fl[0] = p->fl[0] | 16;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 7 */
void func_0016BC70(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800020;
    p->fl[0] = p->fl[0] | 32;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
    p->b612 = 0;
}

/* handler 8 */
void func_0016BD10(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0xA0B80020;
    p->fl[0] = p->fl[0] | 0x20000020;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
    p->b612 = 0;
}

/* handler 9 */
void func_0016BDB0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0xC0800020;
    p->fl[0] = p->fl[0] | 0x40000020;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
    p->b612 = 0;
}

/* handler 10 */
void func_0016BE50(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800080;
    p->fl[0] = p->fl[0] | 128;
    func_0018CC50(p->w234, 0, 0, p);
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 11 */
void func_0016BF00(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0xA0800080;
    p->fl[0] = p->fl[0] | 0x20000080;
    func_0018CC50(p->w234, 1, 0, p);
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 12 */
void func_0016BFC0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0xA0800080;
    p->fl[0] = p->fl[0] | 0x40000080;
    func_0018CC50(p->w234, 2, 0, p);
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 13 */
void func_0016C080(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800100;
    p->fl[0] = p->fl[0] | 256;
    func_0018CC50(p->w234, 0, 1, p);
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 14 */
void func_0016C130(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0xA0800100;
    p->fl[0] = p->fl[0] | 0x20000100;
    func_0018CC50(p->w234, 1, 1, p);
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 15 */
void func_0016C1F0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0xC0800000;
    p->fl[0] = p->fl[0] | 0x40000100;
    func_0018CC50(p->w234, 2, 1, p);
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 16 */
void func_0016C2B0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800200;
    p->fl[0] = p->fl[0] | 512;
    func_0018CC50(p->w234, 0, 2, p);
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 17 */
void func_0016C360(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0xA0800200;
    p->fl[0] = p->fl[0] | 0x20000200;
    func_0018CC50(p->w234, 1, 2, p);
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 18 */
void func_0016C420(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0xC0800200;
    p->fl[0] = p->fl[0] | 0x40000200;
    func_0018CC50(p->w234, 2, 2, p);
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 19 */
void func_0016C4E0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800400;
    p->fl[0] = p->fl[0] | 1024;
    func_0018CC50(p->w234, 0, 3, p);
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 20 */
void func_0016C590(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0xA0800400;
    p->fl[0] = p->fl[0] | 0x20000400;
    func_0018CC50(p->w234, 1, 3, p);
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 21 */
void func_0016C650(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0xC0800400;
    p->fl[0] = p->fl[0] | 0x40000400;
    func_0018CC50(p->w234, 2, 3, p);
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 22 */
void func_0016C710(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80801000;
    p->fl[0] = p->fl[0] | 4096;
    p->w1280 = 1;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 23 */
void func_0016C7B0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0xA0801000;
    p->fl[0] = p->fl[0] | 0x20001000;
    p->w1280 = 1;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 24 */
void func_0016C850(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0xC0801000;
    p->fl[0] = p->fl[0] | 0x40001000;
    p->w1280 = 1;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 25 */
void func_0016C8F0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0xA0880000;
    p->fl[0] = p->fl[0] | 0x20080000;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 26 */
void func_0016C980(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0xA0900000;
    p->fl[0] = p->fl[0] | 0x20100000;
    p->w1276 = 10;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 27 */
void func_0016CA20(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0xA0A00000;
    p->fl[0] = p->fl[0] | 0x20200000;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 28 */
void func_0016CAB0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0xC0C00000;
    p->fl[0] = p->fl[0] | 0x40400000;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 29 */
void func_0016CB40(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800041;
    p->fl[0] = p->fl[0] | 64;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 95 */
void func_0016CBD0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800801;
    p->fl[0] |= 2048;
    p->fl[0] |= 0x20000000;
    func_0018CC50(p->w234, 1, 4, p);
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 30 */
void func_0016CC80(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl[0] |= 1;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 31 */
void func_0016CD10(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800009;
    p->fl[0] |= 9;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 32 */
void func_0016CDA0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* handler 33 */
void func_0016CEB0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* handler 34 */
void func_0016CFC0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 1536;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* handler 35 */
void func_0016D0E0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* handler 36 */
void func_0016D1F0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* handler 37 */
void func_0016D310(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* handler 38 */
void func_0016D430(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 1536;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* handler 39 */
void func_0016D550(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* handler 40 */
void func_0016D670(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* handler 41 */
void func_0016D780(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* handler 42 */
void func_0016D890(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 1536;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* handler 43 */
void func_0016D9B0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* handler 44 */
void func_0016DAC0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* handler 45 */
void func_0016DBE0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* handler 46 */
void func_0016DD00(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 1536;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* handler 47 */
void func_0016DE20(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* handler 48 */
void func_0016DF40(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x81800001;
    p->fl[0] = p->fl[0] | 0x1000000;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 49 */
void func_0016DFE0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] | 0x2000000;
    p->fl[0] = p->fl[0] & 0x82800001;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 50 */
void func_0016E080(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x91800001;
    p->fl[0] = p->fl[0] | 0x11000000;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 51 */
void func_0016E120(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x92800001;
    p->fl[0] = p->fl[0] | 0x12000000;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler: the fighter is out (the next member comes in) */
void func_0016E1C0(TASK *t)
{
    unsigned char port;
    TASK *nt;
    void *q;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    p->fl[0] = p->fl[0] | 8192;
    port = (p->l220 & 12) >> 2;
    nt = teams[port].t88;
    q = nt->work;
    func_001897D0(p);
    teams[port].w52 = 600;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    p->b140 |= 60;
    func_0017EC50(p);
    if (teams[(p->l220 & 12) >> 2].w46[(p->l220 & 48) >> 4]) {
        p->g.k = 0;
    } else {
        p->g.k = p->g.k / 2;
    }
    func_00141B90(p);
    teams[(p->l220 & 12) >> 2].l12 |= 32;
}

/* handler: the fighter is out for good (the round's last member) */
void func_0016E350(TASK *t)
{
    int port;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    port = (p->l220 & 12) >> 2;
    teams[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 8192;
    p->b140 &= 195;
    p->w2 = 672;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_0031F460((p->l220 & 12) >> 2, 0);
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* handler 54, 58 */
void func_0016E4C0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80804001;
    p->fl[0] = p->fl[0] | 16384;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler: the fighter is knocked down and out */
void func_0016E550(TASK *t)
{
    int port;
    unsigned short a = 0xF300;
    unsigned short b = 0;
    short c = 3072;
    unsigned short d = 0xF600;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80804001;
    port = (p->l220 & 12) >> 2;
    teams[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 16384;
    func_00189760(a, b, c, d, p);
    p->b140 |= 60;
    p->draw.w144 |= 128;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    func_0017EC50(p);
    p->fl2[0] &= ~0x18000;
    if (p->b1287 == 0) {
        p->fl2[0] |= 0x8000;
    } else if (p->b1287 == 1) {
        p->fl2[0] |= 0x10000;
    }
    p->b1287 = 255;
    teams[port].w26++;
    teams[(p->l220 & 12) >> 2].w46[(p->l220 & 48) >> 4] = 1200;
    p->g.k = 0;
    func_00141B90(p);
}

/* handler: the fighter is out (the next member comes in) */
void func_0016E710(TASK *t)
{
    unsigned char port;
    TASK *nt;
    void *q;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    p->fl[0] = p->fl[0] | 8192;
    port = (p->l220 & 12) >> 2;
    nt = teams[port].t88;
    q = nt->work;
    func_001897D0(p);
    teams[port].w52 = 600;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    p->b140 |= 60;
    func_0017EC50(p);
    func_00141B90(p);
    teams[(p->l220 & 12) >> 2].l12 |= 128;
}

/* handler: the fighter is out for good (the round's last member) */
void func_0016E840(TASK *t)
{
    int port;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    port = (p->l220 & 12) >> 2;
    teams[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 8192;
    p->b140 &= 195;
    p->w2 = 672;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_0031F460((p->l220 & 12) >> 2, 0);
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* a handler: knocked down */
void func_0016E9B0(TASK *t)
{
    OBJ *p;
    int k;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80804001;
    p->fl[0] = p->fl[0] | 16384;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    p->fl2[0] &= ~0x60000;
    k = p->b1287;
    if (!k) {
        p->fl2[0] |= 0x20000;
        if (D_009E9780 == 7) {
            D_01DFBEE0 |= 0x10000000;
        }
    } else if (k == 1) {
        p->fl2[0] |= 0x40000;
        if (D_009E9780 == 7) {
            D_01DFBEE0 |= 0x20000000;
        }
    }
    p->b1287 = 255;
    func_00141B90(p);
}

/* handler: the fighter is knocked down and out */
void func_0016EAF0(TASK *t)
{
    int port;
    unsigned short a = 0xF300;
    unsigned short b = 0;
    short c = 3072;
    unsigned short d = 0xF600;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80804001;
    port = (p->l220 & 12) >> 2;
    teams[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 16384;
    func_00189760(a, b, c, d, p);
    p->b140 |= 60;
    p->draw.w144 |= 128;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler: the fighter is out (the next member comes in) */
void func_0016EC00(TASK *t)
{
    unsigned char port;
    TASK *nt;
    void *q;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    p->fl[0] = p->fl[0] | 8192;
    port = (p->l220 & 12) >> 2;
    nt = teams[port].t88;
    q = nt->work;
    func_001897D0(p);
    teams[port].w52 = 600;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    p->b140 |= 60;
    func_0017EC50(p);
    func_00141B90(p);
    teams[(p->l220 & 12) >> 2].l12 |= 256;
}

/* handler: the fighter is out for good (the round's last member) */
void func_0016ED30(TASK *t)
{
    int port;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    port = (p->l220 & 12) >> 2;
    teams[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 8192;
    p->b140 &= 195;
    p->w2 = 672;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_0031F460((p->l220 & 12) >> 2, 0);
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* a handler: knocked down */
void func_0016EEA0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80804001;
    p->fl[0] = p->fl[0] | 16384;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    p->fl2[0] &= ~0x180000;
    if (p->b1287 == 0) {
        p->fl2[0] |= 0x80000;
    } else if (p->b1287 == 1) {
        p->fl2[0] |= 0x100000;
    }
    p->b1287 = 255;
    func_0012EFA0(&p->l652, 1, 0);
    func_00141B90(p);
}

/* handler: the fighter is knocked down and out */
void func_0016EFA0(TASK *t)
{
    int port;
    unsigned short a = 0xF300;
    unsigned short b = 0;
    short c = 3072;
    unsigned short d = 0xF600;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80804001;
    port = (p->l220 & 12) >> 2;
    teams[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 16384;
    func_00189760(a, b, c, d, p);
    p->b140 |= 60;
    p->draw.w144 |= 128;
    teams[port].w52 = 600;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler: the fighter is out (the next member comes in) */
void func_0016F0C0(TASK *t)
{
    unsigned char port;
    TASK *nt;
    void *q;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    p->fl[0] = p->fl[0] | 8192;
    port = (p->l220 & 12) >> 2;
    nt = teams[port].t88;
    q = nt->work;
    func_001897D0(p);
    teams[port].w52 = 600;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    p->b140 |= 60;
    p->draw.s134 = 600;
    p->draw.s136 = 600;
    func_0017EC50(p);
    if (teams[(p->l220 & 12) >> 2].w46[(p->l220 & 48) >> 4]) {
        p->g.k = 0;
    } else {
        p->g.k = p->g.k / 2;
    }
    func_00141B90(p);
}

/* handler: the fighter is out for good (the round's last member) */
void func_0016F230(TASK *t)
{
    int port;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    port = (p->l220 & 12) >> 2;
    teams[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 8192;
    p->b140 &= 195;
    p->w2 = 672;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->draw.s134 = 4;
    p->draw.s136 = 4;
    func_0017EC50(p);
    func_00141B90(p);
}

/* a handler: knocked down where the fighter stands */
void func_0016F320(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x8080C001;
    port = (p->l220 & 12) >> 2;
    p->fl[0] = p->fl[0] | 0xC000;
    p->b140 |= 60;
    p->draw.w144 |= 128;
    teams[port].w52 = 600;
    p->l624 = 4;
    func_0017EC50(p);
    func_00141B90(p);
}

/* a handler: blown away, the fighter is out */
void func_0016F3D0(TASK *t)
{
    unsigned short a = 3072;
    unsigned short b = 0;
    short c = 3072;
    unsigned short d = 0xF0A8;
    unsigned char port;
    TASK *nt;
    void *q;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80812001;
    p->fl[0] = p->fl[0] | 0x12000;
    port = (p->l220 & 12) >> 2;
    nt = teams[port].t88;
    q = nt->work;
    func_00189760(a, b, c, d, p);
    teams[port].w52 = 600;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    teams[port].w44 = 1200;
    p->l624 |= 16384;
    p->b140 |= 60;
    func_0017EC50(p);
    func_0015D790(p);
    func_00141B90(p);
}

/* a handler: blown away, out for good */
void func_0016F500(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80812001;
    p->fl[0] = p->fl[0] | 0x12000;
    p->b140 |= 60;
    p->w2 = 672;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    port = (p->l220 & 12) >> 2;
    teams[port].w44 = 1200;
    teams[(p->l220 & 12) >> 2].w46[(p->l220 & 48) >> 4] = 1200;
    p->g.k = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* a handler: thrown */
void func_0016F630(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80844001;
    p->fl[0] = p->fl[0] | 0x44000;
    p->b140 |= 60;
    p->draw.w144 |= 128;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    port = (p->l220 & 12) >> 2;
    teams[port].w44 = 1200;
    func_0017EC50(p);
    p->b140 |= 60;
    func_0031F460((p->l220 & 12) >> 2, 0);
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    teams[port].w46[(p->l220 & 48) >> 4] = 0;
    p->g.k = 1200;
    func_0015D980(p);
    func_00141B90(p);
}

/* a handler: thrown and out */
void func_0016F800(TASK *t)
{
    unsigned short a = 0xF300;
    unsigned short b = 0;
    short c = 3072;
    unsigned short d = 0xF600;
    unsigned char port;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80844001;
    p->fl[0] = p->fl[0] | 0x44000;
    func_00189760(a, b, c, d, p);
    p->draw.w144 |= 128;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    port = (p->l220 & 12) >> 2;
    teams[port].w44 = 1200;
    p->l624 |= 16384;
    func_0017EC50(p);
    p->b140 |= 60;
    p->b140 |= 128;
    func_0031F460((p->l220 & 12) >> 2, 0);
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    func_00141B90(p);
}

/* a handler: blown away */
void func_0016F9B0(TASK *t)
{
    unsigned short a = 3072;
    unsigned short b = 0;
    short c = 3072;
    unsigned short d = 0xF0A8;
    unsigned char port;
    TASK *nt;
    void *q;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80812001;
    p->fl[0] = p->fl[0] | 0x12000;
    port = (p->l220 & 12) >> 2;
    nt = teams[port].t88;
    q = nt->work;
    func_00189760(a, b, c, d, p);
    teams[port].w52 = 600;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    p->b140 |= 60;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 77 */
void func_0016FAC0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80812001;
    p->fl[0] = p->fl[0] | 0x12000;
    p->b140 &= 195;
    p->w2 = 672;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    teams[(p->l220 & 12) >> 2].w44 = 1200;
    teams[(p->l220 & 12) >> 2].w46[(p->l220 & 48) >> 4] = 1200;
    p->g.k = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 78 */
void func_0016FBF0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80844001;
    p->fl[0] = p->fl[0] | 0x44000;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* a handler: thrown down */
void func_0016FC90(TASK *t)
{
    unsigned char port;
    unsigned short a = 0xF300;
    unsigned short b = 0;
    short c = 3072;
    unsigned short d = 0xF600;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80844001;
    p->fl[0] = p->fl[0] | 0x44000;
    func_00189760(a, b, c, d, p);
    p->b140 |= 60;
    p->draw.w144 |= 128;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->l624 |= 16384;
    func_0017EC50(p);
    port = (p->l220 & 12) >> 2;
    teams[port].w46[(p->l220 & 48) >> 4] = 0;
    p->g.k = 1200;
    func_00141B90(p);
}

/* handler 67 */
void func_0016FDB0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B700(p);
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 68 */
void func_0016FE30(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B700(p);
    p->l624 = 0;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 71 */
void func_0016FEA0(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B700(p);
    p->l624 &= 1536;
    p->l624 |= 2048;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* a handler: caught by a grab */
void func_0016FF20(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    func_0016B700(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl[0] = p->fl[0] | 0x20000;
    p->b140 &= 195;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    port = (p->l220 & 12) >> 2;
    teams[port].w44 = 1200;
    teams[port].w46[(p->l220 & 48) >> 4] = 1200;
    p->g.k = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* a handler: caught by a grab while down */
void func_00170030(TASK *t)
{
    unsigned char port;
    int unused8;
    int unused4;
    OBJ *p;

    p = t->work;
    func_0016B700(p);
    p->fl[0] = p->fl[0] | 0x20000;
    p->b140 &= 195;
    p->fl2[0] = p->fl2[0] | 0x800000;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    port = (p->l220 & 12) >> 2;
    teams[port].w44 = 1200;
    teams[port].w46[(p->l220 & 48) >> 4] = 1200;
    p->g.k = 0;
    teams[port].w24++;
    func_0017EC50(p);
    func_00141B90(p);
}

/* a handler: grabbed */
void func_00170150(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    func_0016B700(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl[0] = p->fl[0] | 0x20000;
    p->b140 |= 60;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    port = (p->l220 & 12) >> 2;
    teams[port].w44 = 1200;
    func_0017EC50(p);
    func_00141B90(p);
}

/* a handler: grabbed and held */
void func_00170230(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    func_0016B700(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl[0] = p->fl[0] | 0x20000;
    p->b140 &= 195;
    port = (p->l220 & 12) >> 2;
    teams[port].w52 = 600;
    teams[port].w44 = 1200;
    teams[port].w46[(p->l220 & 48) >> 4] = 1200;
    p->g.k = 0;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* a handler: grabbed and held while down */
void func_00170350(TASK *t)
{
    unsigned char port;
    int unused8;
    int unused4;
    OBJ *p;

    p = t->work;
    func_0016B700(p);
    p->fl[0] = p->fl[0] | 0x20000;
    p->b140 &= 195;
    p->fl2[0] |= 0x1000000;
    port = (p->l220 & 12) >> 2;
    teams[port].w52 = 600;
    teams[port].w44 = 1200;
    teams[port].w46[(p->l220 & 48) >> 4] = 1200;
    p->g.k = 0;
    teams[port].w24++;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* a handler: held again */
void func_00170480(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    func_0016B700(p);
    p->fl[0] = p->fl[0] | 0x20000;
    p->b140 &= 195;
    port = (p->l220 & 12) >> 2;
    teams[port].w52 = 600;
    teams[port].w44 = 1200;
    teams[port].w46[(p->l220 & 48) >> 4] = 1200;
    p->g.k = 0;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* a handler that does nothing */
void func_00170590(TASK *t)
{
}

/* a handler: let go */
void func_001705A0(TASK *t)
{
    int unused4;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    func_0016B700(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl[0] = p->fl[0] | 0x10000;
    p->b140 |= 60;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* a handler: grabbed, the fighter stands */
void func_00170650(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    func_0016B700(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl[0] = p->fl[0] | 0x20000;
    p->b140 &= 195;
    p->w2 = 672;
    port = (p->l220 & 12) >> 2;
    teams[port].w52 = 600;
    teams[port].w44 = 1200;
    teams[port].w46[(p->l220 & 48) >> 4] = 1200;
    p->g.k = 0;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* a handler: thrown far */
void func_00170780(TASK *t)
{
    unsigned char port;
    int unused8;
    int unused4;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    p->fl[0] = p->fl[0] | 0x40000;
    port = (p->l220 & 12) >> 2;
    teams[port].w52 = 600;
    teams[port].w46[(p->l220 & 48) >> 4] = 0;
    p->g.k = 1200;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    p->b140 |= 60;
    func_0017EC50(p);
    func_00141B90(p);
}

/* a handler: stunned */
void func_00170890(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    func_0016B700(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl2[0] |= 0x10000000;
    port = (p->l220 & 12) >> 2;
    teams[port].w52 = 600;
    p->l624 &= 1536;
    teams[func_00189E50(p->l220)].b7 = 0;
    func_0017EC50(p);
    func_00141B90(p);
}

/* handler 70 */
void func_00170970(TASK *t)
{
    OBJ *p;

    p = t->work;
    func_0016B500(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->w1278 = 0;
    p->w1280 = 0;
    p->l624 &= 1536;
    func_0017EC50(p);
    func_00141B90(p);
}

#ifdef KOFXI_PORT
int dummy_plays(int id);                /* port/src/dummy.c: it stands there, in training */
#endif

/* the fighter's own task: re-reads the pad unless the game is frozen */
void func_00184CC0(TASK *t)
{
    OBJ *x;
    PADW *pl;
    int unused16;
    int unused12;
    int unused8;
    short *id;
    int obj;

    id = t->work;
    pl = func_00189EF0(*id);
    if (!pl) {
        return;
    }
    x = func_0018A040(*id);
    if (x && (x->l220 & 512)) {
        if (!(D_009BA208[0] & 0x8000)) {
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
                    func_0013B910(x);
                }
                obj = func_00171AB0(x->l220);
                func_001726F0(obj);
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
void func_00184DA0(TASK *t)
{
    unsigned short f;
    unsigned char *id;
    int port;

    id = t->work;
    port = (*id & 12) >> 2;
    f = func_0018ADE0(*id);
    if (f & 16) {
        f &= 0xFFCB;
        func_0018AE10(*id, f);
    }
    if (f & 8) {
        f &= 0xFFF7;
        f |= 32;
        func_0018AE10(*id, f);
    }
    if (f & 256) {
        f &= 0xFCBF;
        func_0018AE10(*id, f);
    }
    if (f & 128) {
        f &= 0xFF7F;
        f |= 512;
        func_0018AE10(*id, f);
    }
    if (f & 4096) {
        f &= 0xCBFF;
        func_0018AE10(*id, f);
    }
    if (f & 2048) {
        f &= 0xF7FF;
        f |= 8192;
        func_0018AE10(*id, f);
    }
    teams[port].l12 = 0;
}

#ifdef NON_MATCHING
/* 0x184EF0, not matching yet */
/* clears a draw bit on the fighter the player's task holds */
void func_00184EF0(TASK *t)
{
    TASK *nt;
    unsigned char *id;
    OBJ *q;

    id = t->work;
    nt = teams[*id].t84;
    q = nt->work;
    q->draw.w144 = q->draw.w144 & -33;
}
#endif

/* a pass of the pad task: keeps last pass's inputs, then reads anew */
void func_00184F40(TASK *t)
{
    int i;
    PADW *w;
    short r;

    w = t->work;
    teams[w->id].b16 = 0;
    func_0017D830(w);
    for (i = 0; i < teams[w->id].b5; i++) {
        w->last[i] = w->cur[i];
        w->cur[i] = 255;
    }
    func_0014A8F0(w->buf);
    func_001852A0(t);
    func_00185720(t);
    func_0017D950(w);
    r = func_00185050(t);
}

/* has the round's lead-in finished for this player: everyone on the bench ready,
   or the member on the floor back at rest */
short func_00185050(TASK *t)
{
    int i;
    unsigned char st;
    PADW *w;
    TASK *mt;
    OBJ *q;

    w = t->work;
    if (!(D_01D4D918 & 0x30000)) {
        return 0;
    }
    st = w->st[teams[w->id].b3];
    if (D_01D4D918 & 0x10000) {
        mt = teams[w->id].tasks[teams[w->id].b40[0]];
        q = mt->work;
        if (q->b1264 & 128) {
            for (i = 1; i < teams[w->id].b5; i++) {
                mt = teams[w->id].tasks[teams[w->id].b40[i]];
                q = mt->work;
                if (!(q->b1264 & 128)) {
                    return 0;
                }
            }
        }
    }
    if (st == 9) {
        if (!D_0092F35A) {
        mt = teams[w->id].tasks[teams[w->id].b40[0]];
        q = mt->work;
        if (q->b1264 & 128) {
            for (i = 1; i < teams[w->id].b5; i++) {
                mt = teams[w->id].tasks[teams[w->id].b40[i]];
                q = mt->work;
                if (!(q->b1264 & 128)) {
                    return 0;
                }
            }
        }
        }
        func_0017DAC0(t);
        return 1;
    }
    if (st == 2) {
        mt = teams[w->id].tasks[teams[w->id].b3];
        q = mt->work;
        if (q->w236 == 0 && q->w234 == teams[w->id].team[teams[w->id].b3].b1) {
            func_0017DAC0(t);
            return 1;
        }
    }
    return 0;
}

/* once every member has been read, hands the result on */
void func_001852A0(TASK *t)
{
    int n;
    short r;
    PADW *w;

    w = t->work;
    if ((r = func_00185330(w)) < 0) {
        return;
    }
    n = func_0018A520(w->id);
    if (n == teams[w->id].b5) {
        func_001854F0(w, r);
        return;
    }
    return;
}

/* the floor member's pending stance change, or -1 */
short func_00185330(PADW *w)
{
    unsigned char a;
    unsigned char b;
    short r;
    unsigned char m;
    TASK *mt;
    OBJ *q;

    m = teams[w->id].b3;
    mt = teams[w->id].tasks[m];
    q = mt->work;
    r = -1;
    if (mt == 0) {
        return r;
    }
    if (q == 0) {
        return r;
    }
    if (q->fl2[0] & 0x01800000) {
        a = func_00185400(q);
        b = func_00185420(q);
        r = a | b;
        q->fl2[0] = q->fl2[0] & 0xFE7FFFFF;
        return r;
    }
    return r;
}

unsigned char func_00185400(OBJ *q)
{
    if (q->fl2[0] & 0x800000) {
        return 0;
    }
    return 16;
}

/* is this the first team member with the stance bit set */
unsigned char func_00185420(OBJ *p)
{
    int i;
    int unused12;
    unsigned char m;
    TASK *mt;
    OBJ *q;

    if (p->fl2[0] & 0x800000) {
        for (i = 0; i < teams[(p->l220 & 12) >> 2].b5; i++) {
            m = teams[(p->l220 & 12) >> 2].b40[i];
            if ((mt = teams[(p->l220 & 12) >> 2].tasks[m]) != 0) {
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
void func_001854F0(PADW *w, short r)
{
    int unused52;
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
    cur = teams[w->id].b3;
    nxt = teams[w->id].b40[lo];
    ct = teams[w->id].sub[cur];
    a = ct->work;
    ct2 = teams[w->id].tasks[cur];
    qc = ct2->work;
    nt = teams[w->id].sub[nxt];
    b = nt->work;
    nt2 = teams[w->id].tasks[nxt];
    qn = nt2->work;
    if (nt == 0) {
        return;
    }
    if (nt2 == 0) {
        return;
    }
    w->last[nxt] = 7;
    qn->w242 = D_00363E90[hi];
    qn->draw.w144 = qn->draw.w144 | 32;
    qn->draw.w144 &= 0xFFDF;
    qn->draw.w144 = qn->draw.w144 & ~0x80;
    qn->draw.b73 = 0;
    qn->draw.b75 = 0;
    qn->draw.b89 = 0;
    qn->draw.b91 = 0;
    ot = func_00189F60_2(qn->l220);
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
void func_00185720(TASK *t)
{
    int n;
    short r;
    PADW *w;

    w = t->work;
    if ((r = func_001857C0(w)) < 0) {
        return;
    }
    if ((n = func_0018A520(w->id)) > 0) {
        if (n == teams[w->id].b5) {
            func_001859F0(w, r);
            return;
        }
        func_001859E0(w, r);
        return;
    }
    return;
}

/* the floor member's pending move, or -1; notes its kind in the player state */
short func_001857C0(PADW *w)
{
    unsigned char m;
    unsigned char a;
    unsigned char b;
    short r;
    TASK *mt;
    OBJ *q;

    m = teams[w->id].b3;
    mt = teams[w->id].tasks[m];
    q = mt->work;
    r = -1;
    if (mt == 0) {
        return r;
    }
    if (q == 0) {
        return r;
    }
    if (q->fl2[0] & 0x7F8000) {
        if (D_009E8AF0[w->id].b0) {
            D_009E8AF0[w->id].b0 = 0;
        }
        teams[w->id].b16 = 1;
        if (q->fl2[0] & 0x150000) {
            teams[w->id].b16 = 2;
        }
        if (q->fl2[0] & 0x600000) {
            teams[w->id].b16 = 3;
        }
        a = func_00185970(q);
        b = func_001859C0(q);
        r = a | b;
        q->fl2[0] = q->fl2[0] & 0xFF807FFF;
        return r;
    }
    return r;
}

unsigned char func_00185970(OBJ *q)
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

int func_001859C0(OBJ *q)
{
    if (q->fl2[0] & 0x2A8000) {
        return 0;
    }
    return 1;
}

void func_001859E0(PADW *w, short r)
{
    func_001859F0(w, r);
}


/* swaps two places in the team order */
void func_00185EB0(int id, int a, int b)
{
    int x;
    int y;

    x = teams[id].b40[a];
    y = teams[id].b40[b];
    teams[id].b40[a] = y;
    teams[id].b40[b] = x;
    teams[id].team[x].b16 = b;
    teams[id].team[y].b16 = a;
}

/* rotates the team order: the first member goes to the back */
void func_00185F10(int id)
{
    int unused12;
    int i;
    int unused4;
    int m;

    m = teams[id].b40[0];
    for (i = 1; i < 3; i++) {
        teams[id].b40[i - 1] = teams[id].b40[i];
    }
    teams[id].b40[2] = m;
    for (i = 0; i < 3; i++) {
        m = teams[id].b40[i];
        teams[id].team[m].b16 = i;
    }
}

void func_00185FB0(OBJ *p)
{
    func_00184840(p);
    return;
}

/* notes in the player state which way the fighter came in */
void func_00185FC0(OBJ *p)
{
    int unused0;

    switch (p->b1004) {
    case 0:
    case 16:
    case 32:
    case 48:
        teams[(p->l220 & 12) >> 2].b43 = 0;
        break;
    case 64:
        teams[(p->l220 & 12) >> 2].b43 = 1;
        break;
    case 80:
        teams[(p->l220 & 12) >> 2].b43 = 2;
        break;
    case 96:
        teams[(p->l220 & 12) >> 2].b43 = 3;
        break;
    }
}

/* a fighter task pass: takes up a pending character change, then the next action */
void func_001860F0(TASK *t)
{
    int port;
    short act;
    OBJ *a;
    OBJ *q;
    TASK *nt;
    unsigned short pad;

    a = t->work;
    port = (a->l220 & 12) >> 2;
    nt = func_00189F20(a->l220);
    q = nt->work;
    if (q->fl2[0] & 0x08000000) {
        if (q->w236 == 0) {
            q->l228 = q->l224;
            q->w234 = func_0018B4B0(q->l228);
            q->l156 = func_0018DA90(q->w234);
            q->fl2[0] &= 0xF7FFFFFF;
            q->w240 = q->w232;
            func_0016ABF0(q);
        }
    }
    func_00186E70(q);
    teams[port].w496 = q->w0;
    if ((act = func_0018AFA0(q)) != -1) {
        pad = func_0018ADE0(q->l220);
        if (pad & 8224) {
            q->w244 = act;
        } else {
            q->w240 = act;
            func_0016ABF0(q);
        }
    }
    func_00185FB0(q);
    return;
}


/* a fighter task pass in a round: the move asked for, a special, then a queued action */
void func_00186450(TASK *t)
{
    int port;
    int unused36;
    short act;
    int unused28;
    int unused24;
    int unused20;
    OBJ *a;
    OBJ *q;
    int unused8;
    TASK *nt;
    unsigned char go;

    go = 1;
    a = t->work;
    nt = func_00189F20(a->l220);
    q = nt->work;
    port = (a->l220 & 12) >> 2;
    func_00186E70(q);
    if (q->w236 == 80 && func_001601A0(q->x616) > 0) {
        q->b246 = 6;
        q->w240 = 149;
        func_0016ABF0(q);
        go = 0;
    }
    if (go) {
        if ((act = func_00181AC0(q)) != -1) {
            q->w240 = act;
            func_0016ABF0(q);
            go = 0;
        }
    }
    if (go) {
        if ((act = func_00149DF0(q)) != -1) {
            q->w240 = act;
            func_0016ABF0(q);
            go = 0;
        }
    }
    if (go) {
        if (q->w242 != 0xFFFF) {
            q->w240 = q->w242;
            func_0016ABF0(q);
            go = 0;
        }
    }
    func_00185FB0(q);
    return;
}

/* the same pass for a fighter that falls back on its idle choice */
void func_00186570(TASK *t)
{
    int port;
    int unused36;
    short act;
    int unused28;
    int unused24;
    int unused20;
    OBJ *a;
    OBJ *q;
    int unused8;
    TASK *nt;
    unsigned char go;

    go = 1;
    a = t->work;
    nt = func_00189F20(a->l220);
    q = nt->work;
    port = (a->l220 & 12) >> 2;
    func_00186E70(q);
    if ((act = func_00181AC0(q)) != -1) {
        q->w240 = act;
        func_0016ABF0(q);
        go = 0;
    }
    if (go) {
        if ((act = func_00149DF0(q)) != -1) {
            q->w240 = act;
            func_0016ABF0(q);
            go = 0;
        }
    }
    if (go) {
        if (q->w242 != 0xFFFF) {
            q->w240 = q->w242;
            func_0016ABF0(q);
            go = 0;
        }
    }
    if (go) {
        func_00186B00(q);
    }
    func_00185FB0(q);
}

/* a fighter task pass while it gets back up */
void func_00186660(TASK *t)
{
    int unused36;
    short act;
    int unused28;
    int unused24;
    int unused20;
    OBJ *a;
    OBJ *q;
    int unused8;
    TASK *nt;
    char go;

    go = 1;
    a = t->work;
    nt = func_00189F20(a->l220);
    q = nt->work;
    func_00186E70(q);
    if (q->w236 == 65) {
        if (func_001601A0(q->x616) > 0) {
            q->b246 = 2;
        }
    } else if (q->w236 == 69) {
        if (func_001601A0(q->x616) > 0) {
            q->b246 = 2;
        }
    } else if (q->w236 == 77) {
        if (func_001601A0(q->x616) > 0) {
            q->b246 = 2;
        }
    } else if (q->w236 == 0) {
        q->b246 = 2;
    } else if (q->w236 == 5) {
        q->b246 = 2;
    } else if (q->fl[2] & 512) {
        q->b246 = 2;
    }
    if ((act = func_0018B0F0(q)) != -1) {
        q->w240 = act;
        func_0016ABF0(q);
    }
    func_00185FB0(q);
}

/* a pass for a fighter on the bench */
void func_001867A0(TASK *t)
{
    short act;
    OBJ *a;
    OBJ *q;
    char go;

    go = 1;
    a = t->work;
    q = func_00189FE0(a->l220);
    func_00186E70(q);
    if ((act = func_0018B170(q)) != -1) {
        q->w240 = act;
        func_0016ABF0(q);
    }
    func_00186B00(q);
    func_00185FB0(q);
}

/* a pass for a fighter coming in on a tag */
void func_00186810(TASK *t)
{
    short act;
    OBJ *a;
    OBJ *q;
    char unused3;

    a = t->work;
    q = func_00189FE0(a->l220);
    func_00186E70(q);
    if (q->w236 == 84) {
        if (func_001601A0(q->x616)) {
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
    if ((act = func_0018B1F0(q)) != -1) {
        q->w240 = act;
        func_0016ABF0(q);
    }
    func_00185FB0(q);
}

/* a pass for a fighter waiting to come in */
void func_00186940(TASK *t)
{
    short act;
    OBJ *a;
    OBJ *q;

    a = t->work;
    q = func_00189FE0(a->l220);
    func_00186E70(q);
    if ((act = func_0018B2A0(q)) != -1) {
        q->w240 = act;
        func_0016ABF0(q);
    }
    func_00186B00(q);
    func_00185FB0(q);
}

/* a pass for a fighter leaving on a tag */
void func_001869B0(TASK *t)
{
    short act;
    OBJ *a;
    OBJ *q;
    char unused3;

    a = t->work;
    q = func_00189FE0(a->l220);
    func_00186E70(q);
    if (q->w236 == 73) {
        if (func_001601A0(q->x616)) {
            q->b246 = 2;
        }
    } else if (q->w236 == 0) {
        q->b246 = 2;
    } else if (q->w236 == 5) {
        q->b246 = 2;
    } else if (q->fl[2] & 512) {
        q->b246 = 2;
    }
    if ((act = func_0018B320(q)) != -1) {
        q->w240 = act;
        func_0016ABF0(q);
    }
    func_00185FB0(q);
}

/* a pass for a fighter out of the round */
void func_00186A90(TASK *t)
{
    short act;
    OBJ *a;
    OBJ *q;

    a = t->work;
    q = func_00189FE0(a->l220);
    func_00186E70(q);
    if ((act = func_0018B3A0(q)) != -1) {
        q->w240 = act;
        func_0016ABF0(q);
    }
    func_00186B00(q);
    func_00185FB0(q);
}

/* a fighter that drifts off the screen's edge walks back in */
void func_00186B00(OBJ *p)
{
    short *pos;
    short lo;
    short hi;

    lo = D_009BDB30_2 - 128;
    hi = D_009BDB32 + 128;
    pos = &p->w0;
    p->b140 |= 48;
    if (*pos < lo) {
        p->b246 = 5;
        p->w240 = 87;
        func_0016ABF0(p);
        return;
    }
    if (*pos > hi) {
        p->b246 = 5;
        p->w240 = 87;
        func_0016ABF0(p);
        return;
    }
}

/* a pass for a fighter in its win pose: kept on the screen */
void func_00186BA0(TASK *t)
{
    short act;
    OBJ *a;
    OBJ *q;
    unsigned char go;

    go = 1;
    a = t->work;
    q = func_00189FE0(a->l220);
    func_00186E70(q);
    q->draw.w144 |= 32;
    func_001681E0(q);
    q->l624 |= 4;
    if (q->w0 < D_009BDB30_2) {
        q->w0 = D_009BDB30_2 - 320;
    } else if (q->w0 > D_009BDB32) {
        q->w0 = D_009BDB32 + 320;
    }
    if (q->fl2[0] & 0x08000000) {
        q->l228 = q->l224;
        q->w234 = func_0018B4B0(q->l228);
        q->l156 = func_0018DA90(q->w234);
        q->fl2[0] &= 0xF7FFFFFF;
        q->w240 = q->w232;
        func_0016ABF0(q);
        go = 0;
    }
    if (go) {
        if ((act = func_00181AC0(q)) != -1) {
            q->w240 = act;
            func_0016ABF0(q);
            go = 0;
        }
    }
    if (go) {
        if ((act = func_00149DF0(q)) != -1) {
            q->w240 = act;
            func_0016ABF0(q);
            go = 0;
        }
    }
    if (go) {
        if (q->w242 != 0xFFFF) {
            q->w240 = q->w242;
            func_0016ABF0(q);
            go = 0;
        }
    }
    func_00185FB0(q);
}

/* a pass for a fighter in its lose pose */
void func_00186D40(TASK *t)
{
    short unused14;
    OBJ *a;
    OBJ *q;
    char go;

    go = 1;
    a = t->work;
    q = func_00189FE0(a->l220);
    func_00186E70(q);
    q->draw.w144 |= 32;
    func_001681E0(q);
    q->l624 |= 4;
    q->b140 |= 60;
    if (q->w0 < D_009BDB30_2) {
        q->w0 = D_009BDB30_2 - 320;
    } else if (q->w0 > D_009BDB32) {
        q->w0 = D_009BDB32 + 320;
    }
    if (q->w242 != 0xFFFF) {
        q->w240 = q->w242;
        func_0016ABF0(q);
    }
    func_00185FB0(q);
}

/* runs a fighter's per-frame systems */
void func_00186E10(OBJ *p)
{
    if (p->l220 & 768) {
        func_0018CE80(p);
    }
    func_00153520(p);
    func_00193F30(p);
    func_00193F70(p);
    func_00193FB0(p);
    func_00194050(p);
}

/* the start of a fighter pass: clears last frame's flags, reads its input */
void func_00186E70(OBJ *p)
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
    func_001879A0(p);
    func_00187000(p);
    func_00187030(p);
    p->fl2[1] = p->fl2[1] | 256;
    if (!(D_01D4D918 & 0x10100)) {
        if (D_01D4D918 & 4) {
            p->fl2[1] = p->fl2[1] & ~256;
        }
    }
    p->fl2[1] &= 0xF7FFFFFF;
    if (p->fl2[0] & 0x08000000) {
        p->fl2[1] |= 0x08000000;
    }
    func_0018B4F0(p);
    func_0014A8F0(&p->x1156[0]);
    func_00165950();
    if (!(p->l624 & 0xDB600)) {
        p->w1282--;
    }
    if (p->w1282 <= 0) {
        p->w1282 = 0;
    }
}

void func_00187000(OBJ *p)
{
    if (p->w1278 > 0) {
        p->w1278--;
    }
    if (p->w1278 <= 0) {
        p->w1278 = 0;
    }
}

void func_00187030(OBJ *p)
{
    if (p->w1280 > 0) {
        p->w1280--;
    }
    if (p->w1280 <= 0) {
        p->w1280 = 0;
    }
}

#ifdef KOFXI_PORT                       /* port/src/training.c. The sides are of who is hit */
int training_no_stun(int side);
int training_no_death(int side);
void training_fighter(int side, int member, int action);
void training_damage(int side, int damage);
void training_stun(int side, int stun);
#endif

/* a fighter's gauges after the frame: health, then the rest */
void func_00187060(OBJ *p)
{
#ifdef KOFXI_PORT
    training_fighter((p->l220 & 12) >> 2, (p->l220 & 48) >> 4, p->w242);
#endif
    func_001873F0(p);
    func_001870E0(p);
    func_001876A0(p);
    func_001878B0(p);
    func_001877A0(p);
    func_00187A20(p);
    func_00187B50(p);
    func_00187C20(p);
    func_00187CE0(p);
    func_00187E20(p);
    func_00187E30(p);
}

/* takes the frame's damage off the member's health; at zero, the member is out */
extern unsigned char D_009CB245;
extern unsigned char D_009E95C0;
extern short func_0019F780(int n, signed char side);
void func_001870E0(OBJ *p)
{
    short dmg;
    int raw;
    int port;
    int slot;
    MEMBER *mb;

    if (p->b1264 & 128) {
        return;
    }
    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    mb = &teams[port].team[slot];
    raw = p->g.a2;
    p->g.a2 = 0;
    if (D_01D4D918 & 0x10100) {
        return;
    }
    dmg = raw;
    if (dmg == 0) {
        return;
    }
    if (D_009E9780 == 8) {
        if (D_009CB245 == 0 || D_009E95C0 == 9) {
            if (dmg < 0) {
                p->g.a0 = 180;
            }
        }
    }
    if (D_009E9780 == 7) {
        if ((D_01DFBEE4 & 0x40) && port == (D_009E9720 ^ 1)) {
            if (dmg < 0) {
                p->g.a0 = 180;
            }
        } else if ((D_01DFBEE4 & 0x80000) && port == D_009E9720) {
            if (dmg < 0) {
                p->g.a0 = 180;
            }
        }
    }
    dmg = func_0019F780(raw, port);
    PORT_ONLY(training_damage(port, -dmg);)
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
        if (D_009E9780 == 8) {
            if (D_009CB245 == 0 || D_009E95C0 == 9) {
                mb->w8 = 0;
                return;
            }
        }
        if (D_009E9780 == 7) {
            if ((D_01DFBEE4 & 0x40) && port == (D_009E9720 ^ 1)) {
                mb->w8 = 0;
                return;
            }
            if ((D_01DFBEE4 & 0x80000) && port == D_009E9720) {
                mb->w8 = 0;
                return;
            }
        }
        if (*(unsigned char *)&p->g.b69) {
            mb->w8 = 0;
            return;
        }
        mb->w8 = -1;
        p->b1264 |= 128;
        p->g.a52[0][0] += 112;
        if ((sides_in_play & 3) != 3) {
            func_001A0DC0(func_00189E10(port));
            func_001A0E00(port, slot);
        }
    }
    if (p->b1264 & 128) {
        p->g.a70 -= 32;
        p->g.a72 = func_0018C750(p->g.a72, 4);
    }
}

/* the practice and the missions give the life back once the combination is over */
void func_001873F0(OBJ *p)
{
    PLAYER *own;
    int port;
    MEMBER *mb;
    PLAYER *foe;
    int opp;
    int slot;

    if (D_009E9780 != 8 && D_009E9780 != 7) {
        return;
    }
    if (p->b1264 & 128) {
        return;
    }
    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    opp = port ^ 1;
    own = &teams[port];
    foe = &teams[opp];
    mb = &own->team[slot];
    if (own->b3 != slot) {
        return;
    }
    if (D_01D4D918 & 0x10100) {
        return;
    }
    if (D_009E9780 == 8 && D_009CB245 == 0) {
        if (mb->w8 == 112) {
            p->g.a0 = 0;
        } else if (mb->w8 < 112) {
            if ((unsigned char)foe->b7 <= 0) {
                if (p->g.a0 <= 0) {
                    mb->w8 = 112;
                    mb->w10 = 112;
                    p->g.a2 = 112;
                    p->g.a10 = 112;
                } else {
                    p->g.a0--;
                }
            }
        }
    } else if (D_009E9780 == 8 && D_009E95C0 == 9) {
        if (mb->w8 == 112) {
            p->g.a0 = 0;
        } else if (mb->w8 < 112) {
            if ((unsigned char)foe->b7 <= 0) {
                if (p->g.a0 <= 0) {
                    mb->w8 = 112;
                    mb->w10 = 112;
                    p->g.a2 = 112;
                    p->g.a10 = 112;
                } else {
                    p->g.a0--;
                }
            }
        }
    } else if (D_009E9780 == 7 && (D_01DFBEE4 & 0x40) && port == (D_009E9720 ^ 1)) {
        if (mb->w8 == 112) {
            p->g.a0 = 0;
        } else if (mb->w8 < 112) {
            if ((unsigned char)foe->b7 <= 0) {
                if (p->g.a0 <= 0) {
                    mb->w8 = 112;
                    mb->w10 = 112;
                    p->g.a2 = 112;
                    p->g.a10 = 112;
                } else {
                    p->g.a0--;
                }
            }
        }
    } else if (D_009E9780 == 7 && (D_01DFBEE4 & 0x80000) && port == D_009E9720) {
        if (mb->w8 == 112) {
            p->g.a0 = 0;
        } else if (mb->w8 < 112) {
            if ((unsigned char)foe->b7 <= 0) {
                if (p->g.a0 <= 0) {
                    mb->w8 = 112;
                    mb->w10 = 112;
                    p->g.a2 = 112;
                    p->g.a10 = 112;
                } else {
                    p->g.a0--;
                }
            }
        }
    }
}

/* health regenerates on the bench */
void func_001876A0(OBJ *p)
{
    short rg;
    int port;
    int slot;
    int m;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    if (D_01D4D918 & 0x10100) {
        return;
    }
    if (p->b1264 & 128) {
        return;
    }
    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    pl = &teams[port];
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
void func_001877A0(OBJ *p)
{
    short g;
    int port;
    int slot;
    int m;
    PLAYER *pl;
    MEMBER *mb;
    int unused0;

    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    pl = &teams[port];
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
    if (D_01D4D918 & 0x10100) {
        mb->w10 = mb->w8;
        return;
    }
    if (m == slot && g != 0) {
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
void func_001878B0(OBJ *p)
{
    int port;
    int slot;
    short rg;
    MEMBER *mb;
    RPT *s;

    if (p->b1264 & 128) {
        return;
    }
    if (D_01D4D918 & 0x10100) {
        return;
    }
    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    mb = &teams[port].team[slot];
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
void func_001879A0(OBJ *p)
{
    int unused20;
    int port;
    int slot;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    pl = &teams[port];
    mb = &pl->team[slot];
    s = &p->g;
    if (p->b1264 & 128) {
        return;
    }
    if (D_01D4D918 & 0x10100) {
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

/* takes the frame's guard damage; at zero the guard breaks */
void func_00187A20(OBJ *p)
{
    short v;
    int port;
    int slot;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    pl = &teams[port];
    mb = &pl->team[slot];
    s = &p->g;
    v = p->g.a22;
    p->g.a22 = 0;
#ifdef KOFXI_PORT                       /* 12 is the stun, whatever the comments say: the arcade's port has them right */
    if (v && !(p->b1264 & 128) && !(D_01D4D918 & 0x10100) && !(p->fl2[1] & 512)) {
        training_stun(port, -v);
    }
    if (training_no_stun(port)) {
        mb->w12 = 112;
        return;
    }
#endif
    if (p->b1264 & 128) {
        return;
    }
    if (D_01D4D918 & 0x10100) {
        return;
    }
    if (D_009E9780 == 7 && D_01DFBEE4 & 0x01000000) {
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
            teams[(p->l220 & 12) >> 2].l12 |= 64;
        }
    }
}

/* the guard gauge fills back up */
void func_00187B50(OBJ *p)
{
    short v;
    int port;
    int slot;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    pl = &teams[port];
    mb = &pl->team[slot];
    s = &p->g;
    if (p->b1264 & 128) {
        return;
    }
    if (D_01D4D918 & 0x10100) {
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

/* takes the frame's stun damage; at zero the fighter is dizzy */
void func_00187C20(OBJ *p)
{
    short v;
    int port;
    int slot;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    pl = &teams[port];
    mb = &pl->team[slot];
    s = &p->g;
    v = s->a30;
    s->a30 = 0;
    if (v) {
        if (D_01D4D918 & 0x10100) {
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


void func_00187E20(OBJ *p)
{
}

/* the power gauge fills by itself, at half speed past one stock */
void func_00187E30(OBJ *p)
{
    short v;
    int port;
    int slot;
    int m;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    pl = &teams[port];
    mb = &pl->team[slot];
    s = &p->g;
    m = pl->b3;
    if (p->b1264 & 128) {
        return;
    }
    if (!(D_01D4D918 & 4)) {
        return;
    }
    if (D_01D4D918 & 0x10100) {
        return;
    }
    if (m != slot) {
        return;
    }
    if (D_009E9780 == 13 && func_00342EE0(port) >= 3) {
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
short func_00187F80(OBJ *p)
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
short func_00187FC0(OBJ *p)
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

/* the action func_00169CD0 picks, or -1 while the fighter is frozen */
short func_00188000(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = func_00169CD0(p)) == 0xFFFF) {
        return -1;
    }
    if (D_009E9780 == 7 && ((p->l220 & 12) >> 2) == D_009E9720) {
        D_01DFBEDC |= 1;
    }
    return a;
}

/* the action func_00169F60 picks, or -1 while the fighter is frozen */
short func_001880B0(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = func_00169F60(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

/* the action func_00169ED0 picks, or -1 while the fighter is frozen */
short func_00188110(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = func_00169ED0(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

/* a throw taken out of a grab, or -1 */
short func_00188170(OBJ *p)
{
    short r;
    short a;
    PADW *pw;

    pw = func_00189EC0(p->l220);
    if ((r = func_00188220(p)) != 0) {
        return -1;
    }
    if ((pw->b22 & 1) && (pw->b22 & 2)) {
        p->b246 = 6;
        return -1;
    }
    if (func_001601A0(p->x616) == 0) {
        return -1;
    }
    p->b246 = 6;
    a = 148;
    return a;
}

/* may the grab be broken now: 0 yes, -1 no */
short func_00188220(OBJ *p)
{
    PADW *pw;

    pw = func_00189EC0(p->l220);
    if (p->w236 == 78) {
        return 0;
    }
    if ((pw->b22 & 1) && (pw->b22 & 2)) {
        return 0;
    }
    return -1;
}

short func_00188290(OBJ *p)
{
    int unused4;
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = func_00169EA0(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

short func_001882F0(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = func_001699C0(p)) == 0xFFFF) {
        return -1;
    }
    p->b246 = 2;
    p->b1405 = 0;
    return a;
}

short func_00188360(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = func_00168E10(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

short func_001883C0(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if (p->fl[2] & 1) {
        return -1;
    }
    if ((a = func_00168E60(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

short func_00188430(OBJ *p)
{
    unsigned short a;

    if (D_009E9780 == 7 && D_01DFBEDB) {
        return -1;
    }
    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = func_00169FA0(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

/* a turn-around, or the dash the pad asks for */
short func_001884C0(OBJ *p)
{
    unsigned short a;
    unsigned short pad;
    unsigned short pad2;
    int face;
    int obj;

    pad = 0;
    face = 0;
    if (!(p->fl2[1] & 0x08000100) && (a = func_00169FD0(p)) != 0xFFFF) {
        return a;
    }
    if (D_009E9780 == 7 && D_01DFBEDB) {
        pad = 0;
    } else if (p->fl2[1] & 0x08000100) {
        pad = 0;
    } else {
        obj = func_00171AB0(p->l220);
        pad = func_00171B30(obj, 1);
    }
    if (func_00188680(p)) {
        return -1;
    }
    if (p->fl[0] & 0x100000) {
        if (p->w1276 >= 0) {
            p->w1276--;
        }
        if (p->w1276 < 0) {
            obj = func_00171AB0(p->l220);
            pad2 = func_00171B30(obj, 4);
            if (!(pad2 & 1)) {
                face = 2;
            }
            if ((p->b140 ^ face) & 2) {
                if (!(pad & 4)) {
                    if (func_00164C60(p, 31, 0)) {
                        return 31;
                    }
                }
            } else {
                if (!(pad & 8)) {
                    if (func_00164C60(p, 31, 0)) {
                        return 31;
                    }
                }
            }
        }
    }
    return -1;
}

/* is the fighter free to move: 0, or -1 */
char func_00188680(OBJ *p)
{
    if (p->fl[1] & 3) {
        return -1;
    }
    if (p->fl[2] & 0x08000400) {
        return -1;
    }
    return 0;
}

short func_001886C0(OBJ *p)
{
    if (!(p->fl2[0] & 2)) {
        return 0;
    }
    func_00189DC0(p, 2, 2, 15, 5, 0);
    return 0;
}

/* a normal attack: which one depends on the strength held and the stance */
short func_00188710(OBJ *p)
{
    char c;
    short act;
    int lv;
    unsigned short pad;
    int obj;

    pad = 0;
    if (!(p->fl2[1] & 0x08000100)) {
        obj = func_00171AB0(p->l220);
        pad = func_00171B30(obj, 1);
    }
    if (p->fl[2] & 1) {
        return -1;
    }
    if ((c = func_00188930(p)) != 0) {
        return -1;
    }
    if (func_001601A0(p->x616) == 0) {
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
    func_0016A000(p);
    if (p->fl[0] & 0x380000) {
        act = D_00363ED0[lv];
        if (pad & 1) {
            act = D_00363ED8[lv];
        }
        p->fl2[0] |= 2;
        func_001886C0(p);
        p->fl2[0] &= ~2;
        return act;
    }
    act = D_00363EC0[lv];
    if (pad & 1) {
        if (p->fl2[0] & 2) {
            act = D_00363ED8[lv];
            func_001886C0(p);
        }
        p->fl2[0] &= ~2;
        return act;
    }
    act = D_00363EC8[lv];
    if (p->fl2[0] & 2) {
        act = D_00363ED0[lv];
        func_001886C0(p);
    }
    p->fl2[0] &= ~2;
    return act;
}

/* may a normal attack start now: 0, or -1 */
char func_00188930(OBJ *p)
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
    if (D_009E9780 == 7) {
        if (D_01DFBEDB) {
            return -1;
        }
        if ((p->l220 & 12) >> 2 == D_009E9720 && (D_01DFBEE4 & 0x40000000)) {
            return -1;
        }
    }
    if (p->fl[0] & 32) {
        return 0;
    }
    return -1;
}

/* a command normal: the strength comes from the direction held, toward or away */
short func_00188A00(OBJ *p)
{
    char c;
    short act;
    int lv;
    unsigned short pad;
    int obj;
    short unused2;
    unsigned char held;
    unsigned char face;

    act = -1;
    pad = 0;
    obj = func_00171AB0(p->l220);
    if (!(p->fl2[1] & 0x08000100)) {
        obj = func_00171AB0(p->l220);
        pad = func_00171B30(obj, 1);
    }
    if (p->fl[2] & 1) {
        return -1;
    }
    if ((c = func_00188CE0(p)) != 0) {
        return -1;
    }
    if (pad == 0) {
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
                if (func_00171B30(obj, 4)) {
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
                func_0016A000(p);
                if (p->fl[0] & 128) {
                    act = D_00363EC0[lv];
                } else if (p->fl[0] & 256) {
                    act = D_00363EC8[lv];
                } else if (p->fl[0] & 512) {
                    act = D_00363ED0[lv];
                    func_00189DC0(p, 0, 2, 15, 5, 0);
                } else if (p->fl[0] & 1024) {
                    act = D_00363ED8[lv];
                    func_00189DC0(p, 0, 2, 15, 5, 0);
                }
            }
        }
    }
    return act;
}

/* may a command normal start now: 0, or -1 */
char func_00188CE0(OBJ *p)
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
short func_00188D60(OBJ *p)
{
    char c;
    short side;
    char c2;
    short *pos;
    unsigned short fwd;
    unsigned short back;
    unsigned short tmp;
    int obj;
    short unused2;
    unsigned short pad;

    fwd = 5;
    back = 9;
    pad = 0;
    if (!(p->fl2[1] & 0x08000100)) {
        obj = func_00171AB0(p->l220);
        pad = func_00171B30(obj, 1);
    }
    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if (p->fl[2] & 1) {
        return -1;
    }
    if (D_009E9780 == 7 && (p->l220 & 12) >> 2 == D_009E9720 && D_01DFBED0 < 2) {
        return -1;
    }
    c = func_00188F90(p);
    if (c != 0) {
        return -1;
    }
    side = func_0018BC20(p);
    if (side == 0) {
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
    if (func_0018B570(p)) {
        tmp = fwd;
        fwd = back;
        back = tmp;
    }
    if (pad != fwd) {
        return -1;
    }
    if ((c2 = func_00188F40(p, side)) != 0) {
        p->b140 = p->b140 ^ 2;
    }
    return 36;
}

/* is the throw toward the opponent: 0, or -1 */
char func_00188F40(OBJ *p, short side)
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
char func_00188F90(OBJ *p)
{
    int unused0;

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
short func_00189000(OBJ *p)
{
    int unused0;

    if (func_001890A0(p) < 0) {
        return -1;
    }
    if (!func_0018B570(p)) {
        return -1;
    }
    if (p->fl[0] & 8) {
        if (func_00164C60(p, 38, 0)) {
            return 38;
        }
        return -1;
    }
    if (func_00164C60(p, 37, 0)) {
        return 37;
    }
    return -1;
}

/* may a roll start now: 0, or -1 */
char func_001890A0(OBJ *p)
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
int func_001890F0(OBJ *p)
{
    int act;
    short (**tbl)(OBJ *p);
    unsigned int obj;
    unsigned short held = 0;
    unsigned short pad = 0;
    int flip = 0;
    int in;
    unsigned short dir;

    if (!(p->fl2[1] & 0x08000100)) {
        obj = func_00171AB0(p->l220);
        pad = func_00171B30(obj, 1);
        held = func_00171B30(obj, 4);
    }
    if (p->fl[2] & 1) {
        return -1;
    }
    if (func_001892E0(p) == -1) {
        return -1;
    }
    in = pad;
    dir = (unsigned char)pad;
    if (D_009E9780 == 7) {
        if (D_01DFBEDB) {
            dir = 0;
        }
        if ((p->l220 & 12) >> 2 == D_009E9720 && (D_01DFBEE4 & 0x40000000) && (dir & 1)) {
            dir &= ~1;
        }
    }
    if (p->fl[0] & 0x380000) {
        if (!(held & 1)) {
            flip = 2;
        }
        if ((p->b140 ^ flip) & 2) {
            tbl = D_00363F60;
        } else {
            tbl = D_00363F20;
        }
    } else {
        tbl = D_00363EE0;
    }
    act = tbl[dir](p);
    if ((p->fl[0] & 8) && !(in & 2)) {
        act = 6;
    }
    return func_00168470(p, act) ? act : -1;
}

/* may the fighter act on the pad now: 0, or -1 */
char func_001892E0(OBJ *p)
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
short func_00189320(OBJ *p)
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
    if (func_00164C60(p, 0, 0)) {
        return 0;
    }
    return -1;
}

/* forward */
short func_001893A0(OBJ *p)
{
    if (p->fl[0] & 1) {
        return -1;
    }
    if (p->w1278) {
        return -1;
    }
    if (func_00164C60(p, 4, 0)) {
        return 4;
    }
    return -1;
}

/* forward, not while crouching */
short func_00189400(OBJ *p)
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
    if (func_00164C60(p, 4, 0)) {
        return 4;
    }
    return -1;
}

/* forward from a crouch */
short func_00189480(OBJ *p)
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
    if (func_00164C60(p, 4, 0)) {
        return 4;
    }
    return -1;
}

/* back */
short func_001894F0(OBJ *p)
{
    if (p->fl[0] & 0x380000) {
        return -1;
    }
    if (p->w1278) {
        return -1;
    }
    if (func_00164C60(p, 1, 0)) {
        return 1;
    }
    return -1;
}

/* down */
short func_00189550(OBJ *p)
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
    if (func_00164C60(p, 2, 0)) {
        return 2;
    }
    return -1;
}

/* up: a jump straight up */
short func_001895C0(OBJ *p)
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
    if (func_00164C60(p, 8, 0)) {
        return 8;
    }
    return -1;
}

/* up-forward: a jump forward */
short func_00189650(OBJ *p)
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
    if (func_00164C60(p, 9, 0)) {
        return 9;
    }
    return -1;
}

/* up-back: a jump back */
short func_001896D0(OBJ *p)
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
    if (func_00164C60(p, 10, 0)) {
        return 10;
    }
    return -1;
}

/* a direction that does nothing */
short func_00189750(OBJ *p)
{
    return -1;
}

/* sets the two hit boxes of a pose */
void func_00189760(unsigned short a, unsigned short b, unsigned short c, unsigned short d, OBJ *p)
{
    func_00160F80(1, 3, a, b, p);
    func_00160F80(2, 4, c, d, p);
    return;
}

void func_001897D0(OBJ *p)
{
    unsigned short a;
    unsigned short b;
    short c;
    unsigned short d;

    a = 4096;
    b = 0;
    c = 3072;
    d = 0xF092;
    func_00189760(a, b, c, d, p);
    return;
}

/* plays the voice the fighter queued, then counts its timer down */
void func_001897F0(OBJ *p)
{
    int unused4;

    switch (p->w1272) {
    case 1:
        func_0012EFA0(&p->l652, 2, 24);
        break;
    case 2:
        func_0012EFA0(&p->l652, 2, 25);
        break;
    case 3:
        func_0012EFA0(&p->l652, 2, 26);
        break;
    case 4:
        func_0012EFA0(&p->l652, 2, 27);
        break;
    case 5:
        func_0012EFA0(&p->l652, 2, 29);
        break;
    case 6:
        func_0012EFA0(&p->l652, 2, 28);
        break;
    case 7:
        func_0012EFA0(&p->l652, 2, 34);
        break;
    case 8:
        func_0012EFA0(&p->l652, 2, 35);
        break;
    case 9:
        func_0012EFA0(&p->l652, 2, 36);
        break;
    case 10:
        func_0012EFA0(&p->l652, 2, 37);
        break;
    case 11:
        func_0012EFA0(&p->l652, 2, 38);
        break;
    case 12:
        func_0012EFA0(&p->l652, 2, 39);
        break;
    case 0:
        func_0012EFA0(&p->l652, 2, 0);
        break;
    default:
        break;
    }
    if (p->w1270) {
        p->w1270--;
    } else {
        func_001899A0(p);
    }
}

void func_00189990(OBJ *p)
{
    p->w1272 = 0;
    p->w1274 = 0;
    p->w1270 = 0;
}

void func_001899A0(OBJ *p)
{
    p->w1272 = 0;
    p->w1270 = 0;
}

/* queues a voice for a while */
void func_001899B0(OBJ *p, short v, short n)
{
    p->w1272 = v;
    p->w1270 = n;
}

/* starts an action's voice script */
void func_001899C0(OBJ *p, unsigned short act)
{
    int n;
    unsigned short *tb;
    unsigned short off;

    tb = func_0018DB40(p->l220, p->w234, (unsigned char)p->b247);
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
void func_00189A50(OBJ *p)
{
    int unused8;
    int unused4;
    int unused0;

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
void func_00189AA0(int player, unsigned short chr, OBJ *p, char c)
{
    int unused12;
    int unused8;
    int unused4;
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
    r->a6 = func_0018DED0(player, chr, 10);
    r->a8 = func_0018DED0(player, chr, 11);
    r->a26 = func_0018DED0(player, chr, 6);
    r->a28 = func_0018DED0(player, chr, 7);
    r->a34 = func_0018DED0(player, chr, 3);
    r->a36 = func_0018DED0(player, chr, 4);
    r->a42 = func_0018DED0(player, chr, 8);
    r->a44 = func_0018DED0(player, chr, 9);
    r->b64 = func_0018DED0(player, chr, 0);
    r->b65 = func_0018DED0(player, chr, 1);
    r->b66 = func_0018DED0(player, chr, 5);
    r->b67 = func_0018DED0(player, chr, 2);
    r->k = 0;
    r->reload = 60;
    r->b69 = 0;
    r->a14 = 1;
    r->a16 = -1;
}

/* clears a fighter's gauge timers */
void func_00189C20(OBJ *p)
{
    int i;
    int j;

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
void func_00189CD0(unsigned int player, unsigned short chr, OBJ *p)
{
    int i;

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
    func_001681E0(p);
    func_0012E8F0(&p->l652, func_0012E8C0(p->l220));
    func_00173AC0(p->x668, 3);
    func_0015ED70(p->x616);
    func_00160FD0(p);
    func_0017E9C0(p);
    func_0015C5C0(p);
    func_00141A70(p);
    func_00184700(p);
    func_0013B890(p);
    func_00189990(p);
    func_00193EA0(p);
    func_00189C20(p);
    func_001619B0(&p->x1528[0]);
}

/* starts a sound effect for the fighter, unless it is muted */
void func_00189DC0(OBJ *p, int a, int b, int c, int d, int e)
{
    if (!(p->fl2[0] & 0x20000000)) {
        func_00161F40(p->l220, a, b, c, d, e);
        p->fl2[0] |= 512;
    }
}

/* the data */

void func_00141CF0(TASK *t);
void func_00182840(TASK *t);
void func_001829D0(TASK *t);
void func_0017E780(TASK *t);

/* what the fighter task does on a pass, by the pass kind */
void (*D_003631A0[6])(TASK *t) = {
    func_00141CF0, func_00141CF0, func_001829D0,
    func_0017E780, func_0016ABE0, 0,
};

/* the handlers for the action asked for, by its class */
void (*D_003631C0[96])(TASK *t) = {
    func_0016B760, func_0016B8D0, func_0016B970,
    func_0016BA10, func_0016BAB0, func_0016BB40,
    func_0016BBE0, func_0016BC70, func_0016BD10,
    func_0016BDB0, func_0016BE50, func_0016BF00,
    func_0016BFC0, func_0016C080, func_0016C130,
    func_0016C1F0, func_0016C2B0, func_0016C360,
    func_0016C420, func_0016C4E0, func_0016C590,
    func_0016C650, func_0016C710, func_0016C7B0,
    func_0016C850, func_0016C8F0, func_0016C980,
    func_0016CA20, func_0016CAB0, func_0016CB40,
    func_0016CC80, func_0016CD10, func_0016CDA0,
    func_0016CEB0, func_0016CFC0, func_0016D0E0,
    func_0016D1F0, func_0016D310, func_0016D430,
    func_0016D550, func_0016D670, func_0016D780,
    func_0016D890, func_0016D9B0, func_0016DAC0,
    func_0016DBE0, func_0016DD00, func_0016DE20,
    func_0016DF40, func_0016DFE0, func_0016E080,
    func_0016E120, func_0016E1C0, func_0016E350,
    func_0016E4C0, func_0016E550, func_0016E1C0,
    func_0016E350, func_0016E4C0, func_0016E550,
    func_0016EC00, func_0016ED30, func_0016EEA0,
    func_0016EFA0, func_0016F0C0, func_0016F230,
    func_0016F320, func_0016FDB0, func_0016FE30,
    func_00182840, func_00170970, func_0016FEA0,
    func_0016F3D0, func_0016F500, func_0016F630,
    func_0016F800, func_0016F9B0, func_0016FAC0,
    func_0016FBF0, func_0016FC90, func_0016FF20,
    func_00170030, func_00170150, func_00170230,
    func_00170350, func_00170480, func_00170590,
    func_001705A0, func_00170650, func_00170780,
    func_00170890, func_0016E710, func_0016E840,
    func_0016E9B0, func_0016EAF0, func_0016CBD0,
};

/* hit reactions by strength (func_001854F0) and the normals, by strength */
unsigned short D_00363E90[2] = {79, 79};
short D_00363EC0[3] = {11, 12, 13};
short D_00363EC8[3] = {14, 15, 16};
short D_00363ED0[3] = {17, 18, 19};
short D_00363ED8[3] = {20, 21, 22};

/* the move for the direction pressed (func_001890F0), standing, crouching toward and away */
extern short (*D_00363EE0[16])(OBJ *p);
extern short (*D_00363F20[16])(OBJ *p);
extern short (*D_00363F60[16])(OBJ *p);
