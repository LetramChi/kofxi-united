/* behind.c - reading a file from the disc behind the game: opened at once, read twelve sectors
 * at a time by a task that stops when its time in the frame is over. And a file read by parts
 * From kofxi-atomiswave's src/game/behind.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct TASK {
    void (*func)(struct TASK *t);
    char unk4[12];
    void *work;                 /* 16 */
} TASK;

/* what the task works with */
typedef struct {
    int file;                  /* 0: the file, 0 when closed */
    int limit;                 /* 4: microseconds of the frame it may read until */
} READ;

extern unsigned int g_frame_start;        /* when the frame started */

int gdFsOpen(char *name, void *dir);
void ADXF_Close(int f);
int gdFsGetFileSize(int f, int *size);
int gdFsRead(int f, int n, void *buf);
int gdFsSeek(int f, int off, int whence);
void *syMalloc(unsigned int size);
void syFree(void *p);
void *syMallocMulti(void *pool, unsigned int size);
void syFreeMulti(void *pool, void *p);
void syMemSet32(void *p, unsigned int v, int n);
unsigned int syTmrGetCount(void);
unsigned int syTmrDiffCount(unsigned int a, unsigned int b);
unsigned int syTmrMicroToCount(int us);
TASK *task_start(void (*func)(TASK *t), char *name, int prio, int size, TASK *parent);
void task_end(TASK *t);

void behind_clear(void);
void *behind_read_first(char *name, READ *r);
char behind_read_next(READ *r);
void behind_close(READ *r);
void behind_read_task(TASK *t);
void *behind_sectors_start(int *f, int from, int n);

int g_behind_sectors_read = 0;                    /* the sectors read */
int g_behind_sectors_all = 0;                    /* and those of the file */
void *g_behind_buffer = 0;                   /* where it goes */
char D_009B47B0 = 0;                    /* it has memory */
char g_behind_done = 0;                    /* it is all read */
char D_00361F10 = 1;                    /* how it ended: 1 well, -1 not */
void *g_behind_pool = 0;                   /* the pool to take memory from, or none */
char D_009B47C8 = 0;                    /* told to stop */
char D_009B47D0 = 0;                    /* the file stays open */
int D_009B47D8 = 0;                    /* the last file opened */

/* take the memory from this pool */
void behind_pool_set(void *pool)
{
    D_009B47D0 = 0;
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

void behind_close(READ *r)
{
    if (r->file) {
        ADXF_Close(r->file);
        r->file = 0;
    }
    g_behind_sectors_read = 0;
    g_behind_sectors_all = 0;
    D_009B47B0 = 0;
    g_behind_buffer = 0;
    D_009B47D0 = 0;
}

char behind_is_done(void)
{
    return D_00361F10;
    return;
}

void *behind_memory(void)
{
    return g_behind_buffer;
    return;
}

void behind_stop(void)
{
    behind_close((READ *)&D_009B47D8);
    D_009B47C8 = 1;
    g_behind_done = 1;
}

/* open a file that stays open */
int behind_file_open(char *name)
{
    int f;

    D_009B47D0 = 1;
    f = gdFsOpen(name, 0);
    if (f == 0) {
        return 0;
    } else {
        return f;
    }
}
