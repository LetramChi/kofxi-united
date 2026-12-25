/* loader.c - reading files from the disc: at once (GD file system or ADX), through a queue of
 * 16 requests read one a frame, and with "LoadFile" tasks that read 32 sectors a frame; and
 * the 32 slots that tell how each file the game asked for is doing.
 * @base 8C0A9910
 */
#include "kofxi.h"
#include <stdarg.h>

typedef struct {
    long unk[4];
    void *work;
} TASK;

long gdFsOpen(char *name, void *dir);
long gdFsGetFileSize(long fh, long *size);
long gdFsRead(long fh, long nsct, void *buf);
void gdFsClose(long fh);
long ADXF_Open(char *name, void *atr);
long ADXF_GetFsizeSct(long fh);
long ADXF_ReadNw32(long fh, long nsct, void *buf);
long ADXF_GetStat(long fh);
void ADXF_Close(long fh);
void *syMalloc(long size);
void syFree(void *p);
void syMemSet(void *p, long c, long n);
void njWaitVBlank(void);
char *strcpy(char *d, const char *s);
TASK *f_8C079918(void (*func)(TASK *t), const char *name, long a, long b, long c);
void f_8C079A54(TASK *t);
void f_8C079B32(void (*func)(TASK *t), TASK *t);

/* a file being read */
typedef struct {
    long h;                     /* 0: its ADX handle */
    char name[32];              /* 4 */
    void **dst;                 /* 36: where its memory goes */
    long *size;                 /* 40: where its size goes (negative while it is not read) */
    unsigned char mode;         /* 44: 1 = the memory is there already */
    char unk45[3];
    unsigned long sct;          /* 48: sectors left */
    long off;                   /* 52: bytes read */
    unsigned short tries;       /* 56: frames waiting for the drive */
    char unk58[2];
} LOADREQ;

unsigned long g_8C12BF40 = 0;           /* handles open */
unsigned char g_8C12BF44 = 0;           /* the step of the read at once */
unsigned char g_8C12BF45 = 0;           /* the queue's end */
unsigned char g_8C12BF46 = 0;           /* the queue's start */

void f_8C0A9A7C(void);
void f_8C0A9CB8(void);
void f_8C0AA3FC(char *name, long *size, void **dst);
void f_8C0AA158(TASK *t);

/* the file's variables, in the order they have in RAM (8C359FD8-8C35A49C) */
LOADREQ g_8C359FD8[16];                 /* the queue */
long g_8C35A398[32];                    /* the files asked for: -1 free, -2 being read, their
                                         * size, or an error (-3 to -5) */
long g_8C35A418[32];                    /* the handles open */
unsigned char g_8C35A498[4];

/* reads a whole file with the GD file system; 0 if it is not there */
void *f_8C0A9910(char *name, long *size)
{
    long h;
    long fsize;
    long sct;
    void *p;

    p = 0;
    if (!(h = gdFsOpen(name, 0))) {
        return 0;
    }
    gdFsGetFileSize(h, &fsize);
    sct = (fsize + 2047) / 2048;
    if (p = syMalloc(sct * 2048)) {
        gdFsRead(h, sct, p);
    }
    gdFsClose(h);
    if (size) {
        *size = fsize;
    }
    return p;
}

/* the same with ADX, waiting for the drive */
void *f_8C0A99B4(char *name, long *size)
{
    long h;
    long bytes;
    long sct;
    void *p;

    h = 0;
    p = 0;
    if (!(h = ADXF_Open(name, 0))) {
        return 0;
    }
    sct = ADXF_GetFsizeSct(h);
    bytes = sct * 2048;
    if (p = syMalloc(bytes)) {
        ADXF_ReadNw32(h, sct, p);
        while (ADXF_GetStat(h) != 3) {
            njWaitVBlank();
        }
    }
    ADXF_Close(h);
    if (size) {
        *size = bytes;
    }
    return p;
}

/* a frame of the queue, for loops that wait */
void f_8C0A9A64(void)
{
    f_8C0A9A7C();
    njWaitVBlank();
}

