/* command.c - the fighters' commands: reading a move's command from the character data,
 * checking what the fighter is doing allows it, and following the input as it is entered.
 * From kofxi-atomiswave's src/game/command.c, the same game on another board. */
#include "game/kofxi.h"
#ifdef KOFXI_PORT
int training_leads(int side);           /* port/src/training.c */
#endif
#include "game/lib.h"

float njRandom(void);         /* 0 to 1 */

/* a command being entered (28 bytes) */
typedef struct {
    unsigned int l0;           /* 0: what the fighter must be doing (CMD w28) */
    int l4;                    /* 4 */
    unsigned short w8;          /* 8: the action it started from */
    unsigned short w10;         /* 10: the move */
    unsigned short w12;         /* 12 */
    unsigned short w14;         /* 14 */
    unsigned char b16[2];       /* 16: the cost on each gauge */
    unsigned char b18;          /* 18: its level */
    unsigned char b19;                   /* 19: frames left */
    unsigned char b20;          /* 20 */
    char pad21[1];
    unsigned short w22;                  /* 22 */
    char b24;                   /* 24 */
    char pad25[3];
} CMDST;

/* a command as read from the character data */
typedef struct {
    short w0;                   /* 0: the move */
    unsigned short w2;          /* 2 */
    unsigned short w4;          /* 4: the direction */
    unsigned short w6;                   /* 6 */
    unsigned short w8;          /* 8 */
    short w10;                  /* 10 */
    unsigned short w12;         /* 12 */
    unsigned short w14;         /* 14: flags */
    char pad16[2];
    unsigned short w18;                  /* 18 */
    unsigned short w20;                  /* 20 */
    unsigned short w22;                  /* 22 */
    short w24;                  /* 24 */
    unsigned short w26;                  /* 26 */
    unsigned short w28;         /* 28: what the fighter must be doing */
    unsigned char b30[1];       /* 30 */
    unsigned char b31;          /* 31 */
    unsigned char b32;          /* 32 */
    unsigned char b33;          /* 33 */
    unsigned char b34[2];       /* 34 */
    unsigned char b36;          /* 36 */
    char b37;                   /* 37 */
    unsigned char b38;          /* 38 */
    unsigned char b39;          /* 39 */
    unsigned char b40;          /* 40 */
    unsigned char b41;          /* 41 */
    unsigned char b42;          /* 42 */
    char pad43[1];
} CMD;

int func_00165F70(unsigned short ch, int idx, CMD *c);
int func_0016A310(int port, int btn, unsigned short a, unsigned short b);

typedef struct OBJ {
    short w0;                   /* 0: x */
    short w2;                   /* 2: y */
    char unk4[20];
    int l24;                   /* 24: speed x */
    int l28;                   /* 28 */
    char unk32[4];
    int l36;                   /* 36 */
    char unk40[180];
    unsigned int l220;         /* 220: the player: bits 2-3 its port */
    char unk224[10];
    unsigned short w234;        /* 234: the character */
    unsigned short w236;        /* 236: the action */
    char unk238[2];
    short w240;                 /* 240 */
    char unk242[5];
    unsigned char b247;         /* 247 */
    int l248;                  /* 248 */
    unsigned char b252;         /* 252 */
    char unk253[388];
    unsigned char b641;         /* 641 */
    unsigned char b642;         /* 642 */
    char unk643[4];
    unsigned char b647;         /* 647 */
    unsigned short w648;        /* 648 */
    char unk650[272];
    short w922;                 /* 922 */
    short w924;                 /* 924 */
    char unk926[6];
    unsigned short w932;        /* 932 */
    char unk934[10];
    CMDST cmd[2];               /* 944: the commands being entered */
    unsigned char b1000;        /* 1000 */
    unsigned char b1001;        /* 1001 */
    char unk1002[162];
    int fl[3];                 /* 1164: flags */
    int fl2[3];                /* 1176: more flags */
    char unk1188[54];
    short gauge[2][3];          /* 1242: the two gauges (player.c's g.a52) */
    char unk1254[11];
    char b1265;                 /* 1265 */
    char b1266;                 /* 1266 */
    char b1267;                 /* 1267 */
    char unk1268[10];
    short w1278;                /* 1278 */
    char unk1280[2];
    short w1282;                /* 1282 */
    char unk1284[3];
    unsigned char b1287;        /* 1287 */
    char unk1288[4];
    short w1292;                /* 1292 */
    char unk1294[14];
    struct OBJ *p1308;          /* 1308: the opponent */
    char unk1312[93];
    char b1405;                 /* 1405 */
    char unk1406[130];
} OBJ;

/* an entry of a special-move table (24 bytes) */
typedef struct {
    unsigned short w0;          /* 0: the move */
    unsigned short w2;          /* 2: the buttons */
    unsigned short w4;                   /* 4: other buttons allowed */
    char pad6[2];
    char b8;                    /* 8: how the pad is cleared after */
    short w10;                  /* 10: gauge 1 needed */
    short w12;                  /* 12: gauge 1 taken */
    short w14;                  /* 14: gauge 2 needed */
    short w16;                  /* 16: gauge 2 taken */
    unsigned char b18;          /* 18: the motion */
    int l20;                   /* 20: flags */
} SPEC;

/* the player slots (504 bytes): byte 1 is the member in play */
typedef struct {
    unsigned char b0;
    unsigned char b1;
    char unk2;
    unsigned char b3;            /* 3: the member in play */
    char unk4[8];
    unsigned int l12;            /* 12: flags */
    char unk16[316];
    struct {
        char b0;
        unsigned char b1;       /* 1: the character */
        char unk2[30];
    } team[3];                  /* 332 */
    char unk428[156];
} PSLOT;                       /* 0x248 bytes; a field's name carries its place on the arcade */

/* a pad port (pad.c) */
typedef struct {
    unsigned short x;
    unsigned short y;
} PREC;

typedef struct {
    short w0;
    short w2;
    short w4;
    short w6;
    short w8;
    short w10;
    short w12;
    short a14[6];
    unsigned short n;           /* 26 */
    PREC rec[64];               /* 28 */
    unsigned short n2;          /* 284 */
    PREC rec2[64];              /* 286 */
    unsigned short w542;
    unsigned short w544;
    unsigned short w546;
    short a548[4];
    unsigned short w556;
} PADREC;

extern PADREC D_009B48C0[];
extern PSLOT teams[];
extern unsigned int D_009BA208[];
extern int D_009BDA70;
extern int (*D_00362CA0[])(OBJ *o, CMD *c);

/* how many checks D_00362CA0 holds */
const int g_8C110EF0 = 12;

int func_00171AB0(int x);
void func_00171810(int port, int mode);
unsigned short func_00171FF0(int port, int which, int back);
int func_00189EC0(unsigned int pl);
unsigned short func_0018ADE0(unsigned int pl);
unsigned short *func_0018DDA0(unsigned char ch, int n);
unsigned short *func_0018E360(unsigned short ch, int n, unsigned char m);
unsigned short func_0018D850(unsigned short ch, int n, unsigned char k);
unsigned short func_00164C60(OBJ *o, unsigned short m, int n);
unsigned char func_00164B90(int ch, unsigned char side, unsigned short m);
unsigned char func_00167E00(unsigned short ch, unsigned char side, unsigned short act, unsigned short w, int l);
void func_00167F60(OBJ *o);
void func_001680B0(OBJ *o, CMD *c, unsigned char sel);
void func_001681A0(OBJ *o, int k);
int func_00165AF0(OBJ *o, unsigned char sel);
unsigned short *func_00166240(unsigned short ch, unsigned char sel);
void func_001662C0(OBJ *o);
int func_001662D0(OBJ *o);
int func_001664F0(OBJ *o);
int func_00166560(OBJ *o, int k);
int func_00166670(OBJ *o, unsigned short m, unsigned char f);
int func_001667F0(OBJ *o, unsigned short m, unsigned short w, unsigned char f);
int func_00166BA0(OBJ *o);
int func_00166BC0(OBJ *o, CMD *c);
int func_001735D0(unsigned short a, unsigned short b, unsigned short c, unsigned short d);
int func_00173650(int port, unsigned short btn, unsigned short cnt, char all);
int func_001682E0(int port, unsigned short btn, int n, int all);
unsigned short func_00171B30(int port, int which);
unsigned short *func_0018D700(void);
int func_00166EB0(int port, unsigned char d, int f);
int func_00167020(int port, unsigned char k, unsigned char n);
int func_00167260(int port, unsigned short d, unsigned short fl);
int func_001672C0(int port, int k);
int func_00167380(int port, unsigned short *tbl, int start, int nested);
unsigned short *func_00167670(unsigned short dir, unsigned char f);
unsigned short func_00168280(unsigned short d);
short func_0018CC20(int port, int n);
unsigned short func_00171D40(int port, int which, int back);
unsigned char func_0018AC80(OBJ *o);
unsigned char func_0018A7A0(OBJ *o, int n);
unsigned char func_0018A8C0(OBJ *o, int n);
unsigned char func_0018A9F0(OBJ *o, int n);
unsigned char func_0018AB50(OBJ *o, int n);
int func_0018ACD0(OBJ *o, int n);
unsigned char func_0018E400(int n, int pl, unsigned short ch);
unsigned char func_00168D60(OBJ *o, unsigned short b);
unsigned short func_00168470(OBJ *o, unsigned short m);
unsigned short *func_0018DE30(int ch, int n);
unsigned short func_0018AD40(unsigned int pl);
extern SPEC D_00362AF0[];
extern SPEC D_00361F50[];
extern SPEC D_00362040[];
extern SPEC *D_00362CD0[];
extern int D_00362D10[];
extern SPEC *D_00362CD0_2[];
extern int D_00362D10_2[];
extern SPEC D_00362A30[];
extern SPEC D_00362970[];
extern SPEC D_003628C0[];
extern SPEC D_00362B90[];
extern SPEC D_00362BC0[];
extern SPEC D_00362C40[];
extern SPEC D_00362B40[];
extern SPEC D_00362B60[];
unsigned char func_0018A630(int pl, int n);
int rand(void);
OBJ *func_0018A010(unsigned int pl);
void func_00173330(int port, unsigned short btn, unsigned short cnt);
extern unsigned short D_00362DD0[];
int func_0016A220(int port, int ch, unsigned short m, unsigned short lv);
int func_0016A3D0(PADREC *p, unsigned short *q, int n);
void func_0017EA30(OBJ *o);
void func_0016ABF0(OBJ *o);
extern SPEC *D_00362D50[][3];
extern int D_00362D90[][3];
void func_0018CC50(unsigned short ch, unsigned char d, unsigned char k, OBJ *o);
void func_001886C0(OBJ *o);
int func_0016A000(OBJ *o);
unsigned short func_00168F40(OBJ *o);
unsigned short func_001690A0(OBJ *o);
unsigned short func_00169210(OBJ *o);
unsigned short func_00169210_2(OBJ *o);
unsigned short func_00169210_3(OBJ *o);
unsigned short func_00169210_4(OBJ *o);
unsigned short func_001696E0(OBJ *o);
unsigned short func_00169210_5(OBJ *o);
OBJ *func_0018A010(unsigned int pl);
void func_001899B0(OBJ *p, short v, short n);
short func_0018BC20(OBJ *o);
#define njAbs(n) ((float)game_fabsf((float)(n)))
int func_00171F40(int port, int which);
void func_001659E0(int n);
extern unsigned short *D_00362FD0[8][2];

