/* effect.c - what a move leaves on a fighter for a while: 32 effects, each with its start, its
 * step and its end, and the conditions that finish it
 * @base 8C0DC5DC */

/* an effect under way */
typedef struct {
    unsigned short w0;          /* 0: what finishes it: 1 being hit, 2 its time, 4 landing,
                                 * 16 the other landing, 64 dying, 128 the other dying... */
    unsigned short w2;          /* 2: and what has */
    short w4;                   /* 4: its time */
    short w6;                   /* 6: how long it has been going */
} EFFECT;

typedef struct {
    char unk0[16];
    char b16;                   /* 16 */
    char unk17[12];
    unsigned char b29;              /* 29 */
    char unk30[10];
} PART;

typedef struct {
    char unk0[156];
    long l156;                  /* 156: its data */
    char unk160[60];
    unsigned long l220;         /* 220: who it is */
    unsigned long l224;         /* 224: whose moves it has */
    unsigned long l228;         /* 228 */
    short w232;                 /* 232 */
    short w234;                 /* 234: the character */
    short w236;                 /* 236 */
    short w238;                 /* 238 */
    char unk240[7];
    char b247;                  /* 247 */
    unsigned long l248;         /* 248: the effects under way */
    unsigned char b252;         /* 252 */
    char unk253[3];
    EFFECT e[32];               /* 256 */
    char unk512[112];
    unsigned long l624;         /* 624 */
    char unk628[24];
    long l652;                  /* 652: its colours */
    char unk656[12];
    PART p[3];                  /* 668 */
    char unk788[376];
    unsigned long l1164[5];     /* 1164: flags */
    char unk1184[8];
    short w1192;                /* 1192 */
    char unk1194[70];
    unsigned char b1264;        /* 1264 */
} FTR;

extern unsigned long g_8C35BF24;

void f_8C07BBA4(long side, long bits);
void f_8C07BBE0(long side, long bits);
char f_8C07EE94(short chr, char a, short b, short c, unsigned long effects);
FTR *f_8C0A3836(unsigned long id);
unsigned char f_8C0A4A38(unsigned long id);
void f_8C0B6DB0(unsigned long id, long a, long b, long c, long d, long e);
void f_8C0B6E26(unsigned long id);
long f_8C0BCA62(short chr);
void f_8C0CF610(void *a, long b, long c);

