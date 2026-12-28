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

void free_and_clear(void *p);
void syMemSet(void *p, unsigned char c, unsigned long n);
TASK *task_start(void (*func)(void), const char *name, long a, long b, long c);
void clip_ctrl_task(void);
void clip_sprite_task(void);
long clip_script_piece(short a, short b, long c);

/* the file's variables, in the order they have in RAM (8C1892DC-8C18EF14) */
long g_movie_first_entry[3];
SLOT g_movies[3];
long g_movie_first_sprite[3];
unsigned short g_clip_entries_count;
ENTRY g_clip_entries[256];
CTRL g_clip_ctrls[256];
unsigned char g_8C18BF10[4];            /* nothing refers to it */
SPRITE g_clip_sprites[512];

long movie_first_clip(long slot)
{
    return g_movie_first_entry[slot];
}

CTRL *clip_ctrl(long i, long slot)
{
    unsigned short base;

    base = movie_first_clip(slot);
    return &g_clip_ctrls[base + i];
}

ENTRY *clip_entry(long i, long slot)
{
    unsigned short base;

    base = movie_first_clip(slot);
    return &g_clip_entries[base + i];
}

void movies_clear(void)
{
    long i;
    ENTRY *p;

    g_clip_entries_count = 0;
    for (p = g_clip_entries, i = 0; i < 256; p++, i++) {
        p->a = 0;
        p->f = 0;
        p->b = 0;
        p->d = 0;
        p->c = 0;
        p->e = 0;
    }
    for (i = 0; i < 3; i++) {
        g_movies[i].data = 0;
        g_movies[i].loaded = -1;
        g_movie_first_entry[i] = 0;
        g_movie_first_sprite[i] = 0;
    }
}

void movie_add(long *data, long start, long b, long d, long f, long slot, long count)
{
    long i;
    long k;
    long n;
    long base;
    long w;
    long off;

    base = (long)data;
    g_movies[slot].data = data;
    g_movies[slot].loaded = 1;
    g_movie_first_entry[slot] = g_clip_entries_count;
    g_movie_first_sprite[slot] = count;
    n = *data++;
    if (start > n) {
        start = n;
    }
    for (i = start; i < n; i++) {
        w = data[i];
        off = w & 0xFFFFFF;
        k = g_clip_entries_count;
        g_clip_entries[k].a = (long *)(base + off);
        g_clip_entries[k].f = f;
        g_clip_entries[k].b = b;
        g_clip_entries[k].d = d;
        g_clip_entries_count++;
    }
}

void movie_add_with_tables(long *data, long start, long b, long slot, long count)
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
    g_movies[slot].data = data;
    if (start == 0) {
        g_movies[slot].loaded = 1;
    } else {
        g_movies[slot].loaded = 0;
    }
    g_movie_first_entry[slot] = g_clip_entries_count;
    g_movie_first_sprite[slot] = count;
    n = *data++;
    w = data[start];
    o1 = w & 0xFFFFFF;
    w = *(data + start + 1);
    o2 = w & 0xFFFFFF;
    for (i = start + 2; i < n; i++) {
        w = data[i];
        off = w & 0xFFFFFF;
        k = g_clip_entries_count;
        g_clip_entries[k].a = (long *)(base + off);
        g_clip_entries[k].f = base + o2 + 2;
        g_clip_entries[k].b = b;
        g_clip_entries[k].d = base + o1 + 2;
        g_clip_entries_count++;
    }
}

void movies_free(void)
{
    long i;

    for (i = 0; i < 3; i++) {
        if (g_movies[i].loaded) {
            free_and_clear(&g_movies[i]);
        } else {
            g_movies[i].data = 0;
        }
    }
}

void clip_entry_add(long *a, long b, long d, long f)
{
    long k;

    k = g_clip_entries_count;
    g_clip_entries[k].a = a;
    g_clip_entries[k].f = f;
    g_clip_entries[k].b = b;
    g_clip_entries[k].d = d;
    g_clip_entries_count++;
}

void clip_entries_free(void)
{
    long i;

    for (i = 0; i < g_clip_entries_count; i++) {
        free_and_clear(&g_clip_entries[i]);
    }
    g_clip_entries_count = 0;
}

long movie_sprite_base(long slot)
{
    return g_movie_first_sprite[slot];
}

void clip_ctrl_clear(CTRL *p)
{
    syMemSet(p, 0, 20);
    p->f16 = 0xFFFF;
    return;
}

void clip_sprite_clear(SPRITE *p)
{
    p->c = 255;
    p->b = 255;
    p->flag = 0;
    p->task = 0;
    return;
}

void clips_reset(void)
{
    long i;
    float z;

    z = 1.0f;
    for (i = 0; i < 256; i++) {
        clip_ctrl_clear(&g_clip_ctrls[i]);
    }
    for (i = 0; i < 512; i++) {
        clip_sprite_clear(&g_clip_sprites[i]);
        g_clip_sprites[i].z = z;
        z += 0.01f;
    }
}

void clip_sprites_depth(unsigned short first, unsigned short last, float z0, float dz)
{
    long i;
    long k;

    k = 0;
    for (i = first; i <= last; i++) {
        g_clip_sprites[i].z = k * dz + z0;
        k++;
    }
}

float clip_depth(long i, long slot)
{
    long base = 0;

    base = (unsigned short)movie_sprite_base(slot);
    return g_clip_sprites[base + i].z;
}

void clip_set_depth(unsigned short n, float z0, float dz, long unused, long slot)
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
    e = clip_entry(n, slot);
    t = e->a;
    first = ((short *)t)[2];
    last = ((short *)t)[3];
    third = ((short *)t)[4];
    base = (unsigned short)movie_sprite_base(slot);
    for (i = first; i <= last; i++) {
        g_clip_sprites[i + base].z = k * dz + z0;
        k++;
    }
}

