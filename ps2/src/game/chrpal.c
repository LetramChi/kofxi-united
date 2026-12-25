/* chrpal.c - a fighter's state requests and palettes: the table of states and their
 * priorities, the palette files (%04x.PAL, ATTR.PAL), the flashing colours and turning
 * a point round another
 * From kofxi-atomiswave's src/game/chrpal.c, the same game on another board. */
#include "game/kofxi.h"
#include "game/lib.h"

typedef struct {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

/* a member of a team, as far as this file reads it */
typedef struct {
    char unk0[4];
    unsigned char b4;           /* 4: the character */
    char b5;                    /* 5: the colour */
    char b6;                    /* 6: the second colour */
} MEMBER;

/* a small request block */
typedef struct {
    short w0[3];                /* 0 */
    short w6;                   /* 6 */
    short w8;                   /* 8 */
    short w10;                  /* 10 */
    char b12;                   /* 12 */
    char b13;                   /* 13 */
    char b14;                   /* 14 */
} REQ;

/* a fighter's work area, as far as this file reads it */
typedef struct FIGHTER {
    short w0;                   /* 0: x */
    short w2;                   /* 2: y */
    float f4;                   /* 4: z */
    char b8;                    /* 8 */
    char unk9[63];
    int l72;                   /* 72 */
    int l76;                   /* 76 */
    char unk80[60];
    unsigned char b140;                  /* 140 */
    char unk141[3];
    float f144;                 /* 144 */
    float f148;                 /* 148 */
    char unk152[4];
    int l156;                  /* 156 */
    void *p160;                 /* 160 */
    char unk164[32];
    int l196[4];               /* 196: the colour added to each part */
    char unk212[8];
    unsigned int l220;         /* 220: side and member */
    char unk224[4];
    unsigned char b228;         /* 228 */
    char unk229[5];
    unsigned short w234;        /* 234: the character */
    char unk236[4];
    short w240;                 /* 240 */
    unsigned short w242;        /* 242 */
    char unk244[380];
    int l624;                  /* 624 */
    char unk628[24];
    unsigned short w652[3];     /* 652: the states asked for */
    unsigned short w658;        /* 658: the state chosen */
    unsigned short w660;        /* 660: the state before */
    unsigned short w662;        /* 662: the angle of the flash */
    unsigned char b664;         /* 664 */
    unsigned char b665;         /* 665: the step */
    unsigned char b666;         /* 666: flags */
    unsigned char b667;         /* 667: the frame count */
    char x668[3][40];           /* 668 */
    char unk788[72];
    unsigned char b860;         /* 860 */
    unsigned char b861;         /* 861 */
    char unk862[6];
    int l868;                  /* 868 */
    unsigned char b872;         /* 872 */
    char unk873[3];
    unsigned char b876;         /* 876 */
    unsigned char b877;         /* 877 */
    char unk878[6];
    int l884;                  /* 884 */
    char unk888[44];
    unsigned short w932;        /* 932 */
    char unk934[230];
    int l1164[3];              /* 1164: flags */
    char unk1176[128];
    int l1304;                 /* 1304 */
    int l1308;                 /* 1308 */
    char unk1312[16];
    int l1328;                 /* 1328 */
    short w1332;                /* 1332 */
    char unk1334[70];
    char b1404;                 /* 1404 */
    char unk1405[95];
    TASK *t1500;                /* 1500: its own task */
    char unk1504[2];
    unsigned short w1506;       /* 1506 */
    char unk1508[8];
    short w1516;                /* 1516 */
    short w1518;                /* 1518 */
    char unk1520;
    unsigned char b1521;        /* 1521: its helper slot */
} FIGHTER;

/* a step of a state's colour cycle */
typedef struct {
    unsigned char b0;           /* 0: the bank: 0 the fighter's, 1 the attributes', 2 the flashes' */
    unsigned char b1;           /* 1: the row, 255 for the one asked for */
} STEP;

/* the colour request of a part */
typedef struct {
    char unk0[4];
    int l4;                    /* 4: the colour added */
    char unk8[11];
    char b19;                   /* 19: the colour asked for */
} PALREQ;

/* a team member, as the player's slot holds it (32 bytes) */
typedef struct {
    char b0;
    unsigned char b1;           /* 1: the character */
    char unk2[2];
    unsigned char b4;           /* 4: the character chosen */
    unsigned char b5;           /* 5: the colour */
    unsigned char b6;           /* 6: the second colour */
    char unk7[25];
} SLOT;

/* a player's slot, as far as this file reads it (504 bytes) */
typedef struct {
    char unk0[120];
    TASK *tasks[3];              /* 104: the members' tasks */ /* +0x78 here */
    char unk84[12];
    TASK *l128[6];               /* 128: the members' helpers, two to a member */ /* +0x90 here */
    TASK *l152[6];               /* 152: the members' parts, two to a member */ /* +0xA8 here */
    char unkC0[140];
    SLOT team[3];                /* 252 */ /* +0x14C here */
    char unk1AC[156];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */

int sprintf(char *s, const char *fmt, ...);
void syMemCopy2(void *d, void *s, int n);
int func_00198080(int a, int b);
void func_00198140(char *name, char *buf, void **p);
void func_0018F420(void *p);
void func_00197FF0(void);
void f_8C0CF258(char *src, unsigned char a, unsigned char b, unsigned char c);
void func_0012E920(FIGHTER *f);
void func_0012EF50(FIGHTER *f, int n);

extern short D_0035C258[];
extern void *D_00411D10;
extern char D_009BD430[];
extern PLAYER teams[4];
FIGHTER *func_00189FE0(int attr);
unsigned char func_0012E830(unsigned short ch, unsigned char n);
char *func_0018DE30(int ch, int n);
extern char D_0035C2E0[];
int func_0012F700(int offset, int count, void *data);
float njSin(int a);
float njCos(int a);

/* a point (12 bytes) */
typedef struct {
    float x;
    float y;
    float z;
} VEC;

/* three angles in degrees */
typedef struct {
    int x;
    int y;
    int z;
} ANG;
void njSetPaletteMode(int mode);
void njSetPaletteData(int offset, int count, void *data);

/* a palette upload waiting for the frame's end (12 bytes) */
typedef struct {
    int offset;                /* 0 */
    int count;                 /* 4 */
    void *data;                 /* 8 */
} PALQ;

/* the work area of the palette viewer */
typedef struct {
    char b0;                    /* 0: the side */
    char unk1;
    short w2;                   /* 2: the member */
} PALVIEW;

extern int D_009BA20C[];
unsigned short func_00171CB0(int a, int b);
int f_8C060934(void);
void *func_0018E750(char *name);
int func_0019B810(int x, ...);
void f_8C0CFFA8(int x, int y, int w, int h, unsigned int col);
void f_8C0D0094(int x, int y, int row);
extern unsigned char D_00361DF0[][2][2];
int func_0018E810(int n);
TASK *func_00163290(TASK *t, unsigned char id, short x, short y);
float func_0012F9C0(int attr, unsigned char b);
void func_00155CA0(TASK *t);
void f_8C0D07DC(TASK *t);
void func_001631A0(TASK *t);
int func_00162FF0(unsigned int attr);
int func_00163080(unsigned int attr);
unsigned char *func_00189EF0(int side);
TASK *func_00155B50(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void func_00163940(TASK *t);
void func_001637F0(TASK *t);
void func_00141CF0(TASK *t);
extern int D_00361EF0[];
extern int D_00361F00[];
void func_00163500(TASK *a, TASK *b);
void func_00189CD0(int attr, unsigned short ch, FIGHTER *f);
void func_003036F0(int *p);
int func_0018DA90(unsigned short ch);
extern char D_003636E8[];
void func_00173B90(void *d, void *s);
void func_00180070(FIGHTER *f);
void func_00180130(FIGHTER *f);
void func_00180170(FIGHTER *f);
void func_001800F0(FIGHTER *f);
int func_00180230(int a, FIGHTER *f, int b);
short func_0017FE30(FIGHTER *f, int a, int b, unsigned short *c);
void func_0016ABF0(FIGHTER *f);
void func_0016B220(FIGHTER *f);
void func_0016AF30(FIGHTER *f);
TASK *func_00189F20(unsigned int attr);
void func_0018B4F0(FIGHTER *f);
void func_00163A50(TASK *t);
void func_00155DA0(void (*func)(TASK *t), TASK *t);
unsigned short func_001421F0(FIGHTER *f);
short func_00149DF0(FIGHTER *f);
void func_00163630(FIGHTER *f);
TASK *func_001635F0(unsigned int attr, unsigned char n);

/* a state a fighter can be asked for (12 bytes) */
typedef struct {
    unsigned char pri;          /* 0: the priority */
    unsigned char b1;           /* 1 */
    unsigned char b2;           /* 2 */
    unsigned char b3;           /* 3 */
    unsigned char *p4;          /* 4 */
    unsigned char b8;           /* 8: the steps */
    unsigned char b9;           /* 9: the frames a step */
    unsigned char b10;
    unsigned char b11;
} STATE;

extern unsigned char D_0035C268[];
extern unsigned char D_0035C270[];
extern unsigned char D_0035C278[];
extern unsigned char D_0035C280[];
extern unsigned char D_0035C288[];
extern unsigned char D_0035C290[];
extern unsigned char D_0035C298[];
extern unsigned char D_0035C2A0[];
extern unsigned char D_0035C2A8[];
extern unsigned char D_0035C2B0[];
extern unsigned char D_0035C2B8[];
extern unsigned char D_0035C2C0[];
extern unsigned char D_0035C2C8[];
extern unsigned char D_0035C2D0[];

const STATE D_003DC1C0[42] = {
    { 0, 0, 0, 255, 0, 0, 0, 0, 0 },
    { 2, 1, 0, 1, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 0, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 1, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 2, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 3, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 4, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 5, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 6, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 7, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 8, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 9, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 10, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 11, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 12, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 13, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 14, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 7, 0, 0, 0, 0, 0 },
    { 1, 2, 0, 255, D_0035C268, 2, 1, 0, 0 },
    { 1, 2, 0, 255, D_0035C270, 2, 1, 0, 0 },
    { 1, 2, 0, 255, D_0035C278, 2, 1, 0, 0 },
    { 1, 2, 0, 255, D_0035C280, 2, 1, 0, 0 },
    { 1, 2, 0, 255, D_0035C288, 2, 1, 0, 0 },
    { 1, 2, 0, 255, D_0035C290, 4, 3, 0, 0 },
    { 3, 2, 0, 255, D_0035C298, 2, 1, 0, 0 },
    { 3, 2, 0, 255, D_0035C2A0, 2, 1, 0, 0 },
    { 3, 2, 0, 255, D_0035C2A8, 2, 1, 0, 0 },
    { 3, 2, 0, 255, D_0035C2B0, 2, 1, 0, 0 },
    { 3, 2, 0, 255, D_0035C2B8, 2, 1, 0, 0 },
    { 3, 2, 0, 255, D_0035C2C0, 2, 1, 0, 0 },
    { 1, 3, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 3, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 3, 0, 0, 0, 0, 0, 0, 0 },
    { 3, 2, 0, 255, D_0035C2C8, 2, 3, 0, 0 },
    { 1, 3, 2, 0, 0, 0, 0, 0, 0 },
    { 1, 3, 2, 1, 0, 0, 0, 0, 0 },
    { 1, 3, 2, 2, 0, 0, 0, 0, 0 },
    { 1, 3, 2, 3, 0, 0, 0, 0, 0 },
    { 1, 3, 2, 4, 0, 0, 0, 0, 0 },
    { 1, 3, 2, 5, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 4, 0, 0, 0, 0, 0 },
    { 1, 2, 0, 255, D_0035C2D0, 2, 3, 0, 0 },
};

/* the variables, with their sizes at the end of the file: SHC sees no size here */
extern int D_00411D18;
extern unsigned short D_00415500;
extern PALQ D_00415200[64];
extern int D_004151F0;
extern short g_8C3654BC[];
extern unsigned short D_00411DF0[];
extern short D_00411D20[];

extern unsigned char D_009BDCA0;
extern unsigned char D_009BDEE8;
extern unsigned char D_0035C2F0[];
extern void *D_00411D10;
void *func_0032C8B0(int a, int b);
void func_0012E9C0(void *p, unsigned char n, int a, unsigned char b, unsigned char c);

/* a byte of a character's table 6, or of the default one */
unsigned char func_0012E830(unsigned short ch, unsigned char n)
{
    char *p;

    if (ch != 48) {
        if (n >= 15) {
            n &= 15;
        }
        p = func_0018DE30(ch, 6);
        if (p) {
            return p[n];
        }
        return D_0035C2E0[n];
    }
    return D_0035C2E0[n];
}

/* the number of a side's member's object */
int func_0012E8C0(unsigned int attr)
{
    unsigned int side;
    unsigned int m;

    side = (attr & 12) >> 2;
    m = (attr & 48) >> 4;
    return (side * 3 + m) * 6 + 2;
}

int func_0012E8F0(REQ *p, int n)
{
    int i;

    p->b12 = n;
    p->w6 = 0;
    p->w8 = 0;
    for (i = 0; i < 3; i++) {
        p->w0[i] = 0;
    }
    p->b13 = 0;
    p->b14 = 0;
    p->w10 = 0;
    return 1;
}

void func_0012E920(FIGHTER *f)
{
    f->w658 = 0;
}

/* the flashing colours: the first of each row lit, the others not */
int func_0012E930(void)
{
    int i;
    int j;
    unsigned short v;

    D_00411D18 = 0;
    for (i = 0; (unsigned int)i < 6; i++) {
        for (j = 0; j < 16; j++) {
            v = D_0035C258[i];
            if (j) {
                v |= 0x8000;
            } else {
                v &= 32767;
            }
            D_00411D20[i * 16 + j] = v;
        }
    }
    return 1;
}

int func_0012EC30(MEMBER *m, unsigned char n)
{
#ifndef KOFXI_PORT                      /* the PC port: the same character twice in a team (SAME CHARACTERS) has two colours */
    switch (n) {
    case 1:
    case 2:
        if (D_009BDCA0 == m->b4) {
            return;
        }
        break;
    case 4:
    case 5:
        if (D_009BDEE8 == m->b4) {
            return;
        }
        break;
    case 0:
    case 3:
        break;
    }
#endif

    D_00411D10 = func_0032C8B0(5, D_0035C2F0[m->b4]);
    func_0012E9C0(D_00411D10, n, m->b4, m->b5, m->b6);
    return 1;
}

#ifdef NON_MATCHING
/* 0x12EDD0, not matching yet */
/* loads the palette of the attributes */
int func_0012EDD0(void)
{
    char buf[260];
    short *p;

    if (func_00198080(0, 0) == -1) {
    }
    if (func_00198080(0, 0) != -2) {
        if (!D_00411D10) {
            return -1;
        } else {
            p = (short *)D_00411DF0;
            return 1;
        }
    }
    return 0;
}
#endif

/* turns the attributes' colours, one step every four frames */
int func_0012EE10(void)
{
    int i;
    int j;
    unsigned short v;
    short u4;
    int k;

    if (!(D_00411D18 & 1)) {
        if (D_004151F0 >= 4) {
            for (i = 0; i < 16; i++) {
                k = i * 16;
                v = (&D_00411DF0[1])[k];
                for (j = 2; j < 16; j++) {
                    D_00411DF0[k + j - 1] = D_00411DF0[k + j];
                }
                (&D_00411DF0[15])[k] = v;
            }
            D_004151F0 = 0;
        }
        D_004151F0++;
    }
    return 0;
}

/* chooses the state of highest priority among those asked for */
void func_0012EEF0(FIGHTER *f)
{
    int i;

    func_0012E920(f);
    for (i = 0; i < 3; i++) {
        func_0012EF50(f, f->w652[i]);
    }
}

/* asks for state n: it is chosen if no state of higher priority was */
void func_0012EF50(FIGHTER *f, int n)
{
    unsigned char cur;

    cur = f->w658;
    if (D_003DC1C0[cur].pri <= D_003DC1C0[n].pri) {
        f->w658 = n;
    }
}

void func_0012EFA0(REQ *p, int i, int v)
{
    p->w0[i] = v;
}

/* the colours of a part of a fighter for this frame: its palette row, from the state asked
 * for (kind, or 30 for the state of the fighter it belongs to); returns the row */
extern unsigned short D_004121F0[];
extern unsigned short *D_00411DE0;
extern float func_0012EFB0(float x);
extern float func_003128D0(int a);
unsigned short *func_0012EFD0(FIGHTER *f, PALREQ *q, unsigned char base, unsigned char kind)
{
    unsigned char v6;
    unsigned short flag = 0;
    unsigned char k;
    int ch;
    int u44;
    FIGHTER *g;
    int ch2;
    STATE *st;
    unsigned int attr;
    unsigned char s;
    int x;
    STEP *e;
    unsigned char v5;
    unsigned char col;
    unsigned short *p = 0;
    unsigned char sel;
    unsigned short w2;
    int u28;
    int off = 0;

    col = q->b19;
    if (!(f->b666 & 1)) {
        if (f->w660 != f->w658) {
            f->w662 = 0;
            f->b665 = 0;
            f->b667 = 0;
            for (k = 0; k < 4; k++) {
                f->l196[k] = 0;
            }
        }
    }
    if (kind == 30) {
        g = func_00189FE0(f->l220);
        f->b665 = g->b665;
        st = (void *)&D_003DC1C0[g->w658];
    } else {
        st = (void *)&D_003DC1C0[kind];
    }
    if (f->l220 & 0x01E03C00 && f->w1506 & 0x8000) {
        attr = f->w1506 & 63;
        ch = teams[(attr & 12) >> 2].team[(attr & 48) >> 4].b1;
    } else if (f->l220 & 0x01E08000) {
        g = func_00189FE0(f->l220);
        attr = g->l220;
        ch = g->w234;
    } else {
        attr = f->l220;
        ch = f->w234;
    }
    ch2 = teams[(attr & 12) >> 2].team[(attr & 48) >> 4].b1;
    if (ch != ch2) {
        attr = attr & -256 | f->b228;
        off = 3072;
    }
    v5 = func_0012E830(ch, col);
    v6 = v5 >> 7 & 1;
    switch (attr & -256) {
    case 0x80000:
        col &= 15;
        flag = 0;
        break;
    case 0x10000:
    case 0x20000:
    case 0x40000:
        p = D_00411DE0 + col * 16;
        flag = 0;
        break;
    case 16384:
        flag = 0;
        break;
    case 0x100000:
        col = 0;
        w2 = ((attr & 12) >> 2) * 3 + ((attr & 48) >> 4);
        flag = 1;
        break;
    default:
        col &= 15;
        w2 = ((attr & 12) >> 2) * 3 + ((attr & 48) >> 4);
        flag = 1;
        break;
    }
    if (flag) {
        if (!v6) {
            q->l4 = 0;
            p = &D_004121F0[(col << 4) + (w2 << 8) + off];
        } else {
            switch (st->b1) {
            case 0:
                q->l4 = 0;
                p = &D_004121F0[(col << 4) + (w2 << 8) + off];
                break;
            case 1:
                q->l4 = 0;
                switch (st->b2) {
                case 0:
                    p = &D_004121F0[st->b3 * 16 + w2 * 256 + off];
                    break;
                case 1:
                    p = &D_00411DF0[st->b3 * 16];
                    break;
                case 2:
                    p = &D_00411D20[st->b3 * 16];
                    break;
                }
                break;
            case 2:
                q->l4 = 0;
                if (!(f->b666 & 1)) {
                    f->b666 |= 1;
                    if (!(f->b667 % st->b9)) {
                        f->b665++;
                    }
                    f->b667++;
                }
                sel = f->b665 % st->b8;
                e = (STEP *)st->p4 + sel;
                switch (e->b0) {
                case 0:
                    if (e->b1 != 255) {
                        p = &D_004121F0[(e->b1 << 4) + (w2 << 8) + off];
                    } else {
                        p = &D_004121F0[(col << 4) + (w2 << 8) + off];
                    }
                    break;
                case 1:
                    p = &D_00411DF0[e->b1 * 16];
                    break;
                case 2:
                    p = &D_00411D20[e->b1 * 16];
                    break;
                }
                break;
            case 3:
                if (!(f->b666 & 1)) {
                    f->b665++;
                }
                sel = f->b665 % 3;
                switch (st->b2) {
                case 0:
                    p = &D_004121F0[st->b3 * 16 + w2 * 256 + off];
                    break;
                case 1:
                    p = &D_00411DF0[st->b3 * 16];
                    break;
                case 2:
                    p = &D_00411D20[st->b3 * 16];
                    break;
                }
                if (sel == 1) {
                    if (!(f->b666 & 1)) {
                        f->w662 += 10;
                        f->w662 = f->w662 % 360;
                    }
                    s = func_0012EFB0(200.0f * func_003128D0(f->w662));
x = (unsigned int)s >> 1 << 8;                     q->l4 = s << 16 | x;
                }
                if (!(f->b666 & 1)) {
                    f->b666 |= 1;
                }
                break;
            }
        }
    }
    f->l196[0] = q->l4;
    f->l196[1] = q->l4;
    f->l196[2] = q->l4;
    f->l196[3] = q->l4;
    return p;
}

/* empties the palette uploads */
void func_0012F670(void)
{
    int i;

    D_00415500 = 0;
    for (i = 0; i < 64; i++) {
        D_00415200[i].offset = 0;
        D_00415200[i].count = 0;
        D_00415200[i].data = 0;
    }
}

/* adds a palette upload, or changes the data of the same one already there */
int func_0012F700(int offset, int count, void *data)
{
    int n;
    int i;

    n = D_00415500;
    if (n == 64) {
        return -1;
    }
    for (i = 0; i < n; i++) {
        if (D_00415200[i].offset == offset && D_00415200[i].count == count) {
            if (D_00415200[i].data == data) {
                return -1;
            } else {
                D_00415200[i].data = data;
            }
            return -1;
        }
    }
    D_00415200[n].offset = offset;
    D_00415200[n].count = count;
    D_00415200[n].data = data;
    D_00415500++;
    return 0;
}

/* the task of a member's part n */
int func_00162F60(unsigned int attr, unsigned char n)
{
    unsigned char side;
    unsigned char m;
    int r;

    side = (attr & 12) >> 2;
    m = (attr & 48) >> 4 << 1;
    r = (int)teams[side].l152[m + n];
    if (r) {
        return r;
    }
    return 0;
}

/* its work area */
void *func_00162FC0(unsigned int attr, unsigned char n)
{
    TASK *t;

    t = (TASK *)func_00162F60(attr, n);
    if (t) {
        return t->work;
    }
    return 0;
}

/* the free helpers of a member */
int func_00162FF0(unsigned int attr)
{
    int i;
    int cnt;
    unsigned char side;
    unsigned char m;

    side = (attr & 12) >> 2;
    m = (attr & 48) >> 4 << 1;
    cnt = 0;
    for (i = m; i < m + 2; i++) {
        if (!teams[side].l128[i]) {
            cnt++;
        }
    }
    return (short)cnt;
}

/* the first free helper of a member */
int func_00163080(unsigned int attr)
{
    int i;
    unsigned char side;
    unsigned char m;

    side = (attr & 12) >> 2;
    m = (attr & 48) >> 4 << 1;
    for (i = m; i < m + 2; i++) {
        if (!teams[side].l128[i]) {
            return i;
        }
    }
    return i;
}

/* whether a character's helper n is loaded (or it has none) */
int func_00163100(int ch, unsigned char n)
{
    unsigned char id;

    id = D_00361DF0[ch][n][0];
    if (id != 255) {
        if (func_0018E810(id)) {
            return 1;
        }
    } else {
        return 1;
    }
    return 0;
}

/* starts a fighter's helpers */
void func_001631A0(TASK *t)
{
    int i;
    TASK *tk;
    FIGHTER *f;
    unsigned char id;

    f = t->work;
    for (i = 0; i < 2; i++) {
        id = D_00361DF0[f->w234][i][0];
        if (id != 255) {
            tk = func_00163290(t, id, 0, 0);
            if (tk) {
                f = tk->work;
                f->w240 = 0;
                if (D_00361DF0[f->w234][i][1]) {
                    f->b8 = 1;
                } else {
                    f->b8 = 2;
                }
                f->f4 = func_0012F9C0(f->l220, f->b8);
            }
        }
    }
}

/* starts a helper of a fighter (an animal): its control task and its body */
TASK *func_00163290(TASK *t, unsigned char id, short x, short y)
{
    short u36;
    TASK *ctl;
    TASK *tk;
    FIGHTER *f;
    FIGHTER *w;
    struct { char unk0[4]; unsigned char b4[4]; } *p;
    unsigned char flag;
    char u12[3];
    FIGHTER *w2;
    int slot;
    unsigned char side;
    char u2;
    short cnt;

    flag = 0;
    f = t->work;
    side = (f->l220 & 12) >> 2;
    cnt = func_00162FF0(f->l220);
    if (!cnt) {
        return 0;
    }
    p = (void *)func_00189EF0((f->l220 & 12) >> 2);
    if (p) {
        if (p->b4[(f->l220 & 48) >> 4] == 5) {
            flag = 1;
        }
    }
    if (flag) {
        ctl = func_00155B50(func_00163940, "ANIMAL_CTL", D_00361EF0[side], 1548, t);
    } else {
        ctl = func_00155B50(func_001637F0, "ANIMAL_CTL", D_00361EF0[side], 1548, t);
    }
    if (!ctl) {
        return 0;
    }
    slot = func_00163080(f->l220);
    teams[side].l128[slot] = ctl;
    w = ctl->work;
    w->l220 = *(unsigned char *)&f->l220 | 0x8000;
    w->b1521 = slot;
    tk = func_00155B50(func_00141CF0, "ANIMAL", D_00361F00[side], 1548, t);
    if (!tk) {
        func_00155CA0(ctl);
        return 0;
    }
    teams[side].l152[slot] = tk;
    f = tk->work;
    f->t1500 = tk;
    f->w234 = id;
    f->b1521 = slot;
    func_00163500(tk, t);
    if (flag) {
        f->w242 = 11;
    } else {
        f->w242 = 0;
    }
    f->w0 = f->w0 + x;
    f->w2 = f->w2 + y;
    return tk;
}

/* a helper's body takes the place and look of its control */
void func_00163500(TASK *a, TASK *b)
{
    int i;
    FIGHTER *g;
    FIGHTER *f;
    int attr;
    short ch;

    f = a->work;
    g = b->work;
    attr = *(unsigned char *)&g->l220 | 0x8000;
    ch = f->w234;
    func_00189CD0(attr, ch, f);
    f->f144 = g->f144;
    f->f148 = g->f148;
    f->w1516 = 0;
    f->w1518 = 0;
    f->b140 = g->b140;
    f->b140 |= 60;
    f->w0 = g->w0;
    f->w2 = g->w2;
    f->l72 = 0;
    f->l76 = 0;
    f->f4 = g->f4 - 0.0010000001f;
    func_003036F0(&f->l156);
    f->l156 = func_0018DA90(f->w234);
    f->p160 = D_003636E8;
    for (i = 0; i < 3; i++) {
        func_00173B90(f->x668[i], g->x668[i]);
    }
}

/* a member's part n */
TASK *func_001635F0(unsigned int attr, unsigned char n)
{
    int side;

    side = (attr & 12) >> 2;
    return teams[side].l152[n];
}

/* a helper's control reads the commands of its owner */
void func_00163630(FIGHTER *f)
{
    unsigned short a;
    short r;
    FIGHTER *g;
    int p;
    short v;

    a = 0;
    r = -1;
    if (f->b876 == 1) {
        func_00180070(f);
        f->l1304 = f->l884;
        v = f->b877 & 127;
        func_00180130(f);
        p = f->l1304;
        f->l1164[2] |= 1;
        f->l1328 |= 1;
        func_00180170(f);
        f->w1332 = a;
        return;
    }
    if (f->b860 == 1) {
        func_00180070(f);
        f->l1304 = f->l868;
        p = f->l1304;
        v = f->b861 & 127;
        if (f->b872 >= 112) {
            f->l1308 = f->l868;
            r = func_0017FE30(f, 0, f->b872 - 112, &a);
            switch ((a & 0xC000) >> 14) {
            case 0:
                g = teams[(f->l220 & 12) >> 2].tasks[(f->l220 & 48) >> 4]->work;
                g->w240 = r;
                func_0016ABF0(g);
                break;
            case 1:
                f->w240 = r;
                func_0016B220(f);
                break;
            case 2:
                f->w240 = r;
                func_0016B220(f);
                break;
            case 3:
                f->w240 = r;
                func_0016AF30(f);
                break;
            }
        }
        func_001800F0(f);
        if (!func_00180230(f->l868, f, f->b861)) {
            f->l1164[2] |= 0x80000;
        }
        func_00180170(f);
        return;
    }
}

/* a helper's control: follows its body and the owner's state */
void func_001637F0(TASK *t)
{
    short s;
    short u76;
    TASK *x;
    FIGHTER *xw;
    TASK *tk;
    FIGHTER *f;
    FIGHTER *g;
    int u4[13];
    struct { char unk0[4]; unsigned char b4[4]; } *q;

    f = t->work;
    tk = func_001635F0(f->l220, f->b1521);
    g = tk->work;
    x = func_00189F20(g->l220);
    xw = x->work;
    func_0018B4F0(g);
    q = (void *)func_00189EF0((g->l220 & 12) >> 2);
    if (g->b1404 >= 0) {
        func_00155DA0(func_00163A50, t);
    } else if (q->b4[(g->l220 & 48) >> 4] == 5) {
        if (func_001421F0(g)) {
            func_00155DA0(func_00163940, t);
            g->l624 |= 4;
            g->w932 |= 128;
            g->w242 = 11;
        }
    } else {
        g->l624 &= -5;
        g->w932 &= 0xFF7F;
    }
    func_00163630(g);
    s = func_00149DF0(g);
    if (s != -1) {
        g->w240 = s;
        func_0016AF30(g);
        return;
    }
    if (g->w242 != 0xFFFF) {
        g->w240 = g->w242;
        func_0016AF30(g);
    }
}

/* the same when the owner's state makes the helper follow it */
void func_00163940(TASK *t)
{
    short s;
    FIGHTER *x;
    TASK *tk;
    FIGHTER *f;
    FIGHTER *g;

    f = t->work;
    tk = func_001635F0(f->l220, f->b1521);
    g = tk->work;
    x = func_00189FE0(g->l220);
    func_0018B4F0(g);
    g->w0 = x->w0;
    g->l72 = 0;
    g->b140 = x->b140;
    s = func_00149DF0(g);
    if (s != -1) {
        g->w240 = s;
        func_0016AF30(g);
        return;
    }
    if (g->w242 != 0xFFFF) {
        g->w240 = g->w242;
        func_0016AF30(g);
    }
    if (x->l1164[0] & 0x8000) {
        g->l624 |= 4;
        g->w932 |= 128;
    } else {
        g->l624 &= -5;
        g->w932 &= 0xFF7F;
        func_00155DA0(func_001637F0, t);
    }
}

/* a helper's control while the helper is hit */
void func_00163A50(TASK *t)
{
    short s;
    short u72;
    TASK *x;
    FIGHTER *xw;
    TASK *tk;
    FIGHTER *f;
    FIGHTER *g;
    int u0[13];

    f = t->work;
    tk = func_001635F0(f->l220, f->b1521);
    g = tk->work;
    x = func_00189F20(g->l220);
    xw = x->work;
    func_0018B4F0(g);
    g->l624 |= 4;
    g->w932 |= 128;
    func_00163630(g);
    s = func_00149DF0(g);
    if (s != -1) {
        g->w240 = s;
        func_0016AF30(g);
        return;
    }
    if (!g->b1404) {
        g->l624 |= 4;
        g->w932 |= 128;
        if (!(g->l1164[2] & 0x10000)) {
            g->w242 = 11;
        }
        g->l1164[2] |= 0x10000;
    } else {
        g->b1404--;
        if (g->b1404 & 2) {
            g->l624 &= -5;
        } else {
            g->l624 |= 4;
        }
    }
    if (g->w242 != 0xFFFF) {
        g->w240 = g->w242;
        func_0016AF30(g);
    }
}

typedef struct { float x; float y; float z; } P3; extern float func_003128D0(int); extern float func_00312900(int);
/* turns point p round base by the angles ang (x, y, z, in degrees) into out */
void func_0016A750(P3 *base, P3 *p, int *ang, P3 *out)
{
    float x;
    float z;
    float s0;
    float c0;
    float s1;
    float y;
    float x1;
    float c1;
    float s2;
    float y1;
    float z1;
    float c2;

    out->x = 0;
    out->y = 0;
    out->z = 0;
    x = p->x - base->x;
    y = p->y - base->y;
    z = p->z - base->z;
    s0 = func_003128D0(ang[0]);
    c0 = func_00312900(ang[0]);
    s1 = func_003128D0(ang[1]);
    c1 = func_00312900(ang[1]);
    s2 = func_003128D0(ang[2]);
    c2 = func_00312900(ang[2]);
    y1 = y * c0 - z * s0;
    z1 = y * s0 + z * c0;
    x1 = z1 * s1 + x * c1;
    out->x = x1 * c2 - y1 * s2;
    out->y = x1 * s2 + y1 * c2;
    out->z = z1 * c1 - x * s1;
    out->x += base->x;
    out->y += base->y;
    out->z += base->z;
}

/* the data */
extern void *D_00411D10;
short D_0035C258[] = { 32767, 0, 31744, 31, 992, 32736 };
unsigned char D_0035C268[4] = { 0, 255, 1, 15 };
unsigned char D_0035C270[4] = { 0, 255, 1, 16 };
unsigned char D_0035C278[4] = { 0, 255, 1, 17 };
unsigned char D_0035C280[4] = { 0, 255, 0, 3 };
unsigned char D_0035C288[4] = { 0, 255, 0, 4 };
unsigned char D_0035C290[8] = { 0, 5, 0, 6, 0, 7, 0, 6 };
unsigned char D_0035C298[4] = { 0, 255, 2, 0 };
unsigned char D_0035C2A0[4] = { 0, 255, 2, 1 };
unsigned char D_0035C2A8[4] = { 0, 255, 2, 2 };
unsigned char D_0035C2B0[4] = { 0, 255, 2, 3 };
unsigned char D_0035C2B8[4] = { 0, 255, 2, 4 };
unsigned char D_0035C2C0[4] = { 0, 255, 2, 5 };
unsigned char D_0035C2C8[4] = { 0, 255, 0, 4 };
unsigned char D_0035C2D0[4] = { 0, 0, 0, 3 };
char D_0035C2E0[] = { -128, -127, 2, 3, 4, 5, 6, 7, 2, 3, 4, 5, 6, 7, 2, 3 };
unsigned char D_00361DF0[][2][2] = {
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 40, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }
};
int D_00361EF0[] = { 23, 24, 25, 26 };
int D_00361F00[] = { 27, 28, 29, 30 };

/* the file's variables, in the order they have in RAM (8C3651B0-8C36897C) */
int D_00411D18;
unsigned short D_00415500;
PALQ D_00415200[64];
int D_004151F0;
short g_8C3654BC[6144];
unsigned short D_00411DF0[512];
short D_00411D20[96];
