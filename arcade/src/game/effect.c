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
    unsigned long id;           /* 220: who it is */
    unsigned long l224;         /* 224: whose moves it has */
    unsigned long l228;         /* 228 */
    short w232;                 /* 232 */
    short chr;                  /* 234: the character */
    short action;               /* 236 */
    short last_action;          /* 238 */
    char unk240[7];
    char form;                  /* 247 */
    unsigned long effects;      /* 248: the effects under way */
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
    unsigned char round_flags;  /* 1264 */
} FTR;

extern unsigned long g_round_flags;

void pad_lock(long side, long bits);
void pad_unlock(long side, long bits);
char move_link_kind(short chr, char a, short b, short c, unsigned long effects);
FTR *rival_of(unsigned long id);
unsigned char member_character(unsigned long id);
void afterimage_on(unsigned long id, long a, long b, long c, long d, long e);
void afterimage_off(unsigned long id);
long character_data(short chr);
void palette_request(void *a, long b, long c);

void effect_none(FTR *o, unsigned short n);
void effect_00_begin(FTR *o, unsigned short n);
void effect_00_step(FTR *o, unsigned short n);
void effect_00_end(FTR *o, unsigned short n);
void effect_01_begin(FTR *o, unsigned short n);
void effect_01_step(FTR *o, unsigned short n);
void effect_01_end(FTR *o, unsigned short n);
void effect_02_begin(FTR *o, unsigned short n);
void effect_02_step(FTR *o, unsigned short n);
void effect_02_end(FTR *o, unsigned short n);
void effect_03_begin(FTR *o, unsigned short n);
void effect_03_step(FTR *o, unsigned short n);
void effect_03_end(FTR *o, unsigned short n);
void effect_04_begin(FTR *o, unsigned short n);
void effect_04_step(FTR *o, unsigned short n);
void effect_04_end(FTR *o, unsigned short n);
void effect_05_begin(FTR *o, unsigned short n);
void effect_05_step(FTR *o, unsigned short n);
void effect_05_end(FTR *o, unsigned short n);
void effect_06_begin(FTR *o, unsigned short n);
void effect_06_step(FTR *o, unsigned short n);
void effect_06_end(FTR *o, unsigned short n);
void effect_07_begin(FTR *o, unsigned short n);
void effect_07_step(FTR *o, unsigned short n);
void effect_07_end(FTR *o, unsigned short n);
void effect_08_begin(FTR *o, unsigned short n);
void effect_08_step(FTR *o, unsigned short n);
void effect_08_end(FTR *o, unsigned short n);
void effect_09_begin(FTR *o, unsigned short n);
void effect_09_step(FTR *o, unsigned short n);
void effect_09_end(FTR *o, unsigned short n);
void effect_10_begin(FTR *o, unsigned short n);
void effect_10_step(FTR *o, unsigned short n);
void effect_10_end(FTR *o, unsigned short n);
void effect_11_begin(FTR *o, unsigned short n);
void effect_11_step(FTR *o, unsigned short n);
void effect_11_end(FTR *o, unsigned short n);
void effect_12_begin(FTR *o, unsigned short n);
void effect_12_step(FTR *o, unsigned short n);
void effect_12_end(FTR *o, unsigned short n);
void effect_13_begin(FTR *o, unsigned short n);
void effect_13_step(FTR *o, unsigned short n);
void effect_13_end(FTR *o, unsigned short n);
void effect_14_begin(FTR *o, unsigned short n);
void effect_14_step(FTR *o, unsigned short n);
void effect_14_end(FTR *o, unsigned short n);
void effect_15_begin(FTR *o, unsigned short n);
void effect_15_step(FTR *o, unsigned short n);
void effect_15_end(FTR *o, unsigned short n);
void effect_16_begin(FTR *o, unsigned short n);
void effect_16_step(FTR *o, unsigned short n);
void effect_16_end(FTR *o, unsigned short n);
void effect_17_begin(FTR *o, unsigned short n);
void effect_17_step(FTR *o, unsigned short n);
void effect_17_end(FTR *o, unsigned short n);
void effect_18_begin(FTR *o, unsigned short n);
void effect_18_step(FTR *o, unsigned short n);
void effect_18_end(FTR *o, unsigned short n);
void effect_19_begin(FTR *o, unsigned short n);
void effect_19_step(FTR *o, unsigned short n);
void effect_19_end(FTR *o, unsigned short n);
void effect_20_begin(FTR *o, unsigned short n);
void effect_20_step(FTR *o, unsigned short n);
void effect_20_end(FTR *o, unsigned short n);
void effect_21_begin(FTR *o, unsigned short n);
void effect_21_step(FTR *o, unsigned short n);
void effect_21_end(FTR *o, unsigned short n);
void effect_22_begin(FTR *o, unsigned short n);
void effect_22_step(FTR *o, unsigned short n);
void effect_22_end(FTR *o, unsigned short n);
void effect_23_begin(FTR *o, unsigned short n);
void effect_23_step(FTR *o, unsigned short n);
void effect_23_end(FTR *o, unsigned short n);
void effect_24_begin(FTR *o, unsigned short n);
void effect_24_step(FTR *o, unsigned short n);
void effect_24_end(FTR *o, unsigned short n);
void effect_25_begin(FTR *o, unsigned short n);
void effect_25_step(FTR *o, unsigned short n);
void effect_25_end(FTR *o, unsigned short n);
void effect_26_begin(FTR *o, unsigned short n);
void effect_26_step(FTR *o, unsigned short n);
void effect_26_end(FTR *o, unsigned short n);
void effect_27_begin(FTR *o, unsigned short n);
void effect_27_step(FTR *o, unsigned short n);
void effect_27_end(FTR *o, unsigned short n);
void effect_28_begin(FTR *o, unsigned short n);
void effect_28_step(FTR *o, unsigned short n);
void effect_28_end(FTR *o, unsigned short n);
void effects_end(FTR *o, unsigned long n);
void effect_air_flag(FTR *o, long i);