/* the queue: opens the file at its start, and takes it out when it is read */
void f_8C0A9A7C(void)
{
    long bytes;
    long sct;
    LOADREQ *r;

    if (g_8C12BF45 != g_8C12BF46) {
        r = &g_8C359FD8[g_8C12BF46];
        if (r->h == 0) {
            if (!(r->h = ADXF_Open(r->name, 0))) {
                *r->size = -3;
                r->h = 0;
                g_8C12BF46++;
                if (g_8C12BF46 == 16) {
                    g_8C12BF46 = 0;
                }
                return;
            }
            bytes = (sct = ADXF_GetFsizeSct(r->h)) * 2048;
            if (*r->dst = syMalloc(bytes)) {
                ADXF_ReadNw32(r->h, sct, *r->dst);
            }
        }
        if (ADXF_GetStat(r->h) == 3) {
            bytes = (sct = ADXF_GetFsizeSct(r->h)) * 2048;
            if (r->size) {
                *r->size = bytes;
            }
            ADXF_Close(r->h);
            g_8C12BF46++;
            if (g_8C12BF46 == 16) {
                g_8C12BF46 = 0;
            }
        }
    }
}

/* puts a file in the queue; its size is -1 while it waits, -2 when the queue is full */
void f_8C0A9BA4(char *name, long *size, void **dst)
{
    unsigned char k;

    k = g_8C12BF45;
    g_8C12BF45++;
    if (g_8C12BF45 == 16) {
        g_8C12BF45 = 0;
    }
    if (g_8C12BF45 == g_8C12BF46) {
        g_8C12BF45 = k;
        *size = -2;
        return;
    }
    if (size) {
        *size = -1;
    }
    g_8C359FD8[k].h = 0;
    strcpy(g_8C359FD8[k].name, name);
    g_8C359FD8[k].dst = dst;
    g_8C359FD8[k].size = size;
    return;
}

/* closes every handle and frees the slots */
void f_8C0A9C54(void)
{
    long i;

    for (i = 0; i < 32; i++) {
        if (g_8C35A418[i]) {
            ADXF_Close(g_8C35A418[i]);
            g_8C35A418[i] = 0;
        }
    }
    f_8C0A9CB8();
    g_8C12BF40 = 0;
}

/* frees the slots */
void f_8C0A9CB8(void)
{
    long i;

    for (i = 0; i < 32; i++) {
        g_8C35A398[i] = -1;
    }
    for (i = 0; i < 32; i++) {
        g_8C35A418[i] = 0;
    }
    g_8C12BF40 = 0;
}

/* how many slots are free */
char f_8C0A9D14(void)
{
    long i;
    char n;

    n = 0;
    for (i = 0; i < 32; i++) {
        if (g_8C35A398[i] == -1) {
            n++;
        }
    }
    return n;
}

/* a free slot, -1 if none */
long f_8C0A9D5E(void)
{
    long i;

    for (i = 0; i < 32; i++) {
        if (g_8C35A398[i] == -1) {
            return i;
        }
    }
    return -1;
}

/* how the slots from a to b are doing: -1 all free, -2 one is being read, -3 to -5 an error,
 * -6 all read */
char f_8C0A9D9C(unsigned char a, unsigned char b)
{
    long i;
    char r;

    r = -1;
    for (i = a; i <= b; i++) {
        if (g_8C35A398[i] == -2) {
            r = -2;
        } else {
            if (g_8C35A398[i] == -3) {
                return -3;
            } else if (g_8C35A398[i] == -4) {
                return -4;
            } else if (g_8C35A398[i] == -5) {
                return -5;
            } else if (r != -2 && g_8C35A398[i] != -1) {
                r = -6;
            }
        }
    }
    return r;
}

/* the same for a list of slots: -1 all free, -2 one is being read, 0 otherwise (the second
 * test reads the slot of the count, not of the list) */
char f_8C0A9E38(unsigned short n, ...)
{
    long i;
    unsigned char ids[32];
    char r;
    va_list ap;

    r = -1;
    va_start(ap, n);
    for (i = 0; i < n; i++) {
        ids[i] = va_arg(ap, char);
    }
    for (i = 0; i < n; i++) {
        if (g_8C35A398[ids[i]] == -2) {
            r = -2;
        } else if (g_8C35A398[i] != -1 && r == -1) {
            r = 0;
        }
    }
    return r;
}

/* a frame of a file's reading: 32 sectors, the rest, then 1 when the drive is done. After 30
 * frames without the drive it closes the file and asks for it again. */
