/* team.c - the players' slots seen from a fighter's id: whose side it is on, its tasks and
 * work areas and the state of its team; the tests for changing members and actions; and what a
 * hit takes (life, stun, guard) and gives (the two gauges).
 * @base 8C0A3614
 */
#include "kofxi.h"
#include <mathf.h>

typedef struct {
    long unk[4];
    void *work;
} TASK;

/* a member of a team, as far as this file reads it (32 bytes) */
typedef struct {
    char b0;
    char b1;                    /* 1: the character */
    char unk2[6];
    short w8;                   /* 8: its life, negative once it is out */
    char unk10[22];
} MEMBER;

/* a player's slot (504 bytes; player.c has the rest) */
typedef struct {
    char b0;
    unsigned char b1;           /* 1: the member on the floor (low four bits) */
    char unk2[2];
    char b4;                    /* 4 */
    unsigned char b5;           /* 5: members in the team */
    unsigned char b6;           /* 6 */
    unsigned char b7;           /* 7: hits in the combo */
    char unk8[2];
    unsigned char b10;          /* 10 */
    char unk11[7];
    short w18;                  /* 18 */
    unsigned short w20;         /* 20: a count, up to 99 */
    unsigned short w22;         /* 22: another */
    char unk24[16];
    unsigned char b40[3];       /* 40: the team order */
    char b43;
    short w44;                  /* 44 */
    char unk46[10];
    long l56[2];                /* 56: the two gauges' totals */
    char unk64[4];
    long l68;                   /* 68 */
    char unk72[12];
    TASK *t84;                  /* 84 */
    TASK *t88;                  /* 88 */
    char unk92[12];
    TASK *tasks[3];             /* 104: the members' tasks */
    char unk116[136];
    MEMBER team[3];             /* 252 */
    char unk348[156];
} PLAYER;
extern PLAYER g_8C27CBA4[4];
extern unsigned char g_8C27CB70;            /* players */

/* what the hits of a frame add up to (a fighter's 1190-1263) */
typedef struct {
    short w0;                   /* 1190 */
    short w1192;                /* 1192: life taken */
    char unk4[18];
    short w1212;                /* 1212: stun taken */
    char unk24[6];
    short w1220;                /* 1220: guard taken */
    char unk32[20];
    short gauge[2][3];          /* 1242: for the two gauges, by kind (command.c) */
    char unk64[6];
    short w1260;                /* 1260 */
    short w1262;                /* 1262 */
} HITS;

/* a fighter, as far as this file reads it */
typedef struct ftr {
    short x;                    /* 0: its position */
    short y;                    /* 2: its height */
    char unk4[24];
    long l28;                   /* 28: its vertical speed */
    char unk32[108];
    unsigned char b140;         /* 140: 2 = facing left */
    char unk141[79];
    unsigned long l220;         /* 220: its id */
    char unk224[10];
    short w234;                 /* 234: its character */
    char unk236[6];
    short w242;                 /* 242: the action asked for */
    char unk244[4];
    unsigned long l248;         /* 248: the flags of the attack */
    char unk252[395];
    unsigned char b647;         /* 647: 8 = may change */
    char unk648[231];
    unsigned char b879;         /* 879: the attack's row in the table */
    char unk880[284];
    long fl[6];                 /* 1164: the state flags (fl[2] & 1: in the air) */
    char unk1188[2];
    HITS h;                     /* 1190: what the hits of this frame add up to */
    unsigned char b1264;        /* 1264: 128 = out of the round */
    char unk1265[27];
    short w1292;                /* 1292 */
    char unk1294[10];
    struct ftr *p1304;          /* 1304: who hit it */
} FTR;

extern long g_8C35BF24;                     /* the game's flags */

/* the file's variables, in the order they have in RAM (8C3599C0-8C3599DC) */
unsigned char g_8C3599C0;               /* the test being run */
unsigned char g_8C3599C1[27];           /* nothing refers to it */

/* the other side */
unsigned char f_8C0A3614(long side)
{
    switch (side) {
    case 0:
        return 1;
    case 1:
        return 0;
    default:
        return 0;
    }
}

/* the side against an id's (the side is in bits 2-3 of an id, the member in bits 4-5) */
unsigned char f_8C0A3644(unsigned long id)
{
    long side = (id & 12) >> 2;

    return f_8C0A3614(side);
}

/* the task at 88 of an id's side, */
TASK *f_8C0A3668(unsigned long id)
{
    long side = (id & 12) >> 2;
    long m = (id & 48) >> 4;

    return g_8C27CBA4[side].t88;
}

/* of the other side, */
TASK *f_8C0A369C(unsigned long id)
{
    long side = f_8C0A3644(id);

    return g_8C27CBA4[side].t88;
}

/* and of a side */
TASK *f_8C0A36C6(long side)
{
    return g_8C27CBA4[side].t88;
}

/* and their work areas */
void *f_8C0A36EA(unsigned long id)
{
    TASK *t = f_8C0A3668(id);

    if (!t) {
        return 0;
    }
    return t->work;
}

void *f_8C0A371A(unsigned long id)
{
    TASK *t = f_8C0A369C(id);

    if (!t) {
        return 0;
    }
    return t->work;
}

void *f_8C0A374A(long side)
{
    TASK *t = f_8C0A36C6(side);

    if (!t) {
        return 0;
    }
    return t->work;
}

/* the task of an id's member, */
TASK *f_8C0A377A(unsigned long id)
{
    long side = (id & 12) >> 2;
    long m = (id & 48) >> 4;

    return g_8C27CBA4[side].tasks[m];
}

/* the task at 84 of the other side, */
TASK *f_8C0A37B8(unsigned long id)
{
    long unused;
    long side = f_8C0A3644(id);

    return g_8C27CBA4[side].t84;
}

/* and of a side */
TASK *f_8C0A37E2(long side)
{
    return g_8C27CBA4[side].t84;
}

