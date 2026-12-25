/* game.c - a round being played: the game play and demo tasks, the HUD tasks (timer, bars,
 * READY, hit combo, KO), the fighters' and stage's files
 * @base 8C0C9FAC */
#include "kofxi.h"

typedef struct TASK {
    long unk[4];
    void *work;                 /* 16 */
} TASK;

void f_8C0950CC(short n);
void f_8C0D9C38(long a, long b);
void f_8C07A118(void (*func)(TASK *t));
void f_8C0D95BC(TASK *t);
void f_8C0CD9C4(TASK *t);
void njSetBackColor(unsigned long c0, unsigned long c1, unsigned long c2);
void f_8C07A156(const char *name);
void f_8C079B32(void (*func)(TASK *t), TASK *t);
void f_8C0CCA80(void);
long f_8C0CCAA0(void);

void f_8C0CA0C8(TASK *t);
void f_8C0CA158(TASK *t);
void f_8C0CAEE0(TASK *t);

/* a member of a team (32 bytes) */
typedef struct {
    char b0;
    unsigned char b1;           /* 1: the character */
    char unk2[6];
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
    char unk238[926];
    long l1164;                 /* 1164 */
    long l1168;
    long l1172;
    long l1176;
    long l1180;                 /* 1180: flags */
    char unk1184[4];
    char b1188;                 /* 1188 */
    char unk1189[75];
    char b1264;                 /* 1264 */
} FIGHTER;

typedef struct {
    unsigned char b0;           /* 0 */
    unsigned char b1;           /* 1 */
} SETTINGS;

