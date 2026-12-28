/* fdebug.c - the fighters' debug drawing: their boxes, their place and where they face, and
 * the frames of their parts.
 * From kofxi-atomiswave's src/game/fdebug.c, the same game on another board. */
#include "game/kofxi.h"
#include "game/lib.h"

/* a colour and how it changes (motion.c's COLOR) */
typedef struct {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    unsigned char b4;
    unsigned char b5;
    short w6;
    short w8;
    short w10;
    short w12;
    short w14;
} COLOR;

/* a part of a fighter (40 bytes) */
typedef struct {
    int l0;
    char unk4[4];
    unsigned short w8;
    short w10;
    short w12;                  /* 12: x */
    short w14;                  /* 14: y */
    unsigned char b16;
    unsigned char b17;          /* 17: in use */
    unsigned char b18;
    unsigned char b19;
    unsigned char b20;
    unsigned char b21;
    unsigned char b22;          /* 22: columns */
    unsigned char b23;          /* 23: rows */
    COLOR c24;
} PART;

/* a box of the fighter's body (10 bytes) */
typedef struct {
    short w0;                   /* 0: x */
    short w2;                   /* 2: y */
    unsigned char b4;           /* 4: the kind */
    unsigned char b5;
    unsigned char b6;
    unsigned char b7;           /* 7: half the width */
    unsigned char b8;           /* 8: half the height */
    char b9;
} HIT;

/* what this file reads of a fighter */
typedef struct {
    short x;                    /* 0: x */
    short y;                    /* 2: y */
    char unk4[60];
    int push_x;                /* 64: pushed in x */
    int push_y;                /* 68: in y */
    char unk72[68];
    unsigned char flips;        /* 140: flips */
    char unk141[3];
    float scale_x;              /* 144: scale x */
    float scale_y;              /* 148: scale y */
    char unk152[68];
    unsigned int id;           /* 220: the player */
    char unk224[10];
    unsigned short chr;         /* 234: the character */
    unsigned short action;      /* 236 */
    unsigned short last_action; /* 238 */
    char unk240[276];
    unsigned char doing;        /* 516 */
    char unk517[111];
    unsigned short w628;        /* 628: the action */
    char unk630[15];
    unsigned char b645;         /* 645: the boxes in use */
    char unk646[22];
    PART part[3];               /* 668 */
    HIT h[7];                   /* 788 */
} OBJ;

/* a coloured point */
typedef struct {
    float x;
    float y;
    float z;
    unsigned int col;
} PVTX;

/* the camera (stage.c) */
typedef struct {
    short x;
    short y;
    float zoom;
    char unk8[4];
    short y0;
    short y1;
    short x0;
    short x1;
} CAMERA;
extern CAMERA camera_ptr;

/* a value shown next to a fighter */
typedef struct {
    unsigned int col;
    char name[16];
    unsigned char size;         /* 20: hex digits */
    char pad21[3];
    unsigned int val;          /* 24 */
} WATCH;

/* something queued to be drawn (28 bytes) */
typedef struct {
    int l0;
    int l4;
    int l8;
    int l12;
    int l16;
    unsigned short w20;
    short w22;
    unsigned char b24;          /* 24: the kind */
    unsigned char b25;
    char pad26[2];
} QUEUED;
extern int g_file_slots;

void debug_print_names(int x, int y, WATCH *w, int n);
void njPrintColor(unsigned int c);
void njPrint(int loc, const char *fmt, ...);
int file_slots_status(int a, int b);
void file_load(void *a, int *b, int *c);
void njSetPaletteMode(int m);
void njSetPaletteData(int a, int n, int d);
void free_and_clear(int *p);
void file_slots_clear(void);
int fixed_font_load(void);
void syMemSet(void *d, int v, int n);
void syFree(void *p);
unsigned char texture_queue_run(void);
void menu_screen_picture_draw(void);
void character_pixels_free(short n);
unsigned int njCalcTexture(int f);
void njSetTexture(void *tl);
void njSetTextureNum(unsigned int n);
int nuLoadTextureReq(void *tl);
void nuReLoadTextureNum(unsigned int n, int a, int b, int c);
void njReLoadTexturePartNum(unsigned int n, int a, int b, int c);
double frame_time_ms(void);
void njReadTexturePartNum(unsigned int n, int a, int b, int c);
void halt();

/* a part of a texture to read back */
typedef struct {
    void *l0;                   /* 0: its texture list */
    unsigned int l4;           /* 4: which texture */
    int l8;
    int l12;
    int l16;
} PEND;