/* and their work areas: the fighter of an id, */
void *f_8C0A3806(unsigned long id)
{
    TASK *t = f_8C0A377A(id);

    if (!t) {
        return 0;
    }
    return t->work;
}

/* the one facing it, */
void *f_8C0A3836(unsigned long id)
{
    TASK *t = f_8C0A37B8(id);

    if (!t) {
        return 0;
    }
    return t->work;
}

/* a side's, */
void *f_8C0A3866(long side)
{
    TASK *t;

    if ((t = f_8C0A37E2(side)) != 0) {
        return t->work;
    }
    return 0;
}

/* the other side's, */
void *f_8C0A3894(long side)
{
    TASK *t = f_8C0A37E2(f_8C0A3614(side));

    if (!t) {
        return 0;
    }
    return t->work;
}

/* and a member's */
void *f_8C0A38CA(long side, long m)
{
    TASK *t = g_8C27CBA4[side].tasks[m];

    if (t) {
        return t->work;
    }
    return 0;
}

/* the byte at 4 of an id's side, */
char f_8C0A390C(unsigned long id)
{
    long side = (id & 12) >> 2;
    long m = (id & 48) >> 4;

    return g_8C27CBA4[side].b4;
}

/* of the other side, */
char f_8C0A3940(unsigned long id)
{
    long side = f_8C0A3644(id);

    return g_8C27CBA4[side].b4;
}

/* of a side, */
char f_8C0A396A(long side)
{
    return g_8C27CBA4[side].b4;
}

unsigned char f_8C0A3AF0(void);

/* and of the side whose bit 1 is set, else the first */
char f_8C0A398E(void)
{
    long side = 0;
    unsigned char f;

    f = f_8C0A3AF0();
    if (f & 2) {
        side = 1;
    }
    return g_8C27CBA4[side].b4;
}

/* the sides whose byte at 10 is 2, a bit each */
unsigned char f_8C0A39C8(void)
{
    long i;
    long unused;
    unsigned char r = 0;

    for (i = 0; i < 4; i++) {
        if (g_8C27CBA4[i].b10 == 2) {
            r |= 1 << i;
        }
    }
    return r;
}

/* the life of an id's member */
short f_8C0A3A18(unsigned long id)
{
    long side;
    long m;
    long unused;
    short r = 0;

    side = (id & 12) >> 2;
    m = (id & 48) >> 4;
    r = g_8C27CBA4[side].team[m].w8;
    return r;
}

/* the life left in a team: each member's, less one for each that is out */
short f_8C0A3A60(unsigned char side)
{
    long i;
    short r = 0;

    for (i = 0; i < g_8C27CBA4[side].b5; i++) {
        if (g_8C27CBA4[side].team[i].w8 > -1) {
            r += g_8C27CBA4[side].team[i].w8;
        } else {
            r--;
        }
    }
    return r;
}

/* bit 0 of each player's byte at 6, a bit each */
unsigned char f_8C0A3AF0(void)
{
    long i;
    long v;
    unsigned char r = 0;

    for (i = 0; i < g_8C27CB70; i++) {
        v = g_8C27CBA4[i].b6;
        v = v & 1;
        r |= v << i;
    }
    return r;
}

/* who is ahead: 2 when neither side's bit is set in the second set, 1 when a side is set in
 * both, else 0 */
unsigned char f_8C0A3B50(void)
{
    unsigned char a;
    unsigned char b;

    a = f_8C0A39C8();
    a = a & 3;
    b = f_8C0A3AF0();
    b = b & 3;
    if (b == 0) {
        return 2;
    }
    if ((a & 1) && (b & 1)) {
        return 1;
    }
    if ((a & 2) && (b & 2)) {
        return 1;
    }
    return 0;
}

/* the members of a team still in the round */
long f_8C0A3BBE(unsigned char side)
{
    long i;
    long n;
    TASK *t;
    FTR *f;

    n = 0;
    for (i = 0; i < g_8C27CBA4[side].b5; i++) {
        t = g_8C27CBA4[side].tasks[i];
        if (t) {
            f = t->work;
            if (!(f->b1264 & 128)) {
                n++;
            }
        }
    }
    return n;
}

/* is the n-th member in a team's order out of the round: -1 if so */
char f_8C0A3C44(unsigned char side, unsigned char n)
{
    unsigned char m;
    FTR *f;

    m = g_8C27CBA4[side].b40[n];
    f = (FTR *)g_8C27CBA4[side].tasks[m];
    if (!(f->b1264 & 128)) {
        return 0;
    }
    return -1;
}

/* the member a team would change to, forward (1) or back (0) in its order: 255 if none */
unsigned char f_8C0A3CAC(unsigned char side, unsigned char dir)
{
    unsigned char m;
    TASK *t;
    FTR *f;
    long n;

    n = f_8C0A3BBE(side);
    if (n <= 1) {
        return 255;
    }
    switch (dir) {
    case 1:
        m = g_8C27CBA4[side].b40[2];
        t = g_8C27CBA4[side].tasks[m];
        f = t->work;
        if (!(f->b1264 & 128)) {
            return 1;
        }
    case 0:
        m = g_8C27CBA4[side].b40[1];
        t = g_8C27CBA4[side].tasks[m];
        f = t->work;
        if (!(f->b1264 & 128)) {
            return 0;
        }
        break;
    default:
        break;
    }
    return 255;
}

/* can a fighter change places with a member now: the member's place, else 255 */
unsigned char f_8C0A3D98(FTR *p, unsigned char dir)
{
    unsigned char side;
    char unused[10];

    side = (p->l220 & 12) >> 2;
    if (p->fl[4] & 0x400000) {
        return 255;
    }
    if (g_8C35BF24 & 0x10100) {
        return 255;
    }
    if (g_8C27CBA4[side].b5 == 1) {
        return 255;
    }
    if (p->fl[1] & 0x2000) {
        return 255;
    }
    if (p->fl[0] & 0x76000) {
        return 255;
    }
    return f_8C0A3CAC(side, dir);
}

