/* chrdata.c - loading the damage, sequence and command tables and each fighter's sound banks,
 * and reading the tables of a fighter's data
 */
#include "game/kofxi.h"

float njRandom(void);         /* 0 to 1 */

extern int D_009BD430[32];         /* the sizes of the files read */
/* loader.c: the files read in the background */
char func_00198080(unsigned char a, unsigned char b);
void func_00198140(char *name, int *size, void *dst);
/* sndmem.c */
int f_8C09F448(char *name, int kind, int num);
void f_8C09F4A8(char *name);
int sprintf(char *s, const char *fmt, ...);
unsigned int strlen(const char *s);

extern void *D_009BB840;            /* memstate.c: the damage tables */
extern void *D_009BB848;
extern void *D_009BB850;

/* a fighter's data in memory */
typedef struct {
    char *p0;                   /* 0: the textures */
    int l4;                    /* 4 */
    int l8;                    /* 8 */
    int l12;                   /* 12 */
    int l16;                   /* 16 */
    char *p20;                  /* 20: the whole file */
    void *p24;                  /* 24 */
    void *p28;                  /* 28 */
    void *p32;                  /* 32 */
    void *p36;                  /* 36 */
    unsigned short *p40;        /* 40 */
    unsigned short *p44;        /* 44 */
    unsigned short *p48;        /* 48 */
    unsigned short *p52;        /* 52 */
    unsigned short *p56;        /* 56 */
    unsigned short *p60;        /* 60 */
    unsigned short *p64;        /* 64 */
    void *p68;                  /* 68 */
    void *p72;                  /* 72 */
    void *p76;                  /* 76 */
    void *p80;                  /* 80 */
    void *p84;                  /* 84 */
    void *p88;                  /* 88 */
    unsigned short *p92;        /* 92 */
    unsigned short *p96;        /* 96 */
    unsigned short *p100;       /* 100 */
    void *p104;                 /* 104 */
    unsigned short w108;        /* 108 */
    unsigned short w110;        /* 110 */
    unsigned short w112;        /* 112 */
    unsigned short w114;        /* 114 */
    short w116;                 /* 116 */
    char unk118[2];
    unsigned short *p120;       /* 120: the file's header */
    void *p124[6];              /* 124 */
    unsigned char b148;         /* 148 */
    char unk149[3];
} CHRDATA;

void *func_0018DDF0(unsigned short ch);
void *func_0018DC20(unsigned short ch);
void *func_0018DC70(void);
void *func_0018DC60(void);
void *func_0018DD60(unsigned short ch);
char *func_0018E310(unsigned char a, unsigned char k);

/* an entry of 18 bytes of a fighter's table */
typedef struct {
    unsigned char b0, b1, b2, b3, b4, b5, b6, b7, b8, b9;
    char c10, c11, c12, c13;
    short w14;                  /* 14 */
    short w16;                  /* 16 */
} ENT18;
int func_00171AB0(unsigned int id);
unsigned short func_00171B30(int p, int n);
unsigned char func_0018A0E0(unsigned int id);
int rand(void);
int gdFsGetDrvStat(void);
int gdFsGetDirInfo(char *name, void *dir);
int gdFsOpen(char *name, void *dir);
int gdFsGetFileSize(int fh, int *size);
int gdFsSeek(int fh, int off, int whence);
int gdFsRead(int fh, int nsct, void *buf);
int ADXF_Close(int fh);
void *syMalloc(unsigned int size);
void syMallocStat(unsigned int *total, unsigned int *maxfree);

/* what this file reads of a fighter */
typedef struct {
    char unk0[234];
    unsigned short w234;        /* 234: the character */
} FTR;

FTR *func_0018A010(unsigned int id);
void *f_8C0CC090(int ch);
void func_00198200(char *name, int *size, void *dst);
void func_00197FF0(void);
void func_00197F80(void);
void syFree(void *p);
void *syRealloc(void *p, unsigned int size);
void func_0018F420(void **p);
void *f_8C0E9498(char *name, int a, int b);
char func_00163DE0(void);
void f_8C0BDDDA(unsigned short ch, unsigned char slot);
void f_8C0BE100(unsigned short ch, unsigned char slot);
void func_0018EC60(unsigned short ch, unsigned char slot);
/* Ninja's texture lists */
typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned int nbTexture;
} NJS_TEXLIST;

