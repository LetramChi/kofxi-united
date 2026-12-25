/* director.c - the "directors": SNK's tables of scripted pieces. A script (long *data: a count,
 * then offsets) is loaded into one of three slots; its entries go to a list of 256 (24 bytes
 * each). Up to 256 control tasks ("Director Ctrl") and 512 sprite tasks ("Director Sprite")
 * run them; each has a line in its own table. @base 8C060ABC */
#include "kofxi.h"

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    long unk[4];
    void *work;
} TASK;

typedef struct {
    long *data;
    char loaded;
} SLOT;

/* an entry of a loaded script */
typedef struct {
    long *a;            /* 0 */
    long b;             /* 4 */
    short c;            /* 8 */
    long d;             /* 12 */
    short e;            /* 16 */
    long f;             /* 20 */
} ENTRY;

/* a control task's line */
typedef struct {
    TASK *task;         /* 0 */
    char flag;          /* 4 */
    short f6;
    short f8;
    short f10;
    short f12;
    short f14;
    unsigned short f16;
    short f18;
} CTRL;

/* a sprite task's line */
typedef struct {
    TASK *task;         /* 0 */
    long b;             /* 4 */
    long c;             /* 8 */
    char flag;          /* 12 */
    float z;            /* 16 */
    short f20;          /* 20 */
} SPRITE;

typedef struct {
    long l0;
    long l4;
    long l8;
    short flags;        /* 12 */
    short f14;
    short f16;
    short f18;
    short f20;
    short f22;
    short f24;
    short f26;
    short f28;
} CTRL_WORK;

typedef struct {
    long l0;
    long l4;
    long l8;
    short f12;
    short f14;
    short f16;
    short f18;
} SPRITE_SUB;

/* a sprite task's work area (316 bytes); sub.f12 holds its flags (bit 6: end) */
typedef struct {
    char unk0[16];
    float z;                /* 16 */
    char unk20[180];
    SPRITE_SUB sub;         /* 200 */
    short f220;
    short f222;
    short f224;
    short f226;
    char unk228[88];
} SPRITE_WORK;

void f_8C0BEB70(void *p);
void syMemSet(void *p, unsigned char c, unsigned long n);
TASK *f_8C079918(void (*func)(void), const char *name, long a, long b, long c);
void f_8C064EBC(void);
void f_8C0650F0(void);
long f_8C064E54(short a, short b, long c);

/* the file's variables, in the order they have in RAM (8C1892DC-8C18EF14) */
long g_8C1892DC[3];
SLOT g_8C1892E8[3];
long g_8C189300[3];
unsigned short g_8C18930C;
ENTRY g_8C189310[256];
CTRL g_8C18AB10[256];
unsigned char g_8C18BF10[4];            /* nothing refers to it */
SPRITE g_8C18BF14[512];

long f_8C060ABC(long slot)
{
    return g_8C1892DC[slot];
}

CTRL *f_8C060AD8(long i, long slot)
{
    unsigned short base;

    base = f_8C060ABC(slot);
    return &g_8C18AB10[base + i];
}

ENTRY *f_8C060B10(long i, long slot)
{
    unsigned short base;

    base = f_8C060ABC(slot);
    return &g_8C189310[base + i];
}

void f_8C060B48(void)
{
    long i;
    ENTRY *p;

    g_8C18930C = 0;
    for (p = g_8C189310, i = 0; i < 256; p++, i++) {
        p->a = 0;
        p->f = 0;
        p->b = 0;
        p->d = 0;
        p->c = 0;
        p->e = 0;
    }
    for (i = 0; i < 3; i++) {
        g_8C1892E8[i].data = 0;
        g_8C1892E8[i].loaded = -1;
        g_8C1892DC[i] = 0;
        g_8C189300[i] = 0;
    }
}

void f_8C060BF8(long *data, long start, long b, long d, long f, long slot, long count)
{
    long i;
    long k;
    long n;
    long base;
    long w;
    long off;

    base = (long)data;
    g_8C1892E8[slot].data = data;
    g_8C1892E8[slot].loaded = 1;
    g_8C1892DC[slot] = g_8C18930C;
    g_8C189300[slot] = count;
    n = *data++;
    if (start > n) {
        start = n;
    }
    for (i = start; i < n; i++) {
        w = data[i];
        off = w & 0xFFFFFF;
        k = g_8C18930C;
        g_8C189310[k].a = (long *)(base + off);
        g_8C189310[k].f = f;
        g_8C189310[k].b = b;
        g_8C189310[k].d = d;
        g_8C18930C++;
    }
}