/* the file's variables, in the order they have in RAM (8C217500-8C217544) */
unsigned int D_009B47E0[16];
extern unsigned char D_0092F35A;
extern unsigned char D_009E9780;
extern unsigned char D_009CB246;

extern unsigned char D_0092F35B;

extern unsigned char D_009E9720;       /* PRACTICE: the side of the dummy */
extern char D_01DFBED0;
extern unsigned int D_01DFBEE4;
extern unsigned int D_01DFBEDC;

extern unsigned char D_01DFBEDB;

/* check: what the command's flags ask of the fighter */
int func_001655B0(OBJ *o, CMD *c)
{
    int port;
    char b3;
    char b2;
    char b1;
    unsigned char r;

    port = (o->l220 & 12) >> 2;
    r = func_00167E00(o->w234, o->b247, o->w236, *(unsigned short *)&c->w0, o->l248);
    switch (c->b41) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    }
    if (c->w28 & 1 && !(r & 1)) {
        return 0;
    }
    if (c->w28 & 2 && !(r & 2)) {
        return 0;
    }
    if (c->w28 & 4 && !(D_009BA208[1] & 0x20000000) && !D_0092F35A && !(D_009E9780 == 8 && D_009CB246 == 3)
        && teams[(o->l220 & 12) >> 2].b1 != (o->l220 & 48) >> 4 PORT_ONLY(&& !training_leads((o->l220 & 12) >> 2))) {
        return 0;
    }
    if (c->w28 & 8) {
        if (!(o->fl[2] & 0x20000 && o->fl[2] & 0x80000) || !(o->fl[2] & 0x08000000)) {
            return 0;
        }
    }
    if (c->w28 & 16) {
        if (!(o->fl[2] & 0x20000 && !(o->fl[2] & 0x80000) && !(o->fl[2] & 0x100000)
              && !(o->fl[2] & 0x200000)) || !(o->fl[2] & 0x08000000)) {
            return 0;
        }
    }
    if (c->w28 & 32) {
        if (!(o->fl[2] & 0x20000 && o->fl[2] & 0x80000) || o->fl[2] & 0x08000000) {
            return 0;
        }
    }
    if (c->w28 & 64) {
        if (!(o->fl[2] & 0x20000 && !(o->fl[2] & 0x80000) && !(o->fl[2] & 0x100000)
              && !(o->fl[2] & 0x200000)) || o->fl[2] & 0x08000000) {
            return 0;
        }
    }
    if (c->w28 & 128) {
        if (c->b42 & 2) {
            if (!func_00166670(o, c->w0, 1)) {
                return 0;
            }
        } else {
            if (!func_00166670(o, c->w0, 0)) {
                return 0;
            }
        }
    }
    if (c->w28 & 256) {
    }
    if (c->w28 & 512 && !(o->b252 & 32)) {
        return 0;
    }
    if (c->w28 & 1024 && o->b252 & 32) {
        return 0;
    }
    if (c->w28 & 2048 && !(o->l220 & 512)) {
        return 0;
    }
    return 1;
}

short func_00165930(OBJ *o)
{
    int port;
    int x;
    CMDST *q;
    int i;
    int l12;
    int l8;
    int l4;
    short r;

    r = 0;
    x = func_00189EC0(o->l220);
    port = (o->l220 & 12) >> 2;
    for (i = 0; i < 2; i++) {
        q = &o->cmd[i];
    }
    return r;
}

void func_00165950(void)
{
    short i;

    for (i = 0; i < 16; i++) {
        D_009B47E0[i] = 0;
    }
}

/* a 2-bit counter in a table of them: returns it and marks it seen */
int func_001659A0(int n)
{
    int w;
    int s;
    int r;

    w = n >> 4;
    s = (n & 15) << 1;
    r = (D_009B47E0[w] >> s) & 3;
    D_009B47E0[w] |= 1 << s;
    return r;
}

#ifdef NON_MATCHING
/* 0x1659E0, not matching yet */
void func_001659E0(int n)
{
    int w;
    int s;
    int r;

    w = n >> 4;
    s = (n & 15) << 1;
    D_009B47E0[w] |= 2 << s;
    r = (D_009B47E0[w] >> s) & 3;
    return;
}
#endif

/* the move the fighter's input asks for now, -1 if none */
short func_00165A20(OBJ *o)
{
    int r;
    unsigned short b;

    if (o->fl2[1] & 0x08000100) {
        return -1;
    }
    if (o->fl[2] & 1) {
        return -1;
    }
    o->w648 = 0xFFFF;
    b = 0;
    if (o->fl[1] & 8192) {
        b = 1;
    }
    r = -1;
    if (o->b641 & 16) {
        r = func_00165AF0(o, (unsigned char)b + 2);
    }
    if (r == -1) {
        r = func_00165AF0(o, b);
    }
    if (r < 0) {
        r = -1;
    }
    return r;
}

/* the move a fighter's input makes with the commands of one set (sel), -1 if none */
int func_00165AF0(OBJ *o, unsigned char sel)
{
    int port;
    int st;
    int i;
    int r;
    int n;
    unsigned short *tbl;
    unsigned short res;
    CMD c;

    st = 0;
    r = -1;
    port = func_00171AB0(o->l220);
    if (sel <= 1 && !(o->b641 & 48)) {
        for (i = 0; i < 2; i++) {
            if (o->cmd[i].b18 >= 2) {
                func_001681A0(o, i);
            }
        }
    }
    st = func_001664F0(o);
    if ((st & 12) == 8) {
        func_001662C0(o);
    }
    if ((st & 3) == 2) {
        r = 0;
    } else {
        n = func_00171FF0(port, 5, 0);
        for (i = 0; i < n; i++) {
            r = -1;
            tbl = func_00166240(o->w234, sel);
            for (;;) {
                if (*tbl == 0xFFFF) {
                    break;
                } else if (*tbl & 128 >> o->b247) {
                    tbl++;
                    continue;
                }
                func_00165F70(o->w234, *tbl >> 8, &c);
                c.b40 = i;
                c.b42 = sel;
                st = func_00166BC0(o, &c);
                if (D_009E9780 == 7 && st && !D_01DFBED0 && (o->l220 & 12) >> 2 == D_009E9720
                    && teams[D_009E9720].team[teams[D_009E9720].b3].b1 == 29 && c.w4 == 14) {
                    st = 0;
                }
                if (!st) {
                    tbl++;
                    continue;
                }
                func_001680B0(o, &c, sel);
                st = func_001664F0(o);
                switch (st & 12) {
                case 4:
                    tbl++;
                    continue;
                    break;
                case 8:
                    if (!o->w1282) {
                        func_001662C0(o);
                    }
                    break;
                }
                switch (st & 3) {
                case 1:
                    r = -2;
                    break;
                case 2:
                    r = 0;
                    break;
                }
                if (r != -1) {
                    break;
                }
                tbl++;
            }
            if (r != -1) {
                break;
            }
        }
    }
    if (r == 0) {
        if (o->cmd[0].b18 != sel) {
            return -1;
        }
        res = func_00165930(o);
        if (!res) {
            res = o->cmd[0].w10;
        }
        func_00167F60(o);
        func_001662D0(o);
        o->b1000 = o->cmd[0].b20;
        if (o->cmd[0].l4 & 1) {
            func_00171810(port, 2);
        }
        func_00171810(port, 4);
        func_001681A0(o, 0);
        func_001681A0(o, 1);
        if (D_009E9780 == 7 && (D_01DFBEE4 & 0x80000000) && (unsigned char)o->cmd[0].b24 == 151) {
            D_01DFBEDC |= 0x80000000;
        }
        return res;
    }
    if (!func_00166BA0(o)) {
        for (i = 0; i < 2; i++) {
            if (o->cmd[i].b18 <= 1) {
                if (o->cmd[i].b19) {
                    o->cmd[i].b19--;
                }
                if (!o->cmd[i].b19) {
                    func_001681A0(o, i);
                }
                if (o->cmd[i].w8 != o->w236) {
                    func_001681A0(o, i);
                }
            }
        }
    }
    return r;
}

