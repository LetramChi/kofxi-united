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
void halt(void);
TASK *task_take_free(void);
void task_give_back(TASK *t);
void *heap_take(long size);
void heap_give_back(BLK *p);
void heap_join_free(void);
void *syCalloc(long n, long size);
void syFree(void *p);
void syMemCopy(void *d, void *s, long n);
void coin_demo2_start(TASK *t);
void coin_demo_start(TASK *t);

/* the file's variables, in the order they have in RAM (8C18F444-8C21408C) */
TLIST g_task_lists[256];
TASK g_tasks[256];
TASK *g_task_pool[256];
unsigned short g_8C193444;
BLK g_8C193448[65793];
BLK *g_heap;
TASK g_scene;
long g_8C213C88;
long g_8C213C8C[256];

/* empties the task pool and the heap */
void tasks_clear(void)
{
    long i;
    BLK *b;

    for (i = 0; i < 256; i++) {
        g_tasks[i].name[0] = 0;
        g_task_pool[i] = &g_tasks[i];
    }
    for (i = 0; i < 256; i++) {
        g_task_lists[i].head = 0;
        g_task_lists[i].tail = 0;
    }
    b = g_8C193448;
    syMemSet4(g_8C193448, 0, 0x20202);
    b->next = 0;
    b->size = 0x80808;
    g_heap = b;
    g_8C193444 = 0;
}

/* starts a task: its function, name, priority, work size and parent */
TASK *task_start(void (*func)(TASK *t), char *name, long prio, long size, TASK *parent)
{
    TASK *t;
    TASK *head;
    TASK *tail;
    void *work;

    if (prio >= 256) {
        return 0;
    }
    if ((t = task_take_free()) == 0) {
        return 0;
    }
    if (size) {
        if ((work = heap_take(size)) == 0) {
            task_give_back(t);
            return 0;
        }
        syMemSet(work, 0, size);
    } else {
        work = 0;
    }
    head = g_task_lists[prio].head;
    tail = g_task_lists[prio].tail;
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
    g_task_lists[prio].head = head;
    g_task_lists[prio].tail = tail;
    return t;
}

/* ends a task and frees its work */
void task_end(TASK *t)
{
    TASK *head;
    TASK *tail;
    long prio;

    if (t->state != -1) {
        prio = t->prio;
        head = g_task_lists[prio].head;
        tail = g_task_lists[prio].tail;
        if (t->work) {
            heap_give_back(t->work);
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
        g_task_lists[prio].head = head;
        g_task_lists[prio].tail = tail;
        task_give_back(t);
    } else {
        halt();
    }
}

/* gives a task a new function */
void task_set(void (*func)(TASK *t), TASK *t)
{
    if (t) {
        t->func = func;
    }
}

/* puts a task back on its first function */
void task_rewind(TASK *t)
{
    t->func = t->func0;
}

long task_set_parentless(void (*func)(TASK *t), TASK *t, long c, long d)
{
    long unused0;

    t->func = func;
    return 1;
}

/* runs every task once, priority by priority */
void tasks_run(void)
{
    long i;
    long unused12;
    TASK *t;
    TASK *next;
    long skipped;

    skipped = 0;
    g_8C213C88 = 0;
    for (i = 0; i < 256; i++) {
        t = g_task_lists[i].head;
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
    heap_join_free();
}

/* runs the root task */
void scene_run(void)
{
    TASK *t;

    t = &g_scene;
    t->func(t);
}

/* a free task from the pool, or 0 */
TASK *task_take_free(void)
{
    if (g_8C193444 < 256) {
        return g_task_pool[g_8C193444++];
    }
    return 0;
}

/* gives a task back to the pool */
void task_give_back(TASK *t)
{
    g_8C193444--;
    g_task_pool[g_8C193444] = t;
}

/* takes a block from the heap: the first that fits, split if larger */
void *heap_take(long size)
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
    b = prev = g_heap;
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
void heap_give_back(BLK *p)
{
    BLK *b;
    BLK *prev;
    long cnt;

    cnt = 0;
    if (p == 0) {
        return;
    }
    p = (BLK *)((char *)p - 8);
    b = prev = g_heap;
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
void heap_join_free(void)
{
    BLK *b;
    BLK *prev;
    long cnt;

    cnt = 0;
    b = g_heap;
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
void heap_pack(void)
{
    BLK *b;
    BLK *nb;
    unsigned short i;
    long n;
    long size;
    long *src;
    long *dst;

    b = g_heap;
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
                    if (g_tasks[i].work == src) {
                        g_tasks[i].work = dst;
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
long scene_init(void (*func)(TASK *t), char *name, long size, void *data, TASK *parent)
{
    TASK *t;
    void *work;

    t = &g_scene;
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

long scene_set_next(void (*func)(TASK *t))
{
    TASK *t;

    t = &g_scene;
    t->func0 = func;
    return 1;
}

long scene_go(void (*func)(TASK *t))
{
    TASK *t;

    t = &g_scene;
    t->func = func;
    return 1;
}

long scene_set_name(char *name)
{
    TASK *t;

    t = &g_scene;
    strncpy(t->name, name, 15);
    t->name[15] = 0;
    return 1;
}

void scene_to_coin_demo2(void)
{
    TASK *t;

    t = &g_scene;
    task_set(coin_demo2_start, t);
}

void scene_to_coin_demo(void)
{
    TASK *t;

    t = &g_scene;
    task_set(coin_demo_start, t);
}
