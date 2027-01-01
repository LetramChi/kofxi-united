/* sndmem.c - the sound memory blocks, the common sound banks and the ADX player sets.
 * @base 8C09F4FC
 */
#include "kofxi.h"
#include <mathf.h>

/* the Sega sound library (sg_sd.h), the ADX library and GD-ROM files, as this file calls them */
long sdLibInit(void *a, long b, long c);
long sdSysFinish(void);
long sdDrvInit(long blk);
long sdMemBlkCreate(long *blk);
long sdMemBlkDestroy(long blk);
long sdMemBlkSetPrm(long blk, void *src, long size, long func, void *arg);
long sdMemBlkSetTransferMode(long mode);
long sdMemBlkGetStat(long blk, long *stat);
long sdMltDownloadEx(long blk);
long sdBankDownloadEx(long blk, long kind, long num);
void ADXT_Init(void);
void ADXT_Finish(void);
void ADXT_EntryErrFunc(void (*func)(void *obj, char *msg), void *obj);
long gdFsOpen(char *name, void *dir);
void gdFsClose(long fh);
long gdFsGetFileSize(long fh, long *size);
long gdFsRead(long fh, long nsct, void *buf);
void syFree(void *p);
void syMemSet(void *p, long c, long n);
void *file_read_gd(char *name, long a);      /* read a whole file */
void adx_error(void *obj, char *msg);

/* sndmem.c: the sound memory, the common banks and the ADX players */
long sound_bank_load(char *name, long kind, long num);
void *syMalloc(unsigned long size);
void syMemCopy(void *d, void *s, unsigned long n);
long sdSndMemBlockFree(long kind, long n);
long sdSndMemBlockClear(long kind, long n);
long ADXF_Open(char *name, void *atr);
long ADXF_GetFsizeSct(long fh);
long ADXF_ReadNw32(long fh, long nsct, void *buf);
long ADXF_GetStat(long fh);
void ADXF_Close(long fh);
void ADXT_Destroy(long adxt);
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
    unsigned long flags2;       /* 4: 0x40000000 pan, 0x20000000 volume, 0xF0000 cut by state */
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
    long x28;                   /* 28: the stage sound it replaces */
    char cnt;                   /* 32 */
} SNDOWNER;

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    long unk[4];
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
    long adxt[4];
    ADXSTAT stat[4];
    char work[4 * ADX_MONO_WORK];
} ADXMONO;

/* all six players (the stereo ones first), then the two stereo players themselves */
typedef struct {
    long *adxt[6];
    ADXSTAT *stat[6];
    char *work[6];
    long st_adxt[2];
    ADXSTAT st_stat[2];
    char st_work[2 * ADX_STEREO_WORK];
} ADXALL;

/* the file's variables, in the order they have in RAM (8C27D3F0-8C3599C0) */
long g_shots[32];                    /* the 32 one-shot handles */
unsigned char g_8C27D470[16];           /* nothing refers to it */
ADXSTAT g_shot_states[32];
ADXALL g_adx;
ADXMONO g_adx_players;
SNDVOL g_sound_volumes;
unsigned char g_8C3599AC[12];           /* nothing refers to it */
long g_8C3599B8;                        /* the last stage sound */
unsigned char g_8C3599BC[4];            /* nothing refers to it */

/* free the sound memory of one kind of thing; 8 the sequences and banks, 9 the effects, any
 * other number everything */
void sound_memory_free(long k)
{
    long unused[3];
    long i;

    switch (k) {
    case 0:
        for (i = 0; i < 2; i++) {
            sdSndMemBlockFree(SD_BDMS, i);
        }
        break;
    case 1:
        for (i = 0; i < 16; i++) {
            sdSndMemBlockFree(SD_BSMS, i);
        }
        break;
    case 2:
        for (i = 0; i < 16; i++) {
            sdSndMemBlockFree(SD_BPMS, i);
        }
        break;
    case 3:
        for (i = 0; i < 16; i++) {
            sdSndMemBlockFree(SD_BSOS, i);
        }
        break;
    case 4:
        for (i = 0; i < 8; i++) {
            sdSndMemBlockFree(SD_RSPS, i);
        }
        break;
    case 5:
        sdSndMemBlockFree(SD_BOFS, 0);
        break;
    case 6:
        sdSndMemBlockFree(SD_BPFS, 0);
        break;
    case 7:
        sdSndMemBlockFree(SD_WPFS, 0);
        break;
    case 8:
        for (i = 0; i < 2; i++) {
            sdSndMemBlockFree(SD_BDMS, i);
        }
        for (i = 0; i < 16; i++) {
            sdSndMemBlockFree(SD_BSMS, i);
            sdSndMemBlockFree(SD_BPMS, i);
        }
        break;
    case 9:
        sdSndMemBlockFree(SD_BOFS, 0);
        sdSndMemBlockFree(SD_BPFS, 0);
        sdSndMemBlockFree(SD_WPFS, 0);
        break;
    default:
        for (i = 0; i < 2; i++) {
            sdSndMemBlockFree(SD_BDMS, i);
        }
        for (i = 0; i < 16; i++) {
            sdSndMemBlockFree(SD_BSMS, i);
            sdSndMemBlockFree(SD_BPMS, i);
            sdSndMemBlockFree(SD_BSOS, i);
        }
        for (i = 0; i < 8; i++) {
            sdSndMemBlockFree(SD_RSPS, i);
        }
        sdSndMemBlockFree(SD_BOFS, 0);
        sdSndMemBlockFree(SD_BPFS, 0);
        sdSndMemBlockFree(SD_WPFS, 0);
        break;
    }
}

long sdSndMemBlockClear(long kind, long n);

/* clear the sound memory of one kind of thing; 8 the sequences and banks, 9 the effects, any
 * other number everything */
void sound_memory_clear(long k)
{
    long unused[3];
    long i;

    switch (k) {
    case 0:
        for (i = 0; i < 2; i++) {
            sdSndMemBlockClear(SD_BDMS, i);
        }
        break;
    case 1:
        for (i = 0; i < 16; i++) {
            sdSndMemBlockClear(SD_BSMS, i);
        }
        break;
    case 2:
        for (i = 0; i < 16; i++) {
            sdSndMemBlockClear(SD_BPMS, i);
        }
        break;
    case 3:
        for (i = 0; i < 16; i++) {
            sdSndMemBlockClear(SD_BSOS, i);
        }
        break;
    case 4:
        for (i = 0; i < 8; i++) {
            sdSndMemBlockClear(SD_RSPS, i);
        }
        break;
    case 5:
        sdSndMemBlockClear(SD_BOFS, 0);
        break;
    case 6:
        sdSndMemBlockClear(SD_BPFS, 0);
        break;
    case 7:
        sdSndMemBlockClear(SD_WPFS, 0);
        break;
    case 8:
        for (i = 0; i < 2; i++) {
            sdSndMemBlockClear(SD_BDMS, i);
        }
        for (i = 0; i < 16; i++) {
            sdSndMemBlockClear(SD_BSMS, i);
            sdSndMemBlockClear(SD_BPMS, i);
        }
        break;
    case 9:
        sdSndMemBlockClear(SD_BOFS, 0);
        sdSndMemBlockClear(SD_BPFS, 0);
        sdSndMemBlockClear(SD_WPFS, 0);
        break;
    default:
        for (i = 0; i < 2; i++) {
            sdSndMemBlockClear(SD_BDMS, i);
        }
        for (i = 0; i < 16; i++) {
            sdSndMemBlockClear(SD_BSMS, i);
            sdSndMemBlockClear(SD_BPMS, i);
            sdSndMemBlockClear(SD_BSOS, i);
        }
        for (i = 0; i < 8; i++) {
            sdSndMemBlockClear(SD_RSPS, i);
        }
        sdSndMemBlockClear(SD_BOFS, 0);
        sdSndMemBlockClear(SD_BPFS, 0);
        sdSndMemBlockClear(SD_WPFS, 0);
        break;
    }
}

