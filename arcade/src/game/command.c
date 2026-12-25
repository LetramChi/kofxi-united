/* command.c - the fighters' commands: reading a move's command from the character data,
 * checking what the fighter is doing allows it, and following the input as it is entered.
 * @base 8C07C854 */
#include "kofxi.h"
#include <mathf.h>

/* a command being entered (28 bytes) */
typedef struct {
    unsigned long l0;           /* 0: what the fighter must be doing (CMD w28) */
    long l4;                    /* 4 */
    unsigned short w8;          /* 8: the action it started from */
    unsigned short w10;         /* 10: the move */
    unsigned short w12;         /* 12 */
    unsigned short w14;         /* 14 */
    unsigned char b16[2];       /* 16: the cost on each gauge */
    unsigned char b18;          /* 18: its level */
    char b19;                   /* 19: frames left */
    char b20;                   /* 20 */
    char pad21[1];
    short w22;                  /* 22 */
    char b24;                   /* 24 */
    char pad25[3];
} CMDST;

/* a command as read from the character data */
typedef struct {
    short w0;                   /* 0: the move */
    unsigned short w2;          /* 2 */
    unsigned short w4;          /* 4: the direction */
    short w6;                   /* 6 */
    unsigned short w8;          /* 8 */
    short w10;                  /* 10 */
    unsigned short w12;         /* 12 */
    unsigned short w14;         /* 14: flags */
    char pad16[2];
    short w18;                  /* 18 */
    short w20;                  /* 20 */
    short w22;                  /* 22 */
    short w24;                  /* 24 */
    short w26;                  /* 26 */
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

#ifdef KOFXI_PORT             /* called before they are defined: SHC gives other code with these */
int training_leads(int side);           /* port/src/training.c */
int f_8C07D114(unsigned short ch, long idx, CMD *c);
int f_8C08111C(long port, long btn, unsigned short a, unsigned short b);
#endif

typedef struct OBJ {
    short w0;                   /* 0: x */
    short w2;                   /* 2: y */
    char unk4[20];
    long l24;                   /* 24: speed x */
    long l28;                   /* 28 */
    char unk32[4];
    long l36;                   /* 36 */
    char unk40[180];
    unsigned long l220;         /* 220: the player: bits 2-3 its port */
    char unk224[10];
    unsigned short w234;        /* 234: the character */
    unsigned short w236;        /* 236: the action */
    char unk238[2];
    short w240;                 /* 240 */
    char unk242[5];
    unsigned char b247;         /* 247 */
    long l248;                  /* 248 */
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
    char b1000;                 /* 1000 */
    unsigned char b1001;        /* 1001 */
    char unk1002[162];
    long fl[3];                 /* 1164: flags */
    long fl2[3];                /* 1176: more flags */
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
    short w4;                   /* 4: other buttons allowed */
    char pad6[2];
    char b8;                    /* 8: how the pad is cleared after */
    short w10;                  /* 10: gauge 1 needed */
    short w12;                  /* 12: gauge 1 taken */
    short w14;                  /* 14: gauge 2 needed */
    short w16;                  /* 16: gauge 2 taken */
    unsigned char b18;          /* 18: the motion */
    long l20;                   /* 20: flags */
} SPEC;

/* the player slots (504 bytes): byte 1 is the member in play */
typedef struct {
    unsigned char b0;
    unsigned char b1;
    char pad2[10];
    unsigned long l12;          /* 12: flags */
    char pad16[488];
} PSLOT;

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

extern PADREC g_8C21408C[];
extern PSLOT g_8C27CBA4[];
extern unsigned long g_8C35AB38[];
extern long g_8C27CB84;
extern long (*g_8C12A440[])(OBJ *o, CMD *c);

/* how many checks g_8C12A440 holds */
const long g_8C110EF0 = 12;

long f_8C07A3E2(long x);
void f_8C07A210(long port, long mode);
unsigned short f_8C07A920(long port, long which, long back);
long f_8C0A36EA(unsigned long pl);
unsigned short f_8C0A42C8(unsigned long pl);
unsigned short *f_8C0BCE94(short ch, long n);
unsigned short *f_8C0BD30E(short ch, long n, short m);
short f_8C0BC848(short ch, long n, long k);
unsigned short f_8C0B6440(OBJ *o, short m, long n);
unsigned char f_8C0B6388(long ch, char side, short m);
unsigned char f_8C07EE94(unsigned short ch, char side, short act, short w, long l);
void f_8C07EFAA(OBJ *o);
void f_8C07F0C4(OBJ *o, CMD *c, unsigned char sel);
void f_8C07F26A(OBJ *o, long k);
long f_8C07CD44(OBJ *o, unsigned char sel);
unsigned short *f_8C07D494(short ch, unsigned char sel);
void f_8C07D51A(OBJ *o);
long f_8C07D548(OBJ *o);
long f_8C07D750(OBJ *o);
long f_8C07D7CC(OBJ *o, long k);
long f_8C07D8EC(OBJ *o, short m, unsigned char f);
long f_8C07DA5A(OBJ *o, short m, unsigned short w, unsigned char f);
long f_8C07DD12(OBJ *o);
long f_8C07DD38(OBJ *o, CMD *c);
long f_8C07BF58(unsigned short a, unsigned short b, unsigned short c, short d);
long f_8C07BFEC(long port, unsigned short btn, unsigned short cnt, char all);
long f_8C07F570(long port, unsigned short btn, long n, long all);
short f_8C07A47E(long port, long which);
unsigned short *f_8C0BC664(void);
long f_8C07E01E(long port, unsigned char d, long f);
long f_8C07E170(long port, unsigned char k, unsigned char n);
long f_8C07E3EC(long port, unsigned short d, unsigned short fl);
long f_8C07E470(long port, long k);
long f_8C07E536(long port, unsigned short *tbl, long start, long nested);
unsigned short *f_8C07E806(unsigned short dir, unsigned char f);
unsigned short f_8C07F4DC(unsigned short d);
short f_8C0A5A50(long port, long n);
unsigned short f_8C07A5BA(long port, long which, long back);
unsigned char f_8C0A4158(OBJ *o);
unsigned char f_8C0A3D98(OBJ *o, long n);
unsigned char f_8C0A3E64(OBJ *o, long n);
unsigned char f_8C0A3F50(OBJ *o, long n);
unsigned char f_8C0A4070(OBJ *o, long n);
long f_8C0A41A2(OBJ *o, long n);
unsigned char f_8C0BD39E(long n, unsigned long pl, short ch);
unsigned char f_8C07FF10(OBJ *o, unsigned short b);
unsigned short f_8C07F6C0(OBJ *o, short m);
unsigned short *f_8C0BCF20(long ch, long n);
unsigned short f_8C0A422E(unsigned long pl);
extern SPEC g_8C12A2A8[];
extern SPEC g_8C129798[];
extern SPEC g_8C129888[];
extern SPEC *g_8C12A470[];
extern long g_8C12A4AC[];
extern SPEC *g_8C12A494[];
extern long g_8C12A4D0[];
extern SPEC g_8C12A1E8[];
extern SPEC g_8C12A128[];
extern SPEC g_8C12A080[];
extern SPEC g_8C12A338[];
extern SPEC g_8C12A368[];
extern SPEC g_8C12A3E0[];
extern SPEC g_8C12A2F0[];
extern SPEC g_8C12A308[];
unsigned char f_8C0A3CAC(long pl, long n);
int rand(void);
OBJ *f_8C0A3836(unsigned long pl);
void f_8C07BC1C(long port, unsigned short btn, unsigned short cnt);
extern unsigned short g_8C12A560[];
long f_8C08104C(long port, long ch, unsigned short m, unsigned short lv);
long f_8C0811F8(PADREC *p, unsigned short *q, long n);
void f_8C0AAF3C(OBJ *o);
void f_8C06E3A8(OBJ *o);
extern SPEC *g_8C12A4E8[][3];
extern long g_8C12A524[][3];
void f_8C0A5A80(short ch, char d, char k, OBJ *o);
void f_8C077F92(OBJ *o);
long f_8C080E40(OBJ *o);
unsigned short f_8C080120(OBJ *o);
unsigned short f_8C08026C(OBJ *o);
unsigned short f_8C0803D8(OBJ *o);
unsigned short f_8C080488(OBJ *o);
unsigned short f_8C080534(OBJ *o);
unsigned short f_8C0805E0(OBJ *o);
unsigned short f_8C080688(OBJ *o);
unsigned short f_8C080764(OBJ *o);
OBJ *f_8C0A3836(unsigned long pl);
void f_8C07914E(OBJ *p, short v, short n);
short f_8C0A4FBC(OBJ *o);
#define njAbs(n) ((float)fabsf((float)(n)))
long f_8C07A834(long port, long which);
void f_8C07CC50(long n);
extern unsigned short *g_8C12A700[8][2];

/* the file's variables, in the order they have in RAM (8C217500-8C217544) */
unsigned long g_8C217500[16];
unsigned long g_8C217540;

/* check: what the command's flags ask of the fighter */
long f_8C07C854(OBJ *o, CMD *c)
{
    long port;
    char b3;
    char b2;
    char b1;
    unsigned char r;

    port = (o->l220 & 12) >> 2;
    r = f_8C07EE94(o->w234, o->b247, o->w236, c->w0, o->l248);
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
    if (c->w28 & 4 && !(g_8C35AB38[1] & 0x20000000)
        && g_8C27CBA4[(o->l220 & 12) >> 2].b1 != (o->l220 & 48) >> 4 PORT_ONLY(&& !training_leads((o->l220 & 12) >> 2))) {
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
            if (!f_8C07D8EC(o, c->w0, 1)) {
                return 0;
            }
        } else {
            if (!f_8C07D8EC(o, c->w0, 0)) {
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
    if (c->w28 & 2048) {
    }
    return 1;
}

short f_8C07CB70(OBJ *o)
{
    long port;
    long x;
    CMDST *q;
    long i;
    long l12;
    long l8;
    long l4;
    short r;

    r = 0;
    x = f_8C0A36EA(o->l220);
    port = (o->l220 & 12) >> 2;
    for (i = 0; i < 2; i++) {
        q = &o->cmd[i];
    }
    return r;
}

void f_8C07CBD8(void)
{
    short i;

    for (i = 0; i < 16; i++) {
        g_8C217500[i] = 0;
    }
}

/* a 2-bit counter in a table of them: returns it and marks it seen */
long f_8C07CC08(long n)
{
    long w;
    long s;
    long r;

    w = n >> 4;
    s = (n & 15) << 1;
    r = (g_8C217500[w] >> s) & 3;
    g_8C217500[w] |= 1 << s;
    return r;
}

void f_8C07CC50(long n)
{
    long w;
    long s;
    long r;

    w = n >> 4;
    s = (n & 15) << 1;
    g_8C217500[w] |= 2 << s;
    r = (g_8C217500[w] >> s) & 3;
    return;
}

/* the move the fighter's input asks for now, -1 if none */
long f_8C07CC98(OBJ *o)
{
    long r;
    char b;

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
        r = f_8C07CD44(o, b + 2);
    }
    if (r == -1) {
        r = f_8C07CD44(o, b);
    }
    if (r < 0) {
        r = -1;
    }
    return r;
}

/* the move a fighter's input makes with the commands of one set (sel), -1 if none */
long f_8C07CD44(OBJ *o, unsigned char sel)
{
    long port;
    long st;
    long i;
    long r;
    long n;
    unsigned short *tbl;
    unsigned short res;
    CMD c;

    st = 0;
    r = -1;
    port = f_8C07A3E2(o->l220);
    if (sel <= 1 && !(o->b641 & 48)) {
        for (i = 0; i < 2; i++) {
            if (o->cmd[i].b18 >= 2) {
                f_8C07F26A(o, i);
            }
        }
    }
    st = f_8C07D750(o);
    if ((st & 12) == 8) {
        f_8C07D51A(o);
    }
    if ((st & 3) == 2) {
        r = 0;
    } else {
        n = f_8C07A920(port, 5, 0);
        for (i = 0; i < n; i++) {
            r = -1;
            tbl = f_8C07D494(o->w234, sel);
            for (;;) {
                if (*tbl == 0xFFFF) {
                    break;
                } else if (*tbl & 128 >> o->b247) {
                    tbl++;
                    continue;
                }
                f_8C07D114(o->w234, *tbl >> 8, &c);
                c.b40 = i;
                c.b42 = sel;
                st = f_8C07DD38(o, &c);
                if (!st) {
                    tbl++;
                    continue;
                }
                f_8C07F0C4(o, &c, sel);
                st = f_8C07D750(o);
                switch (st & 12) {
                case 4:
                    tbl++;
                    continue;
                    break;
                case 8:
                    if (!o->w1282) {
                        f_8C07D51A(o);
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
        res = f_8C07CB70(o);
        if (!res) {
            res = o->cmd[0].w10;
        }
        f_8C07EFAA(o);
        f_8C07D548(o);
        o->b1000 = o->cmd[0].b20;
        if (o->cmd[0].l4 & 1) {
            f_8C07A210(port, 2);
        }
        f_8C07A210(port, 4);
        f_8C07F26A(o, 0);
        f_8C07F26A(o, 1);
        return res;
    }
    if (!f_8C07DD12(o)) {
        for (i = 0; i < 2; i++) {
            if (o->cmd[i].b18 <= 1) {
                if (o->cmd[i].b19) {
                    o->cmd[i].b19--;
                }
                if (!o->cmd[i].b19) {
                    f_8C07F26A(o, i);
                }
                if (o->cmd[i].w8 != o->w236) {
                    f_8C07F26A(o, i);
                }
            }
        }
    }
    return r;
}

/* reads command idx of a character into c; returns how many there are, 0 past the end */
int f_8C07D114(unsigned short ch, long idx, CMD *c)
{
    unsigned short *p;
    unsigned short v;
    unsigned short v8;
    unsigned short *q;
    unsigned short n;

    p = f_8C0BCE94(ch, 4);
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
            q = f_8C0BD30E(ch, 1, c->w2);
            if (q) {
                v = *q;
                c->w0 = f_8C0BC848(ch, 1, (v >> 8) + 255);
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
unsigned short *f_8C07D494(short ch, unsigned char sel)
{
    unsigned short *p;

    switch (sel) {
    case 0:
        p = f_8C0BCE94(ch, 0);
        break;
    case 1:
        p = f_8C0BCE94(ch, 1);
        break;
    case 2:
        p = f_8C0BCE94(ch, 2);
        break;
    case 3:
        p = f_8C0BCE94(ch, 3);
        break;
    }
    return p;
}

void f_8C07D51A(OBJ *o)
{
    o->w648 = o->cmd[1].w12;
    f_8C07F26A(o, 1);
}

/* takes a started move's cost off the two gauges */
long f_8C07D548(OBJ *o)
{
    float f;
    unsigned char r;
    short d;

    r = 0;
    d = 0;
    if (o->cmd[0].b18 <= 1) {
        r = f_8C07EE94(o->w234, o->b247, o->w236, o->cmd[0].w10, o->l248);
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
        r = f_8C07EE94(o->w234, o->b247, o->w236, o->cmd[0].w10, o->l248);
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
long f_8C07D750(OBJ *o)
{
    long r;
    long x;

    r = 0;
    x = 0;
    if (o->cmd[0].b19) {
        x = f_8C07D7CC(o, 0);
        if (x) {
            r |= 1;
        } else {
            r |= 2;
        }
    } else {
    }
    if (o->cmd[1].b19) {
        x = f_8C07D7CC(o, 1);
        if (x) {
            r |= 4;
        } else {
            r |= 8;
        }
    } else {
    }
    return r;
}

long f_8C07D7CC(OBJ *o, long k)
{
    long r;
    unsigned short t;

    r = 0;
    r |= f_8C07DA5A(o, o->cmd[k].w10, o->cmd[k].w14, o->cmd[k].b18);
    r |= f_8C07DD12(o);
    if (!f_8C0B6440(o, o->cmd[k].w10, 1)) {
        r |= 1;
    }
    if (o->w1278) {
        r |= 1;
    }
    t = f_8C0A42C8(o->l220);
    if (t & 32 && !(t & 4)) {
        r |= 1;
    }
    if (t & 8192 && !(t & 1024)) {
        r |= 1;
    }
    if (t & 512 && g_8C27CB84 & 3) {
        r |= 1;
    }
    return r;
}

/* whether move m may be done now */
long f_8C07D8EC(OBJ *o, short m, unsigned char f)
{
    unsigned char k;

    k = f_8C0B6388(o->w234, o->b247, m) & 240;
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

long f_8C07DA5A(OBJ *o, short m, unsigned short w, unsigned char f)
{
    unsigned char k;

    k = f_8C0B6388(o->w234, o->b247, m) & 240;
    switch (k) {
    case 0:
        if (o->fl2[1] & 1) {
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
    default:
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
            default:
                break;
            }
        } else {
            return 0;
        }
    }
    return 1;
}

long f_8C07DCBE(OBJ *o)
{
    if (o->fl[2] & 1) {
        return 1;
    }
    return 0;
}

long f_8C07DCE4(OBJ *o)
{
    if (!o->fl[2] & 1024) {
        return 1;
    }
    return 0;
}

long f_8C07DD12(OBJ *o)
{
    if (o->fl[2] & 0x08000000) {
        return 1;
    }
    return 0;
}

/* runs every check on command c: 1 if all pass */
long f_8C07DD38(OBJ *o, CMD *c)
{
    long i;
    long r;

    for (i = 0; i < g_8C110EF0; i++) {
        r = g_8C12A440[i](o, c);
        if (!r) {
            return 0;
        }
    }
    return 1;
}

/* check: the buttons of the command */
long f_8C07DD9C(OBJ *o, CMD *c)
{
    unsigned short m;
    long port;

    port = f_8C07A3E2(o->l220);
    if (c->w28 & 256 && c->b40) {
        return 0;
    }
    switch (c->w12) {
    case 0:
        m = f_8C07A920(port, 2, c->b40) & 0x3F00;
        break;
    case 1:
        m = f_8C07A920(port, 3, c->b40) & 0x3F00;
        break;
    case 2:
        m = f_8C07A920(port, 1, c->b40) & 0x3F00;
        break;
    case 3:
        m = ~f_8C07A920(port, 1, c->b40) & 0x3F00;
        break;
    }
    return f_8C07BF58(m, c->w8, c->w6, c->w14 & 2);
}

/* check: the motion of the command, or a button held so long */
long f_8C07DEA8(OBJ *o, CMD *c)
{
    long r;
    long port;

    port = f_8C07A3E2(o->l220);
    if (c->b36) {
        if (c->w14 & 2) {
            r = f_8C07F570(port, c->w8, c->b36, 1);
        } else {
            r = f_8C07F570(port, c->w8, c->b36, 0);
        }
        return r;
    }
    if (c->w18) {
        if (c->w14 & 2) {
            r = f_8C07BFEC(port, c->w8, c->w18, 1);
        } else {
            r = f_8C07BFEC(port, c->w8, c->w18, 0);
        }
        return r;
    }
    return 1;
}

/* check: the direction of the command (held, or a motion) */
long f_8C07DF88(OBJ *o, CMD *c)
{
    long port;
    long l4;
    long f;

    f = 0;
    port = f_8C07A3E2(o->l220);
    if (c->w4 < 35) {
        if (c->w14 & 256) {
            f = 1;
        }
        if (f_8C07E01E(port, c->w10, f)) {
            return 1;
        }
        return 0;
    } else {
        return f_8C07E170(port, c->w4 + 221, c->w10);
    }
    return 0;
}

/* whether the stick of a port is in direction d (pressed now if f) */
long f_8C07E01E(long port, unsigned char d, long f)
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
        x = (unsigned char)f_8C07A47E(port, 2);
    } else {
        x = (unsigned char)f_8C07A47E(port, 1);
    }
    if (!d) {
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
long f_8C07E170(long port, unsigned char k, unsigned char n)
{
    unsigned short *q;
    unsigned short *p;
    unsigned short half;
    PADREC *pr;
    unsigned short cnt;
    unsigned short v;
    long idx;
    long i;
    unsigned short w;
    long rem;
    unsigned short want;
    unsigned short dir;
    short tbl[16] = {
        0x01, 0x20, 0x08, 0x80, 0x02, 0x40, 0x04, 0x10,
        0x31, 0x29, 0xA8, 0x8A, 0xC2, 0x46, 0x54, 0x15,
    };

    if (!n) {
        return 1;
    } else if (n == 1) {
        want = 0;
    } else if (n <= 17) {
        want = tbl[n - 2];
    } else if (n == 18) {
        want = 255;
    } else {
        want = (unsigned char)~tbl[n - 19];
    }
    p = f_8C0BC664();
    if (!p) {
        return 0;
    }
    cnt = *p;
    if (cnt <= k) {
        return 0;
    }
    half = p[k + 1] / 2;
    q = p + half;
    pr = &g_8C21408C[port];
    v = *q++;
    w = *q;
    rem = w & 31;
    for (i = 0;;) {
        if (i) {
            rem -= pr->rec[idx].x;
            if (rem < 0) {
                return 0;
            }
        }
        idx = (pr->n - i + 64) % 64;
        dir = pr->rec[idx].y;
        dir = (unsigned char)f_8C07F4DC(dir);
        if (want == 0 && dir == want) {
            return 1;
        } else if (dir & want) {
            return 1;
        } else if (dir) {
            return 0;
        } else {
        }
        i++;
        if (i >= 64) {
            return 0;
        }
    }
}

/* check: the direction of the command, as f_8C07DF88 (the result is left in r0) */
long f_8C07E3A6(OBJ *o, CMD *c)
{
    long l16;
    long port;
    long l8;
    long x;
    long r;

    x = 0;
    port = f_8C07A3E2(o->l220);
    r = f_8C07E3EC(port, c->w4, c->w14);
    PORT_ONLY(return r;)
    return;
}

long f_8C07E3EC(long port, unsigned short d, unsigned short fl)
{
    long f;
    long k;

    f = 0;
    if (d < 35) {
        if (fl & 256) {
            f = 1;
        }
        if (f_8C07E01E(port, d, f)) {
            return 1;
        }
        return 0;
    } else {
        k = d - 35;
        if (f_8C07E470(port, k)) {
            return 1;
        }
        return 0;
    }
}

/* whether motion k (of the shared motions) was entered on a port */
long f_8C07E470(long port, long k)
{
    unsigned short *q;
    unsigned short *p;
    unsigned short half;
    PADREC *pr;
    unsigned short cnt;
    long r;

    p = f_8C0BC664();
    if (!p) {
        return 0;
    }
    cnt = *p;
    if (cnt <= k) {
        return 0;
    }
    r = f_8C07CC08(k);
    if (r & 1) {
        return r & 2;
    }
    half = *(p + k + 1) / 2;
    q = p + half;
    pr = &g_8C21408C[port];
    if (f_8C07E536(port, q, 0, 0)) {
        f_8C07CC50(k);
        return 1;
    }
    return 0;
}

/* matches a motion against a port's record, from start frames back; returns how far back it
 * reached, 0 if it does not match */
long f_8C07E536(long port, unsigned short *tbl, long start, long nested)
{
    long i;
    long l60;
    long l56;
    long f52;
    long rem;
    unsigned short a46;
    unsigned short a44;
    long x40;
    long found;
    long idx;
    long pos;
    unsigned short n;
    unsigned short n2;
    unsigned short *p20;
    unsigned short d;
    short s16;
    unsigned short w;
    char used;
    char c12;
    unsigned short *p8;
    PADREC *pr;
    long r;

    pos = 0;
    used = 0;
    pr = &g_8C21408C[port];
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
                idx = (pr->n - pos - start + 64) % 64;
                d = pr->rec[idx].y;
                d = f_8C07F4DC(d);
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
                if (start + pos >= 64) {
                    return 0;
                }
            }
        } else {
            if (nested) {
                return 0;
            }
            if (used) {
                r = f_8C07E536(port, p8, pos, 1);
                if (!r) {
                    return 0;
                }
            } else {
                p8 = f_8C07E806(f_8C07F4DC((unsigned char)f_8C07A834(port, 0)), 0);
                r = f_8C07E536(port, p8, pos, 1);
                if (!r) {
                    p8 = f_8C07E806(f_8C07F4DC((unsigned char)f_8C07A834(port, 0)), 1);
                    r = f_8C07E536(port, p8, pos, 1);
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
unsigned short *f_8C07E806(unsigned short dir, unsigned char f)
{
    switch (dir) {
    case 1:
        return g_8C12A700[0][f];
    case 2:
        return g_8C12A700[3][f];
    case 4:
        return g_8C12A700[6][f];
    case 8:
        return g_8C12A700[7][f];
    case 16:
        return g_8C12A700[1][f];
    case 32:
        return g_8C12A700[2][f];
    case 64:
        return g_8C12A700[4][f];
    case 128:
        return g_8C12A700[5][f];
    default:
        return g_8C12A700[0][f];
    }
}

/* check: whether the move may be done now (and keeps what it found) */
long f_8C07E8FC(OBJ *o, CMD *c)
{
    c->w26 = f_8C0B6440(o, c->w0, 0);
    if (c->w26) {
        return 1;
    }
    return 0;
}

/* check: whether both gauges hold what the move costs */
long f_8C07E94C(OBJ *o, CMD *c)
{
    long port;
    long l16;
    long ok;
    short g10;
    short g8;
    unsigned char r;
    long d;

    ok = 0;
    r = 0;
    d = 0;
    port = (o->l220 & 12) >> 2;
    g8 = f_8C0A5A50(port, 0);
    g10 = f_8C0A5A50(port, 1);
    if (c->b42 <= 1) {
        r = f_8C07EE94(o->w234, o->b247, o->w236, c->w0, o->l248);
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
        r = f_8C07EE94(o->w234, o->b247, o->w236, c->w0, o->l248);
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
long f_8C07EB0A(OBJ *o, CMD *c)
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
long f_8C07EBE2(OBJ *o, CMD *c)
{
    OBJ *p;

    p = f_8C0A3836(o->l220);
    if (c->w14 & 64 && !(o->fl[1] & 2)) {
        return 0;
    }
    if (c->w14 & 32 && !f_8C0A4FBC(o)) {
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
long f_8C07ECB6(OBJ *o, CMD *c)
{
    OBJ *p;
    long r;

    r = 0;
    p = f_8C0A3836(o->l220);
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
long f_8C07ED36(OBJ *o, CMD *c)
{
    OBJ *p;
    short dist;
    long r;

    r = 0;
    p = f_8C0A3836(o->l220);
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

long f_8C07EE80(OBJ *o, CMD *c)
{
    return 1;
}

/* what a move does with the move the fighter is in: 1 or 2 a cancel, 4 a chain */
unsigned char f_8C07EE94(unsigned short ch, char side, short act, short w, long l)
{
    unsigned short k1;
    unsigned short k2;
    short s6;
    unsigned char r;
    long l0;

    r = 0;
    k1 = f_8C0B6388(ch, side, act) & 240;
    k2 = f_8C0B6388(ch, side, w) & 240;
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
            if (l & 0x00800010) {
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
void f_8C07EFAA(OBJ *o)
{
    long l12;
    short m;
    short s8;
    long port;
    unsigned char r;

    r = 0;
    port = (o->l220 & 12) >> 2;
    m = o->cmd[0].w10;
    if (o->cmd[0].b18 <= 1) {
        if (o->cmd[0].w14 & 384) {
            f_8C07914E(o, 1, 8);
        }
        r = f_8C07EE94(o->w234, o->b247, o->w236, m, o->l248);
        if (r & 1) {
            g_8C27CBA4[port].l12 |= 8;
            f_8C07914E(o, 3, 8);
        } else if (r & 2) {
            g_8C27CBA4[port].l12 |= 16;
            f_8C07914E(o, 3, 8);
        } else if (r & 4) {
            f_8C07914E(o, 1, 8);
            o->fl2[0] |= 0x80000000;
        }
    }
}

/* starts following command c (set sel) */
void f_8C07F0C4(OBJ *o, CMD *c, unsigned char sel)
{
    long k;
    long l8;
    long l4;
    long l0;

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
    o->cmd[k].w10 = c->w0;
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

void f_8C07F26A(OBJ *o, long k)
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
void f_8C07F328(OBJ *o)
{
    long i;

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
void f_8C07F47E(OBJ *o, unsigned short m)
{
    long i;

    for (i = 0; i < 2; i++) {
        if (o->cmd[i].w10 == o->w236) {
            o->cmd[i].w10 = m;
        }
    }
}

/* a pad's buttons with the direction bits turned to the game's */
unsigned short f_8C07F4DC(unsigned short d)
{
    unsigned short tbl[16] = {
        0x00, 0x01, 0x02, 0x00, 0x04, 0x10, 0x40, 0x00,
        0x08, 0x20, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    return d = (unsigned char)tbl[d & 15] | (d & 0x3F00);
}

long f_8C07F530(long port, short m)
{
    PADREC *p;

    p = &g_8C21408C[port];
    if (p->w6 == m) {
        return 1;
    }
    return 0;
}

/* whether buttons btn were pressed n times in the last second (all of them if all) */
long f_8C07F570(long port, unsigned short btn, long n, long all)
{
    long l28;
    long cnt;
    long lim;
    long per;
    short x;
    unsigned short d;
    long i;
    long hit;
    long sum;

    cnt = 0;
    lim = 60;
    per = 30;
    x = 0;
    d = 0;
    hit = 0;
    sum = 0;
    lim = per = 60 / n;
    for (i = 0; i < 64; i++) {
        x = f_8C07A5BA(port, 2, i);
        d = f_8C07F4DC(x);
        sum += f_8C07A5BA(port, 6, i);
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
unsigned short f_8C07F67E(long port)
{
    unsigned short d;

    d = f_8C07A47E(port, 2) & 0x3F00;
    return d |= (unsigned char)f_8C07A47E(port, 1);
}

/* the move m becomes in the fighter's state, 0 if it may not be done */
unsigned short f_8C07F6C0(OBJ *o, short m)
{
    unsigned short r;

    r = f_8C0B6440(o, m, 0);
    if (r) {
        if (f_8C07DA5A(o, m, r, 0)) {
            return 0;
        }
        return r;
    }
    return 0;
}

/* the first special move of a table the input makes: the move, with its kind in the high
 * half; 0xFFFF if none */
long f_8C07F724(OBJ *o, SPEC *tbl, long n, long now)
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
    long pl;
    long port;
    long m;
    long res;

    mask = 0;
    r19 = 255;
    v16 = 0;
    pl = (o->l220 & 12) >> 2;
    port = f_8C07A3E2(o->l220);
    if (o->w1278) {
        return 0xFFFF;
    }
    if (now) {
        cnt = 1;
    } else {
        cnt = f_8C07A920(port, 5, 0);
    }
    if (!(o->fl2[0] & 8192)) {
        o->fl2[0] &= ~0xC00;
    }
    for (j = 0; j < cnt; j++) {
        p = tbl;
        a44 = f_8C07A920(port, 8, j) & 0x3F00;
        a42 = f_8C07A920(port, 2, j) & 0x3F00;
        a44 |= (unsigned char)f_8C07A920(port, 1, j);
        a42 |= (unsigned char)f_8C07A920(port, 1, j);
        for (i = 0; i < n; i++) {
            if (p->l20 & 0x10000) {
                a46 = a44;
            } else {
                a46 = a42;
            }
            if (p->b18 && !f_8C07E3EC(port, p->b18, 0)) {
                p++;
                continue;
            }
            if (p->l20) {
                if (p->l20 & 1 && !f_8C0A4158(o)) {
                    p++;
                    continue;
                }
                if (p->l20 & 2 && !f_8C0A4158(o)) {
                    p++;
                    continue;
                }
                if (p->l20 & 4 && (r19 = f_8C0A3D98(o, 0)) == 255) {
                    p++;
                    continue;
                }
                if (p->l20 & 8 && (r19 = f_8C0A3D98(o, 1)) == 255) {
                    p++;
                    continue;
                }
                if (p->l20 & 16 && (r19 = f_8C0A3E64(o, 0)) == 255) {
                    p++;
                    continue;
                }
                if (p->l20 & 32 && (r19 = f_8C0A3E64(o, 1)) == 255) {
                    p++;
                    continue;
                }
                if (p->l20 & 64 && (r19 = f_8C0A3F50(o, 0)) == 255) {
                    p++;
                    continue;
                }
                if (p->l20 & 128 && (r19 = f_8C0A3F50(o, 1)) == 255) {
                    p++;
                    continue;
                }
                if (p->l20 & 256 && (r19 = f_8C0A4070(o, 0)) == 255) {
                    p++;
                    continue;
                }
                if (p->l20 & 512 && (r19 = f_8C0A4070(o, 1)) == 255) {
                    p++;
                    continue;
                }
                if (p->l20 & 1024 && f_8C07FF10(o, p->w2)) {
                    p++;
                    continue;
                }
                if (p->l20 & 2048 && f_8C07FF10(o, p->w2) != 1) {
                    p++;
                    continue;
                }
                if (p->l20 & 8192 && !f_8C0A41A2(o, 0)) {
                    p++;
                    continue;
                }
                if (p->l20 & 16384 && !f_8C0A41A2(o, 0)) {
                    p++;
                    continue;
                }
                if (p->l20 & 0x8000 && !f_8C0A41A2(o, 0)) {
                    p++;
                    continue;
                }
            }
            g20 = f_8C0A5A50(pl, 0);
            g22 = f_8C0A5A50(pl, 1);
            if (g20 >= p->w10) {
                if (g22 >= p->w14) {
                    if ((a46 & p->w2) == p->w2) {
                        if (p->w2) {
                            cur = f_8C07A920(port, 1, j) & 0x3F00;
                            mask = p->w4 | p->w2;
                            if (~mask & cur) {
                                p++;
                                continue;
                            }
                        }
                        if (p->l20 & 0x40000) {
                            m = 1;
                        } else {
                            m = f_8C07F6C0(o, p->w0);
                        }
                        if (m) {
                            f_8C07A210(port, p->b8);
                            o->gauge[0][0] -= p->w12;
                            o->gauge[1][0] -= p->w16;
                            if (p->l20 & 4096) {
                                v16 = f_8C0BD39E(1, o->l220, o->w234);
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
long f_8C07FE74(OBJ *o)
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

long f_8C07FEDA(unsigned short b)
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
unsigned char f_8C07FF10(OBJ *o, unsigned short b)
{
    unsigned short v;
    unsigned short *q;
    unsigned char k;

    q = f_8C0BCF20(o->w234, 5);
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
    v = f_8C0A422E(o->l220);
    if (v >= q[k] * 2) {
        return 1;
    }
    return 0;
}

/* the throws */
unsigned short f_8C07FFD8(OBJ *o)
{
    short s10;
    unsigned short r;
    long x;
    long l0;

    r = 0xFFFF;
    if (!(o->fl[2] & 1024) && !(o->fl[1] & 2)) {
        x = f_8C07F724(o, g_8C12A2A8, 3, 0);
        r = x;
        if (r != 0xFFFF) {
        }
    }
    return r;
}

/* the special moves, by what the fighter is doing */
unsigned short f_8C080034(OBJ *o)
{
    if (o->fl[1] & 8192) {
        return f_8C080120(o);
    } else if (o->fl[0] & 32) {
        return f_8C08026C(o);
    } else if (o->fl[0] & 4096) {
        return f_8C0803D8(o);
    } else if (o->fl[0] & 16) {
        return f_8C080488(o);
    } else if (o->fl[0] & 8) {
        return f_8C080534(o);
    } else if (o->fl[0] & 4) {
        return f_8C0805E0(o);
    } else if (o->fl[0] & 0x380000) {
        return f_8C080688(o);
    } else {
        return f_8C080764(o);
    }
    return 0xFFFF;
}

/* the special moves on the ground, by what the fighter holds */
unsigned short f_8C080120(OBJ *o)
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
        d = f_8C07FE74(o);
    } else {
        b = f_8C07F67E(f_8C07A3E2(o->l220));
        d = f_8C07FEDA(b);
    }
    r = f_8C07F724(o, g_8C12A4E8[k][d], g_8C12A524[k][d], 0);
    if (!o->l28 && !o->l36) {
        if (r != 0xFFFF) {
            f_8C0A5A80(o->w234, d, k, o);
        }
    }
    return r;
}

unsigned short f_8C08026C(OBJ *o)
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
    b = f_8C07F67E(f_8C07A3E2(o->l220));
    d = f_8C07FE74(o);
    f_8C080E40(o);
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
    r = f_8C07F724(o, g_8C12A4E8[k][d], g_8C12A524[k][d], 0);
    if (r != 0xFFFF) {
        f_8C0A5A80(o->w234, d, k, o);
        f_8C077F92(o);
    }
    o->fl2[0] &= ~2;
    return r;
}

unsigned short f_8C0803D8(OBJ *o)
{
    unsigned short b;
    unsigned short r;
    unsigned char d;

    r = 0xFFFF;
    d = 0;
    b = f_8C07F67E(f_8C07A3E2(o->l220));
    d = f_8C07FEDA(b);
    if (b & 1) {
        r = f_8C07F724(o, g_8C12A470[d], g_8C12A4AC[d], 0);
    } else if (b & 2) {
        r = f_8C07F724(o, g_8C129888, 5, 0);
    } else {
        r = f_8C07F724(o, g_8C129798, 10, 0);
    }
    return r;
}

unsigned short f_8C080488(OBJ *o)
{
    unsigned short b;
    unsigned short r;
    unsigned char d;

    r = 0xFFFF;
    d = 0;
    b = f_8C07F67E(f_8C07A3E2(o->l220));
    d = f_8C07FEDA(b);
    if (b & 1) {
        r = f_8C07F724(o, g_8C12A470[d], g_8C12A4AC[d], 0);
    } else if (b & 2) {
        r = f_8C07F724(o, g_8C129888, 5, 0);
    } else {
        r = f_8C07F724(o, g_8C129798, 10, 0);
    }
    return r;
}

unsigned short f_8C080534(OBJ *o)
{
    unsigned short b;
    unsigned short r;
    unsigned char d;

    r = 0xFFFF;
    d = 0;
    b = f_8C07F67E(f_8C07A3E2(o->l220));
    d = f_8C07FEDA(b);
    if (b & 1) {
        r = f_8C07F724(o, g_8C12A470[d], g_8C12A4AC[d], 0);
    } else if (b & 2) {
        r = f_8C07F724(o, g_8C129888, 5, 0);
    } else {
        r = f_8C07F724(o, g_8C129798, 10, 0);
    }
    return r;
}

unsigned short f_8C0805E0(OBJ *o)
{
    unsigned short b;
    unsigned short r;
    unsigned char d;

    r = 0xFFFF;
    d = 0;
    b = f_8C07F67E(f_8C07A3E2(o->l220));
    d = f_8C07FEDA(b);
    if (b & 1) {
        r = f_8C07F724(o, g_8C12A494[d], g_8C12A4D0[d], 0);
    } else if (b & 2) {
        r = f_8C07F724(o, g_8C129888, 5, 0);
    } else {
        r = f_8C07F724(o, g_8C129798, 10, 0);
    }
    return r;
}

unsigned short f_8C080688(OBJ *o)
{
    unsigned short b;
    unsigned short r;
    unsigned char d;

    r = 0xFFFF;
    d = 0;
    if (o->fl[0] & 0x80000) {
        return r;
    }
    b = f_8C07F67E(f_8C07A3E2(o->l220));
    d = f_8C07FEDA(b);
    if ((b & 9) == 9) {
        r = f_8C07F724(o, g_8C12A470[d], g_8C12A4AC[d], 0);
    } else if (b & 2) {
        r = f_8C07F724(o, g_8C129888, 5, 0);
    } else {
        r = f_8C07F724(o, g_8C129798, 10, 0);
    }
    return r;
}

unsigned short f_8C080764(OBJ *o)
{
    unsigned short b;
    unsigned short r;
    unsigned char d;

    r = 0xFFFF;
    d = 0;
    b = f_8C07F67E(f_8C07A3E2(o->l220));
    d = f_8C07FEDA(b);
    if (b & 1) {
        r = f_8C07F724(o, g_8C12A470[d], g_8C12A4AC[d], 0);
    } else if (b & 2) {
        r = f_8C07F724(o, g_8C129888, 5, 0);
    } else {
        r = f_8C07F724(o, g_8C129798, 10, 0);
    }
    return r;
}

void f_8C080828(OBJ *o)
{
    o->fl2[2] &= ~31;
}

/* the moves of a throw or a hold in progress */
unsigned short f_8C080842(OBJ *o)
{
    unsigned short r;

    r = 0xFFFF;
    if (o->fl[2] & 512) {
        if (o->fl[2] & 1024) {
            if (o->b1265 >= 0) {
                r = f_8C07F724(o, g_8C12A1E8, 8, 0);
            } else if (o->b1266 >= 0) {
                r = f_8C07F724(o, g_8C12A128, 8, 0);
            } else if (o->b1267 >= 0) {
                r = f_8C07F724(o, g_8C12A080, 7, 0);
            }
            if (!(o->fl[2] & 0x08000000)) {
                if (o->fl2[2] & 1) {
                    o->w922 = 0;
                    o->w924 = 0;
                    f_8C080828(o);
                    r = 61;
                } else if (o->fl2[2] & 2) {
                    o->w922 = 0;
                    o->w924 = 0;
                    f_8C080828(o);
                    r = 62;
                } else if (o->fl2[2] & 4) {
                    o->w922 = 0;
                    o->w924 = 0;
                    f_8C080828(o);
                    r = 167;
                } else if (o->fl2[2] & 8) {
                    o->w922 = 0;
                    o->w924 = 0;
                    o->b1287 = f_8C0A3CAC((o->l220 & 12) >> 2, 0);
                    f_8C080828(o);
                    r = 70;
                } else if (o->fl2[2] & 16) {
                    o->w922 = 0;
                    o->w924 = 0;
                    o->b1287 = f_8C0A3CAC((o->l220 & 12) >> 2, 1);
                    f_8C080828(o);
                    r = 70;
                }
            }
        }
    }
    if (r != 0xFFFF) {
        o->w922 = 0;
        o->w924 = 8;
        f_8C07914E(o, 1, 8);
    }
    return r;
}

#ifdef KOFXI_PORT
int dummy_escapes(long side);           /* port/src/dummy.c */
#endif

/* a throw caught by the opponent's command */
unsigned short f_8C080A6C(OBJ *o)
{
    long l68;
    OBJ *p;
    CMD c;
    long i;
    long j;
    long r;
    long n;
    long port;

    r = 0;
    port = f_8C07A3E2(o->l220);
    p = o->p1308;
    if (o->fl[2] & 1) {
        if (p) {
            if (!(o->w932 & 256)) {
                if (p->fl2[0] & 16384) {
#ifdef KOFXI_PORT
                    if (o->b647 & 4 || dummy_escapes((o->l220 & 12) >> 2)) {
#else
                    if (o->b647 & 4) {
#endif
                        f_8C07A210(port, 4);
                        o->w1292 = 288;
                        p->w1292 = 290;
                        p->w240 = 290;
                        f_8C0AAF3C(o);
                        f_8C0AAF3C(p);
                        f_8C06E3A8(p);
                        return 288;
                    }
                    n = f_8C07A920(port, 5, 0);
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
                            r = f_8C07DD9C(o, &c);
                            if (!r) {
                                continue;
                            }
                            f_8C07A210(port, 4);
                            o->w1292 = 288;
                            p->w1292 = 290;
                            p->w240 = 290;
                            f_8C0AAF3C(o);
                            f_8C0AAF3C(p);
                            f_8C06E3A8(p);
                            return 288;
                        }
                    }
                }
            }
        }
    }
    return 0xFFFF;
}

unsigned short f_8C080CD0(OBJ *o)
{
    unsigned short r;

    r = 0xFFFF;
    r = f_8C07F724(o, g_8C12A338, 2, 0);
    if (r != 0xFFFF) {
    }
    return r;
}

unsigned short f_8C080D10(OBJ *o)
{
    unsigned short r;
    unsigned long l;
    unsigned short w;

    r = 0xFFFF;
    if (o->fl[1] & 2) {
        l = f_8C07F724(o, g_8C12A368, 5, 0);
        r = l;
        if (r != 0xFFFF) {
            w = l >> 16;
            if (w & ~0x8002) {
                f_8C07914E(o, 4, 8);
            }
        }
    }
    return r;
}

unsigned short f_8C080D84(OBJ *o)
{
    unsigned short r;

    r = 0xFFFF;
    if (o->fl[2] & 1) {
        r = f_8C07F724(o, g_8C12A3E0, 4, 0);
        if (r != 0xFFFF) {
        }
    }
    return r;
}

unsigned short f_8C080DD0(OBJ *o)
{
    unsigned short w2;
    unsigned short r;

    r = 0xFFFF;
    return r = f_8C07F724(o, g_8C12A2F0, 1, 1);
}

unsigned short f_8C080E08(OBJ *o)
{
    unsigned short w2;
    unsigned short r;

    r = 0xFFFF;
    return r = f_8C07F724(o, g_8C12A308, 2, 1);
}

long f_8C080E40(OBJ *o)
{
    long port;

    port = f_8C07A3E2(o->l220);
    if (f_8C07E470(port, 48)) {
        o->fl2[0] |= 2;
    }
    return -1;
}

/* the computer plays a command: by its buttons, or a random one of them */
void f_8C080E90(long port, short ch, long idx)
{
    CMD c;
    short b[6];
    unsigned short tbl[6] = { 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000 };
    long n;
    long i;
    long r;
    short m;

    n = 0;
    f_8C07D114(ch, idx, &c);
    if (c.b36) {
        f_8C08111C(port, c.w4, c.w8, 1);
        f_8C08111C(port, c.w4, 0, 1);
        f_8C08111C(port, c.w4, c.w8, 1);
        f_8C08111C(port, c.w4, 0, 1);
        f_8C08111C(port, c.w4, c.w8, 1);
        f_8C08111C(port, c.w4, 0, 1);
        f_8C08111C(port, c.w4, c.w8, 1);
        f_8C08111C(port, c.w4, 0, 1);
        f_8C08111C(port, c.w4, c.w8, 1);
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
            r = (float)rand() * n * (1.0f / 32768.0f);
            m = b[r];
        }
        f_8C08104C(port, c.w4, m, c.w18 + 1);
    }
}

/* a command that is longer than the input history: play its tail from the motion data */
long f_8C08104C(long port, long ch, unsigned short m, unsigned short lv)
{
    unsigned short *p;
    unsigned short n;
    unsigned short h;
    unsigned short *q;

    m &= 0x3F00;
    if (ch < 35) {
        f_8C08111C(port, ch, m, lv);
        return 0;
    } else {
        ch -= 35;
        n = *(p = f_8C0BC664());
        if (n <= ch) {
            return 0;
        }
        h = *(p + ch + 1) / 2;
        q = &p[h];
        f_8C0811F8(&g_8C21408C[port], q, 0);
        f_8C08111C(port, 0, m, lv);
        return 0;
    }
}

/* feed one command to a port: the button and the stick direction for it */
int f_8C08111C(long port, long ch, unsigned short m, unsigned short lv)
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
    f_8C07BC1C(port, m, lv);
    return 1;
}

/* copy a motion's input into a port's history; a jump to another motion follows it */
long f_8C0811F8(PADREC *p, unsigned short *q, long n)
{
    long l40;
    long l36;
    long l32;
    unsigned short w30;
    unsigned short w28;
    long s24;
    long i;
    long s16;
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
            f_8C0811F8(p, g_8C12A560, 1);
        }
    }
    return 1;
}

/* one field of a command: 0 its buttons, 1 its direction, 2 its move */
unsigned short f_8C081424(OBJ *o, short ch, long idx, long which)
{
    CMD c;

    f_8C07D114(ch, idx, &c);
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
long f_8C08148C(OBJ *o)
{
    long port;
    OBJ *p;
    long i;

    if (!(p = f_8C0A3836(o->l220))) {
        return 0;
    }
    port = f_8C07A3E2(o->l220);
    for (i = 0; i < 2; i++) {
        if (p->cmd[i].w10 != p->w236) {
            continue;
        }
        f_8C08104C(port, 4, p->cmd[i].w22, 1);
        break;
    }
    PORT_ONLY(return 0;)
}

/* the special-move tables (some for the buttons A B C D E one by one), then the checks a command
 * must pass and the motion data */
SPEC g_8C129798[] = {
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
SPEC g_8C129888[] = {
    { 90, 0x100, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0 },
    { 93, 0x200, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0 },
    { 96, 0x400, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0 },
    { 99, 0x800, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0 },
    { 160, 0x1000, 0x3F00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0 }
};
SPEC g_8C129900[] = {
    { 8, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 8, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 8, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 8, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 8, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC g_8C129978[] = {
    { 9, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 9, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 9, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 9, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 9, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC g_8C1299F0[] = {
    { 10, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 10, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 10, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 10, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 10, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC g_8C129A68[] = {
    { 100, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 103, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 106, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 109, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 161, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC g_8C129AE0[] = {
    { 101, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 104, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 107, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 110, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 162, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC g_8C129B58[] = {
    { 102, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 105, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 108, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 111, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 163, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC g_8C129BD0[] = {
    { 112, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 115, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 118, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 121, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 164, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC g_8C129C48[] = {
    { 113, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 116, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 119, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 122, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 165, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC g_8C129CC0[] = {
    { 114, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 117, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 120, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 123, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 166, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC g_8C129D38[] = {
    { 124, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 127, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 130, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 133, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 164, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC g_8C129DB0[] = {
    { 125, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 128, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 131, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 134, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 165, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC g_8C129E28[] = {
    { 126, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 129, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 132, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 135, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 166, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC g_8C129EA0[] = {
    { 136, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 139, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 142, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 145, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 161, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC g_8C129F18[] = {
    { 137, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 140, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 143, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 146, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 162, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC g_8C129F90[] = {
    { 138, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 141, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 144, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 147, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 163, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC g_8C12A008[] = {
    { 101, 0x100, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 104, 0x200, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 107, 0x400, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 110, 0x800, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 },
    { 162, 0x1000, 0x3F00, { 0, 0 }, -1, 0, 0, 0, 0, 0, 0 }
};
SPEC g_8C12A080[] = {
    { 62, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 8, 0x4000 },
    { 62, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 7, 0x4000 },
    { 61, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 1, 0x2000 },
    { 61, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 4, 0x2000 },
    { 61, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 5, 0x2000 },
    { 70, 0x500, 0x500, { 0, 0 }, 4, 0, 0, 224, 224, 0, 0x100 },
    { 70, 0xA00, 0xA00, { 0, 0 }, 4, 0, 0, 224, 224, 0, 0x200 }
};
SPEC g_8C12A128[] = {
    { 62, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 8, 0x4000 },
    { 62, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 7, 0x4000 },
    { 61, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 1, 0x2000 },
    { 61, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 4, 0x2000 },
    { 61, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 5, 0x2000 },
    { 70, 0x500, 0x500, { 0, 0 }, 4, 0, 0, 224, 224, 0, 0x100 },
    { 70, 0xA00, 0xA00, { 0, 0 }, 4, 0, 0, 224, 224, 0, 0x200 },
    { 167, 0x1000, 0x1000, { 0, 0 }, 4, 112, 112, 0, 0, 0, 0x8000 }
};
SPEC g_8C12A1E8[] = {
    { 62, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 8, 0x4000 },
    { 62, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 7, 0x4000 },
    { 61, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 1, 0x2000 },
    { 61, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 4, 0x2000 },
    { 61, 0x300, 0x300, { 0, 0 }, 4, 112, 112, 0, 0, 5, 0x2000 },
    { 70, 0x500, 0x500, { 0, 0 }, 4, 0, 0, 224, 224, 0, 0x100 },
    { 70, 0xA00, 0xA00, { 0, 0 }, 4, 0, 0, 224, 224, 0, 0x200 },
    { 167, 0x1000, 0x1000, { 0, 0 }, 4, 112, 112, 0, 0, 0, 0x8000 }
};
SPEC g_8C12A2A8[] = {
    { 171, 0x300, 0x300, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0 },
    { 28, 0x300, 0x300, { 0, 0 }, 4, 0, 0, 0, 0, 8, 0 },
    { 27, 0x300, 0x300, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0 }
};
SPEC g_8C12A2F0[] = { { 270, 0x2000, 0x2000, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0x1000 } };
SPEC g_8C12A308[] = {
    { 29, 0, 0, { 0, 0 }, 4, 0, 0, 0, 0, 35, 0 },
    { 35, 0, 0, { 0, 0 }, 4, 0, 0, 0, 0, 36, 0 }
};
SPEC g_8C12A338[] = {
    { 66, 0x500, 0x500, { 0, 0 }, 4, 0, 0, 0, 0, 0, 65540 },
    { 66, 0xA00, 0xA00, { 0, 0 }, 4, 0, 0, 0, 0, 0, 65544 }
};
SPEC g_8C12A368[] = {
    { 172, 0x300, 0x300, { 0, 0 }, 4, 0, 0, 112, 112, 0, 0 },
    { 28, 0x300, 0x300, { 0, 0 }, 4, 0, 0, 0, 0, 8, 0x10000 },
    { 27, 0x300, 0x300, { 0, 0 }, 4, 0, 0, 0, 0, 0, 0x10000 },
    { 85, 0x500, 0x500, { 0, 0 }, 4, 0, 0, 112, 112, 0, 16 },
    { 85, 0xA00, 0xA00, { 0, 0 }, 4, 0, 0, 112, 112, 0, 32 }
};
SPEC g_8C12A3E0[] = {
    { 293, 0x300, 0x300, { 0, 0 }, 4, 0, 0, 0, 0, 12, 262145 },
    { 294, 0x300, 0x300, { 0, 0 }, 4, 0, 0, 0, 0, 0, 262146 },
    { 74, 0x500, 0x500, { 0, 0 }, 4, 0, 0, 224, 224, 0, 0x40040 },
    { 74, 0xA00, 0xA00, { 0, 0 }, 4, 0, 0, 224, 224, 0, 0x40080 }
};
long (*g_8C12A440[])(OBJ *o, CMD *c) = {
    f_8C07DD9C, f_8C07DEA8, f_8C07DF88, f_8C07E3A6, f_8C07E8FC, f_8C07E94C, f_8C07EB0A,
    f_8C07EBE2, f_8C07ECB6, f_8C07ED36, f_8C07EE80, f_8C07C854
};
SPEC *g_8C12A470[] = {
    g_8C129900, g_8C129978, g_8C1299F0, g_8C129900, g_8C129978, g_8C1299F0, g_8C129900,
    g_8C129978, g_8C1299F0
};
SPEC *g_8C12A494[] = { g_8C129900, g_8C129978, g_8C1299F0, g_8C129900, g_8C129978, g_8C1299F0 };
long g_8C12A4AC[] = { 5, 5, 5, 5, 5, 5, 5, 5, 5 };
long g_8C12A4D0[] = { 5, 5, 5, 5, 5, 5 };
SPEC *g_8C12A4E8[][3] = {
    { g_8C129A68, g_8C129AE0, g_8C129B58 },
    { g_8C129BD0, g_8C129C48, g_8C129CC0 },
    { g_8C129D38, g_8C129DB0, g_8C129E28 },
    { g_8C129EA0, g_8C129F18, g_8C129F90 },
    { g_8C12A008, g_8C12A008, g_8C12A008 }
};
long g_8C12A524[][3] = { { 5, 5, 5 }, { 5, 5, 5 }, { 5, 5, 5 }, { 5, 5, 5 }, { 5, 5, 5 } };
unsigned short g_8C12A560[] = { 4, 8, 255, 1, 8, 255, 4, 8, 255, 2, 8, 255, 8 };
unsigned short g_8C12A57A[] = { 4, 8, 255, 16, 8, 255, 64, 8, 255, 128, 8, 255, 32 };
unsigned short g_8C12A594[] = { 4, 8, 255, 32, 8, 255, 16, 8, 255, 64, 8, 255, 128 };
unsigned short g_8C12A5AE[] = { 4, 8, 255, 2, 8, 255, 8, 8, 255, 1, 8, 255, 4 };
unsigned short g_8C12A5C8[] = { 4, 8, 255, 64, 8, 255, 128, 8, 255, 32, 8, 255, 16 };
unsigned short g_8C12A5E2[] = { 4, 8, 255, 128, 8, 255, 32, 8, 255, 16, 8, 255, 64 };
unsigned short g_8C12A5FC[] = { 4, 8, 255, 4, 8, 255, 2, 8, 255, 8, 8, 255, 1 };
unsigned short g_8C12A616[] = { 4, 8, 255, 8, 8, 255, 1, 8, 255, 4, 8, 255, 2 };
unsigned short g_8C12A630[] = { 4, 8, 255, 1, 8, 255, 8, 8, 255, 2, 8, 255, 4 };
unsigned short g_8C12A64A[] = { 4, 8, 255, 16, 8, 255, 32, 8, 255, 128, 8, 255, 64 };
unsigned short g_8C12A664[] = { 4, 8, 255, 32, 8, 255, 128, 8, 255, 64, 8, 255, 16 };
unsigned short g_8C12A67E[] = { 4, 8, 255, 2, 8, 255, 4, 8, 255, 1, 8, 255, 8 };
unsigned short g_8C12A698[] = { 4, 8, 255, 64, 8, 255, 16, 8, 255, 32, 8, 255, 128 };
unsigned short g_8C12A6B2[] = { 4, 8, 255, 128, 8, 255, 64, 8, 255, 16, 8, 255, 32 };
unsigned short g_8C12A6CC[] = { 4, 8, 255, 4, 8, 255, 1, 8, 255, 8, 8, 255, 2 };
unsigned short g_8C12A6E6[] = { 4, 8, 255, 8, 8, 255, 2, 8, 255, 4, 8, 255, 1 };
unsigned short *g_8C12A700[8][2] = {
    { g_8C12A560, g_8C12A630 }, { g_8C12A57A, g_8C12A64A }, { g_8C12A594, g_8C12A664 },
    { g_8C12A5AE, g_8C12A67E }, { g_8C12A5C8, g_8C12A698 }, { g_8C12A5E2, g_8C12A6B2 },
    { g_8C12A5FC, g_8C12A6CC }, { g_8C12A616, g_8C12A6E6 }
};
