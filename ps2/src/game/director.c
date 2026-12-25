/* director.c - the "directors": SNK's tables of scripted pieces. A script (long *data: a count,
 * then offsets) is loaded into one of three slots; its entries go to a list of 256 (24 bytes
 * each). Up to 256 control tasks ("Director Ctrl") and 512 sprite tasks ("Director Sprite")
 * run them; each has a line in its own table. @base 8C060ABC */
#include "game/kofxi.h"

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    int unk[4];
    void *work;
} TASK;

typedef struct {
    int *data;
    char loaded;
} SLOT;

/* an entry of a loaded script */
typedef struct {
    int *a;            /* 0 */
    int b;             /* 4 */
    short c;            /* 8 */
    int d;             /* 12 */
    short e;            /* 16 */
    int f;             /* 20 */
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
    unsigned short f18;
} CTRL;

/* a sprite task's line */
typedef struct {
    TASK *task;         /* 0 */
    int b;             /* 4 */
    int c;             /* 8 */
    char flag;          /* 12 */
    float z;            /* 16 */
    short f20;          /* 20 */
} SPRITE;

typedef struct {
    int l0;
    int l4;
    int l8;
    unsigned short flags;        /* 12 */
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
    int l0;
    int l4;
    int l8;
    unsigned short f12;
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

void func_0018F420(void *p);
void syMemSet(void *p, unsigned char c, unsigned int n);
TASK *func_00155B50(void (*func)(void), const char *name, int a, int b, int c);
void func_00327CF0(void);
void func_00327F10(void);
int func_00327CA0(unsigned short a, unsigned short b, int c);

/* the file's variables, in the order they have in RAM (8C1892DC-8C18EF14) */
int D_01DCF028[3];
SLOT D_01DCF040[3];
int D_01DCF018[3];
unsigned short D_01DCF010;
ENTRY D_01DCD810[256];
CTRL D_01DCC410[256];
SPRITE D_01DC9410[512];

unsigned short func_00321F70(int slot)
{
    return D_01DCF028[slot];
}

CTRL *func_00321F90(int i, int slot)
{
    unsigned short base;

    base = func_00321F70(slot);
    return &D_01DCC410[base + i];
}

ENTRY *func_00321FE0(int i, int slot)
{
    unsigned short base;

    base = func_00321F70(slot);
    return &D_01DCD810[base + i];
}

void func_00322030(void)
{
    int i;
    ENTRY *p;

    D_01DCF010 = 0;
    for (p = D_01DCD810, i = 0; i < 256; p++, i++) {
        p->a = 0;
        p->f = 0;
        p->b = 0;
        p->d = 0;
        p->c = 0;
        p->e = 0;
    }
    for (i = 0; i < 3; i++) {
        D_01DCF040[i].data = 0;
        D_01DCF040[i].loaded = -1;
        D_01DCF028[i] = 0;
        D_01DCF018[i] = 0;
    }
}

void func_003221B0(int *data, int start, int b, int d, int f, int slot, int count)
{
    int i;
    int k;
    int n;
    int base;
    int w;
    int off;

    base = (int)data;
    D_01DCF040[slot].data = data;
    D_01DCF040[slot].loaded = 1;
    D_01DCF028[slot] = D_01DCF010;
    D_01DCF018[slot] = count;
    n = *data++;
    if (start > n) {
        start = n;
    }
    for (i = start; i < n; i++) {
        w = data[i];
        off = w & 0xFFFFFF;
        k = D_01DCF010;
        D_01DCD810[k].a = (int *)(base + off);
        D_01DCD810[k].f = f;
        D_01DCD810[k].b = b;
        D_01DCD810[k].d = d;
        D_01DCF010++;
    }
}

void func_003225E0(int *data, int start, int b, int slot, int count)
{
    int i;
    int k;
    int n;
    unsigned int base;
    int w;
    unsigned int off;
    int o2;
    int o1;

    base = (int)data;
    D_01DCF040[slot].data = data;
    if (start == 0) {
        D_01DCF040[slot].loaded = 1;
    } else {
        D_01DCF040[slot].loaded = 0;
    }
    D_01DCF028[slot] = D_01DCF010;
    D_01DCF018[slot] = count;
    n = *data++;
    w = data[start];
    o1 = w & 0xFFFFFF;
    w = *(data + start + 1);
    o2 = w & 0xFFFFFF;
    for (i = start + 2; i < n; i++) {
        w = data[i];
        off = w & 0xFFFFFF;
        k = D_01DCF010;
        D_01DCD810[k].a = (int *)(base + off);
        D_01DCD810[k].f = base + o2 + 2;
        D_01DCD810[k].b = b;
        D_01DCD810[k].d = base + o1 + 2;
        D_01DCF010++;
    }
}

void func_00322A70(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (D_01DCF040[i].loaded) {
            func_0018F420(&D_01DCF040[i]);
        } else {
            D_01DCF040[i].data = 0;
        }
    }
}