/* the same for a change during a combo, */
unsigned char f_8C0A3E64(FTR *p, unsigned char dir)
{
    unsigned char side;
    char unused[26];

    side = (p->l220 & 12) >> 2;
    if (p->fl[4] & 0x1000000) {
        return 255;
    }
    if (p->fl[4] & 0x10000000) {
        return 255;
    }
    if (g_8C35BF24 & 0x10100) {
        return 255;
    }
    if (g_8C27CBA4[side].b5 == 1) {
        return 255;
    }
    if (p->fl[1] & 0x2000) {
        return 255;
    }
    if (p->fl[0] & 0x76000) {
        return 255;
    }
    return f_8C0A3CAC(side, dir);
}

/* for one on a hit, */
unsigned char f_8C0A3F50(FTR *p, unsigned char dir)
{
    unsigned char side;
    char unused[26];

    side = (p->l220 & 12) >> 2;
    if (p->fl[4] & 0x2000000) {
        return 255;
    }
    if (p->fl[4] & 0x20000000) {
        return 255;
    }
    if (g_8C35BF24 & 0x10100) {
        return 255;
    }
    if (p->b1264 & 192) {
        return 255;
    }
    if (g_8C27CBA4[side].b5 == 1) {
        return 255;
    }
    if (p->fl[1] & 0x2000) {
        return 255;
    }
    if (p->fl[0] & 0x76000) {
        return 255;
    }
    if (!(p->b647 & 8)) {
        return 255;
    }
    return f_8C0A3CAC(side, dir);
}

/* and for one in a pose */
unsigned char f_8C0A4070(FTR *p, unsigned char dir)
{
    unsigned char side;
    char unused[26];

    side = (p->l220 & 12) >> 2;
    if (p->fl[4] & 0x800000) {
        return 255;
    }
    if (g_8C35BF24 & 0x10100) {
        return 255;
    }
    if (g_8C27CBA4[side].b5 == 1) {
        return 255;
    }
    if (p->fl[1] & 0x2000) {
        return 255;
    }
    if (p->fl[0] & 0x76000) {
        return 255;
    }
    if (p->fl[5] & 31) {
        return 255;
    }
    return f_8C0A3CAC(side, dir);
}

/* is a fighter falling from high up in the air */
long f_8C0A4158(FTR *p)
{
    if ((p->fl[3] & 0x2000) && (p->fl[1] & 0x2000) && p->l28 < 0 && p->y >= 544) {
        return 1;
    }
    return 0;
}

/* may a fighter's team change members in a pose */
long f_8C0A41A2(FTR *p, unsigned char dir)
{
    unsigned char side;
    char unused[26];

    side = (p->l220 & 12) >> 2;
    if (g_8C35BF24 & 0x10100) {
        return 0;
    }
    if (p->fl[1] & 0x2000) {
        return 0;
    }
    if (p->fl[0] & 0x76000) {
        return 0;
    }
    if (p->fl[5] & 31) {
        return 0;
    }
    return 1;
}

/* how far apart an id's fighter and the one facing it stand */
short f_8C0A422E(unsigned long id)
{
    TASK *t1;
    TASK *t2;
    FTR *f1;
    FTR *f2;
    short d;

    t1 = f_8C0A377A(id);
    t2 = f_8C0A37B8(id);
    f1 = t1->work;
    f2 = t2->work;
    d = fabsf((float)(f1->x - f2->x));
    return d;
}

/* a member that is not its team's first asks for action 66 */
void f_8C0A4276(FTR *p)
{
    if (g_8C27CBA4[(p->l220 & 12) >> 2].b40[0] != (p->l220 & 48) >> 4) {
        p->w242 = 66;
        p->w1292 = p->w242;
    }
}

/* the word at 18 of an id's side: read and set, */
short f_8C0A42C8(unsigned long id)
{
    long side = (id & 12) >> 2;

    return g_8C27CBA4[side].w18;
}

long f_8C0A42F0(unsigned long id, short v)
{
    long side = (id & 12) >> 2;

    g_8C27CBA4[side].w18 = v;
    return 0;
}

/* and of the other side */
short f_8C0A4324(unsigned long id)
{
    long side = f_8C0A3644(id);

    return g_8C27CBA4[side].w18;
}

long f_8C0A4354(unsigned long id, short v)
{
    long side = f_8C0A3644(id);

    g_8C27CBA4[side].w18 = v;
    return 0;
}

/* the action a fighter asks for: the first of a list of tests that gives one (the lists are
 * below, by the fighter's state), else -1 */
typedef short (*ACTTEST)(FTR *p);

/* the action tests (the fighter's files) */
short f_8C07794C(FTR *p);
short f_8C07799C(FTR *p);
short f_8C0779EC(FTR *p);
short f_8C077A44(FTR *p);
short f_8C077A9C(FTR *p);
short f_8C077AF4(FTR *p);
short f_8C077BFC(FTR *p);
short f_8C077C4E(FTR *p);
short f_8C077CB6(FTR *p);
short f_8C077D12(FTR *p);
short f_8C077D82(FTR *p);
short f_8C077DE4(FTR *p);
short f_8C077FDC(FTR *p);
short f_8C07822E(FTR *p);
short f_8C078556(FTR *p);
short f_8C078768(FTR *p);
short f_8C078868(FTR *p);
short f_8C07CC98(FTR *p);
short f_8C09DF02(FTR *p);
short f_8C0AE4EE(FTR *p);
short f_8C0B8F4E(FTR *p);