void f_8C0DCB70(FTR *o, unsigned short n);
void f_8C0DCB86(FTR *o, unsigned short n);
void f_8C0DCBCE(FTR *o, unsigned short n);
void f_8C0DCBF8(FTR *o, unsigned short n);
void f_8C0DCC16(FTR *o, unsigned short n);
void f_8C0DCC7A(FTR *o, unsigned short n);
void f_8C0DCCDC(FTR *o, unsigned short n);
void f_8C0DCD0C(FTR *o, unsigned short n);
void f_8C0DCD70(FTR *o, unsigned short n);
void f_8C0DCDA0(FTR *o, unsigned short n);
void f_8C0DCDD0(FTR *o, unsigned short n);
void f_8C0DCE5C(FTR *o, unsigned short n);
void f_8C0DCED0(FTR *o, unsigned short n);
void f_8C0DCF28(FTR *o, unsigned short n);
void f_8C0DCF70(FTR *o, unsigned short n);
void f_8C0DCFA8(FTR *o, unsigned short n);
void f_8C0DCFCA(FTR *o, unsigned short n);
void f_8C0DD010(FTR *o, unsigned short n);
void f_8C0DD048(FTR *o, unsigned short n);
void f_8C0DD066(FTR *o, unsigned short n);
void f_8C0DD0AE(FTR *o, unsigned short n);
void f_8C0DD0CE(FTR *o, unsigned short n);
void f_8C0DD0E4(FTR *o, unsigned short n);
void f_8C0DD12A(FTR *o, unsigned short n);
void f_8C0DD14A(FTR *o, unsigned short n);
void f_8C0DD160(FTR *o, unsigned short n);
void f_8C0DD1A6(FTR *o, unsigned short n);
void f_8C0DD1C6(FTR *o, unsigned short n);
void f_8C0DD1DC(FTR *o, unsigned short n);
void f_8C0DD222(FTR *o, unsigned short n);
void f_8C0DD242(FTR *o, unsigned short n);
void f_8C0DD258(FTR *o, unsigned short n);
void f_8C0DD29E(FTR *o, unsigned short n);
void f_8C0DD2BE(FTR *o, unsigned short n);
void f_8C0DD2D4(FTR *o, unsigned short n);
void f_8C0DD31A(FTR *o, unsigned short n);
void f_8C0DD344(FTR *o, unsigned short n);
void f_8C0DD362(FTR *o, unsigned short n);
void f_8C0DD3AA(FTR *o, unsigned short n);
void f_8C0DD3D4(FTR *o, unsigned short n);
void f_8C0DD3F2(FTR *o, unsigned short n);
void f_8C0DD484(FTR *o, unsigned short n);
void f_8C0DD4AA(FTR *o, unsigned short n);
void f_8C0DD590(FTR *o, unsigned short n);
void f_8C0DD5D8(FTR *o, unsigned short n);
void f_8C0DD624(FTR *o, unsigned short n);
void f_8C0DD65C(FTR *o, unsigned short n);
void f_8C0DD6A4(FTR *o, unsigned short n);
void f_8C0DD6F0(FTR *o, unsigned short n);
void f_8C0DD728(FTR *o, unsigned short n);
void f_8C0DD770(FTR *o, unsigned short n);
void f_8C0DD7BC(FTR *o, unsigned short n);
void f_8C0DD7F4(FTR *o, unsigned short n);
void f_8C0DD838(FTR *o, unsigned short n);
void f_8C0DD880(FTR *o, unsigned short n);
void f_8C0DD896(FTR *o, unsigned short n);
void f_8C0DD8DE(FTR *o, unsigned short n);
void f_8C0DD926(FTR *o, unsigned short n);
void f_8C0DD93C(FTR *o, unsigned short n);
void f_8C0DD96A(FTR *o, unsigned short n);
void f_8C0DD9B0(FTR *o, unsigned short n);
void f_8C0DD9C6(FTR *o, unsigned short n);
void f_8C0DD9F6(FTR *o, unsigned short n);
void f_8C0DDA5E(FTR *o, unsigned short n);
void f_8C0DDA74(FTR *o, unsigned short n);
void f_8C0DDAA0(FTR *o, unsigned short n);
void f_8C0DDB1A(FTR *o, unsigned short n);
void f_8C0DDB2E(FTR *o, unsigned short n);
void f_8C0DDB72(FTR *o, unsigned short n);
void f_8C0DDB94(FTR *o, unsigned short n);
void f_8C0DDBB2(FTR *o, unsigned short n);
void f_8C0DDC16(FTR *o, unsigned short n);
void f_8C0DDCE6(FTR *o, unsigned short n);
void f_8C0DDD18(FTR *o, unsigned short n);
void f_8C0DDD60(FTR *o, unsigned short n);
void f_8C0DDD8A(FTR *o, unsigned short n);
void f_8C0DDDA6(FTR *o, unsigned short n);
void f_8C0DDDEA(FTR *o, unsigned short n);
void f_8C0DDE14(FTR *o, unsigned short n);
void f_8C0DDE32(FTR *o, unsigned short n);
void f_8C0DDE96(FTR *o, unsigned short n);
void f_8C0DDEC6(FTR *o, unsigned short n);
void f_8C0DDEF6(FTR *o, unsigned short n);
void f_8C0DDF3E(FTR *o, unsigned short n);
void f_8C0DDF60(FTR *o, unsigned short n);
void f_8C0DDF7E(FTR *o, unsigned short n);
void f_8C0DDFC4(FTR *o, unsigned short n);
void f_8C0DDFE4(FTR *o, unsigned short n);
void f_8C0DCAA8(FTR *o, unsigned long n);
void f_8C0DCB04(FTR *o, long i);

