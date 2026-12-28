/* stage.c - the stages: the order they come in, and the stage director with its layers,
 * colours, panels and debug screen; loading a stage's files, the "STAGE DEBUG" screen and the
 * stage's effects (snow, lens flare).
 * From kofxi-atomiswave's src/game/stage.c, the same game on another board. */
#include "game/kofxi.h"
#include "game/lib.h"

float njRandom(void);         /* 0 to 1 */
#define njAbs(n) ((float)game_fabsf((float)(n)))

extern unsigned int g_debug_bits[];
extern unsigned short scene;
extern unsigned char sides_in_play;
extern char g_stage_number_as2;             /* the round of the tournament */

/* a layer of the stage (24 bytes): how far it scrolls with the camera, its lights */
typedef struct {
    float f0;                   /* 0: x scroll */
    float f4;                   /* 4: y scroll */
    float f8;                   /* 8: depth */
    float f12;                  /* 12: a light's first level */
    float f16;                  /* 16: its second level */
    unsigned char b20;          /* 20: steps of the first */
    unsigned char b21;          /* 21: steps of the second */
    unsigned char b22;                   /* 22: in front */
    char unk23[1];
} LAYER;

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

/* where a piece of the stage is drawn */
typedef struct {
    unsigned char b0;           /* 0: flags */
    char unk1[1];
    short w2;                   /* 2: x */
    short w4;                   /* 4: y */
} PLACE;

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    int unk[4];
    void *work;
} TASK;

/* the stage's flags and its shake: flags 1 redo the layers, 2 hold, 4 shaking, 8 debug,
 * 0x10 shake started this frame */
/* the arcade keeps the flags in front; here they are apart */
typedef struct {
    short dx;                   /* 2 on the arcade: the shake now */
    short dy;                   /* 4 */
    unsigned char b6;           /* 6: the kind of shake */
    unsigned char b7;           /* 7: how long */
    unsigned char b8;           /* 8: frames so far */
    unsigned char b9;           /* 9: frames each way */
    unsigned char b10;          /* 10: frames this way */
    char pad11[1];
    short w12;                  /* 12: how far in x */
    short w14;                  /* 14: in y */
} STAGESHAKE;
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
extern CAMERA camera_ptr;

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
    int c[4];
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

/* an object of the stage (712 bytes) */
typedef struct {
    POS pt;                     /* 0: where, how deep */
    char unk8[68];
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
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned int nbTexture;
} NJS_TEXLIST;

/* Ninja's NJS_TEXINFO */
typedef struct {
    char unk[36];
} NJS_TEXINFO;

/* the file's variables, in the order they have in RAM (8C217998-8C217E48) */
LIMITS g_stage_limits;
STAGE g_stage;
extern unsigned short g_stage_flags;
extern STAGESHAKE g_stage_state;
unsigned int D_0092F0F0;               /* how many were drawn last time */
/* the stages a slot of the order can take: how many, then their numbers */
char D_0092F320[18];                     /* the stages used so far */
char D_0092F310[8];                     /* the order */
void *g_8C2179EC[8];
NJS_TEXINFO g_8C217A0C[8];
NJS_TEXNAME D_0092F2B0[8];              /* the stage's textures */
LAYER g_stage_layers[16];
unsigned char g_stage_layers_count;               /* how many layers */
unsigned int g_stage_objects_count;               /* how many objects are in the list */
SOBJ *g_stage_objects[64];                   /* the objects to draw */
short g_stage_load_step;

NJS_TEXLIST g_stage_textures = { D_0092F2B0, 8 };

