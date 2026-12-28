/* unpack.c - the game's compression. A size, and then groups of eight pieces with a byte of
 * flags before: a byte as it is, or up to sixteen copied from the last sixteen written. All at
 * once, in a task that stops when its time in the frame is over, or by calls that go on where
 * they left it
 * @base 8C0EBED0 */
#include "kofxi.h"

typedef struct TASK {
    void (*func)(struct TASK *t);
    char unk4[12];
    void *work;                 /* 16 */
} TASK;

/* what is packed */
typedef struct {
    long size;                  /* 0: its size unpacked */
    unsigned char data[4];      /* 4 */
} PACKED;

/* what the task works with */
typedef struct {
    char b0;
    long left;                  /* 4: the bytes to write */
    unsigned char *src;         /* 8 */
    unsigned char *dst;         /* 12 */
    unsigned long limit;        /* 16: how much of the frame it may use */
    long l20;
    void (*done)(void);         /* 24: called at the end */
} UNPACK;

typedef struct {
    char unk0[348];
    PACKED *l348;                /* 348: what to unpack */
    unsigned char *l352;        /* 352: and where it is now */
    char unk356;
    unsigned char b357;         /* 357: 1 done, 2 no memory */
} SCREEN;

extern SCREEN g_screen;
extern unsigned long g_frame_start;        /* when the frame started */
extern char g_8C36A005;                 /* the same byte as the screen's 357 */

void *syMalloc(unsigned long size);
void *syMallocMulti(void *pool, unsigned long size);
void syMemSet32(void *p, unsigned long v, long n);
unsigned long syTmrGetCount(void);
unsigned long syTmrDiffCount(unsigned long a, unsigned long b);
TASK *task_start(void (*func)(TASK *t), char *name, long prio, long size, TASK *parent);
void task_end(TASK *t);
void task_set(void (*func)(TASK *t), TASK *t);

void unpack_task(TASK *t);
void unpack_nothing(TASK *t);

/* the lengths of a copy */
const unsigned char g_8C113758[16] = { 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };

char g_8C13219C = 0;                    /* told to stop */
PACKED *g_8C1321A0 = 0;
unsigned char *g_8C1321A4 = 0;
PACKED *g_8C1321A8 = 0;
unsigned char *g_8C1321AC = 0;

/* the file's variables, in the order they have in RAM (8C36A4B0-8C36A4C0) */
unsigned char *g_unpacker_from;              /* where each of the two unpackers by calls is */
long g_8C36A4B4;
unsigned char *g_unpacker_pool_from;
long g_8C36A4BC;

void unpack_stop(void)
{
    g_8C36A005 = 1;
}

/* whether it is done */
char unpack_is_done(void)
{
    return g_8C36A005 & 1;
    return;
}

/* unpack it all at once */
void *unpack_lz(PACKED *p)
{
    void *buf = 0;
    unsigned char *src;
    unsigned char *dst;
    unsigned char *from;
    PACKED *head;
    unsigned char i;
    unsigned char n;
    unsigned char flags;
    unsigned char code;
    unsigned long size;

    if (p) {
        head = p;
        size = (head->size + 32) & ~31;
        buf = syMalloc(size);
        if (buf) {
            src = head->data;
            dst = buf;
            do {
                flags = *src++;
                for (i = 0; i < 8; i++) {
                    if (flags & 128) {
                        code = *src++;
                        from = dst - (16 - ((code >> 4) & 15));
                        n = g_8C113758[code & 15];
                        head->size -= n;
                        switch (n) {
                        case 16:
                            *dst++ = *from++;
                        case 15:
                            *dst++ = *from++;
                        case 14:
                            *dst++ = *from++;
                        case 13:
                            *dst++ = *from++;
                        case 12:
                            *dst++ = *from++;
                        case 11:
                            *dst++ = *from++;
                        case 10:
                            *dst++ = *from++;
                        case 9:
                            *dst++ = *from++;
                        case 8:
                            *dst++ = *from++;
                        case 7:
                            *dst++ = *from++;
                        case 6:
                            *dst++ = *from++;
                        case 5:
                            *dst++ = *from++;
                        case 4:
                            *dst++ = *from++;
                        case 3:
                            *dst++ = *from++;
                        case 2:
                            *dst++ = *from++;
                        case 1:
                            *dst++ = *from;
                        }
                    } else {
                        *dst++ = *src++;
                        head->size--;
                    }
                    flags = flags << 1;
                }
            } while (head->size > 0);
        }
    }
    return buf;
    return;
}

/* unpack it in a task, in new memory */
void *unpack_start(PACKED *p, unsigned long limit)
{
    UNPACK *w;
    PACKED *head = p;
    SCREEN *s;
    long size = head->size;
    void *buf;

    buf = syMalloc((size + 32) & ~31);
    g_8C13219C = 0;
    if (buf) {
        g_8C13219C = 0;
        s = &g_screen;
        syMemSet32(buf, 0, (unsigned long)((size + 32) & ~31) >> 5);
        w = task_start(unpack_task, "DECORD_TASK", 255, 28, 0)->work;
        w->b0 = 0;
        w->left = size;
        w->src = head->data;
        w->dst = buf;
        w->limit = limit;
        w->done = 0;
        s->b357 = 0;
    } else {
        return 0;
    }
    return buf;
    return;
}

