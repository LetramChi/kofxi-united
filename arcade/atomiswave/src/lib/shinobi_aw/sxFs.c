/*
 * sxFs - the file system of the cartridge ("G1ROM FILESYSTEM"): the directory and the files
 * are read from the cartridge ROM over the G1 bus by DMA, queued and run from a vertical-blank
 * chain handler. gdFsDmy turns the gdFs calls into these.
 *
 * Matches KOF XI (0x8C03E410). Every name here is ours but those of the Shinobi and C library
 * routines it calls; sxSysLock and sxSysUnlock are the names the sx_ sources give the two
 * routines the board library calls.
 */
#pragma section SG

typedef unsigned char  Uint8;
typedef signed short   Sint16;
typedef unsigned short Uint16;
typedef unsigned long  Uint32;
typedef signed long    Sint32;

#include <machine.h>

void *memset(void *s, int c, Uint32 n);
void *memcpy(void *d, const void *s, Uint32 n);
char *strcpy(char *d, const char *s);
Uint32 strlen(const char *s);
int strncmp(const char *a, const char *b, Uint32 n);
Uint32 syTmrGetCount(void);
Uint32 syTmrDiffCount(Uint32 a, Uint32 b);
Uint32 syTmrCountToMicro(Uint32 count);
void syCacheOCBI(void *addr, Uint32 size);
void syCacheOCBP(void *addr, Uint32 size);
void *syChainAddHandler(Sint32 id, void (*func)(void), Uint32 pri, void *arg);
void syChainDeleteHandler(void *handle);

#define SXFS_MAGIC      0x12345678
#define SXFS_MAX_REQ    8

#define G1_ROM_PROTECT  (*(volatile Uint32 *)0xA05F74B8)
#define G1_ROM_TIMING0  (*(volatile Uint32 *)0xA05F7490)
#define G1_ROM_TIMING1  (*(volatile Uint32 *)0xA05F7494)
#define G1_ROM_TIMING2  (*(volatile Uint32 *)0xA05F74A0)
#define G1_ROM_CTRL0    (*(volatile Uint16 *)0xA05F7000)
#define G1_ROM_CTRL1    (*(volatile Uint16 *)0xA05F7004)
#define G1_ROM_SECTOR   (*(volatile Uint16 *)0xA05F700C)
#define G1_ROM_AREA     (*(volatile Uint16 *)0xA05F7010)
#define G1_ROM_ADDRL    (*(volatile Uint16 *)0xA05F7014)
#define G1_ROM_ADDRH    (*(volatile Uint16 *)0xA05F7018)
#define G1_ROM_BANK     (*(volatile Uint16 *)0xA05F7080)
#define G1_DMA_ADDR     (*(volatile Uint32 *)0xA05F7404)
#define G1_DMA_SIZE     (*(volatile Uint32 *)0xA05F7408)
#define G1_DMA_DIR      (*(volatile Uint32 *)0xA05F740C)
#define G1_DMA_ENABLE   (*(volatile Uint32 *)0xA05F7414)
#define G1_DMA_START    (*(volatile Uint32 *)0xA05F7418)

/* an open file: 64 bytes */
typedef struct {
    Sint32 used;
    Sint32 open;            /* 1 once the file is found */
    Sint32 stop;            /* set by sxFsStopRead */
    Sint32 stat;            /* 0 done, -1 busy, below -1 an error */
    Sint32 sct;             /* the directory entry it was found in, -1 if opened by place */
    Sint32 fad;
    Uint32 size;
    Uint32 pos;
    Uint8  ent[8];          /* the first bytes of the directory entry */
    Sint32 unk_28[6];
} SXFS_FILE;

/* the header of the directory area (block 0, and block 3 for the ROM size) */
typedef struct {
    char   id[8];
    Uint32 romsize;
    Sint32 unk_0c;
    Sint32 dirnum;
} SXFS_HEAD;

/* a queued request: 0x118 bytes */
typedef struct {
    Sint32  type;           /* 1 open by name, 2 read through the buffer, 4 read straight */
    Sint32  fd;
    Sint32  state;
    Sint32  size;
    void   *buf;
    Sint32 *ofs;
    char    name[256];
} SXFS_REQ;