/* Ninja's NJS_TEXNAME and NJS_TEXLIST */
typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;
typedef struct {
    void *textures;
    unsigned int nbTexture;
} NJS_TEXLIST;

/* where a sprite's pixels come from (fdraw.c's SPRSRC) */
typedef struct {
    unsigned char **l0;
    NJS_TEXLIST *l4;
    int l8;
    unsigned int l12;
    int l16;
    int l20;
    unsigned int col[4];
    unsigned int ocol[4];
    short w56;
    short w58;
    unsigned char b60;
    unsigned char b61;
    char unk62[2];
} SPRSRC;

/* something with textures of its own */
typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    int l20;                   /* 20: its colour */
    int l24;
} CORNER;
typedef struct {
    float x;
    float y;
    float z;
    int col;
} FLATPT;
typedef struct {
    int l0;
    NJS_TEXLIST *l4;
    CORNER v[4];                /* 8 */
    int l120;                  /* 120: sharp pixels if 0 */
    int l124;
    short w128;                 /* 128: the texture it uses */
    char unk130[9];
    unsigned char b139;         /* 139: the kind */
    char unk140;
    unsigned char b141;         /* 141: tiles across */
    unsigned char b142;         /* 142: tiles down */
    char unk143[3];
    unsigned short w146;        /* 146: a tile's width */
    unsigned short w148;        /* 148: a tile's height */
} TEXUSER;
void njExecuteFade();
void njFadeEnable(void);
void njFadeDisable(void);
void njTextureFilterMode(int m);
extern unsigned char g_fade_flags;
extern float g_fade_level;
extern int g_view_left_as2;
extern int g_view_top_as2;
typedef struct { float x; float y; float z; } NJS_POINT3;
typedef struct { float x; float y; } NJS_POINT2;
void njDrawTexture3DHEx(CORNER *v, int n, int a);
void njDrawTextureHEx(CORNER *v, int n, int a);
void njDrawLineExStart();
void njDrawLineExEnd(void);
void njDrawLine3DExSetList(NJS_POINT3 *p, int n);
void njDrawLine3DExSetStrip(NJS_POINT3 *p, int n);
void njDrawLine2DExSetList();
void njDrawLine2DExSetStrip();
void njDrawPolygon3DEx(PVTX *v, int n, int a);
void circle_add();
void draw_round_shape(TEXUSER *p);
void draw_tiled_shape(TEXUSER *p);
void draw_textured(CORNER *v, int n, int a, int b);
#define njAbs(n) ((float)game_fabsf((float)(n)))
typedef struct {
    TEXUSER *l0;
    short w4;
    char pad6[2];
} TEXENT;

unsigned char g_draw_with_depth = 0;                /* draw with depth */
extern int g_debug_palette;
int g_texture_queue_at = -1;               /* the second texture queue's place */

extern unsigned int g_debug_bits[];  /* drawing flags */
extern unsigned int g_8C12ABEC[];  /* the colour of each kind of box */
float depth_front(void);
void draw_line_strip(float w, unsigned int col, int a, float *pts, float z, int n);
void draw_lines(float w, unsigned int col, int a, float *pts, float z, int n);
void draw_flat(PVTX *v, int n, int a);

/* the file's variables, in the order they have in RAM (8C25B250-8C27CA80) */
unsigned short g_texture_reads_count;
TEXENT g_texture_users[256];
unsigned short g_texture_users_count;
unsigned short g_texture_queue_count;              /* how many are queued */
unsigned short g_texture_queue2_count;
QUEUED g_8C25BA5C[4096];
PEND g_8C277A5C[1024];
unsigned short D_01D11518;              /* how many were queued last frame */
unsigned short D_01D11510;
QUEUED g_8C27CA60[1];                   /* the second queue */
unsigned int g_8C27CA7C;               /* texture memory in use */

void njDrawPolygon2DExSetData(void *v, int n);

#ifdef NON_MATCHING
/* 0x303610, not matching yet */
int debug_palette_load(void *a)
{
    if (file_slots_status(0, 0) == -1) {
        file_load(a, &g_file_slots, &g_debug_palette);
    }
    if (file_slots_status(0, 0) != -2) {
        if (g_debug_palette) {
            njSetPaletteMode(0);
            njSetPaletteData(608, 160, g_debug_palette);
            free_and_clear(&g_debug_palette);
            file_slots_clear();
            return 1;
        } else {
            file_slots_clear();
            return -1;
        }
    }
    return 0;
}
#endif

