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

extern unsigned int D_009BDA28;        /* when the frame started */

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
TASK *func_00155B50(void (*func)(TASK *t), char *name, int prio, int size, TASK *parent);
void func_00155CA0(TASK *t);

void f_8C0E8FB8(void);
void *f_8C0E9080(char *name, READ *r);
char f_8C0E9238(READ *r);
void func_00163D80(READ *r);
void f_8C0E93B0(TASK *t);
void *f_8C0E95AC(int *f, int from, int n);

int D_009B4798 = 0;                    /* the sectors read */
int D_009B47A0 = 0;                    /* and those of the file */
void *D_009B47A8 = 0;                   /* where it goes */
char D_009B47B0 = 0;                    /* it has memory */
char D_009B47B8 = 0;                    /* it is all read */
char D_00361F10 = 1;                    /* how it ended: 1 well, -1 not */
void *D_009B47C0 = 0;                   /* the pool to take memory from, or none */
char D_009B47C8 = 0;                    /* told to stop */
char D_009B47D0 = 0;                    /* the file stays open */
int D_009B47D8 = 0;                    /* the last file opened */

/* take the memory from this pool */
void func_00163D40(void *pool)
{
    D_009B47D0 = 0;
    if (pool == 0) {
        D_009B47C0 = 0;
    } else {
        D_009B47C0 = pool;
    }
}

void func_00163D70(void)
{
    D_009B47C0 = 0;
}

void func_00163D80(READ *r)
{
    if (r->file) {
        ADXF_Close(r->file);
        r->file = 0;
    }
    D_009B4798 = 0;
    D_009B47A0 = 0;
    D_009B47B0 = 0;
    D_009B47A8 = 0;
    D_009B47D0 = 0;
}

char func_00163DE0(void)
{
    return D_00361F10;
    return;
}

void *func_00163DF0(void)
{
    return D_009B47A8;
    return;
}

void func_00163E00(void)
{
    func_00163D80((READ *)&D_009B47D8);
    D_009B47C8 = 1;
    D_009B47B8 = 1;
}

/* open a file that stays open */
int func_00163E40(char *name)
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