float clip_sprite_depth(long unused, long i)
{
    float z;

    z = g_clip_sprites[i].z;
    return z;
}

void clip_hide(long i, long v, long slot)
{
    CTRL *e;

    e = clip_ctrl(i, slot);
    e->f10 = v;
    return;
}

void clip_sprites_stop(long i, long slot);

long clip_ctrl_set_task(long i, TASK *task, long slot)
{
    TASK *old;
    CTRL_WORK *w;
    CTRL *e;
    ENTRY *f;
    short *t;

    e = clip_ctrl(i, slot);
    f = clip_entry(i, slot);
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
        clip_sprites_stop(i, slot);
        return -1;
    }
    return 0;
}

long clip_sprite_set_task(long i, long n, TASK *task, long slot)
{
    TASK *old;
    SPRITE_WORK *w;
    CTRL *e;

    e = clip_ctrl(i, slot);
    old = g_clip_sprites[n].task;
    g_clip_sprites[n].task = task;
    g_clip_sprites[n].b = slot;
    g_clip_sprites[n].c = i;
    g_clip_sprites[n].flag = 1;
    g_clip_sprites[n].f20 = (unsigned short)(e->f18 - 1);
    if (old) {
        w = old->work;
        w->sub.f12 |= 64;
        return -1;
    }
    return 0;
}

/* everything off: each task told to end (bit 6 of its flags) */
void clips_stop_all(void)
{
    long i;
    TASK *task;
    SPRITE_WORK *sw;
    long unused;
    CTRL_WORK *cw;

    for (i = 0; i < 512; i++) {
        task = g_clip_sprites[i].task;
        if (task) {
            sw = task->work;
            sw->sub.f12 |= 64;
        }
        clip_sprite_clear(&g_clip_sprites[i]);
    }
    for (i = 0; i < 256; i++) {
        task = g_clip_ctrls[i].task;
        if (task) {
            cw = task->work;
            cw->flags |= 64;
        }
        clip_ctrl_clear(&g_clip_ctrls[i]);
    }
}

/* the sprites of one control line off */
void clip_sprites_stop(long i, long slot)
{
    long n;
    TASK *task;
    SPRITE_WORK *w;

    for (n = 0; n < 512; n++) {
        if (g_clip_sprites[n].c == i && g_clip_sprites[n].b == slot) {
            task = g_clip_sprites[n].task;
            if (task) {
                w = task->work;
                w->sub.f12 |= 64;
            }
            clip_sprite_clear(&g_clip_sprites[n]);
        }
    }
}

void clip_move(long i, long v6, long v8, long slot)
{
    CTRL *e;

    e = clip_ctrl(i, slot);
    e->f6 = v6;
    e->f8 = v8;
}

long clip_mark(long i, long slot)
{
    CTRL *e;

    if ((e = clip_ctrl(i, slot)) != 0) {
        return (short)e->f16;
    }
    return 0xFFFF;
}

TASK *clip_play(long i, long v24, long slot)
{
    TASK *task;
    CTRL_WORK *w;
    ENTRY *f;

    task = 0;
    f = clip_entry(i, slot);
    if (f->a) {
        task = task_start(clip_ctrl_task, "Director Ctrl", 64, 32, 0);
        if (task) {
            w = task->work;
            w->f18 = i;
            w->f16 = 0;
            w->l4 = clip_script_piece(w->f18, w->f16, slot);
            w->l8 = w->l4;
            w->flags = 0;
            w->f14 = 0;
            w->f24 = v24;
            w->f26 = 0;
            w->f20 = slot;
            w->f22 = movie_sprite_base(slot);
            w->f28 = -1;
            clip_ctrl_set_task(i, task, slot);
        }
    }
    return task;
}

void clip_stop(long i, long slot)
{
    TASK *old;
    CTRL_WORK *w;
    long unused;
    CTRL *e;

    e = clip_ctrl(i, slot);
    old = e->task;
    e->task = 0;
    e->flag = 0;
    if (old) {
        w = old->work;
        w->flags |= 64;
        clip_sprites_stop(i, slot);
    }
    return;
}

void clip_sprite_script(long i, long n, SPRITE_SUB *s, long slot);

void clip_sprite_start(long i, long n, long slot, long v224, long v226, long v220)
{
    TASK *task;
    SPRITE_WORK *w;

    task = task_start(clip_sprite_task, "Director Sprite", 64, 316, 0);
    if (task) {
        w = task->work;
        w->z = clip_sprite_depth(i, slot);
        clip_sprite_script(i, n, &w->sub, v220);
        w->f224 = v224;
        w->f226 = v226;
        w->f222 = slot;
        w->f220 = v220;
        clip_sprite_set_task(i, slot, task, v220);
    }
}

void clip_sprite_script(long i, long n, SPRITE_SUB *s, long slot)
{
    ENTRY *f;

    f = clip_entry(i, slot);
    s->f12 = 4;
    s->l8 = 0;
    s->f16 = n;
    s->f18 = i;
    s->l0 = f->f;
    s->l4 = 0;
    s->f14 = 0;
}

long clip_is_over(long i, long slot)
{
    TASK *task;
    long unused;
    CTRL *e;

    e = clip_ctrl(i, slot);
    task = e->task;
    if (task) {
        if (e->flag) {
            return 1;
        }
        return 0;
    }
    return 1;
}

long clip_is_playing(long i, long slot)
{
    TASK *task;
    CTRL *e;

    e = clip_ctrl(i, slot);
    task = e->task;
    if (task) {
        return 1;
    }
    return 0;
}