void texture_queue_mark(void)
{
    D_01D11518 = g_texture_queue_count;
    D_01D11510 = g_texture_queue2_count;
}

int fixed_font_load_ok(void)
{
    if (fixed_font_load() < 0) {
        return -1;
    }
    return 0;
}

int textures_are_loaded(void)
{
    if (g_texture_queue_at == -1) {
        return 1;
    }
    return 0;
}

#ifdef NON_MATCHING
/* 0x3036C0, not matching yet */
/* empty the queue */
void texture_queue_clear(void)
{
    char i;
    QUEUED *q;

    g_texture_queue_count = 0;
    g_texture_queue2_count = 0;
    g_texture_queue_at = -1;
    for (i = 0; i < 4096; i++) {
        q = &g_8C25BA5C[i];
        q->w22 = 255;
    }
}
#endif

#ifdef NON_MATCHING
/* 0x3036D0, not matching yet */
/* queue something of kind 0 */
int texture_queue_add(int a)
{
    int n;

    n = g_texture_queue_count;
    if (n == 4096) {
        return -1;
    }
    g_8C25BA5C[n].l0 = a;
    g_8C25BA5C[n].b24 = 0;
    g_8C25BA5C[n].w20 = 0;
    g_8C25BA5C[n].l4 = 0;
    g_8C25BA5C[n].l12 = 0;
    g_8C25BA5C[n].l16 = 0;
    g_8C25BA5C[n].l8 = 0;
    g_texture_queue_count++;
    return 0;
}
#endif

#ifdef NON_MATCHING
/* 0x20A3A0, not matching yet */
/* do what is queued, loading textures while there is time left in the frame; returns 1 once
 * the queue is empty */
unsigned char texture_queue_run(void)
{
    int i;
    int j;
    int n;
    void **p;
    int l16;
    int kind;
    int done;
    unsigned short t;
    short w4;
    unsigned int mem;

    n = g_texture_queue_count;
    if (g_texture_queue_at == -1) {
        g_texture_queue_at = 0;
    }
    for (i = g_texture_queue_at; i < n; i++) {
        done = 1;
        switch (kind = g_8C25BA5C[i].b24 & 15) {
        case 0:
            done = 0;
            mem = njCalcTexture(0);
            njSetTexture((void *)g_8C25BA5C[i].l0);
            while ((t = frame_time_ms()) < 13) {
                done = nuLoadTextureReq((void *)g_8C25BA5C[i].l0);
                if (done == -1) {
                    done = nuLoadTextureReq((void *)g_8C25BA5C[i].l0);
                }
                if (done == 1) {
                    break;
                }
                if (mem == g_8C27CA7C) {
                    break;
                }
            }
            g_8C27CA7C = mem;
            break;
        case 1:
            njSetTexture((void *)g_8C25BA5C[i].l0);
            njSetTextureNum(0);
            nuReLoadTextureNum(g_8C25BA5C[i].w20, g_8C25BA5C[i].l4, g_8C25BA5C[i].l12, g_8C25BA5C[i].l16);
            break;
        case 2:
            njSetTexture((void *)g_8C25BA5C[i].l0);
            njSetTextureNum(0);
            njReLoadTexturePartNum(g_8C25BA5C[i].w20, g_8C25BA5C[i].l4, g_8C25BA5C[i].l12, g_8C25BA5C[i].l16);
            break;
        }
        if (!done) {
            break;
        }
        if (g_8C25BA5C[i].b24 & 16) {
            p = (void **)g_8C25BA5C[i].l8;
            for (j = 0; j < g_8C25BA5C[i].b25; j++) {
                if (*p) {
                    syFree(*p);
                    *p = 0;
                }
                p++;
            }
        }
        if (g_8C25BA5C[i].b24 & 32) {
            character_pixels_free(g_8C25BA5C[i].w22);
        }
    }
    if (i >= n) {
        g_texture_queue_at = -1;
        g_texture_queue_count = 0;
        return 1;
    } else {
        g_texture_queue_at = i;
        return 0;
    }
}
#endif

extern void menu_quad_add(int, int, int, int, int, int, int, int, int, int, int, int);
/* the same for the second queue, once the first is empty */
void menu_screen_picture_draw(void)
{
    menu_quad_add(0, -0x10, -0x57C3, 0x280, 0x1E0, 0, 0, 0x280, 0x1E0, 0xFF, 0, 0x10);
}

