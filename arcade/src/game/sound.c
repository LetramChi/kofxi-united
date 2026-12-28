/* sound.c - the sound driver, its banks, sequences and ADX streams: loading them from the disc
 * and playing them. (The sound memory and the ADX players are in sndmem.c.)
 * @base 8C09EC24 */
#include "kofxi.h"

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

/* a file being sent to the sound memory a piece at a time */
typedef struct {
    long fh;                    /* 0: the file */
    long blk;                   /* 4: the sound library's block */
    void *buf;                  /* 8: where each piece is read */
    long size;                  /* 12: a piece's size, in bytes */
} SDSTREAM;
typedef struct {
    SDSTREAM mlt;               /* the multi-unit file */
    SDSTREAM bank;              /* a bank */
    long kind;                  /* 32: the bank's kind */
    long num;                   /* 36: and number */
} SDLOAD;

long sound_streams_clear(void);

/* the file's variables, in the order they have in RAM (8C27D3B0-8C27D3F0) */
SDLOAD g_sound_streams;
unsigned char g_8C27D3D8[24];           /* nothing refers to it */

void sound_driver_init(void)
{
    long blk;
    void *drv;
    long unused;
    long unused2;
    long size;
    long unused3;

    blk = 0;
    unused2 = 0;
    size = 0;
    sdLibInit(0, 0, 0);
    drv = file_read_gd("manatee.drv", 0);
    sdMemBlkCreate(&blk);
    sdMemBlkSetPrm(blk, drv, size, -1, 0);
    sdDrvInit(blk);
    sdMemBlkDestroy(blk);
    syFree(drv);
    sdMemBlkSetTransferMode(1);
    ADXT_Init();
    ADXT_EntryErrFunc(adx_error, 0);
    sound_streams_clear();
}

void sound_driver_exit(void)
{
    ADXT_Finish();
    sdSysFinish();
}

long sound_streams_clear(void)
{
    long r;

    r = 1;
    syMemSet(&g_sound_streams, 255, 40);
    g_sound_streams.mlt.fh = 0;
    g_sound_streams.bank.fh = 0;
    sdMemBlkCreate(&g_sound_streams.mlt.blk);
    sdMemBlkCreate(&g_sound_streams.bank.blk);
    g_sound_streams.mlt.buf = 0;
    g_sound_streams.mlt.size = 0;
    g_sound_streams.bank.buf = 0;
    g_sound_streams.bank.size = 0;
    return r;
}

void stream_close(SDSTREAM *s)
{
    if (s->fh) {
        gdFsClose(s->fh);
        s->fh = 0;
    }
}

/* send the multi-unit file to the sound memory, a piece of the buffer at a time */
long sound_multi_send(char *name, void *buf, long size)
{
    long filesize;
    long total;
    long chunk;
    long nsct;
    long done;
    long rd;
    long stat;

    if (g_sound_streams.mlt.fh) {
        stream_close(&g_sound_streams.mlt);
        return -1;
    }
    if (g_sound_streams.mlt.blk == 0) {
        stream_close(&g_sound_streams.mlt);
        return -1;
    }
    nsct = (size + 2047) >> 11;
    chunk = nsct << 11;
    g_sound_streams.mlt.buf = buf;
    g_sound_streams.mlt.size = chunk;
    g_sound_streams.mlt.fh = gdFsOpen(name, 0);
    if (g_sound_streams.mlt.fh == 0) {
        stream_close(&g_sound_streams.mlt);
        return -1;
    }
    gdFsGetFileSize(g_sound_streams.mlt.fh, &filesize);
    total = (filesize + 2047) >> 11;
    sdMemBlkSetPrm(g_sound_streams.mlt.blk, g_sound_streams.mlt.buf, g_sound_streams.mlt.size, -1, 0);
    for (done = 0; done < total; done += nsct) {
        rd = gdFsRead(g_sound_streams.mlt.fh, nsct, g_sound_streams.mlt.buf);
        if (sdMltDownloadEx(g_sound_streams.mlt.blk)) {
            stream_close(&g_sound_streams.mlt);
            return -1;
        }
        do {
            if (sdMemBlkGetStat(g_sound_streams.mlt.blk, &stat)) {
                stream_close(&g_sound_streams.mlt);
                return -1;
            }
        } while (stat != 1);
    }
    stream_close(&g_sound_streams.mlt);
    return filesize;
}

/* the same for a bank */
long sound_bank_send(char *name, long kind, long num, void *buf, long size)
{
    long filesize;
    long total;
    long chunk;
    long nsct;
    long done;
    long rd;
    long r;

    if (g_sound_streams.bank.fh) {
        stream_close(&g_sound_streams.bank);
        return -1;
    }
    if (g_sound_streams.bank.blk == 0) {
        stream_close(&g_sound_streams.bank);
        return -1;
    }
    nsct = (size + 2047) >> 11;
    chunk = nsct << 11;
    g_sound_streams.bank.buf = buf;
    g_sound_streams.bank.size = chunk;
    g_sound_streams.kind = kind;
    g_sound_streams.num = num;
    g_sound_streams.bank.fh = gdFsOpen(name, 0);
    if (g_sound_streams.bank.fh == 0) {
        stream_close(&g_sound_streams.bank);
        return -1;
    }
    gdFsGetFileSize(g_sound_streams.bank.fh, &filesize);
    total = (filesize + 2047) >> 11;
    if (sdMemBlkSetPrm(g_sound_streams.bank.blk, g_sound_streams.bank.buf, g_sound_streams.bank.size, -1, 0)) {
        stream_close(&g_sound_streams.bank);
        return -1;
    }
    for (done = 0; done < total; done += nsct) {
        rd = gdFsRead(g_sound_streams.bank.fh, nsct, g_sound_streams.bank.buf);
        if (r = sdBankDownloadEx(g_sound_streams.bank.blk, g_sound_streams.kind, g_sound_streams.num)) {
            stream_close(&g_sound_streams.bank);
            return -1;
        }
    }
    stream_close(&g_sound_streams.bank);
    return filesize;
}

