/* effect.c - what a move leaves on a fighter for a while: 32 effects, each with its start, its
 * step and its end, and the conditions that finish it
 * From kofxi-atomiswave's src/game/effect.c, the same game on another board. */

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
    int l156;                  /* 156: its data */
    char unk160[60];
    unsigned int l220;         /* 220: who it is */
    unsigned int l224;         /* 224: whose moves it has */
    unsigned int l228;         /* 228 */
    short w232;                 /* 232 */
    short w234;                 /* 234: the character */
    short w236;                 /* 236 */
    short w238;                 /* 238 */
    char unk240[7];
    char b247;                  /* 247 */
    unsigned int l248;         /* 248: the effects under way */
    unsigned char b252;         /* 252 */
    char unk253[3];
    EFFECT e[32];               /* 256 */
    char unk512[112];
    unsigned int l624;         /* 624 */
    char unk628[24];
    int l652;                  /* 652: its colours */
    char unk656[12];
    PART p[3];                  /* 668 */
    char unk788[376];
    unsigned int l1164[5];     /* 1164: flags */
    char unk1184[8];
    short w1192;                /* 1192 */
    char unk1194[70];
    unsigned char b1264;        /* 1264 */
} FTR;

extern unsigned int D_01D4D918;

void func_00173260(int side, unsigned short bits);
void func_001732C0(int side, int bits);
char func_00167E00(unsigned short chr, unsigned char a, unsigned short b, unsigned short c, unsigned int effects);
FTR *func_0018A010(unsigned int id);
unsigned char func_0018B4B0(unsigned int id);
void func_00161F40(unsigned int id, int a, int b, int c, int d, int e);
void func_00162030(unsigned int id);
int func_0018DA90(unsigned short chr);
void func_0012EFA0(void *a, int b, int c);