#ifdef NON_MATCHING
/* 0x3036E0, not matching yet */
void texture_reads_clear(void)
{
    unsigned char i;
    PEND *p;

    g_texture_reads_count = 0;
    p = g_8C277A5C;
    for (i = 0; i < 1024; i++) {
        p->l0 = 0;
        p->l4 = 0;
        p->l16 = 0;
        p->l8 = 0;
        p->l12 = 0;
    }
}
#endif

void texture_reads_forget(void)
{
    g_texture_reads_count = 0;
}

/* set up where a sprite's pixels come from */
void sprite_source_clear(SPRSRC *x)
{
    int i;

    *&x->b60 = 0;
    x->l20 = 0;
    x->w56 = 0;
    x->w58 = 0;
    x->l16 = 0;
    x->b61 = 1;
    x->l8 = 8192;
    x->l12 = 1;
    x->l0 = 0;
    x->l4 = 0;
    for (i = 0; i < 4; i++) {
        x->col[i] = 0xFFFFFF;
        x->ocol[i] = 0;
    }
}

void texture_users_clear(void)
{
    int i;
    TEXENT *p;

    p = g_texture_users;
    for (i = 0; i < 256; i++) {
        p->l0 = 0;
        p->w4 = 0;
        p++;
    }
    g_texture_users_count = 0;
}

int texture_user_add(TEXUSER *x, short b)
{
    if (g_texture_users_count < 256) {
        if (x->l4->nbTexture > x->w128) {
            g_texture_users[g_texture_users_count].l0 = x;
            g_texture_users[g_texture_users_count].w4 = b;
            g_texture_users_count++;
            return 1;
        }
    }
    return 0;
}

/* draw everything that was put down this frame */
void draw_frame(void)
{
    int i;
    int j;
    int unused;
    PVTX pt[4];
    TEXUSER *p;

    if (g_fade_flags & 2) {
        njExecuteFade(g_fade_level);
        njFadeEnable();
    }
    for (i = 0; i < g_texture_users_count; i++) {
        p = g_texture_users[i].l0;
        if (p == 0) {
            continue;
        }
        switch (p->b139) {
        case 0:
            if (p->l120 == 0) {
                njTextureFilterMode(0);
            } else {
                njTextureFilterMode(0x2000);
            }
            njSetTexture(p->l4);
            njSetTextureNum(p->w128);
            draw_textured(p->v, 4, p->l124, 0);
            break;
        case 1:
            for (j = 0; j < 4; j++) {
                pt[j].x = p->v[j].x;
                pt[j].y = p->v[j].y;
                pt[j].z = p->v[j].z;
                pt[j].col = p->v[j].l20;
            }
            draw_flat(pt, 4, p->l124);
            break;
        case 2:
            draw_round_shape(p);
            break;
        case 3:
            draw_tiled_shape(p);
            break;
        }
    }
    if (g_fade_flags & 2) {
        njFadeDisable();
    }
}

/* a round one */
void draw_round_shape(TEXUSER *p)
{
    float x;
    float y;

    x = p->v[0].x - (float)(short)g_view_left_as2;
    y = p->v[0].y - (float)(short)g_view_top_as2;
    circle_add(p->v[0].l20, 1.0f, x, y, p->v[0].z, njAbs(p->v[0].x - p->v[2].x) / 2.0f, 56);
}

/* one made of tiles: the same four corners, moved along */
void draw_tiled_shape(TEXUSER *p)
{
    int unused;
    CORNER v[4];
    int unused2;
    int col;
    int row;
    int w;
    int h;
    int tex;
    float z;

    z = 0.0f;
    tex = p->w128;
    v[0].x = p->v[0].x;
    v[0].y = p->v[0].y;
    v[0].z = p->v[0].z;
    v[1].x = p->v[1].x;
    v[1].y = p->v[1].y;
    v[1].z = p->v[1].z;
    v[2].x = p->v[2].x;
    v[2].y = p->v[2].y;
    v[2].z = p->v[2].z;
    v[3].x = p->v[3].x;
    v[3].y = p->v[3].y;
    v[3].z = p->v[3].z;
    w = p->w146;
    h = p->w148;
    for (row = 0; row < p->b142; row++) {
        for (col = 0; col < p->b141; col++) {
            njSetTextureNum(tex);
            p->v[0].x = v[0].x + (float)(w * col);
            p->v[0].y = v[0].y + (float)(h * row);
            p->v[0].z = v[0].z + z;
            p->v[1].x = v[1].x + (float)(w * col);
            p->v[1].y = v[1].y + (float)(h * row);
            p->v[1].z = v[1].z + z;
            p->v[2].x = v[2].x + (float)(w * col);
            p->v[2].y = v[2].y + (float)(h * row);
            p->v[2].z = v[2].z + z;
            p->v[3].x = v[3].x + (float)(w * col);
            p->v[3].y = v[3].y + (float)(h * row);
            p->v[3].z = v[3].z + z;
            draw_textured(p->v, 4, p->l124, 0);
            z += 9.99999975e-05f;
            tex++;
        }
    }
    return;
}

