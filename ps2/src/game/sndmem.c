/* sndmem.c - the sound memory blocks, the common sound banks and the ADX player sets.
 */
#include "game/kofxi.h"
#include "game/lib.h"

float njRandom(void);         /* 0 to 1 */

/* the Sega sound library (sg_sd.h), the ADX library and GD-ROM files, as this file calls them */
int sdLibInit(void *a, int b, int c);
int sdSysFinish(void);
int sdDrvInit(int blk);
int sdMemBlkCreate(int *blk);
int sdMemBlkDestroy(int blk);
int sdMemBlkSetPrm(int blk, void *src, int size, int func, void *arg);
int sdMemBlkSetTransferMode(int mode);
int sdMemBlkGetStat(int blk, int *stat);
int sdMltDownloadEx(int blk);
int sdBankDownloadEx(int blk, int kind, int num);
void ADXT_Init(void);
void ADXT_Finish(void);
void ADXT_EntryErrFunc(void (*func)(void *obj, char *msg), void *obj);
int gdFsOpen(char *name, void *dir);
void ADXF_Close(int fh);
int gdFsGetFileSize(int fh, int *size);
int gdFsRead(int fh, int nsct, void *buf);
void syFree(void *p);
void syMemSet(void *p, int c, int n);
void *f_8C0A9910(char *name, int a);      /* read a whole file */
void f_8C09FBB8(void *obj, char *msg);

/* sndmem.c: the sound memory, the common banks and the ADX players */
int f_8C09F448(char *name, int kind, int num);
void *syMalloc(unsigned int size);
void syMemCopy(void *d, void *s, unsigned int n);
int sdSndMemBlockFree(int kind, int n);
int sdSndMemBlockClear(int kind, int n);
int ADXF_Open(char *name, void *atr);
int ADXF_GetFsizeSct(int fh);
int ADXF_ReadNw32(int fh, int nsct, void *buf);
int ADXF_GetStat(int fh);
void ADXF_Close(int fh);
void ADXT_Destroy(int adxt);
void njWaitVBlank(void);
int sprintf(char *s, const char *fmt, ...);
#define SD_BDMS 0x42444D53
#define SD_BSMS 0x42534D53
#define SD_BPMS 0x42504D53
#define SD_BSOS 0x42534F53
#define SD_RSPS 0x52535053
#define SD_BOFS 0x424F4653
#define SD_BPFS 0x42504653
#define SD_WPFS 0x57504653

/* the sound driver's volumes */
typedef struct {
    char b0;
    char vol_a;                             /* 1 */
    char vol_b;                             /* 2 */
    char b3;
} SNDVOL;

/* the ADX library's work sizes (cri_adxt.h). Only the values are known: these arguments give them,
 * and SHC needs the macro's sizeof(short) to keep its registers where the ROM has them. */
#define ADXT_PLY_STM 1
#define ADXT_IBUF_XLEN (36)
#define ADXT_OBUF_DIST (0x2020)
#define ADXT_CALC_IBUFSIZE0(nch, sfreq) (25000*(nch)*((sfreq)/1000)/44)
#define ADXT_CALC_IBUFSIZE(nch, nstm, sfreq) \
    ((ADXT_CALC_IBUFSIZE0(nch, sfreq)*((nstm)+1)+2048)/2048*2048+ADXT_IBUF_XLEN)
#define ADXT_CALC_OBUFSIZE(nch) (ADXT_OBUF_DIST*(nch)*sizeof(short))
#define ADXT_CALC_WORK(nch, stmflg, nstm, sfreq) \
    (ADXT_CALC_IBUFSIZE(nch, nstm, sfreq)*(stmflg) + ADXT_CALC_OBUFSIZE(nch) + 32)
#define ADX_STEREO_WORK ADXT_CALC_WORK(2, ADXT_PLY_STM, 3, 42000)     /* 0x370C4 */
#define ADX_MONO_WORK   ADXT_CALC_WORK(1, ADXT_PLY_STM, 3, 42000)     /* 0x1B884 */

/* a sound's owner: the work area of the task that plays it */
typedef struct {
    unsigned char adx;          /* 0: on an ADX player, else a one-shot */
    unsigned char flags;        /* 1: 2 = starting */
    char x2[2];
    unsigned int flags2;       /* 4: 0x40000000 pan, 0x20000000 volume, 0xF0000 cut by state */
    unsigned char n;            /* 8: the player or one-shot */
    unsigned char stopped;      /* 9: set when its sound is cut */
    char x10[2];
    void *obj;                  /* 12: what it follows (a fighter) */
    char x16[4];
    short w20;                  /* 20: the action it belongs to */
    unsigned char region0;      /* 22: the stage region it started in */
    unsigned char region;       /* 23: the stage region, 255 none */
    unsigned char kind;         /* 24: 1 = a stage sound */
    char x25;
    short level;                /* 26 */
    int x28;                   /* 28: the stage sound it replaces */
    char cnt;                   /* 32 */
} SNDOWNER;

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    int unk[4];
    SNDOWNER *work;
} TASK;

/* an ADX player's or a one-shot's state */
typedef struct {
    TASK *task;                 /* who plays it, 0 when free */
    unsigned char prio;         /* 4 */
    unsigned char b5[3];
} ADXSTAT;

/* the four mono ADX players */
typedef struct {
    int adxt[4];
    ADXSTAT stat[4];
    char work[4 * ADX_MONO_WORK];
} ADXMONO;

/* all six players (the stereo ones first), then the two stereo players themselves */
typedef struct {
    int *adxt[6];
    ADXSTAT *stat[6];
    char *work[6];
    int st_adxt[2];
    ADXSTAT st_stat[2];
    char st_work[2 * ADX_STEREO_WORK];
} ADXALL;

/* the file's variables, in the order they have in RAM (8C27D3F0-8C3599C0) */
int D_0092EA30[32];                    /* the 32 one-shot handles */
ADXSTAT D_0092EAC0[32];
ADXALL g_8C27D580;
SNDVOL D_0092EC38;
int D_0092EA20;                        /* the last stage sound */

/* a streamed sound on the PS2 */
typedef struct {
    unsigned char stat;         /* 0: 0xAB playing */
    char unk1[3];
    int adxt;                   /* 4 */
    char work[0x4138];          /* 8 */
    void *obj;                  /* 0x4140: the fighter it follows */
    unsigned int id;            /* 0x4144 */
    short action;               /* 0x4148: the action it belongs to */
    unsigned char prio;         /* 0x414A */
    char unk414B;
    int vol;                    /* 0x414C */
    int pan;                    /* 0x4150 */
    unsigned char loop;         /* 0x4154 */
    unsigned char age;          /* 0x4155: grows while it plays */
    unsigned char stage;        /* 0x4156: 1 = a stage sound */
    char unk4157;
    unsigned int flags;         /* 0x4158 */
    void *owner;                /* 0x415C */
    char unk4160[0x20];
} PS2_VOICE;                    /* 0x4180 bytes */
extern PS2_VOICE D_00415DC0[];