/* two tables no routine here reads: kept as they are */


static const char *const sxFsVer = "\nsxFs Ver 1.10 Build:Apr 21 2005 13:53:44\n";

/* the cartridge areas: kind, then base address */
static const Uint32 sxFsArea[13][2] = {
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { 1, 0x08000000 }, { 1, 0x08000000 }, { 1, 0x08000000 },
    { 2, 0x0E000000 }, { 2, 0x0E000000 }, { 2, 0x0E000000 },
    { 3, 0x14000000 }, { 3, 0x14000000 }, { 3, 0x14000000 },
};

static Uint32 sxFsMagic = 0;
static Sint32 sxFsBusy = 0;
static Uint32 sxFsDmaLast = 0;     /* the size of the last DMA, for the wait before the next */

static Uint32 sxFsRomSize;          /* from the header: where the cartridge's own files start */
static Uint32 sxFsRomBanks;
static Sint32 sxFsMaxOpen;
static SXFS_HEAD *sxFsHead;         /* the work area: the sector buffer */
static Sint16 sxFsBank;             /* the DMA mode last set */
static Sint32 sxFsDirNum;
SXFS_FILE    *sxFsFile;
static void  *sxFsChain;
static Sint32 sxFsDma;              /* a DMA is running */
static Sint32 sxFsLock;             /* the board library holds the bus */
static Sint32 sxFsDirNum2;
static Sint32 sxFsReqNum;
static SXFS_REQ sxFsReq[SXFS_MAX_REQ];
static Uint32 sxFsOpenPos;
static Uint32 sxFsOpenStart;
static Uint32 sxFsOpenChunk;
static Uint32 sxFsOpenLeft;
static char   sxFsOpenName[48];
static Uint32 sxFsReadStart;
static Sint32 sxFsReadSkip;
static Sint32 sxFsReadLen;
static Uint32 sxFsDmaStart;
static Sint32 sxFsUnusedA70;
static Sint32 sxFsDmaLen;

void sxFsExecServer(void);
Sint32 sxFsReqRead(Sint32 fd, void *buf, Sint32 size, Sint32 *ofs);
Sint32 sxFsStrncmp(const char *a, const char *b, Sint32 n);
static Sint32 sxFsSetImask(Sint32 mask);
static Sint32 sxFsDmaRead(void *buf, Sint32 sct, Sint32 nsct);
static Sint32 sxFsDmaRead2(void *buf, Sint32 sct, Uint32 rom, Uint32 size, Sint16 bank);
static void sxFsDmaStop(void);
static Sint32 sxFsDmaEnd(void);
static Sint32 sxFsAllocFile(void);
static Sint32 sxFsDoOpen(SXFS_REQ *req);
static Sint32 sxFsDoRead(SXFS_REQ *req);
static Sint32 sxFsDoReadDma(SXFS_REQ *req);
static void sxFsDmaSetup(Sint16 bank);

Sint32 sxFsInit(Sint32 max_open, void *work)
{
    Uint32 start;
    Uint32 now;
    Uint32 diff;

    if (sxFsMagic == SXFS_MAGIC) {
        return 0;
    }
    if (work == 0) {
        return -10;
    }
    if ((Uint32)work & 31) {
        return -3;
    }
    G1_ROM_PROTECT = 0x8843007F;
    G1_ROM_TIMING0 = 0x0A32;
    G1_ROM_TIMING1 = 0x0A32;
    G1_ROM_TIMING2 = 0x600A;
    sxFsDmaSetup(0);
    sxFsDma = 0;
    sxFsLock = 0;
    sxFsReqNum = 0;
    memset(sxFsReq, 0, sizeof(sxFsReq));
    sxFsDirNum = 0;
    sxFsMaxOpen = max_open;
    sxFsHead = work;
    sxFsFile = (SXFS_FILE *)((Uint32)work + 0x8000);
    memset(sxFsFile, 0, (sxFsMaxOpen + 1) * sizeof(SXFS_FILE));
    sxFsDmaRead(sxFsHead, 0, 1);
    start = syTmrGetCount();
    while (sxFsDmaEnd() == 0) {
        now = syTmrGetCount();
        diff = syTmrCountToMicro(syTmrDiffCount(start, now));
        if (diff > 0x1900) {
            sxFsDmaStop();
            return -4;
        }
    }
    if (strncmp(sxFsHead->id, "G1ROM FILESYSTEM", 16)) {
        return -5;
    }
    sxFsDirNum = sxFsHead->dirnum;
    sxFsDirNum2 = sxFsHead->dirnum;
    sxFsDmaRead(sxFsHead, 3, 1);
    start = syTmrGetCount();
    while (sxFsDmaEnd() == 0) {
        now = syTmrGetCount();
        diff = syTmrCountToMicro(syTmrDiffCount(start, now));
        if (diff > 0x1900) {
            sxFsDmaStop();
            return -4;
        }
    }
    sxFsRomSize = sxFsHead->romsize;
    sxFsRomBanks = sxFsRomSize / 0x06000000;
    sxFsChain = syChainAddHandler(0x900, sxFsExecServer, 80, 0);
    sxFsMagic = SXFS_MAGIC;
    return 0;
}