/* on the ground, */
ACTTEST g_8C12B3A8[8] = {
    f_8C0AE4EE, f_8C077A9C, f_8C07CC98,
    f_8C09DF02, f_8C077C4E, f_8C077CB6,
    f_8C07794C, f_8C07799C,
};
/* in the air */
ACTTEST g_8C12B3C8[5] = {
    f_8C0AE4EE, f_8C077A44, f_8C09DF02,
    f_8C07794C, f_8C07799C,
};

short f_8C0A4390(FTR *p)
{
    short r;
    long i;
    long n;
    ACTTEST *tbl;

    if (p->fl[2] & 1) {
        n = 5;
        tbl = g_8C12B3C8;
    } else {
        n = 8;
        tbl = g_8C12B3A8;
    }
    for (i = 0; i < n; i++) {
        g_8C3599C0 = i;
        if ((r = tbl[i](p)) != -1) {
            return r;
        }
    }
    return -1;
}

/* the same in a combo: on the ground, */
ACTTEST g_8C12B3DC[21] = {
    f_8C0AE4EE, f_8C0B8F4E, f_8C077A44,
    f_8C077A9C, f_8C07CC98, f_8C09DF02,
    f_8C0779EC, f_8C077AF4, f_8C077BFC,
    f_8C077C4E, f_8C077CB6, f_8C077D82,
    f_8C077D12, f_8C077DE4, f_8C078768,
    f_8C07822E, f_8C077FDC, f_8C078556,
    f_8C078868, f_8C07794C, f_8C07799C,
};
/* while guarding, */
ACTTEST g_8C12B430[8] = {
    f_8C0AE4EE, f_8C077A44, f_8C077A9C,
    f_8C09DF02, f_8C0779EC, f_8C077AF4,
    f_8C07794C, f_8C07799C,
};
/* in the air */
ACTTEST g_8C12B450[6] = {
    f_8C0AE4EE, f_8C09DF02, f_8C0779EC,
    f_8C077A44, f_8C07794C, f_8C07799C,
};

short f_8C0A4410(FTR *p)
{
    short r;
    long i;
    long n;
    ACTTEST *tbl;

    if (p->fl[2] & 1) {
        n = 6;
        tbl = g_8C12B450;
    } else if (p->fl[0] & 0x20000) {
        n = 8;
        tbl = g_8C12B430;
    } else {
        n = 21;
        tbl = g_8C12B3DC;
    }
    for (i = 0; i < n; i++) {
        g_8C3599C0 = i;
        if ((r = tbl[i](p)) != -1) {
            return r;
        }
    }
    return -1;
}

ACTTEST g_8C12B468[4] = {
    f_8C0AE4EE, f_8C09DF02, f_8C07794C,
    f_8C07799C,
};
ACTTEST g_8C12B478[4] = {
    f_8C0AE4EE, f_8C09DF02, f_8C07794C,
    f_8C07799C,
};
ACTTEST g_8C12B488[6] = {
    f_8C0AE4EE, f_8C07CC98, f_8C09DF02,
    f_8C077D12, f_8C07794C, f_8C07799C,
};
ACTTEST g_8C12B4A0[6] = {
    f_8C0AE4EE, f_8C07CC98, f_8C09DF02,
    f_8C077D12, f_8C07794C, f_8C07799C,
};
ACTTEST g_8C12B4B8[4] = {
    f_8C0AE4EE, f_8C09DF02, f_8C07794C,
    f_8C07799C,
};
ACTTEST g_8C12B4C8[4] = {
    f_8C0AE4EE, f_8C09DF02, f_8C07794C,
    f_8C07799C,
};
ACTTEST g_8C12B4D8[4] = {
    f_8C0AE4EE, f_8C09DF02, f_8C07794C,
    f_8C07799C,
};
ACTTEST g_8C12B4E8[4] = {
    f_8C0AE4EE, f_8C09DF02, f_8C07794C,
    f_8C07799C,
};
unsigned short f_8C096722(FTR *p);         /* is a fighter on an object (stage.c) */

/* the other lists of tests */
short f_8C0A44B4(FTR *p)
{
    short r;
    long i;
    long n;
    ACTTEST *tbl;

    n = 4;
    tbl = g_8C12B468;
    for (i = 0; i < n; i++) {
        g_8C3599C0 = i;
        if ((r = tbl[i](p)) != -1) {
            return r;
        }
    }
    return -1;
}
short f_8C0A4518(FTR *p)
{
    short r;
    long i;
    long n;
    ACTTEST *tbl;

    n = 4;
    tbl = g_8C12B478;
    for (i = 0; i < n; i++) {
        g_8C3599C0 = i;
        if ((r = tbl[i](p)) != -1) {
            return r;
        }
    }
    return -1;
}

short f_8C0A4580(FTR *p)
{
    short r;
    long i;
    long n;
    ACTTEST *tbl;

    n = 6;
    tbl = g_8C12B488;
    for (i = 0; i < n; i++) {
        g_8C3599C0 = i;
        if ((r = tbl[i](p)) != -1) {
            return r;
        }
    }
    return -1;
}

short f_8C0A45E4(FTR *p)
{
    short r;
    long i;
    long n;
    ACTTEST *tbl;

    if (f_8C096722(p)) {
        n = 4;
        tbl = g_8C12B4B8;
    } else {
        n = 6;
        tbl = g_8C12B4A0;
    }
    for (i = 0; i < n; i++) {
        g_8C3599C0 = i;
        if ((r = tbl[i](p)) != -1) {
            return r;
        }
    }
    return -1;
}

short f_8C0A466C(FTR *p)
{
    short r;
    long i;
    long n;
    ACTTEST *tbl;

    n = 4;
    tbl = g_8C12B4C8;
    for (i = 0; i < n; i++) {
        g_8C3599C0 = i;
        if ((r = tbl[i](p)) != -1) {
            return r;
        }
    }
    return -1;
}

