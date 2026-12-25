/* demoplay.c - the player of the scripted demos (opening, how to play, staff roll, middle and
 * boss scenes, endings, logo): reads a demo's script (dmo*.lz) and its pictures (dmo*.dmx) in
 * the background, a little each frame, and runs its objects
 * From kofxi-atomiswave's src/game/demoplay.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

/* an object of the demo, as far as its script commands read it */
typedef struct {
    TASK *t0;                   /* 0: its task */
    int l4;                    /* 4: its data */
    short *p8;                  /* 8: the script's start */
    short *p12;                 /* 12: where the script is */
    int *l16;                  /* 16: the scripts' offsets */
    int l20;                   /* 20 */
    unsigned char b24;
    unsigned char b25;          /* 25: its slot */
    char unk26[2];
    unsigned int l28;          /* 28: its number, from bit 12 */
    short w32;                  /* 32 */
    char unk34[2];
    float f36;                  /* 36: x */
    float f40;                  /* 40: y */
    char unk44[4];
    short w48;                  /* 48: w */
    short w50;                  /* 50: h */
    short w52;                  /* 52: y */
    short w54;                  /* 54 */
    short w56;                  /* 56: x */
    short w58;                  /* 58 */
    short w60;                  /* 60 */
    short w62;                  /* 62 */
    short w64;                  /* 64 */
    short w66;                  /* 66 */
    unsigned char b68;
    unsigned char b69;
    short w70;                  /* 70 */
    short w72;                  /* 72 */
    char unk74[98];
    char b172;                  /* 172 */
    char unk173[3];
    int l176;                  /* 176 */
    unsigned short w180;        /* 180: frames left to wait */
    char unk182[2];
    int l184;                  /* 184: flags; 4 ends the frame's commands, 64 */
    unsigned char b188;         /* 188: the kind of demo */
    unsigned char b189;         /* 189: which one */
    char b190;                  /* 190: its sound */
    char unk191;
    char b192;                  /* 192: a box */
    char unk193[3];
    int l196;                  /* 196: its colour */
    char b200[6];               /* 200: its edges */
    char unk206[2];
    char b208[3];               /* 208: a circle */
    char unk211;
    unsigned short w212;        /* 212: its radius */
} DOBJ;

/* a demo's file: the kind and number it is for (8 bytes) */
typedef struct {
    char *name;                 /* 0 */
    unsigned char b4;           /* 4: the kind */
    unsigned char b5;           /* 5: the number */
} DEMOFILE;

/* the head of a demo's script */
typedef struct {
    int l0;
    unsigned short w4;          /* 4: its pictures */
    unsigned short w6;          /* 6: the size of a picture's name */
    int l8;                    /* 8: where the names start */
    int l12;                   /* 12: where the script starts */
    int l16;
    int l20;                   /* 20: it has text */
} DEMOHEAD;

/* the script's nth picture to read (w0) and to load as textures (w2), -1 at the end */
typedef struct {
    short w0;
    short w2;
} LOADPAIR;

/* Ninja's NJS_TEXLIST */
typedef struct {
    void *textures;
    int nbTexture;
} NJS_TEXLIST;

/* a picture's textures */
typedef struct {
    NJS_TEXLIST tl;
    unsigned int l8;           /* 8: its number, from bit 12 */
} DTEX;

/* where a picture is in the demo's file */
typedef struct {
    int l0;                    /* 0: its size */
    int l4;                    /* 4: where it starts */
} DPOS;

/* the head of an unpacked picture: its tiles, a grid of b20 by b21 */
typedef struct {
    int l0;
    int l4;                    /* 4: the global index of its first texture */
    int l8;
    int l12;                   /* 12: where the tiles start */
    short w16;                  /* 16: a tile's width */
    short w18;                  /* 18: a tile's height */
    unsigned char b20;          /* 20: tiles across */
    unsigned char b21;          /* 21: tiles down */
    char unk22[2];
    unsigned char b24;          /* 24: the textures' format */
} DPIC;

/* Ninja's NJS_TEXNAME, NJS_TEXINFO and NJS_TEXSURFACE, as this file reads them */
typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;

typedef struct {
    int l0;                    /* 0: Type */
    int l4;
    int l8;
    int l12;                   /* 12: nWidth */
    int l16;                   /* 16: nHeight */
} NJS_TEXSURFACE;

