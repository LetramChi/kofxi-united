/* demoscr.c - the demo's scripts: the commands that set its objects up, move them, play their
 * sounds and wait, and the task that runs them ("DEMO_N_TASK")
 * From kofxi-atomiswave's src/game/demoscr.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

/* an object of the demo, as far as its script commands read it */
typedef struct {
    TASK *t0;                   /* 0: its task */
    int l4;                    /* 4: its data */
    short *p8;                  /* 8: the script's start */
    short *p12;                 /* 12: where the script is */
    int *l16;                  /* 16: the scripts' offsets */
    int l20;                   /* 20 */
    unsigned char b24;
    unsigned char b25;          /* 25: its slot */
    char unk26[2];
    unsigned int l28;          /* 28: its number, from bit 12 */
    short w32;                  /* 32 */
    char unk34[2];
    float f36;                  /* 36: x */
    float f40;                  /* 40: y */
    char unk44[4];
    short w48;                  /* 48: w */
    short w50;                  /* 50: h */
    short w52;                  /* 52: y */
    short w54;                  /* 54 */
    short w56;                  /* 56: x */
    short w58;                  /* 58 */
    short w60;                  /* 60 */
    short w62;                  /* 62 */
    short w64;                  /* 64 */
    short w66;                  /* 66 */
    unsigned char b68;
    unsigned char b69;
    short w70;                  /* 70 */
    short w72;                  /* 72 */
    char unk74[98];
    unsigned char b172;                  /* 172 */
    char unk173[3];
    int l176;                  /* 176 */
    unsigned short w180;        /* 180: frames left to wait */
    char unk182[2];
    int l184;                  /* 184: flags; 4 ends the frame's commands, 64 */
    unsigned char b188;
    char b189;                  /* 189 */
    char b190;                  /* 190: its sound */
    char unk191;
    char b192;                  /* 192: a box */
    char unk193[3];
    int l196;                  /* 196: its colour */
    char b200[6];               /* 200: its edges */
    char unk206[2];
    char b208[3];               /* 208: a circle */
    char unk211;
    unsigned short w212;        /* 212: its radius */
} DOBJ;

/* the box and the circle, as their commands fill them */
typedef struct {
    char unk0[4];
    int l4;                    /* 4: the colour */
    unsigned char b8;
    unsigned char b9;
    unsigned char b10;
    unsigned char b11;
    unsigned char b12;
    unsigned char b13;
} DBOX;

typedef struct {
    char b0;
    char b1;
    char b2;
    char unk3;
    unsigned short w4;          /* 4: the radius */
} DCIRCLE;

/* a slot of the demo's objects */
/* a size */
typedef struct {
    short w0;
    short w2;
} DSIZE;

typedef struct {
    char b0;                    /* 0: in use */
    char b1;
} DSLOT;

/* a script command */
typedef short *(*DCMD)(short *p, DOBJ *o);

extern unsigned char g_demo_fade_slot;
extern unsigned char g_demo_running;
extern int g_demo_script;
extern char g_demo_cut;
extern unsigned char g_demo_picture_flags[];
/* a picture's textures (demoplay.c) */
typedef struct {
    struct {
        void *textures;
        int nbTexture;
    } tl;
    unsigned int l8;
} DTEX;
extern DTEX g_demo_pictures[];
extern DCMD g_demo_commands[];
extern TASK *g_message_tasks[];
extern void *g_demo_tasks[80];

extern unsigned char g_scene_ending;