TASK *f_8C079918(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
void f_8C079850(void);
void f_8C0A0906(void);
void f_8C0859A4(void);
void f_8C0DB690(void);
void f_8C08D818(void);
void f_8C086AE8(void);
void f_8C0AAD5A(void);
void f_8C0AFDA8(void);
void f_8C0C5DA4(void);
void f_8C0CF1CA(void);
void f_8C060FF2(void);
void f_8C061084(long a, long b, float x, float y);
void f_8C0AB180(TASK *t);
void f_8C0845AA(TASK *t);
void f_8C084AA0(TASK *t);
void f_8C0DBF8C(TASK *t);
void f_8C08469C(TASK *t);
void f_8C0848A2(TASK *t);
void f_8C0AB8CC(TASK *t);
void f_8C09EB98(TASK *t);
void f_8C084B54(TASK *t);
void f_8C0B1C78(TASK *t);
void f_8C0B85CE(TASK *t);
void f_8C0D18CC(long a, TASK *t);
void f_8C08CF0C(void);
void f_8C0744E0(TASK *t);
void f_8C0745C8(TASK *t);
void f_8C075A2C(TASK *t);
void f_8C096074(TASK *t);
TASK *f_8C0B6D3C(TASK *t, long attr);
void f_8C0AA854(FIGHTER *f, long side);
void f_8C07961E(long attr, short ch, FIGHTER *f);
void f_8C0840AC(FIGHTER *f, void *data, long size);
float f_8C08D170(long attr, char b);
short f_8C0BD284(short ch);
void f_8C07929A(long attr, short ch, FIGHTER *f, long side, long member);
long f_8C0BCA62(long ch);
void f_8C0939B0(void *p, void *q, long n);
void f_8C0D0714(TASK *t);
void f_8C0A4D6C(long side);

/* a point (12 bytes) */
typedef struct {
    float x;
    float y;
    float z;
} VEC;

/* four points and a count (52 bytes) */
typedef struct {
    VEC v[4];
    short w48;                  /* 48 */
} QUAD;

/* the same with two more counts (56 bytes) */
typedef struct {
    VEC v[4];
    short w48;                  /* 48 */
    short w50;                  /* 50 */
    char b52;                   /* 52 */
} QUADX;

/* the work area of the timer and of a life bar */
typedef struct {
    char unk0[8];
    long l8;                    /* 8: the side */
    long l12;                   /* 12 */
    char unk16[4];
    short w20;                  /* 20: x */
    short w22;                  /* 22: y */
    float f24;                  /* 24: z */
    char unk28[156];
    char b184;                  /* 184 */
    char unk185;
    char b186;                  /* 186 */
} BAR;

/* the work area of a power gauge's stock */
typedef struct {
    char b0;                    /* 0: the side */
    char b1;                    /* 1 */
    char b2;                    /* 2 */
    char b3;                    /* 3 */
    char unk4;
    unsigned char b5;           /* 5 */
    unsigned char b6;           /* 6 */
    unsigned char b7;           /* 7 */
    unsigned char b8;           /* 8 */
    char unk9[3];
    long l12;                   /* 12 */
    long l16;                   /* 16 */
} STOCK;

extern PLAYER g_8C27CBA4[4];
extern unsigned char g_8C27D394;
extern short g_8C27CB78[5];           /* the round's clock */
extern SETTINGS g_8C369E10;
extern long g_8C35AB4C;
extern unsigned char g_8C27CB5E;
extern unsigned char g_8C27CB72[];
extern long g_8C35BF24;
extern char g_8C12BF48[2];
extern short g_8C131E2C;
extern unsigned char g_8C131E2A;
extern unsigned short g_8C27CB64;
extern char g_8C131E29;
extern char g_8C27CA9C;
extern char g_8C27CA9D;
extern char g_8C12EFFC[][2];
extern char g_8C131E2E;
extern char g_8C12EFBC[][8];
extern short g_8C27D392;
extern char g_8C3599DD;
extern short g_8C21797C;
extern short g_8C21797E;
extern void (*g_8C12C04C[])(TASK *t);
extern unsigned char g_8C27CAA2;
extern short g_8C12F00E[];
extern void *g_8C12968C[][3];
extern char g_8C12AFEC[];
extern VEC g_8C359ED0[4];
extern short g_8C359F00;
extern QUADX g_8C359DF0[4];
extern QUAD g_8C3599E0[4][3];
extern QUAD g_8C359C50[4][2];
extern unsigned char g_8C36897C;
void f_8C08D0F4(void);
void f_8C0A7964(TASK *t);
void f_8C0A6F8C(TASK *t);
void f_8C0A774C(TASK *t);
void f_8C0A71BC(TASK *t);
void f_8C0A77C0(TASK *t);
void f_8C0A8090(TASK *t);
void f_8C0A8B88(TASK *t);
void f_8C0A8138(TASK *t);
void f_8C0A9318(TASK *t);
void f_8C0CB596(TASK *t);
void f_8C0AABE0(TASK *t);
void f_8C0CBEA0(long a);
void f_8C0CC1EC(void);
long f_8C0CC254(void);
void f_8C0A2060(long a, long b);
void f_8C0A84D8(TASK *t);
void f_8C0A8430(TASK *t);
void f_8C095800(void);
void f_8C0CB790(TASK *t);
void f_8C0CB978(TASK *t);
FIGHTER *f_8C0A3866(long side);
extern long g_8C27CB8C;
void f_8C0CBA64(TASK *t);
void f_8C0CBBAC(TASK *t);
long f_8C0A3BBE(long side);
unsigned char f_8C0A39C8(void);
void f_8C0CD7B0(void);
void f_8C0CD84C(void);
extern unsigned char g_8C27CAA4;
void f_8C0DB380(void);
void f_8C0E9528(void);
void f_8C060E54(void);
void f_8C0AAE18(void);
void f_8C0AFDAC(void);
void f_8C0C5EB8(void);
void f_8C0BE9C4(unsigned short n);
void f_8C0BEB70(void *p);
extern char g_8C12F2C4[];
extern char g_8C12B098[];
void f_8C0CC184(MEMBER *m, char n);
void f_8C0BEB26(void);
void f_8C0BEB96(void);
void f_8C08900C(void);
void f_8C08D7FE(void);
void njReleaseTexture(void *tl);
extern char g_8C12F154[];
void f_8C0BEC9C(void);
void f_8C0A6326(void);
void f_8C0CCA2A(void);
void f_8C079B50(TASK *t);
extern unsigned char g_8C27CB5F;
extern unsigned char g_8C27CB70;            /* players */
unsigned char f_8C0A396A(long side);
unsigned char f_8C0A4B98(long side);
extern unsigned short g_8C12F028[];
void f_8C0A2038(void);
void f_8C0A1E8C(long n);
int sprintf(char *s, const char *fmt, ...);
long gdFsGetDirInfo(char *name, void *dir);
extern long g_8C12F054[64];
void *syMalloc(long size);
void syMallocStat(unsigned long *a, unsigned long *b);
extern unsigned char g_8C35B058[];
extern unsigned char g_8C12F320[][2][2];
void f_8C0C8758(long a);
long f_8C0C88E4(long x, ...);
void syMemCopy(void *d, void *s, unsigned long n);
unsigned long syTmrDiffCount(unsigned long a, unsigned long b);
unsigned long syTmrCountToMicro(unsigned long c);
short f_8C0BEBCA(void *p, long a);
extern char g_8C12F2B4[];
extern char g_8C12F2B8[];
void *f_8C0EBEEC(void *p);
typedef struct {
    void *filename;
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;
void njSetTextureName(NJS_TEXNAME *t, void *addr, long n, unsigned long attr);
extern char g_8C12F2BC[];
extern char g_8C12F15C[];
extern char g_8C12F164[];
void f_8C091F22(void *tl);
long f_8C091E82(void);
void f_8C0A9CB8(void);
void f_8C060BF8(void *p, long a, void *b, void *c, void *d, long e, long f);
unsigned short f_8C061514(long a, long b);
void f_8C06154C(long a, long b, long c);
void f_8C060B48(void);
void f_8C0BBDE4(void);
void f_8C0857F4(void);
extern char g_8C12B09C;
void f_8C095750(void);
short f_8C0886AC(void);
long f_8C0A611C(void);
long f_8C0BC190(void);
long f_8C0CF40A(void);
long f_8C0BC034(void);
long f_8C0CCE08(unsigned char *step);
long f_8C06175A(long a, long b);

/* what gdFsGetDirInfo fills in */
typedef struct {
    long l0;
    long size;                  /* 4 */
    long l8;
    long l12;
} DIRINFO;

extern long g_8C27CB90;         /* the round's time */
extern long g_8C27CB98;         /* the start task's step */
extern unsigned char g_8C27CB5D;        /* the players a human plays */
extern long g_8C27CA98;

/* the file's variables, in the order they have in RAM (8C35C128-8C35C138) */
long g_8C35C128;
long g_8C35C12C;
long g_8C35C130;
long g_8C35C134;

/* starts the attract mode's demo game */
void f_8C0C9FAC(TASK *t)
{
    f_8C0950CC(258);
    f_8C0D9C38(0, 0);
    f_8C07A118(f_8C0D95BC);
    g_8C27CB90 = 1200;
    njSetBackColor(0, 0, 0);
    g_8C35C128 = 0;
    g_8C27CB98 = 0;
    f_8C07A156("GAME PLAY DEMO");
    f_8C079B32(f_8C0CA0C8, t);
}

/* starts a game */
PORT_ONLY(void replay_fight(void);)
void f_8C0CA038(TASK *t)
{
    PORT_ONLY(replay_fight();)
    f_8C0950CC(771);
    f_8C07A118(f_8C0CD9C4);
    g_8C27CB90 = 0;
    g_8C35C128 = 0;
    g_8C27CB98 = 0;
    njSetBackColor(0, 0, 0);
    f_8C07A156("GAME PLAY");
    f_8C079B32(f_8C0CA0C8, t);
}

void f_8C0CA0B4(TASK *t)
{
}

void f_8C0CA0BE(TASK *t)
{
}

/* loads what the round needs, then goes on to the round */
void f_8C0CA0C8(TASK *t)
{
    switch (g_8C27CB98) {
    case 0:
        f_8C0CCA80();
        g_8C27CB98++;
        break;
    case 1:
        if (f_8C0CCAA0()) {
            g_8C27CB98++;
        }
        break;
    case 2:
        if ((g_8C27CB5D & 3) == 3) {
            g_8C27CA98++;
        }
        f_8C079B32(f_8C0CA158, t);
        g_8C27CB98 = 0;
        break;
    }
}

/* sets the round up: the time, the players' slots, the fighters and the HUD's tasks */
void f_8C0CA158(TASK *t)
{
    TASK *tk;
    FIGHTER *f;
    long u80;
    unsigned char *bw;
    long side = 0;
    long i;
    long j;
    long u60;
    long i2;
    long j2;
    long u40[3];
    long attr;
    short ch;
    short u32;
    short *sw;
    long u12[4];
    PLAYER *p;
    long lvl;
    long v;

    g_8C35C134 = 0;
    f_8C079850();
    f_8C0A0906();
    f_8C0859A4();
    f_8C0DB690();
    g_8C27D394 = 3;
    g_8C27CB78[0] = 99;
    g_8C27CB78[3] = 0;
    g_8C27CB78[4] = 0;
    switch (g_8C369E10.b0) {
    case 0:
    default:
        g_8C27CB78[1] = g_8C27CB78[2] = 126;
        break;
    case 1:
        g_8C27CB78[1] = g_8C27CB78[2] = 108;
        break;
    case 2:
        g_8C27CB78[1] = g_8C27CB78[2] = 90;
        break;
    case 3:
        g_8C27CB78[1] = g_8C27CB78[2] = 72;
        break;
    case 4:
        g_8C27CB78[1] = g_8C27CB78[2] = 54;
        break;
    }
    f_8C08D818();
    f_8C086AE8();
    f_8C0AAD5A();
    f_8C0AFDA8();
    f_8C0C5DA4();
    g_8C35AB4C = 0;
    f_8C0CF1CA();
    for (i = 0; i < 4; i++) {
        p = &g_8C27CBA4[i];
        p->b80 &= 247;
        p->b6 = 85;
        p->b7 = 0;
        p->b8 = 0;
        p->l12 = 0;
        p->w18 = 0;
        p->b3 = p->b40[0];
        p->t84 = 0;
        p->t88 = 0;
        p->l72 = 0;
        if (1 << i & g_8C27CB5E) {
            p->l76 += g_8C27CB72[i];
        }
        p->l68 = p->l76;
        for (j = 0; j < 3; j++) {
            p->l92[j] = 0;
            p->tasks[j] = 0;
            p->l240[j] = 0;
            p->team[j].b24 = 0;
            p->team[j].b25 = 0;
        }
        for (j = 0; j < 6; j++) {
            p->l128[j] = 0;
            p->l152[j] = 0;
        }
        for (j = 0; j < 8; j++) {
            p->l176[j] = 0;
            p->l208[j] = 0;
        }
        if (p->b10 == 1) {
            side = i;
        }
    }
    g_8C27CB5E = 0;
    g_8C35BF24 = 0;
    g_8C12BF48[0] = 0;
    g_8C12BF48[1] = 0;
    f_8C060FF2();
    f_8C061084(1, 5, 3.0f, 0.01f);
    f_8C061084(6, 100, 15.0f, 0.01f);
    f_8C061084(256, 300, 2.6f, 0.0001f);
    g_8C131E2C = 0;
    g_8C131E2A = g_8C369E10.b1;
    if (g_8C27CB64 == 258) {
        g_8C131E29 = 3;
    } else {
        v = g_8C12EFFC[g_8C27CA9C][0] * g_8C27CB72[side];
        if (v <= g_8C12EFFC[g_8C27CA9C][1]) {
            v = g_8C12EFFC[g_8C27CA9C][1];
        }
        g_8C131E2E = v;
        lvl = g_8C12EFBC[g_8C131E2A][g_8C27CA9D] + v;
        if (lvl < 0) {
            lvl = 0;
        }
        if (lvl > 7) {
            lvl = 7;
        }
        g_8C131E29 = lvl;
    }
    g_8C27D392 = 0;
    g_8C3599DD = 0;
    g_8C21797C = 0;
    g_8C21797E = 0;
    tk = f_8C079918(f_8C0AB180, " ", 36, 0, 0);
    tk = f_8C079918(f_8C0845AA, " ", 36, 0, 0);
    tk = f_8C079918(f_8C084AA0, " ", 36, 0, 0);
    tk = f_8C079918(f_8C0DBF8C, " ", 36, 0, 0);
    tk = f_8C079918(f_8C08469C, " ", 36, 0, 0);
    tk = f_8C079918(f_8C0848A2, " ", 36, 0, 0);
    tk = f_8C079918(f_8C0AB8CC, " ", 36, 0, 0);
    tk = f_8C079918(f_8C09EB98, " ", 38, 0, 0);
    tk = f_8C079918(f_8C084B54, " ", 56, 0, 0);
    tk = f_8C079918(f_8C0B1C78, " ", 56, 0, 0);
    tk = f_8C079918(f_8C0B85CE, " ", 18, 0, 0);
    f_8C0D18CC(1, t);
    for (i = 0; i < 4; i++) {
        g_8C27CBA4[i].l56[0] = 0;
        g_8C27CBA4[i].l56[1] = 0;
        for (j = 0; j < 3; j++) {
            if (g_8C27CBA4[i].b10 == 2) {
                if (g_8C27CAA2 & 1) {
                    g_8C27CBA4[i].team[j].w8 = g_8C12F00E[g_8C27CA9D];
                } else {
                    g_8C27CBA4[i].team[j].w8 = 112;
                }
            } else {
                g_8C27CBA4[i].team[j].w8 = 112;
            }
            PORT_ONLY(if (g_8C27CBA4[i].team[j].w8 > training_life(i)) g_8C27CBA4[i].team[j].w8 = training_life(i);)
            g_8C27CBA4[i].team[j].w10 = g_8C27CBA4[i].team[j].w8;
            g_8C27CBA4[i].team[j].w12 = 112;
            g_8C27CBA4[i].team[j].w14 = 112;
        }
    }
    f_8C08CF0C();
    for (i = 0; i < 2; i++) {
        tk = f_8C079918(f_8C0744E0, " ", i + 2, 2, 0);
        sw = tk->work;
        *sw = i;
        tk = f_8C079918(f_8C0745C8, "SIDE PAUSE", i + 6, 1, 0);
        bw = tk->work;
        *bw = (unsigned char)(i << 2 & 12) | (unsigned char)i & 3;
        tk = f_8C079918(g_8C12C04C[0], " ", i + 10, 36, 0);
        g_8C27CBA4[i].t88 = tk;
        for (j = 0; j < g_8C27CBA4[i].b5; j++) {
            if (g_8C27CBA4[i].b10 == 1) {
                attr = i << 2 & 12 | j << 4 & 48 | i & 3 | 256;
            } else {
                attr = i << 2 & 12 | j << 4 & 48 | i & 3 | 512;
            }
            tk = f_8C079918(f_8C075A2C, " ", i + 14, 1548, 0);
            g_8C27CBA4[i].l92[j] = tk;
            tk = f_8C079918(f_8C096074, " ", i + 19, 1548, 0);
            g_8C27CBA4[i].tasks[j] = tk;
            tk = f_8C0B6D3C(tk, attr);
            g_8C27CBA4[i].l240[j] = tk;
        }
        g_8C27CBA4[i].t84 = g_8C27CBA4[i].tasks[g_8C27CBA4[i].b3];
    }
    for (i2 = 0; i2 < 2; i2++) {
        tk = g_8C27CBA4[i2].t88;
        f = tk->work;
        f_8C0AA854(f, i2);
        for (j2 = 0; j2 < g_8C27CBA4[i2].b5; j2++) {
            if (g_8C27CBA4[i2].b10 == 1) {
                attr = i2 << 2 & 12 | j2 << 4 & 48 | i2 & 3 | 256;
            } else {
                attr = i2 << 2 & 12 | j2 << 4 & 48 | i2 & 3 | 512;
            }
            ch = g_8C27CBA4[i2].team[j2].b1;
            tk = g_8C27CBA4[i2].l92[j2];
            f = tk->work;
            f->l220 = attr;
            f->w234 = ch;
            f->w236 = 0;
            f->l1164 = 0;
            f->l1168 = 0;
            f->l1172 = 0;
            f->l1176 = 0;
            f->l1180 = 0;
            tk = g_8C27CBA4[i2].tasks[j2];
            f = tk->work;
            f_8C07961E(attr, ch, f);
            f_8C0840AC(f, g_8C12968C[i2][j2], 672);
            f->b8 = 0;
            f->f4 = f_8C08D170(f->l220, f->b8);
            f->f144 = 2.0f;
            f->f148 = 2.0f;
            f->l1180 = f->l1180 | 256;
            f->b1188 = f_8C0BD284(f->w234) >> 8;
            f_8C07929A(attr, ch, f, i2, j2);
            f->b140 = 60;
            if (i2 == 0) {
                f->b140 |= 2;
            }
            f_8C0939B0(f->x156, g_8C12AFEC, f_8C0BCA62(g_8C27CBA4[i2].team[j2].b1));
            f_8C0D0714(tk);
        }
        tk = g_8C27CBA4[i2].t84;
        f = tk->work;
        f->b140 &= 3;
        f_8C0A4D6C(i2);
    }
    f_8C079B32(f_8C0CAEE0, t);
}

/* the first frame of a round: clears the shadows' and lights' points and makes the HUD */
void f_8C0CAEE0(TASK *t)
{
    TASK *tk;
    long u36;
    char *rw;
    BAR *w;
    char *hw;
    STOCK *gw;
    long *pw;
    long *iw;
    long i;
    long j;
    long k;

    f_8C08D0F4();
    if (g_8C35BF24 & 2) {
        for (i = 0; i < 4; i++) {
            g_8C359ED0[i].x = 0.0f;
            g_8C359ED0[i].y = 0.0f;
            g_8C359ED0[i].z = 0.0f;
        }
        g_8C359F00 = 0;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                g_8C359DF0[i].v[j].x = 0.0f;
                g_8C359DF0[i].v[j].y = 0.0f;
                g_8C359DF0[i].v[j].z = 0.0f;
            }
            g_8C359DF0[i].w48 = 0;
            g_8C359DF0[i].w50 = 0;
            g_8C359DF0[i].b52 = 0;
            for (j = 0; j < 3; j++) {
                for (k = 0; k < 4; k++) {
                    g_8C3599E0[i][j].v[k].x = 0.0f;
                    g_8C3599E0[i][j].v[k].y = 0.0f;
                    g_8C3599E0[i][j].v[k].z = 0.0f;
                }
                g_8C3599E0[i][j].w48 = 0;
            }
            for (j = 0; j < 2; j++) {
                for (k = 0; k < 4; k++) {
                    g_8C359C50[i][j].v[k].x = 0.0f;
                    g_8C359C50[i][j].v[k].y = 0.0f;
                    g_8C359C50[i][j].v[k].z = 0.0f;
                }
                g_8C359C50[i][j].w48 = 0;
            }
        }
        tk = f_8C079918(f_8C0A7964, "TIMER", 66, 188, 0);
        w = tk->work;
        w->l8 = 0;
        w->w20 = 256;
        w->w22 = -128;
        w->f24 = 14.0f;
        w->l12 = -1;
        w->b184 = 0;
        w->b186 = 0;
        tk = f_8C079918(f_8C0A6F8C, "HPBAR", 57, 188, 0);
        w = tk->work;
        w->l8 = 0;
        w->w20 = -296;
        w->w22 = 16;
        w->f24 = 14.95f;
        w->l12 = -1;
        w->b184 = 0;
        tk = f_8C079918(f_8C0A774C, "POWBAR", 66, 4, 0);
        pw = tk->work;
        *pw = 0;
        tk = f_8C079918(f_8C0A6F8C, "HPBAR", 57, 188, 0);
        w = tk->work;
        w->l8 = 1;
        w->w20 = 640;
        w->w22 = 16;
        w->f24 = 14.95f;
        w->l12 = -1;
        w->b184 = 0;
        tk = f_8C079918(f_8C0A774C, "POWBAR", 66, 4, 0);
        pw = tk->work;
        *pw = 1;
        tk = f_8C079918(f_8C0A71BC, "POWBAR", 57, 20, 0);
        gw = tk->work;
        gw->b5 = 255;
        gw->b6 = 255;
        gw->b7 = 255;
        gw->b8 = 255;
        gw->l12 = 0;
        gw->b0 = 0;
        gw->l16 = 0;
        gw->b1 = 0;
        gw->b2 = 1;
        gw->b3 = 0;
        tk = f_8C079918(f_8C0A71BC, "POWBAR", 57, 20, 0);
        gw = tk->work;
        gw->b5 = 255;
        gw->b6 = 255;
        gw->b7 = 255;
        gw->b8 = 255;
        gw->l12 = 0;
        gw->b0 = 1;
        gw->l16 = 0;
        gw->b1 = 0;
        gw->b2 = 1;
        gw->b3 = 0;
        tk = f_8C079918(f_8C0A77C0, "POWBAR", 66, 4, 0);
        pw = tk->work;
        *pw = 0;
        tk = f_8C079918(f_8C0A77C0, "POWBAR", 66, 4, 0);
        pw = tk->work;
        *pw = 1;
        tk = f_8C079918(f_8C0A8090, "READY", 57, 3, 0);
        rw = tk->work;
        rw[0] = 0;
        rw[1] = 0;
        tk = f_8C079918(f_8C0A8B88, "HitCombo", 57, 3, 0);
        hw = tk->work;
        hw[0] = 0;
        hw[1] = 64;
        tk = f_8C079918(f_8C0A8B88, "HitCombo", 57, 3, 0);
        hw = tk->work;
        hw[0] = 1;
        hw[1] = 64;
        tk = f_8C079918(f_8C0A8138, "1P TELOP", 57, 3, 0);
        rw = tk->work;
        rw[0] = 0;
        rw[1] = 0;
        tk = f_8C079918(f_8C0A8138, "2P TELOP", 57, 3, 0);
        rw = tk->work;
        rw[0] = 1;
        rw[1] = 0;
        tk = f_8C079918(f_8C0A9318, "1P INFO", 57, 4, 0);
        iw = tk->work;
        *iw = 0;
        tk = f_8C079918(f_8C0A9318, "2P INFO", 57, 4, 0);
        iw = tk->work;
        *iw = 1;
        f_8C079B32(f_8C0CB596, t);
    }
    f_8C0AABE0(t);
    if (g_8C36897C & 1) {
        if (!(g_8C35BF24 & 1)) {
            f_8C0CBEA0(1);
        }
        g_8C35BF24 |= 1;
        g_8C36897C |= 2;
    }
}

