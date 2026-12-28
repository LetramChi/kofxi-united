/* stage.c - the stages: the order they come in, and the stage director with its layers,
 * colours, panels and debug screen; loading a stage's files, the "STAGE DEBUG" screen and the
 * stage's effects (snow, lens flare).
 * @base 8C085704 */
#include "kofxi.h"
#include <mathf.h>

#define njAbs(n) ((float)fabsf((float)(n)))

extern unsigned long g_debug_bits[];
extern unsigned short g_scene_number;
extern unsigned char g_sides_playing;
#ifdef KOFXI_PORT
int training_stage(int drawn);
#endif
extern char g_stage_number;             /* the round of the tournament */

/* a layer of the stage (24 bytes): how far it scrolls with the camera, its lights */
typedef struct {
    float f0;                   /* 0: x scroll */
    float f4;                   /* 4: y scroll */
    float f8;                   /* 8: depth */
    float f12;                  /* 12: a light's first level */
    float f16;                  /* 16: its second level */
    unsigned char b20;          /* 20: steps of the first */
    unsigned char b21;          /* 21: steps of the second */
    char b22;                   /* 22: in front */
    char unk23[1];
} LAYER;

/* a textured vertex (Ninja's NJS_TEXTURE_VTX, 28 bytes) */
typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned long col;
    unsigned long ocol;
} VTX;

/* where a piece of the stage is drawn */
typedef struct {
    unsigned char b0;           /* 0: flags */
    char unk1[1];
    short w2;                   /* 2: x */
    short w4;                   /* 4: y */
} PLACE;

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    long unk[4];
    void *work;
} TASK;

/* the stage's flags and its shake: flags 1 redo the layers, 2 hold, 4 shaking, 8 debug,
 * 0x10 shake started this frame */
typedef struct {
    unsigned short flags;
    short dx;                   /* 2: the shake now */
    short dy;                   /* 4 */
    unsigned char b6;           /* 6: the kind of shake */
    unsigned char b7;           /* 7: how long */
    unsigned char b8;           /* 8: frames so far */
    unsigned char b9;           /* 9: frames each way */
    unsigned char b10;          /* 10: frames this way */
    char pad11[1];
    short w12;                  /* 12: how far in x */
    short w14;                  /* 14: in y */
} STAGEFLAGS;
/* a point on the stage */
typedef struct {
    unsigned short x;
    unsigned short y;
} POINT;

/* a signed point: the camera's corner can go negative */
typedef struct {
    short x;
    short y;
} SPOINT;

/* where something of the stage sits, and how deep */
typedef struct {
    short x;
    short y;
    float z;
} POS;

/* the stage now: which, its size, its edges, its data */
typedef struct {
    char b0;                    /* 0: the stage */
    char b1;                    /* 1: the stage set by the test menu */
    unsigned short w;           /* 2: width */
    unsigned short h;           /* 4: height */
    short hw;                   /* 6: half the width */
    short hh;                   /* 8: half the height */
    POINT centre;               /* 10 */
    short top;                  /* 14 */
    short bottom;               /* 16 */
    short left;                 /* 18 */
    short right;                /* 20 */
    char pad22[2];
    unsigned char *data;        /* 24 */
    unsigned char *mdata;       /* 28: the objects' motions */
    unsigned char *p32;         /* 32 */
} STAGE;

/* where the fighters can go: motion.c's FLOOR is the second */
typedef struct {
    short top;                  /* 0 */
    short floor;                /* 2 */
    short left;                 /* 4 */
    short right;                /* 6 */
} LIMITS;

extern SPOINT g_camera_corner;           /* the camera's corner */
/* the camera */
typedef struct {
    short x;                    /* 0 */
    short y;                    /* 2 */
    float zoom;                 /* 4 */
    char unk8[4];
    short y0;                   /* 12: its edges */
    short y1;                   /* 14 */
    short x0;                   /* 16 */
    short x1;                   /* 18 */
} CAMERA;
extern CAMERA g_camera;

/* a piece of the stage as the stage data gives it (20 bytes) */
typedef struct {
    unsigned short w0;          /* 0: the layer */
    short w2;                   /* 2: x */
    short w4;                   /* 4: y */
    unsigned short w6;          /* 6: the colour or the texture */
    unsigned short w8;          /* 8: x scale, in hundredths */
    unsigned short w10;         /* 10: y scale */
    unsigned char b12;          /* 12: how it is placed */
    unsigned char b13;          /* 13: alpha */
    unsigned char b14;          /* 14 */
    unsigned char b15;          /* 15: flags */
    unsigned char b16;          /* 16 */
    unsigned char b17;          /* 17: the piece it is placed on */
    char pad18[2];
} PIECE;

/* a colour quad: its size and corners */
typedef struct {
    unsigned short w0;
    unsigned short w2;
    long c[4];
} CQUAD;

/* where a texture is cut */
typedef struct {
    short w0;                   /* 0: the texture */
    unsigned short w2;          /* 2: x */
    unsigned short w4;          /* 4: y */
    unsigned short w6;          /* 6: w */
    unsigned short w8;          /* 8: h */
    short w10;                  /* 10: flipped */
} TCUT;

/* a texture's size */
typedef struct {
    unsigned short w0;
    unsigned short w2;
} TSIZE;

/* what a piece of the stage draws */
typedef struct {
    long l0;
    void *p4;                   /* 4 */
    VTX vtx[4];                 /* 8 */
    long l120;                  /* 120 */
    long l124;                  /* 124 */
    short w128;                 /* 128: the texture */
    unsigned short w130;        /* 130: w */
    unsigned short w132;        /* 132: h */
    short w134;                 /* 134 */
    short w136;                 /* 136 */
    unsigned char b138;         /* 138 */
    unsigned char b139;         /* 139: a colour quad */
} QUAD;

/* an object of the stage as the stage data gives it (16 bytes) */
typedef struct {
    unsigned short w0;          /* 0: the layer */
    short w2;                   /* 2: x */
    short w4;                   /* 4: y */
    unsigned short w6;          /* 6: its motion */
    unsigned short w8;          /* 8 */
    unsigned short w10;         /* 10: the object it is placed on */
    unsigned char b12;          /* 12: flags */
    unsigned char b13;          /* 13: how it is placed */
    unsigned char b14;          /* 14 */
    char pad15[1];
} SOREC;