int sdSndMemBlockClear(int kind, int n);

int ADXF_Open(char *name, void *atr);
int ADXF_GetFsizeSct(int fh);
int ADXF_ReadNw32(int fh, int nsct, void *buf);
int ADXF_GetStat(int fh);
void ADXF_Close(int fh);
void ADXT_Destroy(int adxt);
void njWaitVBlank(void);

/* an ADX player set: its two buffers and eight players */
typedef struct {
    void *work;
    void *buf;
    int adxt[8];
} ADXSET;

/* the sound banks always in memory */
typedef struct {
    void *common_v;             /* the common voices */
    void *common;               /* the common sounds */
    void *unk8;
    void *unk12;
    void *bgm;                  /* the music's banks and sequences */
    void *bgm2;
    void *bgm_osb;
    void *bgm_osb2;
} SNDMEM;
extern SNDMEM D_009BBC30;

int sdMltDownload(int blk);
int sdBankDownload(int blk, int kind, int num);

void *f_8C0A99B4(char *name, int *size);  /* read a whole file, giving its size */

float ceil(float x);
/* the game settings (only the two volume trims are used here) */
typedef struct {
    unsigned char b0[7];
    unsigned char trim_a;                   /* 7 */
    unsigned char trim_b;                   /* 8 */
    unsigned char flags;                    /* 9: 16 = stereo */
} GAMESET;
extern GAMESET D_0092F35B_2;

int sdSndSetFxPrg(int a, int b);
int sdSysHostCmdBufFlush(int a);
int sdSysSetSlotNum(int a, int b, int c);
int ADXT_Create(int maxch, void *work, int size);
void ADXT_SetAutoRcvr(int adxt, int on);
int sdShotOpen(int *shot);
extern unsigned char D_00415CD8;                     /* the cursor sound's turn (sndmem.c's data, below) */
extern unsigned char D_00415CE0;                     /* the confirmation's */
extern char g_8C12B326;                     /* the music is playing */

int sdSndClearFxPrg(void);
int sdShotClose(int shot);

/* a free ADX player among from..to-1, else the one of lowest priority below limit, else 255 */
unsigned char func_0014CE20(unsigned char from, unsigned char to, unsigned char limit)
{
    unsigned char i;
    unsigned short r[2] = {255, 0xFFFF};       /* the best one and its priority */

    if (from > to) {
        return 255;
    }
    for (i = from; i < to; i++) {
        if (D_00415DC0[i].stat == 0) {
            return i;
        } else if (D_00415DC0[i].prio < r[1]) {
            r[0] = i;
            r[1] = D_00415DC0[i].prio;
        }
    }
    if (limit <= r[1]) {
        return 255;
    }
    return r[0];
}

/* the same among the one-shot handles */
/* the same among the one-shot handles: the lowest priority, else the oldest */
unsigned char func_0014CF30(unsigned char from, unsigned char to, unsigned char limit)
{
    unsigned char i;
    unsigned short r[2] = {255, 0xFFFF};
    unsigned char c[2] = {0, 0};

    if (from > to) {
        return 255;
    }
    c[0] = from;
    c[1] = D_00415DC0[from].age;
    for (i = from; i < to; i++) {
        if (D_00415DC0[i].stat == 0) {
            return i;
        }
        if (D_00415DC0[i].prio < r[1]) {
            r[0] = i;
            r[1] = D_00415DC0[i].prio;
        }
        if (c[1] < D_00415DC0[i].age) {
            c[1] = D_00415DC0[i].age;
            c[0] = i;
        }
    }
    if (limit < r[1]) {
        return 255;
    }
    if (limit == r[1]) {
        return c[0];
    }
    return r[0];
}

int ADXT_GetErrCode(int adxt);
void ADXT_ClearErrCode(int adxt);
void ADXT_Stop(int adxt);

int sdShotStop(int shot);

#ifdef NON_MATCHING
/* 0x14D080, not matching yet */
/* cut an ADX player's (adx) or a one-shot's sound and tell its owner */
void func_0014D080(unsigned char adx, int n)
{
    SNDOWNER *o;

    if (adx) {
        f_8C0A0648(*g_8C27D580.adxt[n]);
        if (g_8C27D580.stat[n]->task != 0) {
            o = g_8C27D580.stat[n]->task->work;
            o->stopped = 1;
        }
        g_8C27D580.stat[n]->task = 0;
        g_8C27D580.stat[n]->prio = 0;
    } else {
        sdShotStop(D_0092EA30[n]);
        if (D_0092EAC0[n].task != 0) {
            o = D_0092EAC0[n].task->work;
            o->stopped = 1;
        }
        D_0092EAC0[n].task = 0;
        D_0092EAC0[n].prio = 0;
    }
}
#endif

#ifdef NON_MATCHING
/* 0x14D1F0, not matching yet */
/* cut every sound */
void func_0014D1F0(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        if (g_8C27D580.stat[i]->task != 0) {
            g_8C27D580.stat[i]->task = 0;
            func_0014D080(1, i);
            g_8C27D580.stat[i]->prio = 0;
        }
    }
    for (i = 0; i < 32; i++) {
        if (D_0092EAC0[i].task != 0) {
            D_0092EAC0[i].task = 0;
            D_0092EAC0[i].prio = 0;
        }
    }
}
#endif

void func_00155CA0(TASK *t);                  /* end a task */

extern unsigned short scene;           /* the game's mode */

/* a fighter (or another object a sound follows), as far as the sound needs it */
typedef struct {
    short x;                    /* 0: the position */
    char x2[132];
    short w134;
    char x136[84];
    unsigned int l220;         /* 220: the owner's id */
    char x224[10];
    unsigned short w234;        /* the current action */
    unsigned short w236;
    char x238[71];
    unsigned char b309;
    char x310[318];
    unsigned short w628;        /* its motion's number */
    char x630[5];
    unsigned char b635;
    char x636[10];
    unsigned char b646;
    char x647[517];
    int l1164;                 /* 1164: the state flags */
    int l1168;
    int l1172;
    char x1176[260];
    unsigned char b1436;
    char x1437[7];
    int l1444;
    char x1448[52];
    int l1500;
} SNDFTR;

/* is the fighter in one of the actions that keep their voice */
unsigned char func_0014D2A0(SNDFTR *p)
{
    switch (p->w234) {
    case 14:
    case 29:
    case 36:
    case 37:
        return 1;
    default:
        return 0;
    }
    return 0;
}

/* the stage now (stage.c): only its number is used here */
typedef struct {
    char no;
    char b1;
    unsigned short w;           /* 2: width */
} SNDSTAGE;
extern SNDSTAGE D_0092F0FE;

extern SNDSTAGE D_0092F340;