long ADXF_Open(char *name, void *atr);
long ADXF_GetFsizeSct(long fh);
long ADXF_ReadNw32(long fh, long nsct, void *buf);
long ADXF_GetStat(long fh);
void ADXF_Close(long fh);
void ADXT_Destroy(long adxt);
void njWaitVBlank(void);

/* read a whole file into memory and give the name the library knows it by there */
char *adx_file_to_memory(char *name)
{
    long fh;
    long nsct;
    unsigned long size;
    void *mem;
    void *aligned;
    char buf[256];

    fh = 0;
    fh = ADXF_Open(name, 0);
    if (fh == 0) {
        return 0;
    }
    nsct = ADXF_GetFsizeSct(fh);
    size = nsct << 11;
    mem = syMalloc(size + 64);
    if (mem == 0) {
        return 0;
    }
    aligned = (void *)(((long)mem + 63) & -64);
    ADXF_ReadNw32(fh, nsct, aligned);
    while (ADXF_GetStat(fh) != 3) {
        njWaitVBlank();
    }
    ADXF_Close(fh);
    sprintf(buf, "MFS:%08x.%08x", aligned, size);
    return buf;
}

/* an ADX player set: its two buffers and eight players */
typedef struct {
    void *work;
    void *buf;
    long adxt[8];
} ADXSET;

void adx_players_free(ADXSET *p)
{
    long i;

    for (i = 0; i < 8; i++) {
        ADXT_Destroy(p->adxt[i]);
        p->adxt[i] = 0;
    }
    syFree(p->work);
    syFree(p->buf);
}

/* the ADX library's error report: nothing done with it */
void adx_error(void *obj, char *msg)
{
    long r;

    r = 0;
}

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
extern SNDMEM g_sound_tables;

void sound_common_load(void)
{
    char name[64];

    sound_bank_load("FX_Program.fpb", SD_BPFS, 0);
    sound_bank_load("FX_Output.fob", SD_BOFS, 0);
    sprintf(name, "%s.osb", "Common");
    sound_bank_load(name, SD_BSOS, 0);
    sprintf(name, "%s.snb", "Common_V");
    g_sound_tables.common_v = file_read_gd(name, 0);
    sprintf(name, "%s.snb", "Common");
    g_sound_tables.common = file_read_gd(name, 0);
    sprintf(name, "%s.snb", "BGM");
    g_sound_tables.bgm = file_read_gd(name, 0);
    sprintf(name, "%s.snb", "BGM");
    g_sound_tables.bgm2 = file_read_gd(name, 0);
    sprintf(name, "%s.osb", "BGM");
    g_sound_tables.bgm_osb = file_read_gd(name, 0);
    sprintf(name, "%s.osb", "BGM");
    g_sound_tables.bgm_osb2 = file_read_gd(name, 0);
}

void sound_common_free(void)
{
    syFree(g_sound_tables.common_v);
    syFree(g_sound_tables.common);
    syFree(g_sound_tables.bgm);
    syFree(g_sound_tables.bgm2);
    syFree(g_sound_tables.bgm_osb);
    syFree(g_sound_tables.bgm_osb2);
}

long sdMltDownload(long blk);
long sdBankDownload(long blk, long kind, long num);

/* send the driver's multi-unit data and wait for the transfer */
void sound_multi_send_wait(void *src, long size)
{
    long blk = 0;
    long stat;
    long ret;

    blk = 0;
    sdMemBlkCreate(&blk);
    sdMemBlkSetPrm(blk, src, size, 0, 0);
    ret = sdMltDownload(blk);
    do {
        sdMemBlkGetStat(blk, &stat);
    } while (stat == 2);
    sdMemBlkDestroy(blk);
    return;
}

/* send a bank and wait for the transfer */
void sound_bank_send_wait(void *src, long size, long kind, long num)
{
    long blk = 0;
    long stat;
    long ret;

    blk = 0;
    sdMemBlkCreate(&blk);
    sdMemBlkSetPrm(blk, src, size, 0, 0);
    ret = sdBankDownload(blk, kind, num);
    do {
        sdMemBlkGetStat(blk, &stat);
    } while (stat == 2);
    sdMemBlkDestroy(blk);
    return;
}

void *file_read_adx(char *name, long *size);  /* read a whole file, giving its size */

/* send the driver's data and the common effects, then keep the common banks in memory */
void sound_start_data(void)
{
    long size;
    void *p;
    char name[64];

    p = file_read_adx("Port00_15.MLT", &size);
    sound_multi_send_wait(p, size);
    syFree(p);
    p = file_read_adx("Common.osb", &size);
    sound_bank_send_wait(p, size, SD_BSOS, 0);
    syFree(p);
    p = file_read_adx("FX_Program.fpb", &size);
    sound_bank_send_wait(p, size, SD_BPFS, 0);
    syFree(p);
    p = file_read_adx("FX_Output.fob", &size);
    sound_bank_send_wait(p, size, SD_BOFS, 0);
    syFree(p);
    sprintf(name, "%s.snb", "Common_V");
    g_sound_tables.common_v = file_read_gd(name, 0);
    sprintf(name, "%s.snb", "Common");
    g_sound_tables.common = file_read_gd(name, 0);
    sprintf(name, "%s.snb", "BGM");
    g_sound_tables.bgm = file_read_gd(name, 0);
    sprintf(name, "%s.snb", "BGM");
    g_sound_tables.bgm2 = file_read_gd(name, 0);
    sprintf(name, "%s.osb", "BGM");
    g_sound_tables.bgm_osb = file_read_gd(name, 0);
    sprintf(name, "%s.osb", "BGM");
    g_sound_tables.bgm_osb2 = file_read_gd(name, 0);
    return;
}

float ceil(float x);
/* the game settings (only the two volume trims are used here) */
typedef struct {
    unsigned char b0[7];
    unsigned char trim_a;                   /* 7 */
    unsigned char trim_b;                   /* 8 */
    unsigned char flags;                    /* 9: 16 = stereo */
} GAMESET;
extern GAMESET g_game_settings;

