/* task.c - the game's scheduler: a pool of 256 tasks run each frame by priority, the root
 * task, and the heap their work areas come from (allocate, free, join, pack). @base 8C079850 */
#include "kofxi.h"

typedef struct TASK TASK;

/* a task (52 bytes) */
struct TASK {
    long l0;                    /* 0 */
    long prio;                  /* 4: the list it runs in, 0-255 */
    void (*func)(TASK *t);      /* 8: what it does each frame */
    void (*func0)(TASK *t);     /* 12: what it did first */
    void *work;                 /* 16: its work area, from the heap */
    TASK *next;                 /* 20 */
    TASK *prev;                 /* 24 */
    TASK *parent;               /* 28 */
    short state;                /* 32: -1 free, else frames run (up to 100) */
    char name[16];              /* 34 */
    char pad50[2];
};

/* the first and last task of a priority */
typedef struct {
    TASK *head;
    TASK *tail;
} TLIST;

/* a heap block: the size is negative while in use */
typedef struct BLK BLK;
struct BLK {
    BLK *next;
    long size;
};

void syMemSet4(void *p, long v, long n);
void syMemSet(void *p, unsigned char c, unsigned long n);
char *strncpy(char *d, const char *s, unsigned long n);
void f_8C0950EE(void);
TASK *f_8C079C7C(void);
void f_8C079CB4(TASK *t);
void *f_8C079CD8(long size);
void f_8C079E08(BLK *p);
void f_8C079ED8(void);
void *syCalloc(long n, long size);
void syFree(void *p);
void syMemCopy(void *d, void *s, long n);
void f_8C0EA218(TASK *t);
void f_8C0EA078(TASK *t);

/* the file's variables, in the order they have in RAM (8C18F444-8C21408C) */
TLIST g_8C18F444[256];
TASK g_8C18FC44[256];
TASK *g_8C193044[256];
unsigned short g_8C193444;
BLK g_8C193448[65793];
BLK *g_8C213C50;
TASK g_8C213C54;
long g_8C213C88;
long g_8C213C8C[256];

/* empties the task pool and the heap */
void f_8C079850(void)
{
    long i;
    BLK *b;

    for (i = 0; i < 256; i++) {
        g_8C18FC44[i].name[0] = 0;
        g_8C193044[i] = &g_8C18FC44[i];
    }
    for (i = 0; i < 256; i++) {
        g_8C18F444[i].head = 0;
        g_8C18F444[i].tail = 0;
    }
    b = g_8C193448;
    syMemSet4(g_8C193448, 0, 0x20202);
    b->next = 0;
    b->size = 0x80808;
    g_8C213C50 = b;
    g_8C193444 = 0;
}

/* starts a task: its function, name, priority, work size and parent */
TASK *f_8C079918(void (*func)(TASK *t), char *name, long prio, long size, TASK *parent)
{
    TASK *t;
    TASK *head;
    TASK *tail;
    void *work;

    if (prio >= 256) {
        return 0;
    }
    if ((t = f_8C079C7C()) == 0) {
        return 0;
    }
    if (size) {
        if ((work = f_8C079CD8(size)) == 0) {
            f_8C079CB4(t);
            return 0;
        }
        syMemSet(work, 0, size);
    } else {
        work = 0;
    }
    head = g_8C18F444[prio].head;
    tail = g_8C18F444[prio].tail;
    t->l0 = 0;
    t->func = func;
    t->func0 = 0;
    t->work = work;
    t->parent = parent;
    t->prio = prio;
    t->state = 0;
    strncpy(t->name, name, 15);
    t->name[15] = 0;
    if (head == 0) {
        head = t;
        t->next = 0;
        t->prev = 0;
        tail = t;
    } else {
        t->next = 0;
        t->prev = tail;
        tail->next = t;
        tail = t;
    }
    g_8C18F444[prio].head = head;
    g_8C18F444[prio].tail = tail;
    return t;
}