void f_8C060D00(long *data, long start, long b, long slot, long count)
{
    long i;
    long k;
    long n;
    unsigned long base;
    long w;
    unsigned long off;
    long o2;
    long o1;

    base = (long)data;
    g_8C1892E8[slot].data = data;
    if (start == 0) {
        g_8C1892E8[slot].loaded = 1;
    } else {
        g_8C1892E8[slot].loaded = 0;
    }
    g_8C1892DC[slot] = g_8C18930C;
    g_8C189300[slot] = count;
    n = *data++;
    w = data[start];
    o1 = w & 0xFFFFFF;
    w = *(data + start + 1);
    o2 = w & 0xFFFFFF;
    for (i = start + 2; i < n; i++) {
        w = data[i];
        off = w & 0xFFFFFF;
        k = g_8C18930C;
        g_8C189310[k].a = (long *)(base + off);
        g_8C189310[k].f = base + o2 + 2;
        g_8C189310[k].b = b;
        g_8C189310[k].d = base + o1 + 2;
        g_8C18930C++;
    }
}

void f_8C060E54(void)
{
    long i;

    for (i = 0; i < 3; i++) {
        if (g_8C1892E8[i].loaded) {
            f_8C0BEB70(&g_8C1892E8[i]);
        } else {
            g_8C1892E8[i].data = 0;
        }
    }
}

void f_8C060EB0(long *a, long b, long d, long f)
{
    long k;

    k = g_8C18930C;
    g_8C189310[k].a = a;
    g_8C189310[k].f = f;
    g_8C189310[k].b = b;
    g_8C189310[k].d = d;
    g_8C18930C++;
}

void f_8C060F2C(void)
{
    long i;

    for (i = 0; i < g_8C18930C; i++) {
        f_8C0BEB70(&g_8C189310[i]);
    }
    g_8C18930C = 0;
}

long f_8C060F7C(long slot)
{
    return g_8C189300[slot];
}

void f_8C060F94(CTRL *p)
{
    syMemSet(p, 0, 20);
    p->f16 = 0xFFFF;
    return;
}

void f_8C060FC8(SPRITE *p)
{
    p->c = 255;
    p->b = 255;
    p->flag = 0;
    p->task = 0;
    return;
}

void f_8C060FF2(void)
{
    long i;
    float z;

    z = 1.0f;
    for (i = 0; i < 256; i++) {
        f_8C060F94(&g_8C18AB10[i]);
    }
    for (i = 0; i < 512; i++) {
        f_8C060FC8(&g_8C18BF14[i]);
        g_8C18BF14[i].z = z;
        z += 0.01f;
    }
}

void f_8C061084(unsigned short first, unsigned short last, float z0, float dz)
{
    long i;
    long k;

    k = 0;
    for (i = first; i <= last; i++) {
        g_8C18BF14[i].z = k * dz + z0;
        k++;
    }
}

float f_8C0610EC(long i, long slot)
{
    long base = 0;

    base = (unsigned short)f_8C060F7C(slot);
    return g_8C18BF14[base + i].z;
}

void f_8C061128(unsigned short n, float z0, float dz, long unused, long slot)
{
    long i;
    long *t;
    unsigned short first;
    unsigned short last;
    short third;
    long base;
    long k;
    ENTRY *e;

    first = 0;
    last = 0;
    base = 0;
    k = 0;
    e = f_8C060B10(n, slot);
    t = e->a;
    first = ((short *)t)[2];
    last = ((short *)t)[3];
    third = ((short *)t)[4];
    base = (unsigned short)f_8C060F7C(slot);
    for (i = first; i <= last; i++) {
        g_8C18BF14[i + base].z = k * dz + z0;
        k++;
    }
}

float f_8C0611CC(long unused, long i)
{
    float z;

    z = g_8C18BF14[i].z;
    return z;
}

void f_8C0611F8(long i, long v, long slot)
{
    CTRL *e;

    e = f_8C060AD8(i, slot);
    e->f10 = v;
    return;
}

void f_8C061440(long i, long slot);

long f_8C061224(long i, TASK *task, long slot)
{
    TASK *old;
    CTRL_WORK *w;
    CTRL *e;
    ENTRY *f;
    short *t;

    e = f_8C060AD8(i, slot);
    f = f_8C060B10(i, slot);
    old = e->task;
    e->task = task;
    e->flag = 0;
    t = (short *)f->a;
    e->f12 = t[0];
    e->f14 = t[1];
    e->f18 = 0;
    if (old) {
        w = old->work;
        w->flags |= 64;
        f_8C061440(i, slot);
        return -1;
    }
    return 0;
}