/* each effect's start */
void (*g_8C131AA8[32])(FTR *o, unsigned short n) = {
    f_8C0DCB86, f_8C0DCC16, f_8C0DCD0C, f_8C0DCDD0,
    f_8C0DCF28, f_8C0DCFCA, f_8C0DD066, f_8C0DD0E4,
    f_8C0DD160, f_8C0DD1DC, f_8C0DD258, f_8C0DD2D4,
    f_8C0DD362, f_8C0DD3F2, f_8C0DD590, f_8C0DD65C,
    f_8C0DD728, f_8C0DD7F4, f_8C0DD896, f_8C0DD93C,
    f_8C0DD9C6, f_8C0DDA74, f_8C0DDB2E, f_8C0DDBB2,
    f_8C0DDD18, f_8C0DDDA6, f_8C0DDE32, f_8C0DDEF6,
    f_8C0DDF7E, f_8C0DCB70, f_8C0DCB70, f_8C0DCB70,
};

/* each one's step */
void (*g_8C131B28[32])(FTR *o, unsigned short n) = {
    f_8C0DCBCE, f_8C0DCC7A, f_8C0DCD70, f_8C0DCE5C,
    f_8C0DCF70, f_8C0DD010, f_8C0DD0AE, f_8C0DD12A,
    f_8C0DD1A6, f_8C0DD222, f_8C0DD29E, f_8C0DD31A,
    f_8C0DD3AA, f_8C0DD484, f_8C0DD5D8, f_8C0DD6A4,
    f_8C0DD770, f_8C0DD838, f_8C0DD8DE, f_8C0DD96A,
    f_8C0DD9F6, f_8C0DDAA0, f_8C0DDB72, f_8C0DDC16,
    f_8C0DDD60, f_8C0DDDEA, f_8C0DDE96, f_8C0DDF3E,
    f_8C0DDFC4, f_8C0DCB70, f_8C0DCB70, f_8C0DCB70,
};

/* and its end */
void (*g_8C131BA8[32])(FTR *o, unsigned short n) = {
    f_8C0DCBF8, f_8C0DCCDC, f_8C0DCDA0, f_8C0DCED0,
    f_8C0DCFA8, f_8C0DD048, f_8C0DD0CE, f_8C0DD14A,
    f_8C0DD1C6, f_8C0DD242, f_8C0DD2BE, f_8C0DD344,
    f_8C0DD3D4, f_8C0DD4AA, f_8C0DD624, f_8C0DD6F0,
    f_8C0DD7BC, f_8C0DD880, f_8C0DD926, f_8C0DD9B0,
    f_8C0DDA5E, f_8C0DDB1A, f_8C0DDB94, f_8C0DDCE6,
    f_8C0DDD8A, f_8C0DDE14, f_8C0DDEC6, f_8C0DDF60,
    f_8C0DDFE4, f_8C0DCB70, f_8C0DCB70, f_8C0DCB70,
};

void f_8C0DC5DC(FTR *o)
{
    long i;

    o->l248 = 0;
    o->b252 = 0;
    for (i = 0; i < 32; i++) {
        o->e[i].w4 = 0;
        o->e[i].w0 = 0;
        o->e[i].w2 = 0;
        o->e[i].w6 = 0;
    }
}

/* effects begin */
void f_8C0DC65A(FTR *o, unsigned long n)
{
    long i;

    o->l248 |= n;
    for (i = 0; i < 32; i++) {
        if ((1 << i) & n) {
            g_8C131AA8[i](o, i);
        }
    }
    return;
}