/* ends a task and frees its work */
void f_8C079A54(TASK *t)
{
    TASK *head;
    TASK *tail;
    long prio;

    if (t->state != -1) {
        prio = t->prio;
        head = g_8C18F444[prio].head;
        tail = g_8C18F444[prio].tail;
        if (t->work) {
            f_8C079E08(t->work);
        }
        if (head == tail) {
            head = 0;
            tail = 0;
        } else if (t == head) {
            head = t->next;
            head->prev = 0;
        } else if (t == tail) {
            tail = t->prev;
            tail->next = 0;
        } else {
            t->prev->next = t->next;
            t->next->prev = t->prev;
        }
        t->state = -1;
        g_8C18F444[prio].head = head;
        g_8C18F444[prio].tail = tail;
        f_8C079CB4(t);
    } else {
        f_8C0950EE();
    }
}

/* gives a task a new function */
void f_8C079B32(void (*func)(TASK *t), TASK *t)
{
    if (t) {
        t->func = func;
    }
}

/* puts a task back on its first function */
void f_8C079B50(TASK *t)
{
    t->func = t->func0;
}

long f_8C079B62(void (*func)(TASK *t), TASK *t, long c, long d)
{
    long unused0;

    t->func = func;
    return 1;
}

/* runs every task once, priority by priority */
void f_8C079B80(void)
{
    long i;
    long unused12;
    TASK *t;
    TASK *next;
    long skipped;

    skipped = 0;
    g_8C213C88 = 0;
    for (i = 0; i < 256; i++) {
        t = g_8C18F444[i].head;
        g_8C213C8C[i] = 0;
        while (t) {
            next = t->next;
            if (t->state != -1) {
                t->func(t);
                if (t->state >= 0) {
                    t->state++;
                    if (t->state >= 100) {
                        t->state = 100;
                    }
                }
                g_8C213C8C[i]++;
                g_8C213C88++;
            } else {
                skipped++;
            }
            if (t->state != -1) {
                if (next != t->next) {
                    next = t->next;
                }
            }
            t = next;
        }
    }
    f_8C079ED8();
}

/* runs the root task */
void f_8C079C62(void)
{
    TASK *t;

    t = &g_8C213C54;
    t->func(t);
}

/* a free task from the pool, or 0 */
TASK *f_8C079C7C(void)
{
    if (g_8C193444 < 256) {
        return g_8C193044[g_8C193444++];
    }
    return 0;
}

/* gives a task back to the pool */
void f_8C079CB4(TASK *t)
{
    g_8C193444--;
    g_8C193044[g_8C193444] = t;
}

/* takes a block from the heap: the first that fits, split if larger */
void *f_8C079CD8(long size)
{
    BLK *b;
    BLK *prev;
    BLK *nb;
    long cnt;

    cnt = 0;
    size = (size + 3) / 4;
    if (size == 0) {
        return 0;
    }
    size = size * 4 + 8;
    b = prev = g_8C213C50;
    while (1) {
        if (size <= b->size) {
            if (size == b->size) {
                b->size = -size;
                if (b->next == b) {
                    cnt++;
                }
                if (b->next < g_8C193448) {
                    cnt++;
                }
                return (char *)b + 8;
            } else if (size + sizeof(BLK) <= b->size) {
                nb = (BLK *)((unsigned long)b + size);
                if (b->next == 0) {
                    nb->next = 0;
                } else {
                    nb->next = b->next;
                }
                if (b != prev) {
                    b->next = nb;
                }
                nb->size = b->size - size;
                b->next = nb;
                b->size = -size;
                if (b->next == b) {
                    cnt++;
                }
                if (b->next < g_8C193448) {
                    cnt++;
                }
                return (char *)b + 8;
            }
        }
        if (b->next == 0) {
            return 0;
        }
        prev = b;
        b = b->next;
    }
}