/* the same in a pool's memory, calling a function at the end */
void *unpack_start_pool(PACKED *p, unsigned long limit, void *pool, void (*done)(void))
{
    UNPACK *w;
    PACKED *head = p;
    SCREEN *s;
    long size = head->size;
    void *buf;

    buf = syMallocMulti(pool, (size + 32) & ~31);
    if (buf) {
        g_8C13219C = 0;
        s = &g_screen;
        syMemSet32(buf, 0, (unsigned long)((size + 32) & ~31) >> 5);
        w = task_start(unpack_task, "DECORD_TASK", 255, 28, 0)->work;
        w->b0 = 0;
        w->left = size;
        w->src = head->data;
        w->dst = buf;
        w->limit = limit;
        w->done = done;
        s->b357 = 0;
    } else {
        return 0;
    }
    return buf;
    return;
}

/* the task's first step when the screen has what to unpack */
void unpack_task_of_screen(TASK *t)
{
    UNPACK *w = t->work;
    PACKED *head;
    void *buf;
    SCREEN *s = &g_screen;

    head = s->l348;
    s->l348 = 0;
    w->left = head->size;
    buf = syMalloc((head->size + 32) & ~31);
    if (buf == 0) {
        s->b357 |= 2;
        task_set(unpack_nothing, t);
    } else {
        s->l352 = buf;
        w->dst = buf;
        w->src = head->data;
        task_set(unpack_task, t);
    }
}

/* stop it */
void unpack_cancel(void)
{
    g_8C13219C = 1;
    g_8C36A005 |= 1;
}

/* one of the eight pieces */
#define PIECE \
    if (flags & 128) { \
        code = *src++; \
        from = dst - (16 - ((code >> 4) & 15)); \
        n = g_8C113758[code & 15]; \
        w->left -= n; \
        switch (n) { \
        case 16: \
            *dst++ = *from++; \
        case 15: \
            *dst++ = *from++; \
        case 14: \
            *dst++ = *from++; \
        case 13: \
            *dst++ = *from++; \
        case 12: \
            *dst++ = *from++; \
        case 11: \
            *dst++ = *from++; \
        case 10: \
            *dst++ = *from++; \
        case 9: \
            *dst++ = *from++; \
        case 8: \
            *dst++ = *from++; \
        case 7: \
            *dst++ = *from++; \
        case 6: \
            *dst++ = *from++; \
        case 5: \
            *dst++ = *from++; \
        case 4: \
            *dst++ = *from++; \
        case 3: \
            *dst++ = *from++; \
        case 2: \
            *dst++ = *from++; \
        case 1: \
            *dst++ = *from; \
        } \
    } else { \
        *dst++ = *src++; \
        w->left--; \
    } \
    flags <<= 1;

/* DECORD_TASK */
void unpack_task(TASK *t)
{
    UNPACK *w;
    unsigned char *src;
    unsigned char *dst;
    unsigned char *from;
    unsigned char flags;
    unsigned char code;
    unsigned short n;
    SCREEN *s;
    unsigned long limit;
    unsigned long start = g_frame_start;
    unsigned long used;

    s = &g_screen;
    if (g_8C13219C) {
        s->b357 |= 1;
        task_end(t);
        w->limit = 0;
        w->l20 = 0;
        w->left = 0;
        w->b0 = 0;
        w->done = 0;
        w->src = 0;
        return;
    }
    w = t->work;
    limit = w->limit;
    src = w->src;
    dst = w->dst;
    while (1) {
        flags = *src++;
        PIECE
        PIECE
        PIECE
        PIECE
        PIECE
        PIECE
        PIECE
        PIECE
        if (w->left <= 0) {
            w->dst = dst;
            w->src = src;
            s->b357 |= 1;
            task_end(t);
            if (w->done) {
                w->done();
            }
            w->limit = 0;
            w->l20 = 0;
            w->left = 0;
            w->b0 = 0;
            w->done = 0;
            w->src = 0;
            return;
        }
        used = syTmrDiffCount(start, syTmrGetCount());
        if (used >= limit) {
            w->dst = dst;
            w->src = src;
            break;
        }
    }
}

void unpack_nothing(TASK *t)
{
}

