/* behind.c - reading a file from the disc behind the game: opened at once, read twelve sectors
 * at a time by a task that stops when its time in the frame is over. And a file read by parts
 * @base 8C0E8FB8 */
#include "kofxi.h"

typedef struct TASK {
    void (*func)(struct TASK *t);
    char unk4[12];
    void *work;                 /* 16 */
} TASK;

/* what the task works with */
typedef struct {
    long file;                  /* 0: the file, 0 when closed */
    long limit;                 /* 4: microseconds of the frame it may read until */
} READ;

extern unsigned long g_8C27CB94;        /* when the frame started */

long gdFsOpen(char *name, void *dir);
void gdFsClose(long f);
long gdFsGetFileSize(long f, long *size);
long gdFsRead(long f, long n, void *buf);
long gdFsSeek(long f, long off, long whence);
void *syMalloc(unsigned long size);
void syFree(void *p);
void *syMallocMulti(void *pool, unsigned long size);
void syFreeMulti(void *pool, void *p);
void syMemSet32(void *p, unsigned long v, long n);
unsigned long syTmrGetCount(void);
unsigned long syTmrDiffCount(unsigned long a, unsigned long b);
unsigned long syTmrMicroToCount(long us);
TASK *f_8C079918(void (*func)(TASK *t), char *name, long prio, long size, TASK *parent);
void f_8C079A54(TASK *t);

void f_8C0E8FB8(void);
void *f_8C0E9080(char *name, READ *r);
char f_8C0E9238(READ *r);
void f_8C0E9354(READ *r);
void f_8C0E93B0(TASK *t);
void *f_8C0E95AC(long *f, long from, long n);

long g_8C131E50 = 0;                    /* the sectors read */
long g_8C131E54 = 0;                    /* and those of the file */
void *g_8C131E58 = 0;                   /* where it goes */
char g_8C131E5C = 0;                    /* it has memory */
char g_8C131E5D = 0;                    /* it is all read */
char g_8C131E5E = 1;                    /* how it ended: 1 well, -1 not */
void *g_8C131E60 = 0;                   /* the pool to take memory from, or none */
char g_8C131E64 = 0;                    /* reading */
char g_8C131E65 = 0;                    /* told to stop */
char g_8C131E66 = 0;                    /* the file stays open */
long g_8C131E68 = 0;                    /* the last file opened */

void f_8C0E8FB8(void)
{
    g_8C131E50 = 0;
    g_8C131E54 = 0;
    g_8C131E5C = 0;
    g_8C131E58 = 0;
    g_8C131E5D = 0;
    g_8C131E64 = 0;
}

/* take the memory from this pool */
void f_8C0E8FE0(void *pool)
{
    g_8C131E66 = 0;
    if (pool == 0) {
        g_8C131E60 = 0;
    } else {
        g_8C131E60 = pool;
    }
}

void f_8C0E9028(void)
{
    g_8C131E60 = 0;
}

char f_8C0E9032(void)
{
    return g_8C131E64;
    return;
}

/* open a file and read its first sectors */
void *f_8C0E9048(char *name, READ *r)
{
    void *buf = 0;

    f_8C0E8FB8();
    buf = f_8C0E9080(name, r);
    g_8C131E68 = r->file;
    return buf;
    return;
}

void *f_8C0E9080(char *name, READ *r)
{
    long size = 0;
    long unk16;
    long unk12;
    long n = 12;
    long stat = 0;
    void *buf = 0;

    if (r->file == 0) {
        g_8C131E50 = 0;
        r->file = gdFsOpen(name, 0);
        if (r->file == 0) {
            f_8C0E8FB8();
            return 0;
        }
        gdFsGetFileSize(r->file, &size);
        g_8C131E54 = (size + 2047) >> 11;
        if (g_8C131E60) {
            buf = syMallocMulti(g_8C131E60, g_8C131E54 << 11);
        } else {
            buf = syMalloc(g_8C131E54 << 11);
        }
        if (buf) {
            g_8C131E58 = buf;
            g_8C131E5C = 1;
            if (g_8C131E54 < n) {
                n = g_8C131E54;
            }
            do {
                stat = gdFsRead(r->file, n, buf);
            } while (stat == -21);
            g_8C131E64 = 1;
            g_8C131E50 += n;
            if (g_8C131E50 >= g_8C131E54) {
                f_8C0E8FB8();
                g_8C131E64 = 1;
                g_8C131E5D = 1;
                gdFsClose(r->file);
                r->file = 0;
            }
        } else {
            f_8C0E8FB8();
            gdFsClose(r->file);
            g_8C131E5D = 1;
            r->file = 0;
            return 0;
        }
    } else {
        return 0;
    }
    return buf;
    return;
}

char f_8C0E921A(READ *r)
{
    char stat;

    stat = f_8C0E9238(r);
    return stat;
    return;
}

