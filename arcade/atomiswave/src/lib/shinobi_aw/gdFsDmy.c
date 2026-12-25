/*
 * gdFsDmy - the gdFs interface of the Dreamcast GD-ROM file system, answered from the
 * cartridge: the files are listed in a directory that sxFs reads from the flash ROM, and each
 * gdFs handle stands on an sxFs handle. What a cartridge cannot do (the drive, the tray,
 * directories) answers with fixed values or GDD_ERR_HWARE.
 *
 * Matches KOF XI (0x8C01FE6C, 3,448 bytes). The gdFs names are those of the Dreamcast sg_gd.h;
 * the CRI and Ninja libraries in the program call most of them by name, which places them.
 * gdFsInit2, gdFsFinish, gdFsOpenRange, gdFsGetDrvStat, gdFsReqDrvStat, gdFsEntryErrFunc(All),
 * gdFsCheckEof, gdFsCreateDirhn, gdFsLoadDir, gdFsSetDir, gdFsGetWorkHn, gdFsMount and
 * gdFsIsTrayOpen are named here by what they do (the last two return 0; the names are a guess);
 * the sxFs names are ours.
 */
#pragma section SG

typedef unsigned char  Uint8;
typedef signed char    Sint8;
typedef signed short   Sint16;
typedef unsigned long  Uint32;
typedef signed long    Sint32;
typedef Sint32         Bool;

#include <machine.h>

void *memset(void *s, int c, Uint32 n);
char *strcpy(char *d, const char *s);
Uint32 syTmrGetCount(void);
Uint32 syTmrDiffCount(Uint32 a, Uint32 b);

#define GDD_STAT_COMPLETE   (1)
#define GDD_STAT_READ       (2)
#define GDD_STAT_ERR        (5)
#define GDD_ERR_INIT        (-1)
#define GDD_ERR_NOTFOUND    (-8)
#define GDD_ERR_ILLHNDL     (-10)
#define GDD_ERR_DIROVER     (-12)
#define GDD_ERR_32ALIGN     (-14)
#define GDD_ERR_SEEK        (-16)
#define GDD_ERR_OFS         (-17)
#define GDD_ERR_TOUT        (-21)
#define GDD_ERR_NOERR       (-27)
#define GDD_ERR_HWARE       (-31)
#define GDD_DRVSTAT_STANDBY (2)

typedef void (*GDFS_FUNC)(void *);
typedef void (*GDFS_ERRFUNC)(void *, Sint32);

/* a directory entry: 56 bytes */
typedef struct {
    Sint32 fad;
    Sint32 fsize;
    char   fname[48];
} GDFS_DIRREC_ENT;

typedef struct {
    Sint32 dir_num;
    Sint32 max_ent;
    char   path[256];
    GDFS_DIRREC_ENT dirrec_tbl[1];
} GDFS_DIRREC_TBL;
typedef GDFS_DIRREC_TBL *GDFS_DIRREC;

typedef struct {
    Sint32 fad;
    Sint32 fsize;
    Uint8  flag;
    Uint8  pad[3];
} GDFS_DIRINFO;

/* a file handle: 36 bytes */
typedef struct {
    Sint32 unk_00;
    Sint32 fad;
    Sint32 fsize;
    Sint32 ofs;             /* bytes read, kept by sxFs */
    GDFS_ERRFUNC errcb;
    void  *errcb_1st;
    Sint32 sxfs;            /* the sxFs handle, from 1; 0 when closed */
    Sint32 stat;
    Sint32 err;
} GDFS_HANDLE;
typedef GDFS_HANDLE *GDFS;

/* the directory as the cartridge holds it: a 64-byte header, then 64-byte entries */
typedef struct {
    Sint32 unk_00[4];
    Sint32 num;
    Sint32 unk_14[11];
} GDFS_DMY_HEAD;

typedef struct {
    Sint32 unk_00[2];
    Sint32 fad;
    Sint32 fsize;
    char   fname[48];
} GDFS_DMY_ENT;

