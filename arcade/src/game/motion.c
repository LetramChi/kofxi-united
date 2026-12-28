/* motion.c - a fighter's motion player: the script of each move, its frames, and the
 * effects and sounds it starts.
 * @base 8C082310 */
#include "kofxi.h"
#include <mathf.h>

#define njAbs(n) ((float)fabsf((float)(n)))

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    long unk[4];
    void *work;
} TASK;

/* the motion a fighter is playing (at 616 in the fighter) */
typedef struct {
    long l0;                    /* 0: the script, where it is (from the table) */
    long l4;                    /* 4: where it loops to */
    long l8;                    /* 8: flags */
    unsigned short w12;         /* 12: the motion */
    unsigned short w14;         /* 14: flags */
    unsigned short w16;         /* 16 */
    unsigned char b18[2];       /* 18: frames into the step, loops */
    unsigned char b20;          /* 20: frames of the step */
    unsigned char b21;          /* 21: the step's length */
    unsigned char a22[10];      /* 22 */
    unsigned short w32;         /* 32 */
    unsigned char b34;          /* 34 */
    char pad35[1];
} ANIM;

/* how the fighter moves (at the start of the fighter) */
typedef struct {
    short w0;                   /* 0: x */
    short w2;                   /* 2: y */
    char unk4[6];
    short w10;                  /* 10: x the frame before */
    short w12;                  /* 12: y the frame before */
    short w14;                  /* 14 */
    short w16;                  /* 16 */
    short w18;                  /* 18 */
    short w20;                  /* 20 */
    char unk22[2];
    long l24;                   /* 24: speed x */
    long l28;                   /* 28: speed y */
    long l32;                   /* 32: acceleration x */
    long l36;                   /* 36: acceleration y */
    long l40;                   /* 40 */
    long l44;                   /* 44 */
    unsigned char b48;          /* 48: x set by the motion */
    unsigned char b49;          /* 49: y set by the motion */
    char unk50[2];
    long l52;                   /* 52 */
    long l56;                   /* 56 */
    short w60;                  /* 60: x at the start */
    short w62;                  /* 62: y at the start */
    long l64;                   /* 64 */
    long l68;                   /* 68 */
    long l72;                   /* 72: x, the fraction */
    long l76;                   /* 76: y, the fraction */
    long l80;                   /* 80 */
    long l84;                   /* 84 */
    short w88;                  /* 88 */
    short w90;                  /* 90 */
    long l92;                   /* 92 */
    long l96;                   /* 96 */
    char unk100[4];
    long l104;                  /* 104 */
    long l108;                  /* 108 */
    unsigned char b112;         /* 112 */
    char unk113[3];
    long l116;                  /* 116 */
    char unk120[20];
} MOVE;

/* a part's turn: the angle and its speeds (what a part command sets) */
typedef struct {
    float f0;                   /* 0: angle x */
    float f4;                   /* 4: angle y */
    long l8;                    /* 8: speed x */
    long l12;                   /* 12: speed y */
    long l16;                   /* 16: acceleration x */
    long l20;                   /* 20: acceleration y */
} TURN;

/* a part's colour: how it is set, the colour, its fades */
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

/* a box of the fighter's body (10 bytes) */
typedef struct {
    short w0;                   /* 0: x */
    short w2;                   /* 2: y */
    unsigned char b4;           /* 4 */
    unsigned char b5;           /* 5 */
    unsigned char b6;           /* 6 */
    unsigned char b7;           /* 7 */
    unsigned char b8;           /* 8 */
    char b9;                    /* 9 */
} HIT;

/* what the motion moves (at 788 in the fighter) */
typedef struct {
    HIT h[7];                   /* 0: the boxes */
    char unk70[68];
    unsigned char b138;         /* 138 */
    char unk139[1];
    unsigned char b140;         /* 140 */
    unsigned char b141;         /* 141 */
    unsigned char b142;         /* 142 */
    char unk143[1];
    unsigned short w144;        /* 144 */
    char unk146[146];
    unsigned char b292;         /* 292 */
    char unk293[83];
} BODY;

/* a part the motion moves (40 bytes, three at 668 in the fighter) */
typedef struct {
    char unk0[8];
    short w8;                   /* 8 */
    char unk10[2];
    short w12;                  /* 12 */
    short w14;                  /* 14 */
    char unk16[1];
    unsigned char b17;          /* 17: in use */
    unsigned char b18;          /* 18 */
    char unk19[2];
    unsigned char b21;          /* 21 */
    char unk22[2];
    unsigned char b24;          /* 24: its command */
    char unk25[15];
} PART;

typedef struct OBJ OBJ;
struct OBJ {
    char unk0[140];
    unsigned char flips;        /* 140 */
    char unk141[79];
    unsigned long id;           /* 220: the player */
    char unk224[10];
    short chr;                  /* 234: the character */
    char unk236[380];
    ANIM anim;                  /* 616 */
    char unk652[16];
    PART part[3];               /* 668 */
    BODY body;                  /* 788 */
    long fl[3];                 /* 1164: flags */
    long fl2[3];                /* 1176: more flags */
    char unk1188[360];
};

/* a text queued for this frame */
typedef struct {
    long l0;
    long l4;
    short w8;
    short w10;
} TEXT;

/* a sprite queued for this frame */
typedef struct {
    long l0;
    long l4;
    long l8;
    long l12;
    long l16;
} SPR;

typedef struct {
    SPR *l0;
    long l4;
} DRAW;

void effect_code_start(long a, long b, ...);
void sound_play(long a, long b);
long *character_motions(short ch);
unsigned short side_flags_of(unsigned long pl);
OBJ *rival_of(unsigned long pl);

extern long g_frame_count;
extern unsigned long g_draw_list_count;
extern TASK *g_team_member_tasks[][126];     /* in the player slots: each member's task */
/* the stage's edges */
typedef struct {
    short left;
    short right;
    char unk4[32];
    short x;                    /* 36: the camera */
    short y;                    /* 38 */
} EDGES;

/* who is at the stage's edges */
typedef struct {
    unsigned long left;
    unsigned long right;
} ATEDGE;

/* the floor */
typedef struct {
    short y;
} FLOOR;

extern EDGES g_screen_limits_x;
extern FLOOR g_8C21799A;
char side_marks_all(void);
extern OBJ *g_draw_list[];
extern unsigned short g_8C12A7C6[];
extern unsigned short g_8C12A7C0[];
extern long (*g_movement_commands[])(short *p, MOVE *m, unsigned char n);
void syMemSet(void *p, long v, long n);
float fixed8_to_float(short v);
float fixed_to_float(long v);
long fixed_mul(long a, long b);
extern long (*g_color_commands[])(short *p, void *c, unsigned char n);
void fighter_codes_reset(OBJ *o);

unsigned short *motion_triplet(short ch, long n, unsigned char m);
void box_touch_flags_clear(BODY *b);
void box_hit_flag_clear(BODY *b);
void depth_to_front(unsigned long pl, long on);

