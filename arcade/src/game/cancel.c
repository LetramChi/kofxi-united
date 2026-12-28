/* cancel.c - which motions a fighter may go to from the one it is in: the motion table's
 * links from the current motion, the states a link asks for, and the state of a motion
 * @base 8C0B6388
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
typedef struct ftr {
    short x;                    /* 0 */
    short y;                    /* 2 */
    float z;                    /* 4 */
    char b8;                    /* 8 */
    char unk9;
    short last_x;               /* 10 */
    short last_y;               /* 12 */
    short motion_x;             /* 14 */
    char motion_y[2];
    short cam_x;                /* 18 */
    short w20;                  /* 20 */
    char unk22[2];
    long vx;                    /* 24 */
    long vy;                    /* 28 */
    long l32;                   /* 32 */
    char unk36[4];
    long l40;                   /* 40: where it holds who it carries */
    long l44;                   /* 44 */
    unsigned char b48;          /* 48 */
    unsigned char b49;          /* 49 */
    char unk50[10];
    short base_x;               /* 60 */
    short base_y;               /* 62 */
    long push_x;                /* 64 */
    long push_y;                /* 68 */
    long frac_x;                /* 72 */
    long frac_y;                /* 76 */
    union {
        long l;
        short w;
    } push;                     /* 80: how far it pushes */
    char unk84[56];
    unsigned char flips;        /* 140 */
    char unk141[3];
    float scale_x;              /* 144 */
    float scale_y;              /* 148 */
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
    unsigned long id;           /* 220: its id */
    char unk224[4];
    unsigned long l228;         /* 228 */
    char unk232[2];
    unsigned short chr;         /* 234: its character */
    unsigned short action;      /* 236 */
    char last_action[2];
    short new_action;           /* 240: its action */
    unsigned short queued_action; /* 242: the action asked for */
    char queued_action2[2];
    unsigned char asked_state;  /* 246: a state asked for, 255 none */
    unsigned char form;         /* 247 */
    char unk248[268];
    unsigned char doing;        /* 516 */
    char unk517[99];
    char mot[8];                /* 616 */
    unsigned long l624;         /* 624 */
    char unk628[10];
    unsigned char b638;         /* 638 */
    unsigned char b639;         /* 639 */
    unsigned char b640;         /* 640 */
    char unk641[2];
    unsigned char b643;         /* 643 */
    char unk644[3];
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
    char x788[64];              /* 788: its boxes (HBOX) */
    unsigned char b852;         /* 852 */
    char unk853[7];
    unsigned char b860;         /* 860 */
    unsigned char b861;         /* 861 */
    unsigned char b862;         /* 862 */
    unsigned char b863;         /* 863 */
    long l864;                  /* 864 */
    struct ftr *throws_who;     /* 868: who it throws */
    unsigned char throw_row;    /* 872: the throw's row */
    unsigned char b873;         /* 873 */
    char unk874[2];
    unsigned char is_thrown;    /* 876: 2 while it is thrown */
    unsigned char b877;         /* 877 */
    unsigned char b878;         /* 878 */
    unsigned char attack_row;   /* 879 */
    long l880;                  /* 880 */
    struct ftr *thrown_by;      /* 884: who throws it */
    unsigned char b888;         /* 888: its kind */
    unsigned char b889;         /* 889 */
    char unk890[2];
    short w892;                 /* 892 */
    short w894;                 /* 894 */
    unsigned char b896;         /* 896 */
    unsigned char b897;         /* 897 */
    short w898[4][3];           /* 898 */
    short w922;                 /* 922 */
    short w924;                 /* 924 */
    unsigned char b926;         /* 926 */
    unsigned char b927;         /* 927 */
    unsigned char b928;         /* 928 */
    unsigned char b929;         /* 929 */
    unsigned char b930;         /* 930 */
    char unk931;
    short w932;                 /* 932 */
    unsigned char b934;         /* 934 */
    char unk935[229];
    unsigned long fl[3];        /* 1164 */
    unsigned long fl2[3];       /* 1176 */
    char unk1188[22];
    short w1210;                /* 1210 */
    short w1212;                /* 1212 */
    char unk1214[6];
    short w1220;                /* 1220 */
    char unk1222[37];
    unsigned char b1259;        /* 1259 */
    char unk1260[4];
    unsigned char round_flags;  /* 1264: 128 out of the round */
    char unk1265[27];
    short w1292;                /* 1292 */
    char unk1294[2];
    unsigned short *pc;         /* 1296: the script's next word */
    char b1300;                 /* 1300 */
    char unk1301[3];
    struct ftr *hit_by;         /* 1304: who hit it */
    struct ftr *opponent;       /* 1308 */
    HIT h;                      /* 1312: the hit it takes */
    unsigned long throw_flags;  /* 1328 */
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
    struct {
        char unk0[28];
        TASK *t28;              /* 28 */
    } *own_task;                /* 1500 */
    unsigned short end_flags;   /* 1504 */
    unsigned short w1506;       /* 1506 */
    unsigned char slot;         /* 1508 */
    char unk1509[7];
    short offset_x;             /* 1516 */
    short offset_y;             /* 1518 */
    char b1520;                 /* 1520 */
    char helper_slot;           /* 1521 */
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
    unsigned char members;      /* 5 */
    unsigned char won;          /* 6 */
    unsigned char hits;         /* 7 */
    char unk8[4];
    unsigned long flags;        /* 12 */
    char unk16[2];
    unsigned short script_flags; /* 18 */
    char unk20[20];
    unsigned char order[3];     /* 40 */
    char unk43[41];
    TASK *floor_task;           /* 84 */
    TASK *side_task;            /* 88 */
    TASK *controls[3];          /* 92 */
    TASK *tasks[3];             /* 104 */
    char unk116[36];
    TASK *helpers[6];           /* 152 */
    TASK *bullet_controls[8];   /* 176: the partners' tasks */
    TASK *bullets[8];           /* 208 */
    char afterimages[12];
    MEMBER team[3];             /* 252 */
    char unk348[156];
} PLAYER;
extern PLAYER g_teams[4];
char *character_links(short ch);