typedef struct {
    Uint8        buf[0x1040];   /* the directory, read 4 KB at a time */
    Sint32       max_open;
    GDFS_DIRREC  dirrec;
    GDFS_ERRFUNC errcb;
    void        *errcb_1st;
    void        *work;
    GDFS_HANDLE  handle[1];
} GDFS_DMY_WORK;

/* sxFs: the cartridge files */
typedef struct {
    Sint32 unk_00[6];
    Uint32 size;
    Uint32 pos;
    Sint32 unk_20[8];
} SXFS_FILE;

extern SXFS_FILE *sxFsFile;
Sint32 sxFsInit(Sint32 max_open, void *work);
void sxFsFinish(void);
void sxFsExecServer(void);
Sint32 sxFsOpen(Sint32 fad, Sint32 fsize);
void sxFsClose(Sint32 fd);
Sint32 sxFsGetStat(Sint32 fd);
Sint32 sxFsRead(Sint32 fd, void *buf, Sint32 size, Sint32 *ofs);
Sint32 sxFsReqRead(Sint32 fd, void *buf, Sint32 size, Sint32 *ofs);
void sxFsStopRead(Sint32 fd);
Sint32 sxFsSeek(Sint32 fd, Sint32 ofs, Sint32 type);
Sint32 sxFsReadDir(Sint32 sct, void *buf, Uint32 nsct);
Sint32 sxFsGetDirNum(void);
Sint32 sxFsStrncmp(const char *a, const char *b, Sint32 n);

static const char *const gdFsDmyVer = "\ngdFsDmy Ver 1.13 Build:Apr 21 2005 14:01:33\n";

GDFS_DMY_WORK *gdFsDmyWork;

Sint32 gdFsInit2(Sint32 max_open, void *gdfs_work, Sint32 max_dirent, void *dirbuf)
{
    Sint32 first = 1;
    Uint32 size;
    Uint32 pos;
    Sint32 unused1;
    Sint32 n;
    Uint32 i;
    Sint32 unused2;
    GDFS_DMY_ENT *ent;

    if (gdfs_work == 0 || dirbuf == 0) {
        return GDD_ERR_INIT;
    }
    if (((Uint32)gdfs_work & 31) || ((Uint32)dirbuf & 31)) {
        return GDD_ERR_32ALIGN;
    }
    gdFsDmyWork = (GDFS_DMY_WORK *)((max_open + 1) * 64 + (Uint32)gdfs_work + 0x8000);
    gdFsDmyWork->max_open = max_open;
    gdFsDmyWork->work = gdfs_work;
    gdFsDmyWork->errcb = 0;
    gdFsDmyWork->errcb_1st = 0;
    gdFsDmyWork->dirrec = dirbuf;
    gdFsDmyWork->dirrec->max_ent = max_dirent;
    memset(gdFsDmyWork->handle, 0, max_open * sizeof(GDFS_HANDLE));
    strcpy(gdFsDmyWork->dirrec->path, "\\");
    if (sxFsInit(max_open, gdFsDmyWork->work)) {
        return GDD_ERR_INIT;
    }
    pos = 0;
    n = 0;
    do {
        size = ((sxFsGetDirNum() + 1) * 64 - pos > 0x1000) ? 0x1000 : (sxFsGetDirNum() + 1) * 64 - pos;
        if (first) {
            if (sxFsReadDir(n, gdFsDmyWork, size / 64)) {
                return GDD_ERR_INIT;
            }
        } else {
            if (sxFsReadDir(n + 1, gdFsDmyWork, size / 64)) {
                return GDD_ERR_INIT;
            }
        }
        ent = (GDFS_DMY_ENT *)gdFsDmyWork->buf;
        pos += size;
        if (first) {
            gdFsDmyWork->dirrec->dir_num = ((GDFS_DMY_HEAD *)gdFsDmyWork)->num;
            ent = (GDFS_DMY_ENT *)(gdFsDmyWork->buf + 64);
            first = 0;
            size -= 64;
        }
        for (i = 0; i < size / 64; i++) {
            gdFsDmyWork->dirrec->dirrec_tbl[n].fad = ent->fad;
            gdFsDmyWork->dirrec->dirrec_tbl[n].fsize = ent->fsize;
            strcpy(gdFsDmyWork->dirrec->dirrec_tbl[n].fname, ent->fname);
            n++;
            ent++;
            if (n >= gdFsDmyWork->dirrec->max_ent) {
                break;
            }
        }
    } while (pos < (sxFsGetDirNum() + 1) * 64 && n < gdFsDmyWork->dirrec->max_ent);
    if (gdFsDmyWork->dirrec->dir_num > gdFsDmyWork->dirrec->max_ent) {
        return GDD_ERR_DIROVER;
    }
    return 0;
}