/* once a frame: those that go on, and those that are over */
void f_8C0DC6B4(FTR *o)
{
    long i;
    unsigned short w;
    unsigned long done = 0;
    FTR *p;
    char hold;

    o->b252 = 0;
    o->l1164[4] |= 0x80000;
    o->l1164[3] &= ~0x20000000;
    o->l1164[4] &= ~0x03C00000;
    o->l1164[4] &= ~0x78;
    f_8C0CF610(&o->l652, 0, 0);
    for (i = 0; i < 3; i++) {
        o->p[i].b16 = 1;
        o->p[i].b29 = 255;
    }
    for (i = 0; i < 32; i++) {
        if (o->l248 & (1 << i)) {
            f_8C0DCB04(o, i);
            w = o->e[i].w0;
            o->e[i].w2 = 0;
            if (w & 1) {
                if (o->l1164[0] & 0x8000) {
                    done |= 1 << i;
                    o->e[i].w2 |= 1;
                }
            }
            if (w & 2) {
                hold = 0;
                if ((o->l624 & 0x600) == 0x600) {
                    hold = 1;
                }
                if ((o->l624 & 0x3000) == 0x3000) {
                    hold = 1;
                }
                if ((o->l624 & 0x18000) == 0x18000) {
                    hold = 1;
                }
                if ((o->l624 & 0xC0000) == 0xC0000) {
                    hold = 1;
                }
                if (!hold) {
                    o->e[i].w4--;
                }
                if (o->e[i].w4 < 0) {
                    done |= 1 << i;
                    o->e[i].w2 |= 2;
                }
            }
            if (w & 4) {
                if (w & 8) {
                    if (o->l1164[2] & 1) {
                        done |= 1 << i;
                        o->e[i].w2 |= 4;
                    }
                }
            }
            if ((w & 16) && (w & 32)) {
                p = f_8C0A3836(o->l220);
                if (p->l1164[2] & 1) {
                    done |= 1 << i;
                    o->e[i].w2 |= 16;
                }
            }
            if (w & 512) {
                if (o->l1164[0] & 0x20000) {
                    done |= 1 << i;
                    o->e[i].w2 |= 512;
                }
            }
            if (w & 64) {
                if (o->b1264 & 128) {
                    done |= 1 << i;
                    o->e[i].w2 |= 64;
                }
            }
            if (w & 128) {
                p = f_8C0A3836(o->l220);
                if (p->b1264 & 128) {
                    done |= 1 << i;
                    o->e[i].w2 |= 128;
                }
            }
            if (w & 1024) {
                if (g_8C35BF24 & 0x10100) {
                    done |= 1 << i;
                    o->e[i].w2 |= 1024;
                }
            }
            if (!((1 << i) & done)) {
                g_8C131B28[i](o, i);
            }
        }
    }
    if (done) {
        f_8C0DCAA8(o, done);
    }
    return;
}

/* effects end */
void f_8C0DCAA8(FTR *o, unsigned long n)
{
    long i;

    o->l248 &= ~n;
    for (i = 0; i < 32; i++) {
        if ((1 << i) & n) {
            g_8C131BA8[i](o, i);
        }
    }
    return;
}

/* the landings only count once in the air */
void f_8C0DCB04(FTR *o, long i)
{
    FTR *p;

    if (!(o->l1164[2] & 1)) {
        o->e[i].w0 |= 8;
    }
    p = f_8C0A3836(o->l220);
    if (!(p->l1164[2] & 1)) {
        o->e[i].w0 |= 32;
    }
    return;
}

/* 29 to 31: none */
void f_8C0DCB70(FTR *o, unsigned short n)
{
    return;
}

/* effect 0 */
void f_8C0DCB86(FTR *o, unsigned short n)
{
    o->e[n].w0 = 1603;
    o->e[n].w4 = 900;
    return;
}

void f_8C0DCBCE(FTR *o, unsigned short n)
{
    f_8C0CF610(&o->l652, 0, 17);
    return;
}

void f_8C0DCBF8(FTR *o, unsigned short n)
{
    return;
}

/* effect 1 */
void f_8C0DCC16(FTR *o, unsigned short n)
{
    o->e[n].w0 = 579;
    o->e[n].w4 = 300;
    o->b247 = 1;
    o->l1164[3] |= 64;
    return;
}

void f_8C0DCC7A(FTR *o, unsigned short n)
{
    o->b247 = 1;
    o->l1164[3] |= 64;
    f_8C0CF610(&o->l652, 0, 23);
    o->l1164[4] |= 0x04000000;
    return;
}

void f_8C0DCCDC(FTR *o, unsigned short n)
{
    o->b247 = 0;
    o->l1164[3] |= 64;
    return;
}