/* does the stage's sound n play from the stage's own bank */
unsigned char func_0014D2F0(unsigned short n)
{
    char t0[9] = {0, 0, 0, 0, 0, 1, 1, 1, 1};
    char t1[13] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1};
    char t2[7] = {0, 0, 0, 0, 0, 1, 1};
    char t3[6] = {0, 0, 0, 0, 0, 1};
    char t4[19] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 1};
    char t5[9] = {0, 0, 0, 0, 0, 1, 1, 1, 1};
    char t6[7] = {0, 0, 0, 0, 0, 1, 1};
    char t7[10] = {0, 0, 0, 0, 0, 1, 1, 1, 1, 1};
    char t8[6] = {0, 0, 0, 0, 0, 1};
    unsigned char r = 0;

#ifdef KOFXI_PORT
    /* 0xFFFF is no sound: the console read 64 KB further on, and on a PC the stack ends before that */
    static const unsigned char most[] = {9, 13, 7, 6, 19, 9, 7, 10, 6, 19, 19};
    if (n >= (D_0092F340.no < sizeof most ? most[(int)D_0092F340.no] : most[0])) {
        return 0;
    }
#endif
    switch (D_0092F340.no) {
    case 0:
        r = t0[n];
        break;
    case 1:
        r = t1[n];
        break;
    case 2:
        r = t2[n];
        break;
    case 3:
        r = t3[n];
        break;
    case 4:
        r = t4[n];
        break;
    case 5:
        r = t5[n];
        break;
    case 6:
        r = t6[n];
        break;
    case 7:
        r = t7[n];
        break;
    case 8:
        r = t8[n];
        break;
    case 9:
    case 10:
        r = t4[n];
        break;
    default:
        r = t0[n];
        break;
    }
    return r & 1;
}

/* which part of the stage a position is in, for the stage's sounds */
int func_0014D580(SNDFTR *p)
{
    switch (D_0092F340.no) {
    case 0:
        return 0;
    case 1:
        if (p->x >= 0 && p->x <= 1057) {
            return 1;
        } else {
            return 2;
        }
    case 2:
        return 0;
    case 3:
        return 1;
    case 4:
        if (p->x <= 392) {
            return 3;
        } else if (p->x <= 1285) {
            return 2;
        } else {
            return 1;
        }
    case 5:
        return 0;
    case 6:
        return 1;
    case 7:
        return 0;
    case 8:
        return 0;
    case 9:
    case 10:
        return 2;
    }
    return 0;
}

/* the camera (camera.c): only its position is used here */
typedef struct {
    short x;
} SNDCAMERA;
extern SNDCAMERA camera_ptr;

/* a position's pan from the camera, -1 to 1 */
float func_0014D660(SNDFTR *p)
{
    float pan;

    pan = (float)(320 + camera_ptr.x - p->x) / (float)D_0092F0FE.w;
    if (pan > 1.0f) {
        pan = 1.0f;
    }
    if (pan < -1.0f) {
        pan = -1.0f;
    }
    return pan;
}

int sdShotSetPan(int shot, int pan, int speed);

/* the volume for a pan: 1 in the middle, 0 at the sides */
float func_0014D7D0(float pan)
{
    float v;

    v = 1.0f - game_fabsf(pan);
    if (v < 0.0f) {
        v = 0.0f;
    }
    if (v > 1.0f) {
        v = 1.0f;
    }
    return v;
}

/* a one-shot's state (sg_sd.h) */
typedef struct {
    int x0[3];
    int x12;
    int x16[2];
    int x24;
} SDSHOT_STAT;

int ADXT_GetStat(int adxt);
int sdShotGetStat(int shot, SDSHOT_STAT *st);
int sdShotSetVol(int shot, int vol, int speed);
char func_0014E3F0(unsigned int id, SNDFTR *p);

int rand(void);

float func_0019F230(void);

/* a sound's variant: one of three at random */
int func_0014D830(int id, SNDFTR **p)
{
    unsigned char r;

    r = func_0019F230() * 5.0f;
    if (r >= 5) {
        r = 0;
    }
    switch (r) {
    case 0:
    case 1:
    case 2:
        id &= -4096;
        id |= r | 0x200;
        break;
    default:
        id = -1;
        break;
    }
    return id;
}

/* the same, from the next three */
int func_0014D900(int id, SNDFTR **p)
{
    unsigned char r;

    r = func_0019F230() * 5.0f;
    if (r >= 5) {
        r = 0;
    }
    switch (r) {
    case 0:
    case 1:
    case 2:
        r += 3;
        id &= -4096;
        id |= r | 0x200;
        break;
    default:
        id = -1;
        break;
    }
    return id;
}

/* a sound's variant by the sound itself */
int func_0014D9E0(int id, SNDFTR **p)
{
    unsigned char r = 0;
    unsigned char c = id;

    r = 42;
    switch (c) {
    case 2:
        break;
    case 3:
        r += 1;
        break;
    case 4:
        r += 2;
        break;
    default:
        break;
    }
    id &= -4096;
    id |= r | 0x200;
    return id;
}

/* a sound's variant by the fighter's state */
int func_0014DA40(int id, SNDFTR **p)
{
    unsigned char r = 33;

    if ((*p)->l1164 & 0x80) {
        r = 33;
    } else if ((*p)->l1164 & 0x100) {
        r = 32;
    } else if ((*p)->l1164 & 0x200) {
        r = 33;
    } else if ((*p)->l1164 & 0x400) {
        r = 34;
    } else if ((*p)->l1164 & 0x800) {
        r = 33;
    }
    id &= -4096;
    id |= r | 0x100;
    return id;
}

/* a stage sound's variant by the region the fighter is in */
int func_0014DAB0(int id, SNDFTR **p)
{
    unsigned char r = 0;
    unsigned char c;
    unsigned char reg;

    reg = func_0014D580(*p);
    c = id;
    r = 2;
    switch (c) {
    case 6:
        break;
    case 7:
        r += 1;
        break;
    default:
        break;
    }
    if (reg) {
        reg--;
    }
    switch (reg) {
    case 2:
        r += reg * 5 + 3;
        break;
    case 1:
        r += reg * 5;
        break;
    case 0:
    default:
        break;
    }
    id &= -4096;
    id |= r | 0x600;
    return id;
}

/* the same, for a fighter's voice */
int func_0014DB80(int id, SNDFTR **p)
{
    unsigned char r = 0;
    unsigned char c;
    unsigned char reg;

    reg = func_0014D580(*p);
    c = id;
    r = 0;
    r += func_0014D2A0(*p);
    if (reg) {
        reg--;
    }
    switch (reg) {
    case 2:
        r += reg * 5 + 3;
        break;
    case 1:
        r += reg * 5;
        break;
    case 0:
    default:
        break;
    }
    id &= -4096;
    id |= r | 0x600;
    return id;
}

extern unsigned char D_0035E060;                    /* the region of the last stage sound */