void gdFsFinish(void)
{
    sxFsFinish();
}

void gdFsExecServer(void)
{
    sxFsExecServer();
}

GDFS gdFsOpen(const char *fname, GDFS_DIRREC gf_dirrec)
{
    Sint32 i;
    Sint32 fd;

    if (gf_dirrec == 0) {
        gf_dirrec = gdFsDmyWork->dirrec;
    }
    for (i = 0; i < gf_dirrec->dir_num; i++) {
        if (sxFsStrncmp(gf_dirrec->dirrec_tbl[i].fname, fname, 48) == 0) {
            break;
        }
    }
    if (i == gf_dirrec->dir_num) {
        return 0;
    }
    if ((fd = sxFsOpen(gf_dirrec->dirrec_tbl[i].fad, gf_dirrec->dirrec_tbl[i].fsize)) <= 0) {
        return 0;
    }
    memset(&gdFsDmyWork->handle[fd - 1], 0, sizeof(GDFS_HANDLE));
    gdFsDmyWork->handle[fd - 1].fad = gf_dirrec->dirrec_tbl[i].fad;
    gdFsDmyWork->handle[fd - 1].fsize = gf_dirrec->dirrec_tbl[i].fsize;
    gdFsDmyWork->handle[fd - 1].ofs = 0;
    gdFsDmyWork->handle[fd - 1].err = 0;
    gdFsDmyWork->handle[fd - 1].sxfs = fd;
    gdFsDmyWork->handle[fd - 1].stat = 0;
    return &gdFsDmyWork->handle[fd - 1];
}

GDFS gdFsOpenRange(Sint32 stsct, Sint32 nsct)
{
    Sint32 unused;
    Sint32 fd;

    if ((fd = sxFsOpen(stsct, nsct)) <= 0) {
        return 0;
    }
    memset(&gdFsDmyWork->handle[fd - 1], 0, sizeof(GDFS_HANDLE));
    gdFsDmyWork->handle[fd - 1].fad = stsct;
    gdFsDmyWork->handle[fd - 1].fsize = nsct - stsct;
    gdFsDmyWork->handle[fd - 1].ofs = 0;
    gdFsDmyWork->handle[fd - 1].err = 0;
    gdFsDmyWork->handle[fd - 1].sxfs = fd;
    gdFsDmyWork->handle[fd - 1].stat = 0;
    return &gdFsDmyWork->handle[fd - 1];
}

void gdFsClose(GDFS gdfs)
{
    sxFsClose(gdfs->sxfs);
    gdfs->sxfs = 0;
}

Sint32 gdFsGetErrStat(GDFS gdfs)
{
    if (gdfs->sxfs <= 0) {
        return GDD_ERR_ILLHNDL;
    }
    if (gdfs->err == 0) {
        return GDD_ERR_NOERR;
    }
    return gdfs->err;
}

Sint32 gdFsGetDrvStat(void)
{
    return GDD_DRVSTAT_STANDBY;
}

Sint32 gdFsReqDrvStat(void)
{
    return 0;
}

void gdFsEntryErrFuncAll(GDFS_ERRFUNC errfunc, void *obj)
{
    gdFsDmyWork->errcb = errfunc;
    gdFsDmyWork->errcb_1st = obj;
}

void gdFsEntryErrFunc(GDFS gdfs, GDFS_ERRFUNC errfunc, void *obj)
{
    gdfs->errcb = errfunc;
    gdfs->errcb_1st = obj;
}