/* the next sectors: 1 when it is all read, -1 when it can't be */
char f_8C0E9238(READ *r)
{
    long unk32;
    long unk28;
    long got = 0;
    long unk20;
    long unk16;
    long n = 12;
    char *buf = g_8C131E58;
    char *p;
    long stat;

    if (g_8C131E5D) {
        return 1;
    }
    if (r->file) {
        if (buf) {
            p = (g_8C131E50 << 11) + buf;
            if (g_8C131E54 - g_8C131E50 < n) {
                n = g_8C131E54 - g_8C131E50;
            }
            if (n > 0) {
                do {
                    stat = gdFsRead(r->file, n, p);
                } while (stat == -21);
                if (stat != 0) {
                    return -1;
                }
            }
            g_8C131E50 += n;
            if (g_8C131E50 >= g_8C131E54) {
                f_8C0E8FB8();
                g_8C131E5D = 1;
                if (g_8C131E66 == 0) {
                    gdFsClose(r->file);
                    r->file = 0;
                }
                return 1;
            }
            return 0;
        } else {
            return -1;
        }
    } else {
        return -1;
    }
}

void f_8C0E9354(READ *r)
{
    if (r->file) {
        gdFsClose(r->file);
        r->file = 0;
    }
    g_8C131E50 = 0;
    g_8C131E54 = 0;
    g_8C131E5C = 0;
    g_8C131E58 = 0;
    g_8C131E66 = 0;
}

/* BEHINDREAD_TASK */
void f_8C0E93B0(TASK *t)
{
    unsigned long limit;
    unsigned long start = g_8C27CB94;
    unsigned long now;
    unsigned long used;
    long stat;
    long unk4 = 0;
    READ *r = t->work;

    if (g_8C131E65) {
        g_8C131E58 = 0;
        r->file = 0;
    } else {
        limit = syTmrMicroToCount(r->limit);
        while ((stat = f_8C0E921A(r)) == 0) {
            now = syTmrGetCount();
            used = syTmrDiffCount(start, now);
            if (used >= limit) {
                return;
            }
        }
        if (stat == -1) {
            g_8C131E5E = -1;
        } else {
            g_8C131E58 = 0;
            g_8C131E5E = 1;
        }
    }
    f_8C0E9354(r);
    f_8C079A54(t);
    g_8C131E5D = 1;
    g_8C131E65 = 0;
}

char f_8C0E9478(void)
{
    return g_8C131E5E;
    return;
}

/* read a file behind the game: the memory it will be in */
void *f_8C0E9498(char *name, unsigned short prio, long limit)
{
    READ *r;

    g_8C131E5D = 0;
    r = f_8C079918(f_8C0E93B0, "BEHINDREAD_TASK", prio, 8, 0)->work;
    r->limit = limit;
    r->file = 0;
    g_8C131E65 = 0;
    g_8C131E58 = f_8C0E9048(name, r);
    g_8C131E5E = 0;
    PORT_ONLY(return g_8C131E58;)
    return;
}

void *f_8C0E9518(void)
{
    return g_8C131E58;
    return;
}

void f_8C0E9528(void)
{
    f_8C0E9354((READ *)&g_8C131E68);
    g_8C131E65 = 1;
    g_8C131E5D = 1;
}

/* n sectors of an open file (it returns what is left in r0) */
void *f_8C0E9550(long *f, long from, long n)
{
    void *buf;

    buf = f_8C0E95AC(f, from, n);
    PORT_ONLY(return buf;)
}

/* open a file that stays open */
long f_8C0E956E(char *name)
{
    long f;

    g_8C131E66 = 1;
    f = gdFsOpen(name, 0);
    if (f == 0) {
        return 0;
    } else {
        return f;
    }
}

void *f_8C0E95AC(long *f, long from, long n)
{
    long total = n;
    long unk16;
    long unk12;
    long some = 12;
    long stat = 0;
    void *buf = 0;

    g_8C131E50 = from;
    g_8C131E5D = 0;
    f_8C0E8FB8();
    if (f[0] == 0) {
        f_8C0E8FB8();
        return 0;
    }
    g_8C131E54 = total;
    if (g_8C131E60) {
        buf = syMallocMulti(g_8C131E60, total << 11);
    } else {
        buf = syMalloc(total << 11);
    }
    if (buf) {
        g_8C131E58 = buf;
        g_8C131E5C = 1;
        if (total < some) {
            some = total;
        }
        syMemSet32(buf, 0, total << 6);
        gdFsSeek(f[0], from, 1);
        do {
            stat = gdFsRead(f[0], some, buf);
        } while (stat == -21);
        g_8C131E64 = 1;
        g_8C131E50 += some;
        if (g_8C131E50 >= g_8C131E54) {
            g_8C131E64 = 1;
            g_8C131E5D = 1;
        }
    } else {
        return 0;
    }
    return buf;
    return;
}

/* give back what was read */
void f_8C0E96F2(void **p)
{
    if (p[0]) {
        if (g_8C131E60) {
            syFreeMulti(g_8C131E60, p[0]);
            p[0] = 0;
        } else {
            syFree(p[0]);
            p[0] = 0;
        }
    }
}

void *f_8C0E9740(unsigned long size)
{
    void *p;

    if (g_8C131E60) {
        p = syMallocMulti(g_8C131E60, size);
    } else {
        p = syMalloc(size);
    }
    return p;
    return;
}
