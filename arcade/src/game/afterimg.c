/* afterimg.c - the fighters' afterimages: a task per member keeps the last 37 places of the
 * fighter ("AFT CTRL") and makes copies of it that follow behind ("AFTER")
 * @base 8C0B6CEC
 */
#include "kofxi.h"
#include <mathf.h>

typedef struct TASK {
    long unk[2];
    void (*func)(struct TASK *t);   /* 8 */
    long unk12;
    void *work;                     /* 16 */
} TASK;

/* a hit, as a fighter keeps it (16 bytes) */
typedef struct {
    unsigned char b0;           /* 0 */
    unsigned char lvl;          /* 1: the attack's level */
    char unk2;
    unsigned char b3;           /* 3 */
    unsigned long id;           /* 4: the attacker's id */
    struct ftr *att;            /* 8: the attacker */
    unsigned char kind;         /* 12: the kind of hit */
    char unk13[3];
} HIT;

/* a fighter, as far as this file reads it */
/* a box of a fighter (10 bytes, from its byte 788 on) */
typedef struct {
    short x;                    /* 0 */
    short y;                    /* 2 */
    unsigned char lvl;          /* 4 */
    unsigned char b5;           /* 5 */
    unsigned char b6;           /* 6 */
    unsigned char w;            /* 7 */
    unsigned char h;            /* 8 */
    char unk9;
} BOX;

/* the motion a fighter plays (from its byte 616 on) */
typedef struct {
    char unk0[8];
    unsigned long l8;           /* 8: 624 */
    unsigned short w12;         /* 12: 628 */
    char unk14[8];
    unsigned char x22[10];      /* 22: 638 */
} MOT;

typedef struct ftr {
    short x;                    /* 0 */
    short y;                    /* 2 */
    float f4;                   /* 4 */
    char b8;                    /* 8 */
    char unk9;
    short w10;                  /* 10 */
    short w12;                  /* 12 */
    short w14;                  /* 14 */
    char unk16[2];
    short w18;                  /* 18 */
    short w20;                  /* 20 */
    char unk22[2];
    long l24;                   /* 24 */
    long l28;                   /* 28 */
    long l32;                   /* 32 */
    char unk36[4];
    long l40;                   /* 40: where it holds who it carries */
    long l44;                   /* 44 */
    unsigned char b48;          /* 48 */
    unsigned char b49;          /* 49 */
    char unk50[10];
    short w60;                  /* 60 */
    short w62;                  /* 62 */
    long l64;                   /* 64 */
    long l68;                   /* 68 */
    long l72;                   /* 72 */
    long l76;                   /* 76 */
    union {
        long l;
        short w;
    } push;                     /* 80: how far it pushes */
    char unk84[56];
    unsigned char b140;         /* 140 */
    char unk141[3];
    float f144;                 /* 144 */
    float f148;                 /* 148 */
    char unk152[4];
    long l156;                  /* 156 */
    long l160;                  /* 160 */
    long l164;                  /* 164 */
    long l168;                  /* 168 */
    long l172;                  /* 172 */
    char unk176[4];
    long l180[4];               /* 180 */
    long l196[4];               /* 196 */
    short w212;                 /* 212 */
    short w214;                 /* 214 */
    char b216;                  /* 216 */
    char b217;                  /* 217 */
    char unk218[2];
    unsigned long l220;         /* 220: its id */
    char unk224[4];
    unsigned long l228;         /* 228 */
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
    char unk517[97];
    short w614;                 /* 614 */
    MOT m;                      /* 616: the motion being played */
    char unk648[2];
    unsigned char b650;         /* 650 */
    char unk651;
    char x652[6];               /* 652 */
    unsigned short w658;        /* 658 */
    char unk660[4];
    char b664;                  /* 664 */
    char unk665[3];
    struct {
        char unk0[18];
        char b18;               /* 18 */
        char unk19[5];
        char x24[4];            /* 24 */
        char b28;               /* 28: how much it shows */
        char unk29[11];
    } x668[3];                  /* 668 */
    char x788[64];              /* 788: its boxes */
    char unk852[8];
    unsigned char b860;         /* 860 */
    unsigned char b861;         /* 861 */
    char unk862;
    unsigned char b863;         /* 863 */
    long l864;                  /* 864 */
    struct ftr *p868;           /* 868: who it throws */
    unsigned char b872;         /* 872: the throw's row */
    char unk873[3];
    unsigned char b876;         /* 876: 2 while it is thrown */
    unsigned char b877;         /* 877 */
    unsigned char b878;         /* 878 */
    unsigned char b879;         /* 879 */
    long l880;                  /* 880 */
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
    unsigned char b926;         /* 926 */
    unsigned char b927;         /* 927 */
    unsigned char b928;         /* 928 */
    unsigned char b929;         /* 929 */
    unsigned char b930;         /* 930 */
    char unk931;
    unsigned short w932;        /* 932 */
    char unk934[230];
    unsigned long fl[3];        /* 1164 */
    unsigned long fl2[3];       /* 1176 */
    char unk1188[22];
    short w1210;                /* 1210 */
    short w1212;                /* 1212 */
    char unk1214[6];
    short w1220;                /* 1220 */
    char unk1222[36];
    unsigned char b1258;        /* 1258 */
    unsigned char b1259;        /* 1259 */
    char unk1260[4];
    unsigned char b1264;        /* 1264: 128 out of the round */
    char b1265;                 /* 1265 */
    char b1266;                 /* 1266 */
    char b1267;                 /* 1267 */
    char b1268;                 /* 1268 */
    char b1269;                 /* 1269 */                 /* 1269 */
    char unk1270[22];
    short w1292;                /* 1292 */
    char unk1294[2];
    unsigned short *pc;         /* 1296: the script's next word */
    char b1300;                 /* 1300 */
    char unk1301[3];
    struct ftr *p1304;          /* 1304: who hit it */
    struct ftr *p1308;          /* 1308 */
    HIT h;                      /* 1312: the hit it takes */
    unsigned long l1328;        /* 1328 */
    unsigned short w1332;       /* 1332 */
    char unk1334[2];
    unsigned long l1336;        /* 1336 */
    short w1340;                /* 1340 */
    char unk1342[2];
    unsigned char b1344;        /* 1344 */
    char unk1345[3];
    long (*t1348[6])(struct ftr *p); /* 1348: the tests that end the step */
    unsigned char b1372;        /* 1372 */
    char unk1373[3];
    long (*t1376[6])(struct ftr *p); /* 1376: the same, for the one it holds */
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
    unsigned long l1444;        /* 1444 */
    char unk1448[52];
    TASK *p1500;                /* 1500: its own task */
    unsigned short w1504;       /* 1504 */
    unsigned short w1506;       /* 1506 */
    unsigned char b1508;        /* 1508 */
    char unk1509[7];
    short w1516;                /* 1516 */
    short w1518;                /* 1518 */
    char b1520;                 /* 1520 */
    char b1521;                 /* 1521 */
    char unk1522[2];
    struct ftr *p1524;          /* 1524 */
    char x1528[4];              /* 1528 */
    char unk1532[12];
    short w1544;                /* 1544 */
    char unk1546[2];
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
    unsigned char members;      /* 5 */
    unsigned char b6;           /* 6 */
    unsigned char b7;           /* 7 */
    char unk8[4];
    unsigned long flags;        /* 12 */
    char unk16[2];
    unsigned short w18;         /* 18 */
    char unk20[20];
    unsigned char order[3];     /* 40 */
    char unk43[41];
    TASK *t84;                  /* 84 */
    TASK *t88;                  /* 88 */
    TASK *t92[3];               /* 92 */
    TASK *tasks[3];             /* 104 */
    char unk116[36];
    TASK *t152[6];              /* 152 */
    TASK *t176[8];              /* 176: the partners' tasks */
    TASK *t208[8];              /* 208 */
    TASK *t240[3];              /* 240: the members' afterimage tasks */
    MEMBER team[3];             /* 252 */
    char unk348[156];
} PLAYER;
extern PLAYER g_8C27CBA4[4];