Bool gdFsGetFileSize(GDFS gdfs, Sint32 *fsize)
{
    if (gdfs->sxfs <= 0) {
        return 0;
    }
    *fsize = gdfs->fsize;
    return 1;
}

Sint32 gdFsCheckEof(GDFS gdfs, Bool *iseof)
{
    if (gdfs->sxfs <= 0) {
        return GDD_ERR_ILLHNDL;
    }
    if (sxFsFile[gdfs->sxfs - 1].size > sxFsFile[gdfs->sxfs - 1].pos) {
        *iseof = 0;
    } else {
        *iseof = 1;
    }
    return 0;
}

Sint32 gdFsChangeDir(const char *dirname)
{
    return GDD_ERR_HWARE;
}

Sint32 gdFsGetDirInfo(const char *name, GDFS_DIRINFO *dirinfo)
{
    Sint32 i;

    for (i = 0; i < gdFsDmyWork->dirrec->dir_num; i++) {
        if (sxFsStrncmp(gdFsDmyWork->dirrec->dirrec_tbl[i].fname, name, 48) == 0) {
            break;
        }
    }
    if (i == gdFsDmyWork->dirrec->dir_num) {
        return GDD_ERR_NOTFOUND;
    }
    dirinfo->fad = gdFsDmyWork->dirrec->dirrec_tbl[i].fad;
    dirinfo->fsize = gdFsDmyWork->dirrec->dirrec_tbl[i].fsize;
    return 0;
}

Sint32 gdFsTell(GDFS gdfs)
{
    return ((Sint32)sxFsFile[gdfs->sxfs - 1].pos + 2047) / 2048;
}

GDFS_DIRREC gdFsCreateDirhn(void *dirbuf, Sint32 max_dirent)
{
    Sint32 i;
    GDFS_DIRREC dir;

    if (dirbuf == 0) {
        return 0;
    }
    dir = dirbuf;
    for (i = 0; i < max_dirent; i++) {
        memset(dir, 0, 0x140);
    }
    return dir;
}

Sint32 gdFsLoadDir(const char *dirname, GDFS_DIRREC gf_dirrec)
{
    return GDD_ERR_HWARE;
}

Sint32 gdFsSetDir(GDFS_DIRREC gf_dirrec)
{
    return GDD_ERR_HWARE;
}

Sint32 gdFsRead(GDFS gdfs, Sint32 nsct, void *buf)
{
    Sint32 ret;

    if (gdfs->sxfs <= 0) {
        return GDD_ERR_ILLHNDL;
    }
    if (nsct == 0) {
        return 0;
    }
    if ((ret = sxFsRead(gdfs->sxfs, buf, nsct * 2048, &gdfs->ofs)) != -1 && ret != 0) {
        gdfs->stat = GDD_STAT_ERR;
        if (gdfs->errcb) {
            gdfs->errcb(gdfs->errcb_1st, GDD_ERR_TOUT);
        }
        if (gdFsDmyWork->errcb) {
            gdFsDmyWork->errcb(gdFsDmyWork->errcb_1st, GDD_ERR_TOUT);
        }
        return GDD_ERR_TOUT;
    }
    while (sxFsGetStat(gdfs->sxfs) == -1) {
        sxFsExecServer();
    }
    if (sxFsGetStat(gdfs->sxfs)) {
        gdfs->stat = GDD_STAT_ERR;
        if (gdfs->errcb) {
            gdfs->errcb(gdfs->errcb_1st, GDD_ERR_TOUT);
        }
        if (gdFsDmyWork->errcb) {
            gdFsDmyWork->errcb(gdFsDmyWork->errcb_1st, GDD_ERR_TOUT);
        }
        return GDD_ERR_TOUT;
    }
    gdfs->stat = GDD_STAT_COMPLETE;
    return 0;
}