/* the character's state for a motion: the high nibble of a byte in its motion table,
 * turned into the flags the box tests read */
unsigned char motion_state_flags(long ch, unsigned char a, short b)
{
    unsigned char v = 0;
    char *base;
    unsigned short *p;
    char *q;
    long off;
    long idx;
    unsigned char tab[16] = {
        0x00, 0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x10, 0x10, 0x00, 0x10, 0x10, 0x00, 0x00, 0x00, 0x00
    };

    idx = (unsigned short)b + 80;
    if ((base = character_links(ch)) != 0) {
        p = (unsigned short *)base;
        off = p[a];
        if (off == 0xFFFF) {
            off = p[0];
        }
        q = base;
        q += off;
        p = (unsigned short *)q;
        off = *p;
        q += off;
        v = q[idx];
    }
    return tab[(v & 240) >> 4];
}

unsigned short link_state_flag2(FTR *a, unsigned long m);
unsigned short link_state_flag(FTR *a, unsigned long m);

/* may the fighter go from its motion to motion b?  The motion table's links
 * from the current motion are walked, and each allowed one is tested */
long motion_can_link(FTR *a, unsigned short b, long c)
{
    unsigned short *q2;
    char *base;
    char *q;
    unsigned short *p;
    unsigned char *st;
    unsigned short *tb;
    long ia;
    long ib;
    long lim[3];
    long off2;
    long m1;
    long m2;
    long ok;
    long r;
    unsigned long off;
    unsigned long off_st;
    unsigned long off_tb;
    long n;
    long v;
    long i;

    ia = a->action + 80;
    ib = b + 80;
    base = character_links(a->chr);
    p = (unsigned short *)base;
    off = p[a->form];
    if (off == 0xFFFF) {
        off = *p;
    }
    q = base;
    q = q + off;
    p = (unsigned short *)q;
l1:                         /* a label: SHC forgets what its registers hold */
    off_st = *p;
    st = (unsigned char *)q;
    st += off_st;
    off_tb = p[1];
    tb = (unsigned short *)(q + off_tb);
    n = off_tb - off_st;
    if (n <= ia) {
        return 0;
    }
    v = st[ia];
    lim[0] = ((v >> 4) & 15) + 64;
    lim[1] = ((v >> 4) & 15) << 2;
    if (v & 1) {
    }
    if (v & 2) {
        lim[1] = lim[1] + 1;
    }
    if (v & 4) {
        lim[1] = lim[1] + 2;
    }
    if (v & 8) {
        lim[1] = lim[1] + 3;
    }
    lim[2] = ia;
    for (i = 0; i < 3; i++) {
        if (lim[i] >= n) {
            return 0x8000;
        }
        off2 = tb[lim[i]];
        q = (char *)p;
        q2 = (unsigned short *)(q + off2);
        while (1) {
            if (*q2 == 0xFFFF) {
                break;
            }
            m1 = *q2++;
            m2 = *q2++;
            ok = 0;
            if (m1 <= 80) {
                if ((st[m1] & 240) == (st[ib] & 240)) {
                    if (st[m1] & st[ib] & 15) {
                        if (ia != ib) {
                            ok = 1;
                        }
                    }
                }
            }
            if (m1 == ib) {
                ok = 1;
            }
            if (ok) {
                r = 0;
                if (c) {
                    r = link_state_flag2(a, m2);
                } else {
                    r = link_state_flag(a, m2);
                }
                if (r) {
                    return r;
                }
            }
        }
    }
    return 0;
}

unsigned long partners_doing(FTR *a);