void sxFsFinish(void)
{
    sxFsDmaStop();
    syChainDeleteHandler(sxFsChain);
    G1_ROM_PROTECT = 0x88437F00;
    sxFsMagic = 0;
}

void sxFsExecServer(void)
{
    Sint32 i;
    Sint32 done = 0;

    if (sxFsBusy) {
        return;
    }
    sxFsBusy = 1;
    if (sxFsReqNum > 0) {
        switch (sxFsReq[0].type) {
        case 1:
            if (sxFsDoOpen(&sxFsReq[0])) {
                done = 1;
            }
            break;
        case 2:
            if (sxFsDoRead(&sxFsReq[0])) {
                done = 1;
            }
            break;
        case 4:
            if (sxFsDoReadDma(&sxFsReq[0])) {
                done = 1;
            }
            break;
        default:
            break;
        }
        if (done) {
            for (i = 0; i < sxFsReqNum - 1; i++) {
                memcpy(&sxFsReq[i], &sxFsReq[i + 1], sizeof(SXFS_REQ));
            }
            memset(&sxFsReq[sxFsReqNum], 0, sizeof(SXFS_REQ));
            sxFsReqNum--;
        }
    }
    sxFsBusy = 0;
}

/* open a file by its name: the search runs from the server */
Sint32 sxFsOpenFile(const char *name)
{
    Sint32 imask;
    Sint32 fd;

    if ((fd = sxFsAllocFile()) < 0) {
        return fd;
    }
    if (sxFsReqNum >= SXFS_MAX_REQ) {
        return -9;
    }
    imask = sxFsSetImask(15);
    sxFsFile[fd].stat = -1;
    sxFsFile[fd].pos = 0;
    sxFsFile[fd].open = 0;
    sxFsFile[fd].fad = 0;
    strcpy(sxFsReq[sxFsReqNum].name, name);
    sxFsReq[sxFsReqNum].type = 1;
    sxFsReq[sxFsReqNum].fd = fd + 1;
    sxFsReq[sxFsReqNum].state = 0;
    sxFsReqNum++;
    sxFsSetImask(imask);
    return fd + 1;
}

/* open the file at a known place */
Sint32 sxFsOpen(Sint32 fad, Sint32 size)
{
    Sint32 fd;

    if ((fd = sxFsAllocFile()) < 0) {
        return fd;
    }
    sxFsFile[fd].stat = 0;
    sxFsFile[fd].pos = 0;
    sxFsFile[fd].fad = fad;
    sxFsFile[fd].sct = -1;
    sxFsFile[fd].size = size;
    sxFsFile[fd].open = 1;
    return fd + 1;
}

void sxFsClose(Sint32 fd)
{
    memset(&sxFsFile[fd - 1], 0, sizeof(SXFS_FILE));
}

Sint32 sxFsGetStat(Sint32 fd)
{
    Sint32 stat;

    if ((Uint32)fd > sxFsMaxOpen + 1 || sxFsFile[fd - 1].used == 0) {
        return -8;
    }
    stat = sxFsFile[fd - 1].stat;
    if (stat < 0 && stat != -1 && sxFsFile[fd - 1].open == 0) {
        memset(&sxFsFile[fd - 1], 0, sizeof(SXFS_FILE));
    }
    if (fd == sxFsMaxOpen + 1 && stat != -1) {
        memset(&sxFsFile[fd - 1], 0, sizeof(SXFS_FILE));
    }
    return stat;
}