/* the same, for the stage's own sounds, and the fighter's actions that replace them */
int func_0014DC50(int id, SNDFTR **p)
{
    unsigned char r = 0;
    unsigned char reg;

    reg = func_0014D580(*p);
    D_0035E060 = reg;
    D_0092EA20 = id & 0xEFFFFFFF;
    r = 4;
    if (reg) {
        reg--;
    }
    switch (reg) {
    case 2:
        r += reg * 5 + 3;
        break;
    case 1:
        r += reg * 5;
        break;
    case 0:
    default:
        break;
    }
    switch ((*p)->w234) {
    case 1:
        id &= -4096;
        id |= 0x302;
        D_0035E060 = 255;
        break;
    case 20:
        id &= -4096;
        id |= 0x300;
        D_0035E060 = 255;
        break;
    case 28:
        id &= -4096;
        id |= 0x300;
        D_0035E060 = 255;
        break;
    default:
        id &= -4096;
        id |= r | 0x600;
        break;
    }
    return id;
}

/* a voice's variant: the hit voices */
int func_0014DDA0(int id, SNDFTR **p)
{
    unsigned char r = 0;

    r = 48;
    r += func_0014D2A0(*p);
    id &= -4096;
    id |= r | 0x100;
    return id;
}

/* a voice's variant: one of four at random, in twos */
int func_0014DDF0(int id, SNDFTR **p)
{
    unsigned char r = 0;
    unsigned char v;

    v = func_0019F230() * 4.0f;
    if (v >= 4) {
        v = 0;
    }
    r = 1;
    r += v * 2;
    id &= -4096;
    id |= r | 0x100;
    return id;
}

/* a voice's variant: one of two at random */
int func_0014DEA0(int id, SNDFTR **p)
{
    unsigned char r = 0;
    unsigned char v;

    v = func_0019F230() * 2.0f;
    if (v >= 2) {
        v = 0;
    }
    r = 10;
    r += v;
    id &= -4096;
    id |= r | 0x100;
    return id;
}

/* a voice's first variant */
int func_0014DF50(int id, SNDFTR **p)
{
    unsigned char r = 0;

    id &= -4096;
    id |= r | 0x100;
    return id;
}

SNDFTR *func_0018A010(int id);               /* a fighter by its id */

/* a sound of the fighter's owner */
int func_0014DF60(int id, SNDFTR **p)
{
    unsigned char r = 2;

    id &= -4096;
    id |= r | 0x300;
    *p = func_0018A010((*p)->l220);
    return id;
}

unsigned char *func_0018D710(void);           /* the sound tables of the system, */
unsigned char *func_0018D720(void);           /* the voices */
unsigned char *func_0018D730(void);           /* and the stage */
int sdShotPlay(int shot, char bank, unsigned short no, char vel);
int sdShotSetDrctLev(int shot, int lev);

/* play a sound of a table (6 bytes each: its number, then its level at 4) on a one-shot,
 * at full volume or at the effects' volume */
void func_0014DFB0(unsigned int id, unsigned char n, unsigned char full)
{
    int unused;
    unsigned char *p;
    unsigned short no;
    char name[66];
    int req;
    int vol;
    int fh;

    switch ((id >> 8) & 15) {
    case 0:
        p = func_0018D710();
        break;
    case 1:
        p = func_0018D720();
        break;
    case 4:
        p = func_0018D730();
        break;
    default:
        return;
    }
    if (p == 0) {
        return;
    }
    p += (unsigned char)id * 8;
    req = id;
    no = (p[1] << 8) + p[0];
    sdShotPlay(D_0092EA30[n], 0, no, 0);
    sdShotSetDrctLev(D_0092EA30[n], p[4] / 2 - 127);
    if (full) {
        sdShotSetVol(D_0092EA30[n], 127, 0);
    } else {
        sdShotSetVol(D_0092EA30[n], D_0092EC38.vol_b, 0);
    }
}

/* the system's two alternating sounds: the cursor */
void func_0014E0E0(void)
{
    D_00415CD8 &= 1;
    func_0014DFB0(319, D_00415CD8 + 22, 0);
    D_00415CD8++;
}

/* and the confirmation, at full volume */
void func_0014E130(void)
{
    D_00415CE0 &= 1;
    func_0014DFB0(318, D_00415CE0 + 24, 1);
    D_00415CE0++;
}

int ADXT_GetOutVol(int adxt);
void ADXT_SetOutVol(int adxt, int vol);
extern int D_008FE4C0;
extern unsigned char D_00415CE8;
extern unsigned char D_009CB269;
extern unsigned short D_0035E230[];
extern unsigned short D_0035E232[];
extern unsigned short D_0035E234[];
int func_001BA138(int adxt);
void func_001BA088(int adxt, int vol);
void func_001BB010(int adxt, int on);
void func_001B4A30(int adxt, int n);
void func_001BBE20(int adxt, int afs, int n);
int func_0014C0C0(unsigned int id);
void func_00155CA0_2(TASK *t);

void func_0014E180(TASK *t)
{
    long vol;
    SNDOWNER *o;

    o = t->work;
    if (ADXT_GetStat(D_008FE4C0) == 3) {
        vol = func_001BA138(D_008FE4C0);
        func_001BA088(D_008FE4C0, vol - 5);
        if (vol < -800) {
            func_001BB010(D_008FE4C0, 1);
            func_00155CA0_2(t);
        }
    } else {
        o->cnt++;
        if (o->cnt > 60) {
            func_001BB010(D_008FE4C0, 1);
            func_00155CA0_2(t);
        }
    }
}

TASK *func_00155B50(void (*func)(TASK *t), const char *name, int a, int b, int c);

/* fade a sound out: a one-shot at once, an ADX player through its own task */
void func_0014E250(unsigned char adx, unsigned char n)
{
    TASK *t;
    SNDOWNER *o;

    switch (adx) {
    case 0:
        if (n < 32) {
            sdShotSetVol(D_0092EA30[n], 0, 500);
            if (D_0092EAC0[n].task != 0) {
                func_00155CA0(D_0092EAC0[n].task);
                D_0092EAC0[n].task = 0;
                D_0092EAC0[n].prio = 0;
            }
        }
        break;
    case 1:
        if (n < 6) {
            t = func_00155B50(func_0014E180, "SOUND_FADE", 57, 36, 0);
            o = t->work;
            o->cnt = 0;
            o->n = n;
        }
        break;
    }
}

/* fade the music out */
void func_0014E340(void)
{
    func_0014E250(1, 0);
}

int func_0014E350(void)
{
    long vol;

    if (ADXT_GetStat(D_008FE4C0) == 3) {
        vol = func_001BA138(D_008FE4C0);
        func_001BA088(D_008FE4C0, vol - 5);
        if (vol < -800) {
            func_001BB010(D_008FE4C0, 1);
            return 1;
        }
    } else {
        func_001BB010(D_008FE4C0, 1);
        return 1;
    }
    return 0;
}

int gdFsOpen(char *name, void *dir);
void ADXF_Close(int fh);
void ADXT_StartFname(int adxt, char *name);
float log10f(float x);