#ifdef KOFXI_PORT
int select_asked(void);                 /* port/src/event.c: back to the character select */
#endif

/* the round being fought: ends it on a KO or when the time runs out */
void f_8C0CB596(TASK *t)
{
    short u70;
    unsigned short s;
    long u60[2];
    TASK *tk;
    long u52;
    char *kw;
    long u8[10];
    long a = -1;
    long b = -1;

    f_8C0CC1EC();
    f_8C08D0F4();
    f_8C0AABE0(t);
#ifdef KOFXI_PORT
    if (select_asked()) {
        f_8C095800();
        f_8C0D18CC(0, t);
        g_8C36897C = 0;
        g_8C27CB8C = 300;
        f_8C079B32(f_8C0CBA64, t);
        return;
    }
#endif
    if (g_8C35BF24 & 128) {
        g_8C35BF24 |= 256;
    } else if (g_8C35BF24 & 0x40000) {
        g_8C35BF24 |= 0x10000;
        f_8C0A2060(295, 0);
    }
    if (g_8C35BF24 & 256) {
        tk = f_8C079918(f_8C0A84D8, "KO", 57, 3, 0);
        kw = tk->work;
        kw[1] = 0;
    } else if (g_8C35BF24 & 0x10000) {
        tk = f_8C079918(f_8C0A8430, "TimeOver", 57, 3, 0);
        kw = tk->work;
        kw[1] = 0;
    }
    s = g_8C27CB64;
    if (s == 258) {
        if (--g_8C27CB90 <= 0) {
            f_8C095800();
            f_8C079B32(f_8C0CB790, t);
            return;
        }
    }
    if (g_8C35BF24 & 0x10100) {
        f_8C095800();
        g_8C27D394 = 3;
        switch (f_8C0CC254()) {
        case 0:
            g_8C27CBA4[0].b6 = 1;
            g_8C27CBA4[1].b6 = 0;
            g_8C27D394 = 0;
            break;
        case 1:
            g_8C27CBA4[0].b6 = 0;
            g_8C27CBA4[1].b6 = 1;
            g_8C27D394 = 1;
            break;
        default:
            g_8C27CBA4[0].b6 = 0;
            g_8C27CBA4[1].b6 = 0;
            g_8C27D394 = 2;
            break;
        }
        g_8C27CB8C = 900;
        f_8C079B32(f_8C0CB790, t);
        return;
    }
    return;
}