long motion_start(ANIM *a, long *tbl);
long motion_play(OBJ *o, long x);

/* the file's variables, in the order they have in RAM (8C217924-8C217998) */
unsigned char g_8C217924;
TEXT g_8C217928[4];
unsigned char g_8C217958;
DRAW g_8C21795C[4];
short g_shake_x;                       /* the shake this frame */
short g_shake_y;
unsigned char g_8C217980[8];            /* nothing refers to it */
ATEDGE g_at_edges;
unsigned char g_8C217990[8];            /* nothing refers to it */

/* the next word of a script */
unsigned short script_word(unsigned short **pp)
{
    unsigned short v;

    v = *(*pp)++;
    return v;
}

void anim_step_clear(ANIM *a)
{
    a->b18[0] = 0;
    a->b18[1] = 0;
    a->b20 = 0;
    a->b21 = 0;
    a->a22[0] = 0;
    a->a22[1] = 0;
    a->a22[2] = 0;
    a->a22[3] = 0;
    a->a22[4] = 0;
    a->a22[5] = 0;
    a->a22[6] = 0;
    a->a22[7] = 0;
    a->a22[8] = 0;
    a->a22[9] = 0;
    a->w14 = 0;
    a->w16 = 0;
    return;
}

void anim_clear(ANIM *a)
{
    a->l0 = 0;
    a->l4 = 0;
    a->l8 = 0;
    a->w12 = 0;
    a->b34 = 0;
    a->w32 = 0xFFFF;
    anim_step_clear(a);
    return;
}

/* queue an effect */
long queued_effect_add(long a, long b, short c, short d)
{
    unsigned char n;

    n = g_8C217924;
    g_8C217928[n].l0 = a;
    g_8C217928[n].l4 = b;
    g_8C217928[n].w8 = c;
    g_8C217928[n].w10 = d;
    g_8C217924++;
    return 0;
}

long queued_effects_clear(OBJ *o)
{
    g_8C217924 = 0;
    return 0;
}

/* start the effects queued by the motion */
long queued_effects_start(long *w)
{
    long i;
    TEXT *e;

    for (i = 0; i < g_8C217924; i++) {
        e = &g_8C217928[i];
        effect_code_start(e->l4, e->l0, e->w8, e->w10);
    }
    g_8C217924 = 0;
    return 0;
}

/* queue a sound */
long queued_sound_add(SPR *a, long b)
{
    unsigned char n;

    n = g_8C217958;
    g_8C21795C[n].l0 = a;
    g_8C21795C[n].l4 = b;
    g_8C217958++;
    return 0;
}

long queued_sounds_clear(OBJ *o)
{
    g_8C217958 = 0;
    return 0;
}

/* play the sounds queued by the motion */
long queued_sounds_play(OBJ *o)
{
    long i;
    DRAW *e;

    for (i = 0; i < g_8C217958; i++) {
        e = &g_8C21795C[i];
        sound_play(e->l4, e->l0->l16);
    }
    g_8C217958 = 0;
    return 0;
}

/* ask for motion m */
long motion_set(short m, ANIM *a)
{
    a->w12 = m;
    a->l8 |= 8;
    return 0;
}

/* each frame: start the motion asked for, then play */
long motion_frame(OBJ *o, long x)
{
    ANIM *a;

    a = &o->anim;
    if (a->l8 & 8) {
        motion_start(a, character_motions(o->chr));
    }
    motion_play(o, x);
    return 0;
}

/* start motion a->w12 of the character's table */
long motion_start(ANIM *a, long *tbl)
{
    long *p;
    unsigned short n;

    p = tbl;
    n = *p;
    if (!(a->l8 & 0x49200) && n >= a->w12) {
        g_8C217924 = 0;
        a->l0 = *(p + a->w12 + 1);
        a->l4 = a->l0;
        a->l8 &= ~0x880;
        anim_step_clear(a);
        return 1;
    }
    return -1;
}

long motion_set_end_flag(ANIM *a, long on)
{
    if (on) {
        a->w14 |= 64;
    } else {
        a->w14 &= 64;
    }
    return 0;
}

/* the guard and hold flags from the buttons */
long motion_hold_flags(OBJ *o, ANIM *x)
{
    unsigned short w;
    short w12;
    OBJ *p;
    ANIM *a;
    long l0;

    a = &o->anim;
    w = side_flags_of(o->id);
    if (w & 8192) {
        if (w & 1024) {
            o->fl2[0] &= ~0x04000000;
        } else {
            o->fl2[0] |= 0x04000000;
        }
    } else {
        o->fl2[0] &= ~0x04000000;
    }
    if (o->id & 768) {
        w = side_flags_of(o->id);
        if (w & 32) {
            if (w & 4) {
                o->fl2[0] &= ~0x02000000;
            } else {
                o->fl2[0] |= 0x02000000;
            }
        } else {
            o->fl2[0] &= ~0x02000000;
        }
    } else if (o->id & 0x01E5BC00) {
        if (!x->w32) {
            o->fl2[0] &= ~0x02000000;
        } else if (!(o->fl2[0] & 0x02000000)) {
            p = rival_of(o->id);
            w = side_flags_of(p->id);
            if (!(w & 32)) {
                o->fl2[0] |= 0x02000000;
            }
        }
    } else {
        o->fl2[0] &= ~0x02000000;
    }
    if (o->id & 768) {
        w = side_flags_of(o->id);
    } else if (o->id & 0x01E5BC00) {
        p = rival_of(o->id);
        w = side_flags_of(p->id);
        w |= side_flags_of(o->id);
    } else {
        w = 0;
    }
    a->l8 &= ~0x3000;
    if (o->fl2[0] & 0x04000000 && w & 8192) {
        a->l8 |= 0x3000;
    } else if (o->fl2[0] & 0x02000000 && w & 32) {
        a->l8 |= 0x3000;
    } else {
        w = side_flags_of(o->id);
        if (w & 512) {
            if (g_frame_count & 3) {
                a->l8 |= 0x3000;
            }
        }
    }
    return 0;
}

