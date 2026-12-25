/* loader.c - reading files from the disc: at once (GD file system or ADX), through a queue of
 * 16 requests read one a frame, and with "LoadFile" tasks that read 32 sectors a frame; and
 * the 32 slots that tell how each file the game asked for is doing.
 */
#include "game/kofxi.h"
#include "game/lib.h"

typedef struct {
    int unk[4];
    void *work;
} TASK;

int gdFsOpen(char *name, void *dir);
int gdFsGetFileSize(int fh, int *size);
int gdFsRead(int fh, int nsct, void *buf);
void ADXF_Close(int fh);
int ADXF_Open(char *name, void *atr);
int ADXF_GetFsizeSct(int fh);
int ADXF_ReadNw32(int fh, int nsct, void *buf);
int ADXF_GetStat(int fh);
void ADXF_Close(int fh);
void *syMalloc(int size);
void syFree(void *p);
void syMemSet(void *p, int c, int n);
void njWaitVBlank(void);
char *strcpy(char *d, const char *s);
TASK *func_00155B50(void (*func)(TASK *t), const char *name, int a, int b, int c);
void func_00155CA0(TASK *t);
void func_00155DA0(void (*func)(TASK *t), TASK *t);

/* a file being read */
typedef struct {
    int h;                     /* 0: its ADX handle */
    char name[32];              /* 4 */
    void **dst;                 /* 36: where its memory goes */
    int *size;                 /* 40: where its size goes (negative while it is not read) */
    unsigned char mode;         /* 44: 1 = the memory is there already */
    char unk45[3];
    unsigned int sct;          /* 48: sectors left */
    int off;                   /* 52: bytes read */
    unsigned short tries;       /* 56: frames waiting for the drive */
    char unk58[2];
} LOADREQ;

unsigned int D_009BD3A0 = 0;           /* handles open */

void f_8C0A9A7C(void);
void func_00197FF0(void);
void func_00198200(char *name, int *size, void **dst);
void f_8C0AA158(TASK *t);
int D_009BD430[32];                    /* the files asked for: -1 free, -2 being read, their
                                         * size, or an error (-3 to -5) */
int D_009BD3B0[32];                    /* the handles open */

#ifdef NON_MATCHING
/* probably 0x163C50, not matching yet */
/* a frame of the queue, for loops that wait */
void f_8C0A9A64(void)
{
    f_8C0A9A7C();
    njWaitVBlank();
}
#endif

/* closes every handle and frees the slots */
void func_00197F80(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (D_009BD3B0[i]) {
            ADXF_Close(D_009BD3B0[i]);
            D_009BD3B0[i] = 0;
        }
    }
    func_00197FF0();
    D_009BD3A0 = 0;
}

/* frees the slots */
void func_00197FF0(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        D_009BD430[i] = -1;
    }
    for (i = 0; i < 32; i++) {
        D_009BD3B0[i] = 0;
    }
    D_009BD3A0 = 0;
}

/* how the slots from a to b are doing: -1 all free, -2 one is being read, -3 to -5 an error,
 * -6 all read */
char func_00198080(unsigned char a, unsigned char b)
{
    int i;
    char r;

    r = -1;
    for (i = a; i <= b; i++) {
        if (D_009BD430[i] == -2) {
            r = -2;
        } else {
            if (D_009BD430[i] == -3) {
                return -3;
            } else if (D_009BD430[i] == -4) {
                return -4;
            } else if (D_009BD430[i] == -5) {
                return -5;
            } else if (r != -2 && D_009BD430[i] != -1) {
                r = -6;
            }
        }
    }
    return r;
}

/* "LoadFile": waits its turn (one file at a time), opens the file and gets its memory */
extern int func_0011C188(int k);
extern int func_001A4270(char *name, int *lsn, int *k, int *n);
extern int func_0011C3A8(int lsn, int n, void *buf, unsigned char *mode);
extern void func_001A4DB0(void *p);
extern void *func_001A4B80(int size);
extern void func_0032C930(TASK *t);
void func_0032CA40(TASK *t)
{
    int lsn;
    int k;
    int n;
    unsigned char mode[3];
    LOADREQ *r;
    int bytes;
    void *buf;

    if (D_009BD3A0) {
        return;
    }
    if (func_0011C188(1) == 6) {
        return;
    }
    r = t->work;
    if (func_001A4270(r->name, &lsn, &k, &n) < 0) {
        *(int *)1 = 1;
    }
    r->sct = n;
    r->off = 0;
    bytes = r->sct * 2048;
    switch (r->mode) {
    case 0:
        if (*r->dst) {
            func_001A4DB0(*r->dst);
            *r->dst = 0;
        }
        buf = func_001A4B80(bytes);
        if (!buf) {
            return;
        }
        break;
    case 1:
        buf = *r->dst;
        break;
    }
    mode[2] = 0;
    D_009BD3A0++;
    mode[0] = 30;
    mode[1] = 1;
    r->tries = 0;
    *r->dst = buf;
    while (func_0011C3A8(lsn, n, buf, mode) == 0) {
    }
    func_00155DA0(func_0032C930, t);
}

void func_0032CA40(TASK *t);

/* asks for a file with a "LoadFile" task; its size is -2 until it is read */
void func_00198140(char *name, int *size, void **dst)
{
    TASK *t;
    LOADREQ *r;

    if (!(t = func_00155B50(func_0032CA40, "LoadFile", 63, 60, 0))) {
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
void func_00198200(char *name, int *size, void **dst)
{
    TASK *t;
    LOADREQ *r;

    if (!(t = func_00155B50(func_0032CA40, "LoadFile", 63, 60, 0))) {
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
