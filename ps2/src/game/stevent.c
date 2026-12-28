/* stevent.c - the stage objects' event scripts: starting and running them, and the child
 * objects they start.
 * From kofxi-atomiswave's src/game/stevent.c, the same game on another board. */
#include "game/kofxi.h"

float njRandom(void);         /* 0 to 1 */

typedef struct {
    int unk[4];
    void *work;
} TASK;

/* a textured vertex (Ninja's NJS_TEXTURE_VTX, 28 bytes) */
typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned int col;
    unsigned int ocol;
} VTX;

/* where something of the stage sits, and how deep */
typedef struct {
    short x;
    short y;
    float z;
} POS;

/* what a piece of the stage draws */
typedef struct {
    int l0;
    void *p4;                   /* 4 */
    VTX vtx[4];                 /* 8 */
    int l120;                  /* 120 */
    int l124;                  /* 124 */
    short w128;                 /* 128: the texture */
    unsigned short w130;        /* 130: w */
    unsigned short w132;        /* 132: h */
    short w134;                 /* 134 */
    short w136;                 /* 136 */
    unsigned char b138;         /* 138 */
    unsigned char b139;         /* 139: a colour quad */
} QUAD;

/* a turn and its speeds (motion.c's TURN) */
typedef struct {
    float f0;                   /* 0 */
    float f4;                   /* 4 */
    int l8;                    /* 8: speed */
    int l12;                   /* 12 */
    int l16;                   /* 16: acceleration */
    int l20;                   /* 20 */
} TURN;

/* a colour and its fades (motion.c's COLOR) */
typedef struct {
    unsigned char b0;           /* 0 */
    unsigned char b1;           /* 1: the mode */
    unsigned char b2;           /* 2 */
    unsigned char b3;           /* 3 */
    unsigned char b4;           /* 4: the level now */
    unsigned char b5;           /* 5 */
    short w6;                   /* 6 */
    short w8;                   /* 8 */
    short w10;                  /* 10 */
    short w12;                  /* 12 */
    short w14;                  /* 14 */
} COLOR;

/* a part of an object (40 bytes) */
typedef struct {
    unsigned char b0;           /* 0: in use */
    char pad1[1];
    short w2;                   /* 2 */
    int l4;                    /* 4 */
    unsigned short w8;          /* 8: where its texture is cut */
    char pad10[2];
    short w12;                  /* 12 */
    short w14;                  /* 14: x */
    short w16;                  /* 16: y */
    unsigned char b18;          /* 18 */
    unsigned char b19;          /* 19 */
    unsigned char b20;          /* 20: flips */
    unsigned char b21;          /* 21: how it blends */
    COLOR c22;                  /* 22 */
    char pad38[2];
} SMOT;

/* an object's script state (24 bytes, at 292) */
typedef struct {
    unsigned char *pc;          /* 0: the next frame */
    unsigned char *base;        /* 4: where a loop goes back to */
    unsigned short flags;       /* 8 */
    unsigned short no;          /* 10: the script */
    unsigned short w12;         /* 12: this frame's flags */
    unsigned short w14;         /* 14: which commands follow */
    unsigned char b16[2];       /* 16: frames, loops so far */
    unsigned char b18;          /* 18: frames so far */
    unsigned char b19;          /* 19: how long this frame lasts */
    unsigned char b20;          /* 20 */
    char pad21[3];
} SCR;