/* play a frame of the motion */
long motion_play(OBJ *o, long x)
{
    ANIM *a;
    long l16;
    long l12;
    unsigned short *p;
    unsigned long v;
    BODY *b;

    a = &o->anim;
    a->l8 &= ~48;
    queued_effects_clear(o);
    queued_sounds_clear(o);
    if (!(a->l8 & 0x49200)) {
        if (!(a->l8 & 0x200000)) {
            a->a22[3] &= 114;
            b = &o->body;
            if (a->w32 != 0xFFFF) {
                p = motion_triplet(o->chr, 1, a->w32);
                if (!p) {
                    p = g_8C12A7C6;
                }
                v = p[0];
                b->h[4].b4 = v >> 8;
                b->h[4].b6 = v;
                b->h[4].b5 = 0;
                v = p[1];
                b->h[4].w0 = (char)(v >> 8);
                b->h[4].w2 = (char)v;
                b->h[4].w0 <<= 1;
                b->h[4].w2 <<= 1;
                v = p[2];
                b->h[4].b7 = v >> 8;
                b->h[4].b8 = v;
                b->h[4].b9 = a->w32;
            } else if (b->h[4].b9 >= 0) {
                if (b->h[4].b9 <= 3) {
                    a->a22[7] &= 239;
                    b->b138 &= 239;
                }
            }
            if (a->b20 >= a->b21) {
                if (a->l8 & 8) {
                    box_touch_flags_clear(&o->body);
                    a->b20 = 0;
                    a->b18[0] = 0;
                    if (a->w14 & 0xC000) {
                        a->b18[0] = 0;
                        a->b18[1]++;
                    }
                    a->l8 &= ~8;
                    a->l8 |= 16;
                    o->fl[2] &= 0xFF81FFFF;
                } else {
                    a->b20 = 0;
                    a->b18[0]++;
                    if (a->w14 & 0xC000) {
                        a->b18[0] = 0;
                        a->b18[1]++;
                    }
                }
                a->l8 |= 32;
                motion_step_read(a, character_motions(o->chr), o->part, o->unk0, &o->body, x, o);
                box_hit_flag_clear(&o->body);
            }
            if (a->w32 != 0xFFFF) {
                a->w32 = 0xFFFF;
                a->a22[7] |= 16;
                b->b138 |= a->a22[7] & 16;
            }
            if ((a->b34 ^ a->a22[5]) & 32) {
                if (a->a22[5] & 32) {
                    depth_to_front(o->id, 1);
                } else {
                    depth_to_front(o->id, 0);
                }
            }
            a->b34 = a->a22[5];
            if (a->w14 & 64) {
                a->b20 += 5;
            } else {
                a->b20++;
            }
            if (o->fl[2] & 0x08000000) {
                a->l8 |= 0x200000;
            }
        } else {
            a->l8 &= ~0x200000;
        }
    }
    if (a->w14 & 0xC000 && a->b20 >= a->b21) {
        a->w14 |= 128;
        if ((a->w14 & 0xC000) == 0xC000) {
            a->l8 |= 2176;
        }
    } else {
        a->w14 &= 0xFF7F;
    }
    return 0;
}

/* read the next step of the script: its length, flags, parts, boxes, commands */
int motion_step_read(ANIM *a, long *tbl, PART *part, MOVE *mv, BODY *body, long x, OBJ *o2)
{
    unsigned char *p;
    long i;
    long l44;
    long cont;
    unsigned long v;
    unsigned char m;
    char b34;
    short w32;
    long l28;
    PART *e;
    long l20;
    unsigned char s19;
    unsigned char s18;
    short w16;
    short w14;
    short w12;
    unsigned long l8;
    unsigned char b7;
    char b6;
    short w4;
    unsigned short *q;

    a->w14 = 0;
    a->w16 = 0;
    p = (unsigned char *)tbl + a->l0;
    a->b21 = *p++;
    v = *p++;
    a->w14 |= v << 8 & 0xE000;
    if (a->w14 & 8192) {
        a->l4 = a->l0;
    }
    a->a22[0] = *p++;
    a->a22[1] = *p++;
    a->a22[2] = *p++;
    a->a22[3] = *p++;
    a->a22[4] = *p++;
    a->a22[5] = *p++;
    a->a22[6] = *p++;
    a->a22[7] = *p++;
    a->a22[8] = *p++;
    a->a22[9] = *p++;
    m = 1;
    if (a->a22[8] & 16) {
        m |= 2;
    }
    if (a->a22[8] & 32) {
        m |= 4;
    }
    for (i = 0; i < 3; i++) {
        e = &part[i];
        e->b17 = 0;
        if (1 << i & m) {
            e->b17 = 1;
            e->b21 = 0;
            v = *(unsigned short *)p;
            p += 2;
            e->b18 = 0;
            e->b18 |= v >> 10 & 3;
            e->b18 |= (v >> 12 & 15) << 4;
            e->w12 = 0;
            e->w12 |= v & 1023;
            if (e->w12 & 512) {
                e->w12 |= 0xFC00;
            }
            v = *(unsigned short *)p;
            p += 2;
            e->w14 = 0;
            e->w14 |= v & 1023;
            if (e->w14 & 512) {
                e->w14 |= 0xFC00;
            }
            e->w14 *= -1;
            v = *(unsigned short *)p;
            p += 2;
            e->b21 |= v >> 10 & 3;
            e->b24 = v >> 12 & 15;
            e->w8 = v & 1023;
        }
    }
    a->w16 = *(short *)p;
    p += 2;
    for (i = 0; i < 4; i++) {
        if (a->a22[6] & 1 << i) {
            v = script_word((unsigned short **)&p);
            body->h[i].b4 = v >> 8 & 127;
            body->h[i].b5 = (v >> 15 & 1) << 2;
            body->h[i].b6 = v & 63;
            body->h[i].b5 |= v >> 6 & 3;
            v = *(unsigned short *)p;
            p += 2;
            body->h[i].w0 = (char)(v >> 8);
            body->h[i].w2 = (char)v;
            body->h[i].w0 <<= 1;
            body->h[i].w2 <<= 1;
            v = *(unsigned short *)p;
            p += 2;
            body->h[i].b7 = v >> 8;
            body->h[i].b8 = v;
            body->h[i].b9 = -1;
        }
    }
    for (i = 4; i < 6; i++) {
        if (a->a22[6] & 1 << i) {
            v = *(unsigned short *)p;
            p += 2;
            body->h[i].b4 = v >> 8;
            body->h[i].b6 = v;
            body->h[i].b5 = 0;
            v = *(unsigned short *)p;
            p += 2;
            body->h[i].w0 = (char)(v >> 8);
            body->h[i].w2 = (char)v;
            body->h[i].w0 <<= 1;
            body->h[i].w2 <<= 1;
            v = *(unsigned short *)p;
            p += 2;
            body->h[i].b7 = v >> 8;
            body->h[i].b8 = v;
            body->h[i].b9 = -1;
        }
    }
    for (i = 0; i < 3; i++) {
        e = &part[i];
        if (e->b17) {
            if (a->l8 & 384) {
                p += g_color_commands[e->b24]((short *)p, &e->b24, 0);
            } else {
                p += g_color_commands[e->b24]((short *)p, &e->b24, 1);
            }
        }
    }
    s18 = (a->w16 & 240) >> 4;
    s19 = (a->w16 >> 0) & 15;
    if (a->l8 & 18432) {
        p += g_movement_commands[s18]((short *)p, mv, 0);
        p += g_movement_commands[s19]((short *)p, mv, 0);
    } else {
        p += g_movement_commands[s18]((short *)p, mv, 1);
        p += g_movement_commands[s19]((short *)p, mv, 2);
    }
    if (a->w16 & 16384) {
        cont = 1;
        while (cont) {
            v = *(unsigned short *)p;
            p += 2;
            w16 = (v & 0xFF00) >> 7;
            w14 = (unsigned char)v << 1;
            v = *(unsigned short *)p;
            p += 2;
            w16 |= (v & 0x8000) >> 15;
            w14 |= (v & 16384) >> 14;
            if (w16 & 256) {
                w16 |= 0xFF00;
            }
            if (w14 & 256) {
                w14 |= 0xFF00;
            }
            queued_effect_add(x, v, w16 << 1, w14 << 1);
            if (v & 8192) {
                cont = 1;
            } else {
                cont = 0;
            }
        }
    }
    if (a->w16 & 0x8000) {
        cont = 1;
        while (cont) {
            l8 = *(unsigned short *)p;
            p += 2;
            v = *(unsigned short *)p;
            p += 2;
            l8 |= v << 16;
            queued_sound_add((SPR *)x, l8);
            if (v & 0x8000) {
                cont = 1;
            } else {
                cont = 0;
            }
        }
    }
    fighter_codes_reset(o2);
    b7 = a->a22[0] & 7;
    q = motion_triplet(o2->chr, 0, b7);
    if (!q) {
        q = g_8C12A7C0;
    }
    v = q[0];
    body->h[6].b4 = v >> 8;
    body->h[6].b6 = 0;
    v = q[1];
    body->h[6].w0 = (char)(v >> 8);
    body->h[6].w2 = (char)v;
    body->h[6].w0 <<= 1;
    body->h[6].w2 <<= 1;
    v = q[2];
    body->h[6].b7 = v >> 8;
    body->h[6].b8 = v;
    if (a->w14 & 0xC000) {
        if ((a->w14 & 0xC000) == 0x8000) {
            a->l4 = a->l0;
        }
        a->l0 = a->l4;
    } else {
        a->l0 = p - (unsigned char *)tbl;
    }
    body->b138 = a->a22[7] & 63;
    body->b138 |= a->a22[5] & 192;
    body->b141 = a->a22[5] >> 6 & 3;
    body->b141 |= a->a22[8] >> 4 & 12;
    body->b140 = a->a22[2];
    body->b142 = a->a22[5] & 15;
    if (a->a22[5] & 16) {
        body->w144 |= 8;
    } else {
        body->w144 &= 0xFFF7;
    }
    if (a->a22[9] & 16) {
        body->w144 |= 64;
    } else {
        body->w144 &= 0xFFBF;
    }
    if (o2->fl2[0] & 16384) {
        if (a->a22[3] & 2) {
            o2->fl2[1] &= ~0x20000;
        } else {
            o2->fl2[1] |= 0x20000;
        }
    } else {
        o2->fl2[1] &= ~0x20000;
    }
    if (a->a22[3] & 2) {
        o2->fl2[0] |= 16384;
    } else {
        o2->fl2[0] &= ~16384;
    }
    o2->fl2[1] &= ~0xC00;
    if (a->a22[0] & 128) {
        o2->fl2[1] |= 1024;
    }
    if (a->a22[0] & 8) {
        o2->fl2[1] |= 2048;
    }
    if (a->a22[3] & 64) {
        for (i = 0; i < 6; i++) {
            body->h[i].b5 |= 32;
        }
    } else {
        for (i = 0; i < 6; i++) {
            body->h[i].b5 &= 223;
        }
    }
    if (a->a22[3] & 1) {
        o2->flips ^= 2;
    }
    return 0;
}