short f_8C0A46D0(FTR *p)
{
    short r;
    long i;
    long n;
    ACTTEST *tbl;

    n = 4;
    tbl = g_8C12B4D8;
    for (i = 0; i < n; i++) {
        g_8C3599C0 = i;
        if ((r = tbl[i](p)) != -1) {
            return r;
        }
    }
    return -1;
}

short f_8C0A4734(FTR *p)
{
    short r;
    long i;
    long n;
    ACTTEST *tbl;

    n = 4;
    tbl = g_8C12B4E8;
    for (i = 0; i < n; i++) {
        g_8C3599C0 = i;
        if ((r = tbl[i](p)) != -1) {
            return r;
        }
    }
    return -1;
}

/* may a fighter's team change members now (two kinds): not when its side's word at 44 is
 * positive */
long f_8C0A479C(FTR *p)
{
    long side;
    long n;
    long unused;

    side = (p->l220 & 12) >> 2;
    if (p->fl[4] & 0x100000) {
        return 0;
    }
    if (g_8C35BF24 & 0x10100) {
        return 0;
    }
    if (g_8C27CBA4[side].b5 == 1) {
        return 0;
    }
    n = f_8C0A3BBE(side);
    if (n <= 1) {
        return 0;
    }
    if (g_8C27CBA4[side].w44 <= 0) {
        return 1;
    }
    return 0;
}

long f_8C0A4850(FTR *p)
{
    long side;
    long n;
    long unused;

    side = (p->l220 & 12) >> 2;
    if (p->fl[4] & 0x200000) {
        return 0;
    }
    if (g_8C35BF24 & 0x10100) {
        return 0;
    }
    if (g_8C27CBA4[side].b5 == 1) {
        return 0;
    }
    n = f_8C0A3BBE(side);
    if (n <= 1) {
        return 0;
    }
    if (g_8C27CBA4[side].w44 <= 0) {
        return 1;
    }
    return 0;
}

/* is an id's side's word at 44 not positive */
long f_8C0A4910(unsigned long id)
{
    long side = (id & 12) >> 2;

    if (g_8C27CBA4[side].w44 <= 0) {
        return 1;
    }
    return 0;
}

extern char g_8C27CA9D;

/* a side's count at 20: set from g_8C27CA9D, both kept to 99 */
void f_8C0A4948(unsigned char side)
{
    g_8C27CBA4[side].w20 = g_8C27CA9D;
    if (g_8C27CBA4[side].w20 >= 99) {
        g_8C27CBA4[side].w20 = 99;
        g_8C27CA9D = 99;
    }
}

/* one more of the count at 22, up to 99, */
void f_8C0A49A0(unsigned char side)
{
    g_8C27CBA4[side].w22++;
    if (g_8C27CBA4[side].w22 >= 99) {
        g_8C27CBA4[side].w22 = 99;
    }
}

/* and of the one at 20 */
void f_8C0A49EC(unsigned char side)
{
    g_8C27CBA4[side].w20++;
    if (g_8C27CBA4[side].w20 >= 99) {
        g_8C27CBA4[side].w20 = 99;
    }
}

/* the character of an id's member */
char f_8C0A4A38(unsigned long id)
{
    long side = (id & 12) >> 2;
    long m = (id & 48) >> 4;

    return g_8C27CBA4[side].team[m].b1;
}

void *f_8C0A3836(unsigned long id);

/* is the fighter facing away from the one it faces: bit 0 at 1176 */
void f_8C0A4A78(FTR *p)
{
    FTR *o;
    FTR *a;
    FTR *b;

    o = f_8C0A3836(p->l220);
    a = p;
    b = o;
    p->fl[3] &= ~1;
    if (a->x == b->x) {
        return;
    }
    if (p->b140 & 2) {
        if (a->x < b->x) {
            return;
        }
    } else if (a->x > b->x) {
        return;
    }
    p->fl[3] |= 1;
    return;
}

long f_8C0A4B16(FTR *p)
{
    if (p->fl[3] & 1) {
        return 1;
    }
    return 0;
}

/* turn a fighter round */
void f_8C0A4B3C(FTR *p)
{
    p->b140 ^= 2;
    p->fl[0] &= ~1;
    return;
}

/* turn it round if it faces away */
char f_8C0A4B6C(FTR *p)
{
    char r;

    r = f_8C0A4B16(p);
    if (r) {
        f_8C0A4B3C(p);
    }
    return r;
}

/* the characters' kinds, a bit each (data below) */
unsigned long g_8C12B4F8[40] = {
    0x40000001, 0x40000001, 0x40000001, 0x80000002,
    0x40000002, 0x40000002, 0x40000004, 0x40000004,
    0x40000004, 0x40000008, 0x80000008, 0x80000008,
    0x80000010, 0x40000010, 0x40000010, 0x40000020,
    0x40000020, 0x80000020, 0x80000040, 0x40000040,
    0x80000040, 0x80000080, 0x80000080, 0x40000080,
    0x80000100, 0x80000100, 0x40000100, 0x40000200,
    0x80000200, 0x40000200, 0x40000400, 0x40000400,
    0x40000400, 0x40000800, 0x40001000, 0x40002000,
    0x40004000, 0x40008000, 0x40010000, 0x40020000,
};

