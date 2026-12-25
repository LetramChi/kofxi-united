/* pad.c - the pads: each port's buttons, held and pressed, and the record of what was pressed
 * and when. @base 8C07A1D0 */
#include "kofxi.h"

/* one entry of a record: buttons and frames */
typedef struct {
    unsigned short x;
    unsigned short y;
} PREC;

/* a port (558 bytes) */
typedef struct {
    short w0;                   /* 0 */
    short w2;                   /* 2 */
    short w4;                   /* 4 */
    short w6;                   /* 6 */
    short w8;                   /* 8 */
    short w10;                  /* 10 */
    short w12;                  /* 12 */
    short a14[6];               /* 14 */
    unsigned short n;           /* 26: entries in rec */
    PREC rec[64];               /* 28 */
    unsigned short n2;          /* 284: entries in rec2 */
    PREC rec2[64];              /* 286 */
    unsigned short w542;        /* 542: frames read, up to 7 */
    unsigned short w544;        /* 544 */
    unsigned short w546;        /* 546 */
    short a548[4];              /* 548 */
    unsigned short w556;        /* 556 */
} PADREC;

/* what a port reads at one point of its record (the same order as a PADREC's first fields) */
typedef struct {
    unsigned short w0;
    unsigned short w2;          /* held the frame before */
    unsigned short w4;          /* held */
    unsigned short w6;          /* pressed */
    unsigned short w8;          /* released */
    unsigned short w10;
    unsigned short w12;         /* pressed in the last two frames */
    unsigned short a14[6];
    unsigned short n;
} PADST;

/* the bits of a fighter this file reads */
typedef struct {
    short x;                    /* 0 */
    char pad2[138];
    unsigned char fl140;        /* 140: 2 facing left */
    char pad141[79];
    long port;                  /* 220 */
} PLR;

/* the bits of a player slot (504 bytes) this file reads */
typedef struct {
    char pad0[104];
    long a104[3];               /* 104 */
    char pad116[388];
} PSLOT;

extern unsigned char g_8C27CB5D;
extern unsigned char g_8C27CB5E;
extern PSLOT g_8C27CBA4[];
extern unsigned long g_8C35AB38[];

void njPrint(long loc, const char *fmt, ...);

int rand(void);
PLR *f_8C0A3866(long player);
unsigned char f_8C0A3614(long player);
void f_8C07A210(long port, long mode);
void f_8C07AF54(long port);
void f_8C07B0F2(long port);
void f_8C07BAD8(long port);
void f_8C07A40C(long port);

/* the file's variables, in the order they have in RAM (8C21408C-8C217500) */
PADREC g_8C21408C[8];
PADREC g_8C2151FC[8];
PADREC g_8C21636C[8];
unsigned short g_8C2174DC[8][2];
unsigned char g_8C2174FC;

void f_8C07A1D0(long port)
{
    if (port == 1) {
        port = 5;
    }
}

/* clears every port */
void f_8C07A1E4(void)
{
    long i;

    for (i = 0; i < 8; i++) {
        f_8C07A210(i, 255);
    }
}

/* resets a port: 1 its buttons, 2 its record (keeping the last entry), 3 the second record,
 * 4 ... ; any other mode all of it */
void f_8C07A210(long port, long mode)
{
    long i;
    PADREC *p;
    PREC *a;
    PREC *b;
    short *c;
    PREC sv;

    p = &g_8C21408C[port];
    a = p->rec;
    b = p->rec2;
    c = p->a548;
    f_8C07A1D0(port);
    switch (mode) {
    case 1:
        f_8C07A40C(port);
        break;
    case 2:
        a = &p->rec[p->n];
        sv.x = a->x;
        sv.y = a->y;
        a = &p->rec[0];
        for (i = 0; i < 64; i++) {
            a->x = 0;
            a->y = 0;
            a++;
        }
        p->n = 1;
        (a = p->rec)->x = 0x8000;
        a->y = 0xFFFF;
        a++;
        a->x = sv.x;
        a->y = sv.y;
        break;
    case 3:
        p->w542 = 0;
        p->n2 = 0;
        for (i = 0; i < 64; i++) {
            b->x = 0;
            b->y = 0;
            b++;
        }
        break;
    case 4:
        p->w542 = 0;
        break;
    case -1:
        break;
    default:
        f_8C07A40C(port);
        p->n = 0;
        for (i = 0; i < 64; i++) {
            a->x = 0;
            a->y = 0;
            a++;
        }
        p->n2 = 0;
        for (i = 0; i < 64; i++) {
            b->x = 0;
            b->y = 0;
            b++;
        }
        p->w542 = 0;
        for (i = 0; i < 4; i++) {
            *c = 256 << i;
            c++;
        }
        break;
    }
}

