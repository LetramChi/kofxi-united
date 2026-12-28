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
TASK *task_start(void (*func)(TASK *t), const char *name, long a, long b, long c);
void task_end(TASK *t);
void task_set(void (*func)(TASK *t), TASK *t);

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

unsigned long g_file_handles_open = 0;           /* handles open */
unsigned char g_8C12BF44 = 0;           /* the step of the read at once */
unsigned char g_file_queue_end = 0;           /* the queue's end */
unsigned char g_file_queue_begin = 0;           /* the queue's start */

void file_queue_run(void);
void file_slots_clear(void);
void file_load_into(char *name, long *size, void **dst);
void load_file_reading(TASK *t);

/* the file's variables, in the order they have in RAM (8C359FD8-8C35A49C) */
LOADREQ g_8C359FD8[16];                 /* the queue */
long g_file_slots[32];                    /* the files asked for: -1 free, -2 being read, their
                                         * size, or an error (-3 to -5) */
long g_file_slot_handles[32];                    /* the handles open */
unsigned char g_side_pressed[4];

/* reads a whole file with the GD file system; 0 if it is not there */
void *file_read_gd(char *name, long *size)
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
void *file_read_adx(char *name, long *size)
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
void file_queue_frame(void)
{
    file_queue_run();
    njWaitVBlank();
}

/* the queue: opens the file at its start, and takes it out when it is read */
void file_queue_run(void)
{
    long bytes;
    long sct;
    LOADREQ *r;

    if (g_file_queue_end != g_file_queue_begin) {
        r = &g_8C359FD8[g_file_queue_begin];
        if (r->h == 0) {
            if (!(r->h = ADXF_Open(r->name, 0))) {
                *r->size = -3;
                r->h = 0;
                g_file_queue_begin++;
                if (g_file_queue_begin == 16) {
                    g_file_queue_begin = 0;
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
            g_file_queue_begin++;
            if (g_file_queue_begin == 16) {
                g_file_queue_begin = 0;
            }
        }
    }
}

/* puts a file in the queue; its size is -1 while it waits, -2 when the queue is full */
void file_queue_add(char *name, long *size, void **dst)
{
    unsigned char k;

    k = g_file_queue_end;
    g_file_queue_end++;
    if (g_file_queue_end == 16) {
        g_file_queue_end = 0;
    }
    if (g_file_queue_end == g_file_queue_begin) {
        g_file_queue_end = k;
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
void file_slots_close(void)
{
    long i;

    for (i = 0; i < 32; i++) {
        if (g_file_slot_handles[i]) {
            ADXF_Close(g_file_slot_handles[i]);
            g_file_slot_handles[i] = 0;
        }
    }
    file_slots_clear();
    g_file_handles_open = 0;
}

/* frees the slots */
void file_slots_clear(void)
{
    long i;

    for (i = 0; i < 32; i++) {
        g_file_slots[i] = -1;
    }
    for (i = 0; i < 32; i++) {
        g_file_slot_handles[i] = 0;
    }
    g_file_handles_open = 0;
}

/* how many slots are free */
char file_slots_free_count(void)
{
    long i;
    char n;

    n = 0;
    for (i = 0; i < 32; i++) {
        if (g_file_slots[i] == -1) {
            n++;
        }
    }
    return n;
}

/* a free slot, -1 if none */
long file_slot_find(void)
{
    long i;

    for (i = 0; i < 32; i++) {
        if (g_file_slots[i] == -1) {
            return i;
        }
    }
    return -1;
}

/* how the slots from a to b are doing: -1 all free, -2 one is being read, -3 to -5 an error,
 * -6 all read */
char file_slots_status(unsigned char a, unsigned char b)
{
    long i;
    char r;

    r = -1;
    for (i = a; i <= b; i++) {
        if (g_file_slots[i] == -2) {
            r = -2;
        } else {
            if (g_file_slots[i] == -3) {
                return -3;
            } else if (g_file_slots[i] == -4) {
                return -4;
            } else if (g_file_slots[i] == -5) {
                return -5;
            } else if (r != -2 && g_file_slots[i] != -1) {
                r = -6;
            }
        }
    }
    return r;
}

/* the same for a list of slots: -1 all free, -2 one is being read, 0 otherwise (the second
 * test reads the slot of the count, not of the list) */
char file_slots_status_of(unsigned short n, ...)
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
        if (g_file_slots[ids[i]] == -2) {
            r = -2;
        } else if (g_file_slots[i] != -1 && r == -1) {
            r = 0;
        }
    }
    return r;
}

/* a frame of a file's reading: 32 sectors, the rest, then 1 when the drive is done. After 30
 * frames without the drive it closes the file and asks for it again. */
char file_read_step(LOADREQ *r)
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
                    file_load_into(r->name, r->size, r->dst);
                    g_file_handles_open--;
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
                    file_load_into(r->name, r->size, r->dst);
                    g_file_handles_open--;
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
                    file_load_into(r->name, r->size, r->dst);
                    g_file_handles_open--;
                } else {
                }
            }
        }
        break;
    }
    return 0;
}

/* "LoadFile" while it reads */
void load_file_reading(TASK *t)
{
    long bytes;
    long sct;
    LOADREQ *r;

    r = t->work;
    if (file_read_step(r)) {
        bytes = (sct = ADXF_GetFsizeSct(r->h)) * 2048;
        if (r->size) {
            *r->size = bytes;
        }
        ADXF_Close(r->h);
        task_end(t);
        if (g_file_handles_open > 0) {
            g_file_slot_handles[--g_file_handles_open] = 0;
        }
    }
    if (r->tries > 30) {
        task_end(t);
    }
}

/* "LoadFile": waits its turn (one file at a time), opens the file and gets its memory */
void load_file_task(TASK *t)
{
    long tries;
    long bytes;
    long unused;
    LOADREQ *r;

    tries = 0;
    if (g_file_handles_open < 1) {
        r = t->work;
        for (;;) {
            if (!(r->h = ADXF_Open(r->name, 0))) {
                if (tries > 3) {
                    if (r->size) {
                        *r->size = -4;
                    }
                    task_end(t);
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
                file_read_step(r);
            } else {
                *r->size = -5;
            }
            break;
        case 1:
            file_read_step(r);
            break;
        }
        g_file_slot_handles[g_file_handles_open] = r->h;
        g_file_handles_open++;
        task_set(load_file_reading, t);
    }
}

/* asks for a file with a "LoadFile" task; its size is -2 until it is read */
void file_load(char *name, long *size, void **dst)
{
    TASK *t;
    LOADREQ *r;

    if (!(t = task_start(load_file_task, "LoadFile", 63, 60, 0))) {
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
void file_load_into(char *name, long *size, void **dst)
{
    TASK *t;
    LOADREQ *r;

    if (!(t = task_start(load_file_task, "LoadFile", 63, 60, 0))) {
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