/* the cancel a link asks for: is the fighter in a state that allows it? */
unsigned short link_state_flag(FTR *a, unsigned long m)
{
    if (m & 0x8000) {
        return 0x8000;
    }
    if (m & 16384) {
        if (a->fl[1] & 2) {
            return 16384;
        }
    }
    if (m & 8192) {
        if ((a->fl[2] & 0x80000) && (a->fl[2] & 0x20000) && (a->fl[1] & 2)) {
            return 8192;
        }
    }
    if (m & 4096) {
        if (!(a->fl[2] & 0x80000) && (a->fl[2] & 0x20000) && (a->fl[1] & 2)) {
            return 4096;
        }
    }
    if (m & 2048) {
        if (!(a->fl[2] & 0x80000) && (a->fl[2] & 2048) && (a->fl[1] & 2)) {
            return 2048;
        }
    }
    if (m & 1024) {
        if ((a->fl[2] & 0x08000000) && (a->fl[1] & 2) && (a->fl[2] & 0x20000)) {
            return 1024;
        }
    }
    if (m & 512) {
        if ((a->fl[2] & 0x20000) && !(a->fl2[1] & 0x80000) && (a->fl[2] & 0x08000000) && (a->fl[1] & 2)) {
            return 512;
        }
    }
    if (m & 128) {
        if (a->fl[2] & 16384) {
            return 128;
        }
    }
    if (m & 256) {
        if (a->fl[2] & 8192) {
            return 256;
        }
    }
    if (m & 64) {
        if (partners_doing(a) & 2) {
            return 64;
        }
    }
    if (m & 32) {
        if (partners_doing(a) & 1) {
            return 32;
        }
    }
    if (m & 16) {
        return 16;
    }
    if (m & 8) {
        if ((a->fl[2] & 0x08000000) && (a->fl[2] & 1024)) {
            return 8;
        }
    }
    if (m & 4) {
        if (a->fl[2] & 0x8000) {
            return 4;
        }
    }
    if (m & 2) {
        if (a->fl2[0] & 0x40000000) {
            return 2;
        }
    }
    return 0;
}

/* the same, for the other kind of link */
unsigned short link_state_flag2(FTR *a, unsigned long m)
{
    if (m & 0x8000) {
        return 0x8000;
    }
    if (m & 16384) {
        if (a->fl[1] & 2) {
            return 16384;
        }
    }
    if (m & 8192) {
        if ((a->fl[2] & 0x80000) && (a->fl[2] & 0x20000) && (a->fl[1] & 2)) {
            return 8192;
        }
    }
    if (m & 4096) {
        if (!(a->fl[2] & 0x80000) && (a->fl[2] & 0x20000) && (a->fl[1] & 2)) {
            return 4096;
        }
    }
    if (m & 2048) {
        if (!(a->fl[2] & 0x80000) && (a->fl[2] & 2048) && (a->fl[1] & 2)) {
            return 2048;
        }
    }
    if (m & 1024) {
        if ((a->fl[2] & 0x20000) && (a->fl[1] & 2)) {
            return 1024;
        }
    }
    if (m & 512) {
        if ((a->fl[2] & 0x20000) && (a->fl[1] & 2) && !(a->fl2[1] & 0x80000)) {
            return 512;
        }
    }
    if (m & 128) {
        if (a->fl[2] & 16384) {
            return 128;
        }
    }
    if (m & 256) {
        if (a->fl[2] & 8192) {
            return 256;
        }
    }
    if (m & 64) {
        if (partners_doing(a) & 2) {
            return 64;
        }
    }
    if (m & 32) {
        if (partners_doing(a) & 1) {
            return 32;
        }
    }
    if (m & 16) {
        if ((a->fl[2] & 0x80000) && (a->fl[2] & 0x20000) && (a->fl[1] & 2)) {
            return 16;
        }
    }
    if (m & 8) {
        if (!(a->fl[2] & 0x08000000) && (a->fl[2] & 1024)) {
            return 8;
        }
    }
    if (m & 4) {
        if (a->fl[2] & 0x8000) {
            return 4;
        }
    }
    if (m & 2) {
        if (a->fl2[0] & 0x40000000) {
            return 2;
        }
    }
    return 0;
}

/* what the fighter's partners on the field are doing: 2 if one is ..., 1 if one is ... */
unsigned long partners_doing(FTR *a)
{
    long i;
    TASK *t;
    FTR *b;
    long s;
    long m;
    long s2;
    long m2;
    unsigned long r;

    r = 0;
    s = (a->id & 12) >> 2;
    m = (a->id & 48) >> 4;
    for (i = 0; i < 8; i++) {
        t = g_teams[s].bullets[i];
        if (t) {
            b = t->work;
            s2 = (a->id & 12) >> 2;
            m2 = (a->id & 48) >> 4;
            if (s == s2 && m == m2) {
                if ((b->fl[2] & 0x80000) && (b->fl[2] & 0x20000)) {
                    r |= 2;
                }
                if (!(b->fl[2] & 0x80000) && (b->fl[2] & 0x20000)) {
                    r |= 1;
                }
            }
        }
    }
    return r;
}