/* after the KO: the winner's pose */
void f_8C0CB790(TASK *t)
{
    long u16;
    unsigned short s;
    short u12;
    long u4[2];
    FIGHTER *f;

    f_8C0CC1EC();
    f_8C08D0F4();
    f_8C0AABE0(t);
    s = g_8C27CB64;
    if (s == 258) {
        if (--g_8C27CB90 <= 0) {
            f_8C079B32(f_8C0CB978, t);
            return;
        }
    }
    if (g_8C35BF24 & 512) {
        if (g_8C35BF24 & 0x10000) {
            g_8C27CBA4[0].team[g_8C27CBA4[0].b3].b24 = 5;
            g_8C27CBA4[1].team[g_8C27CBA4[1].b3].b24 = 5;
        } else {
            switch (g_8C27D394) {
            case 0:
                g_8C27CBA4[0].team[g_8C27CBA4[0].b3].b24 = 1;
                f = f_8C0A3866(1);
                if (f) {
                    f->b140 &= 3;
                    f->b140 |= 60;
                }
                break;
            case 1:
                g_8C27CBA4[1].team[g_8C27CBA4[1].b3].b24 = 1;
                f = f_8C0A3866(0);
                if (f) {
                    f->b140 &= 3;
                    f->b140 |= 60;
                }
                break;
            case 2:
            case 3:
            default:
                g_8C27CBA4[0].team[g_8C27CBA4[0].b3].b24 = 5;
                g_8C27CBA4[1].team[g_8C27CBA4[1].b3].b24 = 5;
                break;
            }
        }
    }
    g_8C27CB8C--;
    if (g_8C35BF24 & 24 || g_8C27CB8C <= 0) {
        g_8C27CB8C = 900;
        f_8C079B32(f_8C0CB978, t);
    }
}