long f_8C07A3E2(long x)
{
    long r;

    r = x & 3;
    if (x & 512) {
        r += 4;
    }
    return r;
}

void f_8C07A40C(long port)
{
    long i;
    PADREC *p;
    short *q;

    p = (PADREC *)&g_8C21408C[port].w0;
    q = p->a14;
    p->w0 = 0;
    p->w2 = 0;
    p->w4 = 0;
    p->w6 = 0;
    p->w8 = 0;
    p->w10 = 0;
    for (i = 0; i < 6; i++) {
        *q = 0;
        q++;
    }
    return;
}

short f_8C07A47E(long port, long which)
{
    PADREC *p;

    f_8C07A1D0(port);
    p = (PADREC *)&g_8C21408C[port].w0;
    switch (which) {
    case 0:
        return p->w2;
    case 1:
        return p->w4;
    case 2:
        return p->w6;
    case 3:
        return p->w8;
    case 4:
        return p->w0;
    case 7:
        return p->w10;
    case 8:
        return p->w12;
    default:
        return 0;
    }
}

short f_8C07A52A(long port, long which)
{
    PADREC *p;

    p = (PADREC *)&g_8C21636C[port].w0;
    switch (which) {
    case 0:
        return p->w2;
    case 1:
        return p->w4;
    case 2:
        return p->w6;
    case 3:
        return p->w8;
    case 4:
        return p->w0;
    case 7:
        return p->w10;
    case 8:
        return p->w12;
    default:
        return 0;
    }
}

/* reads a port's record `back` frames ago */
short f_8C07A5BA(long port, long which, long back)
{
    PADST st;
    unsigned short cur;
    unsigned short prev;
    PADREC *p;
    PADST t;
    long i;

    f_8C07A1D0(port);
    p = &g_8C21408C[port];
    cur = (p->n - back + 64) % 64;
    prev = (cur + 63) % 64;
    st.w0 = 0;
    st.w2 = p->rec[prev].y;
    st.w4 = p->rec[cur].y;
    st.w6 = (st.w2 ^ st.w4) & st.w4;
    st.w8 = (st.w2 ^ st.w4) & st.w2;
    st.w12 = 0;
    for (i = 0; i < 2; i++) {
        cur = (p->n2 - back - i + 64) % 64;
        prev = (cur + 63) % 64;
        t.w2 = p->rec[prev].y;
        t.w4 = p->rec[cur].y;
        t.w6 = (t.w2 ^ t.w4) & t.w4;
        if (i == 0 && t.w6 == 0) {
            break;
        }
        st.w12 |= t.w6;
    }
    switch (which) {
    case 0:
        return st.w2;
    case 1:
        return st.w4;
    case 2:
        return st.w6;
    case 3:
        return st.w8;
    case 4:
        return st.w0;
    case 5:
        return 0;
    case 6:
        cur = (p->n - back + 64) % 64;
        return p->rec[cur].x;
    case 7:
        return st.w10;
    case 8:
        return st.w12;
    default:
        return 0;
    }
}