Sint32 gdFsGetStat(GDFS gdfs)
{
    Sint32 ret;

    if (gdfs->sxfs <= 0) {
        return GDD_STAT_ERR;
    }
    if (gdfs->stat == GDD_STAT_READ) {
        if ((ret = sxFsGetStat(gdfs->sxfs)) == 0) {
            gdfs->stat = GDD_STAT_COMPLETE;
        } else if (ret == -1) {
            return gdfs->stat;
        } else if (ret) {
            gdfs->stat = GDD_STAT_ERR;
        }
    }
    return gdfs->stat;
}

Sint32 gdFsSeek(GDFS gdfs, Sint32 sctno, Sint32 type)
{
    Sint32 ret;

    if (gdfs->sxfs <= 0) {
        return GDD_ERR_ILLHNDL;
    }
    if ((ret = sxFsSeek(gdfs->sxfs, sctno * 2048, type)) == -11) {
        gdfs->stat = GDD_STAT_ERR;
        if (gdfs->errcb) {
            gdfs->errcb(gdfs->errcb_1st, GDD_ERR_TOUT);
        }
        if (gdFsDmyWork->errcb) {
            gdFsDmyWork->errcb(gdFsDmyWork->errcb_1st, GDD_ERR_OFS);
        }
        return GDD_ERR_OFS;
    }
    if (ret) {
        gdfs->stat = GDD_STAT_ERR;
        if (gdfs->errcb) {
            gdfs->errcb(gdfs->errcb_1st, GDD_ERR_TOUT);
        }
        if (gdFsDmyWork->errcb) {
            gdFsDmyWork->errcb(gdFsDmyWork->errcb_1st, GDD_ERR_SEEK);
        }
        return GDD_ERR_SEEK;
    }
    gdfs->stat = GDD_STAT_COMPLETE;
    return 0;
}

Sint32 gdFsReqRd32(GDFS gdfs, Sint32 nsct, void *buf)
{
    Sint32 ret;

    if (gdfs->sxfs <= 0) {
        return GDD_ERR_ILLHNDL;
    }
    if ((Uint32)buf & 31) {
        return GDD_ERR_32ALIGN;
    }
    if ((ret = sxFsReqRead(gdfs->sxfs, buf, nsct * 2048, &gdfs->ofs)) != -1 && ret != 0) {
        return 0;
    }
    gdfs->stat = GDD_STAT_READ;
    if (ret == 0) {
        gdfs->stat = GDD_STAT_COMPLETE;
    }
    return nsct;
}

Sint32 gdFsStopRd(GDFS gdfs)
{
    Sint32 imask;
    Uint32 start;
    Uint32 now;
    Uint32 diff;

    if (gdfs->sxfs <= 0) {
        return GDD_ERR_ILLHNDL;
    }
    if (gdfs->stat == GDD_STAT_READ) {
        sxFsStopRead(gdfs->sxfs);
    }
    imask = get_imask();
    set_imask(15);
    start = syTmrGetCount();
    while (sxFsGetStat(gdfs->sxfs) == -1) {
        sxFsExecServer();
        now = syTmrGetCount();
        diff = syTmrDiffCount(start, now);
        if (diff > 0x61B) {
            set_imask(imask);
            return GDD_ERR_TOUT;
        }
    }
    set_imask(imask);
    gdfs->stat = GDD_STAT_COMPLETE;
    return 0;
}

Bool gdFsGetFileSctSize(GDFS gdfs, Sint32 *fsctsize)
{
    if (gdfs->sxfs <= 0) {
        return 0;
    }
    *fsctsize = (gdfs->fsize + 2047) / 2048;
    return 1;
}

Sint32 gdFsGetNumRd(GDFS gdfs)
{
    if (gdfs->sxfs <= 0) {
        return 0;
    }
    return gdfs->ofs;
}

GDFS gdFsGetWorkHn(void)
{
    Sint32 i;

    for (i = 0; i < gdFsDmyWork->max_open; i++) {
        if (gdFsDmyWork->handle[i].stat == GDD_STAT_READ) {
            return &gdFsDmyWork->handle[i];
        }
    }
    return 0;
}

Sint32 gdFsMount(void)
{
    return 0;
}

/* sx_SM_System sets the board up only when this is 0 */
Sint32 gdFsIsTrayOpen(void)
{
    return 0;
}