char f_8C0A9F0E(LOADREQ *r)
{
    long st;
    long n;

    switch (g_8C12BF44) {
    case 2:
        st = ADXF_GetStat(r->h);
        if (st == 3 || st == 1) {
            g_8C12BF44 = 1;
            return 1;
        }
        break;
    case 1:
        ADXF_ReadNw32(r->h, r->sct, *r->dst);
        g_8C12BF44 = 2;
        break;
    default:
        n = 32;
        if (r->sct >= n) {
            st = ADXF_GetStat(r->h);
            if (st == 3 || st == 1) {
                ADXF_ReadNw32(r->h, n, (char *)*r->dst + r->off);
                r->off += n * 2048;
                r->sct -= n;
                r->tries = 0;
            } else {
                r->tries++;
                if (r->tries > 30) {
                    ADXF_Close(r->h);
                    f_8C0AA3FC(r->name, r->size, r->dst);
                    g_8C12BF40--;
                } else {
                }
            }
        } else if (r->sct) {
            st = ADXF_GetStat(r->h);
            if (st == 3 || st == 1) {
                ADXF_ReadNw32(r->h, r->sct, (char *)*r->dst + r->off);
                r->off += r->sct * 2048;
                r->sct = 0;
                r->tries = 0;
            } else {
                r->tries++;
                if (r->tries > 30) {
                    ADXF_Close(r->h);
                    f_8C0AA3FC(r->name, r->size, r->dst);
                    g_8C12BF40--;
                } else {
                }
            }
        } else {
            st = ADXF_GetStat(r->h);
            if (st == 3 || st == 1) {
                return 1;
            } else {
                r->tries++;
                if (r->tries > 30) {
                    ADXF_Close(r->h);
                    f_8C0AA3FC(r->name, r->size, r->dst);
                    g_8C12BF40--;
                } else {
                }
            }
        }
        break;
    }
    return 0;
}

/* "LoadFile" while it reads */
void f_8C0AA158(TASK *t)
{
    long bytes;
    long sct;
    LOADREQ *r;

    r = t->work;
    if (f_8C0A9F0E(r)) {
        bytes = (sct = ADXF_GetFsizeSct(r->h)) * 2048;
        if (r->size) {
            *r->size = bytes;
        }
        ADXF_Close(r->h);
        f_8C079A54(t);
        if (g_8C12BF40 > 0) {
            g_8C35A418[--g_8C12BF40] = 0;
        }
    }
    if (r->tries > 30) {
        f_8C079A54(t);
    }
}

/* "LoadFile": waits its turn (one file at a time), opens the file and gets its memory */
void f_8C0AA1F4(TASK *t)
{
    long tries;
    long bytes;
    long unused;
    LOADREQ *r;

    tries = 0;
    if (g_8C12BF40 < 1) {
        r = t->work;
        for (;;) {
            if (!(r->h = ADXF_Open(r->name, 0))) {
                if (tries > 3) {
                    if (r->size) {
                        *r->size = -4;
                    }
                    f_8C079A54(t);
                    return;
                }
                tries++;
                continue;
            }
            r->tries = 0;
            break;
        }
        r->sct = ADXF_GetFsizeSct(r->h);
        r->off = 0;
        bytes = r->sct * 2048;
        switch (r->mode) {
        case 0:
            if (*r->dst) {
                syFree(*r->dst);
                *r->dst = 0;
            }
            if (*r->dst = syMalloc(bytes)) {
                f_8C0A9F0E(r);
            } else {
                *r->size = -5;
            }
            break;
        case 1:
            f_8C0A9F0E(r);
            break;
        }
        g_8C35A418[g_8C12BF40] = r->h;
        g_8C12BF40++;
        f_8C079B32(f_8C0AA158, t);
    }
}

/* asks for a file with a "LoadFile" task; its size is -2 until it is read */
void f_8C0AA340(char *name, long *size, void **dst)
{
    TASK *t;
    LOADREQ *r;

    if (!(t = f_8C079918(f_8C0AA1F4, "LoadFile", 63, 60, 0))) {
        *size = -3;
        return;
    }
    r = t->work;
    r->h = 0;
    r->mode = 0;
    syMemSet(r->name, 0, 32);
    strcpy(r->name, name);
    r->dst = dst;
    if (size) {
        r->size = size;
        *r->size = -2;
    } else {
        r->size = 0;
    }
    return;
}

/* the same into the memory it already has */
void f_8C0AA3FC(char *name, long *size, void **dst)
{
    TASK *t;
    LOADREQ *r;

    if (!(t = f_8C079918(f_8C0AA1F4, "LoadFile", 63, 60, 0))) {
        *size = -3;
        return;
    }
    r = t->work;
    r->h = 0;
    r->mode = 1;
    syMemSet(r->name, 0, 32);
    strcpy(r->name, name);
    r->dst = dst;
    if (size) {
        r->size = size;
        *r->size = -2;
    } else {
        r->size = 0;
    }
    return;
}