void func_0014CB80(unsigned int id)
{
    unsigned short no;
    unsigned short i;

    if (D_00415CE8) {
        return;
    }
    i = (unsigned char)id * 3;
    D_00415CE8 = D_0035E234[i];
    if (D_009CB269) {
        no = D_0035E230[i];
    } else {
        no = D_0035E232[i];
    }
    func_0014C0C0(id);
    func_001BB010(D_008FE4C0, 1);
    func_001B4A30(D_008FE4C0, 0);
    func_001BBE20(D_008FE4C0, 0, no);
    func_001BB010(D_008FE4C0, 0);
}

#ifdef NON_MATCHING
/* 0x14CC60, not matching yet */
/* stop the music */
void func_0014CC60(void)
{
    f_8C0A0648(*g_8C27D580.adxt[0]);
    g_8C12B326 = 0;
}
#endif

/* the sounds' variant pickers, by the sound's number (type 5) */
extern int (*g_8C12B328[])(int id, SNDFTR **p);

SNDFTR *func_00189FE0(int id);               /* the fighter behind an id */
short func_0018A210(int id);
int func_00189F20(int id);
void func_0015C870(int code, int a, ...);           /* send a message to the game */
unsigned char *f_8C0BCA98(int act);  /* the sound tables of a fighter's voices, */
unsigned char *f_8C0BCAD0(int act);  /* of its effects, */
unsigned char *f_8C0BC714(void);           /* and of the demos */
char *f_8C0BCB58(int act);       /* the sound banks of a fighter's voices, */
char *f_8C0BCB90(int act);       /* of its effects, */
char *f_8C0BC734(void);                    /* and of the demos */
int f_8C09F0AC(char *p, unsigned char a, unsigned char b);
int sdShotResetPrm(int shot);

/* play a sound: id is its table (bits 8-11), its number in the table (bits 0-7) and how it
 * behaves (the high bits); p is the fighter it belongs to. The slot it plays in, or -1 */
/* a character's two tables of sounds */
typedef struct {
    unsigned char *a;
    unsigned char *b;
} CHRSND;
typedef struct {
    void *buf;
    int l4;
} SNDBUF;
extern unsigned short D_003997E0[];
extern unsigned short D_003997D0[];
extern unsigned int (*D_0035E440[])(unsigned int id, SNDFTR **p);
extern unsigned char D_00398F00[];
extern CHRSND D_00392240[];
extern unsigned char *D_003921A0[];
extern unsigned char *D_00415D38;
extern unsigned char D_009E9780;
extern long D_00415D30;
extern unsigned char D_00415D18;
extern unsigned char D_00415D10;
extern unsigned char D_00415D80[6];
extern unsigned char D_00415D40[2];
extern SNDBUF D_00415D50[6];
extern int D_0087EAD0;
extern int D_0087EAC8;
extern unsigned char D_0087EAC0;
extern int D_0087EAE0;
extern unsigned char D_0087EAD8;
extern char D_00886CC0[];
extern char D_0044F2C0[];
extern char D_0081C2C0[];
extern char D_0047B2C0[2][0x46000];
void func_0014CB20(unsigned int id);
void func_0014CB80(unsigned int id);
void func_0014CA70(unsigned char n);
void func_001B9280(int adxt);
void func_001B9D68(int adxt, int ch, int pan);
void func_001BC260(int adxt, void *buf, int no);
int func_001284A8(const char *fmt, ...);
unsigned char *func_0018D710(void);
unsigned char *func_0018D730(void);
int func_0014AA00(unsigned int id, unsigned char vol);
int func_0014AAF0(unsigned char vol);
int func_0014AB80(unsigned char vol);
unsigned char func_0014CE20(unsigned char lo, unsigned char hi, unsigned char prio);
unsigned char func_0014CEF0(unsigned char lo, unsigned char hi, unsigned char prio);
unsigned char func_0014CF30(unsigned char lo, unsigned char hi, unsigned char prio);
float func_0019F230(void);
/* play a sound: id is its table (bits 8-11), its number in the table (bits 0-7) and how it
 * behaves (the high bits); p is the fighter it belongs to. The voice it plays in, or -1 */