Sint32 sxFsRead(Sint32 fd, void *buf, Sint32 size, Sint32 *ofs)
{
    Sint32 imask;

    if (sxFsFile[fd - 1].used == 0) {
        return -8;
    }
    if (sxFsFile[fd - 1].open == 0) {
        return -8;
    }
    if (buf == 0 || ofs == 0) {
        return -10;
    }
    if (size <= 0) {
        sxFsFile[fd - 1].stat = 0;
        return 0;
    }
    if (sxFsReqNum >= SXFS_MAX_REQ) {
        return -9;
    }
    if (((Uint32)buf & 31) == 0 && (size & 31) == 0) {
        return sxFsReqRead(fd, buf, size, ofs);
    }
    syCacheOCBP((void *)((Uint32)buf & ~31), (size + 63) & ~31);
    imask = sxFsSetImask(15);
    sxFsFile[fd - 1].stat = -1;
    sxFsReq[sxFsReqNum].type = 2;
    sxFsReq[sxFsReqNum].fd = fd;
    sxFsReq[sxFsReqNum].state = 0;
    sxFsReq[sxFsReqNum].size = size;
    sxFsReq[sxFsReqNum].buf = buf;
    sxFsReq[sxFsReqNum].ofs = ofs;
    *sxFsReq[sxFsReqNum].ofs = 0;
    sxFsReqNum++;
    sxFsSetImask(imask);
    return -1;
}

Sint32 sxFsReqRead(Sint32 fd, void *buf, Sint32 size, Sint32 *ofs)
{
    Sint32 imask;

    if (sxFsFile[fd - 1].used == 0) {
        return -8;
    }
    if (sxFsFile[fd - 1].open == 0) {
        return -8;
    }
    if (buf == 0 || ofs == 0) {
        return -10;
    }
    if (size <= 0) {
        sxFsFile[fd - 1].stat = 0;
        return 0;
    }
    if (sxFsReqNum >= SXFS_MAX_REQ) {
        return -9;
    }
    imask = sxFsSetImask(15);
    sxFsFile[fd - 1].stat = -1;
    sxFsReq[sxFsReqNum].type = 4;
    sxFsReq[sxFsReqNum].fd = fd;
    sxFsReq[sxFsReqNum].state = 0;
    sxFsReq[sxFsReqNum].size = size;
    sxFsReq[sxFsReqNum].buf = buf;
    sxFsReq[sxFsReqNum].ofs = ofs;
    *sxFsReq[sxFsReqNum].ofs = 0;
    sxFsReqNum++;
    sxFsSetImask(imask);
    return -1;
}

Sint32 sxFsStopRead(Sint32 fd)
{
    if (sxFsFile[fd - 1].used == 0) {
        return -8;
    }
    if (sxFsFile[fd - 1].open == 0) {
        return -8;
    }
    sxFsFile[fd - 1].stop = 1;
    return 0;
}

Sint32 sxFsSeek(Sint32 fd, Sint32 ofs, Sint32 type)
{
    Uint32 pos;

    if (sxFsFile[fd - 1].used == 0) {
        return -8;
    }
    if (sxFsFile[fd - 1].open == 0) {
        return -8;
    }
    switch (type) {
    case 0:
        pos = ofs;
        break;
    case 1:
        pos = sxFsFile[fd - 1].pos + ofs;
        break;
    case 2:
        pos = sxFsFile[fd - 1].size - ofs;
        break;
    }
    if (pos > sxFsFile[fd - 1].size) {
        sxFsFile[fd - 1].stat = -11;
        return -11;
    }
    sxFsFile[fd - 1].pos = pos;
    return 0;
}

Sint32 sxFsGetFileSize(Sint32 fd)
{
    if (sxFsFile[fd - 1].used == 0) {
        return -8;
    }
    if (sxFsFile[fd - 1].open == 0) {
        return -8;
    }
    return sxFsFile[fd - 1].size;
}