typedef struct {
    void *texaddr;
    NJS_TEXSURFACE texsurface;
    char unk24[12];
} NJS_TEXINFO;

typedef struct {
    int l0;
    short w4;
    short w6;
} TEXSIZE;

/* the work of "DMO_CLEAR_TASK" */
typedef struct {
    unsigned short w0;          /* 0: the demo's pictures */
    unsigned short w2;          /* 2: the next to free */
    unsigned char b4;           /* 4: the step */
} CLEARW;

extern DEMOHEAD *D_009BAF68;           /* the demo's script */
extern DTEX D_009BAF70[];
extern unsigned char game_language;
extern void *D_009BD514;
extern TASK *D_009BA240[80];
extern unsigned int D_009BDA28;

/* what each kind of demo has: 1 its pictures in a file, 2 staff roll, 8 a choice of number */
const char D_003DD6E8[13] = { 0, 0, 0, 8, 11, 11, 11, 15, 0, 0, 0, 0, 1 };

/* the music of each demo */
const DEMOFILE D_003DD770[15] = {
    { "demo_1", 7, 0 },
    { "demo_2", 7, 1 },
    { "demo_3", 7, 2 },
    { "demo_4", 7, 3 },
    { "demo_5", 7, 4 },
    { "demo_6", 7, 5 },
    { "demo_7", 7, 6 },
    { "demo_8", 7, 7 },
    { "demo_9", 7, 8 },
    { "demo_10", 7, 9 },
    { "demo_11", 7, 10 },
    { "demo_12", 7, 11 },
    { "demo_13", 4, 0 },
    { "demo_14", 5, 0 },
    { "demo_15", 6, 0 },
};

/* the memory each kind takes */
extern const int D_003DD7F0[15];

/* whether each kind reads its pictures from one file */
extern const char D_003DD830[15];

/* each kind's file of pictures */
char *D_003637A0[14] = {
    "dmoOpening_00.dmx", "", "dmoStaffRoll_02.dmx", "dmoMiddle_03.dmx", "dmoMiddleBoss_04.dmx",
    "dmoBossBefore_05.dmx", "dmoBossAfter_06.dmx", "", "dmoCoinIn.dmx", "dmoCoinIn.dmx",
    "", "dmoLogo.dmx", "", ""
};

/* the script of each demo */
extern const DEMOFILE D_003DE300[93];

void *D_009BA380[128] = { 0 };         /* each picture, packed */
void *D_009BA580[128] = { 0 };         /* and its unpacker */
void *D_009BA780 = 0;                  /* the pool's memory */
short D_003637D8 = -1;                 /* the picture being unpacked */
char D_009BA788 = 0;                   /* one is being read */
short D_003637E0 = -1;
short D_003637E8 = -1;                 /* the one being read */
void *D_009BA790 = 0;                  /* the file of pictures */
int D_009BA798 = 0;
char *D_009BA7A0 = 0;
void *D_009BA7A8 = 0;                  /* the script, packed */
short D_003637F0 = -1;
short D_003637F8 = -1;
LOADPAIR *D_009BA7B0 = 0;
extern unsigned short g_8C131A54;
extern unsigned short g_8C131A56;
extern unsigned short g_8C131A58;
unsigned short D_009BA7C8 = 0;         /* the texture being loaded */