char func_0014E3F0(unsigned int id, SNDFTR *p)
{
    unsigned char lo;
    unsigned char act;
    SNDFTR *p2;
    unsigned short k;
    unsigned int mask;
    SNDFTR *owner = 0;
    unsigned char *tbl;
    float r;
    unsigned char hi;
    unsigned short no;
    unsigned char slot;
    unsigned char ch;
    unsigned int n;
    int i;
    unsigned char stage = 0;
    int n2;
    int j;

    if (((id >> 8) & 15) != 4 && ((id >> 8) & 15) != 1 && ((id >> 8) & 15) != 2 && ((id >> 8) & 15) != 3 &&
        ((id >> 8) & 15) != 5 && ((id >> 8) & 15) != 6 && ((id >> 8) & 15) != 7) {
        return -1;
    }
    D_0092EA20 = 0;
    p2 = p;
    D_0035E060 = 255;
    if (id == 0x412) {
        func_0014CB20(id);
        return -1;
    }
    if (p) {
        if (p->w628 > 0x180 && (unsigned short)id == 0x208) {
            return -1;
        }
        if (p->w234 == 0x2E && id == 0x08000126 && (p->w628 == 0x86 || p->w628 == 0x89)) {
            id = 0x08000303;
        } else if (p->w234 > 0x28 && p->w234 <= 0x2F) {
            if (((id >> 8) & 15) == 1) {
                if (p->w628 >= 0x180 || p->w628 == 0x38) {
                    if (p->w628 == 0x38) {
                        id = (id & 0xFF) | 0x30000100;
                    }
                } else {
                    k = 0;
                    while (1) {
                        j = k;
                        if (D_003997E0[j] == 0xFFFF) {
                            break;
                        }
                        if ((id & 0xFF) == D_003997E0[j]) {
                            if (D_003997E0[j + 1] == 0x509) {
                                id = (id & 0xFFFF0000) | (D_003997E0[j + 1] | 0x100) | 0x70000000;
                            } else {
                                id = (id & 0xFFFF0000) | (D_003997E0[j + 1] | 0x100);
                            }
                            break;
                        }
                        k = j + 2;
                    }
                    if (p->w234 == 0x2F) {
                        k = 0;
                        while (1) {
                            j = k;
                            if (D_003997D0[j] == 0xFFFF) {
                                break;
                            }
                            if ((id & 0xFF) == D_003997D0[j]) {
                                id = (id & 0xFFFF0000) | (D_003997D0[j + 1] | 0x100);
                                break;
                            }
                            k = j + 2;
                        }
                    }
                }
            }
        }
    }
    if (((id >> 8) & 15) == 5) {
        id = D_0035E440[(unsigned char)id](id, &p2);
        if (id == -1) {
            return -1;
        }
    }
    switch ((id >> 8) & 15) {
    case 0:
        tbl = func_0018D710();
        break;
    case 1:
        tbl = D_00398F00;
        break;
    case 2:
        if (p2->l220 & 0x01E08000) {
            act = func_00189FE0(p2->l220)->w234;
        } else {
            act = p2->w234;
        }
        tbl = D_00392240[act].a;
        if ((id & 0xFF) == 255) {
            id &= 0xFF0FFF00;
            id |= 0x2F;
            n2 = 0;
            for (i = 0; i < 13; i++) {
                if (D_00415DC0[i].stat == 0xAB) {
                    n2++;
                }
            }
            func_001284A8("SOUND : FINAL VOICE Now ADX Handle = %d\n", n2);
            if (n2 > 6) {
                D_00415D18 = 0xCD;
                for (n2 = 8; n2 < 13; n2++) {
                    if (n2 != 0 && n2 != 4) {
                        func_001B9280(D_00415DC0[n2].adxt);
                        func_0014CA70(n2);
                    }
                }
            }
        } else if (func_0018A210(p2->l220) < 0 && (p2->l1172 & 1)) {
            return -1;
        }
        break;
    case 3:
        if (p2->l220 & 0x01E08000) {
            act = func_00189FE0(p2->l220)->w234;
        } else {
            act = p2->w234;
        }
        tbl = D_00392240[act].b;
        break;
    case 4:
        func_0018D730();
        func_0014CB80(id);
        return -1;
    case 6:
        tbl = D_003921A0[D_0092F340.no];
        break;
    case 7:
        tbl = D_00415D38;
        break;
    default:
        return -1;
    }
    if (tbl == 0) {
        return -1;
    }
    n = id & 0xFF;
    tbl += n * 8;
    no = (tbl[1] << 8) + tbl[0];
    if (((id >> 8) & 15) == 6) {
        stage = func_0014D2F0(no);
        if (stage != 0) {
            owner = p;
        }
    }
    if (owner != 0) {
        if ((id & 0x10000000) && owner->b309) {
            return -1;
        }
    } else if (p2 != 0) {
        if (id & 0x08000000) {
            p2->b1436 |= 2;
            p2->l1444 = id & 0xF7FFFFFF;
            if (p2->l1500) {
                func_0015C870(0x1104, p2->l1500, 0, (unsigned short)id);
            } else {
                func_0015C870(0x1104, func_00189F20(p2->l220), 0, (unsigned short)id);
            }
            return -1;
        }
        if ((id & 0x01000000) && !(p2->b1436 & 8)) {
            return -1;
        }
        if (id & 0x02000000) {
            if (p2->l1500) {
                func_0015C870(0x1107, p2->l1500, 0, (unsigned short)id);
            } else {
                func_0015C870(0x1107, func_00189F20(p2->l220), 0, (unsigned short)id);
            }
            return -1;
        }
        if ((id & 0x10000000) && p2->b635) {
            return -1;
        }
    }
    mask = (id & 0xF00000) >> 20;
    if (mask) {
        r = 0.0f;
        for (i = 0; i < 4; i++) {
            if (!(mask & (1 << i))) {
                continue;
            }
            switch (i) {
            case 0:
                r += 2.0f * func_0019F230();
                break;
            case 1:
                r += 4.0f * func_0019F230();
                break;
            case 2:
                r += 8.0f * func_0019F230();
                break;
            case 3:
                r += 16.0f * func_0019F230();
                break;
            }
            break;
        }
        if ((short)r) {
            return -1;
        }
    }
    switch (tbl[2]) {
    case 0:
        if (D_009E9780 == 8 && (n == 0x6E || n == 0x6F)) {
            return -1;
        }
        if (n == 0x68) {
            func_001284A8("\nGAME : BATTLE START %d\n", D_00415D30++);
        }
        D_0087EAD0 = func_0014AAF0(tbl[4]);
        D_0087EAC8 = (char)tbl[7];
        D_0087EAC0 = tbl[6] & 1;
        func_001B9280(D_0087EAE0);
        func_001BA088(D_0087EAE0, D_0087EAD0);
        func_001B4A30(D_0087EAE0, D_0087EAC0);
        func_001BC260(D_0087EAE0, D_00886CC0, no);
        D_0087EAD8 = 0xAB;
        return -1;
    case 1:
    case 7:
        act = 8;
        hi = 8;
        ch = tbl[5] & 31;
        switch ((tbl[5] >> 5) & 7) {
        case 0:
            hi += 4;
            break;
        case 1:
            act += 5;
            hi = act;
            break;
        case 2:
            hi += 4;
            break;
        default:
            hi += 4;
            break;
        }
        if (ch != 31) {
            if (ch > hi - act) {
                ch = hi - act;
            }
            act += ch;
            hi = act;
        }
        if (((tbl[5] >> 5) & 7) == 1) {
            slot = func_0014CEF0(act, hi + 1, tbl[3]);
        } else {
            slot = func_0014CF30(act, hi + 1, tbl[3]);
        }
        if (slot == 255) {
            return -1;
        }
        if (D_0092F340.no == 7 && n >= 5) {
            for (k = act; k < hi + 1; k++) {
                if ((D_00415DC0[k].id & 0xFFFF) >= 0x605) {
                    return -1;
                }
            }
        }
        if (D_0092F340.no == 4 && n == 12) {
            for (k = act; k < hi + 1; k++) {
                if ((unsigned char)D_00415DC0[k].id == 12) {
                    return -1;
                }
            }
        }
        D_00415DC0[slot].vol = func_0014AA00(id, tbl[4]);
        D_00415DC0[slot].pan = (char)tbl[7];
        D_00415DC0[slot].loop = tbl[6] & 1;
        func_001B9280(D_00415DC0[slot].adxt);
        func_001B4A30(D_00415DC0[slot].adxt, D_00415DC0[slot].loop);
        func_001BA088(D_00415DC0[slot].adxt, D_00415DC0[slot].vol);
        func_001B4A30(D_00415DC0[slot].adxt, D_00415DC0[slot].loop);
        func_001B9D68(D_00415DC0[slot].adxt, 0, D_00415DC0[slot].pan);
        func_001B4A30(D_00415DC0[slot].adxt, D_00415DC0[slot].loop);
        func_001BC260(D_00415DC0[slot].adxt, D_0044F2C0, no);
        D_00415DC0[slot].obj = p2;
        if (p2) {
            switch (stage) {
            case 1:
                if (id & 0x20000000) {
                    D_00415DC0[slot].owner = p;
                }
                if (id & 0x40000000) {
                    D_00415DC0[slot].owner = p;
                }
                break;
            default:
                if (id & 0x20000000) {
                    D_00415DC0[slot].action = p2->w236;
                }
                if (id & 0x40000000) {
                    D_00415DC0[slot].action = p2->w236;
                }
                break;
            }
        }
        D_00415DC0[slot].stat = 0xAB;
        D_00415DC0[slot].id = id;
        D_00415DC0[slot].prio = tbl[3];
        D_00415DC0[slot].stage = stage;
        D_00415DC0[slot].flags = id;
        D_00415DC0[slot].age = 0;
        return slot;
    case 11:
        lo = (p2->l220 & 12) + 1;
        hi = lo + 2;
        for (k = lo; k < hi + 1; k++) {
            if ((unsigned char)D_00415DC0[k].id == n) {
                return -1;
            }
        }
        slot = func_0014CE20(lo, hi + 1, tbl[3]);
        if (slot != 255) {
            goto play;
        }
        goto again;
    case 2:
        if (n != 0x25 && n != 0x26 && n != 0x38 && n != 0x3E) {
            if (D_00415D18) {
                func_001284A8("SOUND : Skip = %X\n", id);
                return -1;
            }
        }
    again:
        lo = 8;
        hi = 8;
        ch = tbl[5] & 31;
        switch ((tbl[5] >> 5) & 7) {
        case 0:
            hi += 4;
            break;
        case 1:
            hi += 4;
            break;
        case 2:
            hi += 4;
            break;
        default:
            hi += 4;
            break;
        }
        if (ch != 31) {
            if (ch > hi - lo) {
                ch = hi - lo;
            }
            lo += ch;
            hi = lo;
        }
        if (n == 0x25 || n == 0x26 || n == 0x38 || n == 0x3E) {
            lo = 0;
            hi = 12;
        }
        if (n == 0x25) {
            if (D_00415D10) {
                return -1;
            }
            D_00415D10 = 1;
        }
        slot = func_0014CF30(lo, hi + 1, tbl[3]);
        if (slot == 255) {
            if (id == 0x10F || id == 0x110 || id == 0x112 || id == 0x113) {
                func_001284A8("SOUND : Final Sound Err\n");
            }
            return -1;
        }
        if (D_00415DC0[slot].id == 0x10F || D_00415DC0[slot].id == 0x110 || D_00415DC0[slot].id == 0x112 ||
            D_00415DC0[slot].id == 0x113) {
            return -1;
        }
    play:
        D_00415DC0[slot].vol = func_0014AA00(id, tbl[4]);
        D_00415DC0[slot].pan = (char)tbl[7];
        D_00415DC0[slot].loop = tbl[6] & 1;
        func_001B9280(D_00415DC0[slot].adxt);
        func_001B4A30(D_00415DC0[slot].adxt, D_00415DC0[slot].loop);
        func_001BA088(D_00415DC0[slot].adxt, D_00415DC0[slot].vol);
        func_001B4A30(D_00415DC0[slot].adxt, D_00415DC0[slot].loop);
        func_001B9D68(D_00415DC0[slot].adxt, 0, D_00415DC0[slot].pan);
        func_001B4A30(D_00415DC0[slot].adxt, D_00415DC0[slot].loop);
        func_001BC260(D_00415DC0[slot].adxt, D_0081C2C0, no);
        D_00415DC0[slot].obj = p2;
        if (p2) {
            if (id & 0x20000000) {
                D_00415DC0[slot].action = p2->w236;
            }
            if (id & 0x40000000) {
                D_00415DC0[slot].action = p2->w236;
            }
        }
        D_00415DC0[slot].stat = 0xAB;
        D_00415DC0[slot].id = id;
        D_00415DC0[slot].prio = tbl[3];
        D_00415DC0[slot].stage = stage;
        D_00415DC0[slot].flags = id;
        D_00415DC0[slot].age = 0;
        return slot;
    case 9:
        lo = (p2->l220 & 12) + 1;
        hi = lo;
        ch = tbl[5] & 31;
        switch ((tbl[5] >> 5) & 7) {
        case 0:
            hi += 2;
            break;
        case 1:
            hi += 2;
            break;
        case 2:
            hi += 2;
            break;
        default:
            hi += 2;
            break;
        }
        if (ch != 31) {
            if (ch > hi - lo) {
                ch = hi - lo;
            }
            lo += ch;
            hi = lo;
        }
        slot = func_0014CF30(lo, hi + 1, tbl[3]);
        if (slot == 255) {
            return -1;
        }
        for (i = 0; i < 6; i++) {
            if (D_00415D80[i] == act) {
                goto play2;
            }
        }
        return -1;
    case 3:
        slot = p2->l220 & 12;
        for (i = 0; i < 6; i++) {
            if (D_00415D80[i] == act) {
                goto play2;
            }
        }
        return -1;
    play2:
        D_00415DC0[slot].vol = func_0014AAF0(tbl[4]);
        D_00415DC0[slot].pan = (char)tbl[7];
        D_00415DC0[slot].loop = tbl[6] & 1;
        func_001B9280(D_00415DC0[slot].adxt);
        func_001B4A30(D_00415DC0[slot].adxt, D_00415DC0[slot].loop);
        func_001BA088(D_00415DC0[slot].adxt, D_00415DC0[slot].vol);
        func_001B4A30(D_00415DC0[slot].adxt, D_00415DC0[slot].loop);
        func_001B9D68(D_00415DC0[slot].adxt, 0, D_00415DC0[slot].pan);
        func_001B4A30(D_00415DC0[slot].adxt, D_00415DC0[slot].loop);
        func_001BC260(D_00415DC0[slot].adxt, D_00415D50[i].buf, no);
        D_00415DC0[slot].obj = p2;
        if (p2) {
            if (id & 0x20000000) {
                D_00415DC0[slot].action = p2->w236;
            }
            if (id & 0x40000000) {
                D_00415DC0[slot].action = p2->w236;
            }
        }
        D_00415DC0[slot].stat = 0xAB;
        D_00415DC0[slot].id = id;
        D_00415DC0[slot].prio = tbl[3];
        D_00415DC0[slot].stage = stage;
        D_00415DC0[slot].flags = id;
        D_00415DC0[slot].age = 0;
        return slot;
    case 10:
        lo = (p2->l220 & 12) + 1;
        hi = lo;
        ch = tbl[5] & 31;
        switch ((tbl[5] >> 5) & 7) {
        case 0:
            hi += 2;
            break;
        case 1:
            hi += 2;
            break;
        case 2:
            hi += 2;
            break;
        default:
            hi += 2;
            break;
        }
        if (ch != 31) {
            if (ch > hi - lo) {
                ch = hi - lo;
            }
            lo += ch;
            hi = lo;
        }
        slot = func_0014CF30(lo, hi + 1, tbl[3]);
        if (slot == 255) {
            return -1;
        }
        for (i = 0; i < 2; i++) {
            if (D_00415D40[i] == act) {
                goto play3;
            }
        }
        return -1;
    case 6:
        slot = p2->l220 & 12;
        for (i = 0; i < 2; i++) {
            if (D_00415D40[i] == act) {
                goto play3;
            }
        }
        return -1;
    play3:
        D_00415DC0[slot].vol = func_0014AAF0(tbl[4]);
        D_00415DC0[slot].pan = (char)tbl[7];
        D_00415DC0[slot].loop = tbl[6] & 1;
        func_001B9280(D_00415DC0[slot].adxt);
        func_001B4A30(D_00415DC0[slot].adxt, D_00415DC0[slot].loop);
        func_001BA088(D_00415DC0[slot].adxt, D_00415DC0[slot].vol);
        func_001B4A30(D_00415DC0[slot].adxt, D_00415DC0[slot].loop);
        func_001B9D68(D_00415DC0[slot].adxt, 0, D_00415DC0[slot].pan);
        func_001B4A30(D_00415DC0[slot].adxt, D_00415DC0[slot].loop);
        func_001BC260(D_00415DC0[slot].adxt, D_0047B2C0[i], no);
        D_00415DC0[slot].obj = p2;
        if (p2) {
            if (id & 0x20000000) {
                D_00415DC0[slot].action = p2->w236;
            }
            if (id & 0x40000000) {
                D_00415DC0[slot].action = p2->w236;
            }
        }
        D_00415DC0[slot].stat = 0xAB;
        D_00415DC0[slot].id = id;
        D_00415DC0[slot].prio = tbl[3];
        D_00415DC0[slot].stage = stage;
        D_00415DC0[slot].flags = id;
        D_00415DC0[slot].age = 0;
        return slot;
    case 4:
        lo = (p2->l220 & 12) + 1;
        hi = lo;
        ch = tbl[5] & 31;
        switch ((tbl[5] >> 5) & 7) {
        case 0:
            hi += 2;
            break;
        case 1:
            hi += 2;
            break;
        case 2:
            hi += 2;
            break;
        default:
            hi += 2;
            break;
        }
        if (ch != 31) {
            if (ch > hi - lo) {
                ch = hi - lo;
            }
            lo += ch;
            hi = lo;
        }
        slot = func_0014CF30(lo, hi + 1, tbl[3]);
        if (slot == 255) {
            return -1;
        }
        for (i = 0; i < 6; i++) {
            if (D_00415D80[i] == act) {
                goto play4;
            }
        }
        return -1;
    play4:
        if (p2->w234 == 0x1C) {
            if (n == 1) {
                D_00415DC0[slot].vol = func_0014AB80(250);
            } else {
                D_00415DC0[slot].vol = func_0014AA00(id, tbl[4]);
            }
        } else if (p2->w234 == 0x17) {
            if (n == 8 || n == 9) {
                D_00415DC0[slot].vol = func_0014AB80(250);
            } else if (n == 12) {
                D_00415DC0[slot].vol = func_0014AB80(220);
            } else {
                D_00415DC0[slot].vol = func_0014AA00(id, tbl[4]);
            }
        } else if (p2->w234 == 0x12) {
            if (n == 13 || n == 14 || n == 15) {
                D_00415DC0[slot].vol = func_0014AB80(250);
            } else {
                D_00415DC0[slot].vol = func_0014AA00(id, tbl[4]);
            }
        } else if (p2->w234 == 0x18) {
            if (n == 11 || n == 7) {
                D_00415DC0[slot].vol = func_0014AB80(250);
            } else {
                D_00415DC0[slot].vol = func_0014AA00(id, tbl[4]);
            }
        } else {
            D_00415DC0[slot].vol = func_0014AA00(id, tbl[4]);
        }
        D_00415DC0[slot].pan = (char)tbl[7];
        D_00415DC0[slot].loop = tbl[6] & 1;
        func_001B9280(D_00415DC0[slot].adxt);
        func_001B4A30(D_00415DC0[slot].adxt, D_00415DC0[slot].loop);
        func_001BA088(D_00415DC0[slot].adxt, D_00415DC0[slot].vol);
        func_001B4A30(D_00415DC0[slot].adxt, D_00415DC0[slot].loop);
        func_001B9D68(D_00415DC0[slot].adxt, 0, D_00415DC0[slot].pan);
        func_001B4A30(D_00415DC0[slot].adxt, D_00415DC0[slot].loop);
        func_001BC260(D_00415DC0[slot].adxt, D_00415D50[i].buf, no);
        D_00415DC0[slot].obj = p2;
        if (p2) {
            if (id & 0x20000000) {
                D_00415DC0[slot].action = p2->w236;
            }
            if (id & 0x40000000) {
                D_00415DC0[slot].action = p2->w236;
            }
        }
        D_00415DC0[slot].stat = 0xAB;
        D_00415DC0[slot].id = id;
        D_00415DC0[slot].prio = tbl[3];
        D_00415DC0[slot].stage = stage;
        D_00415DC0[slot].flags = id;
        D_00415DC0[slot].age = 0;
        return slot;
    case 8:
        lo = 0;
        hi = 0;
        ch = tbl[5] & 31;
        switch ((tbl[5] >> 5) & 7) {
        case 0:
            hi += 5;
            break;
        case 1:
            lo += 5;
            hi = lo;
            break;
        case 2:
            lo += 10;
            hi += 5;
            break;
        default:
            hi += 5;
            break;
        }
        if (ch != 31) {
            if (ch > hi - lo) {
                ch = hi - lo;
            }
            lo += ch;
            hi = lo;
        }
        slot = func_0014CF30(lo, hi + 1, tbl[3]);
        if (slot == 255) {
            return -1;
        }
        D_00415DC0[slot].vol = func_0014AA00(id, tbl[4]);
        func_001B9280(D_00415DC0[slot].adxt);
        func_001B4A30(D_00415DC0[slot].adxt, tbl[6] & 1);
        func_001BA088(D_00415DC0[slot].adxt, D_00415DC0[slot].vol);
        func_001B4A30(D_00415DC0[slot].adxt, tbl[6] & 1);
        func_001B9D68(D_00415DC0[slot].adxt, 0, (char)tbl[7]);
        func_001B4A30(D_00415DC0[slot].adxt, tbl[6] & 1);
        func_001BC260(D_00415DC0[slot].adxt, D_0044F2C0, no);
        D_00415DC0[slot].obj = p2;
        if (p2) {
            if (id & 0x20000000) {
                D_00415DC0[slot].action = p2->w236;
            }
            if (id & 0x40000000) {
                D_00415DC0[slot].action = p2->w236;
            }
        }
        D_00415DC0[slot].stat = 0xAB;
        D_00415DC0[slot].id = id;
        D_00415DC0[slot].prio = tbl[3];
        D_00415DC0[slot].stage = stage;
        D_00415DC0[slot].flags = id;
        D_00415DC0[slot].age = 0;
        return slot;
    case 5:
        break;
    default:
        break;
    }
    return -1;
}

/* the data */
unsigned char D_00415CD8 = 0;
unsigned char D_00415CE0 = 0;
extern char g_8C12B326;
unsigned char D_0035E060 = 255;
extern int (*g_8C12B328[32])(int id, SNDFTR **p);