long f_8C0612AC(long i, long n, TASK *task, long slot)
{
    TASK *old;
    SPRITE_WORK *w;
    CTRL *e;

    e = f_8C060AD8(i, slot);
    old = g_8C18BF14[n].task;
    g_8C18BF14[n].task = task;
    g_8C18BF14[n].b = slot;
    g_8C18BF14[n].c = i;
    g_8C18BF14[n].flag = 1;
    g_8C18BF14[n].f20 = (unsigned short)(e->f18 - 1);
    if (old) {
        w = old->work;
        w->sub.f12 |= 64;
        return -1;
    }
    return 0;
}

/* everything off: each task told to end (bit 6 of its flags) */
void f_8C061388(void)
{
    long i;
    TASK *task;
    SPRITE_WORK *sw;
    long unused;
    CTRL_WORK *cw;

    for (i = 0; i < 512; i++) {
        task = g_8C18BF14[i].task;
        if (task) {
            sw = task->work;
            sw->sub.f12 |= 64;
        }
        f_8C060FC8(&g_8C18BF14[i]);
    }
    for (i = 0; i < 256; i++) {
        task = g_8C18AB10[i].task;
        if (task) {
            cw = task->work;
            cw->flags |= 64;
        }
        f_8C060F94(&g_8C18AB10[i]);
    }
}

/* the sprites of one control line off */
void f_8C061440(long i, long slot)
{
    long n;
    TASK *task;
    SPRITE_WORK *w;

    for (n = 0; n < 512; n++) {
        if (g_8C18BF14[n].c == i && g_8C18BF14[n].b == slot) {
            task = g_8C18BF14[n].task;
            if (task) {
                w = task->work;
                w->sub.f12 |= 64;
            }
            f_8C060FC8(&g_8C18BF14[n]);
        }
    }
}

void f_8C0614E8(long i, long v6, long v8, long slot)
{
    CTRL *e;

    e = f_8C060AD8(i, slot);
    e->f6 = v6;
    e->f8 = v8;
}

long f_8C061514(long i, long slot)
{
    CTRL *e;

    if ((e = f_8C060AD8(i, slot)) != 0) {
        return (short)e->f16;
    }
    return 0xFFFF;
}

TASK *f_8C06154C(long i, long v24, long slot)
{
    TASK *task;
    CTRL_WORK *w;
    ENTRY *f;

    task = 0;
    f = f_8C060B10(i, slot);
    if (f->a) {
        task = f_8C079918(f_8C064EBC, "Director Ctrl", 64, 32, 0);
        if (task) {
            w = task->work;
            w->f18 = i;
            w->f16 = 0;
            w->l4 = f_8C064E54(w->f18, w->f16, slot);
            w->l8 = w->l4;
            w->flags = 0;
            w->f14 = 0;
            w->f24 = v24;
            w->f26 = 0;
            w->f20 = slot;
            w->f22 = f_8C060F7C(slot);
            w->f28 = -1;
            f_8C061224(i, task, slot);
        }
    }
    return task;
}

void f_8C061622(long i, long slot)
{
    TASK *old;
    CTRL_WORK *w;
    long unused;
    CTRL *e;

    e = f_8C060AD8(i, slot);
    old = e->task;
    e->task = 0;
    e->flag = 0;
    if (old) {
        w = old->work;
        w->flags |= 64;
        f_8C061440(i, slot);
    }
    return;
}

void f_8C061710(long i, long n, SPRITE_SUB *s, long slot);

void f_8C061670(long i, long n, long slot, long v224, long v226, long v220)
{
    TASK *task;
    SPRITE_WORK *w;

    task = f_8C079918(f_8C0650F0, "Director Sprite", 64, 316, 0);
    if (task) {
        w = task->work;
        w->z = f_8C0611CC(i, slot);
        f_8C061710(i, n, &w->sub, v220);
        w->f224 = v224;
        w->f226 = v226;
        w->f222 = slot;
        w->f220 = v220;
        f_8C0612AC(i, slot, task, v220);
    }
}

void f_8C061710(long i, long n, SPRITE_SUB *s, long slot)
{
    ENTRY *f;

    f = f_8C060B10(i, slot);
    s->f12 = 4;
    s->l8 = 0;
    s->f16 = n;
    s->f18 = i;
    s->l0 = f->f;
    s->l4 = 0;
    s->f14 = 0;
}

long f_8C06175A(long i, long slot)
{
    TASK *task;
    long unused;
    CTRL *e;

    e = f_8C060AD8(i, slot);
    task = e->task;
    if (task) {
        if (e->flag) {
            return 1;
        }
        return 0;
    }
    return 1;
}

long f_8C0617A4(long i, long slot)
{
    TASK *task;
    CTRL *e;

    e = f_8C060AD8(i, slot);
    task = e->task;
    if (task) {
        return 1;
    }
    return 0;
}