/* whether the motion is over */
long motion_is_over(ANIM *a)
{
    if (a->w14 & 128) {
        return 1;
    }
    return 0;
}

/* whether the motion moved to its next step this frame */
long motion_has_stepped(ANIM *a)
{
    if (a->l8 & 32) {
        return 1;
    }
    return 0;
}

/* the movement commands of a step: each reads its words and says how many bytes it took */
long movement_cmd_none(short *p, MOVE *m, unsigned char n)
{
    return 0;
}

/* stop */
long movement_cmd_stop(short *p, MOVE *m, unsigned char n)
{
    switch (n) {
    case 1:
        m->l40 = 0;
        m->l24 = 0;
        m->l32 = 0;
        m->l64 = 0;
        m->l52 = 0;
        m->b48 = 1;
        break;
    case 2:
        m->l44 = 0;
        m->l28 = 0;
        m->l36 = 0;
        m->l68 = 0;
        m->l56 = 0;
        m->b49 = 1;
        break;
    }
    return 0;
}

/* move by so much */
long movement_cmd_step(short *p, MOVE *m, unsigned char n)
{
    short v;

    v = *p;
    switch (n) {
    case 1:
        m->l40 = v;
        m->l24 = 0;
        m->l32 = 0;
        m->l64 = 0;
        m->l52 = 0;
        m->b48 = 1;
        break;
    case 2:
        m->l44 = v;
        m->l28 = 0;
        m->l36 = 0;
        m->l68 = 0;
        m->l56 = 0;
        m->b49 = 1;
        break;
    }
    return 2;
}

/* move at a speed */
long movement_cmd_speed(short *p, MOVE *m, unsigned char n)
{
    long v;

    v = *p;
    switch (n) {
    case 1:
        m->l40 = 0;
        m->l24 = v << 8;
        m->l32 = 0;
        m->l64 = 0;
        m->l52 = 0;
        m->b48 = 1;
        break;
    case 2:
        m->l44 = 0;
        m->l28 = v << 8;
        m->l36 = 0;
        m->l68 = 0;
        m->l56 = 0;
        m->b49 = 1;
        break;
    }
    return 2;
}

/* move at a speed, with an acceleration */
long movement_cmd_speed_accel(short *p, MOVE *m, unsigned char n)
{
    long v;
    long a;

    v = *p++;
    a = *p;
    switch (n) {
    case 1:
        m->l40 = 0;
        m->l24 = v << 8;
        m->l32 = a << 4;
        m->l64 = 0;
        m->l52 = 0;
        m->b48 = 1;
        break;
    case 2:
        m->l44 = 0;
        m->l28 = v << 8;
        m->l36 = a << 4;
        m->l68 = 0;
        m->l56 = 0;
        m->b49 = 1;
        break;
    }
    return 4;
}

/* change the acceleration (SNK clears the x term for y too) */
long movement_cmd_accel(short *p, MOVE *m, unsigned char n)
{
    long a;

    a = *p;
    switch (n) {
    case 1:
        m->l40 = 0;
        m->l32 = a << 4;
        m->l64 = 0;
        m->l52 = 0;
        m->b48 = 1;
        break;
    case 2:
        m->l44 = 0;
        m->l36 = a << 4;
        m->l64 = 0;
        m->l56 = 0;
        m->b49 = 1;
        break;
    }
    return 2;
}

