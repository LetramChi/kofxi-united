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

extern unsigned long g_frame_start;        /* when the frame started */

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
TASK *task_start(void (*func)(TASK *t), char *name, long prio, long size, TASK *parent);
void task_end(TASK *t);

void behind_clear(void);
void *behind_read_first(char *name, READ *r);
char behind_read_next(READ *r);
void behind_close(READ *r);
void behind_read_task(TASK *t);
void *behind_sectors_start(long *f, long from, long n);

long g_behind_sectors_read = 0;                    /* the sectors read */
long g_behind_sectors_all = 0;                    /* and those of the file */
void *g_behind_buffer = 0;                   /* where it goes */
char g_8C131E5C = 0;                    /* it has memory */
char g_behind_done = 0;                    /* it is all read */
char g_8C131E5E = 1;                    /* how it ended: 1 well, -1 not */
void *g_behind_pool = 0;                   /* the pool to take memory from, or none */
char g_behind_reading = 0;                    /* reading */
char g_8C131E65 = 0;                    /* told to stop */
char g_8C131E66 = 0;                    /* the file stays open */
long g_8C131E68 = 0;                    /* the last file opened */

void behind_clear(void)
{
    g_behind_sectors_read = 0;
    g_behind_sectors_all = 0;
    g_8C131E5C = 0;
    g_behind_buffer = 0;
    g_behind_done = 0;
    g_behind_reading = 0;
}

/* take the memory from this pool */
void behind_pool_set(void *pool)
{
    g_8C131E66 = 0;
    if (pool == 0) {
        g_behind_pool = 0;
    } else {
        g_behind_pool = pool;
    }
}

void behind_pool_none(void)
{
    g_behind_pool = 0;
}

char behind_error(void)
{
    return g_behind_reading;
    return;
}

/* open a file and read its first sectors */
void *behind_open(char *name, READ *r)
{
    void *buf = 0;

    behind_clear();
    buf = behind_read_first(name, r);
    g_8C131E68 = r->file;
    return buf;
    return;
}

void *behind_read_first(char *name, READ *r)
{
    long size = 0;
    long unk16;
    long unk12;
    long n = 12;
    long stat = 0;
    void *buf = 0;

    if (r->file == 0) {
        g_behind_sectors_read = 0;
        r->file = gdFsOpen(name, 0);
        if (r->file == 0) {
            behind_clear();
            return 0;
        }
        gdFsGetFileSize(r->file, &size);
        g_behind_sectors_all = (size + 2047) >> 11;
        if (g_behind_pool) {
            buf = syMallocMulti(g_behind_pool, g_behind_sectors_all << 11);
        } else {
            buf = syMalloc(g_behind_sectors_all << 11);
        }
        if (buf) {
            g_behind_buffer = buf;
            g_8C131E5C = 1;
            if (g_behind_sectors_all < n) {
                n = g_behind_sectors_all;
            }
            do {
                stat = gdFsRead(r->file, n, buf);
            } while (stat == -21);
            g_behind_reading = 1;
            g_behind_sectors_read += n;
            if (g_behind_sectors_read >= g_behind_sectors_all) {
                behind_clear();
                g_behind_reading = 1;
                g_behind_done = 1;
                gdFsClose(r->file);
                r->file = 0;
            }
        } else {
            behind_clear();
            gdFsClose(r->file);
            g_behind_done = 1;
            r->file = 0;
            return 0;
        }
    } else {
        return 0;
    }
    return buf;
    return;
}

char behind_status(READ *r)
{
    char stat;

    stat = behind_read_next(r);
    return stat;
    return;
}

