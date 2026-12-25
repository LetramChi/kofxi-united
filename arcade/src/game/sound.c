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
void *f_8C0A9910(char *name, long a);      /* read a whole file */
void f_8C09FBB8(void *obj, char *msg);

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

long f_8C09ECEC(void);

/* the file's variables, in the order they have in RAM (8C27D3B0-8C27D3F0) */
SDLOAD g_8C27D3B0;
unsigned char g_8C27D3D8[24];           /* nothing refers to it */

void f_8C09EC24(void)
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
    drv = f_8C0A9910("manatee.drv", 0);
    sdMemBlkCreate(&blk);
    sdMemBlkSetPrm(blk, drv, size, -1, 0);
    sdDrvInit(blk);
    sdMemBlkDestroy(blk);
    syFree(drv);
    sdMemBlkSetTransferMode(1);
    ADXT_Init();
    ADXT_EntryErrFunc(f_8C09FBB8, 0);
    f_8C09ECEC();
}

void f_8C09ECD8(void)
{
    ADXT_Finish();
    sdSysFinish();
}

long f_8C09ECEC(void)
{
    long r;

    r = 1;
    syMemSet(&g_8C27D3B0, 255, 40);
    g_8C27D3B0.mlt.fh = 0;
    g_8C27D3B0.bank.fh = 0;
    sdMemBlkCreate(&g_8C27D3B0.mlt.blk);
    sdMemBlkCreate(&g_8C27D3B0.bank.blk);
    g_8C27D3B0.mlt.buf = 0;
    g_8C27D3B0.mlt.size = 0;
    g_8C27D3B0.bank.buf = 0;
    g_8C27D3B0.bank.size = 0;
    return r;
}

void f_8C09ED78(SDSTREAM *s)
{
    if (s->fh) {
        gdFsClose(s->fh);
        s->fh = 0;
    }
}

/* send the multi-unit file to the sound memory, a piece of the buffer at a time */
long f_8C09EDA4(char *name, void *buf, long size)
{
    long filesize;
    long total;
    long chunk;
    long nsct;
    long done;
    long rd;
    long stat;

    if (g_8C27D3B0.mlt.fh) {
        f_8C09ED78(&g_8C27D3B0.mlt);
        return -1;
    }
    if (g_8C27D3B0.mlt.blk == 0) {
        f_8C09ED78(&g_8C27D3B0.mlt);
        return -1;
    }
    nsct = (size + 2047) >> 11;
    chunk = nsct << 11;
    g_8C27D3B0.mlt.buf = buf;
    g_8C27D3B0.mlt.size = chunk;
    g_8C27D3B0.mlt.fh = gdFsOpen(name, 0);
    if (g_8C27D3B0.mlt.fh == 0) {
        f_8C09ED78(&g_8C27D3B0.mlt);
        return -1;
    }
    gdFsGetFileSize(g_8C27D3B0.mlt.fh, &filesize);
    total = (filesize + 2047) >> 11;
    sdMemBlkSetPrm(g_8C27D3B0.mlt.blk, g_8C27D3B0.mlt.buf, g_8C27D3B0.mlt.size, -1, 0);
    for (done = 0; done < total; done += nsct) {
        rd = gdFsRead(g_8C27D3B0.mlt.fh, nsct, g_8C27D3B0.mlt.buf);
        if (sdMltDownloadEx(g_8C27D3B0.mlt.blk)) {
            f_8C09ED78(&g_8C27D3B0.mlt);
            return -1;
        }
        do {
            if (sdMemBlkGetStat(g_8C27D3B0.mlt.blk, &stat)) {
                f_8C09ED78(&g_8C27D3B0.mlt);
                return -1;
            }
        } while (stat != 1);
    }
    f_8C09ED78(&g_8C27D3B0.mlt);
    return filesize;
}

/* the same for a bank */
long f_8C09EF20(char *name, long kind, long num, void *buf, long size)
{
    long filesize;
    long total;
    long chunk;
    long nsct;
    long done;
    long rd;
    long r;

    if (g_8C27D3B0.bank.fh) {
        f_8C09ED78(&g_8C27D3B0.bank);
        return -1;
    }
    if (g_8C27D3B0.bank.blk == 0) {
        f_8C09ED78(&g_8C27D3B0.bank);
        return -1;
    }
    nsct = (size + 2047) >> 11;
    chunk = nsct << 11;
    g_8C27D3B0.bank.buf = buf;
    g_8C27D3B0.bank.size = chunk;
    g_8C27D3B0.kind = kind;
    g_8C27D3B0.num = num;
    g_8C27D3B0.bank.fh = gdFsOpen(name, 0);
    if (g_8C27D3B0.bank.fh == 0) {
        f_8C09ED78(&g_8C27D3B0.bank);
        return -1;
    }
    gdFsGetFileSize(g_8C27D3B0.bank.fh, &filesize);
    total = (filesize + 2047) >> 11;
    if (sdMemBlkSetPrm(g_8C27D3B0.bank.blk, g_8C27D3B0.bank.buf, g_8C27D3B0.bank.size, -1, 0)) {
        f_8C09ED78(&g_8C27D3B0.bank);
        return -1;
    }
    for (done = 0; done < total; done += nsct) {
        rd = gdFsRead(g_8C27D3B0.bank.fh, nsct, g_8C27D3B0.bank.buf);
        if (r = sdBankDownloadEx(g_8C27D3B0.bank.blk, g_8C27D3B0.kind, g_8C27D3B0.num)) {
            f_8C09ED78(&g_8C27D3B0.bank);
            return -1;
        }
    }
    f_8C09ED78(&g_8C27D3B0.bank);
    return filesize;
}

void *syMalloc(unsigned long size);
void syMemCopy(void *d, void *s, unsigned long n);
long sdBankDownloadSetDivSz(long size);
char *strcpy(char *d, const char *s);
long strncmp(const char *a, const char *b, unsigned long n);

/* send one bank of a file of banks to the sound memory, as a file of its own */
long f_8C09F0AC(char *p, unsigned char a, char b)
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

long f_8C09F448(char *name, long kind, long num)
{
    long r;
    void *buf;

    buf = 0;
    buf = syMalloc(0x8000);
    sdBankDownloadSetDivSz(2048);
    r = f_8C09EF20(name, kind, num, buf, 0x8000);
    syFree(buf);
    return r;
}

long f_8C09F4A8(char *name)
{
    long r;
    void *buf;

    buf = 0;
    buf = syMalloc(0x8000);
    sdBankDownloadSetDivSz(2048);
    r = f_8C09EDA4(name, buf, 0x8000);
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