/* reads command idx of a character into c; returns how many there are, 0 past the end */
int func_00165F70(unsigned short ch, int idx, CMD *c)
{
    unsigned short *p;
    unsigned short v;
    unsigned short v8;
    unsigned short *q;
    unsigned short n;

    p = func_0018DDA0(ch, 4);
    n = *p++;
    if (n > idx) {
        p += idx * 11;
        c->w14 = 0;
        v8 = *p++;
        v = *p++;
        c->w4 = (unsigned char)v;
        v = *p++;
        c->w10 = (unsigned char)(v >> 8);
        c->b36 = (v >> 4) & 15;
        c->w12 = (v >> 2) & 3;
        c->b33 = v & 3;
        v = *p++;
        if (v & 16384) {
            c->w14 |= 256;
        }
        c->b34[0] = (v >> 5) & 31;
        if (v & 8192) {
            c->b34[0] |= 128;
        }
        if (v & 2048) {
            c->b34[0] |= 64;
        }
        c->b34[1] = (v >> 0) & 31;
        if (v & 4096) {
            c->b34[1] |= 128;
        }
        if (v & 1024) {
            c->b34[1] |= 64;
        }
        v = *p++;
        c->b30[0] = v >> 8;
        c->w14 |= (unsigned char)v;
        v = *p++;
        c->w8 = v & 0x3F00;
        c->w6 = (v & 63) << 8 | c->w8;
        v = *p++;
        c->w18 = v & 8191;
        c->b32 = (v >> 13) & 7;
        v = *p++;
        c->b38 = (v >> 12) & 3;
        c->b39 = v >> 8;
        c->w20 = (unsigned char)v << 1;
        v = *p++;
        c->w24 = (unsigned char)(v >> 8) << 1;
        c->w22 = (unsigned char)v << 1;
        c->b40 = 0;
        v = *p++;
        c->b41 = (v >> 12) & 15;
        c->w28 = v & 4095;
        v = *p++;
        c->b31 = v >> 8;
        if (v & 128) {
            c->w14 |= 512;
        }
        c->b37 = v & 31;
        if (c->b37 & 16) {
            c->b37 |= 240;
        }
        switch (c->b33) {
        case 0:
        case 2:
            c->w0 = v8;
            c->w2 = 0xFFFF;
            break;
        case 1:
        case 3:
            c->w2 = v8;
            q = func_0018E360(ch, 1, c->w2);
            if (q) {
                v = *q;
                c->w0 = func_0018D850(ch, 1, (unsigned char)(v >> 8) - 1);
            } else {
                c->w0 = 0;
            }
            break;
        }
        return n;
    }
    return 0;
}

/* the command list of a set */
unsigned short *func_00166240(unsigned short ch, unsigned char sel)
{
    unsigned short *p;

    switch (sel) {
    case 0:
        p = func_0018DDA0(ch, 0);
        break;
    case 1:
        p = func_0018DDA0(ch, 1);
        break;
    case 2:
        p = func_0018DDA0(ch, 2);
        break;
    case 3:
        p = func_0018DDA0(ch, 3);
        break;
    }
    return p;
}

void func_001662C0(OBJ *o)
{
    o->w648 = o->cmd[1].w12;
    func_001681A0(o, 1);
}

/* takes a started move's cost off the two gauges */
int func_001662D0(OBJ *o)
{
    float f;
    unsigned char r;
    short d;

    r = 0;
    d = 0;
    if (o->cmd[0].b18 <= 1) {
        r = func_00167E00(o->w234, o->b247, o->w236, o->cmd[0].w10, o->l248);
        if (r & 1) {
            d = 0;
        } else if (r & 2) {
            d = 0;
        } else if (r & 4) {
            d = 0;
        }
    }
    if (o->cmd[0].b16[0] & 128) {
        d += 560;
    } else if (o->cmd[0].b16[0] & 64) {
        f = ((o->cmd[0].b16[0] >> 2) & 7) + (float)(o->cmd[0].b16[0] & 3) / 4.0f;
        d += f * 112.0f;
    }
    o->gauge[0][0] -= d;
    d = 0;
    if (o->cmd[0].b18 <= 1) {
        r = func_00167E00(o->w234, o->b247, o->w236, o->cmd[0].w10, o->l248);
        if (r & 1) {
            d = 112;
        } else if (r & 2) {
            d = 112;
        } else if (r & 4) {
            d = 0;
        }
    }
    if (o->cmd[0].b16[1] & 128) {
        d += 448;
    } else if (o->cmd[0].b16[1] & 64) {
        f = ((o->cmd[0].b16[1] >> 2) & 7) + (float)(o->cmd[0].b16[1] & 3) / 4.0f;
        d += f * 112.0f;
    }
    o->gauge[1][0] -= d;
    return 0;
}

/* how the two commands being entered stand: bits 0-1 the first (1 done, 2 not), 2-3 the second */
int func_001664F0(OBJ *o)
{
    int r;
    int x;

    r = 0;
    x = 0;
    if (o->cmd[0].b19) {
        x = func_00166560(o, 0);
        if (x) {
            r |= 1;
        } else {
            r |= 2;
        }
    } else {
    }
    if (o->cmd[1].b19) {
        x = func_00166560(o, 1);
        if (x) {
            r |= 4;
        } else {
            r |= 8;
        }
    } else {
    }
    return r;
}

int func_00166560(OBJ *o, int k)
{
    int r;
    unsigned short t;

    r = 0;
    r |= func_001667F0(o, o->cmd[k].w10, o->cmd[k].w14, o->cmd[k].b18);
    r |= func_00166BA0(o);
    if (!func_00164C60(o, o->cmd[k].w10, 1)) {
        r |= 1;
    }
    if (o->w1278) {
        r |= 1;
    }
    t = func_0018ADE0(o->l220);
    if (t & 32 && !(t & 4)) {
        r |= 1;
    }
    if (t & 8192 && !(t & 1024)) {
        r |= 1;
    }
    if (t & 512 && D_009BDA70 & 3) {
        r |= 1;
    }
    return r;
}

/* whether move m may be done now */
int func_00166670(OBJ *o, unsigned short m, unsigned char f)
{
    unsigned char k;

    k = func_00164B90(o->w234, o->b247, m) & 240;
    if (f & 1) {
        if (o->b641 & 32) {
            return 1;
        }
    } else {
        switch (k) {
        case 0:
            if (o->b642 & 1) {
                return 1;
            }
            break;
        case 16:
            if (o->b642 & 2) {
                return 1;
            }
            break;
        case 32:
            if (o->b642 & 4) {
                return 1;
            }
            break;
        case 48:
            if (o->b642 & 8) {
                return 1;
            }
            break;
        case 64:
            if (o->b642 & 16) {
                return 1;
            }
            break;
        case 80:
            if (o->b642 & 32) {
                return 1;
            }
            break;
        case 96:
            if (o->b642 & 64) {
                return 1;
            }
            break;
        case 112:
            if (o->b642 & 128) {
                return 1;
            }
            break;
        default:
            break;
        }
    }
    return 0;
}

extern unsigned char D_01DFBF14;
int func_001667F0(OBJ *o, unsigned short m, unsigned short w, unsigned char f)
{
    unsigned char k;

    k = func_00164B90(o->w234, o->b247, m) & 240;
    if (D_009E9780 == 7 && ((o->l220 & 12) >> 2) == D_009E9720) {
        o->fl2[1] |= D_01DFBF14;
        if (D_01DFBEDB) {
            o->fl2[1] &= ~1;
        }
    }
    switch (k) {
    case 0:
        if (o->fl2[1] & 1) {
            if (D_009E9780 == 7 && D_01DFBEDB == 0) {
                if (m == 0 || m == 4 || m == 6) {
                    break;
                }
                return 1;
            }
            return 1;
        }
        break;
    case 16:
        if (o->fl2[1] & 2) {
            return 1;
        }
        break;
    case 32:
        if (o->fl2[1] & 4) {
            if (D_009E9780 == 7 && D_01DFBEDB == 0 && D_01DFBED0 == 1 && ((unsigned char *)o)[0x3DF]) {
                if (m == 0xB0 || m == 0x5E || m == 0xB1 || m == 0x61) {
                    break;
                }
                return 1;
            }
            return 1;
        }
        break;
    case 48:
        if (o->fl2[1] & 8) {
            return 1;
        }
        break;
    case 64:
        if (o->fl2[1] & 16) {
            return 1;
        }
        break;
    case 80:
        if (o->fl2[1] & 32) {
            return 1;
        }
        break;
    case 96:
        if (o->fl2[1] & 64) {
            return 1;
        }
        break;
    }
    if (f & 2) {
        if (o->b641 & 32) {
            return 0;
        }
    } else {
        if (w & 30720) {
            switch (k) {
        case 0:
                if (o->b642 & 1) {
                    return 0;
                }
                break;
            case 16:
                if (o->b642 & 2) {
                    return 0;
                }
                break;
            case 32:
                if (o->b642 & 4) {
                    return 0;
                }
                break;
            case 48:
                if (o->b642 & 8) {
                    return 0;
                }
                break;
            case 64:
                if (o->b642 & 16) {
                    return 0;
                }
                break;
            case 80:
                if (o->b642 & 32) {
                    return 0;
                }
                break;
            case 96:
                if (o->b642 & 64) {
                    return 0;
                }
                break;
            case 112:
                if (o->b642 & 128) {
                    return 0;
                }
                break;
            }
        } else {
            return 0;
        }
    }
    return 1;
}

int func_00166BA0(OBJ *o)
{
    if (o->fl[2] & 0x08000000) {
        return 1;
    }
    return 0;
}

/* runs every check on command c: 1 if all pass */
int func_00166BC0(OBJ *o, CMD *c)
{
    int i;
    int r;

    for (i = 0; i < g_8C110EF0; i++) {
        r = D_00362CA0[i](o, c);
        if (!r) {
            return 0;
        }
    }
    return 1;
}

/* check: the buttons of the command */
int func_00166C40(OBJ *o, CMD *c)
{
    unsigned short m;
    int port;

    port = func_00171AB0(o->l220);
    if (c->w28 & 256 && c->b40) {
        return 0;
    }
    switch (c->w12) {
    case 0:
        m = func_00171FF0(port, 2, c->b40) & 0x3F00;
        break;
    case 1:
        m = func_00171FF0(port, 3, c->b40) & 0x3F00;
        break;
    case 2:
        m = func_00171FF0(port, 1, c->b40) & 0x3F00;
        break;
    case 3:
        m = ~func_00171FF0(port, 1, c->b40) & 0x3F00;
        break;
    }
    return func_001735D0(m, c->w8, c->w6, c->w14 & 2);
}

/* check: the motion of the command, or a button held so long */
int func_00166D60(OBJ *o, CMD *c)
{
    int r;
    int port;

    port = func_00171AB0(o->l220);
    if (c->b36) {
        if (c->w14 & 2) {
            r = func_001682E0(port, c->w8, c->b36, 1);
        } else {
            r = func_001682E0(port, c->w8, c->b36, 0);
        }
        return r;
    }
    if (c->w18) {
        if (c->w14 & 2) {
            r = func_00173650(port, c->w8, c->w18, 1);
        } else {
            r = func_00173650(port, c->w8, c->w18, 0);
        }
        return r;
    }
    return 1;
}