unsigned short func_00322AE0(int slot)
{
    return D_01DCF018[slot];
}

void func_00322B00(CTRL *p)
{
    syMemSet(p, 0, 20);
    p->f16 = 0xFFFF;
    return;
}

void func_00322B40(SPRITE *p)
{
    p->c = 255;
    p->b = 255;
    p->flag = 0;
    p->task = 0;
    return;
}

void func_00322B60(void)
{
    int i;
    float z;

    z = 1.0f;
    for (i = 0; i < 256; i++) {
        func_00322B00(&D_01DCC410[i]);
    }
    for (i = 0; i < 512; i++) {
        func_00322B40(&D_01DC9410[i]);
        D_01DC9410[i].z = z;
        z += 0.01f;
    }
}

void func_00322C00(unsigned short first, unsigned short last, float z0, float dz)
{
    int i;
    int k;

    k = 0;
    for (i = first; i <= last; i++) {
        D_01DC9410[i].z = dz * k + z0;
        k++;
    }
}

float func_00322E60(int i, int slot)
{
    int base = 0;

    base = (unsigned short)func_00322AE0(slot);
    return D_01DC9410[base + i].z;
}

void func_00322EB0(unsigned short n, float z0, float dz, int unused, int slot)
{
    int i;
    int *t;
    unsigned short first;
    unsigned short last;
    short third;
    int base;
    int k;
    ENTRY *e;

    first = 0;
    last = 0;
    base = 0;
    k = 0;
    e = func_00321FE0(n, slot);
    t = e->a;
    first = ((short *)t)[2];
    last = ((short *)t)[3];
    third = ((short *)t)[4];
    base = (unsigned short)func_00322AE0(slot);
    for (i = first; i <= last; i++) {
        D_01DC9410[i + base].z = dz * k + z0;
        k++;
    }
}

float func_003234F0(int unused, int i)
{
    float z;

    z = D_01DC9410[i].z;
    return z;
}

void func_00323510(int i, int v, int slot)
{
    CTRL *e;

    e = func_00321F90(i, slot);
    e->f10 = v;
    return;
}

void func_00323780(int i, int slot);

int func_00323540(int i, TASK *task, int slot)
{
    TASK *old;
    CTRL_WORK *w;
    CTRL *e;
    ENTRY *f;
    unsigned short *t;

    e = func_00321F90(i, slot);
    f = func_00321FE0(i, slot);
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
        func_00323780(i, slot);
        return -1;
    }
    return 0;
}

int func_003235F0(int i, int n, TASK *task, int slot)
{
    TASK *old;
    SPRITE_WORK *w;
    CTRL *e;

    e = func_00321F90(i, slot);
    old = D_01DC9410[n].task;
    D_01DC9410[n].task = task;
    D_01DC9410[n].b = slot;
    D_01DC9410[n].c = i;
    D_01DC9410[n].flag = 1;
    D_01DC9410[n].f20 = (unsigned short)(e->f18 - 1);
    if (old) {
        w = old->work;
        w->sub.f12 |= 64;
        return -1;
    }
    return 0;
}