/* set the volumes from the system setting */
void sound_volumes_set(void)
{
    SX_SYSTEM_CONFIG config;

    sxConfigGet(&config);
    g_sound_volumes.vol_a = ceil((float)config.volume / (float)(4 - g_game_settings.trim_a));
    g_sound_volumes.vol_a = (g_sound_volumes.vol_a << 4) - 128;
    g_sound_volumes.vol_b = ceil((float)config.volume / (float)(4 - g_game_settings.trim_b));
    g_sound_volumes.vol_b = (g_sound_volumes.vol_b << 4) - 128;
}

long sdSndSetFxPrg(long a, long b);
long sdSysHostCmdBufFlush(long a);
long sdSysSetSlotNum(long a, long b, long c);
long ADXT_Create(long maxch, void *work, long size);
void ADXT_SetAutoRcvr(long adxt, long on);
long sdShotOpen(long *shot);
extern char g_8C12B324;                     /* the cursor sound's turn (sndmem.c's data, below) */
extern char g_8C12B325;                     /* the confirmation's */
extern char g_8C12B326;                     /* the music is playing */

/* start the sound: the volumes, the driver's data, the ADX players and the one-shot handles */
long sound_system_start(void)
{
    long i;
    char unused[24];
    SX_SYSTEM_CONFIG config;
    long ret;

    sxConfigGet(&config);
    g_sound_volumes.b0 = config.volume * 16 - 128;
    if (config.advertise == 1) {
        g_sound_volumes.b3 = 1;
    } else {
        g_sound_volumes.b3 = 0;
    }
    sound_start_data();
    ret = sdSndSetFxPrg(0, 0);
    sdSysHostCmdBufFlush(2);
    sdSysSetSlotNum(0, 32, 8);
    for (i = 0; i < 2; i++) {
        if ((g_adx.st_adxt[i] = ADXT_Create(2, &g_adx.st_work[i * ADX_STEREO_WORK], ADX_STEREO_WORK)) == 0) {
            while (i > 0) {
                ADXT_Destroy(g_adx.st_adxt[i]);
                g_adx.st_adxt[i] = 0;
                i--;
            }
            return 0;
        }
        ADXT_SetAutoRcvr(g_adx.st_adxt[i], 0);
        g_adx.st_stat[i].task = 0;
    }
    for (i = 0; i < 4; i++) {
        if ((g_adx_players.adxt[i] = ADXT_Create(1, &g_adx_players.work[i * ADX_MONO_WORK], ADX_MONO_WORK)) == 0) {
            while (i > 0) {
                ADXT_Destroy(g_adx_players.adxt[i]);
                g_adx_players.adxt[i] = 0;
                i--;
            }
            return 0;
        }
        ADXT_SetAutoRcvr(g_adx_players.adxt[i], 0);
        g_adx_players.stat[i].task = 0;
    }
    for (i = 0; i < 6; i++) {
        if (i < 2) {
            g_adx.adxt[i] = &g_adx.st_adxt[i];
            g_adx.stat[i] = &g_adx.st_stat[i];
            g_adx.work[i] = &g_adx.st_work[i * ADX_STEREO_WORK];
        } else {
            g_adx.adxt[i] = &g_adx_players.adxt[i - 2];
            g_adx.stat[i] = &g_adx_players.stat[i - 2];
            g_adx.work[i] = &g_adx_players.work[(i - 2) * ADX_MONO_WORK];
        }
    }
    for (i = 0; i < 32; i++) {
        sdShotOpen(&g_shots[i]);
        g_shot_states[i].task = 0;
    }
    g_8C12B324 = 0;
    g_8C12B325 = 0;
    g_8C12B326 = 0;
    return 1;
}

long sdSndClearFxPrg(void);
long sdShotClose(long shot);

/* stop the sound: the effects, the ADX players and the one-shot handles */
void sound_system_stop(void)
{
    long i;

    sdSndClearFxPrg();
    for (i = 0; i < 6; i++) {
        ADXT_Destroy(*g_adx.adxt[i]);
        g_adx.adxt[i] = 0;
    }
    for (i = 0; i < 32; i++) {
        sdShotClose(g_shots[i]);
    }
    sdSndSetFxPrg(0, 0);
    sdSysHostCmdBufFlush(2);
}

/* a free ADX player among from..to-1, else the one of lowest priority below limit, else 255 */
unsigned char adx_find_free(unsigned char from, unsigned char to, unsigned char limit)
{
    unsigned char i;
    unsigned short r[2] = {255, 0xFFFF};       /* the best one and its priority */

    if (from > to) {
        return 255;
    }
    for (i = from; i < to; i++) {
        if (g_adx.stat[i]->task == 0) {
            return i;
        } else if (g_adx.stat[i]->prio < r[1]) {
            r[0] = i;
            r[1] = g_adx.stat[i]->prio;
        }
    }
    if (limit < r[1]) {
        return 255;
    }
    return r[0];
}

/* the same among the one-shot handles */
unsigned char shot_find_free(unsigned char from, unsigned char to, unsigned char limit)
{
    unsigned char i;
    unsigned short r[2] = {255, 0xFFFF};

    if (from > to) {
        return 255;
    }
    for (i = from; i < to; i++) {
        if (g_shot_states[i].task == 0) {
            return i;
        } else if (g_shot_states[i].prio < r[1]) {
            r[0] = i;
            r[1] = g_shot_states[i].prio;
        }
    }
    if (limit < r[1]) {
        return 255;
    }
    return r[0];
}

long ADXT_GetErrCode(long adxt);
void ADXT_ClearErrCode(long adxt);
void ADXT_Stop(long adxt);

/* an ADX player in error: build it again (if it cannot be, borrow another one), else stop it */
void adx_repair_or_stop(long adxt)
{
    long i;
    long n;

    if (adxt == 0) {
        return;
    }
    if (ADXT_GetErrCode(adxt) != 0) {
        ADXT_ClearErrCode(adxt);
        for (i = 0; i < 2; i++) {
            if (adxt == *g_adx.adxt[i]) {
                break;
            }
        }
        if (i < 6) {
            ADXT_Destroy(*g_adx.adxt[i]);
            if (i < 2) {
                syMemSet(&g_adx.st_work[i * ADX_STEREO_WORK], 0, ADX_STEREO_WORK);
            } else {
                syMemSet(&g_adx_players.work[(i - 2) * ADX_MONO_WORK], 0, ADX_MONO_WORK);
            }
            for (n = 0; n < 3; n++) {
                if (i < 2) {
                    g_adx.st_adxt[i] = ADXT_Create(2, &g_adx.st_work[i * ADX_STEREO_WORK], ADX_STEREO_WORK);
                } else {
                    g_adx_players.adxt[i] = ADXT_Create(1, &g_adx_players.work[i * ADX_MONO_WORK], ADX_MONO_WORK);
                }
                if (*g_adx.adxt[i] != 0) {
                    break;
                }
            }
            if (*g_adx.adxt[i] != 0) {
                ADXT_SetAutoRcvr(*g_adx.adxt[i], 0);
            } else {
                for (n = 1; n < 6; n++) {
                    if (*g_adx.adxt[6 - n] != 0) {
                        g_adx.adxt[i] = g_adx.adxt[6 - n];
                        break;
                    }
                }
            }
        }
    } else {
        ADXT_Stop(adxt);
    }
}