/* move at a speed toward a point */
long movement_cmd_speed_to(short *p, MOVE *m, unsigned char n)
{
    long v;

    v = *p++;
    switch (n) {
    case 1:
        m->l40 = 0;
        m->l24 = v << 8;
        m->l32 = 0;
        m->l64 = 0;
        m->l52 = (unsigned short)*p << 1;
        m->b48 = 2;
        m->l24 = fixed_mul(m->l24, m->l52);
        break;
    case 2:
        m->l44 = 0;
        m->l28 = v << 8;
        m->l36 = 0;
        m->l68 = 0;
        m->l56 = (unsigned short)*p << 1;
        m->b49 = 2;
        m->l28 = fixed_mul(m->l28, m->l56);
        break;
    }
    return 4;
}

long movement_cmd_kind4(short *p, MOVE *m, unsigned char n)
{
    short v;

    v = *p++;
    switch (n) {
    case 1:
        m->l40 = 0;
        m->l24 = 0;
        m->l32 = 0;
        m->l64 = v;
        m->l52 = 0;
        m->b48 = 4;
        break;
    case 2:
        m->l44 = 0;
        m->l28 = 0;
        m->l36 = 0;
        m->l68 = v;
        m->l56 = 0;
        m->b49 = 4;
        break;
    }
    return 2;
}

long movement_cmd_kind8(short *p, MOVE *m, unsigned char n)
{
    short v;

    v = *p++;
    switch (n) {
    case 1:
        m->l40 = 0;
        m->l24 = 0;
        m->l32 = 0;
        m->l64 = v;
        m->l52 = 0;
        m->b48 = 8;
        break;
    case 2:
        m->l44 = 0;
        m->l28 = 0;
        m->l36 = 0;
        m->l68 = v;
        m->l56 = 0;
        m->b49 = 8;
        break;
    }
    return 2;
}

long movement_cmd_small_step(short *p, MOVE *m, unsigned char n)
{
    short v;

    v = *p++;
    switch (n) {
    case 1:
        m->l40 = v >> 8;
        m->l24 = 0;
        m->l32 = 0;
        m->l64 = 0;
        m->l52 = 0;
        m->b48 = 1;
        break;
    case 2:
        m->l44 = v >> 8;
        m->l28 = 0;
        m->l36 = 0;
        m->l68 = 0;
        m->l56 = 0;
        m->b49 = 1;
        break;
    }
    return 2;
}

long movement_cmd_speed_for(short *p, MOVE *m, unsigned char n)
{
    long v;
    long d;

    v = *p++;
    d = *p;
    switch (n) {
    case 1:
        m->l40 = 0;
        m->l24 = v << 8;
        m->l32 = 0;
        m->l64 = 0;
        m->l52 = 0;
        m->b48 = 16;
        m->w88 = d >> 8;
        m->l92 = 0;
        break;
    case 2:
        m->l44 = 0;
        m->l28 = v << 8;
        m->l36 = 0;
        m->l68 = 0;
        m->l56 = 0;
        m->b49 = 16;
        m->w90 = d >> 8;
        m->l96 = 0;
        break;
    }
    return 4;
}

long movement_cmd_speed_accel_for(short *p, MOVE *m, unsigned char n)
{
    long v;
    long a;
    long d;

    v = *p++;
    a = *p++;
    d = *p;
    switch (n) {
    case 1:
        m->l40 = 0;
        m->l24 = v << 8;
        m->l32 = a << 4;
        m->l64 = 0;
        m->l52 = 0;
        m->b48 = 16;
        m->w88 = d >> 8;
        m->l92 = 0;
        break;
    case 2:
        m->l44 = 0;
        m->l28 = v << 8;
        m->l36 = a << 4;
        m->l68 = 0;
        m->l56 = 0;
        m->b49 = 16;
        m->w90 = d >> 8;
        m->l96 = 0;
        break;
    }
    return 6;
}

/* run one movement command by hand */
long movement_command(unsigned char n, unsigned short c, short a, short b, MOVE *m)
{
    short buf[2];

    buf[0] = a;
    buf[1] = b;
    g_movement_commands[c & 15](buf, m, n);
    return -1;
}

void movement_clear(MOVE *m)
{
    syMemSet(m, 0, 140);
}

/* place the fighter */
void movement_place(MOVE *m, short x, short y)
{
    m->w60 = x;
    m->w62 = y;
    m->w0 = m->w60;
    m->w2 = m->w62;
    m->l72 = 0;
    m->l76 = 0;
    return;
}

/* a * b in 16.16 fixed point */
long fixed_mul(long a, long b)
{
    int l8;                     /* an int among longs: SHC then loads b again for each product */
    unsigned long l4;
    unsigned long l0;

    l8 = (a >> 16) * b;
    l4 = (unsigned char)(a >> 8) * b;
    l0 = (unsigned char)a * b;
    return (l4 >> 8) + (l0 >> 16) + l8;
}

/* move the fighter by its speeds */
void movement_move(MOVE *m, ANIM *a, unsigned char f)
{
    long pos;
    unsigned char d;
    char sgn;
    short w0;

    d = f & 3;
    d ^= f >> 6 & 3;
    if (m->b48 & 16) {
        pos = m->w0 << 16;
        pos += m->l72;
        if (m->w88 < 0) {
            sgn = -1;
        } else {
            sgn = 1;
        }
        if (d & 2) {
            pos += m->l24 * sgn * 2;
        } else {
            pos -= m->l24 * sgn * 2;
        }
        m->l92 += m->l24 * sgn;
        if (njAbs(m->w88) < njAbs(m->l92 / 65536)) {
            m->w88 = -m->w88;
        }
        m->l24 += m->l32;
    } else {
        if (d & 2) {
            m->w0 += m->l40 * 2;
        } else {
            m->w0 -= m->l40 * 2;
        }
        m->l40 = 0;
        pos = m->w0 << 16;
        pos += m->l72;
        if (d & 2) {
            pos += m->l24 * 2;
        } else {
            pos -= m->l24 * 2;
        }
        if (m->b48 & 2) {
            m->l24 = fixed_mul(m->l24, m->l52);
        } else if (m->b48 & 1) {
            m->l24 += m->l32;
        }
    }
    m->l80 = 0;
    m->l72 = pos % 65536;
    m->w0 = pos / 65536;
    if (m->b49 & 16) {
        pos = m->w2 << 16;
        pos += m->l76;
        if (m->w90 < 0) {
            sgn = -1;
        } else {
            sgn = 1;
        }
        if (d & 1) {
            pos += m->l28 * sgn * 2;
        } else {
            pos -= m->l28 * sgn * 2;
        }
        m->l96 += m->l28 * sgn;
        if (njAbs(m->w90) < njAbs(m->l96 / 65536)) {
            m->w90 = -m->w90;
        }
        m->l28 += m->l36;
    } else {
        if (d & 1) {
            m->w2 += m->l44 * 2;
        } else {
            m->w2 -= m->l44 * 2;
        }
        m->l44 = 0;
        pos = m->w2 << 16;
        pos += m->l76;
        if (d & 1) {
            pos += m->l28 * 2;
        } else {
            pos -= m->l28 * 2;
        }
        if (m->b49 & 2) {
            m->l28 = fixed_mul(m->l28, m->l56);
        } else if (m->b49 & 1) {
            m->l28 += m->l36;
        }
    }
    m->l84 = 0;
    m->l76 = pos % 65536;
    m->w2 = pos / 65536;
    if (m->b112) {
        m->l104 = fixed_mul(m->l104, m->l116);
    } else {
        m->l104 += m->l108;
    }
}