void *syMallocMulti(void *pool, unsigned int size);
TASK *func_00155B50(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void *syReallocMulti(void *pool, void *p, int size);
unsigned int syTmrGetCount(void);
unsigned int syTmrDiffCount(unsigned int a, unsigned int b);
void nuLoadTextureReqStop(void);
void njReleaseTexture(void *tl);
void njSetTextureInfo(NJS_TEXINFO *info, void *tex, int type, int w, int h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned int index, unsigned int attr);
unsigned int njCalcTexture(int flag);
unsigned int njCalcTextureSize2(TEXSIZE *s);
int njCheckAttrGlobalIndex(NJS_TEXLIST *tl, int n, int *a, int *b);
int njEntryTextureManageNum(NJS_TEXLIST *tl, int n, int a, int b, TEXSIZE *s, void **man);
int njLoadTextureManageNum(void *man, void *tex);
void njReleaseTextureManageNum(void *man);
void func_0018F420(void **pp);
void func_0017AF80(void);
void func_00163D80(void **p);
void *func_00163DF0(void);
void func_00163E00(void);
void func_00163D70(void);
void func_001986B0(void);
void func_0019ACB0(void);
void func_0018F2B0(int n);
void func_00155CA0(TASK *t);
void syMallocMultiDelete(void *pool);
void syFree(void *p);
char func_00163DE0(void);
void syFreeMulti(void *pool, void *p);
void syMallocMultiCreate(void *pool, void *mem, int size);
void *syMalloc(unsigned int size);
void syMemSet(void *p, int c, int n);
void syMemSet2(void *p, short c, int n);
void syMemSet4(void *p, int c, int n);
void syMemSet32(void *p, int c, int n);
int syTmrMicroToCount(int us);
int gdFsRead(void *f, int sectors, void *buf);
int gdFsSeek(void *f, int pos, int whence);
int gdFsTell(void *f);
void njSetTexture(void *tl);
void njReleaseTextureNum(int n);
void func_0017A530(DOBJ *o);
void func_00197FF0(void);
void func_0018D6F0(char *a, char *name, int b);
void func_00163D40(void *pool);
void *f_8C0E9498(char *name, int a, int b);
void *f_8C0E9048(char *name, void **p);
char f_8C0E921A(void **p);
void *f_8C0E9550(void **f, int skip, int n);
void *func_00163E40(char *name);
void func_00198380(void);
char func_00198390(void);
void *func_001985D0(void *p, int a, void *pool, void (*func)(void));

char func_00176A20(unsigned char kind);
char func_00176A80(unsigned char kind);
int func_00176AE0(char *a);
void func_00176BF0(char *p, int off);
void func_001775A0(short i);
void *f_8C0D85EC(void **f, DPOS *e);
char *f_8C0D8670(short i);
int func_00178040(int t);
short f_8C0D8F68(short i, int c);
char *func_00178470(char kind, char no);
short func_00177BA0(void);
void func_00177CC0(DTEX *a);
void func_00177CF0(DPIC *pic, NJS_TEXNAME *tex);
char func_00177E30(unsigned short i);
int f_8C0D8CB8(NJS_TEXLIST *tl, int n);
void func_00178170(TASK *t);

/* the file's variables, in the order they have in RAM (8C3697A4-8C369DE4) */
unsigned char D_009BAC60[128];          /* each picture's flags */
char D_009BAD80[128];                   /* the picture is being read */
int D_009BAD78[12];                    /* the demo's memory pool */
short D_009BAD70;                       /* the kind of demo */
char D_009BACF0[128];                   /* the picture is being unpacked */
char D_009BACE8;                        /* the step of "DMO_CLEAR_TASK" */
void *D_009BACE0;
char D_009BABE0[128];
DPOS D_009BA7E0[128];
int D_009BA7D8;                        /* the time a frame's work may take */
short D_009BA7D0;

int func_0019F560(int bytes);

extern unsigned char D_009CB285;
extern unsigned char D_009E9780;
extern unsigned char D_0092F35F;
extern char D_003DE658[];
void func_00342800(int kind, int no);
void func_0032D220(void);
int func_001284A8(char *fmt, ...);
int func_001A3F30(char *name, void *buf, int size);
int func_001A3DB0(char *name, void *buf);
void func_001A5710(void *pool, void *buf);
void func_0032C890(int n, void *p);
void *func_0032C8B0(int n, int i);

/* frees *p and clears it */
void func_001769B0(void **p)
{
    if (*p) {
        syFreeMulti(D_009BAD78, *p);
        *p = 0;
    }
}

char func_001769F0(unsigned char kind)
{
    return D_003DD6E8[kind] & 1;
}

char func_00176A20(unsigned char kind)
{
    return D_003DD6E8[kind] & 2;
}

char func_00176A50(unsigned char kind)
{
    return D_003DD6E8[kind] & 4;
}

char func_00176A80(unsigned char kind)
{
    return D_003DD6E8[kind] & 8;
}

/* finds which pictures the script loads and when */
void func_00176AB0(char *p)
{
    int off;

    off = 0;
    off = func_00176AE0(p);
    func_00176BF0(p, off);
}

/* counts the script's loads and frees and makes the table for them */
int func_00176AE0(char *a)
{
    unsigned int k = 0;
    unsigned int c = 0;
    int m = 0;
    int n = 0;
    unsigned int off = 0;
    char *p = 0;

    p = a;
    m = 0;
    p = p + 12;
    off = *(int *)p;
    p = a;
    p = (char *)(off + p);
    n = 0;
    do {
        c = *p;
        if ((9 == c || c == 10) && !D_009BA7A0) {
            D_009BA7A0 = p;
        }
        if (c == 21) {
            n++;
        } else if (c == 24) {
            m++;
        }
        if (9 == c || 28 == c) {
            p = 2 + p;
        } else {
            p = p + 4;
        }
    } while (c != 11);
    if (m < n) {
        k = n;
    } else {
        k = m;
    }
    D_009BA7B0 = syMallocMulti(D_009BAD78, (1 + k) * 4);
    syMemSet2(D_009BA7B0, 0xFFFF, (1 + k) * sizeof(LOADPAIR) / 2);
    D_009BA7D0 = k;
    return off;
}

/* fills the table */
void func_00176BF0(char *a, int off)
{
    char *p = 0;
    int c = 0;
    int n = 0;
    int m = 0;
    int x = 0;

    p = a;
    p += off;
    n = 0;
    m = 0;
    do {
        c = *p;
        if (c == 21) {
            p += 2;
            D_009BA7B0[n].w0 = *(short *)p - 1;
            p += 2;
            n++;
        } else if (c == 24) {
            p += 2;
            D_009BA7B0[m].w2 = *(short *)p - 1;
            p += 2;
            m++;
        } else if (c == 9 || c == 28) {
            p += 2;
        } else {
            p += 4;
        }
    } while (c != 11);
    p = 0;
    D_003637F0 = 0;
    D_003637F8 = 0;
}

/* clears the player */
void func_00176CB0(void)
{
    int x = 0;

    D_009BA790 = 0;
    D_009BA7D8 = syTmrMicroToCount(13200);
    D_003637E8 = -1;
    D_003637D8 = -1;
    D_009BAF68 = 0;
    D_009BA798 = 0;
    D_009BA7A0 = 0;
    syMemSet(D_009BAD80, 0, 128);
    syMemSet(D_009BACF0, 0, 128);
    syMemSet(D_009BAC60, 0, 128);
    syMemSet(D_009BABE0, 0, 128);
    syMemSet(D_009BAF70, 0, 1536);
    syMemSet4(D_009BA580, 0, 128);
    syMemSet4(D_009BA380, 0, 128);
    D_003637E0 = -1;
}

char func_00176DA0(short kind)
{
    return func_00176A80(kind);
}

/* starts reading the script of the object's demo */
void func_00176DB0(DOBJ *o)
{
    unsigned int i;
    int kind = o->b188;
    int no = -1;
    char *name = 0;
    void *buf;
    char *x;
    int size;
    int n;
    if ((D_009CB285 == 1) && (D_009E9780 != 10)) {
        switch (kind) {
        case 3:

        case 4:

        case 5:

        case 6:
            return;
        }
    }
    if (func_001769F0(kind)) {
        func_0017A530(o);
        no = o->b189;
        for (i = 0; i < 107; i++) {
            if ((D_003DE300[i].b4 == kind) && (D_003DE300[i].b5 == no)) {
                name = D_003DE300[i].name;
                break;
            }
        }

    } else {
        for (i = 0; i < 107; i++) {
            if (D_003DE300[i].b4 == kind) {
                if (D_003DE300[i].b4 == 11) {
                    switch (D_0092F35F) {
                    case 0:
                        name = D_003DE300[i].name;
                        break;

                    default:
                        name = D_003DE300[i + 1].name;
                    }

                } else {
                    name = D_003DE300[i].name;
                }
                break;
            }
        }
    }
    if (!name) {
        D_009BAF68 = 0;
        D_009BA7A8 = 0;
        return;
    }
    func_00342800(kind, no);
    func_0032D220();
    func_001284A8("back up released\n");
    size = (D_003DD7F0[kind] + 31) & (~31);
    D_009BA780 = syMalloc(size);
    if (!D_009BA780) {
        return;
    }
    syMallocMultiCreate(D_009BAD78, D_009BA780, size);
    if (func_00176A20(kind)) {
        x = func_00178470(kind, no);
        func_00197FF0();
        func_0018D6F0("", x, 3);
    }
    buf = syMallocMulti(D_009BAD78, size);
    if (D_003DE658[kind]) {
        n = func_001A3F30(name, buf, size);
    } else {
        n = func_001A3DB0(name, buf);
    }
    syReallocMulti(D_009BAD78, buf, n);
    func_001A5710(D_009BAD78, buf);
    func_0032C890(0, buf);
    D_009BAF68 = func_0032C8B0(0, 0);
}

/* whether the script is read */
int func_001770C0(void)
{
    if (!D_009BAF68) {
        return 0;
    } else {
        return 1;
    }
}

/* frees the pictures the script no longer wants, as many as the frame allows */
extern unsigned short D_00363800;     /* the picture left half way, */
extern unsigned short D_009BA7B8;     /* its texture, */
extern unsigned short D_009BA7C0;     /* and where to go on */

void func_001770D0(void)
{
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    int i;
    int j;
    int max;
    int n;
    DTEX *a;
    NJS_TEXLIST *q;
    int lim;
    int k;
    unsigned char *r;
    unsigned short at;

    m1 = 188;
    r = 0;
    m3 = 10;
    a = 0;
    max = 0;
    k = 0;
    q = 0;
    m2 = 211;
    n = D_009BAF68->w4;
    /* D_009BA7C0, by way of the variable after it: only so does its address come first, as in the original */
    at = *(unsigned short *)((unsigned char *)&D_009BA7C8 - 8);
    lim = D_009BA7D8;
    if (at >= n) {
        at = D_009BA7C0 = 0;
    }
    for (i = at; i < n; i++) {
        r = &D_009BAC60[i];
        if (!(*r & 64)) {
            continue;
        }
        if (!(*r & m3)) {
            continue;
        }
        if (!(*r & 128)) {
            continue;
        }
        if (!(*r & 8)) {
            if (*r & 2) {
                *r |= 8;
            }
            continue;
        }
        a = &D_009BAF70[i];
        q = &a->tl;
        if (q->textures) {
            njSetTexture(q);
            if (i == D_00363800) {
                k = D_009BA7B8;
            }
            max = q->nbTexture;
            for (j = k; j < max; j++) {
                if (func_00178040(lim)) {
                    D_009BA7B8 = j;
                    return;
                }
                func_0019F390(j);
            }
        }
        D_00363800 = 0xFFFF;
        D_009BA7B8 = 0;
        func_001769B0(&q->textures);
        q->nbTexture = 0;
        a->l8 = 0;
        D_009BABE0[i] = 1;
        if (*r & 2) {
            func_001769B0(&D_009BA580[i]);
            func_001769B0(&D_009BA380[i]);
            *r &= m2;
        }
        *r &= m1;
        *r &= 0x7F;
        if (func_00178040(lim)) {
            return;
        }
    }
    D_009BA7C0 = 0;
}

/* the next picture to read, or -1 */
short func_00177350(short max)
{
    int n;
    int i;

    i = D_003637F0;
    if (i > D_009BA7D0) {
        return -1;
    }
    n = D_009BA7B0[i].w0;
    if (n == -1) {
        return -1;
    }
    if (D_009BAC60[n] & 64) {
        D_003637F0++;
        return -1;
    }
    if (D_009BA380[n] || D_009BA580[n]) {
        return -1;
    }
    return n;
}

/* reads pictures ahead, as many as the frame allows */
extern short func_00177350(short n);
extern void func_001A51F0(void *pool, unsigned int *used, unsigned int *left);
void func_00177420(TASK *t)
{
    short k;
    short n;
    unsigned int **q;
    unsigned int used;
    unsigned int left;

    if (!D_009BAF68) {
        return;
    }
    n = D_009BAF68->w4;
    for (;;) {
        k = func_00177350(n);
        if (k < 0) {
            break;
        }
        q = (unsigned int **)&D_009BA380[k];
        *q = (unsigned int *)func_0032C8B0(0, k + 1);
        func_001A51F0(D_009BAD78, &used, &left);
        if (**q > left) {
            *q = 0;
            break;
        }
        func_001775A0(k);
    }
}

/* a picture is unpacked: frees the packed one */
void func_001774E0(void)
{
    int i;

    i = D_003637D8;
    if (D_009BACF0[i]) {
        if (D_009BA380[i]) {
            syFreeMulti(D_009BAD78, D_009BA380[i]);
            D_009BA380[i] = 0;
        }
        D_009BACF0[i] = 0;
        D_009BAC60[i] |= 64;
        D_009BAC60[i] &= 239;
        D_003637D8 = -1;
    }
    D_003637F0++;
}

/* starts unpacking picture i, or the first one read if -1 */
void func_001775A0(short i)
{
    int j;
    int n;

    n = D_009BAF68->w4;
    if (i < -1 || i >= n) {
        return;
    }
    if (func_00198390()) {
        if (D_003637D8 >= 0) {
            return;
        }
        if (i < 0) {
            for (j = 0; j < n; j++) {
                if (!D_009BA380[j]) {
                    continue;
                }
                if (!D_009BAD80[j]) {
                    i = j;
                    break;
                }
            }
            if (i < 0) {
                return;
            }
        }
        if (!D_009BA580[i]) {
            D_009BA580[i] = func_001985D0(D_009BA380[i], D_009BA7D8, D_009BAD78, func_001774E0);
            if (D_009BA580[i]) {
                D_009BACF0[i] = 1;
                D_009BAC60[i] |= 16;
                D_003637D8 = i;
            } else {
                D_009BACF0[i] = 0;
                D_009BAC60[i] &= 239;
                D_003637D8 = -1;
            }
        }
    }
}

/* opens the file of pictures and reads where each one is */
void *func_00177750(char *name)
{
    int u36;
    void *buf;
    char *tbl;
    int n;
    int sz;
    int u16;
    int i;
    int *a;
    int *b;
    void *f;

    f = func_00163E40(name);
    sz = func_0019F560(2);
    buf = syMallocMulti(D_009BAD78, sz * 2048);
    if (buf) {
        syMemSet32(buf, 0, (sz * 2048) >> 5);
        gdFsRead(f, sz, buf);
    } else {
        return 0;
    }
    n = *(unsigned short *)buf;
    syFreeMulti(D_009BAD78, buf);
    buf = 0;
    sz = func_0019F560(n * 12 + 4);
    tbl = syMallocMulti(D_009BAD78, sz * 2048);
    if (tbl) {
        syMemSet32(tbl, 0, (sz * 2048) >> 5);
        gdFsSeek(f, 0, 1);
        gdFsRead(f, sz, tbl);
    } else {
        return 0;
    }
    a = (int *)(tbl + 8);
    b = (int *)(tbl + 12);
    for (i = 0; i < n; i++) {
        D_009BA7E0[i].l4 = a[i * 3];
        D_009BA7E0[i].l0 = b[i * 3];
    }
    syFreeMulti(D_009BAD78, tbl);
    tbl = 0;
    return f;
}

/* loads the unpacked pictures' textures, one at a time, as many as the frame allows */
void func_001779C0(TASK *t)
{
    unsigned int lim = D_009BA7D8;
    int i;
    DTEX *a;
    int n;
    int cur;

    cur = D_003637E0;
    for (;;) {
        if (cur >= 0) {
            a = &D_009BAF70[cur];
            n = a->tl.nbTexture;
            do {
                if (!!func_00178040(lim)) {
                    return;
                }
                D_009BA7C8++;
            } while (D_009BA7C8 < n);
            D_009BAC60[cur] &= 254;
            D_009BAC60[cur] |= 32;
            D_003637E0 = -1;
            D_003637F8++;
        }
        D_009BA7C8 = 0;
        i = func_00177BA0();
        D_003637E0 = i;
        if (i < 0) {
            return;
        }
        if (func_00177E30(i) == 0) {
            return;
        }
        a = &D_009BAF70[i];
        if ((a->l8 >> 12) - 1 == i) {
            func_00177CC0(a);
        } else {
            D_003637E0 = -1;
            D_009BAC60[i] |= 128;
            func_001769B0(&D_009BA580[i]);
            func_001769B0(&a->tl.textures);
            D_003637F8++;
        }
        if (func_00178040(lim)) {
            return;
        }
        cur = D_003637E0;
    }
}

/* the next picture whose textures to load, or -1 */
short func_00177BA0(void)
{
    int n;
    int i;

    i = D_003637F8;
    if (i > D_009BA7D0) {
        return -1;
    }
    n = D_009BA7B0[i].w2;
    if (n == -1) {
        return -1;
    }
    if (D_009BAC60[n] & 32) {
        D_003637F8++;
        return -1;
    }
    if (!D_009BA580[n]) {
        if (D_009BABE0[n]) {
            D_003637F8++;
        }
        return -1;
    }
    if (D_009BACF0[n]) {
        return -1;
    }
    if (D_009BAF70[n].tl.textures) {
        D_003637F8++;
        return -1;
    }
    return n;
}

/* fills the texture list of picture a */
void func_00177CC0(DTEX *a)
{
    void *tex;
    int n;

    n = (a->l8 >> 12) - 1;
    tex = a->tl.textures;
    func_00177CF0(D_009BA580[n], tex);
}

/* one texture for each tile of pic.
 * SNK's mistake: the list keeps the address of info, which is gone when this returns, and the tiles
 * may be loaded in later frames, if this one has no time left. The board got away with it; on a PC
 * the stack below has been used by then. In the port, info stays. */
void func_00177CF0(DPIC *pic, NJS_TEXNAME *tex)
{
    unsigned short bpp = 2;
    int attr = 0x40800000;
    NJS_TEXINFO info[256];
    DPIC *p = 0;
    int type;
    unsigned int base;
    int off;
    int i;
    int n;
    int size;
    int w;
    int h;
    char *q = 0;

    p = pic;
    n = p->b20 * p->b21;
    w = p->w16;
    h = p->w18;
    size = w * h * bpp;
    base = p->l4;
    off = p->l12;
    type = p->b24 | 256;
    q = (char *)p + off;
    for (i = 0; i < n; i++) {
        njSetTextureInfo(&info[i], q, type, w, h);
        njSetTextureName(&tex[i], &info[i], base + i, attr);
        q += size;
    }
    p = 0;
}

/* starts the task that waits for the demo to be read */
void func_00177DE0(void)
{
    CLEARW *w;

    w = func_00155B50(func_00178170, "DMO_CLEAR_TASK", 250, 6, 0)->work;
    w->w2 = 0;
    w->b4 = 1;
    w->w0 = 0;
    D_009BACE8 = 1;
}

/* makes the texture list of picture i */
char func_00177E30(unsigned short i)
{
    DPIC *pic;
    DTEX *a;
    NJS_TEXLIST *q;
    void *p;
    int sz = 12;
    int n;

    if (D_009BACF0[i]) {
        return 0;
    }
    a = &D_009BAF70[i];
    q = &a->tl;
    if (!q->textures) {
        pic = D_009BA580[i];
        n = pic->b20 * pic->b21;
        sz *= n;
        p = syMallocMulti(D_009BAD78, (sz + 31) & ~31);
        if (p) {
            q->textures = p;
            q->nbTexture = n;
            a->l8 = pic->l4;
            return 1;
        } else {
            return 0;
        }
    } else {
        if (!a->l8) {
            return 0;
        } else {
            return 1;
        }
    }
}

void *func_00177F10(unsigned short i)
{
    return D_009BA580[i];
}

/* frees the demo's memory and clears the player */
void func_00177F30(void)
{
    func_0018F420(&D_009BA780);
    func_00198380();
    func_00176CB0();
    D_009BACE0 = 0;
    func_0017AF80();
}

void func_00177420(TASK *t);

/* the script is unpacked: starts the tasks that read the pictures and load their textures */
void func_00177F70(void)
{
    func_001769B0(&D_009BA7A8);
    func_00198380();
    func_00176AB0((char *)D_009BAF68);
    func_00163D40(D_009BAD78);
    D_009BA240[78] = func_00155B50(func_00177420, "DEMO_BEHIND_READ", 254, 0, 0);
    D_009BA240[79] = func_00155B50(func_001779C0, "DEMO_BEHIND_VTRANS", 253, 0, 0);
    if (D_003DD830[D_009BAD70]) {
        D_009BA790 = func_00177750(D_003637A0[D_009BAD70]);
    }
}

/* whether the frame has used up lim */
int func_00178040(int lim)
{
    unsigned int now;
    unsigned int d;
    unsigned int t0;

    t0 = D_009BDA28;
    now = syTmrGetCount();
    d = syTmrDiffCount(t0, now);
    if (d >= lim) {
        return -1;
    } else {
        return 0;
    }
}

/* frees all of picture i */
void func_00178090(unsigned short i)
{
    DTEX *a;
    NJS_TEXLIST *q;

    if (i >= 128) {
        return;
    }
    a = &D_009BAF70[i];
    q = &a->tl;
    if (q->textures) {
        njReleaseTexture(q);
        func_001769B0(&q->textures);
    }
    D_009BAC60[i] &= 223;
    if (a) {
        a->l8 = 0;
    }
    func_001769B0(&D_009BA580[i]);
    func_001769B0(&D_009BA380[i]);
    D_009BAD80[i] = 0;
    D_009BACF0[i] = 0;
    D_009BAC60[i] = 0;
}

/* "DMO_CLEAR_TASK": stops the reading and frees the demo, over as many frames as it takes */
void func_00178170(TASK *t)
{
    int i;
    int j;
    int n;
    int lim = D_009BA7D8;
    CLEARW *w = t->work;

    switch (w->b4) {
    case 1:
        func_001986B0();
        nuLoadTextureReqStop();
        if (D_009BA788) {
            func_00163D80(&D_009BACE0);
        }
        if (D_003DD830[D_009BAD70]) {
            func_00163D80(&D_009BA790);
        }
        w->b4 = 2;
        D_009BACE8 = 2;
        if (func_00178040(lim)) {
            return;
        }
    case 2:
        func_001769B0(&D_009BA7A8);
        if (D_009BAF68) {
            if (func_00163DF0() == D_009BAF68 && func_00163DE0() != 1) {
                func_00163E00();
                func_001769B0((void **)&D_009BAF68);
                break;
            }
            if (D_009BAF68->l20) {
                func_0019ACB0();
                D_009BD514 = 0;
            }
            w->w0 = D_009BAF68->w4;
            func_001769B0((void **)&D_009BA7B0);
            func_001769B0((void **)&D_009BAF68);
        } else {
            break;
        }
        w->b4 = 3;
        D_009BACE8 = 3;
        if (func_00178040(lim)) {
            return;
        }
    case 3:
        j = w->w2;
        n = w->w0;
        for (i = j; i < n; i++) {
            func_00178090(i);
            if (func_00178040(lim)) {
                w->w2 = i + 1;
                return;
            }
        }
        w->b4 = 4;
        D_009BACE8 = 4;
    default:
        break;
    }
    if (D_009BA780) {
        syMallocMultiDelete(D_009BAD78);
        syFree(D_009BA780);
        D_009BA780 = 0;
    }
    if (func_00176A80(D_009BAD70)) {
        D_009BD514 = 0;
        func_0019ACB0();
    }
    if (func_00176A20(D_009BAD70)) {
        func_0018F2B0(3);
    }
    D_003637D8 = -1;
    D_009BA788 = 0;
    D_003637E0 = -1;
    D_009BACE0 = 0;
    D_003637E8 = -1;
    w->b4 = 5;
    D_009BACE8 = 5;
    func_00155CA0(t);
    func_00163D70();
}

void func_00178450(void)
{
    D_009BACE8 = 0;
}

char func_00178460(void)
{
    return D_009BACE8;
}

/* the name of the demo's music */
char *func_00178470(char kind, char no)
{
    unsigned int i;

    if (func_00176A50(kind)) {
        for (i = 0; i < sizeof D_003DD770 / sizeof D_003DD770[0]; i++) {
            if (D_003DD770[i].b4 == kind && D_003DD770[i].b5 == no) {
                return D_003DD770[i].name;
            }
        }
    } else {
        for (i = 0; i < sizeof D_003DD770 / sizeof D_003DD770[0]; i++) {
            if (D_003DD770[i].b4 == kind) {
                return D_003DD770[i].name;
            }
        }
    }
    return 0;
}

/* where in the script loading stopped: for lack of room, or at the end */
char *func_00178560(void)
{
    if (D_009BA798) {
        return D_009BA7A0;
    }
    if (D_009BA7B0[D_003637F8].w2 == -1) {
        return D_009BA7A0;
    } else {
        return 0;
    }
}

void func_001785C0(short kind)
{
    D_009BAD70 = kind;
}