long sdShotStop(long shot);

/* cut an ADX player's (adx) or a one-shot's sound and tell its owner */
void sound_cut(unsigned char adx, unsigned char n)
{
    SNDOWNER *o;

    if (adx) {
        adx_repair_or_stop(*g_adx.adxt[n]);
        if (g_adx.stat[n]->task != 0) {
            o = g_adx.stat[n]->task->work;
            o->stopped = 1;
        }
        g_adx.stat[n]->task = 0;
        g_adx.stat[n]->prio = 0;
    } else {
        sdShotStop(g_shots[n]);
        if (g_shot_states[n].task != 0) {
            o = g_shot_states[n].task->work;
            o->stopped = 1;
        }
        g_shot_states[n].task = 0;
        g_shot_states[n].prio = 0;
    }
}

/* cut every sound */
void sounds_cut_all(void)
{
    long i;

    for (i = 0; i < 6; i++) {
        if (g_adx.stat[i]->task != 0) {
            sound_cut(1, i);
            g_adx.stat[i]->task = 0;
            g_adx.stat[i]->prio = 0;
        }
    }
    for (i = 0; i < 32; i++) {
        if (g_shot_states[i].task != 0) {
            sound_cut(0, i);
            g_shot_states[i].task = 0;
            g_shot_states[i].prio = 0;
        }
    }
}

void task_end(TASK *t);                  /* end a task */

/* cut every sound but the first player's and those of kind 1, ending their tasks */
void sounds_cut_but_music(void)
{
    long i;
    SNDOWNER *o;

    for (i = 1; i < 6; i++) {
        if (g_adx.stat[i]->task != 0) {
            o = g_adx.stat[i]->task->work;
            if (o->kind != 1) {
                task_end(g_adx.stat[i]->task);
                sound_cut(1, i);
            }
        }
    }
    for (i = 0; i < 32; i++) {
        if (g_shot_states[i].task != 0) {
            o = g_shot_states[i].task->work;
            if (o->kind != 1) {
                task_end(g_shot_states[i].task);
                sound_cut(0, i);
            }
        }
    }
}

extern unsigned short g_scene_number;           /* the game's mode */

/* is the game in one of the modes with its own music */
char scene_has_own_music(void)
{
    unsigned char r = 0;

    switch (g_scene_number) {
    case 2:
    case 3:
    case 4:
    case 0x100:
    case 0x101:
    case 0x102:
    case 0x103:
    case 0x104:
        r = 1;
        break;
    default:
        break;
    }
    return r;
}

/* a fighter (or another object a sound follows), as far as the sound needs it */
typedef struct {
    short x;                    /* 0: the position */
    char x2[132];
    short w134;
    char x136[84];
    unsigned long id;           /* 220: the owner's id */
    char x224[10];
    unsigned short chr;         /* the current action */
    short action;
    char x238[71];
    unsigned char b309;
    char x310[325];
    unsigned char b635;
    char x636[10];
    unsigned char b646;
    char x647[517];
    long flags0;                /* 1164: the state flags */
    long flags1;
    long flags2;
    char x1176[260];
    unsigned char b1436;
    char x1437[7];
    long l1444;
    char x1448[52];
    long own_task;
} SNDFTR;

/* is the fighter in one of the actions that keep their voice */
long character_voice_kind(SNDFTR *p)
{
    switch (p->chr) {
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
extern SNDSTAGE g_stage;

/* does the stage's sound n play from the stage's own bank */
unsigned char stage_sound_is_own(unsigned short n)
{
    char r = 0;
    char t0[9] = {0, 0, 0, 0, 0, 1, 1, 1, 1};
    char t1[13] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1};
    char t2[7] = {0, 0, 0, 0, 0, 1, 1};
    char t3[6] = {0, 0, 0, 0, 0, 1};
    char t4[19] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 1};
    char t5[9] = {0, 0, 0, 0, 0, 1, 1, 1, 1};
    char t6[7] = {0, 0, 0, 0, 0, 1, 1};
    char t7[10] = {0, 0, 0, 0, 0, 1, 1, 1, 1, 1};
    char t8[6] = {0, 0, 0, 0, 0, 1};

    switch (g_stage.no) {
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
    }
    return r & 1;
}

/* which part of the stage a position is in, for the stage's sounds */
long stage_part_of(SNDFTR *p)
{
    switch (g_stage.no) {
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
    default:
        return 0;
    }
    return 0;
}

/* the camera (camera.c): only its position is used here */
typedef struct {
    short x;
} SNDCAMERA;
extern SNDCAMERA g_camera;

/* a position's pan from the camera, -1 to 1 */
float pan_of(SNDFTR *p)
{
    float pan;

    pan = (float)(g_camera.x - p->x + 320) / (float)g_stage.w;
    if (pan > 1.0f) {
        pan = 1.0f;
    }
    if (pan < -1.0f) {
        pan = -1.0f;
    }
    return pan;
}

long sdShotSetPan(long shot, long pan, long speed);

/* pan a one-shot, when the sound is in stereo */
void shot_pan(float pan, unsigned char n)
{
    short p;

    if (g_game_settings.flags & 16) {
        p = -(pan * 128.0f);
        if (p > 127) {
            p = 127;
        } else if (p < -127) {
            p = -127;
        }
        sdShotSetPan(g_shots[n], p, 0);
    }
}

/* the volume for a pan: 1 in the middle, 0 at the sides */
float pan_volume(float pan)
{
    float v;

    v = 1.0f - fabsf(pan);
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
    long x0[3];
    long x12;
    long x16[2];
    long x24;
} SDSHOT_STAT;

long ADXT_GetStat(long adxt);
long sdShotGetStat(long shot, SDSHOT_STAT *st);
long sdShotSetVol(long shot, long vol, long speed);
char sound_play(unsigned long id, SNDFTR *p);

/* the task of a sound: follow its object's pan and volume, and cut it when it ends or no
 * longer belongs */