/* check: the direction of the command (held, or a motion) */
int func_00166E20(OBJ *o, CMD *c)
{
    int port;
    int l4;
    int f;

    f = 0;
    port = func_00171AB0(o->l220);
    if (c->w4 < 35) {
        if (c->w14 & 256) {
            f = 1;
        }
        if (func_00166EB0(port, c->w10, f)) {
            return 1;
        }
        return 0;
    } else {
        return func_00167020(port, c->w4 - 35, c->w10);
    }
    return 0;
}

/* whether the stick of a port is in direction d (pressed now if f) */
int func_00166EB0(int port, unsigned char d, int f)
{
    unsigned short x;
    unsigned short tbl[16] = {
        0x01, 0x20, 0x08, 0x80, 0x02, 0x40, 0x04, 0x10,
        0x31, 0x29, 0xA8, 0x8A, 0xC2, 0x46, 0x54, 0x15,
    };
    unsigned short dirs[16] = {
        0x00, 0x01, 0x02, 0x00, 0x04, 0x10, 0x40, 0x00,
        0x08, 0x20, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    if (f) {
        x = (unsigned char)func_00171B30(port, 2);
    } else {
        x = (unsigned char)func_00171B30(port, 1);
    }
    if (d == 0) {
        return 1;
    }
    if (d == 1) {
        if (x == 0) {
            return 1;
        }
    } else if (d <= 17) {
        if (dirs[x & 15] & tbl[d - 2]) {
            return 1;
        }
    } else if (d == 18) {
        if (x) {
            return 1;
        }
    } else {
        if (dirs[x & 15] & ~tbl[d - 19]) {
            return 1;
        }
    }
    return 0;
}

/* whether motion k of the character was entered on a port, ending in direction n */
int func_00167020(int port, unsigned char k, unsigned char n)
{
    unsigned short *q;
    unsigned short *p;
    unsigned short half;
    PADREC *pr;
    int idx;
    int i;
    unsigned short w;
    int rem;
    unsigned short want;
    unsigned short tbl[16] = {0x01, 0x20, 0x08, 0x80, 0x02, 0x40, 0x04, 0x10,
                              0x31, 0x29, 0xA8, 0x8A, 0xC2, 0x46, 0x54, 0x15};
    if (n == 0) {
        return 1;
    }
    if (n == 1) {
        want = 0;
    } else if (n < 18) {
        want = tbl[n - 2];
    } else if (n == 18) {
        want = 255;
    } else {
        want = (unsigned char)(~tbl[n - 19]);
    }
    p = func_0018D700();
    if (!p) {
        return 0;
    }
    w = *p;
    if (w <= k) {
        return 0;
    }
    half = p[1 + k] / 2;
    q = p + half;
    pr = &D_009B48C0[port];
    w = *(q++);
    w = *q;
    for (rem = w & 31, i = 0;;) {
        if (i) {
            rem -= pr->rec[idx].x;
            if (rem < 0) {
                return 0;
            }
        }
        idx = ((pr->n - i) + 64) % 64;
        w = pr->rec[idx].y;
        w = (unsigned char)func_00168280(w);
        if ((want == 0) && (w == want)) {
            return 1;
        }
        if (w & want) {
            return 1;
        }
        if (w != 0) {
            return 0;
        }
        i++;
        if (i >= 64) {
            return 0;
        }
    }
}

/* check: the direction of the command, as func_00166E20 (the result is left in r0) */
int func_00167220(OBJ *o, CMD *c)
{
    int l16;
    int port;
    int l8;
    int x;
    int r;

    x = 0;
    port = func_00171AB0(o->l220);
    r = func_00167260(port, c->w4, c->w14);
    PORT_ONLY(return r;)
    return;
}

int func_00167260(int port, unsigned short d, unsigned short fl)
{
    int f;
    int k;

    f = 0;
    if (d < 35) {
        if (fl & 256) {
            f = 1;
        }
        if (func_00166EB0(port, d, f)) {
            return 1;
        }
        return 0;
    } else {
        k = d - 35;
        if (func_001672C0(port, k)) {
            return 1;
        }
        return 0;
    }
}

/* whether motion k (of the shared motions) was entered on a port */
int func_001672C0(int port, int k)
{
    unsigned short *q;
    unsigned short *p;
    unsigned short half;
    PADREC *pr;
    unsigned short cnt;
    int r;

    p = func_0018D700();
    if (!p) {
        return 0;
    }
    cnt = *p;
    if (cnt <= k) {
        return 0;
    }
    r = func_001659A0(k);
    if (r & 1) {
        return r & 2;
    }
    half = *(p + k + 1) / 2;
    q = p + half;
    pr = &D_009B48C0[port];
    if (func_00167380(port, q, 0, 0)) {
        func_001659E0(k);
        return 1;
    }
    return 0;
}

/* matches a motion against a port's record, from start frames back; returns how far back it
 * reached, 0 if it does not match */
int func_00167380(int port, unsigned short *tbl, int start, int nested)
{
    int i;
    int l60;
    int l56;
    int f52;
    int rem;
    unsigned short a46;
    unsigned short a44;
    int x40;
    int found;
    int idx;
    int pos;
    unsigned short n;
    unsigned short n2;
    unsigned short *p20;
    unsigned short d;
    short s16;
    unsigned short w;
    unsigned char used;
    char c12;
    unsigned short *p8;
    PADREC *pr;
    int r;

    pos = 0;
    used = 0;
    pr = &D_009B48C0[port];
    n = *tbl++;
    n2 = n;
    for (i = 0; i < n; i++) {
        w = *tbl;
        f52 = w & 16384;
        rem = w & 31;
        x40 = (w & 4064) >> 5;
        if (f52) {
            p20 = tbl;
        }
        tbl++;
        a46 = *tbl++;
        a44 = *tbl++;
        if (!f52) {
            found = 0;
            while (1) {
                if (pos && !found) {
                    rem -= pr->rec[idx].x;
                    if (rem < 0) {
                        return 0;
                    }
                }
                idx = (pr->n - (pos + start) + 64) % 64;
                d = pr->rec[idx].y;
                d = func_00168280(d);
                d = d & a46;
                if (a44 == 0 && d == a44) {
                    x40 -= pr->rec[idx].x;
                    found = 1;
                } else if (d & a44) {
                    x40 -= pr->rec[idx].x;
                    found = 1;
                } else if (found) {
                    return 0;
                }
                pos++;
                if (found == 1 && x40 <= 0) {
                    break;
                }
                if (pos + start >= 64) {
                    return 0;
                }
            }
        } else {
            if (nested) {
                return 0;
            }
            if (used) {
                r = func_00167380(port, p8, pos, 1);
                if (!r) {
                    return 0;
                }
            } else {
                p8 = func_00167670(func_00168280((unsigned char)func_00171F40(port, 0)), 0);
                r = func_00167380(port, p8, pos, 1);
                if (!r) {
                    p8 = func_00167670(func_00168280((unsigned char)func_00171F40(port, 0)), 1);
                    r = func_00167380(port, p8, pos, 1);
                    if (!r) {
                        return 0;
                    }
                }
                used = 1;
                pos += r;
            }
        }
    }
    return pos;
}

/* the motion table for a direction (the way back, f) */
unsigned short *func_00167670(unsigned short dir, unsigned char f)
{
    switch (dir) {
    case 1:
        return D_00362FD0[0][f];
    case 2:
        return D_00362FD0[3][f];
    case 4:
        return D_00362FD0[6][f];
    case 8:
        return D_00362FD0[7][f];
    case 16:
        return D_00362FD0[1][f];
    case 32:
        return D_00362FD0[2][f];
    case 64:
        return D_00362FD0[4][f];
    case 128:
        return D_00362FD0[5][f];
    default:
        return D_00362FD0[0][f];
    }
}

/* check: whether the move may be done now (and keeps what it found) */
int func_001677C0(OBJ *o, CMD *c)
{
    c->w26 = func_00164C60(o, c->w0, 0);
    if (c->w26) {
        return 1;
    }
    return 0;
}

/* check: whether both gauges hold what the move costs */
int func_00167800(OBJ *o, CMD *c)
{
    int port;
    int l16;
    int ok;
    short g10;
    short g8;
    unsigned char r;
    long d;

    ok = 0;
    r = 0;
    d = 0;
    port = (o->l220 & 12) >> 2;
    g8 = func_0018CC20(port, 0);
    g10 = func_0018CC20(port, 1);
    if (c->b42 <= 1) {
        r = func_00167E00((short)o->w234, (unsigned short)o->b247, (short)o->w236, c->w0, o->l248);
        if (r & 1) {
            d = 0;
        } else if (r & 2) {
            d = 0;
        } else if (r & 4) {
            d = 0;
        }
    }
    d += ((c->b34[0] >> 2) & 7) * 112;
    d += (c->b34[0] & 3) * 112 / 4;
    if (g8 >= d) {
        ok++;
    }
    d = 0;
    if (c->b42 <= 1) {
        r = func_00167E00((short)o->w234, o->b247, o->w236, *(unsigned short *)&c->w0, o->l248);
        if (r & 1) {
            d = 112;
        } else if (r & 2) {
            d = 112;
        } else if (r & 4) {
            d = 0;
        }
    }
    d += ((c->b34[1] >> 2) & 7) * 112;
    d += (c->b34[1] & 3) * 112 / 4;
    if (g10 >= d) {
        ok++;
    }
    if (ok == 2) {
        return 1;
    }
    return 0;
}

/* check: what the fighter holds (b1001) against the command's two masks */
int func_00167A00(OBJ *o, CMD *c)
{
    if (c->b30[0]) {
        if (c->w14 & 128) {
            if ((o->b1001 & c->b30[0]) == c->b30[0]) {
                return 0;
            }
        } else {
            if (o->b1001 & c->b30[0]) {
                return 0;
            }
        }
    }
    if (c->b31) {
        if (c->w14 & 512) {
            if ((o->b1001 & c->b31) != c->b31) {
                return 0;
            }
        } else {
            if (!(o->b1001 & c->b31)) {
                return 0;
            }
        }
    }
    return 1;
}

/* check: the state of the fighter and of the opponent */
int func_00167AB0(OBJ *o, CMD *c)
{
    OBJ *p;

    p = func_0018A010(o->l220);
    if (c->w14 & 64 && !(o->fl[1] & 2)) {
        return 0;
    }
    if (c->w14 & 32 && !func_0018BC20(o)) {
        return 0;
    }
    if (c->w14 & 16 && !(p->fl[2] & 16)) {
        return 0;
    }
    if (c->w14 & 8 && !(p->fl[2] & 8)) {
        return 0;
    }
    if (c->w14 & 4 && !(p->fl[2] & 512)) {
        return 0;
    }
    return 1;
}

/* check: the opponent standing or crouching */
int func_00167BB0(OBJ *o, CMD *c)
{
    OBJ *p;
    int r;

    r = 0;
    p = func_0018A010(o->l220);
    switch (c->b38) {
    case 0:
        if (!(p->fl[1] & 8192)) {
            r = 1;
        }
        break;
    case 1:
        if (p->fl[1] & 8192) {
            r = 1;
        }
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}

/* check: the distance to the opponent and the heights of both */
int func_00167C40(OBJ *o, CMD *c)
{
    OBJ *p;
    short dist;
    int r;

    r = 0;
    p = func_0018A010(o->l220);
    if (c->w24) {
        dist = njAbs(p->w0 - o->w0);
        if (c->b39 & 8) {
            if (dist >= c->w24) {
                r |= 1;
            }
        } else {
            if (dist <= c->w24) {
                r |= 1;
            }
        }
    } else {
        r |= 1;
    }
    if (c->w20) {
        dist = 672 - c->w20;
        if (c->b39 & 1) {
            if (o->w2 <= dist) {
                r |= 2;
            }
        } else {
            if (o->w2 >= dist) {
                r |= 2;
            }
        }
    } else {
        r |= 2;
    }
    if (c->w22) {
        dist = 672 - c->w22;
        if (c->b39 & 4) {
            if (p->w2 <= dist) {
                r |= 4;
            }
        } else {
            if (p->w2 >= dist) {
                r |= 4;
            }
        }
    } else {
        r |= 4;
    }
    if (r ^ 7) {
        return 0;
    }
    return 1;
}

int func_00167DF0(OBJ *o, CMD *c)
{
    return 1;
}

/* what a move does with the move the fighter is in: 1 or 2 a cancel, 4 a chain */
unsigned char func_00167E00(unsigned short ch, unsigned char side, unsigned short act, unsigned short w, int l)
{
    unsigned short k1;
    unsigned short k2;
    short s6;
    unsigned char r;
    int l0;

    r = 0;
    k1 = func_00164B90(ch, side, act) & 240;
    k2 = func_00164B90(ch, side, w) & 240;
    switch (k1) {
    case 0:
        break;
    case 16:
    case 32:
    case 48:
        break;
    case 64:
        switch (k2) {
        case 64:
            if (l & 16 || l & 0x00800000) {
                r = 4;
            }
            break;
        case 80:
        case 96:
            r = 1;
            break;
        }
        break;
    case 80:
        switch (k2) {
        case 80:
            r = 1;
            break;
        case 96:
            r = 2;
            break;
        }
        break;
    case 96:
        switch (k2) {
        case 80:
            r = 1;
            break;
        case 96:
            r = 2;
            break;
        }
        break;
    default:
        break;
    }
    return r;
}

/* a move starts: its voice and the cancel it made */
void func_00167F60(OBJ *o)
{
    int l12;
    unsigned short m;
    short s8;
    int port;
    unsigned char r;

    r = 0;
    port = (o->l220 & 12) >> 2;
    m = o->cmd[0].w10;
    if (o->cmd[0].b18 <= 1) {
        if (o->cmd[0].w14 & 384) {
            func_001899B0(o, 1, 8);
        }
        r = func_00167E00(o->w234, o->b247, o->w236, m, o->l248);
        if (r & 1) {
            teams[port].l12 |= 8;
            func_001899B0(o, 3, 8);
        } else if (r & 2) {
            teams[port].l12 |= 16;
            func_001899B0(o, 3, 8);
        } else if (r & 4) {
            func_001899B0(o, 1, 8);
            o->fl2[0] |= 0x80000000;
        }
    }
}

/* starts following command c (set sel) */
void func_001680B0(OBJ *o, CMD *c, unsigned char sel)
{
    int k;
    int l8;
    int l4;
    int l0;

    k = 0;
    switch (c->b33) {
    case 0:
    case 2:
        k = 0;
        break;
    case 1:
    case 3:
        k = 1;
        break;
    }
    o->cmd[k].b16[0] = c->b34[0];
    o->cmd[k].b16[1] = c->b34[1];
    o->cmd[k].b18 = sel;
    o->cmd[k].w10 = *(unsigned short *)&c->w0;
    o->cmd[k].w12 = c->w2;
    o->cmd[k].b19 = 16;
    o->cmd[k].w14 = c->w26;
    o->cmd[k].w22 = c->w8;
    o->cmd[k].b24 = c->w4;
    o->cmd[k].b20 = 1 << c->b32;
    o->cmd[k].l0 = c->w28;
    o->cmd[k].l4 = 0;
    o->cmd[k].w8 = o->w236;
    if (c->w14 & 1) {
        o->cmd[k].l4 |= 1;
    }
}

void func_001681A0(OBJ *o, int k)
{
    o->cmd[k].b16[0] = 0;
    o->cmd[k].b16[1] = 0;
    o->cmd[k].b18 = 0;
    o->cmd[k].b19 = 0;
    o->cmd[k].w14 = 0;
    o->cmd[k].b20 = 0;
    o->cmd[k].l0 = 0;
    o->cmd[k].l4 = 0;
}

/* clears both commands being entered */
void func_001681E0(OBJ *o)
{
    int i;

    o->b1000 = 0;
    o->b1001 = 0;
    for (i = 0; i < 2; i++) {
        o->cmd[i].b16[0] = 0;
        o->cmd[i].b16[1] = 0;
        o->cmd[i].b18 = 0;
        o->cmd[i].b19 = 0;
        o->cmd[i].w14 = 0;
        o->cmd[i].b20 = 0;
        o->cmd[i].l0 = 0;
        o->cmd[i].l4 = 0;
        o->cmd[i].w8 = 0xFFFF;
        o->cmd[i].w10 = 0xFFFF;
        o->cmd[i].w12 = 0;
        o->cmd[i].w22 = 0;
        o->cmd[i].b24 = 0;
    }
}

/* the move being entered becomes m where it is the action now */
void func_00168240(OBJ *o, unsigned short m)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (o->cmd[i].w10 == o->w236) {
            o->cmd[i].w10 = m;
        }
    }
}