/* each effect's start */
void (*g_effect_begins[32])(FTR *o, unsigned short n) = {
    effect_00_begin, effect_01_begin, effect_02_begin, effect_03_begin,
    effect_04_begin, effect_05_begin, effect_06_begin, effect_07_begin,
    effect_08_begin, effect_09_begin, effect_10_begin, effect_11_begin,
    effect_12_begin, effect_13_begin, effect_14_begin, effect_15_begin,
    effect_16_begin, effect_17_begin, effect_18_begin, effect_19_begin,
    effect_20_begin, effect_21_begin, effect_22_begin, effect_23_begin,
    effect_24_begin, effect_25_begin, effect_26_begin, effect_27_begin,
    effect_28_begin, effect_none, effect_none, effect_none,
};

/* each one's step */
void (*g_effect_steps[32])(FTR *o, unsigned short n) = {
    effect_00_step, effect_01_step, effect_02_step, effect_03_step,
    effect_04_step, effect_05_step, effect_06_step, effect_07_step,
    effect_08_step, effect_09_step, effect_10_step, effect_11_step,
    effect_12_step, effect_13_step, effect_14_step, effect_15_step,
    effect_16_step, effect_17_step, effect_18_step, effect_19_step,
    effect_20_step, effect_21_step, effect_22_step, effect_23_step,
    effect_24_step, effect_25_step, effect_26_step, effect_27_step,
    effect_28_step, effect_none, effect_none, effect_none,
};

/* and its end */
void (*g_effect_ends[32])(FTR *o, unsigned short n) = {
    effect_00_end, effect_01_end, effect_02_end, effect_03_end,
    effect_04_end, effect_05_end, effect_06_end, effect_07_end,
    effect_08_end, effect_09_end, effect_10_end, effect_11_end,
    effect_12_end, effect_13_end, effect_14_end, effect_15_end,
    effect_16_end, effect_17_end, effect_18_end, effect_19_end,
    effect_20_end, effect_21_end, effect_22_end, effect_23_end,
    effect_24_end, effect_25_end, effect_26_end, effect_27_end,
    effect_28_end, effect_none, effect_none, effect_none,
};