void sound_task(TASK *t)
{
    long i;
    SNDOWNER *o;
    long stat;
    SDSHOT_STAT st;
    SNDFTR *p2;
    SNDFTR *p1 = 0;
    long mask;
    long hit = 0;
    unsigned char region;
    float vol;
    long ret;

    o = t->work;
    if (o->stopped) {
        sound_cut(o->adx, o->n);
        task_end(t);
        return;
    }
    if (o->adx) {
        stat = ADXT_GetStat(*g_adx.adxt[o->n]);
        if (o->flags & 2) {
            if (stat == 2) {
                o->flags &= ~2;
            }
        } else if (stat == 5) {
            sound_cut(o->adx, o->n);
            task_end(t);
            return;
        }
    } else {
        sdShotGetStat(g_shots[o->n], &st);
        if (st.x24 == 128) {
            sound_cut(o->adx, o->n);
            task_end(t);
            return;
        }
        if (o->flags & 2) {
            if (--o->cnt < 0) {
                o->flags &= ~2;
            }
        } else if (st.x12 != 0 && st.x24 == 0) {
            sound_cut(o->adx, o->n);
            task_end(t);
            return;
        }
        switch (o->kind) {
        case 1:
            p1 = o->obj;
            if (p1 != 0) {
                vol = pan_of(p1);
                if (o->flags2 & 0x40000000) {
                    shot_pan(vol, o->n);
                }
                if (o->flags2 & 0x20000000) {
                    vol = pan_volume(vol);
                    if (vol) {
                        ret = sdShotSetVol(g_shots[o->n], (long)((g_sound_volumes.vol_b + 128) * vol) - 128, 0);
                    } else {
                        ret = sdShotSetVol(g_shots[o->n], -128, 0);
                    }
                    if (ret == 0x0A000001) {
                        sdSysHostCmdBufFlush(2);
                        if (vol) {
                            ret = sdShotSetVol(g_shots[o->n], (long)((g_sound_volumes.vol_b + 128) * vol) - 128, 0);
                        } else {
                            ret = sdShotSetVol(g_shots[o->n], -128, 0);
                        }
                    }
                }
                return;
            }
            break;
        default:
            break;
        }
    }
    p2 = o->obj;
    if (p2 == 0) {
        return;
    }
    if (o->region != 255) {
        region = stage_part_of(p2);
        if (o->region != region) {
            sound_cut(o->adx, o->n);
            sound_play(o->x28, p2);
            task_end(t);
            return;
        }
    }
    mask = (o->flags2 & 0xF0000) >> 16;
    if (mask) {
        for (i = 0; i < 4; i++) {
            if ((1 << i) & mask) {
                if (p2->b646 & (1 << i)) {
                    hit = 1;
                }
            }
        }
        if (hit) {
            sound_cut(o->adx, o->n);
            task_end(t);
            return;
        }
    }
    if (o->flags2 & 0x20000000) {
        if (p1 != 0) {
            if (o->w20 != p1->w134) {
                sound_cut(o->adx, o->n);
                task_end(t);
                return;
            }
        } else if (o->w20 != p2->action) {
            sound_cut(o->adx, o->n);
            task_end(t);
            return;
        }
    }
    if (o->flags2 & 0x40000000) {
        if (p2->flags2 & 1) {
            sound_cut(o->adx, o->n);
            task_end(t);
            return;
        }
    }
}

int rand(void);