/* read nsct 64-byte blocks of the directory, waiting for the DMA */
Sint32 sxFsReadDir(Sint32 sct, void *buf, Sint32 nsct)
{
    Uint32 start;
    Uint32 now;
    Uint32 diff;

    if (buf == 0 || nsct <= 0) {
        return -10;
    }
    sxFsDmaRead(buf, sct, nsct);
    start = syTmrGetCount();
    while (sxFsDmaEnd() == 0) {
        now = syTmrGetCount();
        diff = syTmrCountToMicro(syTmrDiffCount(start, now));
        if (diff > nsct * 0x1900) {
            sxFsDmaStop();
            return -4;
        }
    }
    return 0;
}

Sint32 sxFsGetDirNum(void)
{
    return sxFsDirNum;
}

/* the board library takes the G1 bus (sx_Sram, sx_FlashRom) while no DMA runs */
Sint32 sxSysLock(void)
{
    Sint32 imask;

    imask = sxFsSetImask(15);
    if (sxFsDma) {
        sxFsSetImask(imask);
        return 0;
    }
    sxFsLock = 1;
    sxFsSetImask(imask);
    return 1;
}

void sxSysUnlock(void)
{
    sxFsLock = 0;
}

/* compare n characters, ignoring case */
Sint32 sxFsStrncmp(const char *a, const char *b, Sint32 n)
{
    Sint32 i = 0;
    char ca;
    char cb;

    do {
        ca = a[i];
        cb = b[i];
        if (ca == 0 || cb == 0) {
            if (ca != cb) {
                return -1;
            }
            return 0;
        }
        if (ca >= 'a' && ca <= 'z') {
            ca -= 32;
        }
        if (cb >= 'a' && cb <= 'z') {
            cb -= 32;
        }
        if (ca != cb) {
            return -1;
        }
        i++;
    } while (--n > 0);
    return 0;
}

static Sint32 sxFsSetImask(Sint32 mask)
{
    Sint32 old;

    old = get_imask();
    set_imask(mask);
    return old;
}

/* read nsct 64-byte blocks from block sct of the directory area */
static Sint32 sxFsDmaRead(void *buf, Sint32 sct, Sint32 nsct)
{
    if (sxFsDma || sxFsLock) {
        return -1;
    }
    if (nsct == 0) {
        return 0;
    }
    if ((Uint32)buf & 31) {
        return -3;
    }
    if (((Uint32)buf & 0xE0000000) != 0xA0000000 && ((Uint32)buf & 0xE0000000) != 0xE0000000) {
        syCacheOCBI(buf, nsct * 64);
    }
    sxFsDma = 1;
    sxFsDmaSetup(0);
    G1_ROM_SECTOR = sct;
    G1_DMA_ADDR = (Uint32)buf & 0x1FFFFFE0;
    G1_DMA_SIZE = nsct * 64;
    G1_DMA_DIR = 1;
    G1_DMA_ENABLE = 1;
    G1_DMA_START = 1;
    return 0;
}

/* read size bytes at rom of the given area */
static Sint32 sxFsDmaRead2(void *buf, Sint32 sct, Uint32 rom, Uint32 size, Sint16 bank)
{
    Sint32 n;
    Sint32 i;

    if (sxFsDma || sxFsLock) {
        return -1;
    }
    if (((Uint32)buf & 31) || (size & 31)) {
        return -3;
    }
    if (((Uint32)buf & 0xE0000000) != 0xA0000000 && ((Uint32)buf & 0xE0000000) != 0xE0000000) {
        syCacheOCBI(buf, size);
    }
    if (sxFsDmaLast < 0x1A5) {
        for (n = 0x1A5 - sxFsDmaLast; n > 0; n--) {
            for (i = 0; i < 36; i++) {
            }
        }
    }
    sxFsDmaLast = size;
    sxFsDma = 1;
    if (sxFsBank != bank) {
        sxFsDmaSetup(bank);
    }
    G1_ROM_AREA = sct;
    G1_ROM_ADDRL = rom >> 1;
    G1_ROM_ADDRH = rom >> 17;
    G1_DMA_ADDR = (Uint32)buf & 0x1FFFFFE0;
    G1_DMA_SIZE = size;
    G1_DMA_DIR = 1;
    G1_DMA_ENABLE = 1;
    G1_DMA_START = 1;
    return 0;
}