/* the winner's pose: waits for it to end */
void f_8C0CB978(TASK *t)
{
    short u6;
    unsigned short s;
    long u0;

    f_8C08D0F4();
    f_8C0AABE0(t);
    f_8C0CC1EC();
    s = g_8C27CB64;
    if (s == 258) {
        if (--g_8C27CB90 <= 0) {
            f_8C0D18CC(0, t);
            g_8C36897C = 0;
            g_8C27CB8C = 300;
            f_8C079B32(f_8C0CBA64, t);
            return;
        }
    }
    g_8C27CB8C--;
    if (g_8C35BF24 & 64 || g_8C27CB8C <= 0) {
        f_8C0D18CC(0, t);
        g_8C36897C = 0;
        g_8C27CB8C = 300;
        f_8C079B32(f_8C0CBA64, t);
        return;
    }
    return;
}

/* the round is over: counts it for each player */
void f_8C0CBA64(TASK *t)
{
    unsigned char b;
    long i;

    f_8C08D0F4();
    f_8C0AABE0(t);
    f_8C0CC1EC();
    g_8C27CB8C--;
    if (g_8C36897C & 1 || g_8C27CB8C <= 0) {
        njSetBackColor(0, 0, 0);
#ifdef KOFXI_PORT
        if (select_asked()) {
            f_8C079B32(f_8C0CBBAC, t);
            return;
        }
#endif
        for (i = 0; i < 4; i++) {
            g_8C27CBA4[i].l76 = g_8C27CBA4[i].l68;
            if ((g_8C27CB5D & 3) != 3) {
                g_8C27CBA4[i].l500 += g_8C27CB78[4];
                g_8C27CBA4[i].b498++;
            }
            if (f_8C0A3BBE(i) != g_8C27CBA4[i].b5) {
                g_8C27CBA4[i].b498 = 0;
            }
        }
        b = f_8C0A39C8();
        if (b) {
            f_8C0CD7B0();
        }
        f_8C0CD84C();
        f_8C079B32(f_8C0CBBAC, t);
        return;
    }
}