void func_0019C4E0(FTR *o, unsigned short n);
void func_0019C4F0(FTR *o, unsigned short n);
void func_0019C510(FTR *o, unsigned short n);
void func_0019C520(FTR *o, unsigned short n);
void func_0019C530_2(FTR *o, unsigned short n);
void func_0019C570(FTR *o, unsigned short n);
void func_0019C5D0(FTR *o, unsigned short n);
void func_0019C5F0(FTR *o, unsigned short n);
void func_0019C630(FTR *o, unsigned short n);
void func_0019C650(FTR *o, unsigned short n);
void func_0019C670(FTR *o, unsigned short n);
void func_0019C6C0(FTR *o, unsigned short n);
void func_0019C720(FTR *o, unsigned short n);
void func_0019C770(FTR *o, unsigned short n);
void func_0019C790(FTR *o, unsigned short n);
void func_0019C7C0(FTR *o, unsigned short n);
void func_0019C7D0(FTR *o, unsigned short n);
void func_0019C7F0(FTR *o, unsigned short n);
void func_0019C810(FTR *o, unsigned short n);
void func_0019C820(FTR *o, unsigned short n);
void func_0019C840(FTR *o, unsigned short n);
void func_0019C850(FTR *o, unsigned short n);
void func_0019C860(FTR *o, unsigned short n);
void func_0019C880(FTR *o, unsigned short n);
void func_0019C890(FTR *o, unsigned short n);
void func_0019C8A0(FTR *o, unsigned short n);
void func_0019C8C0(FTR *o, unsigned short n);
void func_0019C8D0(FTR *o, unsigned short n);
void func_0019C8E0(FTR *o, unsigned short n);
void func_0019C900(FTR *o, unsigned short n);
void func_0019C910(FTR *o, unsigned short n);
void func_0019C920(FTR *o, unsigned short n);
void func_0019C940(FTR *o, unsigned short n);
void func_0019C950(FTR *o, unsigned short n);
void func_0019C960(FTR *o, unsigned short n);
void func_0019C980(FTR *o, unsigned short n);
void func_0019C990(FTR *o, unsigned short n);
void func_0019C9A0(FTR *o, unsigned short n);
void func_0019C9C0(FTR *o, unsigned short n);
void func_0019C9D0(FTR *o, unsigned short n);
void func_0019C9E0(FTR *o, unsigned short n);
void func_0019CA40(FTR *o, unsigned short n);
void func_0019CA50(FTR *o, unsigned short n);
void func_0019CB00(FTR *o, unsigned short n);
void func_0019CB20(FTR *o, unsigned short n);
void func_0019CB70(FTR *o, unsigned short n);
void func_0019CB90(FTR *o, unsigned short n);
void func_0019CBB0(FTR *o, unsigned short n);
void func_0019CC00(FTR *o, unsigned short n);
void func_0019CC20(FTR *o, unsigned short n);
void func_0019CC40(FTR *o, unsigned short n);
void func_0019CC90(FTR *o, unsigned short n);
void func_0019CCB0(FTR *o, unsigned short n);
void func_0019CCD0(FTR *o, unsigned short n);
void func_0019CCE0(FTR *o, unsigned short n);
void func_0019CCF0(FTR *o, unsigned short n);
void func_0019CD10(FTR *o, unsigned short n);
void func_0019CD30(FTR *o, unsigned short n);
void func_0019CD40(FTR *o, unsigned short n);
void func_0019CD60(FTR *o, unsigned short n);
void func_0019CD80(FTR *o, unsigned short n);
void func_0019CD90(FTR *o, unsigned short n);
void func_0019CDB0(FTR *o, unsigned short n);
void func_0019CE00(FTR *o, unsigned short n);
void func_0019CE10(FTR *o, unsigned short n);
void func_0019CE30(FTR *o, unsigned short n);
void func_0019CE90(FTR *o, unsigned short n);
void func_0019CEA0(FTR *o, unsigned short n);
void func_0019CEC0(FTR *o, unsigned short n);
void func_0019CEE0(FTR *o, unsigned short n);
void func_0019C530(FTR *o, unsigned short n);
void func_0019CEF0(FTR *o, unsigned short n);
void func_0019CF40(FTR *o, unsigned short n);
void func_0019CFF0(FTR *o, unsigned short n);
void func_0019D010(FTR *o, unsigned short n);
void func_0019D030(FTR *o, unsigned short n);
void func_0019D040(FTR *o, unsigned short n);
void func_0019D050(FTR *o, unsigned short n);
void func_0019D070(FTR *o, unsigned short n);
void func_0019D080(FTR *o, unsigned short n);
void func_0019D090(FTR *o, unsigned short n);
void func_0019D0D0(FTR *o, unsigned short n);
void func_0019D0F0(FTR *o, unsigned short n);
void func_0019D110(FTR *o, unsigned short n);
void func_0019D130(FTR *o, unsigned short n);
void func_0019D150(FTR *o, unsigned short n);
void func_0019D160(FTR *o, unsigned short n);
void func_0019D180(FTR *o, unsigned short n);
void func_0019D190(FTR *o, unsigned short n);
void func_00184BB0(FTR *o, unsigned int n);
void func_00184C40(FTR *o, int i);

/* each effect's start */
void (*D_00366240[32])(FTR *o, unsigned short n) = {
    func_0019C4F0, func_0019C530_2, func_0019C5F0, func_0019C670,
    func_0019C770, func_0019C7D0, func_0019C820, func_0019C860,
    func_0019C8A0, func_0019C8E0, func_0019C920, func_0019C960,
    func_0019C9A0, func_0019C9E0, func_0019CB00, func_0019CB90,
    func_0019CC20, func_0019CCB0, func_0019CCF0, func_0019CD40,
    func_0019CD90, func_0019CE10, func_0019CEA0, func_0019CEF0,
    func_0019D010, func_0019D050, func_0019D090, func_0019D110,
    func_0019D160, func_0019C4E0, func_0019C4E0, func_0019C4E0,
};

