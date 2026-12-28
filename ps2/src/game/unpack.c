/* unpack.c - the game's compression. A size, and then groups of eight pieces with a byte of
 * flags before: a byte as it is, or up to sixteen copied from the last sixteen written. All at
 * once, in a task that stops when its time in the frame is over, or by calls that go on where
 * they left it
 * From kofxi-atomiswave's src/game/unpack.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct TASK {
    void (*func)(struct TASK *t);
    char unk4[12];
    void *work;                 /* 16 */
} TASK;

/* what is packed */
typedef struct {
    int size;                  /* 0: its size unpacked */
    unsigned char data[4];      /* 4 */
} PACKED;

/* what the task works with */
typedef struct {
    char b0;
    int left;                  /* 4: the bytes to write */
    unsigned char *src;         /* 8 */
    unsigned char *dst;         /* 12 */
    unsigned int limit;        /* 16: how much of the frame it may use */
    int l20;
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
extern unsigned int g_frame_start;        /* when the frame started */
extern unsigned char D_009BAF65;                 /* the same byte as the screen's 357 */

void *syMalloc(unsigned int size);
void *syMallocMulti(void *pool, unsigned int size);
void syMemSet32(void *p, unsigned int v, int n);
unsigned int syTmrGetCount(void);
unsigned int syTmrDiffCount(unsigned int a, unsigned int b);
TASK *task_start(void (*func)(TASK *t), char *name, int prio, int size, TASK *parent);
void task_end(TASK *t);
void object_set_function(void (*func)(TASK *t), TASK *t);

void unpack_task(TASK *t);
void unpack_nothing(TASK *t);

/* the lengths of a copy */
extern const unsigned char D_003DE930[16];

char D_009BD4B0 = 0;                    /* told to stop */
extern PACKED *g_8C1321A0;
extern unsigned char *g_8C1321A4;

/* the file's variables, in the order they have in RAM (8C36A4B0-8C36A4C0) */
unsigned char *g_8C36A4B0;              /* where each of the two unpackers by calls is */
int g_8C36A4B4;

void unpack_stop(void)
{
    D_009BAF65 = 1;
}

/* whether it is done */
char unpack_is_done(void)
{
    return D_009BAF65 & 1;
    return;
}

/* unpack it all at once */
void *unpack_lz(PACKED *p)
{
    void *buf = 0;
    char *src;
    unsigned char *dst;
    char *from;
    PACKED *head;
    unsigned char i;
    unsigned char n;
    unsigned char flags;
    unsigned char code;
    unsigned int size;
    if (p) {
        head = (PACKED *)&p->size;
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
                        n = D_003DE930[code & 15];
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
}

void *syMallocMulti_as2(void *heap, unsigned int size);
/* unpack it in a task, in new memory */
void *unpack_start(PACKED *p, unsigned int limit, void *heap, void (*done)(void))
{
    PACKED *head = (PACKED *)((int)p + 0);
    UNPACK *w;
    unsigned int size = head->size;
    void *buf;
    unsigned int room;
    room = (size + 32) & ~31;
    buf = syMallocMulti_as2(heap, room);
    if (buf) {
        D_009BD4B0 = 0;
        syMemSet32(buf, 0, room >> 5);
        w = task_start(unpack_task, "DECORD_TASK", 255, 28, 0)->work;
        w->b0 = 0;
        w->left = size;
        w->src = head->data;
        w->dst = buf;
        w->limit = limit;
        w->done = done;
        g_screen.b357 = 0;
    } else {
        return 0;
    }
    return buf;
}

#ifdef NON_MATCHING
/* 0x1985D0, not matching yet */
/* the same in a pool's memory, calling a function at the end */
void *unpack_start(PACKED *p, unsigned int limit, void *pool, void (*done)(void))
{
    UNPACK *w;
    PACKED *head = p;
    SCREEN *s;
    int size = head->size;
    void *buf;

    buf = syMallocMulti(pool, (size + 32) & ~31);
    if (buf) {
        D_009BD4B0 = 0;
        s = &g_screen;
        syMemSet32(buf, 0, (unsigned int)((size + 32) & ~31) >> 5);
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
#endif

/* stop it */
void unpack_cancel(void)
{
    D_009BD4B0 = 1;
    D_009BAF65 |= 1;
}

/* DECORD_TASK */
/* one of the eight pieces: a byte as it is, or up to 16 bytes from the 16 before */
#define PIECE1(k) \
    if (w->left > 0) { \
        if ((unsigned char)(flags << (k)) & 0x80) { \
            code = (unsigned char)*src++; \
            from = dst - (16 - ((code >> 4) & 15)); \
            n = D_003DE930[code & 15]; \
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
            case 0: \
                break; \
            } \
        } else { \
            *dst++ = *src++; \
            w->left--; \
        } \
    }
/* DECORD_TASK */
void unpack_task(TASK *t)
{
    unsigned char flags;
    UNPACK *e;
    int n;
    char *src;
    char *from;
    int code;
    char *dst;
    unsigned int limit;
    unsigned int start = g_frame_start;
    SCREEN *s;
    UNPACK *w;

    s = &g_screen;
    if (D_009BD4B0) {
        s->b357 |= 1;
        task_end(t);
        e->limit = 0;
        e->l20 = 0;
        e->left = 0;
        e->b0 = 0;
        e->done = 0;
        e->src = 0;
        return;
    }
    w = t->work;
    limit = w->limit;
    src = (char *)w->src;
    dst = (char *)w->dst;
    do {
        flags = (unsigned char)*src++;
        PIECE1(0)
        PIECE1(1)
        PIECE1(2)
        PIECE1(3)
        PIECE1(4)
        PIECE1(5)
        PIECE1(6)
        PIECE1(7)
        if (w->left <= 0) {
            w->dst = (unsigned char *)dst;
            w->src = (unsigned char *)src;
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
    } while (syTmrDiffCount(start, syTmrGetCount()) < limit);
    w->dst = (unsigned char *)dst;
    w->src = (unsigned char *)src;
}
/* unpack until the time is over: call it again until it does not return 0 */
void *syMalloc_as2(int size);
/* one of the eight pieces: a byte as it is, or up to 16 bytes from the 16 before */
#define PIECE2(k) \
    if (D_009BD4D0 > 0) { \
        if ((unsigned char)(flags << (k)) & 0x80) { \
            code = (unsigned char)*D_009BD4C0++; \
            from = g_unpacker_from - (16 - ((code >> 4) & 15)); \
            n = D_003DE930[code & 15]; \
            D_009BD4D0 -= n; \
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
            case 0: \
                break; \
            } \
        } else { \
            *g_unpacker_from++ = *D_009BD4C0++; \
            D_009BD4D0--; \
        } \
    }
/* unpack until the time is over: call it again until it does not return 0 */
void *unpack_in_time(PACKED *p, void **buf, unsigned int limit)
{
    static PACKED *D_009BD4B8;
    static int D_009BD4D0;
    static char *D_009BD4C0;
    static char *g_unpacker_from;
    char *from;
    unsigned char flags;
    int code;
    int n;
    unsigned int start = g_frame_start;

    if (*buf == 0) {
        D_009BD4B8 = p;
        D_009BD4D0 = D_009BD4B8->size;
        *buf = syMalloc_as2((D_009BD4D0 + 32) & ~31);
        D_009BD4C0 = (char *)&D_009BD4B8->data[0];
        g_unpacker_from = *buf;
    }
    if (*buf == 0) {
        return 0;
    }
    do {
        flags = (unsigned char)*D_009BD4C0++;
        PIECE2(0)
        PIECE2(1)
        PIECE2(2)
        PIECE2(3)
        PIECE2(4)
        PIECE2(5)
        PIECE2(6)
        PIECE2(7)
        if (D_009BD4D0 <= 0) {
            D_009BD4C0 = 0;
            return *buf;
        }
    } while (syTmrDiffCount(start, syTmrGetCount()) < limit);
    return 0;
}
#undef PIECE
#define PIECE \
    if (flags & 128) { \
        code = *g_8C1321AC++; \
        from = g_8C36A4B8 - (16 - ((code >> 4) & 15)); \
        n = D_003DE930[code & 15]; \
        g_8C36A4BC -= n; \
        switch (n) { \
        case 16: \
            *g_8C36A4B8++ = *from++; \
        case 15: \
            *g_8C36A4B8++ = *from++; \
        case 14: \
            *g_8C36A4B8++ = *from++; \
        case 13: \
            *g_8C36A4B8++ = *from++; \
        case 12: \
            *g_8C36A4B8++ = *from++; \
        case 11: \
            *g_8C36A4B8++ = *from++; \
        case 10: \
            *g_8C36A4B8++ = *from++; \
        case 9: \
            *g_8C36A4B8++ = *from++; \
        case 8: \
            *g_8C36A4B8++ = *from++; \
        case 7: \
            *g_8C36A4B8++ = *from++; \
        case 6: \
            *g_8C36A4B8++ = *from++; \
        case 5: \
            *g_8C36A4B8++ = *from++; \
        case 4: \
            *g_8C36A4B8++ = *from++; \
        case 3: \
            *g_8C36A4B8++ = *from++; \
        case 2: \
            *g_8C36A4B8++ = *from++; \
        case 1: \
            *g_8C36A4B8++ = *from; \
        } \
    } else { \
        *g_8C36A4B8++ = *g_8C1321AC++; \
        g_8C36A4BC--; \
    } \
    flags <<= 1;