/* an object of the stage (712 bytes) */
typedef struct {
    POS pt;                     /* 0: where, how deep */
    int l8;                    /* 8: x, moved by */
    int l12;                   /* 12: y */
    int l16;                   /* 16: speed x */
    int l20;                   /* 20: speed y */
    int l24;                   /* 24: acceleration x */
    int l28;                   /* 28: acceleration y */
    unsigned char b32;          /* 32: x set by the script */
    unsigned char b33;          /* 33: y */
    char pad34[2];
    int l36;                   /* 36 */
    int l40;                   /* 40 */
    int l44;                   /* 44 */
    int l48;                   /* 48 */
    int l52;                   /* 52 */
    int l56;                   /* 56: x, the fraction */
    int l60;                   /* 60: y, the fraction */
    short w64;                  /* 64: how far it may go, x */
    short w66;                  /* 66: y */
    int l68;                   /* 68 */
    int l72;                   /* 72 */
    TURN t76;                   /* 76: its scale, and how it changes */
    char unk100[12];
    int l112;                  /* 112 */
    int l116;                  /* 116 */
    unsigned char b120;         /* 120 */
    unsigned char b121;         /* 121: the layer */
    char unk122[2];
    float f124;                 /* 124 */
    float f128;                 /* 128 */
    unsigned short w132;        /* 132: the motion */
    short w134;                 /* 134 */
    unsigned short w136;        /* 136 */
    char unk138[2];
    QUAD q;                     /* 140 */
    char unk280[12];
    SCR scr;                    /* 292: its script */
    SMOT m316[6];               /* 316: its parts */
    int l556;                  /* 556 */
    int l560;                  /* 560 */
    void *p564;                 /* 564: its event script */
    void *p568;                 /* 568: where the script began */
    unsigned short w572[2];              /* 572: frames run, ... */
    char unk576[2];
    unsigned short w578[4];     /* 578: the script's variables */
    char unk586[2];
    int l588;                  /* 588 */
    short w592;                 /* 592 */
    short w594;                 /* 594 */
    short w596;                 /* 596 */
    short w598;                 /* 598 */
    char unk600[18];
    short w618;                 /* 618 */
    short w620;                 /* 620 */
    short w622;                 /* 622 */
    short w624;                 /* 624 */
    short w626;                 /* 626 */
    unsigned char b628;         /* 628 */
    char unk629[71];
    char b700;         /* 700 */
    char unk701[3];
    unsigned int l704;         /* 704 */
    unsigned char b708;         /* 708 */
    char unk709[3];
} SOBJ;

/* the stage's flags (stage.c) */
typedef struct {
    short dx;
    short dy;
    unsigned char b6;
    unsigned char b7;
    unsigned char b8;
    unsigned char b9;
    unsigned char b10;
    char pad11[1];
    short w12;
    short w14;
} STAGESHAKE;
extern unsigned short g_stage_flags;
extern STAGESHAKE g_stage_state;

/* a point on the stage */
typedef struct {
    unsigned short x;
    unsigned short y;
} POINT;

/* the stage now (stage.c) */
typedef struct {
    char b0;
    char b1;
    unsigned short w;           /* 2: width */
    unsigned short h;           /* 4: height */
    short hw;
    short hh;
    POINT centre;
    short top;
    short bottom;
    short left;
    short right;
    char pad22[2];
    unsigned char *data;
    unsigned char *mdata;
} STAGE;
extern STAGE g_stage;

/* the camera (stage.c) */
typedef struct {
    short x;
    short y;
    float zoom;
    char unk8[4];
    short y0;                   /* 12: its edges */
    short y1;
    short x0;
    short x1;
} CAMERA;
extern CAMERA camera_ptr;

/* what this file sets in an effect started by object_cmd_clip */
typedef struct {
    char unk0[26];
    short w26;                  /* 26: the layer */
} EFFECT;

/* what this file reads of a fighter */
typedef struct {
    short x;                    /* 0 */
    short y;                    /* 2 */
    char unk4[6];
    short w10;                  /* 10 */
    char unk12[1004];
    int l1016;                 /* 1016 */
    int l1020;                 /* 1020 */
    char unk1024[56];
    unsigned char b1080;        /* 1080 */
} FIGHTER;

extern int (*D_00361D60[])(short *p, COLOR *c, unsigned char n);
extern int (*D_00361DD0[])(short *p, void *c, unsigned char n);
extern int (*g_part_commands[])(short *p, TURN *t, unsigned char n);
extern int (*g_movement_commands_as2[])(short *p, SOBJ *o, unsigned char n);
void sound_play(unsigned int v, SOBJ *o);
int fixed_mul(int a, int b);
extern unsigned short *D_0092EF78;  /* the stage's event scripts */
extern int (*g_object_commands[61])(unsigned short *p, SOBJ *o, TASK *t);
unsigned short stage_motion_entry(unsigned short n);
void halt();
void task_end(TASK *t);

typedef struct {
    short x;
    short y;
    unsigned short w4;          /* 4: how far either way, at random */
    unsigned short w6;
    char b8;
} EVPOS;

/* the file's variables, in the order they have in RAM (8C217F20-8C217F2C) */
EVPOS g_object_area;                       /* set by object_cmd_area_set; read elsewhere */

/* reset an object's state */
void object_reset(SOBJ *o)
{
    o->w136 = 0xFFFF;
    o->b628 = 3;
    o->p564 = 0;
    o->p568 = 0;
    o->w578[0] = 0;
    o->w578[1] = 0;
    o->w578[2] = 0;
    o->w578[3] = 0;
    o->l588 = 0;
    o->w592 = 0;
    o->w594 = 0;
    o->w596 = 0;
    o->w598 = 0;
    o->w618 = 0;
    o->w620 = 0;
    o->w622 = 0;
    o->w624 = 0;
    o->w626 = 0;
    o->w572[0] = 0;
    o->w572[1] = 0;
    o->l556 = 0;
    o->l560 = 0;
    o->b700 = 0;
}

