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
    unsigned char flips;        /* 140: 2 facing left */
    char pad141[79];
    long port;                  /* 220 */
} PLR;

/* the bits of a player slot (504 bytes) this file reads */
typedef struct {
    char pad0[104];
    long tasks[3];              /* 104 */
    char pad116[388];
} PSLOT;

extern unsigned char g_sides_playing;
extern unsigned char g_sides_out;
extern PSLOT g_teams[];
extern unsigned long g_debug_bits[];

void njPrint(long loc, const char *fmt, ...);

int rand(void);
PLR *side_fighter(long player);
unsigned char other_side(long player);
void pad_clear(long port, long mode);
void pad_read_port(long port);
void pad_to_game(long port);
void pad_release_counts(long port);
void pad_buttons_clear(long port);

/* the file's variables, in the order they have in RAM (8C21408C-8C217500) */
PADREC g_pads[8];
PADREC g_pads_third[8];
PADREC g_pads_board[8];
unsigned short g_pad_history[8][2];
unsigned char g_debug_pad_row;

void pad_check_port(long port)
{
    if (port == 1) {
        port = 5;
    }
}

/* clears every port */
void pads_clear(void)
{
    long i;

    for (i = 0; i < 8; i++) {
        pad_clear(i, 255);
    }
}

/* resets a port: 1 its buttons, 2 its record (keeping the last entry), 3 the second record,
 * 4 ... ; any other mode all of it */