/* one place in the afterimage's history (12 bytes) */
typedef struct {
    unsigned long l0;           /* 0: the motion's flags */
    short x;                    /* 4 */
    short y;                    /* 6 */
    unsigned short w8;          /* 8 */
    unsigned char b10;          /* 10 */
    char unk11;
} AFTPOS;

/* the afterimage task's work (468 bytes) */
typedef struct {
    unsigned long id;           /* 0: the fighter's id */
    unsigned short kind;        /* 4 */
    unsigned short w6;          /* 6 */
    unsigned short timer;       /* 8 */
    unsigned short period;      /* 10 */
    unsigned short w12;         /* 12 */
    unsigned short w14;         /* 14 */
    unsigned char fl;           /* 16: 1 off, 2 with its boxes */
    char unk17;
    short head;                 /* 18 */
    unsigned short n;           /* 20: the copies made */
    char unk22[2];
    AFTPOS pos[37];             /* 24 */
} AFT;

/* the file's variables, in the order they have in RAM (8C35AB34-8C35AB44) */
unsigned char g_8C35AB34;
unsigned long g_8C35AB38[1];
long g_8C35AB3C[1];
unsigned long g_8C35AB40[1];

/* a member's afterimage, if it has one */
AFT *f_8C0B6CEC(unsigned long id)
{
    long s;
    long m;
    TASK *t;

    s = (id & 12) >> 2;
    m = (id & 48) >> 4;
    t = g_8C27CBA4[s].t240[m];
    if (t) {
        return t->work;
    }
    return 0;
}

TASK *f_8C079918(long func, const char *name, long prio, long size, TASK *parent);
void f_8C0B6E54(TASK *t);