/* a textured shape, from the stage's coordinates to the screen's */
extern void func_0019F450(CORNER *v, int n, int a);
extern void func_0019F3E0(CORNER *v, int n, int a);
void draw_textured(CORNER *v, int n, int a, int b) {
    int cy;
    int cx;
    int i;
    CORNER buf[4];
    CORNER *q;

    q = buf;
    if (g_draw_with_depth) {
        for (i = 0; i < n; i++) {
cx = (short)g_view_left_as2;
q->x = v->x - cx;
cy = (short)g_view_top_as2;
q->y = 480.0f - (v->y - cy);
            q->z = v->z;
            q->u = v->u;
            q->v = v->v;
            q->l20 = v->l20;
            q->l24 = v->l24;
            v++;
            q++;
        }
        func_0019F450(buf, n, a);
    } else {
        for (i = 0; i < n; i++) {
            q->x = v->x - (float)(short)g_view_left_as2;
            q->y = v->y - (float)(short)g_view_top_as2;
            q->z = v->z;
            q->u = v->u;
            q->v = v->v;
            q->l20 = v->l20;
            q->l24 = v->l24;
            v++;
            q++;
        }
        func_0019F3E0(buf, n, a);
    }
    return;
}

/* The compiler gives the registers another order once the file has used a double. */
#ifdef __MWERKS__
static int double_seen(double x)
{
    return x < 0;
}
#endif

/* loose lines */
void draw_lines(float w, unsigned int col, int a, float *pts, float z, int n)
{
    NJS_POINT3 p3[16];
    NJS_POINT2 p2[16];
    NJS_POINT2 *p;
    int i;
    njDrawLineExStart(w, col, a);
    if (g_draw_with_depth) {
        p = (NJS_POINT2 *)pts;
        for (i = 0; i < n; i++) {
            p3[i].x = p->x - ((float)((short)g_view_left_as2));
            p3[i].y = 480.0f - (p->y - ((float)((short)g_view_top_as2)));
            p3[i].z = z;
            p++;
        }

        njDrawLine3DExSetList(p3, n);
    } else {
        p = (NJS_POINT2 *)pts;
        for (i = 0; i < n; i++) {
            p2[i].x = p->x - ((float)((short)g_view_left_as2));
            p2[i].y = p->y - ((float)((short)g_view_top_as2));
            p++;
        }

        njDrawLine2DExSetList(p2, z, n);
    }
    njDrawLineExEnd();
}

/* a line through all of them */
void draw_line_strip(float w, unsigned int col, int a, float *pts, float z, int n)
{
    NJS_POINT3 p3[16];
    NJS_POINT2 p2[16];
    NJS_POINT2 *p;
    int i;
    njDrawLineExStart(w, col, a);
    if (g_draw_with_depth) {
        p = (NJS_POINT2 *)pts;
        for (i = 0; i < n; i++) {
            p3[i].x = p->x - ((float)((short)g_view_left_as2));
            p3[i].y = 480.0f - (p->y - ((float)((short)g_view_top_as2)));
            p3[i].z = z;
            p++;
        }

        njDrawLine3DExSetStrip(p3, n);
    } else {
        p = (NJS_POINT2 *)pts;
        for (i = 0; i < n; i++) {
            p2[i].x = p->x - ((float)((short)g_view_left_as2));
            p2[i].y = p->y - ((float)((short)g_view_top_as2));
            p++;
        }

        njDrawLine2DExSetStrip(p2, z, n);
    }
    njDrawLineExEnd();
}