void effects_clear(FTR *o)
{
    long i;

    o->effects = 0;
    o->b252 = 0;
    for (i = 0; i < 32; i++) {
        o->e[i].w4 = 0;
        o->e[i].w0 = 0;
        o->e[i].w2 = 0;
        o->e[i].w6 = 0;
    }
}

/* effects begin */
void effects_begin(FTR *o, unsigned long n)
{
    long i;

    o->effects |= n;
    for (i = 0; i < 32; i++) {
        if ((1 << i) & n) {
            g_effect_begins[i](o, i);
        }
    }
    return;
}

/* once a frame: those that go on, and those that are over */
void effects_frame(FTR *o)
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
    palette_request(&o->l652, 0, 0);
    for (i = 0; i < 3; i++) {
        o->p[i].b16 = 1;
        o->p[i].b29 = 255;
    }
    for (i = 0; i < 32; i++) {
        if (o->effects & (1 << i)) {
            effect_air_flag(o, i);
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
                p = rival_of(o->id);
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
                if (o->round_flags & 128) {
                    done |= 1 << i;
                    o->e[i].w2 |= 64;
                }
            }
            if (w & 128) {
                p = rival_of(o->id);
                if (p->round_flags & 128) {
                    done |= 1 << i;
                    o->e[i].w2 |= 128;
                }
            }
            if (w & 1024) {
                if (g_round_flags & 0x10100) {
                    done |= 1 << i;
                    o->e[i].w2 |= 1024;
                }
            }
            if (!((1 << i) & done)) {
                g_effect_steps[i](o, i);
            }
        }
    }
    if (done) {
        effects_end(o, done);
    }
    return;
}

/* effects end */
void effects_end(FTR *o, unsigned long n)
{
    long i;

    o->effects &= ~n;
    for (i = 0; i < 32; i++) {
        if ((1 << i) & n) {
            g_effect_ends[i](o, i);
        }
    }
    return;
}

/* the landings only count once in the air */
void effect_air_flag(FTR *o, long i)
{
    FTR *p;

    if (!(o->l1164[2] & 1)) {
        o->e[i].w0 |= 8;
    }
    p = rival_of(o->id);
    if (!(p->l1164[2] & 1)) {
        o->e[i].w0 |= 32;
    }
    return;
}

/* 29 to 31: none */
void effect_none(FTR *o, unsigned short n)
{
    return;
}

/* effect 0 */
void effect_00_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 1603;
    o->e[n].w4 = 900;
    return;
}

void effect_00_step(FTR *o, unsigned short n)
{
    palette_request(&o->l652, 0, 17);
    return;
}

void effect_00_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 1 */
void effect_01_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 579;
    o->e[n].w4 = 300;
    o->form = 1;
    o->l1164[3] |= 64;
    return;
}

void effect_01_step(FTR *o, unsigned short n)
{
    o->form = 1;
    o->l1164[3] |= 64;
    palette_request(&o->l652, 0, 23);
    o->l1164[4] |= 0x04000000;
    return;
}

void effect_01_end(FTR *o, unsigned short n)
{
    o->form = 0;
    o->l1164[3] |= 64;
    return;
}

/* effect 2 */
void effect_02_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 579;
    o->e[n].w4 = 480;
    o->form = 1;
    o->l1164[3] |= 64;
    return;
}

void effect_02_step(FTR *o, unsigned short n)
{
    o->form = 1;
    o->l1164[3] |= 64;
    return;
}

void effect_02_end(FTR *o, unsigned short n)
{
    o->form = 0;
    o->l1164[3] |= 64;
    return;
}

/* effect 3 */
void effect_03_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 300;
    o->form = 1;
    o->l1164[3] |= 64;
    afterimage_on(o->id, 1, 4, 48, 8, 1);
    return;
}

void effect_03_step(FTR *o, unsigned short n)
{
    o->form = 1;
    o->l1164[3] |= 64;
    o->l1164[3] |= 0x20000000;
    palette_request(&o->l652, 0, 23);
    o->l1164[4] |= 0x04000000;
    return;
}

void effect_03_end(FTR *o, unsigned short n)
{
    o->form = 0;
    o->l1164[3] |= 64;
    afterimage_off(o->id);
    o->l1164[3] &= ~512;
    return;
}

