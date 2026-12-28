/* stobj.c - the stage's objects: their scripts (block 13 of the stage data), the frame reader
 * that sets each part's texture cut, place and colour, and the script's commands.
 * From kofxi-atomiswave's src/game/stobj.c, the same game on another board. */
#include "game/kofxi.h"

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
    short w572[2];              /* 572: frames run, ... */
    char unk576[2];
    short w578;                 /* 578 */
    short w580;                 /* 580 */
    short w582;                 /* 582 */
    short w584;                 /* 584 */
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
    unsigned char b700;         /* 700 */
    char unk701[3];
    unsigned int l704;         /* 704 */
    unsigned char b708;         /* 708 */
    char unk709[3];
} SOBJ;

/* the stage's flags (stage.c) */
typedef struct {
    unsigned short flags;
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
} STAGEFLAGS;
extern STAGEFLAGS g_stage_flags;

/* what this file reads of a fighter */
typedef struct {
    char unk0[1016];
    int l1016;                 /* 1016 */
    int l1020;                 /* 1020 */
    char unk1024[56];
    unsigned char b1080;        /* 1080 */
} FIGHTER;

extern unsigned char *D_0092EF88;   /* the stage's data */
extern int D_01DC0388;
extern int (*D_00361D60[])(short *p, COLOR *c, unsigned char n);
extern int (*D_00361DD0[])(short *p, void *c, unsigned char n);
extern int (*g_part_commands[])(short *p, TURN *t, unsigned char n);
extern int (*g_movement_commands_as2[12])(short *p, SOBJ *o, unsigned char n);
void sound_play(unsigned int v, SOBJ *o);
int fixed_mul(int a, int b);
extern unsigned short *D_0092EF78;  /* the stage's event scripts */
extern int (*g_object_commands[])(unsigned short *p, SOBJ *o, TASK *t);
unsigned short stage_motion_entry(short n);
void halt();
void task_end(TASK *t);
void object_event_clear(SOBJ *o);
TASK *task_start(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void object_movement_clear(SOBJ *w);
void object_script_clear(SCR *s);
void object_reset(SOBJ *o);
void object_motion_clear(SMOT *m);
void quad_reset(QUAD *q);
void object_event_frame(TASK *t);
int object_script_start(SCR *s);
int object_script_frame(SOBJ *o);
int object_script_next(SOBJ *o);

/* clear a script's counters */
void object_script_counters_clear(SCR *s)
{
    s->b16[0] = 0;
    s->b16[1] = 0;
    s->b18 = 0;
    s->b19 = 0;
    s->w12 = 0;
    s->w14 = 0;
    s->b20 = 0;
}

/* clear a script */
void object_script_clear(SCR *s)
{
    s->pc = 0;
    s->base = 0;
    s->flags = 0;
    s->no = 0;
    object_script_counters_clear(s);
}

/* start script n at the next frame */
int object_script_set(short n, SCR *s)
{
    s->no = n;
    s->flags |= 8;
    return 0;
}

/* a frame of an object's script */
int object_script_run(SOBJ *o)
{
    SCR *s;

    s = &o->scr;
    if (s->flags & 8) {
        object_script_start(s);
    }
    object_script_frame(o);
    return 0;
}

/* go to the start of a script: block 13 of the stage data is a table of them */
int object_script_start(SCR *s)
{
    unsigned short n;
    unsigned short off;
    unsigned short *p;

    p = (unsigned short *)(D_0092EF88 + 26);
    off = *p;
    p = (unsigned short *)(D_0092EF88 + off);
    n = *p;
    if (n >= s->no) {
        s->pc = (unsigned char *)p++;
        s->pc += p[s->no];
        s->base = s->pc;
        s->flags &= 0xF77F;
        object_script_counters_clear(s);
        return 1;
    } else {
        return -1;
    }
}

/* count the frames, and read the next one when this one is over */
int object_script_frame(SOBJ *o)
{
    SCR *s;

    s = &o->scr;
    if (!(s->flags & 512)) {
        if (s->b18 >= s->b19) {
            if (s->flags & 8) {
                s->b18 = 0;
                s->b16[0] = 0;
                if (s->w12 & 0xC000) {
                    s->b16[0] = 0;
                    s->b16[1]++;
                }
                s->flags &= 0xFFF7;
                s->flags |= 16;
            } else {
                s->b18 = 0;
                s->b16[0]++;
                if (s->w12 & 0xC000) {
                    s->b16[0] = 0;
                    s->b16[1]++;
                }
            }
            s->flags |= 32;
            object_script_next(o);
        }
        s->b18++;
        if ((s->w12 & 0xC000) && s->b18 >= s->b19) {
            s->w12 |= 128;
            if ((s->w12 & 0xC000) == 0xC000) {
                s->flags |= 2176;
            }
        } else {
            s->w12 &= 0xFF7F;
        }
    }
    return 0;
}

extern int (*g_object_move_commands[12])(short *p, SOBJ *o, unsigned char n);

/* read the next frame of an object's script: each part's texture cut, flips, blend and place,
 * then its colour, scale and motion commands, and the sounds or effects it starts */
int object_script_next(SOBJ *o)
{
    unsigned char *p;
    int i;
    int l60;
    int cont;
    unsigned int v;
    SMOT *e;
    int s44;
    int s40;
    int s36;
    int s32;
    int s28;
    int l24;
    unsigned int l20;
    SCR *s;
    SMOT *m;
    SOBJ *w;
    TURN *tv;
    char *c;

    s = &o->scr;
    m = o->m316;
    w = o;
    tv = &o->t76;
    c = o->unk100;
    p = s->pc;
    v = *(unsigned short *)p;
    p += 2;
    s->w12 = v & 0xE000;
    if (s->w12 & 8192) {
        s->base = s->pc;
    }
    s->b19 = v;
    cont = 1;
    for (i = 0; i < 6; i++) {
        e = &m[i];
        e->b0 = 0;
        if (cont) {
            e->b0 = 1;
            v = *(unsigned short *)p;
            p += 2;
            e->w8 = (unsigned char)v;
            cont = (v >> 15) & 1;
            e->b20 = (v >> 12) & 3;
            e->c22.b0 = (v >> 8) & 15;
            v = *(unsigned short *)p;
            p += 2;
            e->b21 = (v >> 14) & 3;
            e->w14 = 0;
            e->w14 |= v & 4095;
            if (e->w14 & 2048) {
                e->w14 |= 0xF000;
            }
            v = *(unsigned short *)p;
            p += 2;
            e->w16 = 0;
            e->w16 |= v & 4095;
            if (e->w16 & 2048) {
                e->w16 |= 0xF000;
            }
        }
    }
    s->w14 = *(unsigned short *)p;
    p += 2;
    s44 = (s->w14 >> 12) & 3;
    s40 = (s->w14 >> 10) & 3;
    s36 = (s->w14 >> 8) & 3;
    s32 = (s->w14 >> 4) & 15;
    s28 = s->w14 & 15;
    for (i = 0; i < 6; i++) {
        e = &m[i];
        if (e->b0) {
            if (s->flags & 384) {
                p += D_00361D60[e->c22.b0]((short *)p, &e->c22, 0);
            } else {
                p += D_00361D60[e->c22.b0]((short *)p, &e->c22, 1);
            }
        }
    }
    if (s->flags & 2048) {
        p += D_00361DD0[s44]((short *)p, c, 0);
    } else {
        p += D_00361DD0[s44]((short *)p, c, 1);
    }
    if (s->flags & 2048) {
        p += g_part_commands[s40]((short *)p, tv, 0);
        p += g_part_commands[s36]((short *)p, tv, 0);
    } else {
        p += g_part_commands[s40]((short *)p, tv, 1);
        p += g_part_commands[s36]((short *)p, tv, 2);
    }
    if (s->flags & 2048) {
        p += g_object_move_commands[s32]((short *)p, w, 0);
        p += g_object_move_commands[s28]((short *)p, w, 0);
    } else {
        p += g_object_move_commands[s32]((short *)p, w, 1);
        p += g_object_move_commands[s28]((short *)p, w, 2);
    }
    if (s->w14 & 0x8000) {
        cont = 1;
        while (cont) {
            l20 = *(unsigned short *)p;
            p += 2;
            v = *(unsigned short *)p;
            p += 2;
            l20 |= v << 16;
            switch (o->b708 & 4) {
            case 0:
                sound_play(l20, o);
                break;
            case 1:
                if (D_01DC0388) {
                    sound_play(l20, o);
                }
                break;
            case 2:
                if (!D_01DC0388) {
                    sound_play(l20, o);
                }
                break;
            }
            if (v & 0x8000) {
                cont = 1;
            } else {
                cont = 0;
            }
        }
    }
    if (s->w12 & 0xC000) {
        if ((s->w12 & 0xC000) == 0x8000) {
        }
        s->pc = s->base;
    } else {
        s->pc = p;
    }
    return 0;
}

/* whether an object's script is at its last frame */
int object_script_at_end(SCR *s)
{
    if (s->w12 & 128) {
        return 1;
    } else {
        return 0;
    }
}
