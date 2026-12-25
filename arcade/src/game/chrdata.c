/* chrdata.c - loading the damage, sequence and command tables and each fighter's sound banks,
 * and reading the tables of a fighter's data
 * @base 8C0BC034
 */
#include "kofxi.h"

extern long g_8C35A398[32];         /* the sizes of the files read */
/* loader.c: the files read in the background */
char f_8C0A9D9C(unsigned char a, unsigned char b);
void f_8C0AA340(char *name, long *size, void *dst);
/* sndmem.c */
long f_8C09F448(char *name, long kind, long num);
void f_8C09F4A8(char *name);
int sprintf(char *s, const char *fmt, ...);
unsigned long strlen(const char *s);

extern void *g_8C12C06C;            /* memstate.c: the damage tables */
extern void *g_8C12C070;
extern void *g_8C12C074;

/* a fighter's data in memory */
typedef struct {
    char *p0;                   /* 0: the textures */
    long l4;                    /* 4 */
    long l8;                    /* 8 */
    long l12;                   /* 12 */
    long l16;                   /* 16 */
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

void *f_8C0BCEE8(unsigned short ch);
void *f_8C0BCCF0(unsigned short ch);
void *f_8C0BCD38(void);
void *f_8C0BCD1C(void);
void *f_8C0BCE5C(unsigned short ch);
char *f_8C0BD2BA(unsigned char a, unsigned char k);

/* an entry of 18 bytes of a fighter's table */
typedef struct {
    unsigned char b0, b1, b2, b3, b4, b5, b6, b7, b8, b9;
    char c10, c11, c12, c13;
    short w14;                  /* 14 */
    short w16;                  /* 16 */
} ENT18;
long f_8C07A3E2(unsigned long id);
unsigned short f_8C07A47E(long p, long n);
unsigned char f_8C0A3940(unsigned long id);
int rand(void);
long gdFsGetDrvStat(void);
long gdFsGetDirInfo(char *name, void *dir);
long gdFsOpen(char *name, void *dir);
long gdFsGetFileSize(long fh, long *size);
long gdFsSeek(long fh, long off, long whence);
long gdFsRead(long fh, long nsct, void *buf);
long gdFsClose(long fh);
void *syMalloc(unsigned long size);
void syMallocStat(unsigned long *total, unsigned long *maxfree);

/* what this file reads of a fighter */
typedef struct {
    char unk0[234];
    unsigned short w234;        /* 234: the character */
} FTR;

FTR *f_8C0A3836(unsigned long id);
void *f_8C0CC090(long ch);
void f_8C0AA3FC(char *name, long *size, void *dst);
void f_8C0A9CB8(void);
void f_8C0A9C54(void);
void syFree(void *p);
void *syRealloc(void *p, unsigned long size);
void f_8C0BEB70(void **p);
void *f_8C0E9498(char *name, long a, long b);
char f_8C0E9478(void);
void f_8C0BDDDA(unsigned short ch, unsigned char slot);
void f_8C0BE100(unsigned short ch, unsigned char slot);
void f_8C0BE286(unsigned short ch, unsigned char slot);
/* Ninja's texture lists */
typedef struct {
    void *filename;
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned long nbTexture;
} NJS_TEXLIST;

typedef struct {
    long unk[9];
} NJS_TEXINFO;

void njSetTextureInfo(NJS_TEXINFO *info, void *tex, long type, long w, long h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned long gidx, unsigned long attr);

extern unsigned char g_8C35B058[128];   /* the slot of each fighter's data */
extern unsigned char g_8C35B0D8[128];  /* the slot each fighter is being loaded to */
void f_8C0BBE64(CHRDATA *rec);          /* dbgtool.c: clear a slot */

/* the file's variables, in the order they have in RAM (8C35B158-8C35BD60) */
void *g_8C35B158[32];                   /* the files read by f_8C0BEBCA */
CHRDATA g_8C35B1D8[19];
unsigned char g_8C35BD20;               /* the next free slot */
void *g_8C35BD24;                       /* the sound banks */
void *g_8C35BD28;
void *g_8C35BD2C;
void *g_8C35BD30;
void *g_8C35BD34;
void *g_8C35BD38;
void *g_8C35BD3C;
void *g_8C35BD40;
void *g_8C35BD44;
void *g_8C35BD48;
void *g_8C35BD4C;
void *g_8C35BD50;
void *g_8C35BD54;                       /* the command list */
void *g_8C35BD58;                       /* the sequence's levels and rates */
void *g_8C35BD5C;

long f_8C0BC034(void)
{
    char buf[64];
    char c;

    if (f_8C0A9D9C(0, 4) == -1) {
        sprintf(buf, "dmg_divi.dsb");
        f_8C0AA340(buf, &g_8C35A398[0], &g_8C12C06C);
        sprintf(buf, "dmg_cmn.dmb");
        f_8C0AA340(buf, &g_8C35A398[1], &g_8C12C074);
        sprintf(buf, "dmg_sys.dmb");
        f_8C0AA340(buf, &g_8C35A398[2], &g_8C12C070);
        sprintf(buf, "SequenceLevel.LVB");
        f_8C0AA340(buf, &g_8C35A398[3], &g_8C35BD58);
        sprintf(buf, "SeqRate.SPB");
        f_8C0AA340(buf, &g_8C35A398[4], &g_8C35BD5C);
    }
    c = f_8C0A9D9C(0, 4);
    if (c == -1 || c == -6) {
        g_8C35A398[0] = -1;
        g_8C35A398[1] = -1;
        g_8C35A398[2] = -1;
        g_8C35A398[3] = -1;
        g_8C35A398[4] = -1;
        return 1;
    }
    return 0;
}

long f_8C0BC190(void)
{
    char buf[64];
    char c;

    if (f_8C0A9D9C(0, 0) == -1) {
        sprintf(buf, "CMNDLIST.cib");
        f_8C0AA340(buf, &g_8C35A398[0], &g_8C35BD54);
    }
    c = f_8C0A9D9C(0, 0);
    if (c == -1 || c == -6) {
        g_8C35A398[0] = -1;
        return 1;
    }
    return 0;
}

long f_8C0BC214(char *snd, char *obj, long mode)
{
    char buf[64];
    char c;

    if (f_8C0A9D9C(0, 3) == -1) {
        switch (mode) {
        case 0:
            f_8C09F4A8("Port00_15.MLT");
            if (snd && strlen(snd)) {
                sprintf(buf, "%s.snb", snd);
                f_8C0AA340(buf, &g_8C35A398[0], &g_8C35BD24);
            }
            if (obj && strlen(obj)) {
                sprintf(buf, "%s.osb", obj);
                f_8C09F448(buf, 0x42534F53, 0);
                sprintf(buf, "%s.snb", obj);
                f_8C0AA340(buf, &g_8C35A398[1], &g_8C35BD28);
            }
            break;
        case 1:
            if (snd && strlen(snd)) {
                sprintf(buf, "%s.snb", snd);
                f_8C0AA340(buf, &g_8C35A398[0], &g_8C35BD34);
                sprintf(buf, "%s.osb", snd);
                f_8C0AA340(buf, &g_8C35A398[2], &g_8C35BD3C);
            }
            if (obj && strlen(obj)) {
                sprintf(buf, "%s.snb", obj);
                f_8C0AA340(buf, &g_8C35A398[1], &g_8C35BD38);
                sprintf(buf, "%s.osb", obj);
                f_8C0AA340(buf, &g_8C35A398[3], &g_8C35BD40);
            }
            break;
        case 2:
            if (snd && strlen(snd)) {
                sprintf(buf, "%s.snb", snd);
                f_8C0AA340(buf, &g_8C35A398[0], &g_8C35BD44);
                sprintf(buf, "%s.osb", snd);
                f_8C0AA340(buf, &g_8C35A398[2], &g_8C35BD4C);
            }
            if (obj && strlen(obj)) {
                sprintf(buf, "%s.snb", obj);
                f_8C0AA340(buf, &g_8C35A398[1], &g_8C35BD48);
                sprintf(buf, "%s.osb", obj);
                f_8C09F448(buf, 0x42534F53, 1);
            }
            break;
        case 3:
            if (snd && strlen(snd)) {
                sprintf(buf, "%s.snb", snd);
                f_8C0AA340(buf, &g_8C35A398[0], &g_8C35BD44);
                sprintf(buf, "%s.osb", snd);
                f_8C0AA340(buf, &g_8C35A398[2], &g_8C35BD4C);
            }
            if (obj && strlen(obj)) {
                sprintf(buf, "%s.snb", obj);
                f_8C0AA340(buf, &g_8C35A398[1], &g_8C35BD48);
                sprintf(buf, "%s.osb", obj);
                f_8C0AA340(buf, &g_8C35A398[3], &g_8C35BD50);
            }
            break;
        }
    }
    c = f_8C0A9D9C(0, 3);
    if (c == -1 || c == -6) {
        g_8C35A398[0] = -1;
        g_8C35A398[1] = -1;
        g_8C35A398[2] = -1;
        g_8C35A398[3] = -1;
        return 1;
    }
    return 0;
}

void *f_8C0BC664(void)
{
    return g_8C35BD54;
}

void *f_8C0BC688(void)
{
    return g_8C35BD24;
}

void *f_8C0BC694(void)
{
    return g_8C35BD28;
}

void *f_8C0BC6A8(void)
{
    return g_8C35BD2C;
}

void *f_8C0BC6B4(void)
{
    return g_8C35BD30;
}

void *f_8C0BC6C8(void)
{
    return g_8C35BD34;
}

void *f_8C0BC6D4(void)
{
    return g_8C35BD38;
}

void *f_8C0BC6E8(void)
{
    return g_8C35BD3C;
}

void *f_8C0BC6F4(void)
{
    return g_8C35BD40;
}

void *f_8C0BC708(void)
{
    return g_8C35BD44;
}

void *f_8C0BC714(void)
{
    return g_8C35BD48;
}

void *f_8C0BC728(void)
{
    return g_8C35BD4C;
}

void *f_8C0BC734(void)
{
    return g_8C35BD50;
}

void *f_8C0BC748(unsigned short ch)
{
    unsigned char i;

    i = g_8C35B058[ch];
    return g_8C35B1D8[i].p88;
}

void *f_8C0BC780(unsigned short ch)
{
    unsigned char i;

    i = g_8C35B058[ch];
    return g_8C35B1D8[i].p28;
}

void *f_8C0BC7B8(unsigned short ch)
{
    unsigned char i;

    i = g_8C35B058[ch];
    return g_8C35B1D8[i].p24;
}

char *f_8C0BC7F0(unsigned short ch, unsigned char a)
{
    unsigned char i;
    unsigned short *t;
    unsigned short o;
    char *r;

    i = g_8C35B058[ch];
    t = g_8C35B1D8[i].p64;
    o = t[a];
    r = (char *)t;
    r += o;
    return r;
}

short f_8C0BC848(unsigned short ch, unsigned char n, unsigned char k)
{
    short *p;

    p = (short *)f_8C0BC7F0(ch, n);
    p += k * 3;
    return p[1];
}

short f_8C0BC890(unsigned short ch, unsigned char n, unsigned char k, short *out)
{
    short v;
    short *p;
    long x;

    p = (short *)f_8C0BC7F0(ch, n);
    p += k * 3;
    v = p[0];
    *out = v;
    return p[2];
}

void *f_8C0BC8E8(unsigned short ch, unsigned long flags)
{
    unsigned char i;

    i = g_8C35B058[ch];
    if (flags & 0x8300) {
        return g_8C35B1D8[i].p40;
    }
    if (flags & 0x600C00) {
        return g_8C35B1D8[i].p48;
    }
    if (flags & 0x1803000) {
        return g_8C35B1D8[i].p56;
    }
    PORT_ONLY(return 0;)
}

char *f_8C0BC976(unsigned long flags, unsigned short ch, unsigned char k)
{
    unsigned char i;
    unsigned short *p;
    unsigned short v;

    i = g_8C35B058[ch];
    if (flags & 0x8300) {
        p = g_8C35B1D8[i].p44;
    }
    if (flags & 0x600C00) {
        p = g_8C35B1D8[i].p52;
    }
    if (flags & 0x1803000) {
        p = g_8C35B1D8[i].p60;
    }
    if ((v = p[k]) == 0xFFFF) {
        v = p[0];
    }
    return (char *)p + v;
}

void *f_8C0BCA26(unsigned short ch)
{
    unsigned char i;

    i = g_8C35B058[ch];
    return g_8C35B1D8[i].p36;
}

CHRDATA *f_8C0BCA62(unsigned short ch)
{
    unsigned char i;

    i = g_8C35B058[ch];
    return &g_8C35B1D8[i];
}

void *f_8C0BCA98(unsigned short ch)
{
    unsigned char i;

    i = g_8C35B058[ch];
    return g_8C35B1D8[i].p72;
}

void *f_8C0BCAD0(unsigned short ch)
{
    unsigned char i;

    i = g_8C35B058[ch];
    return g_8C35B1D8[i].p76;
}

char f_8C0BCB08(unsigned short ch, short b, unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if ((q = f_8C0BCEE8(ch)) != 0) {
        r = q + 6;
        v = *(unsigned short *)r;
        r = q + v;
    }
    return r[k];
}

void *f_8C0BCB58(unsigned short ch)
{
    unsigned char i;

    i = g_8C35B058[ch];
    return g_8C35B1D8[i].p80;
}

void *f_8C0BCB90(unsigned short ch)
{
    unsigned char i;

    i = g_8C35B058[ch];
    return g_8C35B1D8[i].p84;
}

char *f_8C0BCBC8(unsigned long flags, unsigned short ch, unsigned char k)
{
    unsigned char i;
    unsigned short *p;
    unsigned short v;

    i = g_8C35B058[ch];
    p = g_8C35B1D8[i].p92;
    if (p) {
        if ((v = p[k]) == 0xFFFF) {
            v = p[0];
        }
        return (char *)p + v;
    }
    return 0;
}

char *f_8C0BCC3A(unsigned long flags, unsigned short ch, unsigned char k)
{
    unsigned char i;
    unsigned short *p;
    unsigned short v;

    i = g_8C35B058[ch];
    if (flags & 0x8300) {
        p = g_8C35B1D8[i].p96;
    }
    if (flags & 0x600C00) {
        p = g_8C35B1D8[i].p100;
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

void *f_8C0BCCF0(unsigned short ch)
{
    unsigned char i;

    i = g_8C35B058[ch];
    return g_8C35B1D8[i].p104;
}

void *f_8C0BCD1C(void)
{
    return g_8C35BD58;
}

void *f_8C0BCD38(void)
{
    return g_8C35BD5C;
}

char *f_8C0BCD48(unsigned long flags, unsigned short ch, unsigned char n, unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if ((q = f_8C0BCBC8(flags, ch, n)) != 0) {
        r = (char *)((unsigned short *)q + k);
        v = *(unsigned short *)r;
        r = q + v;
        return r;
    }
    return 0;
}

char *f_8C0BCDA8(unsigned char a, unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if (a == 255) {
        q = f_8C0BCD38();
    } else {
        q = f_8C0BCCF0(a);
    }
    if (q) {
        r = (char *)((unsigned short *)q + k);
        v = *(unsigned short *)r;
        r = q + v;
        return r;
    }
    return 0;
}

char *f_8C0BCE14(unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if ((q = f_8C0BCD1C()) != 0) {
        r = (char *)((unsigned short *)q + k);
        v = *(unsigned short *)r;
        r = q + v;
        return r;
    }
    return 0;
}

void *f_8C0BCE5C(unsigned short ch)
{
    unsigned char i;

    i = g_8C35B058[ch];
    return g_8C35B1D8[i].p32;
}

char *f_8C0BCE94(unsigned char a, unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if ((q = f_8C0BCE5C(a)) != 0) {
        r = (char *)((unsigned short *)q + k);
        v = *(unsigned short *)r;
        r = q + v;
        return r;
    }
    return 0;
}

void *f_8C0BCEE8(unsigned short ch)
{
    unsigned char i;

    i = g_8C35B058[ch];
    return g_8C35B1D8[i].p68;
}

char *f_8C0BCF20(unsigned char a, unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if ((q = f_8C0BCEE8(a)) != 0) {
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

long f_8C0BCF8C(unsigned long flags, unsigned short ch, unsigned char k)
{
    unsigned short *p;
    short x;
    unsigned short v;

    if ((p = (unsigned short *)f_8C0BCF20(ch, 1)) != 0) {
        v = p[k];
        if (flags & 256) {
            return (unsigned char)(v >> 8);
        } else {
            return (unsigned char)v;
        }
    }
    return 0;
}

short f_8C0BCFEE(unsigned short ch, unsigned short n, unsigned char k)
{
    ENT18 *q;
    short *p;
    short v;

    v = 0;
    if ((q = (ENT18 *)f_8C0BCF20(ch, 0)) != 0) {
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

char f_8C0BD116(unsigned long flags, unsigned short ch, unsigned char k, unsigned short idx, unsigned char mode)
{
    char *q;
    char *r;
    short x;
    long v;

    x = 0;
    switch (mode) {
    case 0:
        if (flags & 0x8300) {
            if ((q = f_8C0BD2BA(ch, 0)) != 0) {
                v = ((unsigned short *)q)[k];
                if (v == 0xFFFF) {
                    v = *(unsigned short *)q;
                }
                r = q + v;
                return r[idx];
            }
        } else if (flags & 0x600C00) {
            if ((q = f_8C0BD2BA(ch, 1)) != 0) {
                return q[idx];
            }
        } else {
            return 0;
        }
        break;
    case 1:
        if (flags & 0x8300) {
            if ((q = f_8C0BD2BA(ch, 2)) != 0) {
                v = ((unsigned short *)q)[k];
                if (v == 0xFFFF) {
                    v = *(unsigned short *)q;
                }
                r = q + v;
                return r[idx];
            }
        } else if (flags & 0x600C00) {
            if ((q = f_8C0BD2BA(ch, 3)) != 0) {
                return q[idx];
            }
        } else {
            return 0;
        }
        break;
    }
    return 0;
}

short f_8C0BD284(unsigned short ch)
{
    short *p;

    if ((p = (short *)f_8C0BCF20(ch, 11)) != 0) {
        return *p;
    }
    return 0;
}

char *f_8C0BD2BA(unsigned char a, unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if ((q = f_8C0BC748(a)) != 0) {
        r = (char *)((unsigned short *)q + k);
        v = *(unsigned short *)r;
        r = q + v;
        return r;
    }
    return 0;
}

short *f_8C0BD30E(unsigned short ch, unsigned char mode, unsigned char k)
{
    long a;
    short *q;
    long b;

    switch (mode) {
    case 0:
        if ((q = (short *)f_8C0BCF20(ch, 3)) != 0) {
            return q + k * 3;
        }
        break;
    case 1:
        if ((q = (short *)f_8C0BCF20(ch, 4)) != 0) {
            return q + k * 3;
        }
        break;
    }
    return 0;
}

char f_8C0BD39E(unsigned char mode, unsigned long id, unsigned short ch)
{
    long u44;
    unsigned short *q;
    long u36;
    unsigned short n;
    unsigned short e;
    long i;
    unsigned char k;
    short u24;
    FTR *f;
    unsigned char sub;
    char res;
    unsigned char sel;
    char list[5];
    unsigned char cnt;
    char ok;
    unsigned short m;
    long pad;
    char rnd;

    m = 0;
    pad = f_8C07A3E2(id);
    m = f_8C07A47E(pad, 1) & 3840;
    switch (mode) {
    case 0:
        q = (unsigned short *)f_8C0BCF20(ch, 7);
        rnd = 0;
        break;
    case 1:
        q = (unsigned short *)f_8C0BCF20(ch, 8);
        rnd = 0;
        break;
    case 2:
        q = (unsigned short *)f_8C0BCF20(ch, 9);
        rnd = 1;
        break;
    case 3:
        q = (unsigned short *)f_8C0BCF20(ch, 10);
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
                sub = f_8C0A3940(id);
                if ((e & 63) == sub) {
                    ok = 1;
                    break;
                }
                break;
            case 2:
                f = f_8C0A3836(id);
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
                    m = m & (256 << i);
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
                list[i] = -1;
                if (e & (256 << i)) {
                    list[cnt] = i;
                    cnt++;
                }
            }
            k = rand() * (float)cnt * 3.0517578125e-05f;
            res = list[k];
        }
    } else {
        res = 0;
    }
    return res;
}

long f_8C0BD668(unsigned short ch, unsigned short idx, short *out)
{
    unsigned short *p;
    unsigned short n;

    if ((p = (unsigned short *)f_8C0BCF20(ch, 12)) != 0) {
        n = *p++;
        if (idx < n) {
            p += idx * 5;
        l1:                     /* a label: SHC forgets what its registers hold */
            out[0] = *p++;
            out[1] = *p++;
            out[2] = *p++;
            out[3] = *p++;
            out[4] = *p++;
            return 1;
        }
    }
    return 0;
}

short f_8C0BD718(unsigned short ch)
{
    short u8;
    unsigned short *p;
    short v;

    v = 0;
    if ((p = (unsigned short *)f_8C0BCF20(ch, 12)) != 0) {
        v = *p++;
        return v;
    }
    return v;
}

void *f_8C0BD75E(char *name)
{
    long fh;
    long dir[2];
    long u20;
    long size;
    long stat;
    long u8;
    long err;
    void *buf;

    u20 = 0;
    buf = 0;
    stat = gdFsGetDrvStat();
    if ((err = gdFsGetDirInfo(name, dir)) == 0) {
        if ((fh = gdFsOpen(name, 0)) != 0) {
            gdFsGetFileSize(fh, &size);
            size = (size + 2047) >> 11;
            buf = syMalloc(size << 11);
            if (buf) {
                gdFsSeek(fh, 0, 0);
                gdFsRead(fh, size, buf);
            }
            gdFsClose(fh);
        }
    }
    return buf;
}

void *f_8C0BD81C(char *name, void *buf)
{
    long fh;
    long dir[2];
    long u16;
    long size;
    long stat;
    long u4;
    long err;

    u16 = 0;
    stat = gdFsGetDrvStat();
    if ((err = gdFsGetDirInfo(name, dir)) == 0) {
        if ((fh = gdFsOpen(name, 0)) != 0) {
            gdFsGetFileSize(fh, &size);
            size = (size + 2047) >> 11;
            if (buf) {
                gdFsSeek(fh, 0, 0);
                gdFsRead(fh, size, buf);
            }
            gdFsClose(fh);
        }
    }
    return buf;
}

long f_8C0BD8C2(unsigned short ch)
{
    unsigned char i;

    i = g_8C35B058[ch];
    return g_8C35B1D8[i].w110;
}

long f_8C0BD900(unsigned short ch)
{
    unsigned char slot;
    long u96[3];
    char buf[64];
    char u8[24];
    char c;
    CHRDATA *rec;

    slot = g_8C35BD20;
    if (g_8C35B058[ch] == 255) {
        g_8C35B0D8[ch] = slot;
        rec = &g_8C35B1D8[slot];
        switch (rec->b148) {
        case 0:
            if (f_8C0A9D9C(0, 0) == -1) {
                g_8C35B1D8[slot].p120 = 0;
                if (ch == 48) {
                    sprintf(buf, "%04x.FCB", ch);
                    f_8C0AA340(buf, &g_8C35A398[0], &g_8C35B1D8[slot].p120);
                } else {
                    sprintf(buf, "%04x.UNI", ch);
                    g_8C35B1D8[slot].p120 = f_8C0CC090(ch);
                    f_8C0AA3FC(buf, &g_8C35A398[0], &g_8C35B1D8[slot].p120);
                }
            }
            c = f_8C0A9D9C(0, g_8C35B1D8[slot].w108 + 2);
            if (c == -1 || c == -6) {
                g_8C35A398[0] = -1;
                g_8C35A398[1] = -1;
                g_8C35A398[2] = -1;
                g_8C35A398[3] = -1;
                g_8C35A398[4] = -1;
                rec->b148++;
            } else if (c < -2) {
                return 1;
            }
            break;
        case 1:
            if (f_8C0A9D9C(0, 4) == -1) {
                if (ch == 48) {
                    f_8C0BDDDA(ch, slot);
                } else {
                    f_8C0BE286(ch, slot);
                }
            }
            if (ch == 48) {
                c = f_8C0A9D9C(0, 1);
                if (c == -1 || c == -6) {
                    if (f_8C0A9D9C(2, g_8C35B1D8[slot].w108 + 2) == -1) {
                        f_8C0BE100(ch, slot);
                    }
                }
                c = f_8C0A9D9C(0, g_8C35B1D8[slot].w108 + 2);
                if (c == -1 || c == -6) {
                    g_8C35B058[ch] = slot;
                    g_8C35BD20++;
                    f_8C0A9CB8();
                    return 1;
                }
            } else {
                c = f_8C0A9D9C(0, g_8C35B1D8[slot].w108 + 2);
                if (c == -1 || c == -6) {
                    g_8C35B058[ch] = slot;
                    g_8C35BD20++;
                    f_8C0A9CB8();
                    return 1;
                }
            }
        }
        return 0;
    }
    return 1;
}

long f_8C0BDC70(unsigned short ch)
{
    unsigned char slot;
    long u96[3];
    char buf[64];
    char u8[24];
    char c;
    CHRDATA *rec;

    slot = g_8C35BD20;
    if (g_8C35B058[ch] == 255) {
        g_8C35B0D8[ch] = slot;
        rec = &g_8C35B1D8[slot];
        switch (rec->b148) {
        case 0:
            g_8C35B1D8[slot].p120 = 0;
            sprintf(buf, "%04x.UNI", ch);
            g_8C35B1D8[slot].p120 = f_8C0E9498(buf, 254, 13200);
            rec->b148++;
            break;
        case 1:
            if (f_8C0E9478() == 1) {
                rec->b148++;
            }
            break;
        case 2:
            f_8C0BE286(ch, slot);
            g_8C35B058[ch] = slot;
            g_8C35BD20++;
            f_8C0A9CB8();
            return 1;
        }
        return 0;
    }
    return 1;
}

void f_8C0BDDDA(unsigned short ch, unsigned char slot)
{
    char buf[64];

    g_8C35B1D8[slot].w108 = g_8C35B1D8[slot].p120[0];
    g_8C35B1D8[slot].w110 = g_8C35B1D8[slot].p120[1];
    g_8C35B1D8[slot].w112 = g_8C35B1D8[slot].p120[2];
    g_8C35B1D8[slot].w114 = g_8C35B1D8[slot].p120[3];
    g_8C35B1D8[slot].l12 = g_8C35B1D8[slot].p120[4];
    g_8C35B1D8[slot].l16 = g_8C35B1D8[slot].p120[5];
    g_8C35B1D8[slot].w116 = g_8C35B1D8[slot].p120[6];
    f_8C0BEB70((void **)&g_8C35B1D8[slot].p120);
    g_8C35B1D8[slot].p120 = 0;
    f_8C0A9CB8();
    g_8C35B1D8[slot].l8 = 1280;
    sprintf(buf, "%04x.ACB", ch);
    f_8C0AA340(buf, &g_8C35A398[0], &g_8C35B1D8[slot].p24);
    sprintf(buf, "%04x.CVB", ch);
    f_8C0AA340(buf, &g_8C35A398[1], &g_8C35B1D8[slot].p28);
    g_8C35B1D8[slot].p36 = 0;
    g_8C35B1D8[slot].p32 = 0;
    g_8C35B1D8[slot].p40 = 0;
    g_8C35B1D8[slot].p44 = 0;
    g_8C35B1D8[slot].p48 = 0;
    g_8C35B1D8[slot].p52 = 0;
    g_8C35B1D8[slot].p56 = 0;
    g_8C35B1D8[slot].p60 = 0;
    g_8C35B1D8[slot].p64 = 0;
    g_8C35B1D8[slot].p68 = 0;
    g_8C35B1D8[slot].p72 = 0;
    g_8C35B1D8[slot].p76 = 0;
    g_8C35B1D8[slot].p80 = 0;
    g_8C35B1D8[slot].p84 = 0;
    g_8C35B1D8[slot].p88 = 0;
}

void f_8C0BE100(unsigned short ch, unsigned char slot)
{
    char buf[64];
    long i;

    g_8C35B1D8[slot].l4 = g_8C35B1D8[slot].w108;
    g_8C35B1D8[slot].p0 = syMalloc((g_8C35B1D8[slot].w108 * g_8C35B1D8[slot].w110 * 32 + 31) & ~31);
    if (g_8C35B1D8[slot].p0) {
        for (i = 0; i < g_8C35B1D8[slot].w108; i++) {
            g_8C35B1D8[slot].p124[i] = g_8C35B1D8[slot].p0 + g_8C35B1D8[slot].w110 * i * 32;
            sprintf(buf, "%04X_%03X.TXB", ch, i);
            f_8C0AA3FC(buf, &g_8C35A398[i] + 2, &g_8C35B1D8[slot].p124[i]);
        }
    } else {
    }
}

void f_8C0BE286(unsigned short ch, unsigned char slot)
{
    unsigned long i;
    unsigned short *hdr;
    char *base;
    unsigned long n;
    unsigned long e;
    unsigned long type;
    unsigned long off;

    g_8C35B1D8[slot].l8 = 1280;
    g_8C35B1D8[slot].p20 = (char *)g_8C35B1D8[slot].p120;
    g_8C35B1D8[slot].p120 = 0;
    base = g_8C35B1D8[slot].p20;
    n = *(unsigned long *)base;
    for (i = 0; i < n; i++) {
        e = ((unsigned long *)base + i)[1];
        type = (unsigned char)(e >> 24);
        off = e & 0xFFFFFF;
        switch (type) {
        case 0:
            g_8C35B1D8[slot].p36 = (void *)(base + off);
            break;
        case 1:
            g_8C35B1D8[slot].p32 = (void *)(base + off);
            break;
        case 2:
            g_8C35B1D8[slot].p64 = (void *)(base + off);
            break;
        case 3:
            g_8C35B1D8[slot].p68 = (void *)(base + off);
            break;
        case 4:
            g_8C35B1D8[slot].p40 = (void *)(base + off);
            break;
        case 5:
            g_8C35B1D8[slot].p44 = (void *)(base + off);
            break;
        case 6:
            g_8C35B1D8[slot].p48 = (void *)(base + off);
            break;
        case 7:
            g_8C35B1D8[slot].p52 = (void *)(base + off);
            break;
        case 8:
            g_8C35B1D8[slot].p56 = (void *)(base + off);
            break;
        case 9:
            g_8C35B1D8[slot].p60 = (void *)(base + off);
            break;
        case 10:
            g_8C35B1D8[slot].p24 = (void *)(base + off);
            break;
        case 11:
            g_8C35B1D8[slot].p28 = (void *)(base + off);
            break;
        case 12:
            hdr = (unsigned short *)(base + off);
            g_8C35B1D8[slot].w108 = hdr[0];
            g_8C35B1D8[slot].w110 = hdr[1];
            g_8C35B1D8[slot].w112 = hdr[2];
            g_8C35B1D8[slot].w114 = hdr[3];
            g_8C35B1D8[slot].l12 = hdr[4];
            g_8C35B1D8[slot].l16 = hdr[5];
            g_8C35B1D8[slot].w116 = hdr[6];
            break;
        case 22:
            g_8C35B1D8[slot].l4 = g_8C35B1D8[slot].w108;
            g_8C35B1D8[slot].l4 = g_8C35B1D8[slot].w110;
            g_8C35B1D8[slot].p0 = base + off;
            break;
        case 13:
            g_8C35B1D8[slot].p80 = (void *)(base + off);
            break;
        case 14:
            g_8C35B1D8[slot].p72 = (void *)(base + off);
            break;
        case 15:
            g_8C35B1D8[slot].p84 = (void *)(base + off);
            break;
        case 16:
            g_8C35B1D8[slot].p76 = (void *)(base + off);
            break;
        case 17:
            g_8C35B1D8[slot].p88 = (void *)(base + off);
            break;
        case 18:
            g_8C35B1D8[slot].p92 = (void *)(base + off);
            break;
        case 19:
            g_8C35B1D8[slot].p96 = (void *)(base + off);
            break;
        case 20:
            g_8C35B1D8[slot].p100 = (void *)(base + off);
            break;
        }
    }
}

void f_8C0BE740(unsigned short ch, NJS_TEXLIST *list, NJS_TEXNAME *name, NJS_TEXINFO *info, long gidx)
{
    unsigned char slot;
    long i;
    long j;
    long k;
    char *p;

    slot = g_8C35B058[ch];
    g_8C35B1D8[slot].w110 = g_8C35B1D8[slot].w110 / 16;
    g_8C35B1D8[slot].w112 = g_8C35B1D8[slot].w112 / 16;
    g_8C35B1D8[slot].w114 = g_8C35B1D8[slot].w114 * 16;
    g_8C35B1D8[slot].l16 = g_8C35B1D8[slot].l16 * 16;
    k = 0;
    for (i = 0; i < g_8C35B1D8[slot].w108; i++) {
        p = g_8C35B1D8[slot].p0 + g_8C35B1D8[slot].w110 * i * 512;
        for (j = 0; j < g_8C35B1D8[slot].w110; j++) {
            if (g_8C35B1D8[slot].w112 <= g_8C35B1D8[slot].w110 * i + j) {
                break;
            }
            njSetTextureInfo(info, p, 1280, g_8C35B1D8[slot].l12, g_8C35B1D8[slot].l16);
            njSetTextureName(name, info, gidx + k, 0x40800000);
            p += g_8C35B1D8[slot].w114;
            info++;
            name++;
            k++;
        }
    }
    list->nbTexture = g_8C35B1D8[slot].w112;
}

void f_8C0BE982(unsigned short ch)
{
    long u12;
    unsigned char slot;
    char u0[11];

    slot = g_8C35B058[ch];
    f_8C0BEB70((void **)g_8C35B1D8[slot].p0);
}

void f_8C0BE9C4(unsigned short ch)
{
    unsigned char slot;
    char u4[16];
    CHRDATA *rec;

    slot = g_8C35B0D8[ch];
    if (slot != 255) {
        rec = &g_8C35B1D8[slot];
        if (rec->p20) {
            f_8C0BEB70((void **)&rec->p20);
        }
        if (rec->p120) {
            f_8C0BEB70((void **)&rec->p120);
        }
        f_8C0BBE64(rec);
        g_8C35B058[ch] = 255;
        g_8C35B0D8[ch] = 255;
    }
}

void f_8C0BEA54(unsigned short mode)
{
    switch (mode) {
    case 0:
        f_8C0BEB70(&g_8C35BD24);
        f_8C0BEB70(&g_8C35BD28);
        f_8C0BEB70(&g_8C35BD2C);
        f_8C0BEB70(&g_8C35BD30);
        break;
    case 1:
        f_8C0BEB70(&g_8C35BD34);
        f_8C0BEB70(&g_8C35BD38);
        f_8C0BEB70(&g_8C35BD3C);
        f_8C0BEB70(&g_8C35BD40);
        break;
    case 2:
        f_8C0BEB70(&g_8C35BD44);
        f_8C0BEB70(&g_8C35BD48);
        f_8C0BEB70(&g_8C35BD4C);
        f_8C0BEB70(&g_8C35BD50);
        break;
    case 3:
        f_8C0BEB70(&g_8C35BD44);
        f_8C0BEB70(&g_8C35BD48);
        f_8C0BEB70(&g_8C35BD4C);
        f_8C0BEB70(&g_8C35BD50);
        break;
    }
    f_8C0A9C54();
}

void f_8C0BEB26(void)
{
    f_8C0BEB70(&g_8C35BD54);
    f_8C0BEB70(&g_8C12C06C);
    f_8C0BEB70(&g_8C12C074);
    f_8C0BEB70(&g_8C12C070);
    f_8C0BEB70(&g_8C35BD58);
    f_8C0BEB70(&g_8C35BD5C);
}

void f_8C0BEB70(void **p)
{
    if (*p) {
        syFree(*p);
        *p = 0;
    }
}

long f_8C0BEB96(void)
{
    long i;

    for (i = 0; i < 32; i++) {
        g_8C35B158[i] = 0;
    }
    return 0;
}

long f_8C0BEBCA(char **list, long n)
{
    long i;
    char **q;
    char c;

    if (f_8C0A9D9C(0, n + 255L) == -1) {
        q = list;
        for (i = 0; i < n; i++) {
            f_8C0AA340(*q, &g_8C35A398[i], &g_8C35B158[i]);
            q++;
        }
    }
    c = f_8C0A9D9C(0, n + 255L);
    if (c == -1 || c == -6) {
        f_8C0A9C54();
        f_8C0A9CB8();
        return 1;
    }
    if (c < -2) {
        return 0;
    }
    return 0;
}

void f_8C0BEC9C(void)
{
    long i;

    for (i = 0; i < 32; i++) {
        f_8C0BEB70(&g_8C35B158[i]);
    }
}

long f_8C0BECD0(char *name)
{
    long fh;
    long dir[2];
    long size;
    long stat;
    long u12;
    long err;
    unsigned long total;
    unsigned long maxfree;

    stat = gdFsGetDrvStat();
    if ((err = gdFsGetDirInfo(name, dir)) == 0) {
        if ((fh = gdFsOpen(name, 0)) != 0) {
            gdFsGetFileSize(fh, &size);
            size = (size + 2047) >> 11;
            syMallocStat(&total, &maxfree);
            gdFsClose(fh);
            if (maxfree >= size << 11) {
                return 1;
            }
        }
    }
    return 0;
}

long f_8C0BED72(unsigned short ch)
{
    unsigned char slot;
    unsigned long i;
    char u32[72];
    unsigned short *hdr;
    char *base;
    unsigned long n;
    unsigned long e;
    unsigned long type;
    unsigned long off;
    long u4;
    CHRDATA *rec;

    if (g_8C35B058[ch] != 255) {
        slot = g_8C35B0D8[ch];
        rec = &g_8C35B1D8[slot];
        base = rec->p20;
        n = *(unsigned long *)base;
        for (i = 0; i < n; i++) {
            e = ((unsigned long *)base + i)[1];
            type = (unsigned char)(e >> 24);
            off = e & 0xFFFFFF;
            if (type == 22) {
                rec->p20 = syRealloc(rec->p20, off);
                break;
            }
        }
        base = g_8C35B1D8[slot].p20;
        n = *(unsigned long *)base;
        for (i = 0; i < n; i++) {
            e = ((unsigned long *)base + i)[1];
            type = (unsigned char)(e >> 24);
            off = e & 0xFFFFFF;
        switch (type) {
        case 0:
            g_8C35B1D8[slot].p36 = (void *)(base + off);
            break;
        case 1:
            g_8C35B1D8[slot].p32 = (void *)(base + off);
            break;
        case 2:
            g_8C35B1D8[slot].p64 = (void *)(base + off);
            break;
        case 3:
            g_8C35B1D8[slot].p68 = (void *)(base + off);
            break;
        case 4:
            g_8C35B1D8[slot].p40 = (void *)(base + off);
            break;
        case 5:
            g_8C35B1D8[slot].p44 = (void *)(base + off);
            break;
        case 6:
            g_8C35B1D8[slot].p48 = (void *)(base + off);
            break;
        case 7:
            g_8C35B1D8[slot].p52 = (void *)(base + off);
            break;
        case 8:
            g_8C35B1D8[slot].p56 = (void *)(base + off);
            break;
        case 9:
            g_8C35B1D8[slot].p60 = (void *)(base + off);
            break;
        case 10:
            g_8C35B1D8[slot].p24 = (void *)(base + off);
            break;
        case 11:
            g_8C35B1D8[slot].p28 = (void *)(base + off);
            break;
        case 12:
            hdr = (unsigned short *)(base + off);
            g_8C35B1D8[slot].w108 = hdr[0];
            g_8C35B1D8[slot].w110 = hdr[1];
            g_8C35B1D8[slot].w112 = hdr[2];
            g_8C35B1D8[slot].w114 = hdr[3];
            g_8C35B1D8[slot].l12 = hdr[4];
            g_8C35B1D8[slot].l16 = hdr[5];
            g_8C35B1D8[slot].w116 = hdr[6];
            break;
        case 22:
            g_8C35B1D8[slot].l4 = g_8C35B1D8[slot].w108;
            g_8C35B1D8[slot].l4 = g_8C35B1D8[slot].w110;
            g_8C35B1D8[slot].p0 = 0;
            break;
        case 13:
            g_8C35B1D8[slot].p80 = (void *)(base + off);
            break;
        case 14:
            g_8C35B1D8[slot].p72 = (void *)(base + off);
            break;
        case 15:
            g_8C35B1D8[slot].p84 = (void *)(base + off);
            break;
        case 16:
            g_8C35B1D8[slot].p76 = (void *)(base + off);
            break;
        case 17:
            g_8C35B1D8[slot].p88 = (void *)(base + off);
            break;
        case 18:
            g_8C35B1D8[slot].p92 = (void *)(base + off);
            break;
        case 19:
            g_8C35B1D8[slot].p96 = (void *)(base + off);
            break;
        case 20:
            g_8C35B1D8[slot].p100 = (void *)(base + off);
            break;
        }

        }
        return 1;
    }
    return 0;
}