static void sxFsDmaStop(void)
{
    G1_DMA_ENABLE = 0;
    sxFsDma = 0;
}

static Sint32 sxFsDmaEnd(void)
{
    if (G1_DMA_START & 1) {
        return 0;
    }
    G1_DMA_ENABLE = 0;
    sxFsDma = 0;
    return 1;
}

static Sint32 sxFsAllocFile(void)
{
    Uint32 i;

    for (i = 0; i < sxFsMaxOpen; i++) {
        if (sxFsFile[i].used == 0) {
            sxFsFile[i].used = 1;
            return i;
        }
    }
    return -6;
}

/* the cartridge directory: 64-byte entries */
typedef struct {
    Uint8  unk_00[7];
    Uint8  flag;            /* 0x40: a directory */
    Sint32 fad;
    Uint32 size;
    char   name[48];
} SXFS_ENT;

static Sint32 sxFsDoOpen(SXFS_REQ *req)
{
    Uint32 i;
    Sint32 unused1;
    Sint32 unused2;
    Uint32 now;
    SXFS_FILE *file;
    SXFS_ENT *ent;

    file = &sxFsFile[req->fd - 1];
    if (file->used == 0) {
        req->state = 0;
        return 1;
    }
    switch (req->state) {
    case 0:
        sxFsOpenLeft = sxFsDirNum - 2;
        strcpy(sxFsOpenName, req->name);
        if (strlen(sxFsOpenName) == 0) {
            file->stat = -7;
            req->state = 0;
            return 1;
        }
        req->state++;
        sxFsOpenPos = 0;
        break;
    case 1:
        sxFsOpenChunk = 0x200;
        if (sxFsOpenPos + sxFsOpenChunk > sxFsOpenLeft) {
            sxFsOpenChunk = sxFsOpenLeft - sxFsOpenPos;
        }
        sxFsOpenStart = syTmrGetCount();
        if (sxFsDmaRead(sxFsHead, 3, sxFsOpenChunk) == 0) {
            req->state++;
        }
        break;
    case 2:
        if (sxFsDmaEnd() == 0) {
            now = syTmrGetCount();
            if (syTmrCountToMicro(syTmrDiffCount(sxFsOpenStart, now)) > sxFsOpenChunk * 0x1900) {
                sxFsDmaStop();
                file->stat = -4;
                req->state = 0;
                return 1;
            }
            break;
        }
        ent = (SXFS_ENT *)sxFsHead;
        for (i = 0; i < sxFsOpenChunk; i++) {
            if (sxFsStrncmp(ent->name, req->name, 48) == 0) {
                if (ent->flag & 0x40) {
                    file->stat = -7;
                    req->state = 0;
                } else {
                    file->stat = 0;
                    file->sct = (Sint32)i + (Sint32)sxFsOpenPos + 2;
                    file->size = ent->size;
                    memcpy(file->ent, ent, 8);
                    file->open = 1;
                    req->state = 0;
                }
                return 1;
            }
            ent++;
        }
        if ((sxFsOpenPos += sxFsOpenChunk) >= sxFsOpenLeft) {
            file->stat = -7;
            req->state = 0;
            return 1;
        }
        req->state = 1;
        break;
    }
    return 0;
}

