/* bullet.c - the fighters' bullets and effects: copies of a fighter with tasks of their own,
 * the slots each side keeps for them, and what a bullet does when it is thrown or hit
 * From kofxi-atomiswave's src/game/bullet.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct TASK {
    int unk[2];
    void (*func)(struct TASK *t);   /* 8 */
    int unk12;
    void *work;                     /* 16 */
} TASK;

/* a hit, as a fighter keeps it (16 bytes) */
typedef struct {
    unsigned char b0;           /* 0 */
    unsigned char lvl;          /* 1: the attack's level */
    char unk2;
    unsigned char b3;           /* 3 */
    unsigned int id;           /* 4: the attacker's id */
    struct ftr *att;            /* 8: the attacker */
    unsigned char kind;         /* 12: the kind of hit */
    char unk13[3];
} HIT;

/* a fighter, as far as this file reads it */
typedef struct ftr {
    short x;                    /* 0 */
    short y;                    /* 2 */
    float f4;                   /* 4 */
    unsigned char b8;                    /* 8 */
    char unk9;
    short w10;                  /* 10 */
    short w12;                  /* 12 */
    short w14;                  /* 14 */
    char unk16[2];
    short w18;                  /* 18 */
    short w20;                  /* 20 */
    char unk22[2];
    int l24;                   /* 24 */
    int l28;                   /* 28 */
    int l32;                   /* 32 */
    char unk36[4];
    int l40;                   /* 40: where it holds who it carries */
    int l44;                   /* 44 */
    unsigned char b48;          /* 48 */
    unsigned char b49;          /* 49 */
    char unk50[10];
    short w60;                  /* 60 */
    short w62;                  /* 62 */
    int l64;                   /* 64 */
    int l68;                   /* 68 */
    int l72;                   /* 72 */
    int l76;                   /* 76 */
    union {
        int l;
        short w;
    } push;                     /* 80: how far it pushes */
    char unk84[56];
    unsigned char b140;         /* 140 */
    char unk141[3];
    float f144;                 /* 144 */
    float f148;                 /* 148 */
    char unk152[4];
    int l156;                  /* 156 */
    int l160;                  /* 160 */
    int l164;                  /* 164 */
    int l168;                  /* 168 */
    int l172;                  /* 172 */
    char unk176[4];
    int l180[4];               /* 180 */
    int l196[4];               /* 196 */
    short w212;                 /* 212 */
    short w214;                 /* 214 */
    unsigned char b216;                  /* 216 */
    unsigned char b217;                  /* 217 */
    char unk218[2];
    unsigned int l220;         /* 220: its id */
    char unk224[4];
    unsigned int l228;         /* 228 */
    char unk232[2];
    unsigned short w234;        /* 234: its character */
    unsigned short w236;        /* 236 */
    char unk238[2];
    short w240;                 /* 240: its action */
    unsigned short w242;        /* 242: the action asked for */
    char unk244[2];
    unsigned char b246;         /* 246: a state asked for, 255 none */
    unsigned char b247;         /* 247 */
    char unk248[268];
    unsigned char b516;         /* 516 */
    char unk517[99];
    char mot[8];                /* 616 */
    unsigned int l624;         /* 624 */
    char unk628[10];
    unsigned char b638;         /* 638 */
    unsigned char b639;         /* 639 */
    unsigned char b640;         /* 640 */
    char unk641[6];
    unsigned char b647;         /* 647 */
    char unk648[2];
    unsigned char b650;         /* 650 */
    char unk651;
    char x652[6];               /* 652 */
    unsigned short w658;        /* 658 */
    char unk660[4];
    char b664;                  /* 664 */
    char unk665[3];
    struct {
        char unk0[24];
        char x24[16];
    } x668[3];                  /* 668 */
    char unk788[72];
    unsigned char b860;         /* 860 */
    unsigned char b861;         /* 861 */
    char unk862;
    unsigned char b863;         /* 863 */
    int l864;                  /* 864 */
    struct ftr *p868;           /* 868: who it throws */
    unsigned char b872;         /* 872: the throw's row */
    char unk873[3];
    unsigned char b876;         /* 876: 2 while it is thrown */
    unsigned char b877;         /* 877 */
    unsigned char b878;         /* 878 */
    unsigned char b879;         /* 879 */
    int l880;                  /* 880 */
    struct ftr *p884;           /* 884: who throws it */
    unsigned char b888;         /* 888: its kind */
    char unk889[3];
    short w892;                 /* 892 */
    short w894;                 /* 894 */
    char unk896;
    unsigned char b897;         /* 897 */
    char unk898[24];
    short w922;                 /* 922 */
    short w924;                 /* 924 */
    char unk926[6];
    unsigned short w932;        /* 932 */
    char unk934[230];
    unsigned int fl[3];        /* 1164 */
    unsigned int fl2[3];       /* 1176 */
    char unk1188[22];
    short w1210;                /* 1210 */
    short w1212;                /* 1212 */
    char unk1214[6];
    short w1220;                /* 1220 */
    char unk1222[37];
    unsigned char b1259;        /* 1259 */
    char unk1260[4];
    unsigned char b1264;        /* 1264: 128 out of the round */
    char unk1265[27];
    short w1292;                /* 1292 */
    char unk1294[2];
    unsigned short *pc;         /* 1296: the script's next word */
    char b1300;                 /* 1300 */
    char unk1301[3];
    struct ftr *p1304;          /* 1304: who hit it */
    struct ftr *p1308;          /* 1308 */
    HIT h;                      /* 1312: the hit it takes */
    unsigned int l1328;        /* 1328 */
    unsigned short w1332;       /* 1332 */
    char unk1334[2];
    unsigned int l1336;        /* 1336 */
    short w1340;                /* 1340 */
    char unk1342[2];
    unsigned char b1344;        /* 1344 */
    char unk1345[3];
    int (*t1348[6])(struct ftr *p); /* 1348: the tests that end the step */
    unsigned char b1372;        /* 1372 */
    char unk1373[3];
    int (*t1376[6])(struct ftr *p); /* 1376: the same, for the one it holds */
    char unk1400[4];
    char b1404;                 /* 1404 */
    char b1405;                 /* 1405 */
    char b1406;                 /* 1406 */
    unsigned char b1407;        /* 1407 */
    char unk1408[2];
    short w1410;                /* 1410 */
    char unk1412[2];
    char b1414;                 /* 1414 */
    char unk1415[21];
    unsigned char b1436;        /* 1436 */
    char unk1437[7];
    unsigned int l1444;        /* 1444 */
    char unk1448[52];
    struct {
        char unk0[28];
        TASK *t28;              /* 28 */
    } *p1500;                   /* 1500 */
    unsigned short w1504;       /* 1504 */
    unsigned short w1506;       /* 1506 */
    unsigned char b1508;        /* 1508 */
    char unk1509[7];
    short w1516;                /* 1516 */
    short w1518;                /* 1518 */
    unsigned char b1520;                 /* 1520 */
    unsigned char b1521;                 /* 1521 */
    char unk1522[2];
    struct ftr *p1524;          /* 1524 */
    char x1528[4];              /* 1528 */
} FTR;