/* each one's step */
void (*D_003662C0[32])(FTR *o, unsigned short n) = {
    func_0019C510, func_0019C570, func_0019C630, func_0019C6C0,
    func_0019C790, func_0019C7F0, func_0019C840, func_0019C880,
    func_0019C8C0, func_0019C900, func_0019C940, func_0019C980,
    func_0019C9C0, func_0019CA40, func_0019CB20, func_0019CBB0,
    func_0019CC40, func_0019CCD0, func_0019CD10, func_0019CD60,
    func_0019CDB0, func_0019CE30, func_0019CEC0, func_0019CF40,
    func_0019D030, func_0019D070, func_0019D0D0, func_0019D130,
    func_0019D180, func_0019C4E0, func_0019C4E0, func_0019C4E0,
};

/* and its end */
void (*D_00366340[32])(FTR *o, unsigned short n) = {
    func_0019C520, func_0019C5D0, func_0019C650, func_0019C720,
    func_0019C7C0, func_0019C810, func_0019C850, func_0019C890,
    func_0019C8D0, func_0019C910, func_0019C950, func_0019C990,
    func_0019C9D0, func_0019CA50, func_0019CB70, func_0019CC00,
    func_0019CC90, func_0019CCE0, func_0019CD30, func_0019CD80,
    func_0019CE00, func_0019CE90, func_0019CEE0, func_0019CFF0,
    func_0019D040, func_0019D080, func_0019D0F0, func_0019D150,
    func_0019D190, func_0019C4E0, func_0019C4E0, func_0019C4E0,
};

void func_00184700(FTR *o)
{
    int i;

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
void func_001847B0(FTR *o, unsigned int n)
{
    int i;

    o->l248 |= n;
    for (i = 0; i < 32; i++) {
        if (n & (1 << i)) {
            D_00366240[i](o, i);
        }
    }
    return;
}

/* once a frame: those that go on, and those that are over */
void func_00184840(FTR *o)
{
    int i;
    unsigned short w;
    unsigned int done = 0;
    FTR *p;
    unsigned char hold;

    o->b252 = 0;
    o->l1164[4] |= 0x80000;
    o->l1164[3] &= ~0x20000000;
    o->l1164[4] &= ~0x03C00000;
    o->l1164[4] &= ~0x78;
    func_0012EFA0(&o->l652, 0, 0);
    for (i = 0; i < 3; i++) {
        o->p[i].b16 = 1;
        o->p[i].b29 = 255;
    }
    for (i = 0; i < 32; i++) {
        if (o->l248 & (1 << i)) {
            func_00184C40(o, i);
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
                p = func_0018A010(o->l220);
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
                p = func_0018A010(o->l220);
                if (p->b1264 & 128) {
                    done |= 1 << i;
                    o->e[i].w2 |= 128;
                }
            }
            if (w & 1024) {
                if (D_01D4D918 & 0x10100) {
                    done |= 1 << i;
                    o->e[i].w2 |= 1024;
                }
            }
            if (!(done & (1 << i))) {
                D_003662C0[i](o, i);
            }
        }
    }
    if (done) {
        func_00184BB0(o, done);
    }
    return;
}

/* effects end */
void func_00184BB0(FTR *o, unsigned int n)
{
    int i;

    o->l248 &= ~n;
    for (i = 0; i < 32; i++) {
        if (n & (1 << i)) {
            D_00366340[i](o, i);
        }
    }
    return;
}

/* the landings only count once in the air */
void func_00184C40(FTR *o, int i)
{
    FTR *p;

    if (!(o->l1164[2] & 1)) {
        o->e[i].w0 |= 8;
    }
    p = func_0018A010(o->l220);
    if (!(p->l1164[2] & 1)) {
        o->e[i].w0 |= 32;
    }
    return;
}

/* 29 to 31: none */
void func_0019C4E0(FTR *o, unsigned short n)
{
    return;
}

/* effect 0 */
void func_0019C4F0(FTR *o, unsigned short n)
{
    o->e[n].w0 = 1603;
    o->e[n].w4 = 900;
    return;
}

void func_0019C510(FTR *o, unsigned short n)
{
    func_0012EFA0(&o->l652, 0, 17);
    return;
}

void func_0019C520(FTR *o, unsigned short n)
{
    return;
}