/* effect 2 */
void f_8C0DCD0C(FTR *o, unsigned short n)
{
    o->e[n].w0 = 579;
    o->e[n].w4 = 480;
    o->b247 = 1;
    o->l1164[3] |= 64;
    return;
}

void f_8C0DCD70(FTR *o, unsigned short n)
{
    o->b247 = 1;
    o->l1164[3] |= 64;
    return;
}

void f_8C0DCDA0(FTR *o, unsigned short n)
{
    o->b247 = 0;
    o->l1164[3] |= 64;
    return;
}

/* effect 3 */
void f_8C0DCDD0(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 300;
    o->b247 = 1;
    o->l1164[3] |= 64;
    f_8C0B6DB0(o->l220, 1, 4, 48, 8, 1);
    return;
}

void f_8C0DCE5C(FTR *o, unsigned short n)
{
    o->b247 = 1;
    o->l1164[3] |= 64;
    o->l1164[3] |= 0x20000000;
    f_8C0CF610(&o->l652, 0, 23);
    o->l1164[4] |= 0x04000000;
    return;
}

void f_8C0DCED0(FTR *o, unsigned short n)
{
    o->b247 = 0;
    o->l1164[3] |= 64;
    f_8C0B6E26(o->l220);
    o->l1164[3] &= ~512;
    return;
}

/* effect 4 */
void f_8C0DCF28(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 300;
    return;
}

void f_8C0DCF70(FTR *o, unsigned short n)
{
    o->l1164[4] &= ~0x80000;
    f_8C0CF610(&o->l652, 0, 31);
    return;
}

void f_8C0DCFA8(FTR *o, unsigned short n)
{
    return;
}

/* effect 5 */
void f_8C0DCFCA(FTR *o, unsigned short n)
{
    o->e[n].w0 = 66;
    o->e[n].w4 = 600;
    return;
}

void f_8C0DD010(FTR *o, unsigned short n)
{
    o->l1164[4] |= 0x78;
    f_8C0CF610(&o->l652, 0, 40);
    return;
}

void f_8C0DD048(FTR *o, unsigned short n)
{
    return;
}

/* effect 6 */
void f_8C0DD066(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 600;
    return;
}

void f_8C0DD0AE(FTR *o, unsigned short n)
{
    o->b252 |= 1;
    return;
}

void f_8C0DD0CE(FTR *o, unsigned short n)
{
    return;
}

/* effect 7 */
void f_8C0DD0E4(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 600;
    return;
}

void f_8C0DD12A(FTR *o, unsigned short n)
{
    o->b252 |= 2;
    return;
}

void f_8C0DD14A(FTR *o, unsigned short n)
{
    return;
}

/* effect 8 */
void f_8C0DD160(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 600;
    return;
}

void f_8C0DD1A6(FTR *o, unsigned short n)
{
    o->b252 |= 4;
    return;
}

void f_8C0DD1C6(FTR *o, unsigned short n)
{
    return;
}

/* effect 9 */
void f_8C0DD1DC(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 600;
    return;
}

void f_8C0DD222(FTR *o, unsigned short n)
{
    o->b252 |= 8;
    return;
}

void f_8C0DD242(FTR *o, unsigned short n)
{
    return;
}

/* effect 10 */
void f_8C0DD258(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 600;
    return;
}

void f_8C0DD29E(FTR *o, unsigned short n)
{
    o->b252 |= 16;
    return;
}

void f_8C0DD2BE(FTR *o, unsigned short n)
{
    return;
}

/* effect 11 */
void f_8C0DD2D4(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 300;
    return;
}

void f_8C0DD31A(FTR *o, unsigned short n)
{
    f_8C0CF610(&o->l652, 0, 21);
    return;
}

void f_8C0DD344(FTR *o, unsigned short n)
{
    return;
}

/* effect 12 */
void f_8C0DD362(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 300;
    return;
}

void f_8C0DD3AA(FTR *o, unsigned short n)
{
    f_8C0CF610(&o->l652, 0, 22);
    return;
}

void f_8C0DD3D4(FTR *o, unsigned short n)
{
    return;
}