/* starts the afterimage task of a member */
TASK *f_8C0B6D3C(TASK *parent, unsigned long id)
{
    TASK *t;
    AFT *w;

    t = f_8C079918((long)f_8C0B6E54, "AFT CTRL", 53, 468, parent);
    w = t->work;
    w->id = id;
    w->kind = 0;
    w->w6 = 0;
    w->timer = 0;
    w->period = 0;
    w->w12 = 0;
    w->w14 = 1;
    w->fl = 0;
    return t;
}

/* turns a member's afterimage on */
long f_8C0B6DB0(unsigned long id, long w14, long kind, long w6, long period, long boxes)
{
    AFT *w;

    if ((w = f_8C0B6CEC(id)) != 0) {
        w->kind = kind;
        w->w6 = w6;
        w->timer = 1;
        w->w12 = 0;
        w->period = period;
        w->w14 = w14;
        w->fl = 0;
        w->head = 0;
        w->n = 0;
        if (boxes) {
            w->fl |= 2;
        }
    }
    return 0;
}

/* turns it off */
long f_8C0B6E26(unsigned long id)
{
    AFT *w;

    if ((w = f_8C0B6CEC(id)) != 0) {
        w->fl |= 1;
    }
    return 0;
}

extern short g_8C21797C;
extern short g_8C21797E;
FTR *f_8C0A3806(unsigned long id);
void f_8C07961E(long id, short ch, FTR *o);
void f_8C0823C0(MOT *m);
float f_8C08D170(unsigned long id, unsigned char row);
long f_8C093E18(unsigned long kind, long n, void *x, void *src);
void f_8C0939DE();
void f_8C0CF610(void *a, long b, long c);
void f_8C0B18F4(FTR *p);
void f_8C08DAAE(void *d, void *s);
void f_8C084E28(long a, long b, long c, long d, void *e);
void f_8C0B769E(TASK *t);
void f_8C0B7790(TASK *t);
void f_8C0B7888(TASK *t);
void f_8C0B7978(TASK *t);
void f_8C0B7CD4(TASK *t);