/* each frame: keep the last place, move, and note where the motion put the fighter */
void movement_frame(MOVE *m, ANIM *a, unsigned char f)
{
    long l0;

    m->w10 = m->w0;
    m->w12 = m->w2;
    if (!(a->l8 & 0x92400)) {
        movement_move(m, a, f);
    }
    m->w14 = m->w0;
    m->w16 = m->w2;
    if (m->b48 & 3) {
        m->w60 = m->w0;
    }
    if (m->b49 & 3) {
        m->w62 = m->w2;
    }
    if (!(a->a22[9] & 128)) {
        m->w18 = m->w0;
    }
    if (!(a->a22[9] & 64)) {
        m->w20 = m->w2;
    }
}

/* the fighters held at a point: follow it */
void held_fighters_follow(long x)
{
    unsigned long i;
    OBJ *o;
    MOVE *m;
    ANIM *a;

    for (i = 0; i < g_draw_list_count; i++) {
        o = g_draw_list[i];
        m = (MOVE *)o;
        a = &o->anim;
        if (!(a->l8 & 0x92400)) {
            if (m->b48 & 4) {
                if (o->flips & 2) {
                    m->w0 = m->w60 + m->l64 * 2;
                } else {
                    m->w0 = m->w60 - m->l64 * 2;
                }
            }
            if (m->b49 & 4) {
                if (o->flips & 1) {
                    m->w2 = m->w62 + m->l68 * 2;
                } else {
                    m->w2 = m->w62 - m->l68 * 2;
                }
            }
        }
        m->w14 = m->w0;
        m->w16 = m->w2;
    }
}

/* keep the fighters inside the stage and above the floor */
void fighters_keep_in_stage(long x)
{
    long i;
    long j;
    TASK *t;
    OBJ *o;
    unsigned char b11;
    unsigned char b10;
    short w8;
    unsigned long l4;
    unsigned long l0;

    i = 0;
    j = 0;
    b10 = 0;
    l4 = 0;
    l0 = 0;
    b11 = side_marks_all();
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (g_team_member_tasks[i][j]) {
                t = g_team_member_tasks[i][j];
                o = t->work;
                if (!(b11 & 8)) {
                    if (!(o->flips & 32)) {
                        if (((MOVE *)o)->w0 <= g_screen_limits_x.left) {
                            ((MOVE *)o)->l80 = g_screen_limits_x.left - ((MOVE *)o)->w0;
                            ((MOVE *)o)->w0 = g_screen_limits_x.left;
                            b10 |= 1;
                            if (!g_at_edges.left) {
                                g_at_edges.left = o->id;
                            }
                            if (!l4) {
                                l4 = o->id;
                            }
                        } else if (((MOVE *)o)->w0 >= g_screen_limits_x.right) {
                            ((MOVE *)o)->l80 = g_screen_limits_x.right - ((MOVE *)o)->w0;
                            ((MOVE *)o)->w0 = g_screen_limits_x.right;
                            b10 |= 2;
                            if (!g_at_edges.right) {
                                g_at_edges.right = o->id;
                            }
                            if (!l0) {
                                l0 = o->id;
                            }
                        } else {
                            if (g_at_edges.left == o->id) {
                                g_at_edges.left = l4;
                            }
                            if (g_at_edges.right == o->id) {
                                g_at_edges.right = l0;
                            }
                        }
                    }
                }
                if (!(o->flips & 16)) {
                    if (((MOVE *)o)->l28 || ((MOVE *)o)->l36) {
                        if (((MOVE *)o)->w2 >= g_8C21799A.y) {
                            ((MOVE *)o)->l84 = g_8C21799A.y - ((MOVE *)o)->w2;
                            ((MOVE *)o)->w2 = g_8C21799A.y;
                        }
                    }
                }
            }
        }
    }
    if (!(b10 & 1)) {
        g_at_edges.left = 0;
    }
    if (!(b10 & 2)) {
        g_at_edges.right = 0;
    }
}

/* whether each fighter is high: was, and is now */
void fighters_note_height(long x)
{
    long l44;
    long l40;
    long i;
    long j;
    TASK *t;
    OBJ *o;
    long l20;
    long l16;
    char b15;
    char b14;
    short w12;
    long l8;
    long l4;
    long l0;

    i = 0;
    j = 0;
    l0 = 0;
    b15 = side_marks_all();
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (g_team_member_tasks[i][j]) {
                t = g_team_member_tasks[i][j];
                o = t->work;
                if (o->fl[1] & 8192) {
                    o->fl[1] |= 4096;
                } else {
                    o->fl[1] &= ~4096;
                }
                if (((MOVE *)o)->w2 < 672) {
                    o->fl[1] |= 8192;
                } else {
                    o->fl[1] &= ~8192;
                }
            }
        }
    }
}

/* a shake (of the screen or a fighter) */
typedef struct {
    short w0;                   /* 0: frames left */
    short w2;                   /* 2: x */
    short w4;                   /* 4: y */
    char pad6[2];
    long l8;                    /* 8: x now */
    long l12;                   /* 12: y now */
} SHAKE;

void shake_clear(SHAKE *s)
{
    s->w0 = 0;
    s->w2 = 0;
    s->w4 = 0;
    s->l8 = 0;
    s->l12 = 0;
}

void shake_start(SHAKE *s, long k)
{
    switch (k) {
    case 0:
        s->w0 = 20;
        s->w2 = -1;
        s->w4 = 0;
        break;
    case 1:
        s->w0 = 20;
        s->w2 = -1;
        s->w4 = 0;
        break;
    case 2:
        s->w0 = 20;
        s->w2 = -2;
        s->w4 = 0;
        break;
    }
    s->l8 = 0;
    s->l12 = 0;
}

/* a frame of the shake: on every other frame */
void shake_frame(SHAKE *s)
{
    if (s->w0) {
        if (s->w0 % 2) {
            s->l8 = s->w2;
            s->l12 = s->w4;
        } else {
            s->l8 = 0;
            s->l12 = 0;
        }
        s->w0--;
    } else {
        s->l8 = 0;
        s->l12 = 0;
    }
    return;
}

/* move every fighter and the camera by the shake */
void fighters_shake(long x)
{
    unsigned long i;
    OBJ *o;
    MOVE *m;

    if (g_shake_x != 0 || g_shake_y != 0) {
        for (i = 0; i < g_draw_list_count; i++) {
            o = g_draw_list[i];
            m = (MOVE *)o;
            m->w0 += g_shake_x;
            m->w2 += g_shake_y;
            m->w18 += g_shake_x;
            m->w20 += g_shake_y;
            m->w14 = m->w0;
            m->w16 = m->w2;
        }
        g_screen_limits_x.x += g_shake_x;
        g_screen_limits_x.y += g_shake_y;
    }
}