/* a pad's buttons with the direction bits turned to the game's */
unsigned short func_00168280(unsigned short d)
{
    unsigned short tbl[16] = {
        0x00, 0x01, 0x02, 0x00, 0x04, 0x10, 0x40, 0x00,
        0x08, 0x20, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    return d = (unsigned char)tbl[d & 15] | (d & 0x3F00);
}

/* whether buttons btn were pressed n times in the last second (all of them if all) */
int func_001682E0(int port, unsigned short btn, int n, int all)
{
    int l28;
    int cnt;
    int lim;
    int per;
    unsigned short x;
    unsigned short d;
    int i;
    int hit;
    int sum;

    cnt = 0;
    lim = 60;
    per = 30;
    x = 0;
    d = 0;
    hit = 0;
    sum = 0;
    lim = per = 60 / n;
    for (i = 0; i < 64; i++) {
        x = func_00171D40(port, 2, i);
        d = func_00168280(x);
        sum += func_00171D40(port, 6, i);
        hit = 0;
        if (all) {
            if ((btn & d) == btn) {
                hit = 1;
            }
        } else {
            if (btn & d) {
                hit = 1;
            }
        }
        if (cnt >= 4) {
            return 1;
        }
        if (hit) {
            lim -= sum;
            if (lim < 0) {
                return 0;
            }
            cnt++;
            lim = per;
            sum = 0;
        }
    }
    return 0;
}

/* a port's buttons pressed now and the direction held */
unsigned short func_00168420(int port)
{
    unsigned short d;

    d = func_00171B30(port, 2) & 0x3F00;
    d |= (unsigned char)func_00171B30(port, 1);
    return d;
}

/* the move m becomes in the fighter's state, 0 if it may not be done */
unsigned short func_00168470(OBJ *o, unsigned short m)
{
    unsigned short r;

    r = func_00164C60(o, m, 0);
    if (r) {
        if (func_001667F0(o, m, r, 0)) {
            return 0;
        }
        return r;
    }
    return 0;
}

/* the first special move of a table the input makes: the move, with its kind in the high
 * half; 0xFFFF if none */
int func_001684E0(OBJ *o, SPEC *tbl, int n, int now)
{
    unsigned short a46;
    unsigned short a44;
    unsigned short a42;
    unsigned short cur;
    unsigned short j;
    unsigned short i;
    unsigned short cnt;
    SPEC *p;
    unsigned short mask;
    short s24;
    short g22;
    short g20;
    unsigned char r19;
    char c18;
    short v16;
    int pl;
    int port;
    int m;
    int res;

    mask = 0;
    r19 = 255;
    v16 = 0;
    pl = (o->l220 & 12) >> 2;
    port = func_00171AB0(o->l220);
    if (o->w1278) {
        return 0xFFFF;
    }
    if (now) {
        cnt = 1;
    } else {
        cnt = func_00171FF0(port, 5, 0);
    }
    if (!(o->fl2[0] & 8192)) {
        o->fl2[0] &= ~0xC00;
    }
    for (j = 0; j < cnt; j++) {
        p = tbl;
        a44 = func_00171FF0(port, 8, j) & 0x3F00;
        a42 = func_00171FF0(port, 2, j) & 0x3F00;
        a44 |= (unsigned char)func_00171FF0(port, 1, j);
        a42 |= (unsigned char)func_00171FF0(port, 1, j);
        for (i = 0; i < n; i++) {
            if (p->l20 & 0x10000) {
                a46 = a44;
            } else {
                a46 = a42;
            }
            if (p->b18) {
                if (!func_00167260(port, p->b18, 0)) {
                    p++;
                    continue;
                }
            } else if (!D_0092F35B && j > 2) {
                p++;
                continue;
            }
            if (p->l20) {
                if (p->l20 & 1 && !func_0018AC80(o)) {
                    p++;
                    continue;
                }
                if (p->l20 & 2 && !func_0018AC80(o)) {
                    p++;
                    continue;
                }
                if (p->l20 & 4 && (r19 = func_0018A7A0(o, 0)) == 255) {
                    p++;
                    continue;
                }
                if (p->l20 & 8 && (r19 = func_0018A7A0(o, 1)) == 255) {
                    p++;
                    continue;
                }
                if (p->l20 & 16 && (r19 = func_0018A8C0(o, 0)) == 255) {
                    p++;
                    continue;
                }
                if (p->l20 & 32 && (r19 = func_0018A8C0(o, 1)) == 255) {
                    p++;
                    continue;
                }
                if (p->l20 & 64 && (r19 = func_0018A9F0(o, 0)) == 255) {
                    p++;
                    continue;
                }
                if (p->l20 & 128 && (r19 = func_0018A9F0(o, 1)) == 255) {
                    p++;
                    continue;
                }
                if (p->l20 & 256 && (r19 = func_0018AB50(o, 0)) == 255) {
                    p++;
                    continue;
                }
                if (p->l20 & 512 && (r19 = func_0018AB50(o, 1)) == 255) {
                    p++;
                    continue;
                }
                if (p->l20 & 1024 && (func_00168D60(o, p->w2) & 0xFF)) {
                    p++;
                    continue;
                }
                if (p->l20 & 2048 && func_00168D60(o, p->w2) != 1) {
                    p++;
                    continue;
                }
                if (p->l20 & 8192 && !func_0018ACD0(o, 0)) {
                    p++;
                    continue;
                }
                if (p->l20 & 16384 && !func_0018ACD0(o, 0)) {
                    p++;
                    continue;
                }
                if (p->l20 & 0x8000 && !func_0018ACD0(o, 0)) {
                    p++;
                    continue;
                }
            }
            g20 = func_0018CC20(pl, 0);
            g22 = func_0018CC20(pl, 1);
            if (g20 >= p->w10) {
                if (g22 >= p->w14) {
                    if ((a46 & p->w2) == p->w2) {
                        if (p->w2) {
                            cur = func_00171FF0(port, 1, j) & 0x3F00;
                            mask = p->w4 | p->w2;
                            if (~mask & cur) {
                                p++;
                                continue;
                            }
                        }
                        if (p->l20 & 0x40000) {
                            m = 1;
                        } else {
                            m = func_00168470(o, p->w0);
                        }
                        if (m) {
                            func_00171810(port, p->b8);
                            o->gauge[0][0] -= p->w12;
                            o->gauge[1][0] -= p->w16;
                            if (p->l20 & 4096) {
                                v16 = func_0018E400(1, o->l220, o->w234);
                            }
                            res = m << 16 | p->w0 + v16;
                            if (p->l20 & 3) {
                                if (p->l20 & 1) {
                                    o->fl2[0] |= 1024;
                                }
                                if (p->l20 & 2) {
                                    o->fl2[0] |= 2048;
                                }
                            } else if (p->l20 & 8192) {
                                o->w922 = o->b1405 + 3;
                                o->w924 = o->b1405 + 3;
                                o->fl2[2] |= 1;
                            } else if (p->l20 & 16384) {
                                o->w922 = o->b1405 + 3;
                                o->w924 = o->b1405 + 3;
                                o->fl2[2] |= 2;
                            } else if (p->l20 & 0x8000) {
                                o->w922 = o->b1405 + 3;
                                o->w924 = o->b1405 + 3;
                                o->fl2[2] |= 4;
                            } else if (p->l20 & 256) {
                                o->w922 = o->b1405 + 3;
                                o->w924 = o->b1405 + 3;
                                o->fl2[2] |= 8;
                            } else if (p->l20 & 512) {
                                o->w922 = o->b1405 + 3;
                                o->w924 = o->b1405 + 3;
                                o->fl2[2] |= 16;
                            } else {
                                o->b1287 = r19;
                                return res;
                            }
                        }
                    }
                }
            }
            p++;
        }
    }
    return 0xFFFF;
}

/* which way the fighter moves: 1 forward, 2 back, 0 not at all */
int func_00168CE0(OBJ *o)
{
    if (o->fl[0] & 0x20000000) {
        return 1;
    } else if (o->fl[0] & 0x40000000) {
        return 2;
    }
    if (o->l24 < 0) {
        return 2;
    } else if (o->l24 > 0) {
        return 1;
    }
    return 0;
}

int func_00168D30(unsigned short b)
{
    if (b & 8) {
        return 1;
    }
    if (b & 4) {
        return 2;
    }
    return 0;
}

/* whether a button's charge is full */
unsigned char func_00168D60(OBJ *o, unsigned short b)
{
    unsigned short v;
    unsigned short *q;
    unsigned char k;

    q = func_0018DE30(o->w234, 5);
    if (b & 256) {
        k = 0;
    } else if (b & 512) {
        k = 1;
    } else if (b & 1024) {
        k = 2;
    } else if (b & 2048) {
        k = 3;
    } else {
        k = 0;
    }
    v = func_0018AD40(o->l220);
    if (v >= q[k] * 2) {
        return 1;
    }
    return 0;
}

/* the throws */
unsigned short func_00168E10(OBJ *o)
{
    short s10;
    unsigned short r;
    int x;
    int l0;

    r = 0xFFFF;
    if (!(o->fl[2] & 1024) && !(o->fl[1] & 2)) {
        x = func_001684E0(o, D_00362AF0, 3, 0);
        r = x;
        if (r != 0xFFFF) {
        }
    }
    return r;
}

unsigned short func_001692F0(OBJ *o);

unsigned short func_00169440(OBJ *o);

unsigned short func_00169590(OBJ *o);

unsigned short func_00169850(OBJ *o);

/* the special moves, by what the fighter is doing */
unsigned short func_00168E60(OBJ *o)
{
    if (o->fl[1] & 8192) {
        return func_00168F40(o);
    } else if (o->fl[0] & 32) {
        return func_001690A0(o);
    } else if (o->fl[0] & 4096) {
        return func_00169210(o);
    } else if (o->fl[0] & 16) {
        return func_001692F0(o);
    } else if (o->fl[0] & 8) {
        return func_00169440(o);
    } else if (o->fl[0] & 4) {
        return func_00169590(o);
    } else if (o->fl[0] & 0x380000) {
        return func_001696E0(o);
    } else {
        return func_00169850(o);
    }
    return 0xFFFF;
}

/* the special moves on the ground, by what the fighter holds */
unsigned short func_00168F40(OBJ *o)
{
    unsigned char k;
    unsigned char d;
    unsigned short r;
    unsigned short b;

    k = 0;
    d = 0;
    r = 0xFFFF;
    if (o->fl[0] & 128) {
        k = 0;
    } else if (o->fl[0] & 256) {
        k = 1;
    } else if (o->fl[0] & 512) {
        k = 2;
    } else if (o->fl[0] & 1024) {
        k = 3;
    } else if (o->fl[0] & 2048) {
        k = 4;
    }
    if (o->l28) {
        d = func_00168CE0(o);
    } else {
        b = func_00168420(func_00171AB0(o->l220));
        d = func_00168D30(b);
    }
    r = func_001684E0(o, D_00362D50[k][d], D_00362D90[k][d], 0);
    if (!o->l28 && !o->l36) {
        if (r != 0xFFFF) {
            func_0018CC50(o->w234, d, k, o);
        }
    }
    return r;
}

unsigned short func_001690A0(OBJ *o)
{
    unsigned short b;
    unsigned short r;
    unsigned char k;
    unsigned char d;

    r = 0xFFFF;
    k = 0;
    d = 0;
    if (o->fl2[0] & 32) {
        return 0xFFFF;
    }
    b = func_00168420(func_00171AB0(o->l220));
    d = func_00168CE0(o);
    func_0016A000(o);
    if (o->fl[0] & 0x380000) {
        o->fl2[0] |= 2;
    }
    if (o->fl2[0] & 2) {
        if (b & 1) {
            k = 3;
        } else if (b & 2) {
            k = 2;
        } else {
            k = 2;
        }
    } else {
        if (b & 1) {
            k = 0;
        } else if (b & 2) {
            k = 0;
        } else {
            k = 1;
        }
    }
    r = func_001684E0(o, D_00362D50[k][d], D_00362D90[k][d], 0);
    if (r != 0xFFFF) {
        func_0018CC50(o->w234, d, k, o);
        func_001886C0(o);
    }
    o->fl2[0] &= ~2;
    return r;
}

unsigned short func_00169210(OBJ *o)
{
    unsigned short b;
    unsigned short r;
    unsigned char d;

    r = 0xFFFF;
    d = 0;
    b = func_00168420(func_00171AB0(o->l220));
    d = func_00168D30(b);
    if (b & 1) {
        r = func_001684E0(o, D_00362CD0[d], D_00362D10[d], 0);
    } else if (b & 2) {
        r = func_001684E0(o, D_00362040, 5, 0);
    } else {
        r = func_001684E0(o, D_00361F50, 10, 0);
    }
    return r;
}

unsigned short func_001696E0(OBJ *o)
{
    unsigned short b;
    unsigned short r;
    unsigned char d;

    r = 0xFFFF;
    d = 0;
    if (o->fl[0] & 0x80000) {
        return r;
    }
    b = func_00168420(func_00171AB0(o->l220));
    if (D_009E9780 == 7 && (o->l220 & 12) >> 2 == D_009E9720) {
        if (D_01DFBEDB) {
            b = 0;
        }
        if ((D_01DFBEE4 & 0x40000000) && (b & 1)) {
            b &= ~1;
        }
    }
    d = func_00168D30(b);
    if ((b & 9) == 9) {
        r = func_001684E0(o, D_00362CD0[d], D_00362D10[d], 0);
    } else if (b & 2) {
        r = func_001684E0(o, D_00362040, 5, 0);
    } else {
        r = func_001684E0(o, D_00361F50, 10, 0);
    }
    return r;
}

void func_001699A0(OBJ *o)
{
    o->fl2[2] &= ~31;
}

/* the moves of a throw or a hold in progress */
unsigned short func_001699C0(OBJ *o)
{
    unsigned short r;

    r = 0xFFFF;
    if (o->fl[2] & 512) {
        if (o->fl[2] & 1024) {
            if (o->b1265 >= 0) {
                r = func_001684E0(o, D_00362A30, 8, 0);
            } else if (o->b1266 >= 0) {
                r = func_001684E0(o, D_00362970, 8, 0);
            } else if (o->b1267 >= 0) {
                r = func_001684E0(o, D_003628C0, 7, 0);
            }
            if (!(o->fl[2] & 0x08000000)) {
                if (o->fl2[2] & 1) {
                    o->w922 = 0;
                    o->w924 = 0;
                    func_001699A0(o);
                    r = 61;
                    if (D_009E9780 == 7 && (o->l220 & 12) >> 2 == D_009E9720) {
                        D_01DFBEDC |= 8;
                    }
                } else if (o->fl2[2] & 2) {
                    o->w922 = 0;
                    o->w924 = 0;
                    func_001699A0(o);
                    r = 62;
                    if (D_009E9780 == 7 && (o->l220 & 12) >> 2 == D_009E9720) {
                        D_01DFBEDC |= 8;
                    }
                } else if (o->fl2[2] & 4) {
                    o->w922 = 0;
                    o->w924 = 0;
                    func_001699A0(o);
                    r = 167;
                    if (D_009E9780 == 7 && (o->l220 & 12) >> 2 == D_009E9720) {
                        D_01DFBEDC |= 4;
                    }
                } else if (o->fl2[2] & 8) {
                    o->w922 = 0;
                    o->w924 = 0;
                    o->b1287 = func_0018A630((o->l220 & 12) >> 2, 0);
                    func_001699A0(o);
                    r = 70;
                    if (D_009E9780 == 7 && (o->l220 & 12) >> 2 == D_009E9720) {
                        D_01DFBEDC |= 2;
                    }
                } else if (o->fl2[2] & 16) {
                    o->w922 = 0;
                    o->w924 = 0;
                    o->b1287 = func_0018A630((o->l220 & 12) >> 2, 1);
                    func_001699A0(o);
                    r = 70;
                    if (D_009E9780 == 7 && (o->l220 & 12) >> 2 == D_009E9720) {
                        D_01DFBEDC |= 2;
                    }
                }
            }
        }
    }
    if (r != 0xFFFF) {
        o->w922 = 0;
        o->w924 = 8;
        func_001899B0(o, 1, 8);
    }
    return r;
}

#ifdef KOFXI_PORT
int dummy_escapes(int side);            /* port/src/dummy.c */
#endif

/* a throw caught by the opponent's command */
unsigned short func_00169CD0(OBJ *o)
{
    int l68;
    OBJ *p;
    CMD c;
    int i;
    int j;
    int r;
    int n;
    int port;

    r = 0;
    port = func_00171AB0(o->l220);
    p = o->p1308;
    if (o->fl[2] & 1) {
        if (p) {
            if (!(o->w932 & 256)) {
                if (p->fl2[0] & 16384) {
                    if (o->b647 & 4 PORT_ONLY(|| dummy_escapes((o->l220 & 12) >> 2))) {
                        func_00171810(port, 4);
                        o->w1292 = 288;
                        p->w1292 = 290;
                        p->w240 = 290;
                        func_0017EA30(o);
                        func_0017EA30(p);
                        func_0016ABF0(p);
                        return 288;
                    }
                    if (!(o->fl2[1] & 0x40000000)) {
                    n = func_00171FF0(port, 5, 0);
                    for (i = 0; i < n; i++) {
                        c.b40 = i;
                        r = 0;
                        for (j = 0; j < 2; j++) {
                            c.w8 = p->cmd[j].w22;
                            c.w6 = p->cmd[j].w22;
                            c.w4 = (unsigned char)p->cmd[j].b24;
                            c.w14 = 2;
                            c.w12 = 0;
                            if (p->cmd[j].w10 != p->w236) {
                                continue;
                            }
                            r = func_00166C40(o, &c);
                            if (!r) {
                                continue;
                            }
                            func_00171810(port, 4);
                            o->w1292 = 288;
                            p->w1292 = 290;
                            p->w240 = 290;
                            func_0017EA30(o);
                            func_0017EA30(p);
                            func_0016ABF0(p);
                            return 288;
                        }
                    }
                    }
                }
            }
        }
    }
    return 0xFFFF;
}

unsigned short func_00169EA0(OBJ *o)
{
    unsigned short r;

    r = 0xFFFF;
    r = func_001684E0(o, D_00362B90, 2, 0);
    if (r != 0xFFFF) {
    }
    return r;
}

unsigned short func_00169ED0(OBJ *o)
{
    unsigned short r;
    unsigned int l;
    unsigned short w;

    r = 0xFFFF;
    if (o->fl[1] & 2) {
        l = func_001684E0(o, D_00362BC0, 5, 0);
        r = l;
        if (r != 0xFFFF) {
            w = l >> 16;
            if (w & ~0x8002) {
                func_001899B0(o, 4, 8);
            }
        }
    }
    return r;
}

unsigned short func_00169F60(OBJ *o)
{
    unsigned short r;

    r = 0xFFFF;
    if (o->fl[2] & 1) {
        r = func_001684E0(o, D_00362C40, 4, 0);
        if (r != 0xFFFF) {
        }
    }
    return r;
}

unsigned short func_00169FA0(OBJ *o)
{
    unsigned short w2;
    unsigned short r;

    r = 0xFFFF;
    return r = func_001684E0(o, D_00362B40, 1, 1);
}

unsigned short func_00169FD0(OBJ *o)
{
    unsigned short w2;
    unsigned short r;

    r = 0xFFFF;
    return r = func_001684E0(o, D_00362B60, 2, 1);
}

int func_0016A000(OBJ *o)
{
    int port;

    port = func_00171AB0(o->l220);
    if (func_001672C0(port, 48)) {
        o->fl2[0] |= 2;
    }
    return -1;
}

/* the computer plays a command: by its buttons, or a random one of them */
void func_0016A050(int port, unsigned short ch, int idx)
{
    CMD c;
    short b[6];
    unsigned short tbl[6] = { 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000 };
    int n;
    int i;
    int r;
    unsigned short m;

    n = 0;
    func_00165F70(ch, idx, &c);
    if (c.b36) {
        func_0016A310(port, c.w4, c.w8, 1);
        func_0016A310(port, c.w4, 0, 1);
        func_0016A310(port, c.w4, c.w8, 1);
        func_0016A310(port, c.w4, 0, 1);
        func_0016A310(port, c.w4, c.w8, 1);
        func_0016A310(port, c.w4, 0, 1);
        func_0016A310(port, c.w4, c.w8, 1);
        func_0016A310(port, c.w4, 0, 1);
        func_0016A310(port, c.w4, c.w8, 1);
    } else {
        if (c.w14 & 2) {
            m = c.w8;
        } else {
            for (i = 0; i < 6; i++) {
                if (c.w8 & tbl[i]) {
                    b[n] = tbl[i];
                    n++;
                }
            }
            r = n * njRandom();
            m = b[r];
        }
        func_0016A220(port, c.w4, m, c.w18 + 1);
    }
}

/* a command that is longer than the input history: play its tail from the motion data */
int func_0016A220(int port, int ch, unsigned short m, unsigned short lv)
{
    unsigned short *p;
    unsigned short n;
    unsigned short h;
    unsigned short *q;

    m &= 0x3F00;
    if (ch < 35) {
        func_0016A310(port, ch, m, lv);
        return 0;
    } else {
        ch -= 35;
        n = *(p = func_0018D700());
        if (n <= ch) {
            return 0;
        }
        h = *(p + ch + 1) / 2;
        q = &p[h];
        func_0016A3D0(&D_009B48C0[port], q, 0);
        func_0016A310(port, 0, m, lv);
        return 0;
    }
}

/* feed one command to a port: the button and the stick direction for it */
int func_0016A310(int port, int ch, unsigned short m, unsigned short lv)
{
    unsigned short v;
    short pad;
    short tbl[32] = {
        1, 9, 8, 10, 2, 6, 4, 5, 1, 9, 8, 10, 2, 6, 4, 5,
        2, 6, 4, 5, 1, 9, 8, 10, 2, 6, 4, 5, 1, 9, 8, 10,
    };

    v = 0;
    if (ch == 0) {
        v = 0;
    } else if (ch == 1) {
        v = 0;
    } else if (ch <= 17) {
        v = tbl[ch - 2];
    } else if (ch == 18) {
        v = 1;
    } else {
        v = tbl[ch - 3];
    }
    m = m & 0x3F00 | v;
    func_00173330(port, m, lv);
    return 1;
}

/* copy a motion's input into a port's history; a jump to another motion follows it */
int func_0016A3D0(PADREC *p, unsigned short *q, int n)
{
    int l40;
    int l36;
    int l32;
    unsigned short w30;
    unsigned short w28;
    int s24;
    int i;
    int s16;
    unsigned short b;
    unsigned short a;
    unsigned short cnt;
    unsigned short w8;
    unsigned short w6;
    unsigned short w4;
    unsigned short w2;
    short w0;

    cnt = *q++;
    i = 0;
    a = p->n + cnt;
    b = p->n2 + cnt;
    for (i = 0; i < cnt; i++) {
        w6 = *q++;
        w2 = w6 & 0x4000;
        w4 = (w6 & 0xFE0) >> 5;
        w30 = *q++;
        w28 = *q++;
        if (!w2) {
            s24 = (a - i + 64) % 64;
            s16 = (b - i + 64) % 64;
            if (w28 & 1) {
                w8 = 1;
            } else if (w28 & 2) {
                w8 = 2;
            } else if (w28 & 4) {
                w8 = 4;
            } else if (w28 & 8) {
                w8 = 8;
            } else if (w28 & 16) {
                w8 = 5;
            } else if (w28 & 32) {
                w8 = 9;
            } else if (w28 & 64) {
                w8 = 6;
            } else if (w28 & 128) {
                w8 = 10;
            } else {
                w8 = 0;
            }
            if (w8 & 240) {
                w8 &= 0xFF0F;
            }
            p->rec[s24].y = w8;
            p->rec[s24].x = w4 + 1;
            p->n = (p->n + 1) % 64;
            p->rec2[s16].y = w8;
            p->rec2[s16].x = w4 + 1;
            p->n2 = (p->n2 + 1) % 64;
        } else {
            if (n) {
                return 0;
            }
            func_0016A3D0(p, D_00362DD0, 1);
        }
    }
    return 1;
}

/* one field of a command: 0 its buttons, 1 its direction, 2 its move */
unsigned short func_0016A650(OBJ *o, unsigned short ch, int idx, int which)
{
    CMD c;

    func_00165F70(ch, idx, &c);
    switch (which) {
    case 1:
        return c.w10;
    case 0:
        return c.w8;
    case 2:
        return c.w0;
    default:
        break;
    }
    return 0;
}

/* the partner repeats the command the opponent is entering */
int func_0016A6B0(OBJ *o)
{
    int port;
    OBJ *p;
    int i;

    p = func_0018A010(o->l220);
    if (!p) {
        return 0;
    }
    port = func_00171AB0(o->l220);
    for (i = 0; i < 2; i++) {
        if (p->cmd[i].w10 != p->w236) {
            continue;
        }
        func_0016A220(port, 4, p->cmd[i].w22, 1);
        break;
    }
}

/* the special-move tables (some for the buttons A B C D E one by one), then the checks a command
 * must pass and the motion data */
SPEC D_00361F50[] = {
    { 88, 0x100, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0x400 },
    { 89, 0x100, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0x800 },
    { 91, 0x200, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0x400 },
    { 92, 0x200, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0x800 },
    { 94, 0x400, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0x400 },
    { 95, 0x400, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0x800 },
    { 97, 0x800, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0x400 },
    { 98, 0x800, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0x800 },
    { 160, 0x1000, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0x400 },
    { 160, 0x1000, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0x800 }
};
SPEC D_00362040[] = {
    { 90, 0x100, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0 },
    { 93, 0x200, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0 },
    { 96, 0x400, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0 },
    { 99, 0x800, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0 },
    { 160, 0x1000, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0 }
};
SPEC D_003620C0[] = {
    { 8, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 8, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 8, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 8, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 8, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC D_00362140[] = {
    { 9, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 9, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 9, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 9, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 9, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC D_003621C0[] = {
    { 10, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 10, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 10, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 10, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 10, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC D_00362240[] = {
    { 100, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 103, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 106, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 109, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 161, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC D_003622C0[] = {
    { 101, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 104, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 107, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 110, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 162, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC D_00362340[] = {
    { 102, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 105, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 108, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 111, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 163, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC D_003623C0[] = {
    { 112, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 115, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 118, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 121, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 164, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC D_00362440[] = {
    { 113, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 116, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 119, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 122, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 165, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC D_003624C0[] = {
    { 114, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 117, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 120, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 123, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 166, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC D_00362540[] = {
    { 124, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 127, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 130, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 133, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 164, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC D_003625C0[] = {
    { 125, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 128, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 131, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 134, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 165, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC D_00362640[] = {
    { 126, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 129, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 132, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 135, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 166, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC D_003626C0[] = {
    { 136, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 139, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 142, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 145, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 161, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC D_00362740[] = {
    { 137, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 140, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 143, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 146, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 162, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC D_003627C0[] = {
    { 138, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 141, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 144, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 147, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 163, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC D_00362840[] = {
    { 101, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 104, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 107, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 110, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 162, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC D_003628C0[] = {
    { 62, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 8, 0x4000 },
    { 62, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 7, 0x4000 },
    { 61, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 1, 0x2000 },
    { 61, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 4, 0x2000 },
    { 61, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 5, 0x2000 },
    { 70, 0x500, 0x500, { 0, 0 }, 4, 0, 0, 224, 224, 0, 0x100 },
    { 70, 0xA00, 0xA00, { 0, 0 }, 4, 0, 0, 224, 224, 0, 0x200 }
};
SPEC D_00362970[] = {
    { 62, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 8, 0x4000 },
    { 62, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 7, 0x4000 },
    { 61, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 1, 0x2000 },
    { 61, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 4, 0x2000 },
    { 61, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 5, 0x2000 },
    { 70, 0x500, 0x500, { 0, 0 }, 4, 0, 0, 224, 224, 0, 0x100 },
    { 70, 0xA00, 0xA00, { 0, 0 }, 4, 0, 0, 224, 224, 0, 0x200 },
    { 167, 0x1000, 0x1000, { 0, 0 }, 4, 112, 112, 0, 0, 0, 0x8000 }
};
SPEC D_00362A30[] = {
    { 62, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 8, 0x4000 },
    { 62, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 7, 0x4000 },
    { 61, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 1, 0x2000 },
    { 61, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 4, 0x2000 },
    { 61, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 5, 0x2000 },
    { 70, 0x500, 0x500, { 0, 0 }, 4, 0, 0, 224, 224, 0, 0x100 },
    { 70, 0xA00, 0xA00, { 0, 0 }, 4, 0, 0, 224, 224, 0, 0x200 },
    { 167, 0x1000, 0x1000, { 0, 0 }, 4, 112, 112, 0, 0, 0, 0x8000 }
};
SPEC D_00362AF0[] = {
    { 171, 0x300, 0x300, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0 },
    { 28, 0x300, 0x300, { 0, 0 }, 4, 0, 0, 0, 0, 8, 0 },
    { 27, 0x300, 0x300, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0 }
};
SPEC D_00362B40[] = { { 270, 0x2000, 0x2000, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0x1000 } };
SPEC D_00362B60[] = {
    { 29, 0, 0, { 0, 0 }, 4, 0, 0, 0, 0, 35, 0 },
    { 35, 0, 0, { 0, 0 }, 4, 0, 0, 0, 0, 36, 0 }
};
SPEC D_00362B90[] = {
    { 66, 0x500, 0x500, { 0, 0 }, 4, 0, 0, 0, 0, 0, 65540 },
    { 66, 0xA00, 0xA00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 65544 }
};
SPEC D_00362BC0[] = {
    { 172, 0x300, 0x300, { 0, 0 }, 4, 0, 0, 112, 112, 0, 0 },
    { 28, 0x300, 0x300, { 0, 0 }, 4, 0, 0, 0, 0, 8, 0x10000 },
    { 27, 0x300, 0x300, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0x10000 },
    { 85, 0x500, 0x500, { 0, 0 }, 4, 0, 0, 112, 112, 0, 16 },
    { 85, 0xA00, 0xA00, { 0, 0 }, 4, 0, 0, 112, 112, 0, 32 }
};
SPEC D_00362C40[] = {
    { 293, 0x300, 0x300, { 0, 0 }, 4, 0, 0, 0, 0, 12, 262145 },
    { 294, 0x300, 0x300, { 0, 0 }, 4, 0, 0, 0, 0, 0, 262146 },
    { 74, 0x500, 0x500, { 0, 0 }, 4, 0, 0, 224, 224, 0, 0x40040 },
    { 74, 0xA00, 0xA00, { 0, 0 }, 4, 0, 0, 224, 224, 0, 0x40080 }
};
int (*D_00362CA0[])(OBJ *o, CMD *c) = {
    func_00166C40, func_00166D60, func_00166E20, func_00167220, func_001677C0, func_00167800, func_00167A00,
    func_00167AB0, func_00167BB0, func_00167C40, func_00167DF0, func_001655B0
};
SPEC *D_00362CD0[] = {
    D_003620C0, D_00362140, D_003621C0, D_003620C0, D_00362140, D_003621C0, D_003620C0,
    D_00362140, D_003621C0
};
int D_00362D10[] = { 5, 5, 5, 5, 5, 5, 5, 5, 5 };
SPEC *D_00362D50[][3] = {
    { D_00362240, D_003622C0, D_00362340 },
    { D_003623C0, D_00362440, D_003624C0 },
    { D_00362540, D_003625C0, D_00362640 },
    { D_003626C0, D_00362740, D_003627C0 },
    { D_00362840, D_00362840, D_00362840 }
};
int D_00362D90[][3] = { { 5, 5, 5 }, { 5, 5, 5 }, { 5, 5, 5 }, { 5, 5, 5 }, { 5, 5, 5 } };
unsigned short D_00362DD0[] = { 4, 8, 255, 1, 8, 255, 4, 8, 255, 2, 8, 255, 8 };
unsigned short D_00362DF0[] = { 4, 8, 255, 16, 8, 255, 64, 8, 255, 128, 8, 255, 32 };
unsigned short D_00362E10[] = { 4, 8, 255, 32, 8, 255, 16, 8, 255, 64, 8, 255, 128 };
unsigned short D_00362E30[] = { 4, 8, 255, 2, 8, 255, 8, 8, 255, 1, 8, 255, 4 };
unsigned short D_00362E50[] = { 4, 8, 255, 64, 8, 255, 128, 8, 255, 32, 8, 255, 16 };
unsigned short D_00362E70[] = { 4, 8, 255, 128, 8, 255, 32, 8, 255, 16, 8, 255, 64 };
unsigned short D_00362E90[] = { 4, 8, 255, 4, 8, 255, 2, 8, 255, 8, 8, 255, 1 };
unsigned short D_00362EB0[] = { 4, 8, 255, 8, 8, 255, 1, 8, 255, 4, 8, 255, 2 };
unsigned short D_00362ED0[] = { 4, 8, 255, 1, 8, 255, 8, 8, 255, 2, 8, 255, 4 };
unsigned short D_00362EF0[] = { 4, 8, 255, 16, 8, 255, 32, 8, 255, 128, 8, 255, 64 };
unsigned short D_00362F10[] = { 4, 8, 255, 32, 8, 255, 128, 8, 255, 64, 8, 255, 16 };
unsigned short D_00362F30[] = { 4, 8, 255, 2, 8, 255, 4, 8, 255, 1, 8, 255, 8 };
unsigned short D_00362F50[] = { 4, 8, 255, 64, 8, 255, 16, 8, 255, 32, 8, 255, 128 };
unsigned short D_00362F70[] = { 4, 8, 255, 128, 8, 255, 64, 8, 255, 16, 8, 255, 32 };
unsigned short D_00362F90[] = { 4, 8, 255, 4, 8, 255, 1, 8, 255, 8, 8, 255, 2 };
unsigned short D_00362FB0[] = { 4, 8, 255, 8, 8, 255, 2, 8, 255, 4, 8, 255, 1 };
unsigned short *D_00362FD0[8][2] = {
    { D_00362DD0, D_00362ED0 }, { D_00362DF0, D_00362EF0 }, { D_00362E10, D_00362F10 },
    { D_00362E30, D_00362F30 }, { D_00362E50, D_00362F50 }, { D_00362E70, D_00362F70 },
    { D_00362E90, D_00362F90 }, { D_00362EB0, D_00362FB0 }
};