void object_event_clear(SOBJ *o);
TASK *task_start(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void object_movement_clear(SOBJ *w);
void object_script_clear(SCR *s);
void object_reset(SOBJ *o);
void object_motion_clear(SMOT *m);
void quad_reset(QUAD *q);
void object_event_frame(TASK *t);
int object_script_set(unsigned short n, SCR *s);
SOBJ *task_parent_work(TASK *t);
short object_script_at_end(SCR *s);
int stage_floor_under(int a, SOBJ *o, int b);
int object_child_start(unsigned short no, unsigned short a, unsigned short kind, short x, short y, TASK *t);
void object_frame(SOBJ *o);
int rand(void);
int script_compare(int v, int a, int b);
void script_ask_action(SOBJ *o, unsigned short no);
TASK *clip_play(int no, int a, int b);
void clip_set_depth(unsigned short no, float z, float dz, int a, int b);
void clip_move(int no, short x, short y, int a);
FIGHTER *side_fighter(int i);
int clip_is_over(int no, int a);
int object_script_start(SCR *s);
int object_script_frame(SOBJ *o);
int object_script_next(SOBJ *o);

void object_event_clear(SOBJ *o)
{
    o->b628 = 3;
    o->w136 = 0xFFFF;
    o->p564 = 0;
    o->p568 = 0;
    o->l588 = 0;
    o->w592 = 0;
    o->w594 = 0;
    o->w596 = 0;
    o->w598 = 0;
    o->w618 = 0;
    o->w620 = 0;
    o->w622 = 0;
    o->w624 = 0;
    o->w626 = 0;
    o->b700 = 0;
}

/* the start of event script n */
unsigned char *object_event_script(int n)
{
    unsigned char *r;
    unsigned short *p;
    unsigned short cnt;
    unsigned int off;

    p = D_0092EF78;
    cnt = *p++;
    r = (unsigned char *)(p + cnt + 1);
    if (cnt >= n) {
        off = p[n];
        p += cnt;
        r = (unsigned char *)p;
        r += off;
    }
    return r;
}

/* start an object's event script, or end it */
int object_event_set(SOBJ *o, unsigned short no)
{
    if (no != 0xFFFF) {
        o->w136 = no;
    } else {
        o->b628 |= 4;
    }
    return 1;
}

/* run an object's event script for this frame */
void object_event_frame(TASK *t)
{
    SCR *s;
    SOBJ *o;
    char n;
    int a40;
    int a36;
    int a32;
    unsigned short *p;
    unsigned short c;
    int r;
    unsigned short no;
    int l12;
    int a8;
    int a4;
    int f;

    no = 0xFFFF;
    l12 = 0;
    o = t->work;
    s = &o->scr;
    o->l704 &= ~1;
    if (o->w136 != 0xFFFF) {
        o->w134 = o->w136;
        o->w136 = 0xFFFF;
        o->l704 |= 1;
        object_event_clear(o);
    }
    o->w136 = 0xFFFF;
    f = o->b628;
    if (o->b628 & 1) {
        no = stage_motion_entry(o->w134);
        o->p564 = object_event_script(no);
        o->p568 = o->p564;
        o->b628 &= ~1;
    }
    o->l588 = 0;
    p = o->p564;
    if (g_stage_flags & 32) {
        o->scr.flags |= 1536;
    } else {
        o->scr.flags &= ~1536;
    }
    if (!(g_stage_flags & 2)) {
        o->w572[0]++;
        for (n = 0; ; n++) {
            c = *p++;
            if (c == 0xFFFF) {
                break;
            }
            if ((c & 0xF000) == 0xA000) {
                c &= 4095;
            } else {
                halt();
            }
            r = g_object_commands[c](p, o, t);
            p += r & 15;
            if ((r & 240) == 32) {
                task_end(t);
                return;
            }
            if ((r & 240) == 16) {
                break;
            }
        }
        o->b628 |= 32;
    }
    return;
}

/* start a child object running event script no, placed from its parent */
int object_child_start(unsigned short no, unsigned short a, unsigned short kind, short x, short y, TASK *t)
{
    TASK *c;
    SOBJ *o;
    SOBJ *po;
    QUAD *q;

    c = task_start(object_event_frame, "", 39, 712, t);
    if (c != 0) {
        o = c->work;
        po = t->work;
        object_movement_clear(o);
        object_script_clear(&o->scr);
        object_reset(o);
        object_motion_clear(o->m316);
        q = &o->q;
        quad_reset(q);
        o->b121 = po->b121;
        o->pt.x = po->pt.x + x;
        o->pt.y = po->pt.y + y;
        o->l112 = po->l112;
        o->l116 = po->l116;
        o->l556 = x;
        o->l560 = y;
        o->w132 = 0;
        o->w134 = no;
        o->w136 = 0xFFFF;
        o->b120 = po->b120;
        o->f124 = 1.0f;
        o->f128 = 1.0f;
        o->t76.f0 = 1.0f;
        o->t76.f4 = 1.0f;
        switch (kind) {
        case 0:
            o->pt.z = po->pt.z + 0.00100000005f;
            break;
        case 1:
            o->pt.z = po->pt.z - 0.00100000005f;
            break;
        case 2:
            o->pt.z = po->pt.z + 0.00100000005f;
            break;
        case 3:
            o->pt.z = po->pt.z - 0.00100000005f;
            break;
        default:
            break;
        }
        return 1;
    }
    return 0;
}

/* event commands (the table at 8C12A9F0): each returns the words it read, plus 16 to stop
 * for this frame and 32 to end the object */

/* go to event script n */
int object_cmd_goto(unsigned short *p, SOBJ *o, TASK *t)
{
    object_event_set(o, *p);
    return 1;
}

/* start object script n */
int object_cmd_script(unsigned short *p, SOBJ *o, TASK *t)
{
    SCR *s;

    if (o->b628 & 2) {
        s = &o->scr;
        object_script_set(*p, s);
    }
    o->b700 = 1;
    return 1;
}

/* start a child object */
int object_command_child_start(unsigned short *p, SOBJ *o, TASK *t)
{
    short w10;
    short no;
    short a;
    short kind;
    short x;
    unsigned short y;

    if (o->b628 & 2) {
        object_child_start(p[0], p[1], p[2], p[3], p[4], t);
    }
    return 5;
}

int object_cmd_none3(unsigned short *p, SOBJ *o, TASK *t)
{
    return 0;
}

/* restart the frame count */
int object_cmd_count_restart(unsigned short *p, SOBJ *o, TASK *t)
{
    o->w572[0] = 0;
    return 0;
}

/* follow the parent object, so far from it */
int object_cmd_follow_parent(unsigned short *p, SOBJ *o, TASK *t)
{
    SOBJ *po;
    short dx;
    short dy;

    dx = *p++;
    dy = *p++;
    po = task_parent_work(t);
    o->b120 = po->b120;
    if (po->b120 & 2) {
        o->pt.x = po->pt.x - (o->l556 + dx);
        o->l56 = 0;
    } else {
        o->pt.x = po->pt.x + (o->l556 + dx);
        o->l56 = 0;
    }
    if (po->b120 & 1) {
        o->pt.y = po->pt.y - (o->l560 + dy);
        o->l60 = 0;
    } else {
        o->pt.y = o->l560 + dy + po->pt.y;
        o->l60 = 0;
    }
    return 2;
}

/* go to event script n once the object script is on its last frame, after so many loops */
int object_cmd_goto_at_end(unsigned short *p, SOBJ *o, TASK *t)
{
    SCR *s;
    unsigned short no;
    unsigned short n;

    no = *p++;
    n = *p++;
    if (n) {
        n--;
    }
    s = &o->scr;
    if (object_script_at_end(s) && n <= s->b16[1]) {
        object_event_set(o, no);
    }
    return 2;
}

int object_cmd_none7(unsigned short *p, SOBJ *o, TASK *t)
{
    return 2;
}

/* go to event script n when falling onto something */
int object_cmd_goto_on_floor(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    unsigned short b;
    unsigned short a;

    no = *p++;
    a = *p++;
    b = *p++;
    if (o->l20 < 0) {
        if (stage_floor_under(a, o, b)) {
            object_event_set(o, no);
        }
    }
    return 3;
}

int object_cmd_none9(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

int object_cmd_none10(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

int object_cmd_none11(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

int object_cmd_none12(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

int object_cmd_none13(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

int object_cmd_none14(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

int object_cmd_none15(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

/* go to event script n once the frame count reaches so much */
int object_cmd_goto_after(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    unsigned short n;

    no = *p++;
    n = *p++;
    if (o->w572[0] >= n) {
        object_event_set(o, no);
    }
    return 2;
}

/* go to event script n when the parent object changed its script */
int object_cmd_goto_parent_changed(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    SOBJ *po;

    if (!(o->b628 & 2)) {
        no = *p++;
        po = task_parent_work(t);
        if (po->l704 & 1) {
            object_event_set(o, no);
        }
    }
    return 1;
}

int object_cmd_none18(unsigned short *p, SOBJ *o, TASK *t)
{
    return 6;
}

/* go to event script n when off the stage, or off the screen */
int object_cmd_goto_off_screen(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    unsigned short k;
    int l4;
    int n;

    n = 0;
    no = *p++;
    k = *p++;
    if (k) {
        if (o->b628 & 8) {
            if (o->pt.y < 0) {
                n++;
            }
            if (o->pt.y > g_stage.h) {
                n++;
            }
            if (o->pt.x < 0) {
                n++;
            }
            if (o->pt.x > g_stage.w) {
                n++;
            }
            if (n) {
                object_event_set(o, no);
            }
        }
    } else {
        if (o->b628 & 16) {
            if (o->pt.y < camera_ptr.y0) {
                n++;
            }
            if (o->pt.y > camera_ptr.y1) {
                n++;
            }
            if (o->pt.x < camera_ptr.x0) {
                n++;
            }
            if (o->pt.x > camera_ptr.x1) {
                n++;
            }
            if (n) {
                object_event_set(o, no);
            }
        }
    }
    return 2;
}

/* wait here until the event script is changed */
int object_cmd_wait(unsigned short *p, SOBJ *o, TASK *t)
{
    if (o->b628 & 4) {
        o->p564 = p;
        o->b628 &= ~4;
        o->b628 |= 2;
    } else {
        o->b628 &= ~2;
    }
    return 16;
}

int object_cmd_draw(unsigned short *p, SOBJ *o, TASK *t)
{
    if (o->b700) {
        object_frame(o);
    }
    return 0;
}

/* go to event script n once the x speed down to so much */
int object_cmd_goto_vx_down_to(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    int v;

    no = *p++;
    v = *p << 16;
    if (o->l16 <= v) {
        object_event_set(o, no);
    }
    return 2;
}

/* go to event script n once the x speed up to so much */
int object_cmd_goto_vx_up_to(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    int v;

    no = *p++;
    v = *p << 16;
    if (o->l16 >= v) {
        object_event_set(o, no);
    }
    return 2;
}

/* go to event script n once the y speed down to so much */
int object_cmd_goto_vy_down_to(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    int v;

    no = *p++;
    v = *p << 16;
    if (o->l20 <= v) {
        object_event_set(o, no);
    }
    return 2;
}

/* go to event script n once the y speed up to so much */
int object_cmd_goto_vy_up_to(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    int v;

    no = *p++;
    v = *p << 16;
    if (o->l20 >= v) {
        object_event_set(o, no);
    }
    return 2;
}

float random_number(void);

/* go to one of four event scripts, by chance, each with its weight out of 256 */
int object_cmd_goto_random(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no[4];
    short w[4];
    unsigned short v;
    unsigned short r;
    unsigned short i;

    no[0] = *p++;
    no[1] = *p++;
    no[2] = *p++;
    no[3] = *p++;
    v = *p++;
    w[0] = (unsigned char)(v >> 8);
    w[1] = (unsigned char)v;
    v = *p++;
    w[2] = (unsigned char)(v >> 8);
    w[3] = (unsigned char)v;
    r = random_number() * 256.0f;
    v = 0;
    for (i = 0; i < 4; i++) {
        v += w[i];
        if (r <= v) {
            break;
        }
    }
    v = i & 3;
    o->w136 = no[v];
    return 6;
}

int object_cmd_none27(unsigned short *p, SOBJ *o, TASK *t)
{
    return 2;
}

/* end the object */
int object_cmd_end(unsigned short *p, SOBJ *o, TASK *t)
{
    return 32;
}

/* set the height, from the floor or from the top of the screen */
int object_cmd_height(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short y;
    unsigned short k;
    int l0;

    k = *p++;
    y = *p++ * o->f128;
    if (k) {
        o->pt.y = y + 672;
    } else {
        o->pt.y = camera_ptr.y1 + y;
    }
    return 2;
}

/* set variable i */
int object_cmd_var_set(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    o->w578[i] = v;
    return 2;
}

/* add to variable i */
int object_cmd_var_add(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short i;
    unsigned short v;

    i = *p++;
    v = *p++;
    o->w578[i] += v;
    return 2;
}

/* take from variable i */
int object_cmd_var_sub(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    o->w578[i] -= v;
    return 2;
}

/* go to event script n when variable i passes a test */
int object_cmd_goto_var(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    unsigned short i;
    unsigned short a;
    unsigned short b;
    unsigned short r;

    r = 0;
    no = *p++;
    i = *p++;
    a = *p++;
    b = *p++;
    if (r = script_compare(o->w578[i], a, b)) {
        script_ask_action(o, no);
    }
    return 4;
}

/* go to event script n when the parent object's script is ... */
int object_cmd_goto_parent_flag16(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    SOBJ *po;

    no = *p++;
    po = task_parent_work(t);
    if (po->scr.flags & 16) {
        script_ask_action(o, no);
    }
    return 1;
}

/* go to event script n when the parent object's script is ... */
int object_cmd_goto_parent_flag32(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    SOBJ *po;

    no = *p++;
    po = task_parent_work(t);
    if (po->scr.flags & 32) {
        script_ask_action(o, no);
    }
    return 1;
}

/* set the parent object's variable i */
int object_cmd_parent_var_set(unsigned short *p, SOBJ *o, TASK *t)
{
    int l8;
    SOBJ *po;
    unsigned short i;
    unsigned short v;

    i = *p++;
    v = *p++;
    po = task_parent_work(t);
    po->w578[i] = v;
    return 2;
}

/* add to the parent object's variable i */
int object_cmd_parent_var_add(unsigned short *p, SOBJ *o, TASK *t)
{
    SOBJ *po;
    unsigned short i;
    unsigned short v;

    i = *p++;
    v = *p++;
    po = task_parent_work(t);
    po->w578[i] += v;
    return 2;
}

/* take from the parent object's variable i */
int object_cmd_parent_var_sub(unsigned short *p, SOBJ *o, TASK *t)
{
    SOBJ *po;
    unsigned short i;
    unsigned short v;

    i = *p++;
    v = *p++;
    po = task_parent_work(t);
    po->w578[i] -= v;
    return 2;
}

/* go to event script n when the parent object's variable i passes a test */
int object_cmd_goto_parent_var(unsigned short *p, SOBJ *o, TASK *t)
{
    SOBJ *po;
    unsigned short no;
    unsigned short i;
    unsigned short a;
    unsigned short b;
    unsigned short r;

    r = 0;
    no = *p++;
    i = *p++;
    a = *p++;
    b = *p++;
    po = task_parent_work(t);
    if (r = script_compare(po->w578[i], a, b)) {
        script_ask_action(o, no);
    }
    return 4;
}

/* place the object: on the stage or on the screen, set or moved, facing or not */
int object_cmd_place(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short k;
    unsigned short mode;
    short x;
    short y;

    k = *p++;
    mode = *p++;
    x = *p++;
    y = *p++;
    if (o->b628 & 2) {
        switch (mode) {
        case 0:
            if (k) {
                o->pt.x = x;
                o->pt.y = y;
            } else {
                o->pt.x = camera_ptr.x0 + x;
                o->pt.y = camera_ptr.y0 + y;
            }
            break;
        case 1:
            o->pt.x += x;
            o->pt.y += y;
            break;
        case 2:
            if (k) {
                if (o->b120 & 2) {
                    o->pt.x = x;
                } else {
                    o->pt.x = g_stage.w - x;
                }
                if (o->b120 & 1) {
                    o->pt.y = y;
                } else {
                    o->pt.y = g_stage.h - y;
                }
            } else {
                if (o->b120 & 2) {
                    o->pt.x = camera_ptr.x0 + x;
                } else {
                    o->pt.x = camera_ptr.x1 - x;
                }
                if (o->b120 & 1) {
                    o->pt.y = camera_ptr.y0 + y;
                } else {
                    o->pt.y = camera_ptr.y1 - y;
                }
            }
            break;
        case 3:
            if (o->b120 & 2) {
                o->pt.x += x;
            } else {
                o->pt.x -= x;
            }
            if (o->b120 & 1) {
                o->pt.y += y;
            } else {
                o->pt.y -= y;
            }
            break;
        }
    }
    return 4;
}

/* turn the object round */
int object_cmd_turn(unsigned short *p, SOBJ *o, TASK *t)
{
    o->b120 ^= 2;
    return 0;
}

/* wait here until the event script is changed, without stopping */
int object_cmd_wait_running(unsigned short *p, SOBJ *o, TASK *t)
{
    if (o->b628 & 4) {
        o->p564 = p;
        o->b628 &= ~4;
        o->b628 |= 2;
    } else {
        o->b628 &= ~2;
    }
    return 128;
}

int object_cmd_counts_clear(unsigned short *p, SOBJ *o, TASK *t)
{
    o->w620 = 0;
    o->w622 = 0;
    o->w624 = 0;
    o->w626 = 0;
    return 0;
}

/* go to event script n when the place, on the stage or on the screen, passes two tests */
int object_cmd_goto_place(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    unsigned short k;
    unsigned short opx;
    unsigned short opy;
    short vx;
    short vy;
    short x;
    short y;
    unsigned short rx;
    unsigned short ry;

    rx = 0;
    ry = 0;
    no = *p++;
    k = *p++;
    opx = *p++;
    vx = *p++;
    opy = *p++;
    vy = *p++;
    if (k) {
        x = o->pt.x;
        y = o->pt.y;
    } else {
        x = camera_ptr.x0 - o->pt.x;
        y = camera_ptr.y0 - o->pt.y;
    }
    rx = script_compare(x, vx, opx);
    ry = script_compare(y, vy, opy);
    if (rx && ry) {
        object_event_set(o, no);
    }
    return 6;
}

int object_cmd_finish(unsigned short *p, SOBJ *o, TASK *t)
{
    o->b628 |= 4;
    return 0;
}

int object_cmd_area_set(unsigned short *p, SOBJ *o, TASK *t)
{
    g_object_area.x = (short)*p++ * o->f124;
    g_object_area.y = (short)*p++ * o->f128;
    g_object_area.w4 = *p++;
    g_object_area.w6 = *p++;
    g_object_area.b8 = *p++;
    return 5;
}

/* start one of two child objects, at random, somewhere near the place set by object_cmd_area_set */
int object_cmd_child_random(unsigned short *p, SOBJ *o, TASK *t)
{
    int l32;
    int l28;
    int i;
    int dx;
    int dy;
    unsigned short no[2];
    unsigned short a[2];
    unsigned short kind[2];
    short x;
    short y;

    if (o->b628 & 2) {
        no[0] = *p++;
        a[0] = *p++;
        kind[0] = *p++;
        no[1] = *p++;
        a[1] = *p++;
        kind[1] = *p++;
        i = random_number() * 2.0f;
        dx = (int)(random_number() * g_object_area.w4 * 2.0f) - g_object_area.w4;
        dy = (int)(random_number() * g_object_area.w6 * 2.0f) - g_object_area.w6;
        x = g_object_area.x + dx;
        y = g_object_area.y + dy;
        object_child_start(no[i], a[i], kind[i], x, y, t);
    }
    return 6;
}

/* go to event script n after a random number of frames, between two counts */
int object_cmd_goto_after_random(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    short w4;
    unsigned short hi;
    unsigned short lo;

    no = *p++;
    lo = *p++;
    hi = *p++;
    if (o->b628 & 2) {
        o->w572[1] = lo + (int)(random_number() * (hi - lo));
    }
    if (o->w572[0] >= o->w572[1]) {
        object_event_set(o, no);
    }
    return 3;
}

/* face one way or the other */
int object_cmd_face(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short k;

    k = *p++;
    switch (k) {
    case 0:
        o->b120 |= 2;
        break;
    case 1:
        o->b120 &= ~2;
        break;
    }
    return 1;
}

/* set variable i to a random number below m */
int object_cmd_var_set_random(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short i;
    unsigned int m;

    i = *p++;
    m = *p++;
    o->w578[i] = m * random_number();
    return 2;
}

/* add a random number below m to variable i */
int object_cmd_var_add_random(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    o->w578[i] += random_number() * m;
    return 2;
}

/* take a random number below m from variable i */
int object_cmd_var_sub_random(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    o->w578[i] -= random_number() * m;
    return 2;
}

/* set the parent object's variable i to a random number below m */
int object_cmd_parent_var_set_random(unsigned short *p, SOBJ *o, TASK *t)
{
    int l8;
    SOBJ *po;
    unsigned short i;
    unsigned int m;

    i = *p++;
    m = *p++;
    po = task_parent_work(t);
    po->w578[i] = m * random_number();
    return 2;
}

/* add a random number below m to the parent object's variable i */
int object_cmd_parent_var_add_random(unsigned short *p, SOBJ *o, TASK *t)
{
    SOBJ *po;
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    po = task_parent_work(t);
    po->w578[i] += random_number() * m;
    return 2;
}

/* take a random number below m from the parent object's variable i */
int object_cmd_parent_var_sub_random(unsigned short *p, SOBJ *o, TASK *t)
{
    SOBJ *po;
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    po = task_parent_work(t);
    po->w578[i] -= random_number() * m;
    return 2;
}

/* start effect n at the object, just in front of it */
int object_cmd_clip(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    TASK *c;
    EFFECT *e;

    no = *p++;
    if (o->b628 & 2) {
        c = clip_play(no, 2, 1);
        if (c) {
            clip_set_depth(no, o->pt.z, 0.00100000005f, 2, 1);
            e = c->work;
            e->w26 = o->b121;
            clip_move(no, o->pt.x, o->pt.y, 1);
        }
    }
    return 1;
}

/* go to event script n by how many fighters are inside a box */
int object_cmd_goto_fighters_in_box(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    unsigned short k;
    short y0;
    short y1;
    short x0;
    short x1;
    unsigned short e;
    short w16;
    int i;
    FIGHTER *f;
    int n;
    short x;
    short y;

    n = 0;
    no = *p++;
    k = *p++;
    y0 = *p++;
    y1 = *p++;
    x0 = *p++;
    x1 = *p++;
    e = *p++;
    for (i = 0; i < 4; i++) {
        f = side_fighter(i);
        if (f) {
            x = f->x;
            y = f->y;
            if (x0 <= x && x1 >= x && y0 <= y && y1 >= y) {
                n++;
            }
        }
    }
    if (k) {
        if (e) {
            if (n <= 1) {
                object_event_set(o, no);
            }
        } else {
            if (n >= 1) {
                object_event_set(o, no);
            }
        }
    } else {
        if (e) {
            if (n == 0) {
                object_event_set(o, no);
            }
        } else {
            if (n >= 2) {
                object_event_set(o, no);
            }
        }
    }
    return 7;
}

/* go to event script n when a fighter is level with x */
int object_cmd_goto_fighter_at(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    FIGHTER *f;
    int n;
    short v;
    short x;
    short y;
    int i;

    n = 0;
    no = *p++;
    v = *p++;
    for (i = 0; i < 4; i++) {
        f = side_fighter(i);
        if (f) {
            x = f->x;
            y = f->w10;
            if (x < v && v <= y) {
                n++;
            } else if (y <= v && v < x) {
                n++;
            }
        }
    }
    if (n) {
        object_event_set(o, no);
    }
    return 2;
}

/* go to event script n when the stage is shaking this way */
int object_cmd_goto_shaking(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    unsigned short k;

    no = *p++;
    k = *p++;
    if (g_stage_flags & 4) {
        if (g_stage_state.b6 == k) {
            object_event_set(o, no);
        }
    }
    return 2;
}

/* go to event script n when effect m is ... */
int object_cmd_goto_clip_over(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short m;
    unsigned short no;
    int l4;
    int l0;

    no = *p++;
    m = *p++;
    if (clip_is_over(m, 1)) {
        object_event_set(o, no);
    }
    return 2;
}

/* the event commands, by number */
int (*g_object_commands[61])(unsigned short *p, SOBJ *o, TASK *t) = {
    object_cmd_goto,
    object_cmd_script,
    object_command_child_start,
    object_cmd_none3,
    object_cmd_count_restart,
    object_cmd_follow_parent,
    object_cmd_goto_at_end,
    object_cmd_none7,
    object_cmd_goto_on_floor,
    object_cmd_none9,
    object_cmd_none10,
    object_cmd_none11,
    object_cmd_none12,
    object_cmd_none13,
    object_cmd_none14,
    object_cmd_none15,
    object_cmd_goto_after,
    object_cmd_goto_parent_changed,
    object_cmd_none18,
    object_cmd_goto_off_screen,
    object_cmd_wait,
    object_cmd_draw,
    object_cmd_goto_vx_down_to,
    object_cmd_goto_vx_up_to,
    object_cmd_goto_vy_down_to,
    object_cmd_goto_vy_up_to,
    object_cmd_goto_random,
    object_cmd_none27,
    object_cmd_end,
    object_cmd_height,
    object_cmd_var_set,
    object_cmd_var_add,
    object_cmd_var_sub,
    object_cmd_goto_var,
    object_cmd_goto_parent_flag16,
    object_cmd_goto_parent_flag32,
    object_cmd_parent_var_set,
    object_cmd_parent_var_add,
    object_cmd_parent_var_sub,
    object_cmd_goto_parent_var,
    object_cmd_place,
    object_cmd_turn,
    object_cmd_wait_running,
    object_cmd_counts_clear,
    object_cmd_goto_place,
    object_cmd_finish,
    object_cmd_area_set,
    object_cmd_child_random,
    object_cmd_goto_after_random,
    object_cmd_face,
    object_cmd_var_set_random,
    object_cmd_var_add_random,
    object_cmd_var_sub_random,
    object_cmd_parent_var_set_random,
    object_cmd_parent_var_add_random,
    object_cmd_parent_var_sub_random,
    object_cmd_clip,
    object_cmd_goto_fighters_in_box,
    object_cmd_goto_fighter_at,
    object_cmd_goto_shaking,
    object_cmd_goto_clip_over,
};