/* the same for the fighters on the ground, then no more shake */
void fighters_shake_end(long x)
{
    unsigned long i;
    long l8;
    OBJ *o;
    MOVE *m;

    if (g_shake_x != 0 || g_shake_y != 0) {
        for (i = 0; i < g_draw_list_count; i++) {
            o = g_draw_list[i];
            m = (MOVE *)o;
            if (!(o->id & 768)) {
                if (!(o->body.b292 & 128)) {
                    m->w0 += g_shake_x;
                    m->w2 += g_shake_y;
                    m->w18 += g_shake_x;
                    m->w20 += g_shake_y;
                    m->w14 = m->w0;
                    m->w16 = m->w2;
                }
            }
        }
    }
    g_shake_x = 0;
    g_shake_y = 0;
}

long part_cmd_none(short *p, MOVE *m, unsigned char n)
{
    return 0;
}

/* the part commands */
long part_cmd_unit(short *p, TURN *t, unsigned char n)
{
    switch (n) {
    case 1:
        t->f0 = 1.0f;
        t->l8 = 0;
        t->l16 = 0;
        break;
    case 2:
        t->f4 = 1.0f;
        t->l12 = 0;
        t->l20 = 0;
        break;
    }
    return 0;
}

long part_cmd_set(short *p, TURN *t, unsigned char n)
{
    short v;
    float f;

    v = *p++;
    f = fixed8_to_float(v);
    switch (n) {
    case 1:
        t->f0 = f;
        t->l8 = 0;
        t->l16 = 0;
        break;
    case 2:
        t->f4 = f;
        t->l12 = 0;
        t->l20 = 0;
        break;
    }
    return 2;
}

long part_cmd_speed_accel(short *p, TURN *t, unsigned char n)
{
    long v[2];

    v[0] = *p++;
    v[1] = *p;
    switch (n) {
    case 1:
        t->l8 = v[0] << 2;
        t->l16 = v[1] << 2;
        break;
    case 2:
        t->l12 = v[0] << 2;
        t->l20 = v[1] << 2;
        break;
    }
    return 4;
}

/* turn by the speeds */
void part_move(TURN *t)
{
    t->f0 += fixed_to_float(t->l8);
    t->l8 += t->l16;
    t->f4 += fixed_to_float(t->l12);
    t->l12 += t->l20;
}

long part2_cmd_none(short *p, TURN *t, unsigned char n)
{
    return 0;
}

long part2_cmd_none1(short *p, TURN *t, unsigned char n)
{
    return 0;
}

long part2_cmd_skip2(short *p, TURN *t, unsigned char n)
{
    return 2;
}

long part2_cmd_skip4(short *p, TURN *t, unsigned char n)
{
    return 4;
}

/* run one part command by hand (SNK writes the second word over the first) */
long part_command(unsigned short c, short a, short b, short d, void *t)
{
    long l4;
    short buf[2];

    buf[0] = a;
    buf[1] = b;
    buf[1] = d;
    g_color_commands[c & 15](buf, t, 1);
    return -1;
}

/* the colour commands */
long color_cmd_none(short *p, COLOR *c, unsigned char n)
{
    return 0;
}

long color_cmd_steady(short *p, COLOR *c, unsigned char n)
{
    if (n == 1) {
        c->b1 = 0;
        c->b2 = 255;
        c->b3 = 255;
        c->b4 = 255;
        c->w14 = 0;
        c->w6 = 0;
        c->w8 = 0;
        c->w10 = 0;
        c->w12 = 0;
    }
    return 0;
}

long color_cmd_blink(short *p, COLOR *c, unsigned char n)
{
    if (n == 1) {
        c->b1 = 1;
        c->b2 = 1;
        c->b3 = 1;
        c->b4 = 255;
        c->w14 = 0;
        c->w6 = 0;
        c->w8 = 0;
        c->w10 = 0;
        c->w12 = 0;
    }
    return 0;
}

long color_cmd_half(short *p, COLOR *c, unsigned char n)
{
    if (n == 1) {
        c->b1 = 2;
        c->b2 = 128;
        c->b3 = 128;
        c->b4 = 128;
        c->w14 = 0;
        c->w6 = 0;
        c->w8 = 0;
        c->w10 = 0;
        c->w12 = 0;
    }
    return 0;
}

long color_cmd_fade(short *p, COLOR *c, unsigned char n)
{
    if (n == 1) {
        c->b1 = 3;
        c->b2 = 64;
        c->b3 = 192;
        c->b4 = 192;
        c->w14 = 0;
        c->w6 = -2560;
        c->w8 = 0;
        c->w10 = 0;
        c->w12 = 0;
    }
    return 0;
}

long color_cmd_blink_of(short *p, COLOR *c, unsigned char n)
{
    short v;

    if (n == 1) {
        v = *p++;
        c->b1 = 1;
        c->b2 = (unsigned short)v >> 8;
        c->b3 = (unsigned short)v >> 0;
        c->b4 = 255;
        c->w14 = 0;
        c->w6 = 0;
        c->w8 = 0;
        c->w10 = 0;
        c->w12 = 0;
    }
    return 2;
}

long color_cmd_level(short *p, COLOR *c, unsigned char n)
{
    short v;

    if (n == 1) {
        v = *p++;
        c->b1 = 2;
        c->b2 = (unsigned short)v >> 0;
        c->b3 = (unsigned short)v >> 0;
        c->b4 = c->b3;
        c->w6 = 0;
        c->w8 = 0;
        c->w10 = 0;
        c->w12 = 0;
    }
    return 2;
}

long color_cmd_fade_of(short *p, COLOR *c, unsigned char n)
{
    char b6;
    short w4;
    short d;
    short v;

    if (n == 1) {
        v = *p++;
        d = *p++;
        c->b1 = 3;
        c->b2 = (unsigned short)v >> 8;
        c->b3 = (unsigned short)v >> 0;
        c->w14 = 0;
        c->w6 = d;
        c->w8 = 0;
        c->w10 = 0;
        c->w12 = 0;
        if (c->w6 < 0) {
            c->b4 = c->b3;
        } else {
            c->b4 = c->b2;
        }
    }
    return 4;
}

long color_cmd_blink_ramp(short *p, COLOR *c, unsigned char n)
{
    short v;

    if (n == 1) {
        v = *p++;
        c->b1 = 1;
        c->b2 = (unsigned short)v >> 8;
        c->b3 = (unsigned short)v >> 0;
        c->b4 = 255;
        c->w14 = 0;
        v = *p++;
        c->w6 = 0;
        c->w6 = (unsigned short)v >> 5 & 32640;
        if (c->w6 & 1024) {
            c->w6 |= 0xFC00;
        }
        c->w8 = 0;
        c->w8 = (unsigned short)v << 3 & 32640;
        if (c->w8 & 1024) {
            c->w8 |= 0xFC00;
        }
        c->w10 = 0;
        c->w12 = 0;
    }
    return 4;
}

