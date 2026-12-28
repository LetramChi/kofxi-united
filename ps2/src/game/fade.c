/* fade.c - the screen fades: a full screen of one colour that fades in or out, and the
 * boxes that slide into place over the screen
 * From kofxi-atomiswave's src/game/fade.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

/* a fade, as the table at 0x8C12F440 gives it (12 bytes) */
typedef struct {
    char b0;                    /* 0: the way (1 out of the colour, 2 into it) */
    char b1;                    /* 1: the step a frame */
    int l4;                    /* 4: the colour */
    short w8;                   /* 8: the frames before it starts */
    short w10;                  /* 10: the frames it is held */
} FADEDEF;

/* a fade's work (92 bytes) */
typedef struct {
    short w0;
    char unk2[2];
    int l4;                    /* 4: the colour */
    short w8;                   /* 8: the alpha */
    unsigned char b10;          /* 10: the step a frame */
    unsigned char b11;          /* 11: the state: waiting, fading, held */
    unsigned char b12;          /* 12: the way */
    char unk13;
    short w14;                  /* 14: the frames before it starts */
    short w16;                  /* 16: the frames it is held */
    char unk18[2];
    NJS_POLYGON_VTX v[4];       /* 20: the screen */
    char unk84[8];
} FADE;

/* two boxes, as the table at 0x8C12F470 gives them (48 bytes) */
typedef struct {
    short w0;
    short w2;
    short w4;
    short w6;
    int l8;
    int l12;
    int l16;
    short w20;
    short w22;
    short w24;
    short w26;
    short w28;
    char unk30[2];
    int l32;
    int l36;
    int l40;
    short w44;
    char unk46[2];
} BOXDEF;

/* a sliding box's work (32 bytes) */
typedef struct {
    int l0;                    /* 0: x, 16.16 */
    int l4;                    /* 4: y, 16.16 */
    int l8;                    /* 8: the x it goes to */
    int l12;                   /* 12: the y it goes to */
    int l16;                   /* 16: the width */
    int l20;                   /* 20: the height */
    int l24;                   /* 24: the colour */
    int l28;                   /* 28: the speed */
} BOX;

extern FADEDEF g_8C12F440[];
extern BOXDEF D_003630E0[];
extern int g_debug_bits2[];

TASK *task_start(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void task_end(TASK *t);
void object_set_function(void (*func)(TASK *t), TASK *t);
char slide_towards(int target, int *cur, int speed);
void njDrawPolygon2DExStart(int trans);
void njDrawPolygon2DExSetData(NJS_POLYGON_VTX *p, int n);
void njDrawPolygon2DExEnd(void);

TASK *fade_start_of(char way, char step, int col, short wait, short hold);
void fade_first_frame(TASK *t);
void fade_frame(TASK *t);
TASK *fade_box_start(short x, short y, short tx, short ty, int w, int h, int col, short speed,
                 TASK *parent);
void fade_box_task(TASK *t);

/* the file's variables, in the order they have in RAM (8C36897C-8C368980) */
unsigned char g_fade_state;

/* starts the two boxes of number id */
void fade_boxes_start(unsigned char id, TASK *parent)
{
    BOXDEF *p;

    p = &D_003630E0[id];
    fade_box_start(p->w0, p->w2, p->w4, p->w6, p->l8, p->l12, p->l16, p->w20, parent);
    fade_box_start(p->w22, p->w24, p->w26, p->w28, p->l32, p->l36, p->l40, p->w44, parent);
}

/* starts a box sliding from (x, y) to (tx, ty) */
TASK *fade_box_start(short x, short y, short tx, short ty, int w, int h, int col, short speed,
                 TASK *parent)
{
    TASK *t;
    BOX *b;

    g_fade_state = 0;
    t = task_start(fade_box_task, "", 10, 32, parent);
    b = t->work;
    b->l0 = x << 16;
    b->l4 = y << 16;
    b->l8 = tx << 16;
    b->l12 = ty << 16;
    b->l16 = w;
    b->l20 = h;
    b->l24 = col;
    b->l28 = speed;
    return t;
}

/* the box, a frame: drawn, then moved; both boxes there sets bit 1 */
void fade_box_task(TASK *t)
{
    BOX *b;
    NJS_POLYGON_VTX v[4];
    NJS_POLYGON_VTX *pv;
    int u16;
    int x;
    int y;
    int trans;
    unsigned char n;

    n = 0;
    if (g_fade_state & 2) {
        task_end(t);
        return;
    }
    b = t->work;
    trans = 0;
    if (g_debug_bits2[0] & 512) {
        b->l24 = 0;
        trans = 1;
    }
    x = b->l0 >> 16;
    y = b->l4 >> 16;
    pv = &v[0];
    pv->x = x;
    pv->y = y;
    pv->z = 16.0f;
    pv->col = b->l24;
    pv = &v[1];
    pv->x = x;
    pv->y = y + b->l20;
    pv->z = 16.0f;
    pv->col = b->l24;
    pv = &v[2];
    pv->x = x + b->l16;
    pv->y = y;
    pv->z = 16.0f;
    pv->col = b->l24;
    pv = &v[3];
    pv->x = x + b->l16;
    pv->y = y + b->l20;
    pv->z = 16.0f;
    pv->col = b->l24;
    njDrawPolygon2DExSetData(v, 4);
    n = slide_towards(b->l8, &b->l0, b->l28);
    n += slide_towards(b->l12, &b->l4, b->l28);
    if (n == 2) {
        g_fade_state |= 1;
    }
}
BOXDEF D_003630E0[] = {
    {
        0, -240, 0, 0, 640, 240, 0xFF000000, 3, 0, 480, 0, 240, { 0, 0 }, 640, 240, 0xFF000000,
        3, { 0, 0 }
    },
    {
        0, 0, 0, -240, 640, 240, 0xFF000000, 6, 0, 240, 0, 480, { 0, 0 }, 640, 240, 0xFF000000,
        6, { 0, 0 }
    },
    {
        -320, 0, 0, 0, 320, 480, 0xFF000000, 3, 640, 0, 320, 0, { 0, 0 }, 320, 480, 0xFF000000,
        3, { 0, 0 }
    },
    {
        0, 0, -320, 0, 320, 480, 0xFF000000, 6, 320, 0, 640, 0, { 0, 0 }, 320, 480, 0xFF000000,
        6, { 0, 0 }
    }
};