/* the kind of the character a side has on the floor, as a number (10 twice in SNK's list) */
char f_8C0A4B98(long side)
{
    long u1;
    unsigned char c;
    char r;
    unsigned long mask;
    long u2;

    c = g_8C27CBA4[side].team[g_8C27CBA4[side].b1 & 15].b1;
    PORT_ONLY(c = port_theme(c);)
    mask = g_8C12B4F8[c];
    if ((mask & 0xFFFFFF) == 1) {
        r = 0;
    } else if ((mask & 0xFFFFFF) == 2) {
        r = 1;
    } else if ((mask & 0xFFFFFF) == 4) {
        r = 2;
    } else if ((mask & 0xFFFFFF) == 8) {
        r = 3;
    } else if ((mask & 0xFFFFFF) == 16) {
        r = 4;
    } else if ((mask & 0xFFFFFF) == 32) {
        r = 5;
    } else if ((mask & 0xFFFFFF) == 64) {
        r = 6;
    } else if ((mask & 0xFFFFFF) == 128) {
        r = 7;
    } else if ((mask & 0xFFFFFF) == 256) {
        r = 8;
    } else if ((mask & 0xFFFFFF) == 512) {
        r = 9;
    } else if ((mask & 0xFFFFFF) == 1024) {
        r = 10;
    } else if ((mask & 0xFFFFFF) == 1024) {
        r = 10;
    } else if ((mask & 0xFFFFFF) == 2048) {
        r = 11;
    } else if ((mask & 0xFFFFFF) == 4096) {
        r = 12;
    } else if ((mask & 0xFFFFFF) == 8192) {
        r = 13;
    } else if ((mask & 0xFFFFFF) == 16384) {
        r = 14;
    } else if ((mask & 0xFFFFFF) == 0x8000) {
        r = 15;
    } else if ((mask & 0xFFFFFF) == 0x10000) {
        r = 16;
    } else if ((mask & 0xFFFFFF) == 0x20000) {
        r = 17;
    }
    return r;
}

/* the kind of a team: the character on the floor if it is one of seven, else the kinds of
 * the three members together; kept at 4 of the side */
char f_8C0A4D6C(long side)
{
    long i;
    unsigned char c;
    char r;
    unsigned long mask;
    unsigned char cc;

    c = g_8C27CBA4[side].team[g_8C27CBA4[side].b1 & 15].b1;
    mask = 0;
    for (i = 0; i < 3; i++) {
        cc = g_8C27CBA4[side].team[i].b1;
        PORT_ONLY(if (cc > 40) { mask |= port_kind(cc); continue; })
        mask |= g_8C12B4F8[cc];
    }
    if (c == 33) {
        r = 11;
    } else if (c == 34) {
        r = 12;
    } else if (c == 35) {
        r = 13;
    } else if (c == 36) {
        r = 14;
    } else if (c == 37) {
        r = 15;
    } else if (c == 38) {
        r = 16;
    } else if (c == 39) {
        r = 17;
    } else if ((mask & 0xFFFFFF) == 1) {
        r = 0;
    } else if ((mask & 0xFFFFFF) == 2) {
        r = 1;
    } else if ((mask & 0xFFFFFF) == 4) {
        r = 2;
    } else if ((mask & 0xFFFFFF) == 8) {
        r = 3;
    } else if ((mask & 0xFFFFFF) == 16) {
        r = 4;
    } else if ((mask & 0xFFFFFF) == 32) {
        r = 5;
    } else if ((mask & 0xFFFFFF) == 64) {
        r = 6;
    } else if ((mask & 0xFFFFFF) == 128) {
        r = 7;
    } else if ((mask & 0xFFFFFF) == 256) {
        r = 8;
    } else if ((mask & 0xFFFFFF) == 512) {
        r = 9;
    } else if ((mask & 0xFFFFFF) == 1024) {
        r = 10;
    } else if ((mask & 0xFF000000) == 0xC0000000) {
        r = 18;
    } else if ((mask & 0xFF000000) == 0x40000000) {
        r = 19;
    } else if ((mask & 0xFF000000) == 0x80000000) {
        r = 20;
    }
    g_8C27CBA4[side].b4 = r;
    return g_8C27CBA4[side].b4;
}

long f_8C0A4FA4(FTR *p, unsigned char n)
{
    return 0;
}

extern short g_8C27CAB8;                    /* the screen's left edge */
extern short g_8C27CABA;                    /* and its right edge */

/* is a fighter at an edge of the screen: -1 near the left, -2 near the right, else 0 */
long f_8C0A4FBC(FTR *p)
{
    FTR *q;
    short left;
    short right;

    left = g_8C27CAB8 + 32;
    right = g_8C27CABA - 32;
    if ((q = p)->x <= left) {
        return -1;
    }
    if (q->x >= right) {
        return -2;
    }
    return 0;
}

short f_8C0BCFEE(short chr, short r, long n);  /* a character's value from its table (player.c) */

/* damage of a kind, raised for the bits set in flags */
short f_8C0A500C(short chr, unsigned long flags, short r, long kind)
{
    short v;
    long i;

    switch (kind) {
    case 0:
        v = f_8C0BCFEE(chr, r, 2);
        break;
    case 1:
        v = f_8C0BCFEE(chr, r, 3);
        break;
    case 2:
    case 3:
        v = f_8C0BCFEE(chr, r, 8);
        break;
    default:
        v = f_8C0BCFEE(chr, r, 2);
        break;
    }
    for (i = 0; i < 32; i++) {
        if ((1 << i) & flags) {
            switch (i) {
            case 0:
                v *= 1.25f;
                break;
            case 2:
                v *= 1.125f;
                break;
            case 11:
                v *= 1.125f;
                break;
            case 26:
                v *= 1.5f;
                break;
            default:
                break;
            }
        }
    }
    return v;
}

/* the value at 9 of a character's table */
short f_8C0A5148(short chr, short r, long n)
{
    short v;

    v = f_8C0BCFEE(chr, r, 9);
    v *= 1.0f;
    return v;
}

/* the values at 6 and 7 of a character's table, by kind */
short f_8C0A5190(short chr, short r, long kind)
{
    short v;

    switch (kind) {
    case 0:
        v = f_8C0BCFEE(chr, r, 6);
        break;
    case 1:
        v = f_8C0BCFEE(chr, r, 7);
        break;
    case 2:
    case 3:
        v = 0;
        break;
    default:
        v = f_8C0BCFEE(chr, r, 6);
        break;
    }
    v *= 1.0f;
    return v;
}