/* between rounds: frees the round's files and tasks, step by step */
void f_8C0CBBAC(TASK *t)
{
    long i;
    long j;

    g_8C27CAA4 = 255;
    njSetBackColor(0, 0, 0);
    switch (g_8C35C128) {
    case 0:
        f_8C0DB380();
        f_8C0E9528();
        g_8C35C128++;
        break;
    case 1:
        f_8C060E54();
        f_8C0AAE18();
        f_8C0AFDAC();
        f_8C0C5EB8();
        f_8C0BE9C4(48);
        f_8C0BEB70(g_8C12F2C4);
        f_8C0BEB70(g_8C12B098);
        g_8C35C128++;
        break;
    case 2:
        f_8C0CC184(&g_8C27CBA4[0].team[0], 0);
        f_8C0CC184(&g_8C27CBA4[0].team[1], 1);
        f_8C0CC184(&g_8C27CBA4[0].team[2], 2);
        f_8C0CC184(&g_8C27CBA4[1].team[0], 3);
        f_8C0CC184(&g_8C27CBA4[1].team[1], 4);
        f_8C0CC184(&g_8C27CBA4[1].team[2], 5);
        f_8C0BEB26();
        f_8C0BE9C4(49);
        g_8C35C128++;
        break;
    case 3:
        f_8C08900C();
        f_8C08D7FE();
        njReleaseTexture(g_8C12F154);
        f_8C0BEC9C();
        f_8C0A6326();
        f_8C0CCA2A();
        for (i = 0; i < 4; i++) {
            g_8C27CBA4[i].t84 = 0;
            g_8C27CBA4[i].t88 = 0;
            for (j = 0; j < 3; j++) {
                g_8C27CBA4[i].l92[j] = 0;
                g_8C27CBA4[i].tasks[j] = 0;
                g_8C27CBA4[i].l240[j] = 0;
            }
            for (j = 0; j < 6; j++) {
                g_8C27CBA4[i].l128[j] = 0;
                g_8C27CBA4[i].l152[j] = 0;
            }
            for (j = 0; j < 8; j++) {
                g_8C27CBA4[i].l176[j] = 0;
                g_8C27CBA4[i].l208[j] = 0;
            }
        }
        g_8C27CAA2 = 0;
        g_8C35C128++;
        break;
    case 4:
        f_8C079B50(t);
        break;
    }
    return;
}