/* a flat shape */
void draw_flat(PVTX *v, int n, int a)
{
    PVTX *p;
    PVTX buf[56];
    int i;

    if (g_draw_with_depth) {
        p = v;
        for (i = 0; i < n; i++) {
            buf[i].x = p->x - (float)(short)g_view_left_as2;
            buf[i].y = 480.0f - (p->y - (float)(short)g_view_top_as2);
            buf[i].z = p->z;
            buf[i].col = p->col;
            p++;
        }
        njDrawPolygon3DEx(buf, n, a);
    } else {
        p = v;
        for (i = 0; i < n; i++) {
            buf[i].x = p->x - (float)(short)g_view_left_as2;
            buf[i].y = p->y - (float)(short)g_view_top_as2;
            buf[i].z = p->z;
            buf[i].col = p->col;
            p++;
        }
        njDrawPolygon2DExSetData(buf, n);
    }
}

int sprite_source_set(SPRSRC *x, NJS_TEXLIST *tl, unsigned char **src)
{
    sprite_source_clear(x);
    x->l4 = tl;
    x->l0 = src;
    return 0;
}

/* one colour for its four corners */
void sprite_source_color(SPRSRC *x, unsigned int col, unsigned int ocol)
{
    int i;

    for (i = 0; i < 4; i++) {
        x->col[i] = col;
        x->ocol[i] = ocol;
    }
}

unsigned char **character_data(short n);
extern NJS_TEXLIST g_common_textures;
extern NJS_TEXLIST g_effect_textures;
#define SRC_CASES_A \
    case 0x100: case 0x200: case 0x400: case 0x800: case 0x1000: case 0x2000: case 0x8000: \
    case 0x200000: case 0x400000: case 0x800000: case 0x1000000: case 0x80000: case 0x100000
#define SRC_CASES_B \
    case 0x10000: case 0x20000: case 0x40000

/* the same from another source, checking that it is one of that kind */
int sprite_source_copy(unsigned int kind, short n, SPRSRC *x, SPRSRC *src)
{
    int i;
    unsigned int k;
    unsigned char **r;

    k = kind & 0xFFFFFF00;
    x->l0 = src->l0;
    x->l4 = src->l4;
    switch (k) {
    case 0x100: case 0x200:
        x->l8 = 0x2000;
        break;
    case 0x400: case 0x800: case 0x200000: case 0x400000:
        x->l8 = 0x2000;
        break;
    case 0x1000: case 0x2000: case 0x800000: case 0x1000000:
        x->l8 = 0x2000;
        break;
    case 0x4000:
        x->l8 = 0x2000;
        break;
    case 0x8000: case 0x10000: case 0x20000: case 0x40000:
        x->l8 = 0x2000;
        break;
    case 0x80000:
        x->l8 = 0x2000;
        break;
    case 0x100000:
        x->l8 = 0x2000;
        break;
    default:
        halt();
        break;
    }
    x->l12 = src->l12;
    for (i = 0; i < 4; i++) {
        x->col[i] = src->col[i];
        x->ocol[i] = src->ocol[i];
    }
    x->l16 = src->l16;
    x->w56 = src->w56;
    x->w58 = src->w58;
    x->b60 = src->b60;
    x->b61 = src->b61;
    switch (k) {
    SRC_CASES_A:
        if (x->l4 != &g_common_textures) {
            halt();
        }
        break;
    SRC_CASES_B:
        if (x->l4 != &g_effect_textures) {
            halt();
        }
        break;
    case 0x4000:
        break;
    default:
        halt();
        break;
    }
    switch (k) {
    SRC_CASES_A:
        r = character_data(n);
        if (x->l0 != r) {
            halt();
        }
        break;
    SRC_CASES_B:
        if (x->l0 != 0) {
            halt();
        }
        break;
    case 0x4000:
        break;
    default:
        halt();
        break;
    }
    x->l20 = 0xA5A5F00F;
    return 0;
}

/* a piece of a picture: where it is, what part of its texture it shows, and how it is turned */
typedef struct {
    unsigned short tex;         /* 0 */
    short x;                    /* 2 */
    short y;                    /* 4 */
    float z;                    /* 8 */
    unsigned short u;           /* 12: where it starts in the texture */
    unsigned short v;
    unsigned short w;           /* 16: its size */
    unsigned short h;
    unsigned char flip;         /* 20 */
    float sx;                   /* 24: its scale */
    float sy;
    unsigned short tw;          /* 32: the texture's size */
    unsigned short th;
    unsigned int col[4];       /* 36 */
    unsigned int ocol[4];      /* 52 */
    NJS_POINT3 centre;          /* 68: what it turns around */
    int ax;                    /* 80: how it is turned */
    int ay;
    int az;
    int filter;                /* 92 */
} PIECE;
void point_turn(NJS_POINT3 *c, NJS_POINT3 *p, int *ang, NJS_POINT3 *out);