/* the damage left after the hits of a combo: 5 % less for each two hits past two */
float f_8C0A522C(unsigned long id, short chr, short r)
{
    long side;
    unsigned char n;
    float f;
    unsigned char c;

    side = (id & 12) >> 2;
    n = g_8C27CBA4[side].b7;
    if (n <= 2) {
        f = 1.0f;
    } else {
        c = f_8C0BCFEE(chr, r, 1);
        if (c) {
            f = (float)(75 - (n >> 1) * 5) / 100.0f;
        } else {
            f = 1.0f;
        }
    }
    return f;
}

/* the damage factor for the life an id's member has left */
float f_8C0A52CA(unsigned long id)
{
    long side1;
    long side2;
    long i;
    float life;
    struct {
        float pct;
        float f;
    } t[3] = {{40.0f, 1.0f}, {15.0f, 0.75f}, {0.0f, 0.5f}};
    unsigned char n;

    n = 3;
    side1 = (id & 12) >> 2;
    side2 = (id & 12) >> 2;
    life = (float)f_8C0A3A18(id) / 112.0f * 100.0f;
    for (i = 0; i < n; i++) {
        if (life >= t[i].pct) {
            return t[i].f;
        }
    }
    return 1.0f;
}

short f_8C0BCF8C(long player, long chr, long idx);  /* a player's value from its table (player.c) */
int rand(void);

/* the damage of a hit, negative: the attack's damage times the attacker's strength (with a
 * random part), the combo factor and the factor for the life left; at least 1 */
short f_8C0A5378(unsigned long id, short chr, long unused, unsigned long id2, short chr2,
                 unsigned long flags, short r, long kind, void *out)
{
    short a;
    short b;
    float f1;
    float f2;
    short dmg;
    short res;
    float fac;

    res = 0;
    fac = 0.0f;
    if (dmg = f_8C0A500C(chr2, flags, r, kind)) {
        a = f_8C0BCF8C(id, (unsigned short)chr, 0);
        b = (short)(rand() * (9.0f / 32768.0f)) - 4;
        f1 = f_8C0A522C(id2, chr2, r);
        f2 = f_8C0A52CA(id);
        fac = (float)(a + b) / 100.0f * f1 * f2;
        res = dmg * fac;
        if (res <= 0) {
            res = 1;
        }
        res = -res;
        if (id2 & 0x100000) {
            res = -1;
        }
    }
    return res;
}

/* the guard damage of a hit, negative and at least 1 */
short f_8C0A5464(unsigned long id, short chr, long u2, long u3, short chr2, unsigned long flags,
                 short r, long u7, void *out)
{
    short a;
    short v;
    short res;

    res = 0;
    a = f_8C0BCF8C(id, (unsigned short)chr, 2);
    if (v = f_8C0A5148(chr2, r, 0)) {
        res = (float)a / 100.0f * v;
        if (res <= 0) {
            res = 1;
        }
        res = -res;
    }
    return res;
}

/* the stun of a hit, negative and at least 1; none for flag 16 */
short f_8C0A54E8(unsigned long id, short chr, long u2, long u3, short chr2, unsigned long flags,
                 short r, long kind, void *out)
{
    short a;
    short v;
    short res;

    res = 0;
    a = f_8C0BCF8C(id, (unsigned short)chr, 5);
    if (v = f_8C0A5190(chr2, r, kind)) {
        res = (float)a / 100.0f * v;
        if (res <= 0) {
            res = 1;
        }
        res = -res;
    }
    if (flags & 16) {
        res = 0;
    }
    return res;
}

/* the larger of two */
short f_8C0A557C(short a, short b)
{
    if (a < b) {
        return b;
    }
    return a;
}

void syMemSet(void *p, long c, long n);
long f_8C0A77F8(short dmg);
short f_8C0A784E(unsigned long id, long n);
void f_8C0A5E94(long port, long n);
void f_8C0BA50C(long port, void *hit);

#ifdef KOFXI_PORT
void training_guarded(long side);         /* port/src/training.c */
#endif

/* what a hit does to a fighter, by kind (0: hit, 1: guarded, 2: guarded in the air):
 * life, stun and guard taken, and the gauges */
void f_8C0A55A4(FTR *p, unsigned char kind)
{
    FTR *att;
    FTR *q;
    short dmg;
    short stun;
    short guard;
    long l32;
    short s30;
    long l24;
    long r;
    long l16;
    struct {
        char unk0[8];
        char b8;
        char unk9;
        short w10;
        short w12;
    } hit;

    dmg = 0;
    stun = 0;
    guard = 0;
    l32 = 0;
    s30 = 0;
    r = 0;
    syMemSet(&hit, 0, 14);
    att = p->p1304;
    q = f_8C0A3806(att->l220);
    r = p->b879;
    if (att) {
        switch (kind) {
        case 0:
            q->h.gauge[0][1] += f_8C0BCFEE(att->w234, r, 11);
            p->h.gauge[0][1] += f_8C0BCFEE(att->w234, r, 13) + 1;
            if (att->fl[2] & 0x400000) {
                l24 = 1;
            } else {
                l24 = 0;
            }
            dmg = f_8C0A5378(p->l220, p->w234, p->l248, att->l220, att->w234, q->l248, p->b879, l24,
                             &hit);
            stun = f_8C0A54E8(p->l220, p->w234, p->l248, att->l220, att->w234, q->l248, p->b879, l24,
                              &hit);
            l32 = f_8C0BCFEE(att->w234, r, 15) * 100;
            l16 = f_8C0A77F8(dmg);
            p->h.w1260 -= f_8C0A784E(att->l220, l16);
            p->h.w1262 = f_8C0A557C(p->h.w1262, l16);
            break;
        case 1:
            s30 = f_8C0BCFEE(att->w234, r, 11);
            if (s30) {
                s30 /= 4;
                if (s30) {
                    q->h.gauge[0][1] += s30;
                } else {
                    q->h.gauge[0][1]++;
                }
            }
            p->h.gauge[0][1]++;
            l24 = 2;
            dmg = f_8C0A5378(p->l220, p->w234, p->l248, att->l220, att->w234, q->l248, p->b879, l24,
                             &hit);
            guard = f_8C0A5464(p->l220, p->w234, p->l248, att->l220, att->w234, q->l248, p->b879, l24,
                               &hit);
            break;
        case 2:
            s30 = f_8C0BCFEE(att->w234, r, 11);
            if (s30) {
                s30 /= 4;
                if (s30) {
                    q->h.gauge[0][1] += s30;
                } else {
                    q->h.gauge[0][1]++;
                }
            }
            p->h.gauge[0][1]++;
            l24 = 3;
            dmg = f_8C0A5378(p->l220, p->w234, p->l248, att->l220, att->w234, q->l248, p->b879, l24,
                             &hit);
            guard = 0;
            break;
        }
#ifdef KOFXI_PORT
        if (kind) {
            training_guarded((p->l220 & 12) >> 2);
        }
#endif
        if (att->l220 & 0x100000) {
            stun = 0;
            guard = 0;
            l32 = 0;
        }
        if (att->l248 & 0x800008) {
            stun = 0;
        }
        p->h.w1192 += dmg;
        p->h.w1212 += stun;
        p->h.w1220 += guard;
        f_8C0A5E94((att->l220 & 12) >> 2, l32);
        hit.w10 = -stun;
        hit.w12 = -guard;
        hit.b8 = l24;
        f_8C0BA50C((att->l220 & 12) >> 2, &hit);
    }
}