typedef struct {
    int unk[9];
} NJS_TEXINFO;

void njSetTextureInfo(NJS_TEXINFO *info, void *tex, int type, int w, int h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned int gidx, unsigned int attr);

extern unsigned char D_009BBCC0[128];   /* the slot of each fighter's data */
extern unsigned char D_009BBC40[128];  /* the slot each fighter is being loaded to */
void func_0018D4F0(CHRDATA *rec);          /* dbgtool.c: clear a slot */

/* the file's variables, in the order they have in RAM (8C35B158-8C35BD60) */
void *D_009BBB70[32];                   /* the files read by func_0018F4B0 */
CHRDATA D_009BBD50[19];
unsigned char D_009BBD40;               /* the next free slot */
void *D_009BBC30;                       /* the sound banks */
void *D_009BBC34;
void *D_009BBC38;
void *D_009BBC3C;
void *D_009BBC20;
void *D_009BBC24;
void *D_009BBC28;
void *D_009BBC2C;
void *D_009BBC10;
void *D_009BBC14;
void *D_009BBC18;
void *D_009BBC1C;
void *D_009BBC00;                       /* the command list */
void *D_009BBBF8;                       /* the sequence's levels and rates */
void *D_009BBBF0;

extern unsigned char D_009E9780;
extern unsigned char D_009CB240;
extern unsigned char D_009CB241;
extern unsigned char D_0092F35A;