/* a turn and its speeds (motion.c's TURN) */
typedef struct {
    float f0;                   /* 0 */
    float f4;                   /* 4 */
    long l8;                    /* 8: speed */
    long l12;                   /* 12 */
    long l16;                   /* 16: acceleration */
    long l20;                   /* 20 */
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
    long l4;                    /* 4 */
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

/* an object of the stage (712 bytes) */
typedef struct {
    POS pt;                     /* 0: where, how deep */
    char unk8[68];
    TURN t76;                   /* 76: its scale, and how it changes */
    char unk100[12];
    long l112;                  /* 112 */
    long l116;                  /* 116 */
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
    char x292[24];              /* 292 */
    SMOT m316[6];               /* 316: its parts */
    char unk556[72];
    unsigned char b628;         /* 628 */
    char unk629[79];
    unsigned char b708;         /* 708 */
    char unk709[3];
} SOBJ;

/* a stage piece's task (240 bytes) */
typedef struct {
    unsigned short w0;          /* 0: the colour or the texture */
    unsigned char b2;           /* 2 */
    unsigned char b3;           /* 3: the layer */
    float f4;                   /* 4: x scale */
    float f8;                   /* 8: y scale */
    QUAD q;                     /* 12 */
    char unk152[12];
    POS pt;                     /* 164: where, how deep */
    char unk172[68];
} SPIECE;

/* Ninja's NJS_TEXNAME and NJS_TEXLIST */
typedef struct {
    void *filename;
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned long nbTexture;
} NJS_TEXLIST;

/* the stages of each set the stage order draws from: how many, then which; the last row is
 * every stage */
char g_8C12A8B8[9][10] = {
    { 7, 0, 1, 2, 3, 4, 5, 6, 0, 0 },
    { 7, 0, 1, 2, 3, 4, 5, 6, 0, 0 },
    { 7, 0, 1, 2, 3, 4, 5, 6, 0, 0 },
    { 7, 0, 1, 2, 3, 4, 5, 6, 0, 0 },
    { 7, 0, 1, 2, 3, 4, 5, 6, 0, 0 },
    { 7, 0, 1, 2, 3, 4, 5, 6, 0, 0 },
    { 1, 7, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 8, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 9, 0, 1, 2, 3, 4, 5, 6, 7, 8 },
};

/* Ninja's NJS_TEXINFO */
typedef struct {
    char unk[36];
} NJS_TEXINFO;

/* the file's variables, in the order they have in RAM (8C217998-8C217E48) */
LIMITS g_stage_limits;
STAGE g_stage;
STAGEFLAGS g_stage_state;
unsigned long g_8C2179D4;               /* how many were drawn last time */
/* the stages a slot of the order can take: how many, then their numbers */
char g_8C2179D8[9];                     /* the stages used so far */
char g_8C2179E1[8];                     /* the order */
void *g_8C2179EC[8];
NJS_TEXINFO g_8C217A0C[8];
NJS_TEXNAME g_8C217B2C[8];              /* the stage's textures */
LAYER g_stage_layers[16];
unsigned char g_8C217D0C[16];           /* nothing refers to it */
unsigned char g_stage_layers_count;               /* how many layers */
unsigned char g_8C217D1D[17][2];
unsigned long g_stage_objects_count;               /* how many objects are in the list */
SOBJ *g_stage_objects[64];                   /* the objects to draw */
short g_stage_load_step;

NJS_TEXLIST g_stage_textures = { g_8C217B2C, 8 };

int rand(void);
int stage_pieces_count(void);
long stage_piece(PIECE *r, long i);
long stage_color_quad(CQUAD *c, long i);
long stage_texture_cut(TCUT *c, long i);
long stage_texture_size(TSIZE *z, long i);
void stage_piece_task(TASK *t);
void draw_stage_quad(POS *pt, QUAD *q, unsigned char k, float sx, float sy, long z);
int stage_objects_count(void);
long stage_object(SOREC *r, long i);
void object_event_frame(TASK *t);
void object_script_clear(void *p);
void object_movement_clear(SOBJ *o);
short stage_motion_of_set(unsigned short m);
void *stage_motion_block(unsigned char k);
void object_reset(SOBJ *o);
TASK *task_start(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
int stage_size_load(void);
int stage_fog_load(void);
int stage_back_color(void);
int stage_layers_load(void);
void stage_task(TASK *t);
void stage_pieces_make(TASK *t);
void stage_objects_make(TASK *t);
void snowstorm_task(TASK *t);
void lens_flare_task(TASK *t);
void snowstorm_scatter();
void debug_stage_background(void);
void stage_shake_frame(void);
unsigned short object_off_screen(SOBJ *w);
void stage_object_add(SOBJ *w);
void njTextureFilterMode(long mode);
void njSetTexture(NJS_TEXLIST *tl);
void njSetTextureNum(long n);
void draw_textured(VTX *v, long n, long tex, long trans);
void texture_user_add(QUAD *q, long n);
void object_script_run(SOBJ *o);
void object_move(SOBJ *o, void *p, unsigned char n);
void part_move(TURN *t);
unsigned short stage_edges_passed(SOBJ *o);
unsigned short screen_edges_passed(SOBJ *o);
void njPrint(long loc, const char *fmt, ...);
void halt(void);
extern short g_view_top;            /* the camera's y */
void *stage_block(unsigned char k);
extern char g_fog;             /* the fog: its mode */
extern float g_8C35AB30;            /* how thick */
extern char g_8C35AB34;
void njSetBackColor(unsigned long c0, unsigned long c1, unsigned long c2);
void object_draw(SOBJ *w);
void object_draw_quad(SOBJ *w);
float njRoundOff(float f);
long color_frame(COLOR *c);
void draw_lines(float wd, unsigned long col, long a, float *v, float z, long n);

/* draw the stage order: one stage of each set, none twice */
void stage_order_pick(void)
{
    long i;
    long j;
    long r;
    long n;
    long k;

    for (i = 0; i <= 9; i++) {
        g_8C2179D8[i] = 0;
    }
    for (j = 0; j < 8; j++) {
        n = g_8C12A8B8[j][0];
        r = (short)((float)rand() * n * (1.0f / 32768.0f));
        for (i = 0; i <= n; i++) {
            k = g_8C12A8B8[j][(r + i) % n + 1];
            if (!g_8C2179D8[k]) {
                g_8C2179D8[k] = 1;
                g_8C2179E1[j] = k;
                break;
            }
        }
    }
    return;
}

/* the stage of this round */
void stage_of_round(void)
{
    long l8;
    long l4;
    long l0;

    g_stage_load_step = 0;
    if (g_debug_bits[0] & 0x100000) {
        g_stage.b0 = g_stage.b1;
    } else if (g_scene_number == 258) {
        g_stage.b0 = rand() * (7.0f / 32768.0f);
    } else if ((g_sides_playing & 3) == 3) {
        g_stage.b0 = rand() * (7.0f / 32768.0f);
    } else if (g_stage_number >= 8) {
        g_stage.b0 = g_8C2179E1[0];
    } else {
        g_stage.b0 = g_8C2179E1[g_stage_number];
    }
#ifdef KOFXI_PORT
    if (g_scene_number != 258) {            /* the port's option, but not in the demo */
        g_stage.b0 = training_stage(g_stage.b0);
    }
#endif
    return;
}

/* the next step of a light's ramp */
float light_ramp_next(unsigned char k, char second)
{
    unsigned char n;
    float f;

    f = 0.0f;
    if (second) {
        n = g_stage_layers[k].b21;
        f = n * 0.01f + g_stage_layers[k].f16;
        g_stage_layers[k].b21++;
    } else {
        n = g_stage_layers[k].b20;
        f = n * 0.01f + g_stage_layers[k].f12;
        g_stage_layers[k].b20++;
    }
    return f;
}

/* start the stage: the camera, the stage task, and the snow or the lens flare */
void stage_start(void)
{
    TASK *t;
    TASK *fx;
    long l4;
    void *w;

    g_stage_state.flags = 0;
    stage_size_load();
    stage_fog_load();
    g_camera_corner.x = g_stage.centre.x + -320;
    g_camera_corner.y = g_stage.centre.y + -240;
    stage_back_color();
    stage_layers_load();
    t = task_start(stage_task, "", 39, 4, 0);
    stage_pieces_make(t);
    stage_objects_make(t);
    if (g_stage.b0 == 3) {
        fx = task_start(snowstorm_task, "Snow", 39, 2008, 0);
        if (fx) {
            w = fx->work;
            snowstorm_scatter(w);
        }
    }
    if (g_stage.b0 == 4) {
        fx = task_start(lens_flare_task, "LensFlare", 39, 0, 0);
    }
}

/* the texture corners of a quad: (x0, y0) to (x0 + x1, y0 + y1) of a w x h texture */
void quad_uv_cut(VTX *v, float x0, float y0, float x1, float y1, float w, float h)
{
    float u0;
    float v0;
    float u1;
    float v1;

    u0 = x0 / w;
    u1 = x1 / w + u0;
    v0 = y0 / h;
    v1 = y1 / h + v0;
    v->u = u0;
    v->v = v0;
    v->col = -1;
    v->ocol = 0;
    v++;
    v->u = u0;
    v->v = v1;
    v->col = -1;
    v->ocol = 0;
    v++;
    v->u = u1;
    v->v = v0;
    v->col = -1;
    v->ocol = 0;
    v++;
    v->u = u1;
    v->v = v1;
    v->col = -1;
    v->ocol = 0;
}

/* the colours of a quad's corners, with one alpha */
void quad_colors(VTX *v, long c0, long c1, long c2, long c3, unsigned short a)
{
    v->col = (a & 255) << 24 | c0;
    v->ocol = 0;
    v++;
    v->col = (a & 255) << 24 | c1;
    v->ocol = 0;
    v++;
    v->col = (a & 255) << 24 | c2;
    v->ocol = 0;
    v++;
    v->col = (a & 255) << 24 | c3;
    v->ocol = 0;
}

/* where a piece of layer k is on the screen */
void layer_piece_place(long k, PLACE *p, PLACE *q, POS *out)
{
    short w6;
    short w4;
    short w2;
    short w0;

    w6 = g_stage.centre.x - g_stage.centre.x * g_stage_layers[k].f0;
    w4 = g_stage.centre.y - g_stage.centre.y * g_stage_layers[k].f4;
    if (p->b0 & 8) {
        w2 = p->w2 - w6;
    } else if (p->b0 & 4) {
        w2 = w6 + p->w2;
    } else {
        w2 = p->w2;
    }
    if (p->b0 & 1) {
        w0 = p->w4 - w4;
    } else if (p->b0 & 2) {
        w0 = p->w4 + w4;
    } else {
        w0 = p->w4;
    }
    out->x = w2 + q->w2;
    out->y = w0 + q->w4;
}

/* make the tasks of the stage's pieces: colour quads and textured panels */
void stage_pieces_make(TASK *t)
{
    long i;
    long l120;
    TASK *tk;
    PLACE p108;
    PLACE p100;
    PIECE r80;
    PIECE r60;
    SPIECE *w;
    QUAD *q;
    long l48;
    CQUAD c28;
    TCUT s16;
    unsigned char n;
    char pad12[3];
    long l8;
    long l4;
    TSIZE s0;

    n = stage_pieces_count();
    for (i = 0; i < n; i++) {
        stage_piece(&r80, i);
        if (r80.b15 & 32) {
            continue;
        }
        if (r80.b15 & 1) {
            tk = task_start(stage_piece_task, "STAGE COLOR", 39, 240, t);
        } else {
            tk = task_start(stage_piece_task, "STAGE PANEL", 39, 240, t);
        }
        if (tk) {
            w = tk->work;
            w->b3 = r80.w0;
            w->w0 = r80.w6;
            if (g_stage_layers[w->b3].b22) {
                w->pt.z = -light_ramp_next(w->b3, 0) + 11.8000002f;
            } else {
                w->pt.z = -light_ramp_next(w->b3, 0) + 2.6f;
            }
            w->f4 = r80.w8 / 100;
            w->f8 = r80.w10 / 100;
            w->b2 = 0;
            q = &w->q;
            q->p4 = &g_stage_textures;
            q->l120 = 0;
            switch ((r80.b15 & 12) >> 2) {
            case 0:
                q->l120 = 0;
                break;
            case 1:
                q->l120 = 0;
                break;
            case 2:
                q->l120 = 8192;
                break;
            case 3:
                q->l120 = 0;
                break;
            }
            q->w134 = 0;
            q->w134 = 0;
            if (r80.b14 & 128) {
                q->l124 = 1;
            } else {
                q->l124 = 0;
            }
            q->b138 = r80.b16 & 3;
            if (r80.b15 & 2) {
                stage_piece(&r60, r80.b17);
                p108.b0 = r60.b12;
                p108.w2 = r60.w2;
                p108.w4 = r60.w4;
                p100.b0 = r80.b12;
                p100.w2 = r80.w2;
                p100.w4 = r80.w4;
                layer_piece_place(r60.w0, &p108, &p100, &w->pt);
            } else {
                p108.b0 = r80.b12;
                p108.w2 = r80.w2;
                p108.w4 = r80.w4;
                p100.b0 = 0;
                p100.w2 = 0;
                p100.w4 = 0;
                layer_piece_place(w->b3, &p108, &p100, &w->pt);
            }
            if (r80.b15 & 1) {
                stage_color_quad(&c28, r80.w6);
                q->w130 = c28.w0;
                q->w132 = c28.w2;
                q->b139 = 1;
                q->w128 = 0;
                quad_uv_cut(q->vtx, 0.0f, 0.0f, c28.w0, c28.w2, c28.w0, c28.w2);
                quad_colors(q->vtx, c28.c[0], c28.c[1], c28.c[2], c28.c[3], r80.b13);
            } else {
                stage_texture_cut(&s16, r80.w6);
                stage_texture_size(&s0, s16.w0);
                q->w130 = s16.w6;
                q->w132 = s16.w8;
                q->b139 = 0;
                q->w128 = s16.w0;
                quad_uv_cut(q->vtx, s16.w2, s16.w4, s16.w6, s16.w8, s0.w0, s0.w2);
                quad_colors(q->vtx, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, r80.b13);
            }
        }
    }
}

/* a stage piece's task: draw it unless the stage is hidden */
void stage_piece_task(TASK *t)
{
    long l52;
    long l48;
    long l44;
    long l40;
    long l36;
    long l32;
    long l28;
    long l24;
    float f20;
    float f16;
    long l12;
    long l8;
    SPIECE *w;
    long l0;

    f20 = 0.0f;
    f16 = 0.0f;
    if (!(g_stage_state.flags & 2)) {
        w = t->work;
        draw_stage_quad(&w->pt, &w->q, w->b3, w->f4, w->f8, 0);
    }
}

/* make the tasks of the stage's objects */
void stage_objects_make(TASK *t)
{
    SOBJ *w;
    unsigned char n;
    long l72;
    unsigned short i;
    TASK *tk;
    PLACE p56;
    PLACE p48;
    SOREC r32;
    SOREC r16;
    QUAD *q;
    long l8;
    long l4;
    long l0;

    l72 = 0;
    n = stage_objects_count();
    for (i = 0; i < n; i++) {
        stage_object(&r32, i);
        if (!(r32.b12 & 2)) {
            l72 = (long)(tk = task_start(object_event_frame, "", 39, 712, t));
            w = tk->work;
            w->b121 = r32.w0;
            object_script_clear(w->x292);
            object_movement_clear(w);
            w->b708 = r32.b14;
            if (r32.b12 & 1) {
                stage_object(&r16, r32.w10);
                p56.b0 = r16.b13;
                p56.w2 = r16.w2;
                p56.w4 = r16.w4;
                p48.b0 = r32.b13;
                p48.w2 = r32.w2;
                p48.w4 = r32.w4;
                layer_piece_place(r16.w0, &p56, &p48, &w->pt);
            } else {
                p56.b0 = r32.b13;
                p56.w2 = r32.w2;
                p56.w4 = r32.w4;
                p48.b0 = 0;
                p48.w2 = 0;
                p48.w4 = 0;
                layer_piece_place(w->b121, &p56, &p48, &w->pt);
            }
            w->l112 = 0;
            w->l116 = 0;
            w->w132 = r32.w6;
            w->w134 = stage_motion_of_set(w->w132);
            w->w136 = 0xFFFF;
            object_reset(w);
            object_motion_clear(w->m316);
            if (g_stage_layers[w->b121].b22) {
                w->pt.z = -light_ramp_next(w->b121, 1) + 11.8000002f;
            } else {
                w->pt.z = -light_ramp_next(w->b121, 1) + 2.6f;
            }
            w->b120 = r32.w8;
            w->f124 = 1.0f;
            w->f128 = 1.0f;
            w->t76.f0 = 1.0f;
            w->t76.f4 = 1.0f;
            q = &w->q;
            q->l120 = 0;
            q->p4 = &g_stage_textures;
            q->l124 = 1;
            q->b138 = 0;
            q->w134 = 0;
            q->w136 = 0;
        }
    }
    return;
}

/* the stage task: redo the layers when asked, then draw */
void stage_task(TASK *t)
{
    if (g_stage_state.flags & 1) {
        if (!(g_stage_state.flags & 2)) {
            stage_back_color();
        }
        g_stage_state.flags &= 0xFFFE;
    }
    if (g_stage_state.flags & 8) {
        debug_stage_background();
    }
    stage_shake_frame();
}

/* where layer k sits on the screen: x, or y when y is set */
short layer_offset(long k, long y)
{
    long l40;
    long l36;
    long l32;
    long l28;
    float cx;
    float cy;
    long l16;
    long l12;
    float sx;
    float sy;
    short px;
    short py;

    cx = g_camera_corner.x;
    cy = g_camera_corner.y;
    sx = (g_camera.x - cx) / cx;
    sy = (g_camera.y - cy) / cy;
    px = sx * (g_stage.centre.x - g_stage.centre.x * g_stage_layers[k].f0);
    py = sy * (g_stage.centre.y - g_stage.centre.y * g_stage_layers[k].f4);
    if (y) {
        return py;
    } else {
        return px;
    }
}

/* draw a quad of the stage at pt, scaled by sx and sy, moving with layer k */
void draw_stage_quad(POS *pt, QUAD *q, unsigned char k, float sx, float sy, long tex)
{
    float x;
    float y;
    float w;
    float h;
    float cx;
    float cy;
    long l16;
    long l12;
    float scx;
    float scy;
    short ox;
    short oy;

    cx = g_camera_corner.x;
    cy = g_camera_corner.y;
    scx = (g_camera.x - cx) / cx;
    scy = (g_camera.y - cy) / cy;
    ox = scx * (g_stage.centre.x - g_stage.centre.x * g_stage_layers[k].f0);
    oy = scy * (g_stage.centre.y - g_stage.centre.y * g_stage_layers[k].f4);
    x = pt->x + q->w134 + ox + g_stage_state.dx;
    y = pt->y + q->w136 + oy + g_stage_state.dy;
    w = q->w130 * sx;
    h = q->w132 * sy;
    if (q->b138 & 2) {
        q->vtx[0].x = x;
        q->vtx[1].x = x;
        q->vtx[2].x = x - w;
        q->vtx[3].x = x - w;
    } else {
        q->vtx[0].x = x;
        q->vtx[1].x = x;
        q->vtx[2].x = x + w;
        q->vtx[3].x = x + w;
    }
    if (q->b138 & 1) {
        q->vtx[0].y = y;
        q->vtx[1].y = y - h;
        q->vtx[2].y = y;
        q->vtx[3].y = y - h;
    } else {
        q->vtx[0].y = y;
        q->vtx[1].y = y + h;
        q->vtx[2].y = y;
        q->vtx[3].y = y + h;
    }
    q->vtx[0].z = pt->z;
    q->vtx[1].z = pt->z;
    q->vtx[2].z = pt->z;
    q->vtx[3].z = pt->z;
    if (tex) {
        njTextureFilterMode(q->l120);
        njSetTexture(q->p4);
        njSetTextureNum(q->w128);
        draw_textured(q->vtx, 4, q->l124, 0);
    } else {
        texture_user_add(q, 0);
    }
    return;
}

/* an object's task: move it and put it in the list */
void object_frame(SOBJ *w)
{
    if (!(g_stage_state.flags & 2)) {
        object_script_run(w);
        object_move(w, w->x292, w->b120);
        part_move(&w->t76);
        w->f124 = w->t76.f0;
        w->f128 = w->t76.f4;
        object_off_screen(w);
        stage_object_add(w);
    }
}

/* where an object is off the screen: 8 when not in x, 16 when not in y */
unsigned short object_off_screen(SOBJ *w)
{
    unsigned short m;
    short s0;

    m = 0;
    m = stage_edges_passed(w) | screen_edges_passed(w);
    if (!(m & 0xF0)) {
        w->b628 |= 8;
    }
    if (!(m & 15)) {
        w->b628 |= 16;
    }
    return m;
}

/* clear an object's motion */
int object_motion_clear(SMOT *m)
{
    m->b0 = 0;
    m->w2 = 0;
    m->l4 = 0;
    m->w8 = 0xFFFF;
    m->w12 = 0;
    m->w14 = 0;
    m->w16 = 0;
    m->b18 = 0;
    m->b19 = 0;
    m->b20 = 0;
    m->c22.b0 = 0;
    m->c22.b1 = 0;
    m->c22.b2 = 0;
    m->c22.b3 = 0;
    m->c22.b4 = 255;
    m->c22.w14 = 0;
    return 0;
}

/* put an object in the list to draw */
void stage_object_add(SOBJ *w)
{
    if (g_stage_objects_count < sizeof(g_stage_objects) / sizeof(g_stage_objects[0])) {
        g_stage_objects[g_stage_objects_count] = w;
        g_stage_objects_count++;
    } else {
        njPrint(LOC(15, 5), "Stage Buff Over Err");
        halt();
    }
}

/* empty the list of objects */
void stage_objects_clear(void)
{
    unsigned long i;

    g_stage_objects_count = 0;
    for (i = 0; i < sizeof(g_stage_objects) / sizeof(g_stage_objects[0]); i++) {
        g_stage_objects[i] = 0;
    }
}

/* draw the objects in the list, then empty it */
void stage_objects_draw(void)
{
    unsigned long i;

    for (i = 0; i < g_stage_objects_count; i++) {
        object_draw(g_stage_objects[i]);
    }
    g_8C2179D4 = g_stage_objects_count;
    g_stage_objects_count = 0;
}

/* draw an object: each part in use, then the object itself */
void object_draw(SOBJ *w)
{
    float f100;
    float f96;
    long l92;
    SMOT *m;
    QUAD *q;
    TCUT tc;
    TSIZE ts;
    long l64;
    long l60;
    float v[8];
    short x;
    short y;
    long l20;
    long l16;
    long l12;
    long l8;
    long l4;
    long i;

    f100 = 0.0f;
    f96 = 0.0f;
    q = &w->q;
    if (g_debug_bits[0] & 1024) {
        x = w->pt.x;
        y = w->pt.y;
        v[0] = x - 8;
        v[1] = y;
        v[2] = x + 8;
        v[3] = y;
        v[4] = x;
        v[5] = y - 8;
        v[6] = x;
        v[7] = y + 8;
        draw_lines(1.0f, 0xFF00FF, 0, v, w->pt.z + 0.00100000005f, 4);
    }
    for (i = 0; i < 6; i++) {
        q->p4 = &g_stage_textures;
        q->l124 = 1;
        m = &w->m316[i];
        if (m->b0) {
            q->b138 = m->b20 ^ w->b120;
            if (q->b138 & 2) {
                q->w134 = -(short)njRoundOff(m->w14 * w->f124);
            } else {
                q->w134 = njRoundOff(m->w14 * w->f124);
            }
            if (q->b138 & 1) {
                q->w136 = -(short)njRoundOff(m->w16 * w->f128);
            } else {
                q->w136 = njRoundOff(m->w16 * w->f128);
            }
            stage_texture_cut(&tc, m->w8);
            stage_texture_size(&ts, tc.w0);
            q->l120 = 0;
            switch (m->b21) {
            case 0:
                q->l120 = 0;
                break;
            case 1:
                q->l120 = 0;
                break;
            case 2:
                q->l120 = 8192;
                break;
            case 3:
                q->l120 = 0;
                break;
            }
            q->w130 = tc.w6;
            q->w132 = tc.w8;
            q->b139 = 0;
            q->w128 = tc.w0;
            quad_uv_cut(q->vtx, tc.w2, tc.w4, tc.w6, tc.w8, ts.w0, ts.w2);
            color_frame(&m->c22);
            quad_colors(q->vtx, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, m->c22.b4);
            object_draw_quad(w);
        }
    }
}

/* draw an object's quad */
void object_draw_quad(SOBJ *w)
{
    char l32[36];
    float f28;
    float f24;
    float f20;
    float f16;
    char l0[16];

    f28 = 0.0f;
    f24 = 0.0f;
    f20 = 0.0f;
    f16 = 0.0f;
    draw_stage_quad(&w->pt, &w->q, w->b121, w->f124, w->f128, 1);
}

/* hold the stage (0) or let it go (1), and redo the layers */
void stage_hold(long m)
{
    switch (m) {
    case 1:
        g_stage_state.flags &= 0xFFFD;
        break;
    case 0:
        g_stage_state.flags |= 2;
        break;
    }
    g_stage_state.flags |= 1;
    return;
}

/* reset a quad's texture and placing */
void quad_reset(QUAD *q)
{
    q->l120 = 0;
    q->p4 = &g_stage_textures;
    q->l124 = 1;
    q->b138 = 0;
    q->w134 = 0;
    q->w136 = 0;
}

/* start a shake of the stage: small, middle or big */
void stage_shake_start(long k)
{
    g_stage_state.flags |= 20;
    switch (k) {
    case 0:
        g_stage_state.b9 = 1;
        g_stage_state.w12 = 0;
        g_stage_state.w14 = 4;
        g_stage_state.b7 = 20;
        g_stage_state.b6 = 1;
        break;
    case 1:
        g_stage_state.b9 = 1;
        g_stage_state.w12 = 0;
        g_stage_state.w14 = 8;
        g_stage_state.b7 = 20;
        g_stage_state.b6 = 2;
        break;
    case 2:
        g_stage_state.b9 = 1;
        g_stage_state.w12 = 0;
        g_stage_state.w14 = 12;
        g_stage_state.b7 = 20;
        g_stage_state.b6 = 3;
        break;
    }
    g_stage_state.b10 = 0;
    g_stage_state.b8 = 0;
    return;
}

/* a frame of the shake */
void stage_shake_frame(void)
{
    if (g_stage_state.flags & 4) {
        if (g_stage_state.b10 >= g_stage_state.b9) {
            g_stage_state.b10 = 0;
            g_stage_state.w12 = -g_stage_state.w12;
            g_stage_state.w14 = -g_stage_state.w14;
            if (g_view_top >= g_stage.h + -512) {
                g_stage_state.dx = g_stage_state.w12;
                g_stage_state.dy = g_stage_state.w14 + njAbs(g_stage_state.w14);
            } else {
                g_stage_state.dx = g_stage_state.w12;
                g_stage_state.dy = g_stage_state.w14 - njAbs(g_stage_state.w14);
            }
        }
        g_stage_state.b10++;
        g_stage_state.b8++;
        if (g_stage_state.b8 >= g_stage_state.b7) {
            g_stage_state.flags &= 0xFFFB;
            g_stage_state.b6 = 0;
        }
    } else {
        g_stage_state.dx = 0;
        g_stage_state.dy = 0;
        g_stage_state.b6 = 0;
    }
    g_stage_state.flags &= 0xFFEF;
    return;
}

/* block k of the stage's data: a table of offsets at its start */
void *stage_block(unsigned char k)
{
    unsigned char *b;
    unsigned char *p;
    unsigned short off;
    short s0;

    b = g_stage.data;
    if (b) {
        p = b + k * 2;
        off = *(unsigned short *)p;
        p = b + off;
        return p;
    } else {
        return 0;
    }
}

/* the stage's size, and where the fighters can go */
int stage_size_load(void)
{
    unsigned short *p;
    long l8;
    long l4;
    long l0;

    p = stage_block(2);
    g_stage.w = *p++;
    g_stage.h = *p++;
    if (g_stage.w <= 0) {
        g_stage.w = 1526;
    }
    if (g_stage.h <= 0) {
        g_stage.h = 704;
    }
    g_stage.hw = g_stage.w / 2;
    g_stage.hh = g_stage.h / 2;
    g_stage.centre.x = g_stage.w / 2;
    g_stage.centre.y = g_stage.h + -240;
    g_stage.left = 0;
    g_stage.right = g_stage.w;
    g_stage.top = 0;
    g_stage.bottom = g_stage.h;
    g_stage_limits.top = g_stage.top;
    g_stage_limits.floor = g_stage.bottom - 32;
    g_stage_limits.left = g_stage.left + 32;
    g_stage_limits.right = g_stage.right - 32;
    return 0;
}

/* the colour behind the stage */
int stage_back_color(void)
{
    unsigned long *p;
    unsigned long c2;
    unsigned long c1;
    unsigned long c0;

    p = stage_block(3);
    c0 = *p++;
    c1 = *p++;
    c2 = *p++;
    njSetBackColor(c0, c1, c2);
    return 0;
}

/* the stage's fog */
int stage_fog_load(void)
{
    unsigned char *p;
    unsigned short *q;
    unsigned long v;

    p = stage_block(3);
    q = (unsigned short *)(p += 12);
    g_fog = *q++;
    v = *q;
    g_8C35AB30 = ((v >> 8) & 255) / 100.0f;
    g_8C35AB34 = v;
    return 0;
}

/* the stage's layers: how they scroll, how deep, their lights */
int stage_layers_load(void)
{
    unsigned short w;
    unsigned short *p;
    float *q;
    long i;
    long l4;
    LAYER *l;

    p = stage_block(7);
    g_stage_layers_count = *p++;
    for (i = 0; i < g_stage_layers_count; i++) {
        l = &g_stage_layers[i];
        q = (float *)p;
        l->f0 = *q++;
        l->f4 = *q++;
        p = (unsigned short *)q;
        w = *p++;
        l->f8 = w & 0x7FFF;
        l->b22 = (w >> 15) & 1;
        w = *p++;
        l->f16 = (w & 255) * 0.01f;
        l->f12 = ((w >> 8) & 255) * 0.01f;
        l->b20 = 0;
        l->b21 = 0;
    }
    return 0;
}

/* how many objects the stage has */
int stage_objects_count(void)
{
    unsigned short *p;

    p = stage_block(11);
    return *p;
}

/* how many pieces the stage has */
int stage_pieces_count(void)
{
    unsigned short *p;

    p = stage_block(10);
    return *p;
}

/* how many records block 4 has */
int stage_block4_count(void)
{
    unsigned short *p;

    p = stage_block(4);
    return *p;
}

/* record i of block 4 (16 bytes each) */
unsigned short *stage_block4_record(long i)
{
    unsigned short n;
    unsigned short *p;

    p = stage_block(4);
    n = *p++;
    if (n >= i) {
        p += i * 8;
    }
    return p;
}

/* record i of block 5 (16 bytes each) */
unsigned short *stage_block5_record(long i)
{
    unsigned short n;
    unsigned short *p;

    p = stage_block(5);
    n = *p++;
    if (n >= i) {
        p += i * 8;
    }
    return p;
}

/* piece i of the stage, unpacked */
long stage_piece(PIECE *r, long i)
{
    unsigned short w;
    unsigned short n;
    unsigned short *p;

    p = stage_block(10);
    n = *p++;
    if (n >= i) {
        p += i * 7;
        w = *p++;
        r->w0 = w & 31;
        r->b12 = (w >> 12) & 15;
        r->w2 = *p++;
        r->w4 = *p++;
        w = *p++;
        r->w6 = (unsigned char)w;
        r->b16 = (w >> 8) & 3;
        r->b15 = (w >> 10) & 63;
        r->w8 = *p++;
        r->w10 = *p++;
        w = *p++;
        r->b13 = w;
        r->b14 = (w >> 8) & 128;
        r->b17 = (w >> 8) & 127;
        return 0;
    } else {
        return -1;
    }
}

/* object i of the stage, unpacked */
long stage_object(SOREC *r, long i)
{
    unsigned short w;
    unsigned short n;
    unsigned short *p;

    p = stage_block(11);
    n = *p++;
    if (n >= i) {
        p += i * 5;
        w = *p++;
        r->w0 = w & 31;
        r->b13 = (w >> 12) & 15;
        r->b14 = (w >> 10) & 3;
        r->w2 = *p++;
        r->w4 = *p++;
        w = *p++;
        r->w6 = w & 16383;
        r->w8 = (w >> 14) & 3;
        w = *p++;
        r->w10 = w & 16383;
        r->b12 = (w >> 14) & 3;
        return 0;
    } else {
        return -1;
    }
}

/* colour quad i of the stage: its size and corners */
long stage_color_quad(CQUAD *c, long i)
{
    unsigned short n;
    unsigned short *p;
    unsigned long *q;

    p = stage_block(9);
    n = *p++;
    if (n >= i) {
        p += i * 10;
        c->w0 = *p++;
        c->w2 = *p++;
        q = (unsigned long *)p;
        c->c[0] = *q++;
        c->c[1] = *q++;
        c->c[2] = *q++;
        c->c[3] = *q++;
        return 0;
    } else {
        return -1;
    }
}

/* texture cut i of the stage */
long stage_texture_cut(TCUT *c, long i)
{
    unsigned short w;
    unsigned short n;
    unsigned short *p;

    p = stage_block(8);
    n = *p++;
    if (n >= i) {
        p += i * 5;
        c->w0 = *p++;
        c->w2 = *p++;
        c->w4 = *p++;
        c->w6 = *p++;
        c->w8 = *p++;
        c->w10 = (c->w0 & 0x8000) >> 15;
        c->w0 &= 32767;
        return 0;
    } else {
        return -1;
    }
}

/* the size of texture i of the stage */
long stage_texture_size(TSIZE *z, long i)
{
    unsigned short w;
    unsigned short n;
    unsigned short *p;

    p = stage_block(6);
    n = *p++;
    if (n >= i) {
        p += i * 2;
        z->w0 = *p++;
        z->w2 = *p++;
        return 0;
    } else {
        return -1;
    }
}

/* whether pt is inside one of the stage's floors for fighter k, m above it */
long stage_floor_under(long k, SPOINT *pt, long m)
{
    unsigned short w;
    unsigned short n;
    unsigned short *p;
    unsigned short x[2];
    unsigned short y[2];
    long i;

    p = stage_block(1);
    n = *p++;
    for (i = 0; i < n; i++) {
        x[0] = *p++;
        x[1] = *p++;
        y[0] = *p++;
        y[1] = *p++;
        if (x[0] <= pt->x && pt->x <= x[1] && pt->y >= g_stage.h - y[k] - m) {
            return 1;
        }
    }
    return 0;
}

/* block k of the objects' motion data: a table of offsets at its start */
void *stage_motion_block(unsigned char k)
{
    unsigned char *b;
    unsigned char *p;
    unsigned short off;
    short s0;

    b = g_stage.mdata;
    if (b) {
        p = b + k * 2;
        off = *(unsigned short *)p;
        p = b + off;
        return p;
    } else {
        return 0;
    }
}

/* the motion of an object's set m: one of its four, at random, skipping the empty ones */
short stage_motion_of_set(unsigned short m)
{
    unsigned short n;
    unsigned short *p;
    short k;
    long i;
    unsigned short r;

    r = 0;
    p = stage_motion_block(0);
    n = *p++;
    if (n >= m) {
        p += m * 4;
        k = rand() * (4.0f / 32768.0f);
        for (i = 0; i < 4; i++) {
            r = p[(k + i) % 4];
            if (r != 0xFFFF) {
                break;
            }
        }
        return r;
    } else {
        return 0;
    }
}

/* entry m of the motion data's second block */
long stage_motion_entry(unsigned short m)
{
    long l16;
    long l12;
    long l8;
    unsigned short r;
    unsigned short n;
    unsigned short *p;

    p = stage_motion_block(1);
    n = *p++;
    if (n >= m) {
        r = p[m];
        return r;
    } else {
        return -1;
    }
}

/* what this file reads of the object a fighter holds */
typedef struct {
    char unk0[32];
    short w32;                  /* 32 */
} HELD;

/* what this file reads of a fighter */
typedef struct {
    short x;                    /* 0: x */
    char unk2[8];
    short last_x;               /* 10 */
    char last_y[2];
    short motion_x;             /* 14 */
    char motion_y[2];
    short cam_x;                /* 18 */
    char unk20[40];
    short base_x;               /* 60 */
    char unk62[158];
    unsigned long id;           /* 220: state flags */
    char unk224[856];
    unsigned char b1080;        /* 1080 */
    char unk1081[419];
    HELD *own_task;             /* 1500 */
} FIGHTER;

/* a snowflake (20 bytes) */
typedef struct {
    float x;                    /* 0 */
    float y;                    /* 4 */
    float z;                    /* 8: near or far */
    float dy;                   /* 12: how fast it falls */
    unsigned char b16;          /* 16: its size */
    char pad17[3];
} FLAKE;

/* the snow's work area */
typedef struct {
    FLAKE f[50];
} SNOW;

/* the snowstorm's work area (2008 bytes) */
typedef struct {
    FLAKE f[100];
    float wind;                 /* 2000 */
    long timer;                 /* 2004: frames until the wind changes */
} STORM;

extern short g_8C27CAD2;            /* how far the stage moved this frame */

void njColorBlendingMode(long target, long mode);
void task_set(void (*func)(TASK *t), TASK *t);
void task_rewind(TASK *t);
void scene_set_name(const char *name);
unsigned short pad_read_board(long port, long which);
void debug_stage_select(void);
void movies_clear(void);
void players_give_records(void);
void tasks_clear(void);
void sounds_cut_all(void);
void file_slots_close(void);
void clips_reset(void);
void clip_sprites_depth(unsigned short first, unsigned short last, float z0, float dz);
void camera_center(void);
void debug_stage_start(TASK *t);
void debug_stage_wait(TASK *t);
void debug_stage_end(TASK *t);
void debug_stage_director(TASK *t);
void stage_stop(void);
void debug_stage_menu(void);
short stage_load(void);
void stage_start(void);
void debug_stage_frame(TASK *t);
void camera_edges(void);
void draw_line_strip(float wd, unsigned long col, long a, float *v, float z, long n);
void music_stop(void);
void movies_free(void);
void stage_free(void);
extern unsigned long g_debug_pad[8]; /* the debug pad: 0 held, 2 repeated, 6 pressed */
extern char g_draw_with_depth;
extern float g_8C131A98;            /* the 3D camera */
extern float g_8C131A9C;
extern float g_8C131AA0;
void fixed_font_color(unsigned long col);
void fixed_font_print(long x, ...);
int sprintf(char *s, const char *fmt, ...);
unsigned long *behind_read(char *name, long a, long b);
char behind_is_done(void);
unsigned long *unpack_lz(unsigned long *p);
void free_and_clear(unsigned long **pp);
long textures_are_loaded(void);
void texture_queue_add(NJS_TEXLIST *tl);
void njSetPaletteMode(long mode);
void njSetPaletteData(long offset, long count, void *data);
void njSetTextureInfo(NJS_TEXINFO *info, void *tex, long type, long w, long h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned long index, unsigned long attr);
void movie_add_with_tables(long data, long start, NJS_TEXLIST *tl, long slot, long count);
long sound_tables_load(const char *dir, char *name, long n);
void file_slots_clear(void);
int stage_block4_count(void);
void draw_flat(NJS_POLYGON_VTX *v, long n, long trans);
void sound_tables_free(long n);
void njReleaseTexture(NJS_TEXLIST *tl);
unsigned long *file_read(char *name);
void nuLoadTexture(NJS_TEXLIST *tl);

/* the debug flags: 4 and 8 keep the fighters in place as the stage moves */
char g_debug_layer = 0;               /* the layer picked on the debug screen */
unsigned char g_debug_stage_flags = 0;

/* the effects' textures */
char *g_8C12A920[4] = { "TAMA1.lz", "WA1.lz", "NIJI1.lz", "TAMA2.lz" };

/* the file's variables, in the order they have in RAM (8C217E48-8C217F20) */
NJS_TEXNAME g_8C217E48[4];              /* the effects' textures */
NJS_TEXINFO g_8C217E78[4];
unsigned long *g_effect_files[4];           /* the effects' files */
unsigned long *g_stage_file;              /* the stage's data file */
unsigned long *g_stage_texture_file;              /* the file being loaded */

NJS_TEXLIST g_8C12A930 = { g_8C217E48, 4 };

unsigned long g_8C12A938 = 0xFFFFFFFF;    /* the debug screen's colour */
unsigned char g_8C12A93C = 0;               /* the director is running */
char g_8C12A93D = 0;                /* leave the debug screen */
long g_8C12A940 = 0;

/* the lens flare: where each of its seven pieces sits on the line from the sun to the screen's
 * centre, and how big */
float g_8C12A944[7] = { 0.65f, 0.74000001f, 0.84f, 0.85000003f, 0.9f, 0.97000003f, 1.0f };
float g_8C12A960[7] = { 0.80000002f, 0.60000003f, 0.7f, 0.40000001f, 0.5f, 1.0f, 1.0f };
/* the flare's ends: 0-1 the start of its line, 2-3 where it goes, 4-5 the sun */
long g_flare_kinds[6] = { 320, 180, 480, 240, 1536, -352 };

/* how bright the flare is as the camera moves: -1 takes the mean of the two around it */
typedef struct {
    short x;
    short a;
} FLAREKEY;

FLAREKEY g_flare_keys[10] = {
    { 0, 0 }, { 320, 0 }, { 466, -1 }, { 655, 219 }, { 671, 25 },
    { 735, 219 }, { 751, 25 }, { 752, 219 }, { 896, -1 }, { 1536, 255 },
};
long g_8C12A9BC = 9;

/* the debug screen's background: a quad over the whole screen */
void debug_stage_background(void)
{
    NJS_POLYGON_VTX v[4];

    njColorBlendingMode(0, 5);
    njColorBlendingMode(1, 11);
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = 2.65f;
    v[0].col = g_8C12A938;
    v[1].x = 0.0f;
    v[1].y = 480.0f;
    v[1].z = 2.65f;
    v[1].col = g_8C12A938;
    v[2].x = 640.0f;
    v[2].y = 0.0f;
    v[2].z = 2.65f;
    v[2].col = g_8C12A938;
    v[3].x = 640.0f;
    v[3].y = 480.0f;
    v[3].z = 2.65f;
    v[3].col = g_8C12A938;
    njDrawPolygon(v, 4, 1);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}

/* keep a fighter where it is on the screen while the debug screen moves the stage */
void debug_follow_stage(FIGHTER *o)
{
    HELD *p;
    long l0;

    if (o->id & 0x8300) {
        if (g_debug_stage_flags & 4) {
            o->x -= g_8C27CAD2;
            o->cam_x = o->x;
            o->base_x = o->x;
            o->last_x = o->x;
            o->motion_x = o->x;
        }
    } else if (o->id & 0x40000) {
        p = o->own_task;
        if (g_debug_stage_flags & 8) {
            o->x -= g_8C27CAD2;
            o->cam_x = o->x;
            o->base_x = o->x;
            o->last_x = o->x;
            o->motion_x = o->x;
        }
    } else if (g_debug_stage_flags & 8) {
        if (!(o->b1080 & 128)) {
            p = o->own_task;
            if (p->w32) {
                o->x -= g_8C27CAD2;
                o->cam_x = o->x;
                o->base_x = o->x;
                o->last_x = o->x;
                o->motion_x = o->x;
            }
        }
    }
}

/* the director's task while running: open the debug screen with a button */
void debug_stage_run(TASK *t)
{
    unsigned long b;

    njSetBackColor(0, 0xFFFF00, 0);
    b = pad_read_board(0, 2);
    debug_stage_select();
    if (b & 0x3F00) {
        movies_clear();
        scene_set_name("STAGE DEBUG");
        task_set(debug_stage_start, t);
    }
}

/* the debug screen: reset the scheduler and the sprites, start the director */
void debug_stage_start(TASK *t)
{
    players_give_records();
    tasks_clear();
    sounds_cut_all();
    file_slots_close();
    g_8C12A93C = 0;
    g_8C12A93D = 0;
    clips_reset();
    clip_sprites_depth(1, 5, 3.0f, 0.01f);
    clip_sprites_depth(6, 100, 15.0f, 0.01f);
    clip_sprites_depth(256, 300, 2.6f, 0.0001f);
    camera_center();
    task_start(debug_stage_director, "Stage Director", 15, 4, 0)->work;
    scene_set_name("STAGE DEBUG");
    task_set(debug_stage_wait, t);
}

/* wait until the debug screen is left */
void debug_stage_wait(TASK *t)
{
    if (g_8C12A93D) {
        task_set(debug_stage_end, t);
    }
}

/* leave the debug screen */
void debug_stage_end(TASK *t)
{
    stage_stop();
    task_rewind(t);
}

/* the director: load the stage set by the menu, then run it */
void debug_stage_director(TASK *t)
{
    switch (g_8C12A93C) {
    case 0:
        g_stage.b0 = g_stage.b1;
        g_stage_load_step = 0;
        g_8C12A93C++;
    case 1:
        if (stage_load()) {
            g_8C12A93C++;
        }
        break;
    case 2:
        stage_start();
        task_set(debug_stage_frame, t);
        break;
    }
}

/* a frame of the debug screen: its menu, then the camera's frame in red */
void debug_stage_frame(TASK *t)
{
    float v[10];

    debug_stage_menu();
    camera_edges();
    v[0] = g_camera.x0;
    v[2] = v[0];
    v[4] = g_camera.x1;
    v[6] = v[4];
    v[8] = v[0];
    v[1] = g_camera.y0;
    v[3] = g_camera.y1;
    v[5] = v[3];
    v[7] = v[1];
    v[9] = v[1];
    draw_line_strip(1.0f, 0xFF0000, 0, v, 3.0f, 5);
}

/* stop the stage */
void stage_stop(void)
{
    tasks_clear();
    sounds_cut_all();
    music_stop();
    file_slots_close();
    movies_free();
    stage_free();
}

/* the debug screen's menu: move the camera, switch layers, move the 3D camera */
void debug_stage_menu(void)
{
    long i;
    short s138;
    unsigned char d;
    char buf[129];
    long page;
    long sel;

    page = 0;
    if (g_debug_pad[0] & 0x20000000) {
        page = 1;
        sel = 0;
    }
    if (g_debug_pad[0] & 0x08000000) {
        page = 2;
        sel = 1;
    }
    if (g_debug_pad[0] & 64) {
        page = 3;
    }
    d = 1;
    if (g_debug_pad[0] & 0x40000000) {
        d = 8;
    }
    if (g_debug_pad[0] & 0x80000000) {
        d = 16;
    }
    if (g_debug_pad[1] & 1) {
        d = 32;
    }
    if (g_debug_pad[1] & 2) {
        d = 48;
    }
    if (g_debug_pad[1] & 4) {
        d = 52;
    }
    if (g_debug_pad[6] & 256) {
        g_draw_with_depth ^= 1;
        g_draw_with_depth &= 1;
    }
    switch (page) {
    case 0:
        if (g_debug_pad[2] & 0x40000) {
            g_camera.y -= d;
        }
        if (g_debug_pad[2] & 0x20000) {
            g_camera.y += d;
        }
        if (g_debug_pad[2] & 0x10000) {
            g_camera.x -= d;
        }
        if (g_debug_pad[2] & 0x8000) {
            g_camera.x += d;
        }
        if (g_camera.zoom * 640.0f >= g_stage.w) {
            g_camera.zoom = g_stage.w / 640;
        }
        if (g_camera.zoom * 480.0f >= g_stage.h) {
            g_camera.zoom = g_stage.h / 480;
        }
        if (g_camera.x <= 0) {
            g_camera.x = 0;
        }
        if (g_camera.x >= g_stage.w - 640) {
            g_camera.x = g_stage.w - 640;
        }
        if (g_camera.y <= 0) {
            g_camera.y = 0;
        }
        if (g_camera.y >= g_stage.h - 480) {
            g_camera.y = g_stage.h - 480;
        }
        camera_edges();
        break;
    case 1:
    case 2:
        if (g_debug_pad[7] & 0x40000) {
            if (--g_debug_layer < 0) {
                g_debug_layer = g_stage_layers_count - 1;
            }
        }
        if (g_debug_pad[7] & 0x20000) {
            g_debug_layer++;
            if (g_debug_layer >= g_stage_layers_count) {
                g_debug_layer = 0;
            }
        }
        if (g_debug_pad[7] & 0x10000) {
            g_8C217D1D[g_debug_layer][sel] ^= 1;
        }
        if (g_debug_pad[7] & 0x8000) {
            g_8C217D1D[g_debug_layer][sel] ^= 1;
        }
        if (sel == 0) {
            fixed_font_print(5, 4, "PANEL");
        } else {
            fixed_font_print(5, 4, "ACTER");
        }
        for (i = 0; i < g_stage_layers_count; i++) {
            if (g_debug_layer == i) {
                fixed_font_color(0xFFFF0000);
            } else {
                fixed_font_color(-1);
            }
            if (g_8C217D1D[i][sel] & 1) {
                fixed_font_print(5, i + 5, "LAYER%02d:OFF", i);
            } else {
                fixed_font_print(5, i + 5, "LAYER%02d:ON", i);
            }
        }
        fixed_font_color(-1);
        fixed_font_print(5, i + 5, "ACTER:%d", g_8C2179D4);
        break;
    case 3:
        if (g_debug_pad[2] & 0x40000) {
            g_8C131A9C -= d;
        }
        if (g_debug_pad[2] & 0x20000) {
            g_8C131A9C += d;
        }
        if (g_debug_pad[2] & 0x10000) {
            g_8C131A98 -= d;
        }
        if (g_debug_pad[2] & 0x8000) {
            g_8C131A98 += d;
        }
        if (g_debug_pad[2] & 2048) {
            g_8C131AA0 -= d * 10;
        }
        if (g_debug_pad[2] & 16384) {
            g_8C131AA0 += d * 10;
        }
        if (g_debug_pad[1] & 256) {
            g_8C131A98 = 320.0f;
            g_8C131A9C = 240.0f;
            g_8C131AA0 = 540.0f;
        }
        fixed_font_print(5, 4, "CAMERA");
        sprintf(buf, "%d-%d", g_camera.x, g_camera.y);
        fixed_font_print(5, 5, buf);
        break;
    }
}

/* load the stage, a step a frame: its data, its textures and palette, the effects' textures,
 * its sounds. 1 when done */
short stage_load(void)
{
    char name[32];
    long i;
    long l28;
    unsigned long *base;
    unsigned long count;
    unsigned long entry;
    unsigned long kind;
    unsigned long off;
    unsigned long *p;
    long n;

    n = 0;
    switch (g_stage_load_step) {
    case 0:
        sprintf(name, "ST_%02X_DT.pk", g_stage.b0);
        g_stage_file = behind_read(name, 254, 13200);
        g_stage_load_step++;
        break;
    case 1:
        if (behind_is_done() != 1) {
            break;
        }
        base = g_stage_file;
        count = *base;
        for (i = 0; i < count; i++) {
            entry = (base + i)[1];
            kind = (entry >> 24) & 255;
            off = entry & 0xFFFFFF;
            switch (kind) {
            case 0:
                g_stage.data = (unsigned char *)base + off;
                break;
            case 1:
                g_stage.mdata = (unsigned char *)base + off;
                break;
            case 2:
                g_stage.p32 = (unsigned char *)base + off;
                break;
                break;      /* a second break in SNK's source: no code, but SHC's registers move on */
            case 3:
                movie_add_with_tables((long)base, 3, &g_stage_textures, 1, 256);
                break;
            default:
                break;
            }
        }
        g_stage_load_step++;
        break;
    case 2:
        sprintf(name, "ST_%02X_GP.lz", g_stage.b0);
        g_stage_texture_file = behind_read(name, 254, 13200);
        g_stage_load_step++;
        break;
    case 3:
        if (behind_is_done() != 1) {
            break;
        }
        p = g_stage_texture_file;
        g_stage_texture_file = unpack_lz(p);
        free_and_clear(&p);
        g_stage_load_step++;
        break;
    case 4:
        base = g_stage_texture_file;
        count = *base;
        entry = base[1];
        kind = (entry >> 24) & 255;
        off = entry & 0xFFFFFF;
        p = (unsigned long *)((unsigned char *)base + off);
        njSetPaletteMode(0);
        njSetPaletteData(768, 256, (unsigned char *)p + 16);
        for (i = 1; i < count; i++) {
            entry = (base + i)[1];
            kind = (entry >> 24) & 255;
            off = entry & 0xFFFFFF;
            g_8C2179EC[n] = (unsigned char *)base + off;
            njSetTextureInfo(&g_8C217A0C[n], g_8C2179EC[n], 0, 0, 0);
            njSetTextureName(&g_8C217B2C[n], &g_8C217A0C[n], i + 32, 0x40800000);
            n++;
        }
        g_stage_textures.nbTexture = stage_block4_count();
        texture_queue_add(&g_stage_textures);
        g_stage_load_step++;
        break;
    case 5:
        if (!textures_are_loaded()) {
            break;
        }
        free_and_clear(&g_stage_texture_file);
        g_stage_load_step++;
        break;
    case 6:
        sprintf(name, "ST_EFF_GP.lz");
        g_stage_texture_file = behind_read(name, 254, 13200);
        g_stage_load_step++;
        break;
    case 7:
        if (behind_is_done() != 1) {
            break;
        }
        p = g_stage_texture_file;
        g_stage_texture_file = unpack_lz(p);
        free_and_clear(&p);
        g_stage_load_step++;
        break;
    case 8:
        base = g_stage_texture_file;
        count = *base;
        for (i = 0; i < count; i++) {
            entry = (base + i)[1];
            kind = (entry >> 24) & 255;
            off = entry & 0xFFFFFF;
            g_8C2179EC[i] = (unsigned char *)base + off;
            njSetTextureInfo(&g_8C217E78[i], g_8C2179EC[i], 0, 0, 0);
            njSetTextureName(&g_8C217E48[i], &g_8C217E78[i], i + 160, 0x40800000);
        }
        g_8C12A930.nbTexture = 4;
        texture_queue_add(&g_8C12A930);
        g_stage_load_step++;
        break;
    case 9:
        if (!textures_are_loaded()) {
            break;
        }
        free_and_clear(&g_stage_texture_file);
        g_stage_load_step++;
        break;
    case 10:
        sprintf(name, "ST%02x_SE", g_stage.b0);
        if (sound_tables_load("", name, 2)) {
            g_stage_load_step++;
            file_slots_clear();
        }
        break;
    case 11:
        return 1;
    }
    return 0;
}

/* load stage k all at once */
long stage_load_at_once(long k)
{
    char name[64];
    long i;
    long l24;
    unsigned long *base;
    unsigned long count;
    unsigned long entry;
    unsigned long kind;
    unsigned long off;
    unsigned long *p;

    sprintf(name, "ST_%02X_DT.pk", k);
    g_stage_file = file_read(name);
    base = g_stage_file;
    count = *base;
    for (i = 0; i < count; i++) {
        entry = (base + i)[1];
        kind = (entry >> 24) & 255;
        off = entry & 0xFFFFFF;
        switch (kind) {
        case 0:
            g_stage.data = (unsigned char *)base + off;
            break;
        case 1:
            g_stage.mdata = (unsigned char *)base + off;
            break;
        case 2:
            g_stage.p32 = (unsigned char *)base + off;
            break;
            break;          /* the same second break */
        case 3:
            movie_add_with_tables((long)base, 3, &g_stage_textures, 1, 256);
            break;
        default:
            break;
        }
    }
    sprintf(name, "ST_%02X_GP.lz", k);
    p = file_read(name);
    g_stage_texture_file = unpack_lz(p);
    free_and_clear(&p);
    for (i = 0; i < sizeof(g_8C12A920) / sizeof(g_8C12A920[0]); i++) {
        p = file_read(g_8C12A920[i]);
        g_effect_files[i] = unpack_lz(p);
        free_and_clear(&p);
    }
    return 1;
}

/* set up the textures loaded by stage_load_at_once */
long stage_textures_set(void)
{
    long l36;
    TSIZE ts;
    long i;
    unsigned long *base;
    unsigned long off;
    long l16;
    long n;
    unsigned long count;
    unsigned long entry;
    unsigned long kind;

    n = 0;
    base = g_stage_texture_file;
    count = *base;
    for (i = 1; i < count; i++) {
        entry = (base + i)[1];
        kind = (entry >> 24) & 255;
        off = entry & 0xFFFFFF;
        g_8C2179EC[n] = (unsigned char *)base + off;
        stage_texture_size(&ts, n);
        njSetTextureInfo(&g_8C217A0C[n], g_8C2179EC[n], 0, 0, 0);
        njSetTextureName(&g_8C217B2C[n], &g_8C217A0C[n], i + 32, 0x40800000);
        n++;
    }
    g_stage_textures.nbTexture = stage_block4_count();
    nuLoadTexture(&g_stage_textures);
    for (i = 0; i < sizeof(g_effect_files) / sizeof(g_effect_files[0]); i++) {
        njSetTextureInfo(&g_8C217E78[i], g_effect_files[i], 0, 0, 0);
        njSetTextureName(&g_8C217E48[i], &g_8C217E78[i], i + 160, 0x40800000);
    }
    g_8C12A930.nbTexture = 4;
    nuLoadTexture(&g_8C12A930);
    for (i = 0; i < sizeof(g_effect_files) / sizeof(g_effect_files[0]); i++) {
        free_and_clear(&g_effect_files[i]);
    }
    return 1;
}

/* the stage's palette, from the texture file */
long stage_palette_set(void)
{
    long l28;
    long l24;
    unsigned long *base;
    unsigned long count;
    unsigned long entry;
    unsigned long kind;
    unsigned long off;
    unsigned char *p;

    base = g_stage_texture_file;
    count = *base;
    entry = base[1];
    kind = (entry >> 24) & 255;
    off = entry & 0xFFFFFF;
    p = (unsigned char *)base + off;
    njSetPaletteMode(0);
    njSetPaletteData(768, 256, p + 16);
    return 1;
}

/* free the stage's files and textures */
void stage_free(void)
{
    unsigned long i;

    for (i = 0; i < sizeof(g_effect_files) / sizeof(g_effect_files[0]); i++) {
        free_and_clear(&g_effect_files[i]);
    }
    free_and_clear(&g_stage_texture_file);
    free_and_clear(&g_stage_file);
    g_stage_file = 0;
    g_stage.data = 0;
    g_stage.mdata = 0;
    g_stage.p32 = 0;
    sound_tables_free(2);
    njReleaseTexture(&g_stage_textures);
    njReleaseTexture(&g_8C12A930);
}

/* a quad of four colours */
void draw_gradient(long x, long y, long w, long h, float z, unsigned long c0, unsigned long c1,
                unsigned long c2, unsigned long c3)
{
    NJS_POLYGON_VTX v[4];

    v[0].x = x;
    v[0].y = y;
    v[0].z = z;
    v[0].col = c0;
    v[1].x = x;
    v[1].y = y + h;
    v[1].z = z;
    v[1].col = c1;
    v[2].x = x + w;
    v[2].y = y;
    v[2].z = z;
    v[2].col = c2;
    v[3].x = x + w;
    v[3].y = y + h;
    v[3].z = z;
    v[3].col = c3;
    draw_flat(v, 4, 1);
}

/* the lens flare's task */
void lens_flare_task(TASK *t)
{
    long i;
    char unk292[908];
    long x0;
    long y0;
    long px;
    long py;
    long dx;
    long dy;
    long cx;
    long cy;
    VTX v[4];
    VTX *vp;
    long tex[7] = { 0, 0, 0, 3, 0, 1, 2 };
    float uv[4][4] = {
        { 0.0f, 0.0f, 64.0f, 64.0f },
        { 0.0f, 136.0f, 128.0f, 128.0f },
        { 136.0f, 0.0f, 128.0f, 128.0f },
        { 0.0f, 0.0f, 64.0f, 64.0f },
    };
    float u0;
    float v0;
    float u1;
    float v1;
    short sx[4];
    short sy[4];
    short w;
    short h;
    float z;
    float f;
    unsigned char a;
    unsigned long col;

    z = 11.8000002f;
    if (g_stage_state.flags & 2) {
        return;
    }
    x0 = g_flare_kinds[4];
    y0 = g_flare_kinds[5];
    px = (float)(g_flare_kinds[2] - g_flare_kinds[0]) * (g_camera.x0 / 896.0f) + (g_camera.x0 + g_flare_kinds[0]);
    py = (float)(g_flare_kinds[3] - g_flare_kinds[1]) * (g_camera.x0 / 896.0f) + (g_camera.y0 + g_flare_kinds[1]);
    for (i = 1; i < 10; i++) {
        if (g_camera.x <= g_flare_keys[i].x) {
            f = (float)(g_camera.x - g_flare_keys[i - 1].x) /
                (float)(g_flare_keys[i].x - g_flare_keys[i - 1].x);
            if (g_flare_keys[i].a < 0) {
                a = ((g_flare_keys + 1)[i].a - g_flare_keys[i - 1].a) * f + g_flare_keys[i - 1].a;
            } else {
                a = g_flare_keys[i].a;
            }
            break;
        }
    }
    dx = px - x0;
    dy = py - y0;
    col = (a << 24) | 0xFFFFFF;
    njSetTexture(&g_8C12A930);
    njTextureFilterMode(8192);
    u0 = 0.0f;
    u1 = 1.0f;
    v0 = 0.0f;
    v1 = 1.0f;
    for (i = 0; i < 7; i++) {
        cx = x0 + g_8C12A944[i] * dx;
        cy = y0 + g_8C12A944[i] * dy;
        z += 0.01f;
        w = g_8C12A960[i] * uv[tex[i]][2];
        h = g_8C12A960[i] * uv[tex[i]][3];
        sx[0] = cx - w / 2;
        sx[1] = sx[0];
        sx[2] = cx + w / 2;
        sx[3] = sx[2];
        sy[0] = cy - h / 2;
        sy[1] = cy + h / 2;
        sy[2] = sy[0];
        sy[3] = sy[1];
        vp = v;
        vp->x = sx[0];
        vp->y = sy[0];
        vp->z = z;
        vp->u = u0;
        vp->v = v0;
        vp->col = col;
        vp->ocol = 0;
        vp++;
        vp->x = sx[1];
        vp->y = sy[1];
        vp->z = z;
        vp->u = u0;
        vp->v = v1;
        vp->col = col;
        vp->ocol = 0;
        vp++;
        vp->x = sx[2];
        vp->y = sy[2];
        vp->z = z;
        vp->u = u1;
        vp->v = v0;
        vp->col = col;
        vp->ocol = 0;
        vp++;
        vp->x = sx[3];
        vp->y = sy[3];
        vp->z = z;
        vp->u = u1;
        vp->v = v1;
        vp->col = col;
        vp->ocol = 0;
        njSetTextureNum(tex[i]);
        draw_textured(v, 4, 1, 0);
    }
}

/* the snow's falling flakes: move them, put them back on top when they reach the bottom */
void snow_task(TASK *t)
{
    long i;
    SNOW *w;
    FLAKE *f;

    w = t->work;
    if (g_stage_state.flags & 2) {
        return;
    }
    for (i = 0; i < 50; i++) {
        f = &w->f[i];
        if (!(g_stage_state.flags & 32)) {
            f->y += f->dy;
            if (f->y >= 704.0f) {
                f->y = g_camera.y0;
                f->x = rand() * (1390.0f / 32768.0f);
                if ((long)(rand() * (5.0f / 32768.0f)) & 1) {
                    f->z = 2.6f;
                } else {
                    f->z = 11.8000002f;
                }
            }
        }
        if (f->z == 11.8000002f) {
            draw_gradient(f->x, f->y, 1, 10, f->z, 0x20FFFFFF, 0x80FFFFFF, 0x20FFFFFF, 0x80FFFFFF);
        } else {
            draw_gradient(f->x, f->y, 1, 10, f->z, 0x10FFFFFF, 0x30FFFFFF, 0x10FFFFFF, 0x30FFFFFF);
        }
    }
}

/* scatter the snow's flakes */
void snow_scatter(SNOW *w)
{
    long i;
    FLAKE *f;

    for (i = 0; i < 50; i++) {
        f = &w->f[i];
        f->y = rand() * (704.0f / 32768.0f);
        f->x = rand() * (1390.0f / 32768.0f);
        if ((long)(rand() * (5.0f / 32768.0f)) & 1) {
            f->z = 2.6f;
        } else {
            f->z = 11.8000002f;
        }
        f->dy = rand() * (32.0f / 32768.0f) + 8.0f;
    }
}

/* the snowstorm's task: a wind that changes now and then, and flakes of three sizes */
void snowstorm_task(TASK *t)
{
    long i;
    STORM *w;
    FLAKE *f;

    w = t->work;
    if (g_stage_state.flags & 2) {
        return;
    }
    if (!w->timer--) {
        w->wind = -(rand() * (10.0f / 32768.0f));
        w->timer = rand() * (300.0f / 32768.0f);
    }
    for (i = 0; i < 100; i++) {
        f = &w->f[i];
        if (!(g_stage_state.flags & 32)) {
            f->y += f->dy;
            f->x += w->wind;
            if (i >= 70) {
                if (f->y >= 704.0f || f->x < 0.0f) {
                    f->y = g_camera.y0 + rand() * (480.0f / 32768.0f);
                    f->x = g_camera.x1 + rand() * (160.0f / 32768.0f);
                    if ((long)(rand() * (5.0f / 32768.0f)) & 1) {
                        f->z = 2.6f;
                    } else {
                        f->z = 11.8000002f;
                    }
                }
            } else if (f->y >= 704.0f || f->x < 0.0f || f->x > 1536.0f) {
                f->y = g_camera.y0;
                f->x = rand() * (1536.0f / 32768.0f);
                if ((long)(rand() * (5.0f / 32768.0f)) & 1) {
                    f->z = 2.6f;
                } else {
                    f->z = 11.8000002f;
                }
            }
        }
        switch (f->b16) {
        case 0:
            draw_gradient(f->x, f->y, 1, 1, f->z, -1, -1, -1, -1);
            break;
        case 1:
            draw_gradient(f->x, f->y, 2, 2, f->z, -1, -1, -1, -1);
            break;
        case 2:
            draw_gradient(f->x, f->y, 2, 2, f->z, -1, -1, -1, -1);
            break;
        default:
            draw_gradient(f->x, f->y, 1, 1, f->z, -1, -1, -1, -1);
            break;
        }
    }
}

/* scatter the snowstorm's flakes */
void snowstorm_scatter(STORM *w)
{
    long i;
    FLAKE *f;

    w->wind = 0.0f;
    w->timer = 180;
    for (i = 0; i < 100; i++) {
        f = &w->f[i];
        f->y = rand() * (704.0f / 32768.0f);
        f->x = rand() * (1536.0f / 32768.0f);
        if ((long)(rand() * (5.0f / 32768.0f)) & 1) {
            f->z = 2.6f;
        } else {
            f->z = 11.8000002f;
        }
        f->dy = rand() * (2.0f / 32768.0f) + 0.5f;
        f->b16 = rand() * (3.0f / 32768.0f);
    }
}