/* the music of the stage: on (a) or off for the boss stage */
void f_8C0CBEA0(long a)
{
    unsigned char b;
    unsigned short m;
    long i;
    long side;

    side = 0;
    if ((g_8C27CB5D & 3) == 3) {
        for (i = 0; i < 4; i++) {
            if (g_8C27CBA4[i].b10 == 1) {
                if (1 << i & g_8C27CB5F) {
                    side = i;
                    break;
                }
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (g_8C27CBA4[i].b10 != 1) {
                side = i;
                break;
            }
        }
    }
    b = f_8C0A396A(side);
    switch (b) {
    case 18:
    case 19:
    case 20:
        b = f_8C0A4B98(side);
        break;
    }
    m = g_8C12F028[b];
    if (a) {
        if (g_8C27CA9C == 7) {
            f_8C0A2038();
            f_8C0A1E8C(m & 255 | 1024);
        }
    } else {
        if (g_8C27CA9C != 7) {
            f_8C0A2038();
            f_8C0A1E8C(m & 255 | 1024);
        }
    }
}

/* the size of each character's .UNI file, from the disc's directory */
void f_8C0CBFDE(void)
{
    long i;
    long u32;
    char buf[12];
    DIRINFO dir;
    long r;

    for (i = 0; i < 64; i++) {
        sprintf(buf, "%04x.UNI", i);
        g_8C12F054[i] = -1;
        r = gdFsGetDirInfo(buf, &dir);
        if (r == 0) {
            g_8C12F054[i] = dir.size + 31 & -32;
        }
    }
    return;
}

/* the size of a character's .UNI file */
long f_8C0CC068(unsigned short ch)
{
    long r;

    r = g_8C12F054[ch];
    return r;
}

/* room for a character's .UNI file, in whole sectors */
void *f_8C0CC090(unsigned short ch)
{
    long size;
    void *p = 0;

    size = g_8C12F054[ch];
    size = size + 2047 >> 11;
    p = syMalloc(size << 11);
    return p;
}

/* a member whose file would not fit takes the first character already loaded */
long f_8C0CC0E4(MEMBER *m)
{
    long i;
    long u8[4];
    unsigned long a;
    unsigned long b;

    if (m->b1 == 255) {
        m->b1 = 0;
    }
    if (g_8C35B058[m->b1] == 255) {
        syMallocStat(&a, &b);
        if (b < g_8C12F054[m->b1] + 0x8000) {
            for (i = 0; i < 63; i++) {
                if (g_8C35B058[i] != 255) {
                    m->b1 = i;
                    break;
                }
            }
        }
    }
    return 1;
}

/* frees a member's files */
void f_8C0CC184(MEMBER *m, char n)
{
    long i;
    long u4[5];
    unsigned short ch;
    unsigned char b;
    char u0;

    ch = m->b1;
    f_8C0BE9C4(ch);
    for (i = 0; i < 2; i++) {
        b = g_8C12F320[ch][i][0];
        if (b != 255) {
            f_8C0BE9C4(b);
        }
    }
}

/* the stage number on screen, in a game against the CPU */
void f_8C0CC1EC(void)
{
    if ((g_8C27CB5D & 3) == 3) {
    } else if ((g_8C27CB5D & 3) == 1 || (g_8C27CB5D & 3) == 2) {
        f_8C0C8758(-1);
        f_8C0C88E4(16, 28, 15.5f, 12, "STAGE %02d", g_8C27CA9D + 1);
    }
}

/* who won the round: 0 or 1, or 2 for a draw (members still standing, then the life left) */
long f_8C0CC254(void)
{
    long u36[5];
    long i;
    long j;
    TASK *tk;
    FIGHTER *f;
    unsigned char flag[4][3];
    unsigned char cnt[4];
    char x[4];

    for (i = 0; i < g_8C27CB70; i++) {
        for (j = 0; j < 3; j++) {
            flag[i][j] = 0;
        }
        cnt[i] = 0;
        x[i] = 0;
    }
    for (i = 0; i < g_8C27CB70; i++) {
        for (j = 0; j < 3; j++) {
            tk = g_8C27CBA4[i].tasks[(unsigned char)g_8C27CBA4[i].b40[j]];
            if (j < g_8C27CBA4[i].b5) {
                if (tk) {
                    f = tk->work;
                    flag[i][j] = f->b1264 & 128;
                    if (flag[i][j]) {
                        if (g_8C27CBA4[i].b40[j] == g_8C27CBA4[i].b1) {
                            x[i] = flag[i][j];
                        }
                    }
                } else {
                    flag[i][j] = 0;
                }
            } else {
                flag[i][j] = 128;
            }
        }
    }
    for (i = 0; i < g_8C27CB70; i++) {
        for (j = 0; j < 3; j++) {
            if (flag[i][j]) {
                cnt[i]++;
            }
        }
    }
    if (cnt[0] != cnt[1]) {
        if (cnt[0] < cnt[1]) {
            if (cnt[1] >= 3) {
                return 0;
            }
            if (g_8C27D392 == 0) {
                if (x[0] == x[1]) {
                    return 2;
                }
                if (!x[0]) {
                    return 0;
                }
                return 1;
            } else if (g_8C27D392 > 0) {
                return 0;
            } else if (g_8C27D392 < 0) {
                return 1;
            }
            return 2;
        } else {
            if (cnt[0] >= 3) {
                return 1;
            }
            if (g_8C27D392 == 0) {
                if (x[0] == x[1]) {
                    return 2;
                }
                if (!x[0]) {
                    return 0;
                }
                return 1;
            } else if (g_8C27D392 > 0) {
                return 0;
            } else if (g_8C27D392 < 0) {
                return 1;
            }
            return 2;
        }
    } else {
        if (cnt[0] >= 3) {
            return 2;
        }
        if (g_8C27D392 == 0) {
            if (x[0] == x[1]) {
                return 2;
            }
                if (!x[0]) {
                return 0;
            }
            return 1;
        } else if (g_8C27D392 > 0) {
            return 0;
        } else if (g_8C27D392 < 0) {
            return 1;
        }
        return 2;
    }
}

/* unpacks a file: a run of bytes, or a copy from back in what is out (the top bit of the
 * count); makes room for it if dst is 0 */
void *f_8C0CC5B6(void *dst, long *src)
{
    long u72[2];
    unsigned long off;
    unsigned long len;
    long u52[3];
    long u48 = 0;
    unsigned char *back;
    long u36[2];
    unsigned char *in;
    long u28;
    unsigned char *d = 0;
    unsigned char *end = 0;
    long u16 = 0;
    long u12 = 0;
    long size;
    long asize;
    void *buf;

    buf = dst;
    size = *src;
    asize = size + 31 & -32;
    if (!buf) {
        buf = syMalloc(asize);
    }
    g_8C35C12C = size;
    in = (unsigned char *)(src + 1);
    d = buf;
    end = d + size;
    while (1) {
        if (d >= end) {
            break;
        }
        len = *in++;
        if (len & 128) {
            len &= 127;
            off = *in++;
            back = d - off;
            syMemCopy(d, back, len);
            d += len;
        } else {
            syMemCopy(d, in, len);
            d += len;
        l1:
            in += len;
        }
    }
    return buf;
}

/* SNK's test of the timer: four loops of 65536 */
void f_8C0CC6D0(long a)
{
    long u68[20];
    unsigned long i;
    long j;
    long n = 50;
    long x;
    long m = 50;
    long y;
    long c = 0;
    unsigned long t0;
    unsigned long t1;
    unsigned long t2;
    unsigned long t3;
    unsigned long t4;
    unsigned long d;
    unsigned long us0;
    unsigned long us1;
    unsigned long us2;
    unsigned long us3;

    t0 = syTmrGetCount();
    n = 0;
    for (i = 0; i < 0x10000; i++) {
        n++;
    }
    t1 = syTmrGetCount();
    n = 0;
    for (j = 0; j < 0x10000; j++) {
        n++;
    }
    t2 = syTmrGetCount();
    for (j = 0; j < 0x10000; j++) {
        x = n * 8;
    }
    t3 = syTmrGetCount();
    for (j = 0; j < 0x10000; j++) {
        y = m << 8;
    }
    t4 = syTmrGetCount();
    d = syTmrDiffCount(t0, t1);
    us0 = syTmrCountToMicro(d);
    d = syTmrDiffCount(t1, t2);
    us1 = syTmrCountToMicro(d);
    d = syTmrDiffCount(t2, t3);
    us2 = syTmrCountToMicro(d);
    d = syTmrDiffCount(t3, t4);
    us3 = syTmrCountToMicro(d);
    while (1) {
    }
}

/* the data */
char g_8C12EFBC[][8] = {
    { 0, 0, 1, 3, 2, 3, 4, 4 }, { 0, 1, 1, 4, 3, 4, 4, 5 }, { 1, 1, 2, 5, 4, 5, 5, 6 },
    { 1, 2, 3, 5, 4, 5, 6, 7 }, { 2, 3, 3, 6, 5, 6, 7, 7 }, { 2, 3, 4, 6, 5, 7, 7, 7 },
    { 3, 4, 5, 7, 6, 7, 7, 7 }, { 3, 4, 5, 7, 6, 7, 7, 7 }
};
char g_8C12EFFC[9][2] = {
    { -1, -3 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
    { -1, -1 }, { -1, -3 }
};
short g_8C12F00E[9] = { 84, 84, 84, 56, 84, 84, 72, 56, 84 };
char g_8C12F020[8] = { 0, 10, 20, 35, 50, 60, 70, 80 };
unsigned short g_8C12F028[] = { 5, 17, 1, 4, 11, 2, 25, 0, 12, 6, 3, 8, 9, 8, 7, 7, 24, 23, 0, 0, 0, 0 };
long g_8C12F054[64] = {
    1896866, 1899906, 1510818, 1697570, 1669890, 1390786, 1703426, 1275586, 1432290, 1476738,
    1414434, 1069698, 1836610, 1427650, 1869058, 1301314, 1214754, 1775842, 1795938, 1464418,
    1739682, 1371970, 1437026, 1346242, 1237474, 1188706, 1416514, 1703298, 1712194, 1848770,
    1630274, 1960706, 1090818, 1271330, 1361730, 1346338, 1339490, 1883010, 1739170, 1798946,
    1036002, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