/* effect 4 */
void effect_04_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 300;
    return;
}

void effect_04_step(FTR *o, unsigned short n)
{
    o->l1164[4] &= ~0x80000;
    palette_request(&o->l652, 0, 31);
    return;
}

void effect_04_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 5 */
void effect_05_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 66;
    o->e[n].w4 = 600;
    return;
}

void effect_05_step(FTR *o, unsigned short n)
{
    o->l1164[4] |= 0x78;
    palette_request(&o->l652, 0, 40);
    return;
}

void effect_05_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 6 */
void effect_06_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 600;
    return;
}

void effect_06_step(FTR *o, unsigned short n)
{
    o->b252 |= 1;
    return;
}

void effect_06_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 7 */
void effect_07_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 600;
    return;
}

void effect_07_step(FTR *o, unsigned short n)
{
    o->b252 |= 2;
    return;
}

void effect_07_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 8 */
void effect_08_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 600;
    return;
}

void effect_08_step(FTR *o, unsigned short n)
{
    o->b252 |= 4;
    return;
}

void effect_08_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 9 */
void effect_09_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 600;
    return;
}

void effect_09_step(FTR *o, unsigned short n)
{
    o->b252 |= 8;
    return;
}

void effect_09_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 10 */
void effect_10_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 600;
    return;
}

void effect_10_step(FTR *o, unsigned short n)
{
    o->b252 |= 16;
    return;
}

void effect_10_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 11 */
void effect_11_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 300;
    return;
}

void effect_11_step(FTR *o, unsigned short n)
{
    palette_request(&o->l652, 0, 21);
    return;
}

void effect_11_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 12 */
void effect_12_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 300;
    return;
}

void effect_12_step(FTR *o, unsigned short n)
{
    palette_request(&o->l652, 0, 22);
    return;
}

void effect_12_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 13 */
void effect_13_begin(FTR *o, unsigned short n)
{
    FTR *p;

    o->e[n].w0 = 1607;
    o->e[n].w4 = 600;
    o->l1164[3] |= 0x08000000;
    p = rival_of(o->id);
    o->l224 = p->id;
    o->w232 = 0;
    return;
}

void effect_13_step(FTR *o, unsigned short n)
{
    o->l1164[4] |= 0x70;
    return;
}

void effect_13_end(FTR *o, unsigned short n)
{
    o->l1164[3] |= 0x08000000;
    o->l224 = o->id;
    o->l1164[4] &= ~0x70;
    if (o->e[n].w2 & 2) {
        o->w232 = 205;
    } else {
        o->w232 = 0;
        o->l228 = o->l224;
        o->chr = member_character(o->l228);
        o->l156 = character_data(o->chr);
        o->l1164[3] &= ~0x08000000;
    }
    return;
}

/* effect 14 */
void effect_14_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 535;
    o->e[n].w4 = 300;
    return;
}

void effect_14_step(FTR *o, unsigned short n)
{
    long k;

    k = (o->id & 12) >> 2;
    pad_lock(k, 4);
    palette_request(&o->l652, 0, 18);
    return;
}

void effect_14_end(FTR *o, unsigned short n)
{
    long k;

    k = (o->id & 12) >> 2;
    pad_unlock(k, 4);
    return;
}

/* effect 15 */
void effect_15_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 535;
    o->e[n].w4 = 300;
    return;
}

void effect_15_step(FTR *o, unsigned short n)
{
    long k;

    k = (o->id & 12) >> 2;
    pad_lock(k, 2);
    palette_request(&o->l652, 0, 19);
    return;
}

void effect_15_end(FTR *o, unsigned short n)
{
    long k;

    k = (o->id & 12) >> 2;
    pad_unlock(k, 2);
    return;
}

/* effect 16 */
void effect_16_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 535;
    o->e[n].w4 = 300;
    return;
}

void effect_16_step(FTR *o, unsigned short n)
{
    long k;

    k = (o->id & 12) >> 2;
    pad_lock(k, 8);
    palette_request(&o->l652, 0, 20);
    return;
}

void effect_16_end(FTR *o, unsigned short n)
{
    long k;

    k = (o->id & 12) >> 2;
    pad_unlock(k, 8);
    return;
}