void func_0019C570(FTR *o, unsigned short n)
{
    o->b247 = 1;
    o->l1164[3] |= 64;
    func_0012EFA0(&o->l652, 0, 23);
    o->l1164[4] |= 0x04000000;
    return;
}

void func_0019C5D0(FTR *o, unsigned short n)
{
    o->b247 = 0;
    o->l1164[3] |= 64;
    return;
}

/* effect 2 */
void func_0019C5F0(FTR *o, unsigned short n)
{
    o->e[n].w0 = 579;
    o->e[n].w4 = 480;
    o->b247 = 1;
    o->l1164[3] |= 64;
    return;
}

void func_0019C630(FTR *o, unsigned short n)
{
    o->b247 = 1;
    o->l1164[3] |= 64;
    return;
}

void func_0019C650(FTR *o, unsigned short n)
{
    o->b247 = 0;
    o->l1164[3] |= 64;
    return;
}

/* effect 3 */
void func_0019C670(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 300;
    o->b247 = 1;
    o->l1164[3] |= 64;
    func_00161F40(o->l220, 1, 4, 48, 8, 1);
    return;
}

void func_0019C6C0(FTR *o, unsigned short n)
{
    o->b247 = 1;
    o->l1164[3] |= 64;
    o->l1164[3] |= 0x20000000;
    func_0012EFA0(&o->l652, 0, 23);
    o->l1164[4] |= 0x04000000;
    return;
}

void func_0019C720(FTR *o, unsigned short n)
{
    o->b247 = 0;
    o->l1164[3] |= 64;
    func_00162030(o->l220);
    o->l1164[3] &= ~512;
    return;
}

/* effect 4 */
void func_0019C770(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 300;
    return;
}

void func_0019C790(FTR *o, unsigned short n)
{
    o->l1164[4] &= ~0x80000;
    func_0012EFA0(&o->l652, 0, 31);
    return;
}

void func_0019C7C0(FTR *o, unsigned short n)
{
    return;
}

/* effect 5 */
void func_0019C7D0(FTR *o, unsigned short n)
{
    o->e[n].w0 = 66;
    o->e[n].w4 = 600;
    return;
}

void func_0019C7F0(FTR *o, unsigned short n)
{
    o->l1164[4] |= 0x78;
    func_0012EFA0(&o->l652, 0, 40);
    return;
}

void func_0019C810(FTR *o, unsigned short n)
{
    return;
}

/* effect 6 */
void func_0019C820(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 600;
    return;
}

void func_0019C840(FTR *o, unsigned short n)
{
    o->b252 |= 1;
    return;
}

void func_0019C850(FTR *o, unsigned short n)
{
    return;
}

/* effect 7 */
void func_0019C860(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 600;
    return;
}

void func_0019C880(FTR *o, unsigned short n)
{
    o->b252 |= 2;
    return;
}

void func_0019C890(FTR *o, unsigned short n)
{
    return;
}

/* effect 8 */
void func_0019C8A0(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 600;
    return;
}

void func_0019C8C0(FTR *o, unsigned short n)
{
    o->b252 |= 4;
    return;
}

void func_0019C8D0(FTR *o, unsigned short n)
{
    return;
}

/* effect 9 */
void func_0019C8E0(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 600;
    return;
}

void func_0019C900(FTR *o, unsigned short n)
{
    o->b252 |= 8;
    return;
}

void func_0019C910(FTR *o, unsigned short n)
{
    return;
}

/* effect 10 */
void func_0019C920(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 600;
    return;
}

void func_0019C940(FTR *o, unsigned short n)
{
    o->b252 |= 16;
    return;
}

void func_0019C950(FTR *o, unsigned short n)
{
    return;
}

/* effect 11 */
void func_0019C960(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 300;
    return;
}

void func_0019C980(FTR *o, unsigned short n)
{
    func_0012EFA0(&o->l652, 0, 21);
    return;
}

void func_0019C990(FTR *o, unsigned short n)
{
    return;
}

/* effect 12 */
void func_0019C9A0(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 300;
    return;
}