/* the last buttons pressed in a port's record, 0 if none */
long f_8C07A834(long port, long which)
{
    PADST st;
    unsigned short cur;
    unsigned short prev;
    unsigned short i;
    PADREC *p;

    f_8C07A1D0(port);
    p = &g_8C21408C[port];
    for (i = 0; i < 64; i++) {
        cur = (p->n - i + 64) % 64;
        prev = (cur + 63) % 64;
        st.w0 = 0;
        st.w2 = p->rec[prev].y;
        st.w4 = p->rec[cur].y;
        st.w6 = (st.w2 ^ st.w4) & st.w4;
        st.w8 = (st.w2 ^ st.w4) & st.w2;
        if (st.w4 & 0xFF) {
            return (unsigned char)st.w4;
        }
    }
    return 0;
}

/* the same over the second record */
short f_8C07A920(long port, long which, long back)
{
    PADST st;
    unsigned short cur;
    unsigned short prev;
    PADREC *p;
    long i;
    PADST t;

    f_8C07A1D0(port);
    p = &g_8C21408C[port];
    cur = (p->n2 - back + 64) % 64;
    prev = (cur + 63) % 64;
    st.w0 = 0;
    st.w2 = p->rec2[prev].y;
    st.w4 = p->rec2[cur].y;
    st.w6 = (st.w2 ^ st.w4) & st.w4;
    st.w8 = (st.w2 ^ st.w4) & st.w2;
    st.w12 = 0;
    for (i = 0; i < 2; i++) {
        cur = (p->n2 - back - i + 64) % 64;
        prev = (cur + 63) % 64;
        t.w2 = p->rec2[prev].y;
        t.w4 = p->rec2[cur].y;
        t.w6 = (t.w2 ^ t.w4) & t.w4;
        if (i == 0 && t.w6 == 0) {
            break;
        }
        st.w12 |= t.w6;
    }
    switch (which) {
    case 0:
        return st.w2;
    case 1:
        return st.w4;
    case 2:
        return st.w6;
    case 3:
        return st.w8;
    case 4:
        return st.w0;
    case 5:
        return p->w542;
    case 6:
        return 0;
    case 7:
        return st.w10;
    case 8:
        return st.w12;
    default:
        return 0;
    }
}

/* each frame: which player each port belongs to, which way each one faces, and the reading of
 * each port */
void f_8C07AB78(void)
{
    long port;
    long l52;
    PLR *a;
    PLR *b;
    PADREC *p;
    PADST *q;
    long k;
    long other;
    long j;
    long code;
    long i;
    long x;
    char seen[8];
    unsigned char mask;

    mask = 0;
    mask = g_8C27CB5D | g_8C27CB5E;
    for (i = 0; i < 8; i++) {
        seen[i] = -1;
    }
    for (k = 0; k < 4; k++) {
        if ((a = f_8C0A3866(k)) != 0) {
            port = f_8C07A3E2(a->port);
            p = &g_8C21408C[port];
            q = (PADST *)&g_8C21408C[port];
            if (!(q->w0 & 16)) {
                other = f_8C0A3614(k);
                b = f_8C0A3866(other);
                if (a && b) {
                    if (a->x > b->x) {
                        q->w0 |= 1;
                    }
                    if (a->x < b->x) {
                        q->w0 &= 0xFFFE;
                    }
                    if (a->x == b->x) {
                        if (a->fl140 & 2) {
                            q->w0 &= 0xFFFE;
                        } else {
                            q->w0 |= 1;
                        }
                    }
                } else {
                    q->w0 &= 0xFFFE;
                }
            }
            seen[port] = k;
        }
    }
    for (k = 0; k < 4; k++) {
        for (j = 0; j < 3; j++) {
            x = g_8C27CBA4[k].a104[j];
            if (x) {
                code = (k << 2) & 12 | (j << 4) & 48 | k & 3 | 256;
                port = f_8C07A3E2(code);
                if (seen[port] == -1) {
                    p = &g_8C21408C[port];
                    q = (PADST *)&g_8C21408C[port];
                    if (!(q->w0 & 16)) {
                        a = f_8C0A3866(k);
                        other = f_8C0A3614(k);
                        b = f_8C0A3866(other);
                        if (a && b) {
                            if (a->x > b->x) {
                                q->w0 |= 1;
                            }
                            if (a->x < b->x) {
                                q->w0 &= 0xFFFE;
                            }
                            if (a->x == b->x) {
                                if (a->fl140 & 2) {
                                    q->w0 &= 0xFFFE;
                                } else {
                                    q->w0 |= 1;
                                }
                            }
                        } else {
                            q->w0 &= 0xFFFE;
                        }
                        seen[port] = k;
                    }
                }
            }
        }
    }
    for (port = 0; port < 8; port++) {
        p = &g_8C21408C[port];
        q = (PADST *)&g_8C21408C[port].w0;
        p->w546++;
        if (p->w546 >= p->w544) {
            p->w546 = 0;
            p->w544 = 8;
        }
        f_8C07AF54(port);
        if (seen[port] == -1) {
            seen[port] = port;
            q->w0 &= 0xFFFE;
        }
        p->w556 = 0;
        if ((1 << seen[port]) & mask) {
            if (port < 4) {
                f_8C07B0F2(port);
            }
        }
    }
}