/* the afterimage task: keeps the fighter's places and, every so many frames, makes a copy */
void f_8C0B6E54(TASK *task)
{
    TASK *t = 0;
    AFT *w;
    FTR *p;
    FTR *c;
    long i;
    MOT *m;
    short k;

    w = task->work;
    p = f_8C0A3806(w->id);
    if (p) {
        if (p->fl2[0] & 0x20000000) {
            w->fl &= 254;
        }
        for (i = 0; i < 37; i++) {
            w->pos[i].x += g_8C21797C;
            w->pos[i].y += g_8C21797E;
        }
        if (!(p->m.l8 & 12288)) {
            k = w->head;
            w->pos[k].x = p->x;
            w->pos[k].y = p->y;
            w->pos[k].w8 = p->m.w12;
            w->pos[k].b10 = p->b140;
            w->pos[k].l0 = p->m.l8;
            if (++k >= 37) {
                k = 0;
            }
            w->head = k;
            w->w12++;
        }
        if ((p->fl2[0] & 512) || (p->fl2[0] & 0x20000000)) {
            if (!(p->m.l8 & 12288)) {
                if (!w->timer) {
                    switch (w->kind) {
                    case 0:
                        t = f_8C079918((long)f_8C0B769E, "AFTER", 54, 1548, task);
                        break;
                    case 1:
                        t = f_8C079918((long)f_8C0B7790, "AFTER", 54, 1548, task);
                        break;
                    case 2:
                        t = f_8C079918((long)f_8C0B7888, "AFTER", 54, 1548, task);
                        break;
                    case 3:
                        t = f_8C079918((long)f_8C0B7978, "AFTER", 54, 1548, task);
                        break;
                    case 4:
                        if (w->n < 2) {
                            t = f_8C079918((long)f_8C0B7CD4, "AFTER", 54, 1548, task);
                        }
                        break;
                    }
                    if (t) {
                        w->n++;
                        c = t->work;
                        c->p1500 = t;
                        f_8C07961E(0x100000 | (p->l220 & 63), p->w234, c);
                        m = &c->m;
                        f_8C0823C0(m);
                        for (i = 0; i < 10; i++) {
                            m->x22[i] = p->m.x22[i];
                        }
                        c->f144 = p->f144;
                        c->f148 = p->f148;
                        c->b140 = p->b140;
                        c->l228 = p->l228 & 63;
                        c->l228 |= 0x100000;
                        c->x = p->x;
                        c->y = p->y;
                        c->l72 = 0;
                        c->l76 = 0;
                        switch (w->kind) {
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                            c->b8 = 7;
                            break;
                        case 4:
                            c->b8 = 1;
                            break;
                        }
                        c->f4 = f_8C08D170(c->l220, c->b8);
                        c->l64 = p->l64;
                        c->l68 = p->l68;
                        f_8C093E18(c->l220, c->w234, &c->l156, &p->l156);
                        f_8C0939DE(&c->l156, -1, 0);
                        c->b664 = p->b664;
                        if (w->kind == 1) {
                            c->b664 += 4;
                        }
                        switch (w->w14) {
                        case 0:
                            f_8C0CF610(&c->x652[0], 1, 0);
                            break;
                        case 1:
                            f_8C0CF610(&c->x652[0], 1, 1);
                            break;
                        case 2:
                            f_8C0CF610(&c->x652[0], 1, 30);
                            break;
                        }
                        f_8C0B18F4(c);
                        if (w->fl & 2) {
                            for (i = 0; i < 4; i++) {
                                ((BOX *)&c->x788[0])[i].lvl = ((BOX *)&p->x788[0])[i].lvl;
                                ((BOX *)&c->x788[0])[i].b5 = ((BOX *)&p->x788[0])[i].b5;
                                ((BOX *)&c->x788[0])[i].b6 = ((BOX *)&p->x788[0])[i].b6;
                                ((BOX *)&c->x788[0])[i].b5 = ((BOX *)&p->x788[0])[i].b5;
                                ((BOX *)&c->x788[0])[i].x = ((BOX *)&p->x788[0])[i].x;
                                ((BOX *)&c->x788[0])[i].y = ((BOX *)&p->x788[0])[i].y;
                                ((BOX *)&c->x788[0])[i].w = ((BOX *)&p->x788[0])[i].w;
                                ((BOX *)&c->x788[0])[i].h = ((BOX *)&p->x788[0])[i].h;
                            }
                            c->b926 = m->x22[7] & 63;
                            c->b926 |= m->x22[5] & 192;
                            c->b929 = (m->x22[5] >> 6) & 3;
                            c->b929 |= (m->x22[8] >> 4) & 12;
                            c->b928 = m->x22[2];
                            c->b930 = m->x22[5] & 15;
                            c->w932 |= 8;
                            c->b927 |= 63;
                        }
                        c->w614 = w->w6;
                        for (i = 0; i < 3; i++) {
                            f_8C08DAAE(&c->x668[i], &p->x668[i]);
                            switch (w->kind) {
                            case 0:
                                f_8C084E28(1, 0, 0, 0, &c->x668[i].x24[0]);
                                break;
                            case 1:
                                f_8C084E28(2, 0, 0, 0, &c->x668[i].x24[0]);
                                break;
                            case 2:
                                f_8C084E28(3, 0, 0, 0, &c->x668[i].x24[0]);
                                break;
                            case 3:
                                f_8C084E28(9, 0xFFFF, 4096, 0, &c->x668[i].x24[0]);
                                break;
                            case 4:
                                f_8C084E28(3, 0, 0, 0, &c->x668[i].x24[0]);
                                break;
                            }
                        }
                        c->w1544 = 0;
                    }
                }
                w->timer++;
                if (w->timer >= w->period) {
                    w->timer = 0;
                }
            }
        }
    }
}

AFT *f_8C079830(TASK *t);               /* the parent task's work */
void f_8C079A54(TASK *t);               /* end a task */
void f_8C087CAA(FTR *c);
void f_8C08D898(FTR *c);
void f_8C0B1804(FTR *c);

/* a copy that stays where it was made and fades */
void f_8C0B769E(TASK *t)
{
    long i;
    FTR *c;
    FTR *p;
    AFT *w;

    w = f_8C079830(t);
    if (w->fl & 1) {
        f_8C079A54(t);
        return;
    }
    c = t->work;
    if (!c->w614) {
        f_8C079A54(t);
        return;
    }
    p = f_8C0A3806(c->l220);
    if (!(p->m.l8 & 12288)) {
        c->w614--;
        c->f4 = c->f4 + -0.0010000001f;
    }
    c->x668[0].b18 = 0;
    c->x668[1].b18 = 0;
    c->x668[2].b18 = 0;
    f_8C087CAA(c);
    f_8C08D898(c);
    if (w->fl & 2) {
        f_8C0B1804(c);
    }
}

/* the same, drawn every other frame */
void f_8C0B7790(TASK *t)
{
    FTR *c;
    FTR *p;
    AFT *w;

    w = f_8C079830(t);
    if (w->fl & 1) {
        f_8C079A54(t);
        return;
    }
    c = t->work;
    if (!c->w614) {
        f_8C079A54(t);
        return;
    }
    p = f_8C0A3806(c->l220);
    if (!(p->m.l8 & 12288)) {
        c->w614--;
        c->f4 = c->f4 + -0.0010000001f;
    }
    c->x668[0].b18 = 0;
    c->x668[1].b18 = 0;
    c->x668[2].b18 = 0;
    f_8C087CAA(c);
    if (w->w12 & 1) {
        f_8C08D898(c);
        if (w->fl & 2) {
            f_8C0B1804(c);
        }
    }
}