void func_0019C9C0(FTR *o, unsigned short n)
{
    func_0012EFA0(&o->l652, 0, 22);
    return;
}

void func_0019C9D0(FTR *o, unsigned short n)
{
    return;
}

/* effect 13 */
void func_0019C9E0(FTR *o, unsigned short n)
{
    FTR *p;

    o->e[n].w0 = 1607;
    o->e[n].w4 = 600;
    o->l1164[3] |= 0x08000000;
    p = func_0018A010(o->l220);
    o->l224 = p->l220;
    o->w232 = 0;
    return;
}

void func_0019CA40(FTR *o, unsigned short n)
{
    o->l1164[4] |= 0x70;
    return;
}

void func_0019CA50(FTR *o, unsigned short n)
{
    o->l1164[3] |= 0x08000000;
    o->l224 = o->l220;
    o->l1164[4] &= ~0x70;
    if (o->e[n].w2 & 2) {
        o->w232 = 205;
    } else {
        o->w232 = 0;
        o->l228 = o->l224;
        o->w234 = func_0018B4B0(o->l228);
        o->l156 = func_0018DA90(o->w234);
        o->l1164[3] &= ~0x08000000;
    }
    return;
}

/* effect 14 */
void func_0019CB00(FTR *o, unsigned short n)
{
    o->e[n].w0 = 535;
    o->e[n].w4 = 300;
    return;
}

void func_0019CB20(FTR *o, unsigned short n)
{
    int k;

    k = (o->l220 & 12) >> 2;
    func_00173260(k, 4);
    func_0012EFA0(&o->l652, 0, 18);
    return;
}

void func_0019CB70(FTR *o, unsigned short n)
{
    int k;

    k = (o->l220 & 12) >> 2;
    func_001732C0(k, 4);
    return;
}

/* effect 15 */
void func_0019CB90(FTR *o, unsigned short n)
{
    o->e[n].w0 = 535;
    o->e[n].w4 = 300;
    return;
}

void func_0019CBB0(FTR *o, unsigned short n)
{
    int k;

    k = (o->l220 & 12) >> 2;
    func_00173260(k, 2);
    func_0012EFA0(&o->l652, 0, 19);
    return;
}

void func_0019CC00(FTR *o, unsigned short n)
{
    int k;

    k = (o->l220 & 12) >> 2;
    func_001732C0(k, 2);
    return;
}

/* effect 16 */
void func_0019CC20(FTR *o, unsigned short n)
{
    o->e[n].w0 = 535;
    o->e[n].w4 = 300;
    return;
}

void func_0019CC40(FTR *o, unsigned short n)
{
    int k;

    k = (o->l220 & 12) >> 2;
    func_00173260(k, 8);
    func_0012EFA0(&o->l652, 0, 20);
    return;
}

void func_0019CC90(FTR *o, unsigned short n)
{
    int k;

    k = (o->l220 & 12) >> 2;
    func_001732C0(k, 8);
    return;
}

/* effect 17 */
void func_0019CCB0(FTR *o, unsigned short n)
{
    o->e[n].w0 = 4;
    o->e[n].w4 = 0;
    return;
}

void func_0019CCD0(FTR *o, unsigned short n)
{
    int i;

    for (i = 1; i < 3; i++) {
        o->p[i].b16 = 0;
    }
    return;
}

void func_0019CCE0(FTR *o, unsigned short n)
{
    return;
}

/* effect 18 */
void func_0019CCF0(FTR *o, unsigned short n)
{
    o->e[n].w0 = 519;
    o->e[n].w4 = 600;
    return;
}

void func_0019CD10(FTR *o, unsigned short n)
{
    int i;

    for (i = 0; i < 3; i++) {
        o->p[i].b29 = 51;
    }
    return;
}

void func_0019CD30(FTR *o, unsigned short n)
{
    return;
}

/* effect 19 */
void func_0019CD40(FTR *o, unsigned short n)
{
    o->e[n].w0 = 704;
    return;
}

void func_0019CD60(FTR *o, unsigned short n)
{
    o->l1164[4] |= 0x03C00000;
    func_0012EFA0(&o->l652, 0, 41);
    return;
}