void sound_cut(int a, unsigned char b);
char sound_play(int n, int a);
void message_window_open(void);
void sound_fade_out(int a, unsigned char b);
char winner_team_kind(void);
void task_end(TASK *t);
void tasks_clear(void);
void sounds_cut_all(void);
void demo_clear_start(void);
void demo_object_task(TASK *t);
TASK *task_start(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void syMemSet(void *p, int c, int n);

/* the file's variables, in the order they have in RAM (8C369688-8C369788) */
DSLOT g_demo_slots[64];
char D_009BB600[128];

/* the demo's script commands: each takes where the script is and its object, and gives where
 * the script goes on */

unsigned char winner_team_special_demo(void);

/* back to the start */
short *demo_cmd_restart(short *p, DOBJ *o)
{
    o->p12 = o->p8;
    p = o->p12;
    return p;
}

/* stops the sound of slot n */
short *demo_cmd_sound_stop_slot(short *p, DOBJ *o)
{
    p++;
    if (D_009BB600[*p] == -1) {
        p++;
        return p;
    }
    sound_cut(0, D_009BB600[*p]);
    D_009BB600[*p] = -1;
    p++;
    return p;
}

/* marks object n to be freed, unless it is kept */
short *demo_cmd_free_object(short *p, DOBJ *o)
{
    int n;

    p++;
    n = *p - 1;
    if (!(g_demo_picture_flags[n] & 32) && !g_demo_pictures[n].tl.textures) {
        g_demo_picture_flags[n] |= 4;
    }
    p++;
    return p;
}

/* the object no longer wants freeing */
short *demo_cmd_keep_loaded(short *p, DOBJ *o)
{
    int n;

    p++;
    n = (o->l28 >> 12) - 1;
    g_demo_picture_flags[n] &= 0xFB;
    return p;
}

void demo_winner_team_read(DOBJ *o)
{
    o->b189 = winner_team_kind();
    if (o->b188 == 12) {
        o->b189 = winner_team_special_demo();
    } else {
        o->b189 = winner_team_kind();
    }
}

/* frees the demo's task */
void demo_task_end(void)
{
    if (!g_message_tasks[0]) {
        return;
    }
    task_end(g_message_tasks[0]);
    g_message_tasks[0] = 0;
}

/* ends the demo */
void demo_end(void)
{
    int u4;
    int i;

    g_scene_ending = 255;
    g_message_tasks[0] = 0;
    tasks_clear();
    for (i = 0; i < 80; i++) {
        g_demo_tasks[i] = 0;
    }
    sounds_cut_all();
    demo_clear_start();
}

/* runs an object's script up to the command that ends its frame */
short *demo_script_run(DOBJ *o)
{
    short *p;

    p = o->p12;
    for (;;) {
        p = g_demo_commands[*p](p, o);
        if (o->l184 & 4) {
            o->l184 &= ~4;
            break;
        }
    }
    return p;
}

short *demo_cmd_layer(short *p, DOBJ *o)
{
    p++;
    o->b25 = *p;
    p++;
    return p;
}

short *demo_cmd_w32(short *p, DOBJ *o)
{
    p++;
    o->w32 = *p;
    p++;
    return p;
}

/* sets an object up from its script */
short *demo_cmd_picture(short *p, DOBJ *o)
{
    int i;
    DSIZE *q;

    q = (DSIZE *)&o->w48;
    p++;
    o->l28 = *p << 12;
    p++;
    o->w52 = *p;
    p++;
    o->w54 = *p;
    p++;
    o->w56 = *p;
    p++;
    o->w58 = *p;
    p += 3;
    o->f36 = *p;
    p++;
    o->f40 = *p;
    p++;
    o->w70 = *p;
    p++;
    o->w72 = *p;
    p++;
    o->b172 = *p;
    p++;
    o->l176 = *p;
    p++;
    o->w64 = *p;
    p++;
    o->w66 = *p;
    p++;
    o->w60 = *p;
    p++;
    o->w62 = *p;
    p++;
    o->b24 = 0;
    o->b68 = 0;
    o->b69 = 0;
    g_demo_slots[o->b25].b0 = 0;
    o->l184 &= ~64;
    if (o->b25 == g_demo_fade_slot) {
        g_demo_fade_slot--;
        for (i = 0; i < g_demo_fade_slot; i++) {
            if (g_demo_slots[i].b0 == 1) {
                g_demo_fade_slot = i;
                break;
            }
        }
    }
    g_demo_running = 1;
    return p;
}

/* moves the object */
short *demo_cmd_move(short *p, DOBJ *o)
{
    p++;
    o->w56 += *p;
    o->f36 += *p;
    p++;
    o->w52 += *p;
    o->f40 += *p;
    p++;
    return p;
}

short *demo_cmd_size(short *p, DOBJ *o)
{
    p++;
    o->w70 = *p;
    p++;
    o->w72 = *p;
    p++;
    o->w60 = *p;
    p++;
    o->w62 = *p;
    p++;
    return p;
}

short *demo_cmd_group(short *p, DOBJ *o)
{
    p++;
    o->b172 = *p;
    p++;
    g_demo_slots[o->b25].b1 = o->b172;
    return p;
}

short *demo_cmd_value(short *p, DOBJ *o)
{
    p++;
    o->l176 = *p;
    p++;
    return p;
}

const int g_8C11238C = 256;

/* starts a new object of the demo with script n */
short *demo_cmd_object(short *p, DOBJ *o)
{
    TASK *tk;
    DOBJ *w;
    int *tbl;

    p++;
    tk = task_start(demo_object_task, "DEMO_N_TASK", *p, 216, 0);
    syMemSet(tk->work, 0, 216);
    g_demo_tasks[*p] = tk;
    w = tk->work;
    w->t0 = tk;
    w->l20 = (int)o->t0;
    tbl = o->l16;
    w->l4 = (int)o->l16;
    w->p12 = (short *)(w->l4 + (unsigned short)g_8C11238C);
    w->p12 += *(int *)((short *)tbl + *p * 2);
    w->p12 = w->p12 + 128;
    w->p8 = w->p12;
    p++;
    return p;
}

short *demo_cmd_message(short *p, DOBJ *o)
{
    p++;
    if (g_demo_script) {
        message_window_open();
    }
    return p;
}

/* plays sound n as the object's */
short *demo_cmd_sound(short *p, DOBJ *o)
{
    int n;

    p++;
    n = *p;
    o->b190 = sound_play((unsigned char)n | 0x400, 0);
    p++;
    return p;
}

/* plays sound n in slot n, unless sounds are off */
short *demo_cmd_sound_slot(short *p, DOBJ *o)
{
    int n;

    p++;
    n = *p;
    if (!g_demo_cut) {
        D_009BB600[*p] = sound_play((unsigned char)n | 0x700, 0);
    }
    p++;
    return p;
}

short *demo_cmd_sound_common(short *p, DOBJ *o)
{
    int n;

    p++;
    n = *p;
    sound_play((unsigned char)n | 0x100, 0);
    p++;
    return p;
}

/* ends the object's frame here */
short *demo_cmd_frame(short *p, DOBJ *o)
{
    o->p12 = p;
    o->l184 |= 4;
    return p;
}

short *demo_cmd_none(short *p, DOBJ *o)
{
    return p;
}

/* frees the object's slot */
short *demo_cmd_end(short *p, DOBJ *o)
{
    int i;

    o->l184 |= 128;
    p++;
    g_demo_slots[o->b25].b0 = 0;
    if (o->b25 == g_demo_fade_slot) {
        g_demo_fade_slot--;
        for (i = 0; i < g_demo_fade_slot; i++) {
            if (g_demo_slots[i].b0) {
                g_demo_fade_slot = i;
                break;
            }
        }
    }
    return p;
}

/* sets up an object that draws a box */
short *demo_cmd_box(short *p, DOBJ *o)
{
    DBOX *r;
    DSIZE *q;
    DSLOT *sl;

    r = (DBOX *)&o->b192;
    q = (DSIZE *)&o->w48;
    p++;
    o->l28 = 0;
    p++;
    o->w52 = *p;
    p++;
    o->w54 = *p;
    p++;
    o->w56 = *p;
    p++;
    o->w58 = *p;
    p++;
    q->w0 = *p;
    p++;
    q->w2 = *p;
    p++;
    o->f36 = *p;
    p++;
    o->f40 = *p;
    p++;
    o->w70 = *p;
    p++;
    o->w72 = *p;
    p++;
    o->b172 = *p;
    p++;
    r->l4 = *p;
    p++;
    r->b8 = *p;
    p++;
    r->b9 = *p;
    p++;
    r->b10 = *p;
    p++;
    r->b11 = *p;
    p++;
    r->b12 = *p;
    p++;
    r->b13 = *(short *)p;
    p++;
    o->l176 = *p;
    p++;
    o->w64 = *p;
    p++;
    o->w66 = *p;
    p++;
    o->w60 = *p;
    p++;
    o->w62 = *p;
    p++;
    o->b24 = 1;
    o->b68 = 0;
    o->b69 = 0;
    o->l184 &= ~64;
    sl = &g_demo_slots[o->b25];
    if (o->w60 >= 480 && o->w62 >= 640 && r->b8 == 0 && r->b9 == 0 && r->b10 == 0 &&
        r->b11 == 0 && r->b12 == 0 && r->b13 == 0) {
        sl->b1 = o->b172;
        sl->b0 = 1;
        if (o->b25 > g_demo_fade_slot) {
            g_demo_fade_slot = o->b25;
        }
    }
    g_demo_running = 1;
    return p;
}

/* sets up an object that draws a circle */
short *demo_cmd_circle(short *p, DOBJ *o)
{
    DCIRCLE *r;
    DSIZE *q;

    r = (DCIRCLE *)o->b208;
    q = (DSIZE *)&o->w48;
    p++;
    o->l28 = 0;
    p++;
    o->w52 = *p;
    p++;
    o->w54 = *p;
    p++;
    o->w56 = *p;
    p++;
    o->w58 = *p;
    p++;
    o->w48 = *p;
    p++;
    o->w50 = *p;
    p += 3;
    o->w70 = *p;
    p++;
    o->w72 = *p;
    p++;
    o->b172 = *p;
    p++;
    r->b0 = *p;
    p++;
    r->b1 = *p;
    p++;
    r->b2 = *p;
    p++;
    o->w60 = *p;
    p++;
    o->w62 = *p;
    p++;
    o->b24 = 2;
    o->b68 = 0;
    o->b69 = 0;
    r->w4 = o->w50 >> 1;
    o->f36 = o->w56 + r->w4;
    o->f40 = o->w52 + r->w4;
    o->l184 &= ~64;
    g_demo_running = 1;
    return p;
}

short *demo_cmd_b68(short *p, DOBJ *o)
{
    p++;
    o->b68 = *p;
    p++;
    return p;
}

short *demo_cmd_b69(short *p, DOBJ *o)
{
    p++;
    o->b69 = *p;
    p++;
    return p;
}

short *demo_cmd_b192(short *p, DOBJ *o)
{
    p++;
    o->b192 = *p;
    p++;
    return p;
}

short *demo_cmd_skip(short *p, DOBJ *o)
{
    p += 2;
    return p;
}

/* keeps the object */
short *demo_cmd_keep(short *p, DOBJ *o)
{
    int n;

    p++;
    n = (o->l28 >> 12) - 1;
    g_demo_picture_flags[n] |= 2;
    return p;
}

short *demo_cmd_used(short *p, DOBJ *o)
{
    int n;

    p++;
    n = *p - 1;
    g_demo_picture_flags[n] |= 1;
    g_demo_picture_flags[n] &= 0x7F;
    p++;
    return p;
}

/* waits n frames */
short *demo_cmd_wait(short *p, DOBJ *o)
{
    if (!(o->l184 & 16)) {
        o->w180 = p[1];
        o->l184 |= 16;
    }
    if (o->w180 == 1) {
        p += 2;
        o->l184 &= ~16;
        o->l184 |= 4;
        o->p12 = p;
        return p;
    }
    o->w180--;
    o->l184 |= 4;
    o->p12 = p;
    return p;
}

/* clears the demo's slots and sounds */
void demo_slots_clear(void)
{
    int i;

    for (i = 0; i < 80; i++) {
        g_demo_slots[i].b0 = 0;
    }
    for (i = 0; i < 128; i++) {
        D_009BB600[i] = -1;
    }
    g_demo_fade_slot = 0;
    g_demo_running = 0;
}

/* stops the object's sound */
short *demo_cmd_sound_stop(short *p, DOBJ *o)
{
    p++;
    sound_fade_out(1, o->b190);
    return p;
}

/* the data */
int g_demo_script = 0;
DTEX g_demo_pictures[128] = { 0 };
unsigned char g_demo_fade_slot = 0;
unsigned char g_demo_running = 0;
DCMD g_demo_commands[] = {
    demo_cmd_wait, demo_cmd_layer, demo_cmd_w32, demo_cmd_picture, demo_cmd_move, demo_cmd_size, demo_cmd_group,
    demo_cmd_value, demo_cmd_object, demo_cmd_message, demo_cmd_sound, demo_cmd_frame, demo_cmd_none, demo_cmd_none,
    demo_cmd_end, demo_cmd_box, demo_cmd_circle, demo_cmd_b68, demo_cmd_b69, demo_cmd_b192, demo_cmd_skip,
    demo_cmd_used, demo_cmd_keep, demo_cmd_sound_slot, demo_cmd_free_object, demo_cmd_keep_loaded, demo_cmd_sound_common, demo_cmd_sound_stop_slot,
    demo_cmd_sound_stop, demo_cmd_restart
};