/* a copy that stays, without a body test */
void f_8C0B7888(TASK *t)
{
    long i;
    FTR *c;
    FTR *p;
    AFT *w;

    w = f_8C079830(t);
    if (w->fl & 1) {
        f_8C079A54(t);
        return;
    }
    c = t->work;
    c->x668[0].b18 = 0;
    c->x668[1].b18 = 0;
    c->x668[2].b18 = 0;
    if (!c->w614) {
        f_8C079A54(t);
        return;
    }
    p = f_8C0A3806(c->l220);
    if (!(p->m.l8 & 12288)) {
        c->w614--;
        c->f4 = c->f4 + -0.0010000001f;
    }
    f_8C087CAA(c);
    f_8C08D898(c);
    if (w->fl & 2) {
        f_8C0B1804(c);
    }
}

/* a copy that fades out a step each frame */
void f_8C0B7978(TASK *t)
{
    long i;
    FTR *c;
    FTR *p;
    AFT *w;

    w = f_8C079830(t);
    if (w->fl & 1) {
        f_8C079A54(t);
        return;
    }
    c = t->work;
    if (!c->w614) {
        f_8C079A54(t);
        return;
    }
    c->x668[0].b18 = 0;
    c->x668[1].b18 = 0;
    c->x668[2].b18 = 0;
    p = f_8C0A3806(c->l220);
    if (!(p->m.l8 & 12288)) {
        c->w614--;
        c->f4 = c->f4 + -0.0010000001f;
        for (i = 0; i < 3; i++) {
            c->x668[i].b28 -= 15;
        }
    }
    f_8C087CAA(c);
    f_8C08D898(c);
    if (w->fl & 2) {
        f_8C0B1804(c);
    }
}

/* how dark a fighter's shadow is at height y */
unsigned char f_8C0B7A9C(short y)
{
    long d;
    short a;

    d = 672 - y;
    if ((a = g_8C35AB34 - (672 - y) * 0.30000002f) < 0) {
        a = 0;
    }
    return a;
}

/* a fighter's shadow: a flattened copy on the floor */
void f_8C0B7AF0(TASK *t)
{
    long i;
    long unused;
    short a;
    FTR *c;
    FTR *p;

    c = t->work;
    p = f_8C0A3806(c->l220);
    if (p) {
        if (((c->l220 & 12) >> 2) == ((p->l220 & 12) >> 2) && !(p->fl[0] & 0x8000)) {
            if (!(p->b1264 & 128)) {
                f_8C07961E(c->l220, p->w234, c);
                c->f144 = p->f144;
                c->f148 = p->f148 * 0.125f;
                c->b140 = p->b140;
                c->b140 |= 61;
                c->x = p->x;
                c->y = 672;
                c->l72 = 0;
                c->l76 = 0;
                f_8C0823C0(&c->m);
                f_8C093E18(c->l220, c->w234, &c->l156, &p->l156);
                f_8C0939DE(&c->l156, 0);
                c->b664 = p->b664;
                a = f_8C0B7A9C(p->y);
                for (i = 0; i < 3; i++) {
                    f_8C08DAAE(&c->x668[i], &p->x668[i]);
                    c->x668[i].b28 = a;
                }
                if (g_8C35AB38[1] & 0x1000000) {
                    f_8C08D898(c);
                }
            }
        }
    }
}

void f_8C0825E4(short mot, MOT *m);
void f_8C082616(FTR *c, TASK *t);
void f_8C0B1AB4(FTR *c);

/* a copy that plays the fighter's last places again, one a frame */
void f_8C0B7CD4(TASK *t)
{
    long i;
    FTR *c;
    FTR *p;
    AFT *w;
    short k;

    w = f_8C079830(t);
    if (w->fl & 1) {
        w->n--;
        f_8C079A54(t);
        return;
    }
    c = t->work;
    p = f_8C0A3806(c->l220);
    c->m.l8 &= -12289;
    if (!(p->m.l8 & 12288)) {
        k = c->w1544;
        c->x = w->pos[k].x;
        c->y = w->pos[k].y;
        c->b140 = w->pos[k].b10;
        c->m.l8 = w->pos[k].l0;
        if (c->m.w12 != w->pos[k].w8) {
            f_8C0825E4(w->pos[k].w8, &c->m);
        }
        if (++k >= 37) {
            k = 0;
        }
        c->w1544 = k;
    } else {
        c->m.l8 |= 12288;
    }
    f_8C082616(c, t);
    for (i = 0; i < 3; i++) {
        f_8C084E28(3, 0, 0, 0, &c->x668[i].x24[0]);
    }
    f_8C087CAA(c);
    f_8C08D898(c);
    f_8C0B1AB4(c);
    if (w->fl & 2) {
        f_8C0B1804(c);
    }
}

unsigned char f_8C0E5FA0(unsigned char a);
unsigned char f_8C0B6388(long ch, unsigned char a, short b);