/* a member's value at 56 (nothing is done with it) */
#ifdef KOFXI_PORT
short
#else
void                            /* SNK forgot the return: v happens to stay in r0 */
#endif
f_8C0A5A50(long side, long m)
{
    short v;

    v = g_8C27CBA4[side].l56[m];
#ifdef KOFXI_PORT
    return v;
#endif
    return;
}

typedef struct obj OBJ;
unsigned short *f_8C0BCF20(long ch, long n);
void f_8C084038(long a, long b, short c, short d, OBJ *p);

/* places an effect from a character's table: the offset turned by side (0: x 0, 1: as is,
 * 2: mirrored) and scaled by size */
void f_8C0A5A80(unsigned short chr, unsigned char side, unsigned char size, OBJ *o)
{
    short v[3];
    short *p;
    char unused[2];
    short def[3] = {789, 2626, -2528};

    if (!(p = (short *)f_8C0BCF20(chr, 2))) {
        p = def;
    }
    switch (side) {
    case 0:
        v[0] = 0;
        v[1] = p[1];
        v[2] = p[2];
        break;
    case 1:
        v[0] = p[0];
        v[1] = p[1];
        v[2] = p[2];
        break;
    case 2:
        v[0] = -p[0];
        v[1] = p[1];
        v[2] = p[2];
        break;
    }
    switch (size) {
    case 0:
        break;
    case 1:
        v[1] *= 0.670000017f;   /* SHC cuts decimal constants down: 0.67 would be one bit low */
        break;
    case 2:
        v[0] *= 1.5f;
        v[1] *= 0.670000017f;   /* SHC cuts decimal constants down: 0.67 would be one bit low */
        break;
    case 3:
        v[0] *= 1.6000000239f;
        break;
    case 4:
        break;
    }
    f_8C084038(1, 3, v[0], 0, o);
    f_8C084038(2, 4, v[1], v[2], o);
    return;
}

void f_8C0A5D6C(long i, long j, unsigned char side);

/* adds what the hits of the frame put into the gauges to the side's totals */
void f_8C0A5BF0(FTR *p)
{
    long i;
    long j;
    long unused;
    unsigned char side;
    HITS *q;

    side = (p->l220 & 12) >> 2;
    q = &p->h;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            if (i == 0) {
                if (!(p->fl[4] & 0x4000000)) {
                    g_8C27CBA4[side].l56[i] += q->gauge[i][j];
                } else if (q->gauge[i][j] <= 0) {
                    g_8C27CBA4[side].l56[i] += q->gauge[i][j];
                }
                q->gauge[i][j] = 0;
            } else {
                g_8C27CBA4[side].l56[i] += q->gauge[i][j];
                q->gauge[i][j] = 0;
            }
            f_8C0A5D6C(i, j, side);
        }
    }
}

/* keeps a gauge's total in range: the power gauge to 112 a stock, with a stock more for each
 * member out (and 560 at most), the other to 224 */
void f_8C0A5D6C(long i, long j, unsigned char side)
{
    long n;
    short out;

    n = f_8C0A3BBE(side);
    out = 3 - n;
    if (out <= 0) {
        out = 0;
    }
    switch (i) {
    case 0:
        if (g_8C27CBA4[side].l56[0] >= out * 112 + 336) {
            g_8C27CBA4[side].l56[0] = out * 112 + 336;
        }
        if (g_8C27CBA4[side].l56[0] >= 560) {
            g_8C27CBA4[side].l56[0] = 560;
        }
        if (g_8C27CBA4[side].l56[0] <= 0) {
            g_8C27CBA4[side].l56[0] = 0;
        }
        break;
    case 1:
        if (g_8C27CBA4[side].l56[1] >= 224) {
            g_8C27CBA4[side].l56[1] = 224;
        }
        if (g_8C27CBA4[side].l56[1] <= 0) {
            g_8C27CBA4[side].l56[1] = 0;
        }
        break;
    }
}

extern unsigned char g_8C27CB5D;

/* adds to a side's value at 68, unless both players are machine-driven */
void f_8C0A5E94(long port, long n)
{
    if ((g_8C27CB5D & 3) != 3) {
        g_8C27CBA4[port].l68 += n;
    }
}