/* clears every port's buttons */
void f_8C07AEFA(void)
{
    long i;

    for (i = 0; i < 8; i++) {
        f_8C07BAD8(i);
    }
}

void f_8C07AF22(long port)
{
    PADREC *p;

    p = &g_8C21408C[port];
    if (p->w556 == 0) {
        f_8C07B0F2(port);
    }
}

/* reads a port's buttons from the board */
void f_8C07AF54(long port)
{
    long tbl[4] = {0, 1, 2, 3};
    SX_BUTTONS *per;
    unsigned long on;
    unsigned short bits;
    PADREC *p;
    PADST *q;

    bits = 0;
#ifdef KOFXI_PORT
    if (port < 4) {             /* the table has four */
#else
    if (port <= 4) {
#endif
        per = sxInputGetPlayer(tbl[port]);
        on = per->on;
    } else {
        on = 0;
    }
    q = (PADST *)(p = &g_8C21636C[port]);
    if (on & 1) {
        bits |= 1;
    }
    if (on & 2) {
        bits |= 2;
    }
    if (on & 4) {
        bits |= 4;
    }
    if (on & 8) {
        bits |= 8;
    }
    if (on & 16) {
        bits |= 256;
    }
    if (on & 32) {
        bits |= 512;
    }
    if (on & 64) {
        bits |= 1024;
    }
    if (on & 128) {
        bits |= 2048;
    }
    if (on & 256) {
        bits |= 4096;
    }
    if (on & 0x8000) {
        bits |= 8192;
    }
    q->w2 = q->w4;
    q->w4 = bits;
    q->w6 = (q->w2 ^ q->w4) & q->w4;
    q->w8 = (q->w2 ^ q->w4) & q->w2;
    q->w12 = 0;
    if (q->w6 | q->w8) {
        p->w544 = 16;
        p->w546 = 0;
    }
    if (p->w546 == 0) {
        q->w10 = q->w4;
    } else {
        q->w10 = 0;
    }
}

/* turns a port's board buttons into the game's: directions by the way the fighter faces and the
 * stick layout, buttons by the button setup (or at random), held counts, and both records */
void f_8C07B0F2(long port)
{
    long l268;
    unsigned short dir = 0;
    unsigned short in = 0;
    unsigned short x262 = 0;
    unsigned short btn = 0;
    long i;
    long l252;
    long dirsel;
    long l244;
    long r;
    unsigned short x238 = 0;
    unsigned short map[5];
    unsigned short n;
    PADREC *p;
    PADST *b;
    PADST *q;
    PADST t;
    long dtab[4][4] = {
        {1, 2, 4, 8},
        {2, 1, 4, 8},
        {1, 2, 8, 4},
        {2, 1, 8, 4},
    };
    long btab[6][5] = {
        {256, 512, 1024, 2048, 4096},
        {256, 512, 1024, 2048, 4096},
        {256, 512, 1024, 2048, 4096},
        {256, 512, 1024, 2048, 4096},
        {256, 512, 1024, 2048, 4096},
        {256, 512, 1024, 2048, 4096},
    };

    p = &g_8C21408C[port];
    b = (PADST *)&g_8C21636C[port].w0;
    q = (PADST *)&p->w0;
    in = b->w4;
    if (in & 1) {
        dir |= 1;
    }
    if (in & 2) {
        dir |= 2;
    }
    if (q->w0 & 1) {
        if (in & 4) {
            dir |= 8;
        }
        if (in & 8) {
            dir |= 4;
        }
    } else {
        if (in & 4) {
            dir |= 4;
        }
        if (in & 8) {
            dir |= 8;
        }
    }
    dirsel = 0;
    if (q->w0 & 2) {
        dirsel |= 1;
    }
    if (q->w0 & 4) {
        dirsel |= 2;
    }
    for (i = 0; i < 4; i++) {
        if ((1 << i) & dir) {
            btn |= dtab[dirsel][i];
        }
    }
    map[g_8C189128.btn[0]] = 256;
    map[g_8C189128.btn[1]] = 512;
    map[g_8C189128.btn[2]] = 1024;
    map[g_8C189128.btn[3]] = 2048;
    map[g_8C189128.btn[4]] = 4096;
    if (in & 256) {
        dir |= map[0];
    }
    if (in & 512) {
        dir |= map[1];
    }
    if (in & 1024) {
        dir |= map[2];
    }
    if (in & 2048) {
        dir |= map[3];
    }
    if (in & 4096) {
        dir |= map[4];
    }
    if (in & 8192) {
        dir |= 8192;
    }
    if (b->w6 & 256) {
        x238 |= map[0];
    }
    if (b->w6 & 512) {
        x238 |= map[1];
    }
    if (b->w6 & 1024) {
        x238 |= map[2];
    }
    if (b->w6 & 2048) {
        x238 |= map[3];
    }
    if (b->w6 & 4096) {
        x238 |= map[4];
    }
    if (b->w6 & 8192) {
        x238 |= 8192;
    }
    if (q->w0 & 8) {
        for (i = 0; i < 4; i++) {
            if ((256 << i) & x238) {
                r = (long)(rand() * (40.0f / 32768.0f)) & 3;
                p->a548[i] = 256 << r;
            }
            if ((256 << i) & dir) {
                btn |= p->a548[i];
            }
        }
        btn |= dir & 4096;
    } else {
        l244 = 0;
        for (i = 0; i < 5; i++) {
            if ((256 << i) & dir) {
                btn |= btab[0][i];
            }
        }
    }
    btn |= dir & 8192;
    if (btn & 256) {
        if (q->a14[0] < 0xFFFF) {
            q->a14[0]++;
        }
    }
    if (btn & 512) {
        if (q->a14[1] < 0xFFFF) {
            q->a14[1]++;
        }
    }
    if (btn & 1024) {
        if (q->a14[2] < 0xFFFF) {
            q->a14[2]++;
        }
    }
    if (btn & 2048) {
        if (q->a14[3] < 0xFFFF) {
            q->a14[3]++;
        }
    }
    if (btn & 4096) {
        if (q->a14[4] < 0xFFFF) {
            q->a14[4]++;
        }
    }
    if (btn & 8192) {
        if (q->a14[5] < 0xFFFF) {
            q->a14[5]++;
        }
    }
    t.w2 = q->w4;
    t.w4 = btn;
    t.w6 = (t.w2 ^ t.w4) & t.w4;
    t.w8 = (t.w2 ^ t.w4) & t.w2;
    x262 = 0;
    for (i = 1; i < 2; i++) {
        g_8C2174DC[port][i - 1] = g_8C2174DC[port][i];
    }
    g_8C2174DC[port][1] = t.w6 & 0x3F00;
    for (i = 0; i < 2; i++) {
        x262 |= g_8C2174DC[port][i];
    }
    q->w2 = q->w4;
    q->w4 = btn;
    q->w6 = (q->w2 ^ q->w4) & q->w4;
    q->w8 = (q->w2 ^ q->w4) & q->w2;
    q->w12 = 0;
    if (t.w6) {
        q->w12 = x262;
    }
    if (q->w6 | q->w8) {
        p->w544 = 16;
        p->w546 = 0;
    }
    if (p->w546 == 0) {
        q->w10 = q->w4;
    } else {
        q->w10 = 0;
    }
    n = p->n;
    if (q->w2 ^ q->w4) {
        n++;
        p->n = n % 64;
        n = p->n;
        p->rec[n].y = q->w4;
        p->rec[n].x = 1;
    } else if (p->rec[n].x < 0x8000) {
        p->rec[n].x++;
    } else {
        n++;
        p->n = n % 64;
        n = p->n;
        p->rec[n].y = q->w4;
        p->rec[n].x = 1;
    }
    n = p->n2;
    n++;
    p->n2 = n % 64;
    n = p->n2;
    p->rec2[n].y = q->w4;
    p->rec2[n].x = 1;
    p->w542++;
    if (p->w542 >= 8) {
        p->w542 = 7;
    }
}

/* clears the held counts of the buttons a port no longer holds */
void f_8C07BAD8(long port)
{
    PADST *p;

    p = (PADST *)&g_8C21408C[port].w0;
    if (!(p->w4 & 256)) {
        p->a14[0] = 0;
    }
    if (!(p->w4 & 512)) {
        p->a14[1] = 0;
    }
    if (!(p->w4 & 1024)) {
        p->a14[2] = 0;
    }
    if (!(p->w4 & 2048)) {
        p->a14[3] = 0;
    }
    if (!(p->w4 & 4096)) {
        p->a14[4] = 0;
    }
    if (!(p->w4 & 8192)) {
        p->a14[5] = 0;
    }
}

void f_8C07BB6C(long port, short v)
{
    f_8C07A1D0(port);
    g_8C21408C[port].w0 = v;
}

void f_8C07BBA4(long port, short v)
{
    f_8C07A1D0(port);
    g_8C21408C[port].w0 |= v;
}

void f_8C07BBE0(long port, short v)
{
    f_8C07A1D0(port);
    g_8C21408C[port].w0 &= ~v;
}

/* feeds a port by hand: buttons btn held for cnt frames */
void f_8C07BC1C(long port, unsigned short btn, unsigned short cnt)
{
    unsigned short acc;
    long i;
    long l16;
    long n;
    unsigned short idx;
    PADREC *p;
    PADST *q;

    acc = 0;
    f_8C07A1D0(port);
    p = &g_8C21408C[port];
    q = (PADST *)p;
    if (btn & 240) {
        btn &= 0xFF0F;
    }
    if (btn & 256) {
        q->a14[0] = cnt;
    } else {
        q->a14[0] = 0;
    }
    if (btn & 512) {
        q->a14[1] = cnt;
    } else {
        q->a14[1] = 0;
    }
    if (btn & 1024) {
        q->a14[2] = cnt;
    } else {
        q->a14[2] = 0;
    }
    if (btn & 2048) {
        q->a14[3] = cnt;
    } else {
        q->a14[3] = 0;
    }
    if (btn & 4096) {
        q->a14[4] = cnt;
    } else {
        q->a14[4] = 0;
    }
    if (btn & 8192) {
        q->a14[5] = cnt;
    } else {
        q->a14[5] = 0;
    }
    acc = 0;
    for (i = 0; i < 2; i++) {
        acc |= g_8C2174DC[port][i];
        g_8C2174DC[port][i] = *(&g_8C2174DC[port][i] + 1);
    }
    g_8C2174DC[port][1] = btn;
    if (btn) {
        acc |= btn;
    } else {
        acc = btn;
    }
    q->w2 = q->w4;
    q->w4 = acc;
    q->w6 = (q->w2 ^ q->w4) & q->w4;
    q->w8 = (q->w2 ^ q->w4) & q->w2;
    if (q->w6 | q->w8) {
        p->w544 = 16;
        p->w546 = 0;
    }
    if (p->w546 == 0) {
        q->w10 = q->w4;
    } else {
        q->w10 = 0;
    }
    idx = p->n;
    if (q->w2 ^ q->w4) {
        idx++;
        p->n = idx % 64;
        idx = p->n;
        p->rec[idx].y = btn;
        p->rec[idx].x = cnt;
    } else {
        p->rec[idx].x++;
    }
    if (cnt <= 64) {
        n = cnt;
    } else {
        n = 64;
    }
    for (i = 0; i < n; i++) {
        idx = p->n2;
        idx++;
        p->n2 = idx % 64;
        idx = p->n2;
        p->rec2[idx].y = btn;
        p->rec2[idx].x = 1;
        p->w542++;
        if (p->w542 >= 8) {
            p->w542 = 7;
        }
    }
    p->w556 = 1;
}

/* whether buttons a match b: with mask c, all of b (d) or any of b */
long f_8C07BF58(unsigned short a, unsigned short b, unsigned short c, short d)
{
    if (a) {
        if (~c & a) {
            return 0;
        }
        if (d) {
            if ((a & b) != b) {
                return 0;
            }
        } else {
            if (!(a & b)) {
                return 0;
            }
        }
    } else {
        if (a != b) {
            return 0;
        }
    }
    return 1;
}

/* whether a port holds buttons btn for cnt frames or more: all of them (all) or any */
long f_8C07BFEC(long port, unsigned short btn, unsigned short cnt, char all)
{
    unsigned short acc;
    PADST *p;

    acc = 0;
    f_8C07A1D0(port);
    p = (PADST *)&g_8C21408C[port].w0;
    if (cnt <= p->a14[0]) {
        acc |= 256;
    }
    if (cnt <= p->a14[1]) {
        acc |= 512;
    }
    if (cnt <= p->a14[2]) {
        acc |= 1024;
    }
    if (cnt <= p->a14[3]) {
        acc |= 2048;
    }
    if (cnt <= p->a14[4]) {
        acc |= 4096;
    }
    if (cnt <= p->a14[5]) {
        acc |= 8192;
    }
    if (all) {
        if ((acc & btn) == btn) {
            return 1;
        }
    } else {
        if (btn & acc) {
            return 1;
        }
    }
    return 0;
}

/* debug: a port's two records and its state, on screen */
void f_8C07C100(void)
{
    long i;
    unsigned short y;
    unsigned short x;
    unsigned short cur;
    unsigned char cx;
    unsigned char cy;
    unsigned short btn;
    PADST *q;
    PADREC *p;

    y = 0;
    x = 0;
    if (g_8C35AB38[0] & 0x02000000) {
        if (g_8C2174FC >= 8) {
            g_8C2174FC = 0;
        }
        btn = f_8C07A52A(2, 2);
        if (btn & 1) {
            g_8C2174FC--;
            if (g_8C2174FC == 255) {
                g_8C2174FC = 7;
            }
        }
        if (btn & 2) {
            g_8C2174FC++;
            if (g_8C2174FC == 8) {
                g_8C2174FC = 0;
            }
        }
        "PORT %02d";            /* left over: no code uses it, but it holds its place among the
                                 * constants (a print taken out by a macro, most likely) */
        cur = g_8C21408C[g_8C2174FC].n;
        p = &g_8C21408C[g_8C2174FC];
        for (i = 0; i < 64; i++) {
            cx = i / 32 * 11;
            cy = i % 32;
            njPrintColor(-1);
            if (cur == i) {
                njPrintColor(0xFFFF0000);
                njPrint(LOC(cy + 12, cx + 22), ">");
            }
            y = g_8C21408C[g_8C2174FC].rec[i].y;
            x = g_8C21408C[g_8C2174FC].rec[i].x;
            njPrint(LOC(cy + 12, cx + 23), "%04X,%04X", x, y);
        }
        cur = g_8C21408C[g_8C2174FC].n2;
        for (i = 0; i < 64; i++) {
            cx = i / 32 * 11;
            cy = i % 32;
            njPrintColor(-1);
            if (cur == i) {
                njPrintColor(0xFFFF0000);
                njPrint(LOC(cy + 12, cx + 45), ">");
            }
            y = g_8C21408C[g_8C2174FC].rec2[i].y;
            x = g_8C21408C[g_8C2174FC].rec2[i].x;
            njPrint(LOC(cy + 12, cx + 46), "%04X,%04X", x, y);
        }
        q = (PADST *)&p->w0;
        njPrintColor(-1);
        cx = 0;
        cy = 33;
        njPrint(LOC(cy + 12, cx + 23), "Bef:%04X", q->w2);
        njPrint(LOC(cy + 13, cx + 23), "Now:%04X", q->w4);
        njPrint(LOC(cy + 14, cx + 23), "OnT:%04X", q->w6);
        njPrint(LOC(cy + 15, cx + 23), "OfT:%04X", q->w8);
        njPrint(LOC(cy + 16, cx + 23), "Stu:%04X", q->w0);
        njPrint(LOC(cy + 12, cx + 33), "BtnA:%04X", q->a14[0]);
        njPrint(LOC(cy + 13, cx + 33), "BtnB:%04X", q->a14[1]);
        njPrint(LOC(cy + 14, cx + 33), "BtnC:%04X", q->a14[2]);
        njPrint(LOC(cy + 15, cx + 33), "BtnD:%04X", q->a14[3]);
        njPrint(LOC(cy + 16, cx + 33), "BtnE:%04X", q->a14[4]);
        njPrint(LOC(cy + 17, cx + 33), "BtnF:%04X", q->a14[5]);
        njPrint(LOC(cy + 12, cx + 45), "%02X", p->w542);
    }
}

/* reads the third set of ports from the board, as f_8C07AF54 does the second */
void f_8C07C620(long port)
{
    long tbl[4] = {0, 1, 2, 3};
    SX_BUTTONS *per;
    unsigned long on;
    unsigned short bits;
    PADREC *p;
    PADST *q;

    bits = 0;
#ifdef KOFXI_PORT
    if (port < 4) {             /* the table has four */
#else
    if (port <= 4) {
#endif
        per = sxInputGetPlayer(tbl[port]);
        on = per->on;
    } else {
        on = 0;
    }
    q = (PADST *)(p = &g_8C2151FC[port]);
    if (on & 1) {
        bits |= 1;
    }
    if (on & 2) {
        bits |= 2;
    }
    if (on & 4) {
        bits |= 4;
    }
    if (on & 8) {
        bits |= 8;
    }
    if (on & 16) {
        bits |= 256;
    }
    if (on & 32) {
        bits |= 512;
    }
    if (on & 64) {
        bits |= 1024;
    }
    if (on & 128) {
        bits |= 2048;
    }
    if (on & 256) {
        bits |= 4096;
    }
    if (on & 0x8000) {
        bits |= 8192;
    }
    q->w2 = q->w4;
    q->w4 = bits;
    q->w6 = (q->w2 ^ q->w4) & q->w4;
    q->w8 = (q->w2 ^ q->w4) & q->w2;
    q->w12 = 0;
    if (q->w6 | q->w8) {
        p->w544 = 16;
        p->w546 = 0;
    }
    if (p->w546 == 0) {
        q->w10 = q->w4;
    } else {
        q->w10 = 0;
    }
}

short f_8C07C7C2(long port, long which)
{
    PADREC *p;

    p = (PADREC *)&g_8C2151FC[port].w0;
    switch (which) {
    case 0:
        return p->w2;
    case 1:
        return p->w4;
    case 2:
        return p->w6;
    case 3:
        return p->w8;
    case 4:
        return p->w0;
    case 7:
        return p->w10;
    case 8:
        return p->w12;
    default:
        return 0;
    }
}