/* is b near enough for a's throw? */
long f_8C0B7EC8(FTR *a, FTR *b)
{
    unsigned char st;
    unsigned char kind;
    unsigned short d;

    if (!(a->fl2[1] & 2048)) {
        if (!(a->fl2[1] & 1024) || (b->fl[2] & 512)) {
            if (a->fl[1] & 1) {
                if (!(b->fl[0] & 24576)) {
                    d = fabsf(a->x - b->x);
                    kind = f_8C0E5FA0(a->b516);
                    st = f_8C0B6388(a->w234, a->b247, a->w236) & 240;
                    switch (kind) {
                    case 0:
                        switch (st) {
                        case 112:
                        case 96:
                        case 80:
                        case 64:
                        case 48:
                            if (d < 480) {
                                return 1;
                            }
                            break;
                        case 32:
                            if (d < 394) {
                                return 1;
                            }
                            break;
                        case 16:
                        case 0:
                            return 1;
                            break;
                        }
                        break;
                    case 1:
                        if (d <= 87) {
                            return 1;
                        }
                        break;
                    case 2:
                        if (d <= 190) {
                            return 1;
                        }
                        break;
                    case 3:
                        if (d <= 287) {
                            return 1;
                        }
                        break;
                    case 4:
                        if (d <= 483) {
                            return 1;
                        }
                        break;
                    case 5:
                        return 1;
                    case 6:
                        break;
                    }
                }
            }
        }
    }
    return 0;
}

/* is b near enough for the throw of one of side s's fighters (the members in play)? */
long f_8C0B8096(FTR *b, long s)
{
    long i;
    TASK *t;
    FTR *a;

    for (i = 0; i < 3; i++) {
        t = g_8C27CBA4[s].tasks[i];
        if (t) {
            a = t->work;
            if (f_8C0B7EC8(a, b)) {
                return 1;
            }
        }
    }
    return 0;
}

/* is b near enough for the throw of one of side s's fighters (the members' helpers)? */
long f_8C0B8104(FTR *b, long s)
{
    long i;
    TASK *t;
    FTR *a;

    for (i = 0; i < 6; i++) {
        t = g_8C27CBA4[s].t152[i];
        if (t) {
            a = t->work;
            if (f_8C0B7EC8(a, b)) {
                return 1;
            }
        }
    }
    return 0;
}

/* is b near enough for the throw of one of side s's fighters (the partners)? */
long f_8C0B8174(FTR *b, long s)
{
    long i;
    TASK *t;
    FTR *a;

    for (i = 0; i < 8; i++) {
        t = g_8C27CBA4[s].t208[i];
        if (t) {
            a = t->work;
            if (f_8C0B7EC8(a, b)) {
                return 1;
            }
        }
    }
    return 0;
}

/* is b near enough for any throw of side s? */
long f_8C0B81E4(FTR *b, long s)
{
    long unused[5];

    if (f_8C0B8096(b, s)) {
        return 1;
    }
    if (f_8C0B8104(b, s)) {
        return 1;
    }
    if (f_8C0B8174(b, s)) {
        return 1;
    }
    return 0;
}