#undef PIECE
#define PIECE \
    if (flags & 128) { \
        code = *g_8C1321A4++; \
        from = g_unpacker_from - (16 - ((code >> 4) & 15)); \
        n = g_8C113758[code & 15]; \
        g_8C36A4B4 -= n; \
        switch (n) { \
        case 16: \
            *g_unpacker_from++ = *from++; \
        case 15: \
            *g_unpacker_from++ = *from++; \
        case 14: \
            *g_unpacker_from++ = *from++; \
        case 13: \
            *g_unpacker_from++ = *from++; \
        case 12: \
            *g_unpacker_from++ = *from++; \
        case 11: \
            *g_unpacker_from++ = *from++; \
        case 10: \
            *g_unpacker_from++ = *from++; \
        case 9: \
            *g_unpacker_from++ = *from++; \
        case 8: \
            *g_unpacker_from++ = *from++; \
        case 7: \
            *g_unpacker_from++ = *from++; \
        case 6: \
            *g_unpacker_from++ = *from++; \
        case 5: \
            *g_unpacker_from++ = *from++; \
        case 4: \
            *g_unpacker_from++ = *from++; \
        case 3: \
            *g_unpacker_from++ = *from++; \
        case 2: \
            *g_unpacker_from++ = *from++; \
        case 1: \
            *g_unpacker_from++ = *from; \
        } \
    } else { \
        *g_unpacker_from++ = *g_8C1321A4++; \
        g_8C36A4B4--; \
    } \
    flags <<= 1;

/* unpack until the time is over: call it again until it does not return 0 */
void *unpack_in_time(PACKED *p, void **buf, unsigned long limit)
{
    unsigned char *from;
    unsigned char flags;
    unsigned char code;
    long n;
    unsigned long size;
    unsigned long start = g_frame_start;
    unsigned long used;
    unsigned long now;

    if (*buf == 0) {
        g_8C1321A0 = p;
        g_8C36A4B4 = g_8C1321A0->size;
        size = (g_8C36A4B4 + 32) & ~31;
        *buf = syMalloc(size);
        g_8C1321A4 = &g_8C1321A0->data[0];
        g_unpacker_from = *buf;
    }
    if (*buf == 0) {
        return 0;
    }
    while (1) {
        flags = *g_8C1321A4++;
        PIECE
        PIECE
        PIECE
        PIECE
        PIECE
        PIECE
        PIECE
        PIECE
        if (g_8C36A4B4 <= 0) {
            g_8C1321A4 = 0;
            return *buf;
        }
        now = syTmrGetCount();
        used = syTmrDiffCount(start, now);
        if (used >= limit) {
            return 0;
        }
    }
}

#undef PIECE
#define PIECE \
    if (flags & 128) { \
        code = *g_8C1321AC++; \
        from = g_unpacker_pool_from - (16 - ((code >> 4) & 15)); \
        n = g_8C113758[code & 15]; \
        g_8C36A4BC -= n; \
        switch (n) { \
        case 16: \
            *g_unpacker_pool_from++ = *from++; \
        case 15: \
            *g_unpacker_pool_from++ = *from++; \
        case 14: \
            *g_unpacker_pool_from++ = *from++; \
        case 13: \
            *g_unpacker_pool_from++ = *from++; \
        case 12: \
            *g_unpacker_pool_from++ = *from++; \
        case 11: \
            *g_unpacker_pool_from++ = *from++; \
        case 10: \
            *g_unpacker_pool_from++ = *from++; \
        case 9: \
            *g_unpacker_pool_from++ = *from++; \
        case 8: \
            *g_unpacker_pool_from++ = *from++; \
        case 7: \
            *g_unpacker_pool_from++ = *from++; \
        case 6: \
            *g_unpacker_pool_from++ = *from++; \
        case 5: \
            *g_unpacker_pool_from++ = *from++; \
        case 4: \
            *g_unpacker_pool_from++ = *from++; \
        case 3: \
            *g_unpacker_pool_from++ = *from++; \
        case 2: \
            *g_unpacker_pool_from++ = *from++; \
        case 1: \
            *g_unpacker_pool_from++ = *from; \
        } \
    } else { \
        *g_unpacker_pool_from++ = *g_8C1321AC++; \
        g_8C36A4BC--; \
    } \
    flags <<= 1;

/* the same in a pool's memory; done says when it is over */
void *unpack_in_time_pool(PACKED *p, void *buf, unsigned long limit, void *pool, char *done)
{
    unsigned char *from;
    unsigned char flags;
    unsigned char code;
    long n;
    unsigned long size;
    unsigned long start = g_frame_start;
    unsigned long used;
    unsigned long now;

    if (buf == 0) {
        g_8C1321A8 = p;
        g_8C36A4BC = g_8C1321A8->size;
        size = (g_8C36A4BC + 32) & ~31;
        buf = syMallocMulti(pool, size);
        g_8C1321AC = &g_8C1321A8->data[0];
        g_unpacker_pool_from = buf;
    }
    if (buf == 0) {
        *done = 1;
        return 0;
    }
    while (1) {
        flags = *g_8C1321AC++;
        PIECE
        PIECE
        PIECE
        PIECE
        PIECE
        PIECE
        PIECE
        PIECE
        if (g_8C36A4BC <= 0) {
            g_8C1321AC = 0;
            *done = 1;
            return buf;
        }
        now = syTmrGetCount();
        used = syTmrDiffCount(start, now);
        if (used >= limit) {
            *done = 0;
            return buf;
        }
    }
}