/* everything off: each task told to end (bit 6 of its flags) */
void func_003236D0(void)
{
    int i;
    TASK *task;
    SPRITE_WORK *sw;
    int unused;
    CTRL_WORK *cw;

    for (i = 0; i < 512; i++) {
        task = D_01DC9410[i].task;
        if (task) {
            sw = task->work;
            sw->sub.f12 |= 64;
        }
        func_00322B40(&D_01DC9410[i]);
    }
    for (i = 0; i < 256; i++) {
        task = D_01DCC410[i].task;
        if (task) {
            cw = task->work;
            cw->flags |= 64;
        }
        func_00322B00(&D_01DCC410[i]);
    }
}

/* the sprites of one control line off */
void func_00323780(int i, int slot)
{
    int n;
    TASK *task;
    SPRITE_WORK *w;

    for (n = 0; n < 512; n++) {
        if (D_01DC9410[n].c == i && D_01DC9410[n].b == slot) {
            task = D_01DC9410[n].task;
            if (task) {
                w = task->work;
                w->sub.f12 |= 64;
            }
            func_00322B40(&D_01DC9410[n]);
        }
    }
}

void func_00323820(int i, int v6, int v8, int slot)
{
    CTRL *e;

    e = func_00321F90(i, slot);
    e->f6 = v6;
    e->f8 = v8;
}

unsigned short func_00323860(int i, int slot)
{
    CTRL *e;

    if ((e = func_00321F90(i, slot)) != 0) {
        return (short)e->f16;
    }
    return 0xFFFF;
}

TASK *func_00323890(int i, int v24, int slot)
{
    TASK *task;
    CTRL_WORK *w;
    ENTRY *f;

    task = 0;
    f = func_00321FE0(i, slot);
    if (f->a) {
        task = func_00155B50(func_00327CF0, "Director Ctrl", 64, 32, 0);
        if (task) {
            w = task->work;
            w->f18 = i;
            w->f16 = 0;
            w->l4 = func_00327CA0(w->f18, w->f16, slot);
            w->l8 = w->l4;
            w->flags = 0;
            w->f14 = 0;
            w->f24 = v24;
            w->f26 = 0;
            w->f20 = slot;
            w->f22 = func_00322AE0(slot);
            w->f28 = -1;
            func_00323540(i, task, slot);
        }
    }
    return task;
}

void func_00323980(int i, int slot)
{
    TASK *old;
    CTRL_WORK *w;
    int unused;
    CTRL *e;

    e = func_00321F90(i, slot);
    old = e->task;
    e->task = 0;
    e->flag = 0;
    if (old) {
        w = old->work;
        w->flags |= 64;
        func_00323780(i, slot);
    }
    return;
}

void func_00323AD0(int i, int n, SPRITE_SUB *s, int slot);

void func_003239E0(int i, int n, int slot, int v224, int v226, int v220)
{
    TASK *task;
    SPRITE_WORK *w;

    task = func_00155B50(func_00327F10, "Director Sprite", 64, 316, 0);
    if (task) {
        w = task->work;
        w->z = func_003234F0(i, slot);
        func_00323AD0(i, n, &w->sub, v220);
        w->f224 = v224;
        w->f226 = v226;
        w->f222 = slot;
        w->f220 = v220;
        func_003235F0(i, slot, task, v220);
    }
}

void func_00323AD0(int i, int n, SPRITE_SUB *s, int slot)
{
    ENTRY *f;

    f = func_00321FE0(i, slot);
    s->f12 = 4;
    s->l8 = 0;
    s->f16 = n;
    s->f18 = i;
    s->l0 = f->f;
    s->l4 = 0;
    s->f14 = 0;
}

int func_00323B40(int i, int slot)
{
    TASK *task;
    int unused;
    CTRL *e;

    e = func_00321F90(i, slot);
    task = e->task;
    if (task) {
        if (e->flag) {
            return 1;
        }
        return 0;
    }
    return 1;
}

int func_00323B70(int i, int slot)
{
    TASK *task;
    CTRL *e;

    e = func_00321F90(i, slot);
    task = e->task;
    if (task) {
        return 1;
    }
    return 0;
}