#ifdef NON_MATCHING
/* 0x18D640, not matching yet */
int func_0018D640(void)
{
    char buf[64];
    char c;

    if (func_00198080(0, 4) == -1) {
        sprintf(buf, "dmg_divi.dsb");
        func_00198140(buf, &D_009BD430[0], &D_009BB840);
        sprintf(buf, "dmg_cmn.dmb");
        func_00198140(buf, &D_009BD430[1], &D_009BB850);
        sprintf(buf, "dmg_sys.dmb");
        func_00198140(buf, &D_009BD430[2], &D_009BB848);
        sprintf(buf, "SequenceLevel.LVB");
        func_00198140(buf, &D_009BD430[3], &D_009BBBF8);
        sprintf(buf, "SeqRate.SPB");
        func_00198140(buf, &D_009BD430[4], &D_009BBBF0);
    }
    c = func_00198080(0, 4);
    if (c == -1 || c == -6) {
        D_009BD430[0] = -1;
        D_009BD430[1] = -1;
        D_009BD430[2] = -1;
        D_009BD430[3] = -1;
        D_009BD430[4] = -1;
        return 1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
/* 0x18D6C0, not matching yet */
int func_0018D6C0(void)
{
    char buf[64];
    unsigned char c;

    if (func_00198080(0, 0) == -1) {
    }
    c = func_00198080(0, 0);
    if (c == -1 || c == -6) {
        D_009BD430[0] = -1;
        return 1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
/* 0x18D6F0, not matching yet */
int func_0018D6F0(char *snd, char *obj, int mode)
{
    char buf[64];
    char c;

    if (func_00198080(0, 3) == -1) {
        switch (mode) {
        case 0:
            f_8C09F4A8("Port00_15.MLT");
            if (snd && strlen(snd)) {
                sprintf(buf, "%s.snb", snd);
                func_00198140(buf, &D_009BD430[0], &D_009BBC30);
            }
            if (obj && strlen(obj)) {
                sprintf(buf, "%s.osb", obj);
                f_8C09F448(buf, 0x42534F53, 0);
                sprintf(buf, "%s.snb", obj);
                func_00198140(buf, &D_009BD430[1], &D_009BBC34);
            }
            break;
        case 1:
            if (snd && strlen(snd)) {
                sprintf(buf, "%s.snb", snd);
                func_00198140(buf, &D_009BD430[0], &D_009BBC20);
                sprintf(buf, "%s.osb", snd);
                func_00198140(buf, &D_009BD430[2], &D_009BBC28);
            }
            if (obj && strlen(obj)) {
                sprintf(buf, "%s.snb", obj);
                func_00198140(buf, &D_009BD430[1], &D_009BBC24);
                sprintf(buf, "%s.osb", obj);
                func_00198140(buf, &D_009BD430[3], &D_009BBC2C);
            }
            break;
        case 2:
            if (snd && strlen(snd)) {
                sprintf(buf, "%s.snb", snd);
                func_00198140(buf, &D_009BD430[0], &D_009BBC10);
                sprintf(buf, "%s.osb", snd);
                func_00198140(buf, &D_009BD430[2], &D_009BBC18);
            }
            if (obj && strlen(obj)) {
                sprintf(buf, "%s.snb", obj);
                func_00198140(buf, &D_009BD430[1], &D_009BBC14);
                sprintf(buf, "%s.osb", obj);
                f_8C09F448(buf, 0x42534F53, 1);
            }
            break;
        case 3:
            if (snd && strlen(snd)) {
                sprintf(buf, "%s.snb", snd);
                func_00198140(buf, &D_009BD430[0], &D_009BBC10);
                sprintf(buf, "%s.osb", snd);
                func_00198140(buf, &D_009BD430[2], &D_009BBC18);
            }
            if (obj && strlen(obj)) {
                sprintf(buf, "%s.snb", obj);
                func_00198140(buf, &D_009BD430[1], &D_009BBC14);
                sprintf(buf, "%s.osb", obj);
                func_00198140(buf, &D_009BD430[3], &D_009BBC1C);
            }
            break;
        }
    }
    c = func_00198080(0, 3);
    if (c == -1 || c == -6) {
        D_009BD430[0] = -1;
        D_009BD430[1] = -1;
        D_009BD430[2] = -1;
        D_009BD430[3] = -1;
        return 1;
    }
    return 0;
}
#endif

void *func_0018D700(void)
{
    return D_009BBC00;
}

void *func_0018D710(void)
{
    return D_009BBC30;
}

void *func_0018D720(void)
{
    return D_009BBC34;
}

#ifdef NON_MATCHING
/* probably 0x351C80, not matching yet */
void *f_8C0BC6A8(void)
{
    return D_009BBC38;
}
#endif

#ifdef NON_MATCHING
/* probably 0x351C80, not matching yet */
void *f_8C0BC6B4(void)
{
    return D_009BBC3C;
}
#endif

#ifdef NON_MATCHING
/* probably 0x351C80, not matching yet */
void *f_8C0BC6C8(void)
{
    return D_009BBC20;
}
#endif

void *func_0018D730(void)
{
    return D_009BBC24;
}

#ifdef NON_MATCHING
/* probably 0x351C80, not matching yet */
void *f_8C0BC6E8(void)
{
    return D_009BBC28;
}
#endif

#ifdef NON_MATCHING
/* probably 0x351C80, not matching yet */
void *f_8C0BC6F4(void)
{
    return D_009BBC2C;
}
#endif

#ifdef NON_MATCHING
/* probably 0x351C80, not matching yet */
void *f_8C0BC708(void)
{
    return D_009BBC10;
}
#endif

#ifdef NON_MATCHING
/* probably 0x351C80, not matching yet */
void *f_8C0BC714(void)
{
    return D_009BBC14;
}
#endif

#ifdef NON_MATCHING
/* probably 0x351C80, not matching yet */
void *f_8C0BC728(void)
{
    return D_009BBC18;
}
#endif

#ifdef NON_MATCHING
/* probably 0x351C80, not matching yet */
void *f_8C0BC734(void)
{
    return D_009BBC1C;
}
#endif

void *func_0018D740(unsigned short ch)
{
    unsigned char i;

    i = D_009BBCC0[ch];
    return D_009BBD50[i].p88;
}

void *func_0018D780(unsigned short ch)
{
    unsigned char i;

    i = D_009BBCC0[ch];
    return D_009BBD50[i].p28;
}

void *func_0018D7C0(unsigned short ch)
{
    unsigned char i;

    i = D_009BBCC0[ch];
    return D_009BBD50[i].p24;
}

char *func_0018D800(unsigned short ch, unsigned char a)
{
    unsigned char i;
    unsigned short *t;
    unsigned short o;
    char *r;

    i = D_009BBCC0[ch];
    t = D_009BBD50[i].p64;
    o = t[a];
    r = (char *)t;
    r += o;
    return r;
}

short func_0018D850(unsigned short ch, unsigned char n, unsigned char k)
{
    short *p;

    p = (short *)func_0018D800(ch, n);
    p += k * 3;
    return p[1];
}

void *func_0018D890(unsigned short ch, unsigned int flags)
{
    unsigned char i;

    i = D_009BBCC0[ch];
    if (flags & 0x8300) {
        return D_009BBD50[i].p40;
    }
    if (flags & 0x600C00) {
        return D_009BBD50[i].p48;
    }
    if (flags & 0x1803000) {
        return D_009BBD50[i].p56;
    }
    PORT_ONLY(return 0;)
}

char *func_0018D960(unsigned int flags, unsigned short ch, unsigned char k)
{
    unsigned char i;
    unsigned short *p;
    unsigned short v;

    i = D_009BBCC0[ch];
    if (flags & 0x8300) {
        p = D_009BBD50[i].p44;
    }
    if (flags & 0x600C00) {
        p = D_009BBD50[i].p52;
    }
    if (flags & 0x1803000) {
        p = D_009BBD50[i].p60;
    }
    if ((v = p[k]) == 0xFFFF) {
        v = p[0];
    }
    return (char *)p + v;
}

void *func_0018DA50(unsigned short ch)
{
    unsigned char i;

    i = D_009BBCC0[ch];
    return D_009BBD50[i].p36;
}

CHRDATA *func_0018DA90(unsigned short ch)
{
    unsigned char i;

    i = D_009BBCC0[ch];
    return &D_009BBD50[i];
}

char *func_0018DAD0(unsigned int flags, unsigned short ch, unsigned char k)
{
    unsigned char i;
    unsigned short *p;
    unsigned short v;

    i = D_009BBCC0[ch];
    p = D_009BBD50[i].p92;
    if (p) {
        if ((v = p[k]) == 0xFFFF) {
            v = p[0];
        }
        return (char *)p + v;
    }
    return 0;
}

char *func_0018DB40(unsigned int flags, unsigned short ch, unsigned char k)
{
    unsigned char i;
    unsigned short *p;
    unsigned short v;

    i = D_009BBCC0[ch];
    if (flags & 0x8300) {
        p = D_009BBD50[i].p96;
    }
    if (flags & 0x600C00) {
        p = D_009BBD50[i].p100;
    }
    if (flags & 0x1803000) {
        return 0;
    }
    if (p) {
        if ((v = p[k]) == 0xFFFF) {
            v = p[0];
        }
        return (char *)p + v;
    }
    return 0;
}

void *func_0018DC20(unsigned short ch)
{
    unsigned char i;

    i = D_009BBCC0[ch];
    return D_009BBD50[i].p104;
}

void *func_0018DC60(void)
{
    return D_009BBBF8;
}

void *func_0018DC70(void)
{
    return D_009BBBF0;
}

char *func_0018DC80(unsigned int flags, unsigned short ch, unsigned char n, unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if ((q = func_0018DAD0(flags, ch, n)) != 0) {
        r = (char *)((unsigned short *)q + k);
        v = *(unsigned short *)r;
        r = q + v;
        return r;
    }
    return 0;
}

char *func_0018DCC0(unsigned char a, unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if (a == 255) {
        q = func_0018DC70();
    } else {
        q = func_0018DC20(a);
    }
    if (q) {
        r = (char *)((unsigned short *)q + k);
        v = *(unsigned short *)r;
        r = q + v;
        return r;
    }
    return 0;
}

char *func_0018DD20(unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if ((q = func_0018DC60()) != 0) {
        r = (char *)((unsigned short *)q + k);
        v = *(unsigned short *)r;
        r = q + v;
        return r;
    }
    return 0;
}

void *func_0018DD60(unsigned short ch)
{
    unsigned char i;

    i = D_009BBCC0[ch];
    return D_009BBD50[i].p32;
}

char *func_0018DDA0(unsigned char a, unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if ((q = func_0018DD60(a)) != 0) {
        r = (char *)((unsigned short *)q + k);
        v = *(unsigned short *)r;
        r = q + v;
        return r;
    }
    return 0;
}

void *func_0018DDF0(unsigned short ch)
{
    unsigned char i;

    i = D_009BBCC0[ch];
    return D_009BBD50[i].p68;
}

char *func_0018DE30(unsigned char a, unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if ((q = func_0018DDF0(a)) != 0) {
        r = (char *)((unsigned short *)q + k);
        v = *(unsigned short *)r;
        if (v != 0xFFFF) {
            r = q + v;
            return r;
        }
        return 0;
    }
    return 0;
}

short func_0018DED0(unsigned int flags, unsigned short ch, unsigned char k)
{
    unsigned short *p;
    short x;
    unsigned short v;

    if ((p = (unsigned short *)func_0018DE30(ch, 1)) != 0) {
        v = p[k];
        if (D_009E9780 == 8) {
            if (D_009CB240 == 0 && D_009CB241 == 11 || D_009CB240 == 2) {
                return (short)(v & 255);
            }
            return (short)((v >> 8) & 255);
        }
        if (flags & 256) {
            return (short)((v >> 8) & 255);
        }
        if (D_009E9780 == 7) {
            return (short)(v & 255);
        }
        if (D_0092F35A == 1) {
            return (short)((v >> 8) & 255);
        }
        if (D_0092F35A == 3) {
            return (short)((v >> 8) & 255);
        }
        return (short)(v & 255);
    }
    return 0;
}

short func_0018E020(unsigned short ch, unsigned short n, unsigned char k)
{
    ENT18 *q;
    short *p;
    short v;

    v = 0;
    if ((q = (ENT18 *)func_0018DE30(ch, 0)) != 0) {
        q += n;
        switch (k) {
        case 0:
            v = q->b1;
            break;
        case 1:
            v = q->b0;
            break;
        case 2:
            v = q->b3;
            break;
        case 3:
            v = q->b2;
            break;
        case 4:
            v = q->b5;
            break;
        case 5:
            v = q->b4;
            break;
        case 6:
            v = q->b7;
            break;
        case 7:
            v = q->b6;
            break;
        case 8:
            v = q->b9;
            break;
        case 9:
            v = q->b8;
            break;
        case 10:
            v = q->c11;
            break;
        case 11:
            v = q->c10;
            break;
        case 12:
            v = q->c13;
            break;
        case 13:
            v = q->c12;
            break;
        case 14:
            p = &q->w14;
            v = *p;
            break;
        case 15:
            p = &q->w16;
            v = *p;
            break;
        }
    }
    return v;
}

unsigned char func_0018E180(unsigned int flags, unsigned short ch, unsigned char k, unsigned short idx, unsigned char mode)
{
    char *q;
    char *r;
    short x;
    int v;

    x = 0;
    switch (mode) {
    case 0:
        if (flags & 0x8300) {
            if ((q = func_0018E310(ch, 0)) != 0) {
                v = ((unsigned short *)q)[k];
                if (v == 0xFFFF) {
                    v = *(unsigned short *)q;
                }
                r = q + v;
                return r[idx];
            }
        } else if (flags & 0x600C00) {
            if ((q = func_0018E310(ch, 1)) != 0) {
                return q[idx];
            }
        } else {
            return 0;
        }
        break;
    case 1:
        if (flags & 0x8300) {
            if ((q = func_0018E310(ch, 2)) != 0) {
                v = ((unsigned short *)q)[k];
                if (v == 0xFFFF) {
                    v = *(unsigned short *)q;
                }
                r = q + v;
                return r[idx];
            }
        } else if (flags & 0x600C00) {
            if ((q = func_0018E310(ch, 3)) != 0) {
                return q[idx];
            }
        } else {
            return 0;
        }
        break;
    }
    return 0;
}

short func_0018E2E0(unsigned short ch)
{
    short *p;

    if ((p = (short *)func_0018DE30(ch, 11)) != 0) {
        return *p;
    }
    return 0;
}

char *func_0018E310(unsigned char a, unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if ((q = func_0018D740(a)) != 0) {
        r = (char *)((unsigned short *)q + k);
        v = *(unsigned short *)r;
        r = q + v;
        return r;
    }
    return 0;
}

short *func_0018E360(unsigned short ch, unsigned char mode, unsigned char k)
{
    int a;
    short *q;
    int b;

    switch (mode) {
    case 0:
        if ((q = (short *)func_0018DE30(ch, 3)) != 0) {
            return q + k * 3;
        }
        break;
    case 1:
        if ((q = (short *)func_0018DE30(ch, 4)) != 0) {
            return q + k * 3;
        }
        break;
    }
    return 0;
}

unsigned char func_0018E400(unsigned char mode, unsigned int id, unsigned short ch)
{
    int u44;
    unsigned short *q;
    int u36;
    unsigned short n;
    unsigned short e;
    int i;
    unsigned char k;
    short u24;
    FTR *f;
    unsigned char sub;
    unsigned char res;
    unsigned char sel;
    unsigned char list[5];
    unsigned char cnt;
    unsigned char ok;
    unsigned short m;
    int pad;
    unsigned char rnd;

    m = 0;
    pad = func_00171AB0(id);
    m = func_00171B30(pad, 1) & 3840;
    switch (mode) {
    case 0:
        q = (unsigned short *)func_0018DE30(ch, 7);
        rnd = 0;
        break;
    case 1:
        q = (unsigned short *)func_0018DE30(ch, 8);
        rnd = 0;
        break;
    case 2:
        q = (unsigned short *)func_0018DE30(ch, 9);
        rnd = 1;
        break;
    case 3:
        q = (unsigned short *)func_0018DE30(ch, 10);
        rnd = 0;
        break;
    }
    if (q) {
        n = *q++;
        for (i = 0; i < n; i++) {
            e = *q++;
            ok = 0;
            if ((e & 0x8000) && !(id & 512)) {
                continue;
            }
            switch (sel = (e >> 6) & 3) {
            case 0:
                ok = 1;
                break;
            case 1:
                sub = func_0018A0E0(id);
                if ((e & 63) == sub) {
                    ok = 1;
                    break;
                }
                break;
            case 2:
                f = func_0018A010(id);
                if ((e & 63) == f->w234) {
                    ok = 1;
                    break;
                }
                break;
            case 3:
                ok = 1;
                break;
            }
            if (ok) {
                break;
            }
        }
        if (n <= i) {
            return 0;
        }
        if (!rnd) {
            m = 0;
        }
        if (m) {
            for (i = 0; i < 4; i++) {
                if (m & (256 << i)) {
                    m &= (256 << i);
                    res = i;
                }
            }
            if (!(e & m)) {
                res = 0;
            }
        } else {
            res = 0;
            cnt = 0;
            for (i = 0; i < 5; i++) {
                *(signed char *)&list[i] = -1;
                if (e & (256 << i)) {
                    list[cnt] = i;
                    cnt++;
                }
            }
            k = njRandom() * (float)cnt;
            res = list[k];
        }
    } else {
        res = 0;
    }
    return res;
}

#ifdef NON_MATCHING
/* 0x18E750, not matching yet */
void *func_0018E750(char *name)
{
    int dir[2];
    int u20;
    int size;
    int fh;
    int stat;
    int u8;
    int err;
    void *buf;

    u20 = 0;
    stat = gdFsGetDrvStat();
    buf = 0;
    if ((err = gdFsGetDirInfo(name, dir)) == 0) {
        if ((fh = gdFsOpen(name, 0)) != 0) {
            buf = syMalloc(size << 11);
            size = (size + 2047) >> 11;
            if (buf) {
            }
            ADXF_Close(fh);
        }
    }
    return buf;
}
#endif

extern unsigned char func_0018E7A0(void);
extern void func_0032D010(char *buf, int ch);
extern void *func_0032C8B0(int bank, int n);
extern void *func_0032D2A0(int ch);
extern void func_0032D300(int ch);
extern void *func_001A4E80(void *p);
extern void *func_001A4B80(int size);
int func_0018E810(unsigned short ch)
{
    void *p;
    char buf[64];
    CHRDATA *rec;
    unsigned char slot;

    slot = func_0018E7A0();
    if (D_009BBCC0[ch] == 255) {
        D_009BBC40[ch] = slot;
        rec = &D_009BBD50[slot];
        switch (rec->b148) {
        case 0:
            if ((signed char)func_00198080(0, 0) != -1) {
                return 0;
            }
            D_009BBD50[slot].p120 = 0;
            func_0032D010(buf, ch);
            if (ch == 0x30) {
                D_009BBD50[slot].p120 = func_0032C8B0(5, 12);
                rec->b148 = 2;
            } else if (ch == 0x31) {
                D_009BBD50[slot].p120 = func_0032C8B0(5, 13);
                rec->b148 = 2;
            } else if (ch == 0x28) {
                D_009BBD50[slot].p120 = func_0032C8B0(5, 11);
                rec->b148 = 2;
            } else {
                p = func_0032D2A0(ch);
                if (p) {
                    D_009BBD50[slot].p120 = func_001A4E80(p);
                    func_0032D300(ch);
                    rec->b148 = 2;
                } else {
                    D_009BBD50[slot].p120 = func_001A4B80(0x183800);
                    func_00198200(buf, D_009BD430, &D_009BBD50[slot].p120);
                    rec->b148++;
                }
            }
            break;
        case 1:
            if ((signed char)func_00198080(0, 0) != -2) {
                func_00197FF0();
                rec->b148++;
            }
            break;
        case 2:
            func_0018EC60(ch, slot);
            D_009BBCC0[ch] = slot;
            D_009BBD40++;
            func_00197FF0();
            return 1;
        }
        return 0;
    }
    return 1;
}

#ifdef KOFXI_PORT
void port_character(int ch, void *motions);      /* port/src/arcade_data.c */
#endif

void func_0018EC60(unsigned short ch, unsigned char slot)
{
    unsigned int i;
    unsigned short *hdr;
    char *base;
    unsigned int n;
    unsigned int e;
    unsigned int type;
    unsigned int off;

    D_009BBD50[slot].l8 = 1280;
    D_009BBD50[slot].p20 = (char *)D_009BBD50[slot].p120;
    D_009BBD50[slot].p120 = 0;
    base = D_009BBD50[slot].p20;
    n = *(unsigned int *)base;
    for (i = 0; i < n; i++) {
        e = ((unsigned int *)base + i)[1];
        type = (unsigned char)(e >> 24);
        off = e & 0xFFFFFF;
        switch (type) {
        case 0:
            D_009BBD50[slot].p36 = (void *)(base + off);
            break;
        case 1:
            D_009BBD50[slot].p32 = (void *)(base + off);
            break;
        case 2:
            D_009BBD50[slot].p64 = (void *)(base + off);
            break;
        case 3:
            D_009BBD50[slot].p68 = (void *)(base + off);
            break;
        case 4:
            D_009BBD50[slot].p40 = (void *)(base + off);
            break;
        case 5:
            D_009BBD50[slot].p44 = (void *)(base + off);
            break;
        case 6:
            D_009BBD50[slot].p48 = (void *)(base + off);
            break;
        case 7:
            D_009BBD50[slot].p52 = (void *)(base + off);
            break;
        case 8:
            D_009BBD50[slot].p56 = (void *)(base + off);
            break;
        case 9:
            D_009BBD50[slot].p60 = (void *)(base + off);
            break;
        case 10:
            D_009BBD50[slot].p24 = (void *)(base + off);
            break;
        case 11:
            D_009BBD50[slot].p28 = (void *)(base + off);
            break;
        case 12:
            hdr = (unsigned short *)(base + off);
            D_009BBD50[slot].w108 = hdr[0];
            D_009BBD50[slot].w110 = hdr[1];
            D_009BBD50[slot].w112 = hdr[2];
            D_009BBD50[slot].w114 = hdr[3];
            D_009BBD50[slot].l12 = hdr[4];
            D_009BBD50[slot].l16 = hdr[5];
            D_009BBD50[slot].w116 = hdr[6];
            break;
        case 22:
            D_009BBD50[slot].l4 = D_009BBD50[slot].w108;
            D_009BBD50[slot].l4 = D_009BBD50[slot].w110;
            D_009BBD50[slot].p0 = base + off;
            break;
        case 13:
            D_009BBD50[slot].p80 = (void *)(base + off);
            break;
        case 14:
            D_009BBD50[slot].p72 = (void *)(base + off);
            break;
        case 15:
            D_009BBD50[slot].p84 = (void *)(base + off);
            break;
        case 16:
            D_009BBD50[slot].p76 = (void *)(base + off);
            break;
        case 17:
            D_009BBD50[slot].p88 = (void *)(base + off);
            break;
        case 18:
            D_009BBD50[slot].p92 = (void *)(base + off);
            break;
        case 19:
            D_009BBD50[slot].p96 = (void *)(base + off);
            break;
        case 20:
            D_009BBD50[slot].p100 = (void *)(base + off);
            break;
        }
    }
    PORT_ONLY(port_character(ch, D_009BBD50[slot].p24);)
}

void func_0018EFC0(unsigned short ch, NJS_TEXLIST *list, NJS_TEXNAME *name, NJS_TEXINFO *info, int gidx)
{
    unsigned char slot;
    int i;
    int j;
    int k;
    char *p;

    slot = D_009BBCC0[ch];
    D_009BBD50[slot].w110 = D_009BBD50[slot].w110 / 16;
    D_009BBD50[slot].w112 = D_009BBD50[slot].w112 / 16;
    D_009BBD50[slot].w114 = D_009BBD50[slot].w114 * 16;
    D_009BBD50[slot].l16 = D_009BBD50[slot].l16 * 16;
    k = 0;
    for (i = 0; i < D_009BBD50[slot].w108; i++) {
        p = D_009BBD50[slot].p0 + D_009BBD50[slot].w110 * 16 * i * 32;
        for (j = 0; j < D_009BBD50[slot].w110; j++) {
            if (D_009BBD50[slot].w112 <= D_009BBD50[slot].w110 * i + j) {
                break;
            }
            njSetTextureInfo(info, p, 1280, D_009BBD50[slot].l12, D_009BBD50[slot].l16);
            njSetTextureName(name, info, gidx + k, 0x40800000);
            p += D_009BBD50[slot].w114;
            info++;
            name++;
            k++;
        }
    }
    list->nbTexture = D_009BBD50[slot].w112;
}

void func_0018F1F0(unsigned short ch)
{
    unsigned char slot;
    char u4[16];
    CHRDATA *rec;

    slot = D_009BBC40[ch];
    if (slot != 255) {
        rec = &D_009BBD50[slot];
        if (rec->p20) {
            func_0018F420((void **)&rec->p20);
        }
        if (rec->p120) {
            func_0018F420((void **)&rec->p120);
        }
        func_0018D4F0(rec);
        D_009BBCC0[ch] = 255;
        D_009BBC40[ch] = 255;
    }
}

void func_0018F2B0(unsigned short mode)
{
    switch (mode) {
    case 0:
        func_0018F420(&D_009BBC30);
        func_0018F420(&D_009BBC34);
        func_0018F420(&D_009BBC38);
        func_0018F420(&D_009BBC3C);
        break;
    case 1:
        func_0018F420(&D_009BBC20);
        func_0018F420(&D_009BBC24);
        func_0018F420(&D_009BBC28);
        func_0018F420(&D_009BBC2C);
        break;
    case 2:
        func_0018F420(&D_009BBC10);
        func_0018F420(&D_009BBC14);
        func_0018F420(&D_009BBC18);
        func_0018F420(&D_009BBC1C);
        break;
    case 3:
        func_0018F420(&D_009BBC10);
        func_0018F420(&D_009BBC14);
        func_0018F420(&D_009BBC18);
        func_0018F420(&D_009BBC1C);
        break;
    }
    func_00197F80();
}

#ifdef NON_MATCHING
/* 0x32D1D0, not matching yet */
void func_0032D1D0(void)
{
}
#endif

void func_0018F420(void **p)
{
    if (*p) {
        syFree(*p);
        *p = 0;
    }
}

int func_0018F460(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        D_009BBB70[i] = 0;
    }
    return 0;
}

int func_0018F4B0(char **list, int n)
{
    int i;
    char **q;
    char c;

    if (func_00198080(0, n - 1) == -1) {
        q = list;
        for (i = 0; i < n; i++) {
            func_00198140(*q, &D_009BD430[i], &D_009BBB70[i]);
            q++;
        }
    }
    c = func_00198080(0, n - 1);
    if (c == -1 || c == -6) {
        func_00197F80();
        func_00197FF0();
        return 1;
    }
    if (c < -2) {
        return 0;
    }
    return 0;
}

void func_0018F5A0(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        func_0018F420(&D_009BBB70[i]);
    }
}