/* effect 17 */
void effect_17_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 4;
    o->e[n].w4 = 0;
    return;
}

void effect_17_step(FTR *o, unsigned short n)
{
    long i;

    for (i = 1; i < 3; i++) {
        o->p[i].b16 = 0;
    }
    return;
}

void effect_17_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 18 */
void effect_18_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 519;
    o->e[n].w4 = 600;
    return;
}

void effect_18_step(FTR *o, unsigned short n)
{
    long i;

    for (i = 0; i < 3; i++) {
        o->p[i].b29 = 51;
    }
    return;
}

void effect_18_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 19 */
void effect_19_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 704;
    return;
}

void effect_19_step(FTR *o, unsigned short n)
{
    o->l1164[4] |= 0x03C00000;
    palette_request(&o->l652, 0, 41);
    return;
}

void effect_19_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 20 */
void effect_20_begin(FTR *o, unsigned short n)
{
    o->e[n].w6 = 0;
    return;
}

void effect_20_step(FTR *o, unsigned short n)
{
    if (o->e[n].w6 % 8 == 0) {
        o->w1192++;
    }
    o->e[n].w6++;
    return;
}

void effect_20_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 21 */
void effect_21_begin(FTR *o, unsigned short n)
{
    o->e[n].w6 = 0;
    return;
}

void effect_21_step(FTR *o, unsigned short n)
{
    if (o->id & 512) {
        if (o->e[n].w6 % 8 == 0) {
            o->w1192++;
        }
        o->e[n].w6++;
    }
    return;
}

void effect_21_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 22 */
void effect_22_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 60;
    return;
}

void effect_22_step(FTR *o, unsigned short n)
{
    o->l1164[4] |= 0x04000000;
    return;
}

void effect_22_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 23 */
void effect_23_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 579;
    o->e[n].w4 = 300;
    o->form = 1;
    o->l1164[3] |= 64;
    return;
}

void effect_23_step(FTR *o, unsigned short n)
{
    char r;

    r = 0;
    o->l1164[4] &= ~0x80000;
    o->form = 1;
    o->l1164[3] |= 64;
    palette_request(&o->l652, 0, 23);
    r = move_link_kind(o->chr, o->form, o->last_action, o->action, o->effects);
    if (o->l1164[3] & 0x80000000) {
        o->e[23].w4 -= 50;
        o->e[24].w4 -= 50;
        o->e[27].w4 -= 50;
    }
    return;
}

void effect_23_end(FTR *o, unsigned short n)
{
    o->form = 0;
    o->l1164[3] |= 64;
    return;
}

/* effect 24 */
void effect_24_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 579;
    o->e[n].w4 = 480;
    return;
}

void effect_24_step(FTR *o, unsigned short n)
{
    palette_request(&o->l652, 0, 23);
    return;
}

void effect_24_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 25 */
void effect_25_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 64;
    o->e[n].w4 = 0;
    return;
}

void effect_25_step(FTR *o, unsigned short n)
{
    palette_request(&o->l652, 0, 32);
    return;
}

void effect_25_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 26 */
void effect_26_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 480;
    o->form = 1;
    o->l1164[3] |= 64;
    return;
}

void effect_26_step(FTR *o, unsigned short n)
{
    o->form = 1;
    o->l1164[3] |= 64;
    return;
}

void effect_26_end(FTR *o, unsigned short n)
{
    o->form = 0;
    o->l1164[3] |= 64;
    return;
}

/* effect 27 */
void effect_27_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 515;
    o->e[n].w4 = 300;
    return;
}

void effect_27_step(FTR *o, unsigned short n)
{
    o->l1164[4] |= 0x04000000;
    return;
}

void effect_27_end(FTR *o, unsigned short n)
{
    return;
}

/* effect 28 */
void effect_28_begin(FTR *o, unsigned short n)
{
    o->e[n].w0 = 704;
    o->e[n].w4 = 0;
    return;
}

void effect_28_step(FTR *o, unsigned short n)
{
    o->b252 |= 32;
    return;
}

void effect_28_end(FTR *o, unsigned short n)
{
    return;
}