void func_0019CD80(FTR *o, unsigned short n)
{
    return;
}

/* effect 20 */
void func_0019CD90(FTR *o, unsigned short n)
{
    o->e[n].w6 = 0;
    return;
}

void func_0019CDB0(FTR *o, unsigned short n)
{
    if (o->e[n].w6 % 8 == 0) {
        o->w1192++;
    }
    o->e[n].w6++;
    return;
}

void func_0019CE00(FTR *o, unsigned short n)
{
    return;
}

/* effect 21 */
void func_0019CE10(FTR *o, unsigned short n)
{
    o->e[n].w6 = 0;
    return;
}

void func_0019CE30(FTR *o, unsigned short n)
{
    if (o->l220 & 512) {
        if (o->e[n].w6 % 8 == 0) {
            o->w1192++;
        }
        o->e[n].w6++;
    }
    return;
}

void func_0019CE90(FTR *o, unsigned short n)
{
    return;
}

/* effect 22 */
void func_0019CEA0(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 60;
    return;
}

void func_0019CEC0(FTR *o, unsigned short n)
{
    o->l1164[4] |= 0x04000000;
    return;
}

void func_0019CEE0(FTR *o, unsigned short n)
{
    return;
}

/* effect 23 */
void func_0019C530(FTR *o, unsigned short n)
{
    o->e[n].w0 = 579;
    o->e[n].w4 = 300;
    o->b247 = 1;
    o->l1164[3] |= 64;
    return;
}

void func_0019CF40(FTR *o, unsigned short n)
{
    char r;

    r = 0;
    o->l1164[4] &= ~0x80000;
    o->b247 = 1;
    o->l1164[3] |= 64;
    func_0012EFA0(&o->l652, 0, 23);
    r = func_00167E00(o->w234, o->b247, o->w238, o->w236, o->l248);
    if (o->l1164[3] & 0x80000000) {
        o->e[23].w4 -= 50;
        o->e[24].w4 -= 50;
        o->e[27].w4 -= 50;
    }
    return;
}

void func_0019CFF0(FTR *o, unsigned short n)
{
    o->b247 = 0;
    o->l1164[3] |= 64;
    return;
}

/* effect 24 */
void func_0019D010(FTR *o, unsigned short n)
{
    o->e[n].w0 = 579;
    o->e[n].w4 = 480;
    return;
}

void func_0019D030(FTR *o, unsigned short n)
{
    func_0012EFA0(&o->l652, 0, 23);
    return;
}

void func_0019D040(FTR *o, unsigned short n)
{
    return;
}

/* effect 25 */
void func_0019D050(FTR *o, unsigned short n)
{
    o->e[n].w0 = 64;
    o->e[n].w4 = 0;
    return;
}

void func_0019D070(FTR *o, unsigned short n)
{
    func_0012EFA0(&o->l652, 0, 32);
    return;
}

void func_0019D080(FTR *o, unsigned short n)
{
    return;
}

/* effect 26 */
void func_0019D090(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 480;
    o->b247 = 1;
    o->l1164[3] |= 64;
    return;
}

void func_0019D0D0(FTR *o, unsigned short n)
{
    o->b247 = 1;
    o->l1164[3] |= 64;
    return;
}

void func_0019D0F0(FTR *o, unsigned short n)
{
    o->b247 = 0;
    o->l1164[3] |= 64;
    return;
}

/* effect 27 */
void func_0019D110(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 300;
    return;
}

void func_0019D130(FTR *o, unsigned short n)
{
    o->l1164[4] |= 0x04000000;
    return;
}

void func_0019D150(FTR *o, unsigned short n)
{
    return;
}

/* effect 28 */
void func_0019D160(FTR *o, unsigned short n)
{
    o->e[n].w0 = 704;
    o->e[n].w4 = 0;
    return;
}

void func_0019D180(FTR *o, unsigned short n)
{
    o->b252 |= 32;
    return;
}

void func_0019D190(FTR *o, unsigned short n)
{
    return;
}