/* the next sectors: 1 when it is all read, -1 when it can't be */
char behind_read_next(READ *r)
{
    long unk32;
    long unk28;
    long got = 0;
    long unk20;
    long unk16;
    long n = 12;
    char *buf = g_behind_buffer;
    char *p;
    long stat;

    if (g_behind_done) {
        return 1;
    }
    if (r->file) {
        if (buf) {
            p = (g_behind_sectors_read << 11) + buf;
            if (g_behind_sectors_all - g_behind_sectors_read < n) {
                n = g_behind_sectors_all - g_behind_sectors_read;
            }
            if (n > 0) {
                do {
                    stat = gdFsRead(r->file, n, p);
                } while (stat == -21);
                if (stat != 0) {
                    return -1;
                }
            }
            g_behind_sectors_read += n;
            if (g_behind_sectors_read >= g_behind_sectors_all) {
                behind_clear();
                g_behind_done = 1;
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

void behind_close(READ *r)
{
    if (r->file) {
        gdFsClose(r->file);
        r->file = 0;
    }
    g_behind_sectors_read = 0;
    g_behind_sectors_all = 0;
    g_8C131E5C = 0;
    g_behind_buffer = 0;
    g_8C131E66 = 0;
}

/* BEHINDREAD_TASK */
void behind_read_task(TASK *t)
{
    unsigned long limit;
    unsigned long start = g_frame_start;
    unsigned long now;
    unsigned long used;
    long stat;
    long unk4 = 0;
    READ *r = t->work;

    if (g_8C131E65) {
        g_behind_buffer = 0;
        r->file = 0;
    } else {
        limit = syTmrMicroToCount(r->limit);
        while ((stat = behind_status(r)) == 0) {
            now = syTmrGetCount();
            used = syTmrDiffCount(start, now);
            if (used >= limit) {
                return;
            }
        }
        if (stat == -1) {
            g_8C131E5E = -1;
        } else {
            g_behind_buffer = 0;
            g_8C131E5E = 1;
        }
    }
    behind_close(r);
    task_end(t);
    g_behind_done = 1;
    g_8C131E65 = 0;
}

char behind_is_done(void)
{
    return g_8C131E5E;
    return;
}

/* read a file behind the game: the memory it will be in */
void *behind_read(char *name, unsigned short prio, long limit)
{
    READ *r;

    g_behind_done = 0;
    r = task_start(behind_read_task, "BEHINDREAD_TASK", prio, 8, 0)->work;
    r->limit = limit;
    r->file = 0;
    g_8C131E65 = 0;
    g_behind_buffer = behind_open(name, r);
    g_8C131E5E = 0;
    PORT_ONLY(return g_behind_buffer;)
    return;
}

void *behind_memory(void)
{
    return g_behind_buffer;
    return;
}

void behind_stop(void)
{
    behind_close((READ *)&g_8C131E68);
    g_8C131E65 = 1;
    g_behind_done = 1;
}

/* n sectors of an open file (it returns what is left in r0) */
void *behind_read_sectors(long *f, long from, long n)
{
    void *buf;

    buf = behind_sectors_start(f, from, n);
    PORT_ONLY(return buf;)
}

/* open a file that stays open */
long behind_file_open(char *name)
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

void *behind_sectors_start(long *f, long from, long n)
{
    long total = n;
    long unk16;
    long unk12;
    long some = 12;
    long stat = 0;
    void *buf = 0;

    g_behind_sectors_read = from;
    g_behind_done = 0;
    behind_clear();
    if (f[0] == 0) {
        behind_clear();
        return 0;
    }
    g_behind_sectors_all = total;
    if (g_behind_pool) {
        buf = syMallocMulti(g_behind_pool, total << 11);
    } else {
        buf = syMalloc(total << 11);
    }
    if (buf) {
        g_behind_buffer = buf;
        g_8C131E5C = 1;
        if (total < some) {
            some = total;
        }
        syMemSet32(buf, 0, total << 6);
        gdFsSeek(f[0], from, 1);
        do {
            stat = gdFsRead(f[0], some, buf);
        } while (stat == -21);
        g_behind_reading = 1;
        g_behind_sectors_read += some;
        if (g_behind_sectors_read >= g_behind_sectors_all) {
            g_behind_reading = 1;
            g_behind_done = 1;
        }
    } else {
        return 0;
    }
    return buf;
    return;
}

/* give back what was read */
void behind_free(void **p)
{
    if (p[0]) {
        if (g_behind_pool) {
            syFreeMulti(g_behind_pool, p[0]);
            p[0] = 0;
        } else {
            syFree(p[0]);
            p[0] = 0;
        }
    }
}

void *behind_take(unsigned long size)
{
    void *p;

    if (g_behind_pool) {
        p = syMallocMulti(g_behind_pool, size);
    } else {
        p = syMalloc(size);
    }
    return p;
    return;
}
