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
TASK *task_start(void (*func)(TASK *t), const char *name, int a, int b, int c);
void task_end(TASK *t);
void object_set_function(void (*func)(TASK *t), TASK *t);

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

unsigned int g_file_handles_open = 0;           /* handles open */

void file_queue_run(void);
void file_slots_clear(void);
void file_load_into(char *name, int *size, void **dst);
void load_file_reading(TASK *t);
int g_file_slots[32];                    /* the files asked for: -1 free, -2 being read, their
                                         * size, or an error (-3 to -5) */
int g_file_slot_handles[32];                    /* the handles open */

#ifdef NON_MATCHING
/* probably 0x163C50, not matching yet */
/* a frame of the queue, for loops that wait */
void file_queue_frame(void)
{
    file_queue_run();
    njWaitVBlank();
}
#endif

/* closes every handle and frees the slots */
void file_slots_close(void)
{
    int i;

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
    int i;

    for (i = 0; i < 32; i++) {
        g_file_slots[i] = -1;
    }
    for (i = 0; i < 32; i++) {
        g_file_slot_handles[i] = 0;
    }
    g_file_handles_open = 0;
}

/* how the slots from a to b are doing: -1 all free, -2 one is being read, -3 to -5 an error,
 * -6 all read */
char file_slots_status(unsigned char a, unsigned char b)
{
    int i;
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

/* "LoadFile": waits its turn (one file at a time), opens the file and gets its memory */
extern int sceCdDiskReady(int k);
extern int disc_file_find(char *name, int *lsn, int *k, int *n);
extern int sceCdRead(int lsn, int n, void *buf, unsigned char *mode);
extern void syFree_as2(void *p);
extern void *syMalloc_as2(int size);
extern void file_read_wait(TASK *t);
void file_read_begin(TASK *t)
{
    int lsn;
    int k;
    int n;
    unsigned char mode[3];
    LOADREQ *r;
    int bytes;
    void *buf;

    if (g_file_handles_open) {
        return;
    }
    if (sceCdDiskReady(1) == 6) {
        return;
    }
    r = t->work;
    if (disc_file_find(r->name, &lsn, &k, &n) < 0) {
        *(int *)1 = 1;
    }
    r->sct = n;
    r->off = 0;
    bytes = r->sct * 2048;
    switch (r->mode) {
    case 0:
        if (*r->dst) {
            syFree_as2(*r->dst);
            *r->dst = 0;
        }
        buf = syMalloc_as2(bytes);
        if (!buf) {
            return;
        }
        break;
    case 1:
        buf = *r->dst;
        break;
    }
    mode[2] = 0;
    g_file_handles_open++;
    mode[0] = 30;
    mode[1] = 1;
    r->tries = 0;
    *r->dst = buf;
    while (sceCdRead(lsn, n, buf, mode) == 0) {
    }
    object_set_function(file_read_wait, t);
}

void file_read_begin(TASK *t);

/* asks for a file with a "LoadFile" task; its size is -2 until it is read */
void file_load(char *name, int *size, void **dst)
{
    TASK *t;
    LOADREQ *r;

    if (!(t = task_start(file_read_begin, "LoadFile", 63, 60, 0))) {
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
void file_load_into(char *name, int *size, void **dst)
{
    TASK *t;
    LOADREQ *r;

    if (!(t = task_start(file_read_begin, "LoadFile", 63, 60, 0))) {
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