static Sint32 sxFsDoRead(SXFS_REQ *req)
{
    Sint32 unused;
    Uint32 alen;
    Uint32 rom;
    Uint32 end;
    Uint32 now;
    Uint32 bank;
    SXFS_FILE *file;

    file = &sxFsFile[req->fd - 1];
    if (file->stop) {
        sxFsDmaStop();
        file->stat = 0;
        req->state = 0;
        file->stop = 0;
        return 1;
    }
    switch (req->state) {
    case 0:
        if ((sxFsReadLen = file->size - file->pos) <= 0 && req->size != 0) {
            file->stat = 0;
            req->state = 0;
            return 1;
        }
        if (sxFsReadLen > req->size) {
            sxFsReadLen = req->size;
        }
        if (sxFsReadLen > 0x8000) {
            sxFsReadLen = 0x8000;
        }
        if (sxFsReadLen <= 0) {
            file->stat = 0;
            req->state = 0;
            return 1;
        }
        rom = file->fad + file->pos;
        end = rom + sxFsReadLen - 1;
        if ((bank = rom / 0x06000000) != end / 0x06000000) {
            sxFsReadLen = (bank + 1) * 0x06000000 - rom;
        }
        alen = (sxFsReadLen + 31) & ~31;
        if (file->sct < 0) {
            rom = file->fad - sxFsRomSize + file->pos;
            rom &= ~31;
            rom += (bank - sxFsRomBanks) * 0x02000000;
        } else {
            rom = file->pos;
            rom &= ~31;
        }
        sxFsReadStart = syTmrGetCount();
        if (file->sct < 0) {
            if (sxFsDmaRead2(sxFsHead, 3, rom, alen, bank) == 0) {
                req->state++;
            } else if (sxFsDmaRead2(sxFsHead, file->sct, rom, alen, bank) == 0) {
                req->state++;
            }
        }
        break;
    case 1:
        if (sxFsDmaEnd() == 0) {
            now = syTmrGetCount();
            if (syTmrCountToMicro(syTmrDiffCount(sxFsReadStart, now)) > alen * 100) {
                sxFsDmaStop();
                file->stat = -4;
                req->state = 0;
                return 1;
            }
            break;
        }
        memcpy((Uint8 *)req->buf + *req->ofs, (void *)((Uint32)sxFsHead + sxFsReadSkip), sxFsReadLen);
        req->size -= sxFsReadLen;
        *req->ofs += sxFsReadLen;
        file->pos += sxFsReadLen;
        req->state = 0;
        break;
    }
    return 0;
}

static Sint32 sxFsDoReadDma(SXFS_REQ *req)
{
    Sint32 unused;
    Uint32 rom;
    Uint32 end;
    Uint32 now;
    Uint32 bank;
    SXFS_FILE *file;

    file = &sxFsFile[req->fd - 1];
    if (file->stop) {
        sxFsDmaStop();
        file->stat = 0;
        req->state = 0;
        file->stop = 0;
        return 1;
    }
    switch (req->state) {
    case 0:
        if ((sxFsDmaLen = file->size - file->pos) <= 0 && req->size != 0) {
            file->stat = 0;
            req->state = 0;
            return 1;
        }
        if (sxFsDmaLen > req->size) {
            sxFsDmaLen = req->size;
        }
        if (sxFsDmaLen <= 0) {
            file->stat = 0;
            req->state = 0;
            return 1;
        }
        rom = file->fad + file->pos;
        end = rom + sxFsDmaLen - 1;
        if ((bank = rom / 0x06000000) != end / 0x06000000) {
            sxFsDmaLen = (bank + 1) * 0x06000000 - rom;
        }
        sxFsDmaLen = (sxFsDmaLen + 31) & ~31;
        if (file->sct < 0) {
            rom = file->fad - sxFsRomSize + file->pos;
            rom &= ~31;
            rom += (bank - sxFsRomBanks) * 0x02000000;
        } else {
            rom = file->pos;
            rom &= ~31;
        }
        sxFsDmaStart = syTmrGetCount();
        if (file->sct < 0) {
            if (sxFsDmaRead2((Uint8 *)req->buf + *req->ofs, 3, rom, sxFsDmaLen, bank) == 0) {
                req->state++;
            } else if (sxFsDmaRead2((Uint8 *)req->buf + *req->ofs, file->sct, rom, sxFsDmaLen, bank) == 0) {
                req->state++;
            }
        }
        break;
    case 1:
        if (sxFsDmaEnd() == 0) {
            now = syTmrGetCount();
            if (syTmrCountToMicro(syTmrDiffCount(sxFsDmaStart, now)) > sxFsDmaLen * 100) {
                sxFsDmaStop();
                file->stat = -4;
                req->state = 0;
                return 1;
            }
            break;
        }
        req->size -= sxFsDmaLen;
        *req->ofs += sxFsDmaLen;
        file->pos += sxFsDmaLen;
        req->state = 0;
        break;
    }
    return 0;
}

static void sxFsDmaSetup(Sint16 bank)
{
    G1_ROM_CTRL0 = 0xFFFF;
    G1_ROM_CTRL1 = 127;
    G1_ROM_BANK = bank;
    sxFsBank = bank;
}