/* gives a block back to the heap, merging it with free neighbours */
void f_8C079E08(BLK *p)
{
    BLK *b;
    BLK *prev;
    long cnt;

    cnt = 0;
    if (p == 0) {
        return;
    }
    p = (BLK *)((char *)p - 8);
    b = prev = g_8C213C50;
    for (;;) {
        if (p == b) {
            break;
        }
        if (b == b->next) {
            cnt++;
        }
        prev = b;
        b = b->next;
    }
    if (p->size < 0) {
        p->size = -p->size;
    }
    if ((BLK *)((char *)prev + prev->size) == p && prev->size > 0) {
        prev->next = p->next;
        prev->size += p->size;
        p = prev;
    }
    if ((BLK *)((char *)p + p->size) == p->next && p->next->size > 0) {
        p->size = p->next->size + p->size;
        p->next = p->next->next;
    }
}

/* joins free blocks that lie side by side */
void f_8C079ED8(void)
{
    BLK *b;
    BLK *prev;
    long cnt;

    cnt = 0;
    b = g_8C213C50;
    while (b->next) {
        if (b == b->next) {
            cnt++;
        }
        if (b->size >= 0) {
            if (b->next->size >= 0) {
                b->size += b->next->size;
                b->next = b->next->next;
            } else {
                prev = b;
                b = b->next;
            }
        } else {
            prev = b;
            b = b->next;
        }
        if (b->next == 0) {
            break;
        }
    }
}

/* packs the heap: moves each used block down over the free one before it and tells its task */
void f_8C079F5C(void)
{
    BLK *b;
    BLK *nb;
    unsigned short i;
    long n;
    long size;
    long *src;
    long *dst;

    b = g_8C213C50;
    while (b->next) {
        if (b->size >= 0) {
            if (b->next->size >= 0) {
                b->size += b->next->size;
                b->next = b->next->next;
            } else {
                src = (long *)((char *)b->next + 8);
                dst = (long *)((char *)b + 8);
                size = b->size;
                b->size = b->next->size;
                b->next = b->next->next;
                for (i = 0; i < 256; i++) {
                    if (g_8C18FC44[i].work == src) {
                        g_8C18FC44[i].work = dst;
                        break;
                    }
                }
                n = (-b->size - sizeof(BLK)) / 4;
                while (n > 0) {
                    *dst++ = *src++;
                    n--;
                }
                nb = (BLK *)((long)b - b->size);
                nb->next = b->next;
                nb->size = size;
                b = b->next = nb;
            }
        } else {
            b = b->next;
        }
        if (b->next == 0) {
            break;
        }
    }
}

/* sets up the root task, with a copy of its work if one is given */
long f_8C07A07C(void (*func)(TASK *t), char *name, long size, void *data, TASK *parent)
{
    TASK *t;
    void *work;

    t = &g_8C213C54;
    if (size) {
        if ((work = syCalloc(1, (size + 31) & ~31)) == 0) {
            syFree(t);
            return 0;
        }
    } else {
        work = 0;
    }
    t->func = func;
    t->work = work;
    t->parent = parent;
    t->func0 = 0;
    if (data && work) {
        syMemCopy(work, data, size);
    }
    return 1;
}

long f_8C07A118(void (*func)(TASK *t))
{
    TASK *t;

    t = &g_8C213C54;
    t->func0 = func;
    return 1;
}

long f_8C07A134(void (*func)(TASK *t))
{
    TASK *t;

    t = &g_8C213C54;
    t->func = func;
    return 1;
}

long f_8C07A156(char *name)
{
    TASK *t;

    t = &g_8C213C54;
    strncpy(t->name, name, 15);
    t->name[15] = 0;
    return 1;
}

void f_8C07A190(void)
{
    TASK *t;

    t = &g_8C213C54;
    f_8C079B32(f_8C0EA218, t);
}

void f_8C07A1B0(void)
{
    TASK *t;

    t = &g_8C213C54;
    f_8C079B32(f_8C0EA078, t);
}