void *syMalloc(unsigned long size);
void syMemCopy(void *d, void *s, unsigned long n);
long sdBankDownloadSetDivSz(long size);
char *strcpy(char *d, const char *s);
long strncmp(const char *a, const char *b, unsigned long n);

/* send one bank of a file of banks to the sound memory, as a file of its own */
long sound_bank_send_one(char *p, unsigned char a, char b)
{
    unsigned long off0;
    unsigned long base;
    char i;
    char found;
    unsigned long len;
    long offx;
    unsigned long v;
    long total;
    unsigned long count;
    unsigned short hi;
    unsigned short lo;
    long r;
    unsigned short *hdr;
    unsigned long size;
    long blk;
    char *buf;

    i = 0;
    found = 0;
    len = 0;
    blk = 0;
    buf = 0;
    if (p == 0 || strncmp(p, "SOSB", 4)) {
        return 0;
    }
    total = *(long *)(p + 8);
    count = *(long *)(p + 12);
    if (a >= count) {
        return 0;
    }
    off0 = *(long *)(a * 4 + p + 16);
    hi = *(unsigned short *)(off0 + p + 4);
    lo = *(unsigned short *)(off0 + p + 6);
    base = (((hi & 0xFF) << 16) + lo) & 0xFFFFFF;
    while (len == 0) {
        if (a != 0 && found == 0) {
            offx = *(long *)(a * 4 + p + 12);
            hi = *(unsigned short *)(offx + p + 4);
            lo = *(unsigned short *)(offx + p + 6);
            v = (((hi & 0xFF) << 16) + lo) & 0xFFFFFF;
            if (v >= base) {
                for (i = 0; i < count - 1; i++) {
                    v = *(long *)(i * 4 + p + 16);
                    hi = *(unsigned short *)(v + p + 4);
                    lo = *(unsigned short *)(v + p + 6);
                    if (base == ((((hi & 0xFF) << 16) + lo) & 0xFFFFFF)) {
                        i = i - a;
                        break;
                    }
                }
            }
            found = 1;
        }
        if (a + i < count - 1) {
            offx = *(long *)(a * 4 + i * 4 + p + 20);
            hi = *(unsigned short *)(offx + p + 4);
            lo = *(unsigned short *)(offx + p + 6);
            v = (((hi & 0xFF) << 16) + lo) & 0xFFFFFF;
            if (v > base) {
                len = v - base;
            }
        } else {
            len = total - base - 4;
        }
        i++;
    }
    size = len + 88;
    buf = syMalloc(size);
    if (buf == 0) {
        return 0;
    }
    sdMemBlkCreate(&blk);
    if (blk == 0) {
        syFree(buf);
        return 0;
    }
    if (sdMemBlkSetPrm(blk, buf, ((size + 2047) >> 11) << 11, -1, 0)) {
        sdMemBlkDestroy(blk);
        syFree(buf);
        return 0;
    }
    strcpy(buf, "SOSB");
    ((long *)buf)[1] = 2;
    ((long *)buf)[2] = size;
    ((long *)buf)[3] = 1;
    ((long *)buf)[4] = 20;
    syMemCopy(buf + 20, off0 + p, 64);
    syMemCopy(buf + 84, p + base, len);
    hdr = (unsigned short *)(buf + 24);
    hi = *hdr;
    *hdr = hi & 0xFF00;
    hdr[1] = 84;
    strcpy(buf + size - 4, "ENDB");
    sdBankDownloadSetDivSz(0x200000);
    if (r = sdBankDownloadEx(blk, 0x42534F53, b)) {
        sdMemBlkDestroy(blk);
        syFree(buf);
        return 0;
    }
    sdMemBlkDestroy(blk);
    syFree(buf);
    return 1;
}

long sound_bank_load(char *name, long kind, long num)
{
    long r;
    void *buf;

    buf = 0;
    buf = syMalloc(0x8000);
    sdBankDownloadSetDivSz(2048);
    r = sound_bank_send(name, kind, num, buf, 0x8000);
    syFree(buf);
    return r;
}

long sound_multi_load(char *name)
{
    long r;
    void *buf;

    buf = 0;
    buf = syMalloc(0x8000);
    sdBankDownloadSetDivSz(2048);
    r = sound_multi_send(name, buf, 0x8000);
    syFree(buf);
    return r;
}

long sdSndMemBlockFree(long kind, long n);

#define SD_BDMS 0x42444D53
#define SD_BSMS 0x42534D53
#define SD_BPMS 0x42504D53
#define SD_BSOS 0x42534F53
#define SD_RSPS 0x52535053
#define SD_BOFS 0x424F4653
#define SD_BPFS 0x42504653
#define SD_WPFS 0x57504653