/* effect 13 */
void f_8C0DD3F2(FTR *o, unsigned short n)
{
    FTR *p;

    o->e[n].w0 = 1607;
    o->e[n].w4 = 600;
    o->l1164[3] |= 0x08000000;
    p = f_8C0A3836(o->l220);
    o->l224 = p->l220;
    o->w232 = 0;
    return;
}

void f_8C0DD484(FTR *o, unsigned short n)
{
    o->l1164[4] |= 0x70;
    return;
}

void f_8C0DD4AA(FTR *o, unsigned short n)
{
    o->l1164[3] |= 0x08000000;
    o->l224 = o->l220;
    o->l1164[4] &= ~0x70;
    if (o->e[n].w2 & 2) {
        o->w232 = 205;
    } else {
        o->w232 = 0;
        o->l228 = o->l224;
        o->w234 = f_8C0A4A38(o->l228);
        o->l156 = f_8C0BCA62(o->w234);
        o->l1164[3] &= ~0x08000000;
    }
    return;
}

/* effect 14 */
void f_8C0DD590(FTR *o, unsigned short n)
{
    o->e[n].w0 = 535;
    o->e[n].w4 = 300;
    return;
}

void f_8C0DD5D8(FTR *o, unsigned short n)
{
    long k;

    k = (o->l220 & 12) >> 2;
    f_8C07BBA4(k, 4);
    f_8C0CF610(&o->l652, 0, 18);
    return;
}

void f_8C0DD624(FTR *o, unsigned short n)
{
    long k;

    k = (o->l220 & 12) >> 2;
    f_8C07BBE0(k, 4);
    return;
}

/* effect 15 */
void f_8C0DD65C(FTR *o, unsigned short n)
{
    o->e[n].w0 = 535;
    o->e[n].w4 = 300;
    return;
}

void f_8C0DD6A4(FTR *o, unsigned short n)
{
    long k;

    k = (o->l220 & 12) >> 2;
    f_8C07BBA4(k, 2);
    f_8C0CF610(&o->l652, 0, 19);
    return;
}

void f_8C0DD6F0(FTR *o, unsigned short n)
{
    long k;

    k = (o->l220 & 12) >> 2;
    f_8C07BBE0(k, 2);
    return;
}

/* effect 16 */
void f_8C0DD728(FTR *o, unsigned short n)
{
    o->e[n].w0 = 535;
    o->e[n].w4 = 300;
    return;
}

void f_8C0DD770(FTR *o, unsigned short n)
{
    long k;

    k = (o->l220 & 12) >> 2;
    f_8C07BBA4(k, 8);
    f_8C0CF610(&o->l652, 0, 20);
    return;
}

void f_8C0DD7BC(FTR *o, unsigned short n)
{
    long k;

    k = (o->l220 & 12) >> 2;
    f_8C07BBE0(k, 8);
    return;
}

/* effect 17 */
void f_8C0DD7F4(FTR *o, unsigned short n)
{
    o->e[n].w0 = 4;
    o->e[n].w4 = 0;
    return;
}

void f_8C0DD838(FTR *o, unsigned short n)
{
    long i;

    for (i = 1; i < 3; i++) {
        o->p[i].b16 = 0;
    }
    return;
}

void f_8C0DD880(FTR *o, unsigned short n)
{
    return;
}

/* effect 18 */
void f_8C0DD896(FTR *o, unsigned short n)
{
    o->e[n].w0 = 519;
    o->e[n].w4 = 600;
    return;
}

void f_8C0DD8DE(FTR *o, unsigned short n)
{
    long i;

    for (i = 0; i < 3; i++) {
        o->p[i].b29 = 51;
    }
    return;
}

void f_8C0DD926(FTR *o, unsigned short n)
{
    return;
}

/* effect 19 */
void f_8C0DD93C(FTR *o, unsigned short n)
{
    o->e[n].w0 = 704;
    return;
}

void f_8C0DD96A(FTR *o, unsigned short n)
{
    o->l1164[4] |= 0x03C00000;
    f_8C0CF610(&o->l652, 0, 41);
    return;
}

void f_8C0DD9B0(FTR *o, unsigned short n)
{
    return;
}