long color_cmd_level_ramp(short *p, COLOR *c, unsigned char n)
{
    short v;

    if (n == 1) {
        v = *p++;
        c->b1 = 2;
        c->b2 = v;
        c->b3 = v;
        c->b4 = c->b3;
        c->w14 = 0;
        c->w6 = *p++;
        c->w8 = 0;
        c->w10 = 0;
        c->w12 = 0;
    }
    return 4;
}

long color_cmd_blink_ramp2(short *p, COLOR *c, unsigned char n)
{
    short v;

    if (n == 1) {
        v = *p++;
        c->b1 = 1;
        c->b2 = (unsigned short)v >> 8;
        c->b3 = (unsigned short)v >> 0;
        c->b4 = 255;
        c->w14 = 0;
        v = *p++;
        c->w6 = 0;
        c->w6 = (unsigned short)v >> 5 & 32640;
        if (c->w6 & 1024) {
            c->w6 |= 0xFC00;
        }
        c->w8 = 0;
        c->w8 = (unsigned short)v << 3 & 32640;
        if (c->w8 & 1024) {
            c->w8 |= 0xFC00;
        }
        v = *p++;
        c->w10 = 0;
        c->w10 = (unsigned short)v >> 6 & 16320;
        if (c->w10 & 512) {
            c->w10 |= 0xFE00;
        }
        c->w12 = 0;
        c->w12 = (unsigned short)v << 2 & 16320;
        if (c->w12 & 512) {
            c->w12 |= 0xFE00;
        }
    }
    return 6;
}

long color_cmd_level_ramp2(short *p, COLOR *c, unsigned char n)
{
    short v;

    if (n == 1) {
        v = *p++;
        c->b1 = 2;
        c->b2 = v;
        c->b3 = v;
        c->b4 = c->b3;
        c->w14 = 0;
        c->w6 = *p++;
        c->w8 = 0;
        c->w10 = *p++;
        c->w12 = 0;
    }
    return 6;
}

long color_cmd_fade_ramp(short *p, COLOR *c, unsigned char n)
{
    char b6;
    short w4;
    short w2;
    short v;

    if (n == 1) {
        v = *p++;
        c->b1 = 3;
        c->b2 = (unsigned short)v >> 8;
        c->b3 = (unsigned short)v >> 0;
        c->w14 = 0;
        c->w6 = *p++;
        c->w8 = 0;
        c->w10 = *p++;
        c->w12 = 0;
        if (c->w6 < 0) {
            c->b4 = c->b3;
        } else {
            c->b4 = c->b2;
        }
    }
    return 6;
}

void color_clear(COLOR *c)
{
    c->b0 = 0;
    c->b1 = 0;
    c->b2 = 255;
    c->b3 = 255;
    c->b4 = 255;
    c->b5 = 255;
    c->w6 = 0;
    c->w8 = 0;
    c->w10 = 0;
    c->w12 = 0;
    c->w14 = 0;
}

/* a frame of the colour: steady, blinking, fading, or bouncing between two levels */
long color_frame(COLOR *c)
{
    short w6;
    short w4;
    short w2;
    char s1;
    char b0;

    switch (c->b1) {
    case 0:
        c->b4 = 255;
        break;
    case 1:
        if (c->w14 < c->b2) {
            c->b4 = 255;
        } else if (c->w14 < c->b2 + c->b3) {
            c->b4 = 0;
        }
        c->w14++;
        if (c->w14 >= c->b2 + c->b3) {
            c->w14 = 0;
        }
        if (!c->w14) {
            s1 = c->w6 >> 8;
            c->b2 += s1;
            c->w6 += c->w10;
        } else if (!c->w14) {
            s1 = c->w8 >> 8;
            c->b3 += s1;
            c->w8 += c->w12;
        }
        break;
    case 2:
        w2 = c->b4;
        w2 += (char)(c->w6 >> 8);
        c->w6 += c->w10;
        if (w2 > 255) {
            w2 = 255;
        }
        if (w2 < 0) {
            w2 = 0;
        }
        c->b4 = w2;
        break;
    case 3:
        w6 = c->b2;
        w4 = c->b3;
        w2 = c->b4;
        w2 += (char)(c->w6 >> 8);
        c->w6 += c->w10;
        if (w2 < w6) {
            c->w6 *= -1;
            c->w10 *= -1;
            w2 = w6;
        } else if (w2 > w4) {
            c->w6 *= -1;
            c->w10 *= -1;
            w2 = w4;
        }
        c->b4 = w2;
        break;
    }
    return 0;
}

/* the scripts' commands: movement, turn and colour. A fighter's motion uses each table from its
 * start; the stage objects (stobj.c) use the turn and colour ones */
unsigned short g_8C12A7C0[] = { 0, 20, 1028 };
unsigned short g_8C12A7C6[] = { 9, 0, 0x1230, 265, 2328, 0x1230, 525, 1312, 2576, 781, 1312, 2576, 0 };
long (*g_movement_commands[])(short *p, MOVE *m, unsigned char n) = {
    movement_cmd_none, movement_cmd_stop, movement_cmd_step, movement_cmd_speed, movement_cmd_speed_accel, movement_cmd_accel, movement_cmd_speed_to,
    movement_cmd_kind4, movement_cmd_kind8, movement_cmd_small_step, movement_cmd_speed_for, movement_cmd_speed_accel_for, part_cmd_none, part_cmd_unit,
    part_cmd_set, part_cmd_speed_accel
};
long (*g_part_commands[])(short *p, TURN *t, unsigned char n) = {
    part_cmd_none, part_cmd_unit, part_cmd_set, part_cmd_speed_accel, part2_cmd_none, part2_cmd_none1, part2_cmd_skip2,
    part2_cmd_skip4
};
long (*g_8C12A840[])(short *p, void *c, unsigned char n) = { part2_cmd_none, part2_cmd_none1, part2_cmd_skip2, part2_cmd_skip4 };
long (*g_color_commands[])(short *p, void *c, unsigned char n) = {
    color_cmd_none, color_cmd_steady, color_cmd_blink, color_cmd_half, color_cmd_fade, color_cmd_blink_of, color_cmd_level,
    color_cmd_fade_of, color_cmd_blink_ramp, color_cmd_level_ramp, color_cmd_blink_ramp2, color_cmd_level_ramp2, color_cmd_fade_ramp
};
long (*g_8C12A884[])(short *p, COLOR *c, unsigned char n) = {
    color_cmd_none, color_cmd_steady, color_cmd_blink, color_cmd_half, color_cmd_fade, color_cmd_blink_of, color_cmd_level,
    color_cmd_fade_of, color_cmd_blink_ramp, color_cmd_level_ramp, color_cmd_blink_ramp2, color_cmd_level_ramp2, color_cmd_fade_ramp
};