/* the highest priority among side s's fighters that may throw b (for all moves) */
char f_8C0B8240(FTR *b, long s)
{
    TASK *t;
    FTR *a;
    FTR *a2;
    long i;
    char r;

    r = -1;
    for (i = 0; i < 3; i++) {
        t = g_8C27CBA4[s].tasks[i];
        if (t) {
            a = t->work;
            if (!(a->fl2[1] & 2048)) {
                if (!(a->fl2[1] & 1024) || (b->fl[2] & 512)) {
                    if ((a->fl[1] & 1)) {
                        if (r < a->b1258) {
                            r = a->b1258;
                            b->b1269 = r;
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 8; i++) {
        t = g_8C27CBA4[s].t208[i];
        if (t) {
            a2 = t->work;
            if (!(a2->fl2[1] & 2048)) {
                if (!(a2->fl2[1] & 1024) || (b->fl[2] & 512)) {
                    if ((a2->fl[1] & 1)) {
                        if (r < a2->b1258) {
                            r = a2->b1258;
                            b->b1269 = r;
                        }
                    }
                }
            }
        }
    }
    if (r == -1) {
        r = b->b1269;
    }
    return r;
}

/* the highest priority among side s's fighters that may throw b (for the moves that ...) */
char f_8C0B83A8(FTR *b, long s)
{
    TASK *t;
    FTR *a;
    FTR *a2;
    long i;
    char r;

    r = -1;
    for (i = 0; i < 3; i++) {
        t = g_8C27CBA4[s].tasks[i];
        if (t) {
            a = t->work;
            if (!(a->fl2[1] & 2048)) {
                if (!(a->fl2[1] & 1024) || (b->fl[2] & 512)) {
                    if ((a->fl[2] & 0x40000)) {
                        if (r < a->b1258) {
                            r = a->b1258;
                            b->b1269 = r;
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 8; i++) {
        t = g_8C27CBA4[s].t208[i];
        if (t) {
            a2 = t->work;
            if (!(a2->fl2[1] & 2048)) {
                if (!(a2->fl2[1] & 1024) || (b->fl[2] & 512)) {
                    if ((a2->fl[2] & 0x40000)) {
                        if (r < a2->b1258) {
                            r = a2->b1258;
                            b->b1269 = r;
                        }
                    }
                }
            }
        }
    }
    if (r == -1) {
        r = b->b1269;
    }
    return r;
}

/* which way a fighter's action faces: 0-3, 4 standing, 5 other */
long f_8C0B851E(FTR *a)
{
    switch (a->w236) {
    case 39:
    case 43:
    case 47:
    case 51:
        return 0;
    case 40:
    case 44:
    case 48:
    case 52:
        return 1;
    case 41:
    case 45:
    case 49:
    case 53:
        return 2;
    case 42:
    case 46:
    case 50:
    case 54:
        return 3;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 37:
    case 38:
        return 4;
    }
    return 5;
}

void *f_8C07A3E2(unsigned long id);
unsigned short f_8C07A47E(long p, long n);
void f_8C0ABF18(FTR *a, long v);
short f_8C083904(MOT *m);
unsigned short f_8C0A42C8(unsigned long id);
void f_8C06E3A8(FTR *a);

/* the frame's automatic actions: each fighter standing, crouching or jumping next to the
 * other side picks its guard or its throw escape from the tables */
void f_8C0B85CE(TASK *task)
{
    TASK *t;
    unsigned short act;
    long s;
    long o;
    long i;
    long unused;
    FTR *a;
    unsigned char mode;
    MOT *m;
    unsigned char pri;
    long face;
    void *pv;
    unsigned short st;
    static const short pad = 0;     /* two bytes of constants the ROM has before ta */
    unsigned short ta[4][8] = {
        {0, 8, 4, 0xFFFF, 0xFFFF, 10, 0xFFFF, 0xFFFF},
        {1, 9, 4, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF},
        {6, 8, 5, 0xFFFF, 0xFFFF, 10, 0xFFFF, 0xFFFF},
        {1, 9, 5, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}
    };
    unsigned short tb[2][16] = {
        {0, 8, 4, 0xFFFF, 2, 10, 4, 0xFFFF, 1, 9, 4, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF},
        {6, 8, 5, 0xFFFF, 2, 10, 5, 0xFFFF, 1, 9, 5, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}
    };
    unsigned short tc[8][8] = {
        {39, 40, 41, 42, 43, 44, 45, 46},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {39, 40, 41, 42, 43, 44, 45, 46},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {47, 48, 49, 50, 51, 52, 53, 54}
    };

    for (s = 0; s < 2; s++) {
        for (o = 0; o < 2; o++) {
            if (s != o) {
                for (i = 0; i < 3; i++) {
                    t = g_8C27CBA4[s].tasks[i];
                    if (t) {
                        a = t->work;
                        m = &a->m;
                        pv = f_8C07A3E2(a->l220);
                        if (a->fl2[1] & 0x08000100) {
                            act = 0;
                        } else {
                            act = (unsigned char)f_8C07A47E((long)pv, 1);
                        }
                        if (act == 6) {
                            mode = 2;
                        } else if (act == 4) {
                            mode = 1;
                        } else {
                            mode = 0;
                        }
                        pri = f_8C0B8240(a, o);
                        if ((face = f_8C0B851E(a)) == 4) {
                            if (f_8C0B81E4(a, o)) {
                            if (mode == 1) {
                                a->w240 = tc[pri][0];
                            } else if (mode == 2) {
                                a->w240 = tc[pri][4];
                            }
                            }
                        } else if (face == 2) {
                            a->w1332 = 0;
                            f_8C0ABF18(a, a->w1332);
                            a->b1268--;
                            if (a->b1268 < 0) {
                                a->fl[2] &= 0xFFFF7FFF;
                                a->b1268 = -1;
                            }
                            if (!(a->m.l8 & 0x49200)) {
                                if (!(a->fl[2] & 0x08000000)) {
                                    a->b1267--;
                                }
                                a->b1266--;
                                a->b1265--;
                                if (a->b1266 < 0) {
                                    a->fl[2] &= -16385;
                                    a->b1266 = -1;
                                }
                                if (a->b1265 < 0) {
                                    a->fl[2] &= -8193;
                                    a->b1265 = -1;
                                }
                            }
                            if (a->b1267 < 0) {
                            if (mode == 1) {
                                a->w240 = tc[pri][1];
                            } else if (mode == 2) {
                                a->w240 = tc[pri][5];
                            } else {
                                a->w240 = tc[pri][1];
                            }
                            } else {
                            if (mode == 1 && tc[pri][2] != a->w236) {
                                a->w240 = tc[pri][2];
                            } else if (mode == 2 && tc[pri][6] != a->w236) {
                                a->w240 = tc[pri][6];
                            }
                            }
                        } else if (face == 0) {
                            if (f_8C083904(m)) {
                                if (mode == 1) {
                                    if (!f_8C0B81E4(a, o)) {
                                        a->w240 = tc[pri][3];
                                    } else {
                                        a->w240 = tc[pri][1];
                                    }
                                } else if (mode == 2) {
                                    if (!f_8C0B81E4(a, o)) {
                                        a->w240 = tc[pri][7];
                                    } else {
                                        a->w240 = tc[pri][5];
                                    }
                                } else {
                                    a->w240 = 0;
                                }
                            } else {
                            if (mode == 1 && tc[pri][0] != a->w236) {
                                a->w240 = tc[pri][0];
                            } else if (mode == 2 && tc[pri][4] != a->w236) {
                                a->w240 = tc[pri][4];
                            } else if (mode == 0) {
                                a->w240 = 0;
                            }
                            }
                        } else if (face == 1) {
                            if (!f_8C0B81E4(a, o)) {
                            if (mode == 1 && tc[pri][3] != a->w236) {
                                a->w240 = tc[pri][3];
                            } else if (mode == 2 && tc[pri][7] != a->w236) {
                                a->w240 = tc[pri][7];
                            } else if (mode == 0) {
                                a->w240 = 0;
                            }
                            } else {
                            if (mode == 1 && tc[pri][1] != a->w236) {
                                a->w240 = tc[pri][1];
                            } else if (mode == 2 && tc[pri][5] != a->w236) {
                                a->w240 = tc[pri][5];
                            } else if (mode == 0) {
                                a->w240 = 0;
                            }
                            }
                        } else if (face == 3) {
                            if (f_8C083904(&a->m)) {
                                if (f_8C0B81E4(a, o)) {
                                if (mode == 1) {
                                    a->w240 = tc[pri][0];
                                } else if (mode == 2) {
                                    a->w240 = tc[pri][4];
                                } else {
                                    a->w240 = 0;
                                }
                                } else {
                                    if (mode == 1) {
                                        a->w240 = tb[0][act & 15];
                                    } else if (mode == 2) {
                                        a->w240 = tb[1][act & 15];
                                    } else {
                                        a->w240 = 0;
                                    }
                                }
                            } else if (f_8C0B81E4(a, o)) {
                                if (mode == 1 && tc[pri][3] != a->w236) {
                                    a->w240 = tc[pri][0];
                                } else if (mode == 2 && tc[pri][7] != a->w236) {
                                    a->w240 = tc[pri][4];
                                }
                            }
                        }
                        if ((unsigned short)a->w240 != 0xFFFF) {
                            st = f_8C0A42C8(a->l220);
                            if (!(st & 8224)) {
                                f_8C06E3A8(a);
                            }
                        }
                    }
                }
            }
        }
    }
}

unsigned char f_8C0A3644(unsigned long id);
void f_8C0849C8(void *p, long n);
void f_8C084038(long a, long b, long c, long d, FTR *p);

/* a fighter caught by a throw it may escape: sets the escape up, gives the action */
short f_8C0B8F4E(FTR *a)
{
    short r = -1;
    unsigned char pri;
    long face;
    short ta[8][8] = {
        {39, 40, 41, 42, 43, 44, 45, 46},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {39, 40, 41, 42, 43, 44, 45, 46},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {47, 48, 49, 50, 51, 52, 53, 54}
    };
    short tb[8][2] = {
        {-1792, 27136},
        {-3456, 27136},
        {-3456, 27136},
        {-3456, 27136},
        {-1792, 27136},
        {-3456, 27136},
        {-3456, 27136},
        {-3456, 27136}
    };
    unsigned short tc[8] = {
        0, 1, 2, 2, 0, 1, 2, 2
    };

    pri = f_8C0B83A8(a, f_8C0A3644(a->l220));
    face = f_8C0B851E(a);
    if ((a->fl[2] & 5632) == 5632) {
        if (face == 0 || face == 1 || face == 2 || face == 3) {
            a->b1265 = 0;
            a->b1266 = 0;
            a->b1267 = 0;
            a->b1268 = 7;
            a->fl[2] &= -4097;
            a->fl[2] &= -24577;
            a->fl[2] |= 0x8000;
            if (!face) {
                a->fl[2] |= 8192;
                a->b1265 = 2;
            }
            if (a->fl[0] & 8) {
                r = ta[pri][6];
            } else {
                r = ta[pri][2];
            }
            a->b1266 = 3;
            a->fl[2] |= 16384;
            if (!pri || pri == 4) {
                a->b1267 = 11;
            } else {
                a->b1267 = 19;
            }
            f_8C0849C8(&a->x1528[0], tc[pri]);
            f_8C084038(1, 6, tb[pri][0], tb[pri][1], a);
            f_8C084038(2, 1, 0, 0, a);
        }
    }
    return r;
}