int rand(void);
int stage_pieces_count(void);
int stage_piece(PIECE *r, int i);
int stage_color_quad(CQUAD *c, int i);
int stage_texture_cut(TCUT *c, int i);
int stage_texture_size(TSIZE *z, int i);
void stage_piece_task(TASK *t);
void draw_stage_quad(POS *pt, QUAD *q, unsigned char k, float sx, float sy, int z);
int stage_objects_count(void);
int stage_object(SOREC *r, int i);
void object_event_frame(TASK *t);
void object_script_clear(void *p);
void object_movement_clear(SOBJ *o);
unsigned short stage_motion_of_set(unsigned short m);
void *stage_motion_block(unsigned char k);
void object_reset(SOBJ *o);
TASK *task_start(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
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
void njTextureFilterMode(int mode);
void njSetTexture(NJS_TEXLIST *tl);
void njSetTextureNum(int n);
void draw_textured(VTX *v, int n, int tex, int trans);
void texture_user_add(QUAD *q, int n);
void object_script_run(SOBJ *o);
void object_move(SOBJ *o, void *p, unsigned char n);
void part_move(TURN *t);
unsigned short stage_edges_passed(SOBJ *o);
unsigned short screen_edges_passed(SOBJ *o);
void njPrint(int loc, const char *fmt, ...);
void halt(void);
extern short g_view_top_as2;            /* the camera's y */
void *stage_block(unsigned char k);
extern char g_fog;             /* the fog: its mode */
extern float D_009B4534;            /* how thick */
extern unsigned char D_009B4538;
void njSetBackColor(unsigned int c0, unsigned int c1, unsigned int c2);
void object_draw(SOBJ *w);
void object_draw_quad(SOBJ *w);
float njRoundOff(float f);
int color_frame(COLOR *c);
void draw_lines(float wd, unsigned int col, int a, float *v, float z, int n);

extern char g_stage_loaded;            /* the stage */

extern unsigned char g_game_settings;
extern char D_0035E660[8][18];
extern char D_0035E710[8][18];
void stage_3d_draw_ask();

extern int D_009BDA20;

extern POINT D_0092F108;
extern char g_stage_chosen;
extern unsigned char g_practice_stage;
extern unsigned char game_mode;
void match_stage_of_seed(void);
#ifdef KOFXI_PORT
int training_stage(int drawn);          /* port/src/only.c */
#endif

extern int g_view_left;
extern int g_view_top;
extern int D_0092EF68;
void stage_quad_add(void *v, int b, int tex, int n);

void snow_add(void *w, float z0, float z1);

/* draw the stage order: one stage of each set, none twice */
void stage_order_pick(void)
{
    int i;
    int j;
    int r;
    int n;
    int k;
    int idx;

    for (i = 0; i <= 17; i++) {
        D_0092F320[i] = 0;
    }
    for (j = 0; j < 8; j++) {
        n = D_0035E660[j][0];
        if (g_game_settings == 1) {
            n = D_0035E710[j][0];
        }
        r = (short)(njRandom() * n);
        for (i = 0; i <= n; i++) {
            idx = (r + i) % n;
            k = D_0035E660[j][idx + 1];
            if (g_game_settings == 1) {
                k = D_0035E710[j][idx + 1];
            }
            if (!D_0092F320[k]) {
                D_0092F320[k] = 1;
                D_0092F310[j] = k;
                break;
            }
        }
    }
    return;
}

/* the stage of this round */
void stage_of_round(void)
{
    int l8;
    int l4;
    int l0;

    g_stage_load_step = 0;
    if (game_mode == 13) {
        match_stage_of_seed();
        return;
    }
    if (g_debug_bits[0] & 0x100000) {
        g_stage_loaded = g_stage_chosen;
    } else if (game_mode == 8) {
        if (g_practice_stage == 17) {
            g_stage_loaded = (int)(17.0 * rand() / 2147483648.0);
        } else {
            g_stage_loaded = g_practice_stage;
        }
    } else if (game_mode == 7) {
        g_stage_loaded = rand() % 9;
    } else if (scene == 258) {
        if (g_game_settings == 1) {
            g_stage_loaded = rand() % 7;
        } else {
            g_stage_loaded = rand() % 15;
        }
        if (g_stage_loaded >= 7) {
            g_stage_loaded += 2;
        }
    } else if ((sides_in_play & 3) == 3) {
        if (g_game_settings == 1) {
            g_stage_loaded = rand() % 7;
        } else {
            g_stage_loaded = (int)(17.0 * rand() / 2147483648.0);
        }
    } else if (g_stage_number_as2 >= 8) {
        g_stage_loaded = D_0092F310[0];
    } else {
        g_stage_loaded = D_0092F310[g_stage_number_as2];
    }
#ifdef KOFXI_PORT
    /* the port's option, but not in the demo, the challenges, PRACTICE, that has its own, nor where SNK's switch says which */
    if (scene != 258 && game_mode != 7 && game_mode != 8 && !(g_debug_bits[0] & 0x100000)) {
        g_stage_loaded = training_stage(g_stage_loaded);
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
    int l4;
    void *w;

    g_stage_flags = 0;
    if (g_stage_loaded < 9) {
        D_009BDA20 = 0;
        stage_size_load();
        stage_fog_load();
        g_camera_corner.x = D_0092F108.x + -320;
        g_camera_corner.y = D_0092F108.y + -240;
        stage_back_color();
        stage_layers_load();
        t = task_start(stage_task, "", 39, 4, 0);
        stage_pieces_make(t);
        stage_objects_make(t);
        if (g_stage_loaded == 3) {
            fx = task_start(snowstorm_task, "Snow", 39, 2008, 0);
            if (fx) {
                w = fx->work;
                snowstorm_scatter(w);
            }
        }
        if (g_stage_loaded == 4) {
            fx = task_start(lens_flare_task, "LensFlare", 39, 0, 0);
        }
    } else {
        D_009BDA20 = 1;
        stage_size_load();
        stage_fog_load();
        g_camera_corner.x = D_0092F108.x + -320;
        g_camera_corner.y = D_0092F108.y + -240;
        task_start(stage_task, "", 39, 4, 0);
        task_start(stage_3d_draw_ask, " ", 39, 0, 0);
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
void quad_colors(VTX *v, int c0, int c1, int c2, int c3, unsigned short a)
{
    v->col = c0 | (a & 255) << 24;
    v->ocol = 0;
    v++;
    v->col = c1 | (a & 255) << 24;
    v->ocol = 0;
    v++;
    v->col = c2 | (a & 255) << 24;
    v->ocol = 0;
    v++;
    v->col = c3 | (a & 255) << 24;
    v->ocol = 0;
}

/* where a piece of layer k is on the screen */
void layer_piece_place(int k, PLACE *p, PLACE *q, POS *out)
{
    short w6;
    short w4;
    short w2;
    short w0;

    w6 = D_0092F108.x - D_0092F108.x * g_stage_layers[k].f0;
    w4 = D_0092F108.y - D_0092F108.y * g_stage_layers[k].f4;
    if (p->b0 & 8) {
        w2 = p->w2 - w6;
    } else if (p->b0 & 4) {
        w2 = p->w2 + w6;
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
    int i;
    int l120;
    TASK *tk;
    PLACE p108;
    PLACE p100;
    PIECE r80;
    PIECE r60;
    SPIECE *w;
    QUAD *q;
    int l48;
    CQUAD c28;
    TCUT s16;
    unsigned char n;
    char pad12[3];
    int l8;
    int l4;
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
    SPIECE *w;

    if (g_stage_flags & 2) {
        return;
    }
    w = t->work;
    if (g_stage_loaded == 7) {
        if ((short)w->w0 == 0x35) {
            w->pt.x = 0x41;
            w->pt.y = 0x1B1;
        }
#ifndef KOFXI_PORT      /* a line of the background was left bare beside the mirrored half (Vans) */
        if ((short)w->w0 == 0x41 && w->pt.x == 0x600) {
            w->pt.x = 0x5FF;
        }
        if ((short)w->w0 == 0x42 && w->pt.x == 0x400) {
            w->pt.x = 0x3FF;
        }
    } else if (g_stage_loaded == 8) {
        if ((short)w->w0 == 3 && w->pt.x == 0x400) {
            w->pt.x = 0x3FF;
        }
        if ((short)w->w0 == 4 && w->pt.x == 0x400) {
            w->pt.x = 0x3FF;
        }
        if ((short)w->w0 == 6 && w->pt.x == 0x400) {
            w->pt.x = 0x3FF;
        }
#endif
    }
    draw_stage_quad(&w->pt, &w->q, w->b3, w->f4, w->f8, 0);
}

/* make the tasks of the stage's objects */
void stage_objects_make(TASK *t)
{
    SOBJ *w;
    unsigned char n;
    int l72;
    unsigned short i;
    TASK *tk;
    PLACE p56;
    PLACE p48;
    SOREC r32;
    SOREC r16;
    QUAD *q;
    int l8;
    int l4;
    int l0;

    l72 = 0;
    n = stage_objects_count();
    for (i = 0; i < n; i++) {
        stage_object(&r32, i);
        if (!(r32.b12 & 2)) {
            l72 = (int)(tk = task_start(object_event_frame, "", 39, 712, t));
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
    if (g_stage_flags & 1) {
        if (!(g_stage_flags & 2)) {
            stage_back_color();
        }
        g_stage_flags &= 0xFFFE;
    }
    if (g_stage_flags & 8) {
        debug_stage_background();
    }
    stage_shake_frame();
}

/* where layer k sits on the screen: x, or y when y is set */
short layer_offset(int k, int y)
{
    int l40;
    int l36;
    int l32;
    int l28;
    float cx;
    float cy;
    int l16;
    int l12;
    float sx;
    float sy;
    short px;
    short py;

    cx = g_camera_corner.x;
    cy = g_camera_corner.y;
    sx = (camera_ptr.x - cx) / cx;
    sy = (camera_ptr.y - cy) / cy;
    px = sx * (D_0092F108.x - D_0092F108.x * g_stage_layers[k].f0);
    py = sy * (D_0092F108.y - D_0092F108.y * g_stage_layers[k].f4);
    if (y) {
        return py;
    } else {
        return px;
    }
}

/* draw a quad of the stage at pt, scaled by sx and sy, moving with layer k */
void draw_stage_quad(POS *pt, QUAD *q, unsigned char k, float sx, float sy, int tex)
{
    float x;
    float y;
    float w;
    float h;
    float cx;
    float cy;
    int l16;
    int l12;
    float scx;
    float scy;
    short ox;
    short oy;

    cx = g_camera_corner.x;
    cy = g_camera_corner.y;
    scx = (camera_ptr.x - cx) / cx;
    scy = (camera_ptr.y - cy) / cy;
    ox = scx * (D_0092F108.x - D_0092F108.x * g_stage_layers[k].f0);
    oy = scy * (D_0092F108.y - D_0092F108.y * g_stage_layers[k].f4);
    x = g_stage_state.dx + (pt->x + (q->w134 + ox));
    y = g_stage_state.dy + (pt->y + (q->w136 + oy));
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
    q->vtx[0].x -= (short)g_view_left + 320;
    q->vtx[0].y -= (short)g_view_top + 240;
    q->vtx[1].x -= (short)g_view_left + 320;
    q->vtx[1].y -= (short)g_view_top + 240;
    q->vtx[2].x -= (short)g_view_left + 320;
    q->vtx[2].y -= (short)g_view_top + 240;
    q->vtx[3].x -= (short)g_view_left + 320;
    q->vtx[3].y -= (short)g_view_top + 240;
    stage_quad_add(q->vtx, q->b139, D_0092EF68, q->w128 + 1);
    return;
}

/* an object's task: move it and put it in the list */
void object_frame(SOBJ *w)
{
    if (!(g_stage_flags & 2)) {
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
    unsigned int i;

    g_stage_objects_count = 0;
    for (i = 0; i < sizeof(g_stage_objects) / sizeof(g_stage_objects[0]); i++) {
        g_stage_objects[i] = 0;
    }
}

/* draw the objects in the list, then empty it */
void stage_objects_draw(void)
{
    unsigned int i;

    for (i = 0; i < g_stage_objects_count; i++) {
        object_draw(g_stage_objects[i]);
    }
    D_0092F0F0 = g_stage_objects_count;
    g_stage_objects_count = 0;
}

/* draw an object: each part in use, then the object itself */
void object_draw(SOBJ *w)
{
    float f100;
    float f96;
    int l92;
    SMOT *m;
    QUAD *q;
    TCUT tc;
    TSIZE ts;
    int l64;
    int l60;
    float v[12];
    short x;
    short y;
    int l20;
    int l16;
    int l12;
    int l8;
    int l4;
    int i;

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
void stage_hold(int m)
{
    switch (m) {
    case 1:
        g_stage_flags &= 0xFFFD;
        break;
    case 0:
        g_stage_flags |= 2;
        break;
    }
    g_stage_flags |= 1;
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
void stage_shake_start(int k)
{
    g_stage_flags |= 20;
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
    if (g_stage_flags & 4) {
        if (g_stage_state.b10 >= g_stage_state.b9) {
            g_stage_state.b10 = 0;
            g_stage_state.w12 = -g_stage_state.w12;
            g_stage_state.w14 = -g_stage_state.w14;
            if (g_view_top_as2 >= g_stage.h + -512) {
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
            g_stage_flags &= 0xFFFB;
            g_stage_state.b6 = 0;
        }
    } else {
        g_stage_state.dx = 0;
        g_stage_state.dy = 0;
        g_stage_state.b6 = 0;
    }
    g_stage_flags &= 0xFFEF;
    return;
}

extern STAGE D_0092EF70;

/* block k of the stage's data: a table of offsets at its start */
void *stage_block(unsigned char k)
{
    unsigned char *b;
    unsigned char *p;
    unsigned short off;
    short s0;

    b = D_0092EF70.data;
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
    int l8;
    int l4;
    int l0;

    if (g_stage_loaded < 9) {
        p = stage_block(2);
        g_stage.w = *p++;
        g_stage.h = *p++;
    } else {
        g_stage.w = 1536;
        g_stage.h = 704;
    }
    if (g_stage.w <= 0) {
        g_stage.w = 1526;
    }
    if (g_stage.h <= 0) {
        g_stage.h = 704;
    }
    g_stage.hw = g_stage.w / 2;
    g_stage.hh = g_stage.h / 2;
    D_0092F108.x = g_stage.w / 2;
    D_0092F108.y = g_stage.h + -240;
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
    unsigned int *p;
    unsigned int c2;
    unsigned int c1;
    unsigned int c0;

    if (g_stage_loaded < 9) {
        p = stage_block(3);
        c0 = *p++;
        c1 = *p++;
        c2 = *p++;
        njSetBackColor(c0, c1, c2);
    } else {
        njSetBackColor(0, 0, 0);
    }
    return 0;
}

/* the stage's fog */
int stage_fog_load(void)
{
    unsigned char *p;
    unsigned short *q;
    unsigned int v;

    if (g_stage_loaded < 9) {
        p = stage_block(3);
        q = (unsigned short *)(p += 12);
        g_fog = *q++;
        v = *q;
        D_009B4534 = ((v >> 8) & 255) / 100.0f;
        D_009B4538 = v;
    } else {
        switch (g_stage_loaded - 9) {
        case 4:
            g_fog = 3;
            D_009B4534 = 0.9f;
            D_009B4538 = 125;
            break;
        case 5:
            g_fog = 1;
            D_009B4534 = 0.9f;
            D_009B4538 = 200;
            break;
        default:
            g_fog = 1;
            D_009B4534 = 0.4f;
            D_009B4538 = 200;
            break;
        }
    }
    return 0;
}

/* the stage's layers: how they scroll, how deep, their lights */
int stage_layers_load(void)
{
    unsigned short w;
    unsigned short *p;
    float *q;
    int i;
    int l4;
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

/* piece i of the stage, unpacked */
int stage_piece(PIECE *r, int i)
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
        r->w2 = *(short *)p++;
        r->w4 = *(short *)p++;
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
int stage_object(SOREC *r, int i)
{
    unsigned short w;
    unsigned short n;
    short *p;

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
int stage_color_quad(CQUAD *c, int i)
{
    unsigned short n;
    unsigned short *p;
    unsigned int *q;

    p = stage_block(9);
    n = *p++;
    if (n >= i) {
        p += i * 10;
        c->w0 = *p++;
        c->w2 = *p++;
        q = (unsigned int *)p;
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
int stage_texture_cut(TCUT *c, int i)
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
int stage_texture_size(TSIZE *z, int i)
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
int stage_floor_under(unsigned int k, SPOINT *pt, int m)
{
    unsigned short w;
    unsigned short n;
    unsigned short x[2];
    unsigned short y[2];
    int i;
    unsigned short *p;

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

extern STAGE D_0092EF64;

/* block k of the objects' motion data: a table of offsets at its start */
void *stage_motion_block(unsigned char k)
{
    unsigned char *b;
    unsigned char *p;
    unsigned short off;
    short s0;

    b = D_0092EF64.mdata;
    if (b) {
        p = b + k * 2;
        off = *(unsigned short *)p;
        p = b + off;
        return p;
    } else {
        return 0;
    }
}

float random_number(void);

/* the motion of an object's set m: one of its four, at random, skipping the empty ones */
unsigned short stage_motion_of_set(unsigned short m)
{
    unsigned short n;
    unsigned short *p;
    short k;
    int i;
    unsigned short r;

    r = 0;
    p = stage_motion_block(0);
    n = *p++;
    if (n >= m) {
        p += m * 4;
        k = random_number() * 4.0f;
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
int stage_motion_entry(unsigned short m)
{
    int l16;
    int l12;
    int l8;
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
    unsigned int id;           /* 220: state flags */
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
    int timer;                 /* 2004: frames until the wind changes */
} STORM;

extern short D_009BDB4A;            /* how far the stage moved this frame */

void njColorBlendingMode(int target, int mode);
void object_set_function(void (*func)(TASK *t), TASK *t);
void task_rewind(TASK *t);
void scene_set_name(const char *name);
unsigned short pad_read_board(int port, int which);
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
void leader_select_wait_as3(TASK *t);
void leader_select_done_as2(TASK *t);
void debug_stage_director(TASK *t);
void debug_frame_as2(void);
void debug_stage_menu(void);
short stage_load(void);
void stage_start(void);
void debug_stage_frame(TASK *t);
void camera_edges(void);
void draw_line_strip(float wd, unsigned int col, int a, float *v, float z, int n);
void music_stop(void);
void movies_free(void);
void stage_free(void);
extern unsigned int g_8C18929C[8]; /* the debug pad: 0 held, 2 repeated, 6 pressed */
extern char g_draw_with_depth;
extern float D_003D0998;            /* the 3D camera */
extern float D_003D09A0;
extern float D_003D09A8;
void fixed_font_color(unsigned int col);
void fixed_font_print(int x, ...);
int sprintf(char *s, const char *fmt, ...);
unsigned int *behind_read(char *name, int a, int b);
char behind_is_done(void);
unsigned int *unpack_lz(unsigned int *p);
void free_and_clear(unsigned int **pp);
int textures_are_loaded(void);
void texture_queue_add(NJS_TEXLIST *tl);
void njSetPaletteMode(int mode);
void njSetPaletteData(int offset, int count, void *data);
void njSetTextureInfo(NJS_TEXINFO *info, void *tex, int type, int w, int h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned int index, unsigned int attr);
void movie_add_with_tables(int data, int start, NJS_TEXLIST *tl, int slot, int count);
int sound_tables_load(const char *dir, char *name, int n);
void file_slots_clear(void);
int stage_block4_count(void);
void draw_flat(NJS_POLYGON_VTX *v, int n, int trans);
void sound_tables_free(int n);
void njReleaseTexture(NJS_TEXLIST *tl);
unsigned int *file_read(char *name);
void nuLoadTexture(NJS_TEXLIST *tl);
unsigned char g_debug_stage_flags = 0;

/* the file's variables, in the order they have in RAM (8C217E48-8C217F20) */
NJS_TEXNAME g_8C217E48[4];              /* the effects' textures */
NJS_TEXINFO g_8C217E78[4];
unsigned int *g_8C217F08[4];           /* the effects' files */
unsigned int *g_8C217F18;              /* the stage's data file */
unsigned int *g_8C217F1C;              /* the file being loaded */

extern NJS_TEXLIST g_8C12A930;

unsigned int D_0035E7C8 = 0xFFFFFFFF;    /* the debug screen's colour */

/* the lens flare: where each of its seven pieces sits on the line from the sun to the screen's
 * centre, and how big */
extern float g_8C12A944[7];
extern float g_8C12A960[7];
/* the flare's ends: 0-1 the start of its line, 2-3 where it goes, 4-5 the sun */
extern int g_8C12A97C[6];

/* how bright the flare is as the camera moves: -1 takes the mean of the two around it */
typedef struct {
    short x;
    short a;
} FLAREKEY;

extern FLAREKEY g_8C12A994[10];
extern NJS_TEXLIST D_0035E7C0;
extern float D_0035E7D0[7];
extern float D_0035E7F0[7];
extern int g_flare_kinds[6];
extern FLAREKEY g_flare_keys[10];
extern int g_stage_file;

/* the debug screen's background: a quad over the whole screen */
void debug_stage_background(void)
{
    NJS_POLYGON_VTX v[4];

    njColorBlendingMode(0, 5);
    njColorBlendingMode(1, 11);
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = 2.6499999f;
    v[0].col = D_0035E7C8;
    v[1].x = 0.0f;
    v[1].y = 480.0f;
    v[1].z = 2.6499999f;
    v[1].col = D_0035E7C8;
    v[2].x = 640.0f;
    v[2].y = 0.0f;
    v[2].z = 2.6499999f;
    v[2].col = D_0035E7C8;
    v[3].x = 640.0f;
    v[3].y = 480.0f;
    v[3].z = 2.6499999f;
    v[3].col = D_0035E7C8;
    njDrawPolygon(v, 4, 1);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}

/* keep a fighter where it is on the screen while the debug screen moves the stage */
void debug_follow_stage(FIGHTER *o)
{
    HELD *p;
    int l0;

    if (o->id & 0x8300) {
        if (g_debug_stage_flags & 4) {
            o->x -= D_009BDB4A;
            o->cam_x = o->x;
            o->base_x = o->x;
            o->last_x = o->x;
            o->motion_x = o->x;
        }
    } else if (o->id & 0x40000) {
        p = o->own_task;
        if (g_debug_stage_flags & 8) {
            o->x -= D_009BDB4A;
            o->cam_x = o->x;
            o->base_x = o->x;
            o->last_x = o->x;
            o->motion_x = o->x;
        }
    } else if (g_debug_stage_flags & 8) {
        if (!(o->b1080 & 128)) {
            p = o->own_task;
            if (p->w32) {
                o->x -= D_009BDB4A;
                o->cam_x = o->x;
                o->base_x = o->x;
                o->last_x = o->x;
                o->motion_x = o->x;
            }
        }
    }
}

#ifdef NON_MATCHING
/* 0x153830, not matching yet */
/* load the stage, a step a frame: its data, its textures and palette, the effects' textures,
 * its sounds. 1 when done */
short stage_load(void)
{
    char name[32];
    int i;
    int l28;
    unsigned int *base;
    unsigned int count;
    unsigned int entry;
    unsigned int kind;
    unsigned int off;
    unsigned int *p;
    int n;

    n = 0;
    switch (g_stage_load_step) {
    case 0:
        sprintf(name, "ST_%02X_DT.pk", g_stage_loaded);
        g_8C217F18 = behind_read(name, 254, 13200);
        g_stage_load_step++;
        break;
    case 1:
        if (behind_is_done() != 1) {
            break;
        }
        base = g_8C217F18;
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
                movie_add_with_tables((int)base, 3, &g_stage_textures, 1, 256);
                break;
            default:
                break;
            }
        }
        g_stage_load_step++;
        break;
    case 2:
        sprintf(name, "ST_%02X_GP.lz", g_stage_loaded);
        g_8C217F1C = behind_read(name, 254, 13200);
        g_stage_load_step++;
        break;
    case 3:
        if (behind_is_done() != 1) {
            break;
        }
        p = g_8C217F1C;
        g_8C217F1C = unpack_lz(p);
        free_and_clear(&p);
        g_stage_load_step++;
        break;
    case 4:
        base = g_8C217F1C;
        count = *base;
        entry = base[1];
        kind = (entry >> 24) & 255;
        off = entry & 0xFFFFFF;
        p = (unsigned int *)((unsigned char *)base + off);
        njSetPaletteMode(0);
        njSetPaletteData(768, 256, (unsigned char *)p + 16);
        for (i = 1; i < count; i++) {
            entry = (base + i)[1];
            kind = (entry >> 24) & 255;
            off = entry & 0xFFFFFF;
            g_8C2179EC[n] = (unsigned char *)base + off;
            njSetTextureInfo(&g_8C217A0C[n], g_8C2179EC[n], 0, 0, 0);
            njSetTextureName(&D_0092F2B0[n], &g_8C217A0C[n], i + 32, 0x40800000);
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
        free_and_clear(&g_8C217F1C);
        g_stage_load_step++;
        break;
    case 6:
        sprintf(name, "ST_EFF_GP.lz");
        g_8C217F1C = behind_read(name, 254, 13200);
        g_stage_load_step++;
        break;
    case 7:
        if (behind_is_done() != 1) {
            break;
        }
        p = g_8C217F1C;
        g_8C217F1C = unpack_lz(p);
        free_and_clear(&p);
        g_stage_load_step++;
        break;
    case 8:
        base = g_8C217F1C;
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
        free_and_clear(&g_8C217F1C);
        g_stage_load_step++;
        break;
    case 10:
        sprintf(name, "ST%02x_SE", g_stage_loaded);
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
#endif


/* the lens flare's task */
/* the lens flare's task */
void lens_flare_task(TASK *t)
{
    int i;
    int x0;
    int y0;
    int px;
    int py;
    int dx;
    int dy;
    int cx;
    int cy;
    VTX v[4];
    VTX *vp;
    int tex[7] = { 0, 0, 0, 3, 0, 1, 2 };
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
    unsigned int col;

    z = 11.8000002f;
    if (g_stage_flags & 2) {
        return;
    }
    x0 = g_flare_kinds[4];
    y0 = g_flare_kinds[5];
    px = (float)(g_flare_kinds[2] - g_flare_kinds[0]) * (camera_ptr.x0 / 896.0f) + (camera_ptr.x0 + g_flare_kinds[0]);
    py = (float)(g_flare_kinds[3] - g_flare_kinds[1]) * (camera_ptr.x0 / 896.0f) + (camera_ptr.y0 + g_flare_kinds[1]);
    for (i = 1; i < 10; i++) {
        if (camera_ptr.x <= g_flare_keys[i].x) {
            f = (float)(camera_ptr.x - g_flare_keys[i - 1].x) /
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
    njSetTexture(&D_0035E7C0);
    njTextureFilterMode(8192);
    u0 = 0.0f;
    u1 = 1.0f;
    v0 = 0.0f;
    v1 = 1.0f;
    for (i = 0; i < 7; i++) {
        cx = x0 + D_0035E7D0[i] * dx;
        cy = y0 + D_0035E7D0[i] * dy;
        z += 0.01f;
        w = D_0035E7F0[i] * uv[tex[i]][2];
        h = D_0035E7F0[i] * uv[tex[i]][3];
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
        v[0].x -= camera_ptr.x0 + 320;
        v[0].y -= camera_ptr.y0 + 240;
        v[1].x -= camera_ptr.x0 + 320;
        v[1].y -= camera_ptr.y0 + 240;
        v[2].x -= camera_ptr.x0 + 320;
        v[2].y -= camera_ptr.y0 + 240;
        v[3].x -= camera_ptr.x0 + 320;
        v[3].y -= camera_ptr.y0 + 240;
        stage_quad_add(v, 0, g_stage_file, tex[i]);
    }
}

/* the snowstorm's task: a wind that changes now and then, and flakes of three sizes */
void snowstorm_task(TASK *t)
{
    int i;
    STORM *w;
    FLAKE *f;

    w = t->work;
    if (g_stage_flags & 2) {
        return;
    }
    if (!w->timer--) {
        w->wind = random_number() * -10.0f;
        w->timer = random_number() * 5.0f * 60.0f;
    }
    for (i = 0; i < 100; i++) {
        f = &w->f[i];
        if (!(g_stage_flags & 32)) {
            f->y += f->dy;
            f->x += w->wind;
            if (i >= 70) {
                if (f->y >= 704.0f || f->x < 0.0f) {
                    f->y = camera_ptr.y0 + random_number() * 480.0f;
                    f->x = camera_ptr.x1 + random_number() * 160.0f;
                    if ((int)(random_number() * 5.0f) & 1) {
                        f->z = 2.6f;
                    } else {
                        f->z = 11.8000002f;
                    }
                }
            } else if (f->y >= 704.0f || f->x < 0.0f || f->x > 1536.0f) {
                f->y = camera_ptr.y0;
                f->x = random_number() * 1536.0f;
                if ((int)(random_number() * 5.0f) & 1) {
                    f->z = 2.6f;
                } else {
                    f->z = 11.8000002f;
                }
            }
        }
    }
    snow_add(w, 2.6f, 11.8f);
}

/* scatter the snowstorm's flakes */
void snowstorm_scatter(STORM *w)
{
    int i;
    FLAKE *f;

    w->wind = 0.0f;
    w->timer = 180;
    for (i = 0; i < 100; i++) {
        f = &w->f[i];
        f->y = random_number() * 704.0f;
        f->x = random_number() * 1536.0f;
        if ((int)(random_number() * 5.0f) & 1) {
            f->z = 2.6f;
        } else {
            f->z = 11.8000002f;
        }
        f->dy = random_number() * 2.0f + 0.5f;
        f->b16 = random_number() * 3.0f;
    }
}