/* a team member (team.c) */
typedef struct {
    char unk0[12];
    short stun;                 /* 12: its stun gauge */
    short guard;                /* 14: its guard gauge */
    char unk16[8];
    unsigned char b24;          /* 24 */
    unsigned char b25;          /* 25 */
    char unk26[6];
} MEMBER;

/* a player's slot (team.c) */
typedef struct {
    char unk0[5];
    unsigned char members;       /* 5 */
    unsigned char b6;            /* 6 */
    unsigned char b7;            /* 7 */
    char unk8[4];
    unsigned int flags;          /* 12 */
    char unk10[2];
    unsigned short w18;          /* 18 */
    char unk14[20];
    unsigned char order[3];      /* 40 */
    char unk2B[57];
    TASK *t84;                   /* 84 */ /* +0x64 here */
    TASK *t88;                   /* 88 */ /* +0x68 here */
    TASK *t92[3];                /* 92 */ /* +0x6C here */
    TASK *tasks[3];              /* 104 */ /* +0x78 here */
    char unk84[36];
    TASK *t152[6];               /* 152 */ /* +0xA8 here */
    TASK *t176[8];               /* 176: the partners' tasks */ /* +0xC0 here */
    char unkE0[32];
    TASK *t208[8];               /* 208 */ /* +0x100 here */
    char unk120[44];
    MEMBER team[3];              /* 252 */ /* +0x14C here */
    char unk1AC[156];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */
extern PLAYER teams[4];

extern unsigned int D_01D4D918;
FTR *func_0018A010(unsigned int id);

extern unsigned int D_01D4D918;
TASK *func_00189F20(unsigned int id);
void func_0016ABF0(FTR *p);
void func_0012FE90(unsigned int id, int b);

void func_00185FC0(FTR *p);
void func_00180070(FTR *p);
void func_00180130(FTR *p);
void func_00180170(FTR *p);
void func_001800F0(FTR *p);
int func_0017FDD0(FTR *p, int c);
short func_0017FE30(FTR *p, int a, int b, unsigned short *out);
int func_00180230(FTR *p, FTR *q, int c);
void func_0016B220(FTR *p);
void func_0016AF30(FTR *p);
void func_0014E3F0(int n, FTR *p);
void func_001645E0(unsigned int id, unsigned short k, unsigned int id2);
void func_001649D0(TASK *t);

extern unsigned char D_0092F35B;

/* a partner's frame of throws: the one it takes, the one it makes */
void func_00163E80(FTR *p)
{
    unsigned short w = 0;
    short r = -1;
    FTR *q;
    FTR *o;
    unsigned short k;

    if (p->b860 == 1) {
        func_00185FC0(p);
    }
    if (p->b876 == 1) {
        func_00180070(p);
        p->p1304 = p->p884;
        k = p->b877 & 127;
        func_00180130(p);
        o = p->p1304;
        p->b1520--;
        p->fl[2] |= 1;
        p->l1328 |= 1;
        func_00180170(p);
        p->w1332 = w;
        return;
    }
    if (p->b860 == 1) {
        func_00180070(p);
        p->p1304 = p->p868;
        func_0012FE90(p->l220, 0);
        p->b650 = 0;
        o = p->p1304;
        k = p->b861 & 127;
        if (p->b872 >= 112) {
            p->p1308 = p->p868;
            switch (func_0017FDD0(p, p->b861)) {
            case 0:
                r = func_0017FE30(p, 0, p->b872 - 112, &w);
                if (r != -1) {
                    switch ((w & 0xC000) >> 14) {
                    case 0:
                        q = teams[(p->l220 & 12) >> 2].tasks[(p->l220 & 48) >> 4]->work;
                        q->w240 = r;
                        func_0016ABF0(q);
                        break;
                    case 1:
                        p->w240 = r;
                        func_0016B220(p);
                        break;
                    case 2:
                        p->w240 = r;
                        func_0016B220(p);
                        break;
                    case 3:
                        p->w240 = r;
                        func_0016AF30(p);
                        break;
                    }
                }
                break;
            default:
                break;
            }
        } else if (k >= 24 && k <= 27) {
            if (p->b140 & 2) {
                p->b140 &= 253;
            } else {
                p->b140 |= 2;
            }
            if (!p->w1506) {
                p->w1506 = p->l220 & 63;
                p->w1506 |= 0x8000;
            }
            if (o->b1436 & 2) {
                func_0014E3F0(o->l1444, o);
                o->b1436 &= 231;
            }
            func_001645E0(p->l220, p->b1508, o->l220);
            func_001800F0(p);
            p->fl[2] |= 0x200000;
            func_00180170(p);
            return;
        }
        p->b1520--;
        func_001800F0(p);
        if ((o->l220 & 0x8300) && (p->b861 < 15 || p->b861 >= 28)) {
            if (!func_00180230(p->p868, p, p->b861)) {
                p->fl[2] |= 0x80000;
            }
        } else {
            p->fl[2] |= 0x100000;
        }
        func_00180170(p);
        return;
    }
}

extern char D_003D0A18[];               /* the common texture list */
void func_00189CD0(int id, unsigned short ch, FTR *o);
float func_0012F9C0(unsigned int id, unsigned char row);
int func_0012E8C0(unsigned int id);
void func_0012E8F0(void *v, int n);
void func_00173B90(void *d, void *s);
void func_001601C0(int a, int b, int c, int d, void *e);
int func_00173B30(void *p);
FTR *func_00189FE0(unsigned int id);

/* sets a shadow fighter up as a copy of another, or as an empty one */
void func_001641B0(TASK *t, FTR *s, int fl)
{
    int i;
    FTR *o;
    FTR *x;
    int id;
    short ch;

    o = t->work;
    if (s) {
        id = (s->l220 & 63) | fl;
        ch = s->w234;
        func_00189CD0(id, ch, o);
        o->l228 = s->l228 & 63;
        o->l228 |= fl;
        o->b1521 = s->b1521;
        o->f144 = s->f144;
        o->f148 = s->f148;
        o->b140 = s->b140;
        o->b140 |= 60;
        o->x = s->x;
        o->y = s->y;
        o->l72 = 0;
        o->l76 = 0;
        o->f4 = s->f4 + 0.0010000001f;
        o->b8 = 1;
        o->f4 = func_0012F9C0(o->l220, o->b8);
        o->w1506 = s->w1506;
        o->l156 = s->l156;
        o->l160 = s->l160;
        o->l164 = 0;
        o->l168 = s->l168;
        for (i = 0; i < 4; i++) {
            o->l180[i] = s->l180[i];
            o->l196[i] = s->l196[i];
        }
        o->l172 = s->l172;
        o->w212 = s->w212;
        o->w214 = s->w214;
        o->b216 = s->b216;
        o->b217 = s->b217;
        func_0012E8F0(&o->x652[0], func_0012E8C0(s->l220));
        for (i = 0; i < 3; i++) {
            func_00173B90(&o->x668[i], &s->x668[i]);
            func_001601C0(1, 0, 0, 0, &o->x668[i].x24[0]);
        }
        o->p1524 = s;
        if ((o->l220 & 0x1E03C00) && (o->w1506 & 0x8000)) {
            id = o->w1506 & 63;
        } else if (o->l220 & 0x1E08000) {
            x = func_00189FE0(o->l220);
            id = x->l220;
        } else {
            id = o->l220;
        }
        func_0012E8F0(&o->x652[0], func_0012E8C0(id));
    } else {
        id = 0x10000;
        ch = 48;
        func_00189CD0(id, ch, o);
        o->b1521 = 0;
        o->f144 = 2.0f;
        o->f148 = 2.0f;
        o->b140 = 0;
        o->x = 320;
        o->y = 240;
        o->l72 = 0;
        o->l76 = 0;
        o->b8 = 9;
        o->f4 = func_0012F9C0(o->l220, o->b8);
        o->b664 = 38;
        o->l164 = 0;
        o->l160 = (int)D_003D0A18;
        o->l156 = 0;
        for (i = 0; i < 4; i++) {
            o->l180[i] = 0xFFFFFF;
            o->l196[i] = 0;
        }
        o->l172 = 0;
        o->b217 = 0;
        o->l168 = 1;
        func_00173B30(&o->x668[0]);
        func_00173B30(&o->x668[1]);
        func_00173B30(&o->x668[2]);
        o->p1524 = 0;
    }
}

/* how many partners' slots a side has free */
short func_001644C0(unsigned int id)
{
    int i;
    short n;
    unsigned char side;

    side = (id & 12) >> 2;
    n = 0;
    for (i = 0; i < (D_0092F35B == 1 ? 8 : 16); i++) {
        if (!teams[side].t176[i]) {
            n++;
        }
    }
    return n;
}

/* the first free partner's slot of a side, -1 if none */
short func_00164550(unsigned int id)
{
    int i;
    unsigned char side;

    side = (id & 12) >> 2;
    for (i = 0; i < (D_0092F35B == 1 ? 8 : 16); i++) {
        if (!teams[side].t176[i]) {
            return i;
        }
    }
    return -1;
}

/* hands a partner over to the other side, or drops it when that side has no room */
void func_001645E0(unsigned int id, unsigned short k, unsigned int id2)
{
    unsigned short s;
    FTR *o;

    s = func_00164550(id2);
    if (s != -1) {
        teams[(id2 & 12) >> 2].t176[s] = teams[(id & 12) >> 2].t176[k];
        teams[(id & 12) >> 2].t176[k] = 0;
        teams[(id2 & 12) >> 2].t208[s] = teams[(id & 12) >> 2].t208[k];
        teams[(id & 12) >> 2].t208[k] = 0;
        o = teams[(id2 & 12) >> 2].t208[s]->work;
        o->b1508 = s;
        o->l220 &= -64;
        o->l220 |= id2 & 63;
    } else {
        o = teams[(id & 12) >> 2].t208[k]->work;
        o->b1508 = 255;
        teams[(id & 12) >> 2].t176[k] = 0;
        teams[(id & 12) >> 2].t208[k] = 0;
    }
}

/* puts a partner beside the fighter it follows */
void func_00164740(FTR *o, FTR *p)
{
    unsigned short dx;
    unsigned short dy;

    if (o && p) {
        if (p->b140 & 2) {
            dx = o->w1516;
        } else {
            dx = -o->w1516;
        }
        if (p->b140 & 1) {
            dy = o->w1518;
        } else {
            dy = -o->w1518;
        }
        o->x = p->x + dx;
        o->y = p->y + dy;
        o->l72 = 0;
        o->l76 = 0;
    }
}

int D_00361F20[4] = {31, 32, 33, 34};  /* the bullets' controllers' priorities, by side */
int D_00361F30[4] = {41, 42, 43, 44};  /* the bullets' */
TASK *func_00155B50(int func, const char *name, int prio, int size, TASK *parent);
void func_00155CA0(TASK *t);                  /* end a task */

/* starts a bullet: its controller and its task, a fighter copied from the one that fires it */
TASK *func_001647C0(TASK *a1, int a2, int a3, int a4, short dx, short dy, FTR *p)
{
    TASK *tc;
    TASK *tb;
    FTR *w;
    FTR *o;
    int slot;
    unsigned char side;
    short n;
    int id[2];

    if (p) {
        side = (p->l220 & 12) >> 2;
        n = func_001644C0(p->l220);
        if (!n) {
            return 0;
        }
    } else {
        side = 0;
    }
    tc = func_00155B50(a3, "BUL_CTL", D_00361F20[side], 1548, a1);
    tb = func_00155B50(a4, "BULLET", D_00361F30[side], 0, a1);
    if (!tc || !tb) {
        if (tc) {
            func_00155CA0(tc);
        }
        if (tb) {
            func_00155CA0(tb);
        }
        return 0;
    }
    if (p) {
        slot = func_00164550(p->l220);
        teams[side].t176[slot] = tc;
        teams[side].t208[slot] = tb;
    } else {
        slot = -1;
    }
    tb->work = tc->work;
    o = tb->work;
    o->p1500 = (void *)tb;
    o->b1508 = slot;
    o->w1504 = 0;
    func_001641B0(tb, p, a2);
    if (p) {
        o->w1516 = dx;
        o->w1518 = dy;
        func_00164740(o, p);
        if (a1) {
            w = a1->work;
            id[0] = p->l220 & 63;
            id[1] = w->l220 & 63;
            if (id[0] != id[1]) {
                o->w1506 = id[0];
                o->w1506 |= 0x8000;
            }
        }
    }
    return tb;
}

/* a bullet's controller ends: its slot is freed */
void func_001649D0(TASK *t)
{
    FTR *o;

    o = t->work;
    teams[(o->l220 & 12) >> 2].t176[o->b1508] = 0;
    func_00155CA0(t);
}

/* a bullet ends */
void func_00164A20(TASK *t)
{
    FTR *o;

    o = t->work;
    if (!o) {
        return;
    }
    o->w1504 |= 0x8000;
    if (o->b1508 > -1) {
        teams[(o->l220 & 12) >> 2].t208[o->b1508] = 0;
    }
    t->work = 0;
    func_00155CA0(t);
}

/* starts an effect: a fighter copied from the one it belongs to */
TASK *func_00164AA0(TASK *a1, int a2, int a3, short dx, short dy, FTR *p)
{
    TASK *t;
    FTR *o;
    unsigned char side;

    if (p) {
        side = (p->l220 & 12) >> 2;
    } else {
        side = 0;
    }
    t = func_00155B50(a3, "EFFECT", side + 45, 1548, a1);
    if (!t) {
        return 0;
    }
    o = t->work;
    o->p1500 = (void *)t;
    func_001641B0(t, p, a2);
    if (p) {
        o->w1516 = dx;
        o->w1518 = dy;
        func_00164740(o, p);
    }
    return t;
}

void func_00164B80(TASK *t)
{
    FTR *o;

    o = t->work;
    func_00155CA0(t);
}