/* a sound's variant: one of three at random */
long sound_variant_random(long id, SNDFTR **p)
{
    unsigned char r;

    r = rand() * (5.0f / 32768.0f);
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
long sound_variant_random2(long id, SNDFTR **p)
{
    unsigned char r;

    r = rand() * (5.0f / 32768.0f);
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
long sound_variant_by_sound(long id, SNDFTR **p)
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
long sound_variant_by_state(long id, SNDFTR **p)
{
    unsigned char r = 33;

    if ((*p)->flags0 & 0x80) {
        r = 33;
    } else if ((*p)->flags0 & 0x100) {
        r = 32;
    } else if ((*p)->flags0 & 0x200) {
        r = 33;
    } else if ((*p)->flags0 & 0x400) {
        r = 34;
    } else if ((*p)->flags0 & 0x800) {
        r = 33;
    }
    id &= -4096;
    id |= r | 0x100;
    return id;
}

/* a stage sound's variant by the region the fighter is in */
long sound_variant_by_region(long id, SNDFTR **p)
{
    unsigned char r = 0;
    unsigned char c;
    unsigned char reg;

    reg = stage_part_of(*p);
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
long sound_variant_voice_region(long id, SNDFTR **p)
{
    unsigned char r = 0;
    unsigned char c;
    unsigned char reg;

    reg = stage_part_of(*p);
    c = id;
    r = 0;
    r += character_voice_kind(*p);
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

extern unsigned char g_stage_sound_region;                    /* the region of the last stage sound */

/* the same, for the stage's own sounds, and the fighter's actions that replace them */
long sound_variant_stage(long id, SNDFTR **p)
{
    unsigned char r = 0;
    unsigned char reg;

    reg = stage_part_of(*p);
    g_stage_sound_region = reg;
    g_8C3599B8 = id & 0xEFFFFFFF;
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
    switch ((*p)->chr) {
    case 1:
        id &= -4096;
        id |= 0x302;
        g_stage_sound_region = 255;
        break;
    case 20:
        id &= -4096;
        id |= 0x300;
        g_stage_sound_region = 255;
        break;
    case 28:
        id &= -4096;
        id |= 0x300;
        g_stage_sound_region = 255;
        break;
    default:
        id &= -4096;
        id |= r | 0x600;
        break;
    }
    return id;
}

/* a voice's variant: the hit voices */
long sound_variant_hit_voice(long id, SNDFTR **p)
{
    unsigned char r = 0;

    r = 48;
    r += character_voice_kind(*p);
    id &= -4096;
    id |= r | 0x100;
    return id;
}

/* a voice's variant: one of four at random, in twos */
long sound_variant_voice_of4(long id, SNDFTR **p)
{
    unsigned char r = 0;
    unsigned char v;

    v = rand() * (4.0f / 32768.0f);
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
long sound_variant_voice_of2(long id, SNDFTR **p)
{
    unsigned char r = 0;
    unsigned char v;

    v = rand() * (2.0f / 32768.0f);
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
long voice_first(long id, SNDFTR **p)
{
    unsigned char r = 0;

    id &= -4096;
    id |= r | 0x100;
    return id;
}

SNDFTR *rival_of(long id);               /* a fighter by its id */

/* a sound of the fighter's owner */
long sound_variant_owner(long id, SNDFTR **p)
{
    unsigned char r = 2;

    id &= -4096;
    id |= r | 0x300;
    *p = rival_of((*p)->id);
    return id;
}

unsigned char *common_sound_table(void);           /* the sound tables of the system, */
unsigned char *common_effect_table(void);           /* the voices */
unsigned char *stage_sound_table(void);           /* and the stage */
long sdShotPlay(long shot, char bank, char no, char vel);
long sdShotSetDrctLev(long shot, long lev);

/* play a sound of a table (6 bytes each: its number, then its level at 4) on a one-shot,
 * at full volume or at the effects' volume */
void sound_play_level(unsigned long id, unsigned char n, unsigned char full)
{
    long unused;
    unsigned char *p;
    short no;
    char name[66];
    long req;
    long vol;
    long fh;

    switch ((id >> 8) & 15) {
    case 0:
        p = common_sound_table();
        break;
    case 1:
        p = common_effect_table();
        break;
    case 4:
        p = stage_sound_table();
        break;
    default:
        return;
    }
    if (p == 0) {
        return;
    }
    p += (unsigned char)id * 6;
    req = id;
    no = (p[1] << 8) + p[0];
    sdShotPlay(g_shots[n], 0, no, 0);
    sdShotSetDrctLev(g_shots[n], p[4] / 2 - 127);
    if (full) {
        sdShotSetVol(g_shots[n], 127, 0);
    } else {
        sdShotSetVol(g_shots[n], g_sound_volumes.vol_b, 0);
    }
}

/* the system's two alternating sounds: the cursor */
void sound_cursor(void)
{
    g_8C12B324 &= 1;
    sound_play_level(319, g_8C12B324 + 28, 0);
    g_8C12B324++;
}

/* and the confirmation, at full volume */
void sound_confirm(void)
{
    g_8C12B325 &= 1;
    sound_play_level(318, g_8C12B325 + 30, 1);
    g_8C12B325++;
}

long ADXT_GetOutVol(long adxt);
void ADXT_SetOutVol(long adxt, long vol);

/* the task "SOUND_FADE": lower an ADX player's volume until it is silent, then free it */
void sound_fade_task(TASK *t)
{
    long vol;
    long stat;
    SNDOWNER *o;

    o = t->work;
    if ((stat = ADXT_GetStat(*g_adx.adxt[o->n])) == 3) {
        vol = ADXT_GetOutVol(*g_adx.adxt[o->n]);
        ADXT_SetOutVol(*g_adx.adxt[o->n], vol - 5);
        if (vol < -800) {
            adx_repair_or_stop(*g_adx.adxt[o->n]);
            if (g_adx.stat[o->n]->task != 0) {
                task_end(g_adx.stat[o->n]->task);
                g_adx.stat[o->n]->task = 0;
                g_adx.stat[o->n]->prio = 0;
            }
            task_end(t);
        }
    } else {
        o->cnt++;
        if (o->cnt > 60) {
            adx_repair_or_stop(*g_adx.adxt[o->n]);
            if (g_adx.stat[o->n]->task != 0) {
                task_end(g_adx.stat[o->n]->task);
                g_adx.stat[o->n]->task = 0;
                g_adx.stat[o->n]->prio = 0;
            }
            task_end(t);
        }
    }
}

TASK *task_start(void (*func)(TASK *t), const char *name, long a, long b, long c);

/* fade a sound out: a one-shot at once, an ADX player through its own task */
void sound_fade_out(unsigned char adx, unsigned char n)
{
    TASK *t;
    SNDOWNER *o;

    switch (adx) {
    case 0:
        if (n < 32) {
            sdShotSetVol(g_shots[n], 0, 500);
            if (g_shot_states[n].task != 0) {
                task_end(g_shot_states[n].task);
                g_shot_states[n].task = 0;
                g_shot_states[n].prio = 0;
            }
        }
        break;
    case 1:
        if (n < 6) {
            t = task_start(sound_fade_task, "SOUND_FADE", 57, 36, 0);
            o = t->work;
            o->cnt = 0;
            o->n = n;
        }
        break;
    }
}

/* fade the music out */
void music_fade_out(void)
{
    sound_fade_out(1, 0);
}

/* one step of fading the music out: 1 once it is silent (or had stopped) and freed */
long music_fade_step(void)
{
    long vol;
    long stat;

    if ((stat = ADXT_GetStat(*g_adx.adxt[0])) == 3) {
        vol = ADXT_GetOutVol(*g_adx.adxt[0]);
        ADXT_SetOutVol(*g_adx.adxt[0], vol - 5);
        if (vol < -800) {
            adx_repair_or_stop(*g_adx.adxt[0]);
            if (g_adx.stat[0]->task != 0) {
                task_end(g_adx.stat[0]->task);
                g_adx.stat[0]->task = 0;
                g_adx.stat[0]->prio = 0;
            }
            return 1;
        }
    } else {
        adx_repair_or_stop(*g_adx.adxt[0]);
        if (g_adx.stat[0]->task != 0) {
            task_end(g_adx.stat[0]->task);
            g_adx.stat[0]->task = 0;
            g_adx.stat[0]->prio = 0;
        }
        return 1;
    }
    return 0;
}

long gdFsOpen(char *name, void *dir);
void gdFsClose(long fh);
void ADXT_StartFname(long adxt, char *name);
float log10f(float x);

/* play a music of a table (6 bytes each: its ADX file's number, then its level at 4) */
void music_play(unsigned long id)
{
    long unused;
    unsigned char *p;
    unsigned short no;
    char name[66];
    long req;
    long vol;
    long fh;

    if (scene_has_own_music() && g_sound_volumes.b3) {
        return;
    }
    if (g_8C12B326) {
        return;
    }
    switch ((id >> 8) & 15) {
    case 0:
        p = common_sound_table();
        break;
    case 1:
        p = common_effect_table();
        break;
    case 4:
        p = stage_sound_table();
        break;
    default:
        return;
    }
    if (p == 0) {
        return;
    }
    p += (unsigned char)id * 6;
    req = id;
    no = (p[1] << 8) + p[0];
    sprintf(name, "ADX%04X.ADX", no);
    if ((fh = gdFsOpen(name, 0)) == 0) {
        return;
    }
    gdFsClose(fh);
    ADXT_StartFname(*g_adx.adxt[0], name);
    vol = log10f((float)(p[4] * (g_sound_volumes.vol_a + 144)) / 65025.0f) * 200.0f;
    ADXT_SetOutVol(*g_adx.adxt[0], vol);
    g_8C12B326 = 1;
}

/* stop the music */
void music_stop(void)
{
    adx_repair_or_stop(*g_adx.adxt[0]);
    g_8C12B326 = 0;
}

/* the sounds' variant pickers, by the sound's number (type 5) */
extern long (*g_sound_variants[])(long id, SNDFTR **p);

SNDFTR *fighter_of(long id);               /* the fighter behind an id */
short member_life(long id);
long member_task_of(long id);
void effect_code_start(long code, long a, ...);           /* send a message to the game */
unsigned char *character_table72(long act);  /* the sound tables of a fighter's voices, */
unsigned char *character_table76(long act);  /* of its effects, */
unsigned char *demo_sound_table2(void);           /* and of the demos */
char *character_table80(long act);       /* the sound banks of a fighter's voices, */
char *character_table84(long act);       /* of its effects, */
char *demo_sound_table4(void);                    /* and of the demos */
long sound_bank_send_one(char *p, unsigned char a, unsigned char b);
PORT_ONLY(void port_effect_of(long ch, long num); unsigned char *port_row_louder(unsigned char *mine, unsigned char *row, long ch);)        /* port/src/sound.c */
long sdShotResetPrm(long shot);

/* play a sound: id is its table (bits 8-11), its number in the table (bits 0-7) and how it
 * behaves (the high bits); p is the fighter it belongs to. The slot it plays in, or -1 */
char sound_play(unsigned long id, SNDFTR *p)
{
    long i;
    SNDFTR *p2;
    SNDFTR *q;
    SNDFTR *owner = 0;
    SNDOWNER *o;
    unsigned short unused0;
    unsigned char act;
    unsigned char *tbl;
    unsigned short no;
    float r;
    unsigned char lo;
    unsigned char hi;
    unsigned char slot;
    unsigned char b100;
    unsigned char b99;
    char name[64];
    unsigned char isadx = 0;
    unsigned char stage = 0;
    PORT_ONLY(unsigned char louder_row[6];)
    unsigned long req;
    unsigned long mask;
    unsigned long x16;
    long unused1;
    long vol;
    long fh;
    float pan;

    if (scene_has_own_music() && g_sound_volumes.b3) {
        return -1;
    }
    g_8C3599B8 = 0;
    p2 = p;
    g_stage_sound_region = 255;
    PORT_ONLY(if (p) { id = port_sound(id, p->chr, *(unsigned short *)((char *)p + 628)); if (id == (unsigned long)-1) { return -1; } })
    if (((id >> 8) & 15) == 5) {
        x16 = id;
        id = g_sound_variants[(unsigned char)x16](x16, &p2);
        if (id == -1) {
            return -1;
        }
    }
    switch ((id >> 8) & 15) {
    case 0:
        tbl = common_sound_table();
        break;
    case 1:
        tbl = common_effect_table();
        break;
    case 2:
        if (p2->id & 0x01E08000) {
            q = fighter_of(p2->id);
            act = q->chr;
        } else {
            act = p2->chr;
        }
        tbl = character_table72(act);
        if ((unsigned char)id == 255) {
            id &= 0xFF0FFF00;
            id |= 47;
        } else if (member_life(p2->id) < 0 && (p2->flags2 & 1)) {
            return -1;
        }
        break;
    case 3:
        if (p2->id & 0x01E08000) {
            q = fighter_of(p2->id);
            act = q->chr;
        } else {
            act = p2->chr;
        }
        tbl = character_table76(act);
        break;
    case 4:
        tbl = stage_sound_table();
        break;
    case 6:
    case 7:
        tbl = demo_sound_table2();
        break;
    default:
        return -1;
    }
    if (tbl == 0) {
        return -1;
    }
#ifdef KOFXI_PORT
    tbl += (p ? port_sound_row(id, p->chr) : (unsigned char)id) * 6;
    if (((id >> 8) & 15) == 2 || ((id >> 8) & 15) == 3) tbl = port_row_louder(louder_row, tbl, act);
#else
    tbl += (unsigned char)id * 6;
#endif
    req = id;
    no = (tbl[1] << 8) + tbl[0];
    if (((id >> 8) & 15) == 6) {
        if ((stage = stage_sound_is_own(no)) != 0) {
            owner = p;
        }
    }
    if (owner != 0) {
        if ((req & 0x10000000) && owner->b309) {
            return -1;
        }
    } else if (p2 != 0) {
        if (req & 0x08000000) {
            id &= 0xF7FFFFFF;
            p2->b1436 |= 2;
            p2->l1444 = id;
            if (p2->own_task) {
                effect_code_start(4356, p2->own_task, (unsigned short)id >> 16, (unsigned short)id);
            } else {
                effect_code_start(4356, member_task_of(p2->id), (unsigned short)id >> 16, (unsigned short)id);
            }
            return -1;
        }
        if ((req & 0x01000000) && !(p2->b1436 & 8)) {
            return -1;
        }
        if (req & 0x02000000) {
            id &= 0xFDFFFFFF;
            if (p2->own_task) {
                effect_code_start(4359, p2->own_task, (unsigned short)id >> 16, (unsigned short)id);
            } else {
                effect_code_start(4359, member_task_of(p2->id), (unsigned short)id >> 16, (unsigned short)id);
            }
            return -1;
        }
        if ((req & 0x10000000) && p2->b635) {
            return -1;
        }
    }
    mask = (req & 0xF00000) >> 20;
    if (mask) {
        r = 0.0f;
        for (i = 0; i < 4; i++) {
            if ((1 << i) & mask) {
                switch (i) {
                case 0:
                    r += rand() * (2.0f / 32768.0f);
                    break;
                case 1:
                    r += rand() * (4.0f / 32768.0f);
                    break;
                case 2:
                    r += rand() * (8.0f / 32768.0f);
                    break;
                case 3:
                    r += rand() * (16.0f / 32768.0f);
                    break;
                }
                break;
            }
        }
        if ((short)r) {
            return -1;
        }
    }
    switch (tbl[2]) {
    case 0:
        isadx = 1;
        sprintf(name, "ADX%04X.ADX", no);
        slot = tbl[5] & 31;
        if (((id >> 8) & 15) == 4) {
            slot = 0;
        } else if (((id >> 8) & 15) == 1) {
            slot = 1;
        } else {
            if (slot < 2 || slot > 5) {
                slot = 31;
            }
            if (slot == 31) {
                slot = adx_find_free(2, 6, tbl[3]);
            }
        }
        if (slot == 255) {
            return -1;
        }
        break;
    case 7:
    case 1:
        lo = 14;
        hi = 14;
        slot = tbl[5] & 31;
        switch ((tbl[5] >> 5) & 7) {
        case 0:
            hi += 5;
            break;
        case 1:
            lo += 6;
            hi += 9;
            break;
        case 2:
            lo += 10;
            hi += 13;
            break;
        default:
            hi += 5;
            break;
        }
        if (slot != 31) {
            if (slot > hi - lo) {
                slot = hi - lo;
            }
            lo += slot;
            hi = lo;
        }
        slot = shot_find_free(lo, hi + 1, tbl[3]);
        if (slot != 255) {
            b100 = 1;
            b99 = no;
        } else {
            return -1;
        }
        break;
    case 2:
        lo = 14;
        hi = 14;
        slot = tbl[5] & 31;
        switch ((tbl[5] >> 5) & 7) {
        case 0:
            hi += 5;
            break;
        case 1:
            lo += 6;
            hi += 9;
            break;
        case 2:
            lo += 10;
            hi += 13;
            break;
        default:
            hi += 5;
            break;
        }
        if (slot != 31) {
            if (slot > hi - lo) {
                slot = hi - lo;
            }
            lo += slot;
            hi = lo;
        }
        slot = shot_find_free(lo, hi + 1, tbl[3]);
        if (slot != 255) {
            b100 = 0;
            b99 = no;
        } else {
            return -1;
        }
        break;
    case 3:
        lo = ((p2->id & 12) >> 2) * 3 + 8;
        hi = ((p2->id & 12) >> 2) * 3 + 8;
        slot = tbl[5] & 31;
        switch ((tbl[5] >> 5) & 7) {
        case 0:
            lo += (p2->id & 48) >> 4;
            hi += (p2->id & 48) >> 4;
            break;
        case 1:
            lo += (p2->id & 48) >> 4;
            hi += (p2->id & 48) >> 4;
            break;
        case 2:
            lo += (p2->id & 48) >> 4;
            hi += (p2->id & 48) >> 4;
            break;
        default:
            lo += (p2->id & 48) >> 4;
            hi += (p2->id & 48) >> 4;
            break;
        }
        if (slot != 31) {
            if (slot > hi - lo) {
                slot = hi - lo;
            }
            lo += slot;
            hi = lo;
        }
        slot = shot_find_free(lo, hi + 1, tbl[3]);
        if (slot != 255) {
            if ((b100 = slot + 2) > 16) {
                return -1;
            }
            b99 = 0;
            if (!sound_bank_send_one(character_table80(act), no, b100)) {
                return -1;
            }
        } else {
            return -1;
        }
        break;
    case 4:
        lo = ((p2->id & 12) >> 2) << 2;
        hi = ((p2->id & 12) >> 2) << 2;
        slot = tbl[5] & 31;
        switch ((tbl[5] >> 5) & 7) {
        case 0:
            hi += 3;
            break;
        case 1:
            hi += 3;
            break;
        case 2:
            hi += 3;
            break;
        default:
            hi += 3;
            break;
        }
        if (slot != 31) {
            if (slot > hi - lo) {
                slot = hi - lo;
            }
            lo += slot;
            hi = lo;
        }
        slot = shot_find_free(lo, hi + 1, tbl[3]);
        if (slot != 255) {
            if ((b100 = slot + 2) > 16) {
                return -1;
            }
            b99 = 0;
            if (!sound_bank_send_one(character_table84(act), no, b100)) {
                return -1;
            }
            PORT_ONLY(port_effect_of(act, b100);)
        } else {
            return -1;
        }
        break;
    case 8:
        lo = 8;
        hi = 8;
        slot = tbl[5] & 31;
        switch ((tbl[5] >> 5) & 7) {
        case 0:
            hi += 5;
            break;
        case 1:
            hi += 5;
            break;
        case 2:
            hi += 5;
            break;
        default:
            hi += 5;
            break;
        }
        if (slot != 31) {
            if (slot > hi - lo) {
                slot = hi - lo;
            }
            lo += slot;
            hi = lo;
        }
        slot = shot_find_free(lo, hi + 1, tbl[3]);
        if (slot != 255) {
            if ((b100 = slot + 2) > 16) {
                return -1;
            }
            b99 = 0;
            if (!sound_bank_send_one(demo_sound_table4(), no, b100)) {
                return -1;
            }
        } else {
            return -1;
        }
        break;
    default:
        return -1;
    }
    if (isadx) {
        if (g_adx.stat[slot]->task != 0) {
            adx_repair_or_stop(*g_adx.adxt[slot]);
            task_end(g_adx.stat[slot]->task);
            g_adx.stat[slot]->task = 0;
            g_adx.stat[slot]->prio = 0;
        }
        if ((fh = gdFsOpen(name, 0)) == 0) {
            return -1;
        }
        gdFsClose(fh);
        ADXT_StartFname(*g_adx.adxt[slot], name);
        if (slot) {
            vol = log10f((float)(tbl[4] * (g_sound_volumes.vol_b + 144)) / 65025.0f) * 200.0f;
        } else {
            vol = log10f((float)(tbl[4] * (g_sound_volumes.vol_a + 144)) / 65025.0f) * 200.0f;
        }
        ADXT_SetOutVol(*g_adx.adxt[slot], vol);
        g_adx.stat[slot]->task = task_start(sound_task, "SOUND", 57, 36, 0);
        if (g_adx.stat[slot]->task != 0) {
            g_adx.stat[slot]->prio = tbl[3];
            o = g_adx.stat[slot]->task->work;
            if (o != 0) {
                o->obj = p2;
                o->adx = isadx;
                o->n = slot;
                o->flags = 2;
                o->flags2 = req;
                o->region0 = g_stage_sound_region;
                o->region = g_stage_sound_region;
                o->kind = stage;
                o->level = tbl[4];
                o->x28 = g_8C3599B8;
                o->cnt = 10;
                o->stopped = 0;
                if (p2 != 0) {
                    if (req & 0x20000000) {
                        o->w20 = p2->action;
                    }
                    if (req & 0x40000000) {
                        o->w20 = p2->action;
                    }
                }
            }
        } else {
            adx_repair_or_stop(*g_adx.adxt[slot]);
        }
    } else {
        if (g_shot_states[slot].task != 0) {
            sdShotStop(g_shots[slot]);
            sdShotResetPrm(g_shots[slot]);
            sdShotSetDrctLev(g_shots[slot], 0);
            sdSysHostCmdBufFlush(2);
            task_end(g_shot_states[slot].task);
            g_shot_states[slot].task = 0;
            g_shot_states[slot].prio = 0;
        }
        sdShotPlay(g_shots[slot], b100, b99, 0);
        sdShotSetPan(g_shots[slot], 0, 0);
        switch (stage) {
        case 1:
            if (p2 != 0) {
                pan = pan_of(p2);
                sdShotSetDrctLev(g_shots[slot], tbl[4] / 2 - 127);
                if (req & 0x40000000) {
                    shot_pan(pan, slot);
                }
                if (req & 0x20000000) {
                    pan = pan_volume(pan);
                    if (pan) {
                        sdShotSetVol(g_shots[slot], (long)((g_sound_volumes.vol_b + 128) * pan) - 128, 0);
                    } else {
                        sdShotSetVol(g_shots[slot], -128, 0);
                    }
                } else {
                    sdShotSetVol(g_shots[slot], g_sound_volumes.vol_b, 0);
                }
            } else {
                sdShotSetDrctLev(g_shots[slot], tbl[4] / 2 - 127);
                sdShotSetVol(g_shots[slot], g_sound_volumes.vol_b, 0);
            }
            break;
        default:
            sdShotSetDrctLev(g_shots[slot], tbl[4] / 2 - 127);
            sdShotSetVol(g_shots[slot], g_sound_volumes.vol_b, 0);
            break;
        }
        if (!(g_game_settings.flags & 16)) {
            sdShotSetPan(g_shots[slot], -127, 0);
        }
        g_shot_states[slot].task = task_start(sound_task, "SOUND", 57, 36, 0);
        if (g_shot_states[slot].task != 0) {
            g_shot_states[slot].prio = tbl[3];
            o = g_shot_states[slot].task->work;
            if (o != 0) {
                o->obj = p2;
                o->adx = isadx;
                o->n = slot;
                o->flags = 2;
                o->flags2 = req;
                o->region0 = g_stage_sound_region;
                o->region = g_stage_sound_region;
                o->kind = stage;
                o->level = tbl[4];
                o->x28 = g_8C3599B8;
                o->cnt = 10;
                o->stopped = 0;
                if (p2 != 0) {
                    switch (stage) {
                    case 1:
                        if (req & 0x20000000) {
                            o->w20 = p2->w134;
                        }
                        if (req & 0x40000000) {
                            o->w20 = p2->w134;
                        }
                        break;
                    default:
                        if (req & 0x20000000) {
                            o->w20 = p2->action;
                        }
                        if (req & 0x40000000) {
                            o->w20 = p2->action;
                        }
                        break;
                    }
                }
            }
        } else {
            sdShotStop(g_shots[slot]);
        }
    }
    return slot;
}

/* the data */
char g_8C12B324 = 0;
char g_8C12B325 = 0;
char g_8C12B326 = 0;
unsigned char g_stage_sound_region = 255;
long (*g_sound_variants[32])(long id, SNDFTR **p) = {
    sound_variant_random, sound_variant_random2, sound_variant_by_sound, sound_variant_by_sound,
    sound_variant_by_sound, sound_variant_by_state, sound_variant_by_region, sound_variant_by_region,
    sound_variant_voice_region, sound_variant_stage, sound_variant_voice_of4, sound_variant_voice_of2,
    sound_variant_hit_voice, sound_variant_owner, voice_first, voice_first,
    voice_first, voice_first, voice_first, voice_first,
    voice_first, voice_first, voice_first, voice_first,
    voice_first, voice_first, voice_first, voice_first,
    voice_first, voice_first, voice_first, voice_first
};