void pad_clear(long port, long mode)
{
    long i;
    PADREC *p;
    PREC *a;
    PREC *b;
    short *c;
    PREC sv;

    p = &g_pads[port];
    a = p->rec;
    b = p->rec2;
    c = p->a548;
    pad_check_port(port);
    switch (mode) {
    case 1:
        pad_buttons_clear(port);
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
        pad_buttons_clear(port);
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

long pad_of(long x)
{
    long r;

    r = x & 3;
    if (x & 512) {
        r += 4;
    }
    return r;
}

void pad_buttons_clear(long port)
{
    long i;
    PADREC *p;
    short *q;

    p = (PADREC *)&g_pads[port].w0;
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

short pad_read(long port, long which)
{
    PADREC *p;

    pad_check_port(port);
    p = (PADREC *)&g_pads[port].w0;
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

short pad_read_board(long port, long which)
{
    PADREC *p;

    p = (PADREC *)&g_pads_board[port].w0;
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
short pad_read_back(long port, long which, long back)
{
    PADST st;
    unsigned short cur;
    unsigned short prev;
    PADREC *p;
    PADST t;
    long i;

    pad_check_port(port);
    p = &g_pads[port];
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
long pad_last_press(long port, long which)
{
    PADST st;
    unsigned short cur;
    unsigned short prev;
    unsigned short i;
    PADREC *p;

    pad_check_port(port);
    p = &g_pads[port];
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
short pad_read_back2(long port, long which, long back)
{
    PADST st;
    unsigned short cur;
    unsigned short prev;
    PADREC *p;
    long i;
    PADST t;

    pad_check_port(port);
    p = &g_pads[port];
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
void pads_frame(void)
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
    mask = g_sides_playing | g_sides_out;
    for (i = 0; i < 8; i++) {
        seen[i] = -1;
    }
    for (k = 0; k < 4; k++) {
        if ((a = side_fighter(k)) != 0) {
            port = pad_of(a->port);
            p = &g_pads[port];
            q = (PADST *)&g_pads[port];
            if (!(q->w0 & 16)) {
                other = other_side(k);
                b = side_fighter(other);
                if (a && b) {
                    if (a->x > b->x) {
                        q->w0 |= 1;
                    }
                    if (a->x < b->x) {
                        q->w0 &= 0xFFFE;
                    }
                    if (a->x == b->x) {
                        if (a->flips & 2) {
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
            x = g_teams[k].tasks[j];
            if (x) {
                code = (k << 2) & 12 | (j << 4) & 48 | k & 3 | 256;
                port = pad_of(code);
                if (seen[port] == -1) {
                    p = &g_pads[port];
                    q = (PADST *)&g_pads[port];
                    if (!(q->w0 & 16)) {
                        a = side_fighter(k);
                        other = other_side(k);
                        b = side_fighter(other);
                        if (a && b) {
                            if (a->x > b->x) {
                                q->w0 |= 1;
                            }
                            if (a->x < b->x) {
                                q->w0 &= 0xFFFE;
                            }
                            if (a->x == b->x) {
                                if (a->flips & 2) {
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
        p = &g_pads[port];
        q = (PADST *)&g_pads[port].w0;
        p->w546++;
        if (p->w546 >= p->w544) {
            p->w546 = 0;
            p->w544 = 8;
        }
        pad_read_port(port);
        if (seen[port] == -1) {
            seen[port] = port;
            q->w0 &= 0xFFFE;
        }
        p->w556 = 0;
        if ((1 << seen[port]) & mask) {
            if (port < 4) {
                pad_to_game(port);
            }
        }
    }
}

/* clears every port's buttons */
void pads_release(void)
{
    long i;

    for (i = 0; i < 8; i++) {
        pad_release_counts(i);
    }
}

void pad_to_game_unless_fed(long port)
{
    PADREC *p;

    p = &g_pads[port];
    if (p->w556 == 0) {
        pad_to_game(port);
    }
}

/* reads a port's buttons from the board */
void pad_read_port(long port)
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
    q = (PADST *)(p = &g_pads_board[port]);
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
void pad_to_game(long port)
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

    p = &g_pads[port];
    b = (PADST *)&g_pads_board[port].w0;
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
    map[g_backup.btn[0]] = 256;
    map[g_backup.btn[1]] = 512;
    map[g_backup.btn[2]] = 1024;
    map[g_backup.btn[3]] = 2048;
    map[g_backup.btn[4]] = 4096;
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
        g_pad_history[port][i - 1] = g_pad_history[port][i];
    }
    g_pad_history[port][1] = t.w6 & 0x3F00;
    for (i = 0; i < 2; i++) {
        x262 |= g_pad_history[port][i];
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
void pad_release_counts(long port)
{
    PADST *p;

    p = (PADST *)&g_pads[port].w0;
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

void pad_lock_set(long port, short v)
{
    pad_check_port(port);
    g_pads[port].w0 = v;
}

void pad_lock(long port, short v)
{
    pad_check_port(port);
    g_pads[port].w0 |= v;
}

void pad_unlock(long port, short v)
{
    pad_check_port(port);
    g_pads[port].w0 &= ~v;
}

/* feeds a port by hand: buttons btn held for cnt frames */
void pad_feed(long port, unsigned short btn, unsigned short cnt)
{
    unsigned short acc;
    long i;
    long l16;
    long n;
    unsigned short idx;
    PADREC *p;
    PADST *q;

    acc = 0;
    pad_check_port(port);
    p = &g_pads[port];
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
        acc |= g_pad_history[port][i];
        g_pad_history[port][i] = *(&g_pad_history[port][i] + 1);
    }
    g_pad_history[port][1] = btn;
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
long buttons_match(unsigned short a, unsigned short b, unsigned short c, short d)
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
long pad_is_held(long port, unsigned short btn, unsigned short cnt, char all)
{
    unsigned short acc;
    PADST *p;

    acc = 0;
    pad_check_port(port);
    p = (PADST *)&g_pads[port].w0;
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
void debug_pad_records(void)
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
    if (g_debug_bits[0] & 0x02000000) {
        if (g_debug_pad_row >= 8) {
            g_debug_pad_row = 0;
        }
        btn = pad_read_board(2, 2);
        if (btn & 1) {
            g_debug_pad_row--;
            if (g_debug_pad_row == 255) {
                g_debug_pad_row = 7;
            }
        }
        if (btn & 2) {
            g_debug_pad_row++;
            if (g_debug_pad_row == 8) {
                g_debug_pad_row = 0;
            }
        }
        "PORT %02d";            /* left over: no code uses it, but it holds its place among the
                                 * constants (a print taken out by a macro, most likely) */
        cur = g_pads[g_debug_pad_row].n;
        p = &g_pads[g_debug_pad_row];
        for (i = 0; i < 64; i++) {
            cx = i / 32 * 11;
            cy = i % 32;
            njPrintColor(-1);
            if (cur == i) {
                njPrintColor(0xFFFF0000);
                njPrint(LOC(cy + 12, cx + 22), ">");
            }
            y = g_pads[g_debug_pad_row].rec[i].y;
            x = g_pads[g_debug_pad_row].rec[i].x;
            njPrint(LOC(cy + 12, cx + 23), "%04X,%04X", x, y);
        }
        cur = g_pads[g_debug_pad_row].n2;
        for (i = 0; i < 64; i++) {
            cx = i / 32 * 11;
            cy = i % 32;
            njPrintColor(-1);
            if (cur == i) {
                njPrintColor(0xFFFF0000);
                njPrint(LOC(cy + 12, cx + 45), ">");
            }
            y = g_pads[g_debug_pad_row].rec2[i].y;
            x = g_pads[g_debug_pad_row].rec2[i].x;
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

/* reads the third set of ports from the board, as pad_read_port does the second */
void pad_read_port3(long port)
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
    q = (PADST *)(p = &g_pads_third[port]);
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

short pad_read3(long port, long which)
{
    PADREC *p;

    p = (PADREC *)&g_pads_third[port].w0;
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