/* effect 20 */
void f_8C0DD9C6(FTR *o, unsigned short n)
{
    o->e[n].w6 = 0;
    return;
}

void f_8C0DD9F6(FTR *o, unsigned short n)
{
    if (o->e[n].w6 % 8 == 0) {
        o->w1192++;
    }
    o->e[n].w6++;
    return;
}

void f_8C0DDA5E(FTR *o, unsigned short n)
{
    return;
}

/* effect 21 */
void f_8C0DDA74(FTR *o, unsigned short n)
{
    o->e[n].w6 = 0;
    return;
}

void f_8C0DDAA0(FTR *o, unsigned short n)
{
    if (o->l220 & 512) {
        if (o->e[n].w6 % 8 == 0) {
            o->w1192++;
        }
        o->e[n].w6++;
    }
    return;
}

void f_8C0DDB1A(FTR *o, unsigned short n)
{
    return;
}

/* effect 22 */
void f_8C0DDB2E(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 60;
    return;
}

void f_8C0DDB72(FTR *o, unsigned short n)
{
    o->l1164[4] |= 0x04000000;
    return;
}

void f_8C0DDB94(FTR *o, unsigned short n)
{
    return;
}

/* effect 23 */
void f_8C0DDBB2(FTR *o, unsigned short n)
{
    o->e[n].w0 = 579;
    o->e[n].w4 = 300;
    o->b247 = 1;
    o->l1164[3] |= 64;
    return;
}

void f_8C0DDC16(FTR *o, unsigned short n)
{
    char r;

    r = 0;
    o->l1164[4] &= ~0x80000;
    o->b247 = 1;
    o->l1164[3] |= 64;
    f_8C0CF610(&o->l652, 0, 23);
    r = f_8C07EE94(o->w234, o->b247, o->w238, o->w236, o->l248);
    if (o->l1164[3] & 0x80000000) {
        o->e[23].w4 -= 50;
        o->e[24].w4 -= 50;
        o->e[27].w4 -= 50;
    }
    return;
}

void f_8C0DDCE6(FTR *o, unsigned short n)
{
    o->b247 = 0;
    o->l1164[3] |= 64;
    return;
}

/* effect 24 */
void f_8C0DDD18(FTR *o, unsigned short n)
{
    o->e[n].w0 = 579;
    o->e[n].w4 = 480;
    return;
}

void f_8C0DDD60(FTR *o, unsigned short n)
{
    f_8C0CF610(&o->l652, 0, 23);
    return;
}

void f_8C0DDD8A(FTR *o, unsigned short n)
{
    return;
}

/* effect 25 */
void f_8C0DDDA6(FTR *o, unsigned short n)
{
    o->e[n].w0 = 64;
    o->e[n].w4 = 0;
    return;
}

void f_8C0DDDEA(FTR *o, unsigned short n)
{
    f_8C0CF610(&o->l652, 0, 32);
    return;
}

void f_8C0DDE14(FTR *o, unsigned short n)
{
    return;
}

/* effect 26 */
void f_8C0DDE32(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 480;
    o->b247 = 1;
    o->l1164[3] |= 64;
    return;
}

void f_8C0DDE96(FTR *o, unsigned short n)
{
    o->b247 = 1;
    o->l1164[3] |= 64;
    return;
}

void f_8C0DDEC6(FTR *o, unsigned short n)
{
    o->b247 = 0;
    o->l1164[3] |= 64;
    return;
}

/* effect 27 */
void f_8C0DDEF6(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 300;
    return;
}

void f_8C0DDF3E(FTR *o, unsigned short n)
{
    o->l1164[4] |= 0x04000000;
    return;
}

void f_8C0DDF60(FTR *o, unsigned short n)
{
    return;
}

/* effect 28 */
void f_8C0DDF7E(FTR *o, unsigned short n)
{
    o->e[n].w0 = 704;
    o->e[n].w4 = 0;
    return;
}

void f_8C0DDFC4(FTR *o, unsigned short n)
{
    o->b252 |= 32;
    return;
}

void f_8C0DDFE4(FTR *o, unsigned short n)
{
    return;
}
