/* fdebug.c - the fighters' debug drawing: their boxes, their place and where they face, and
 * the frames of their parts.
 * @base 8C090758 */
#include "kofxi.h"
#include <mathf.h>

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
    long l0;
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
    long push_x;                /* 64: pushed in x */
    long push_y;                /* 68: in y */
    char unk72[68];
    unsigned char flips;        /* 140: flips */
    char unk141[3];
    float scale_x;              /* 144: scale x */
    float scale_y;              /* 148: scale y */
    char unk152[68];
    unsigned long id;           /* 220: the player */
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
    unsigned long col;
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
extern CAMERA g_camera;

/* a value shown next to a fighter */
typedef struct {
    unsigned long col;
    char name[16];
    unsigned char size;         /* 20: hex digits */
    char pad21[3];
    unsigned long val;          /* 24 */
} WATCH;

/* something queued to be drawn (28 bytes) */
typedef struct {
    long l0;
    long l4;
    long l8;
    long l12;
    long l16;
    unsigned short w20;
    short w22;
    unsigned char b24;          /* 24: the kind */
    unsigned char b25;
    char pad26[2];
} QUEUED;
extern long g_file_slots;

void debug_print_names(long x, long y, WATCH *w, long n);
void njPrintColor(unsigned long c);
void njPrint(long loc, const char *fmt, ...);
char file_slots_status(long a, long b);
void file_load(void *a, long *b, long *c);
void njSetPaletteMode(long m);
void njSetPaletteData(long a, long n, long d);
void free_and_clear(long *p);
void file_slots_clear(void);
long fixed_font_load(void);
void syMemSet(void *d, long v, long n);
void syFree(void *p);
unsigned char texture_queue_run(void);
void texture_queue2_run(void);
void character_pixels_free(short n);
unsigned long njCalcTexture(long f);
void njSetTexture(void *tl);
void njSetTextureNum(unsigned long n);
long nuLoadTextureReq(void *tl);
void nuReLoadTextureNum(unsigned long n, long a, long b, long c);
void njReLoadTexturePartNum(unsigned long n, long a, long b, long c);
float frame_time_ms(void);
void njReadTexturePartNum(unsigned long n, long a, long b, long c);
void halt();

/* a part of a texture to read back */
typedef struct {
    void *l0;                   /* 0: its texture list */
    unsigned long l4;           /* 4: which texture */
    long l8;
    long l12;
    long l16;
} PEND;

/* Ninja's NJS_TEXNAME and NJS_TEXLIST */
typedef struct {
    void *filename;
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;
typedef struct {
    void *textures;
    unsigned long nbTexture;
} NJS_TEXLIST;

/* where a sprite's pixels come from (fdraw.c's SPRSRC) */
typedef struct {
    unsigned char **l0;
    NJS_TEXLIST *l4;
    long l8;
    unsigned long l12;
    long l16;
    long l20;
    unsigned long col[4];
    unsigned long ocol[4];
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
    long l20;                   /* 20: its colour */
    long l24;
} CORNER;
typedef struct {
    float x;
    float y;
    float z;
    long col;
} FLATPT;
typedef struct {
    long l0;
    NJS_TEXLIST *l4;
    CORNER v[4];                /* 8 */
    long l120;                  /* 120: sharp pixels if 0 */
    long l124;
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
void njExecuteFade(float f);
void njFadeEnable(void);
void njFadeDisable(void);
void njTextureFilterMode(long m);
extern unsigned char g_fade_flags;
extern float g_fade_level;
extern short g_view_left;
extern short g_view_top;
typedef struct { float x; float y; float z; } NJS_POINT3;
typedef struct { float x; float y; } NJS_POINT2;
void njDrawTexture3DHEx(CORNER *v, long n, long a);
void njDrawTextureHEx(CORNER *v, long n, long a);
void njDrawLineExStart(float w, unsigned long col, long a);
void njDrawLineExEnd(void);
void njDrawLine3DExSetList(NJS_POINT3 *p, long n);
void njDrawLine3DExSetStrip(NJS_POINT3 *p, long n);
void njDrawLine2DExSetList(NJS_POINT2 *p, float z, long n);
void njDrawLine2DExSetStrip(NJS_POINT2 *p, float z, long n);
void njDrawPolygon3DEx(PVTX *v, long n, long a);
void draw_disc(long a, float s, float x, float y, float z, float w, long k);
void draw_round_shape(TEXUSER *p);
void draw_tiled_shape(TEXUSER *p);
void draw_textured(CORNER *v, long n, long a, long b);
#define njAbs(n) ((float)fabsf((float)(n)))
typedef struct {
    TEXUSER *l0;
    short w4;
    char pad6[2];
} TEXENT;

WATCH g_debug_state_watch[5] = {
    { 0xFFC0C0C0, "CHAR", 4, { 0 }, 0 },
    { 0xFFC0C0C0, "ACT ", 4, { 0 }, 0 },
    { 0xFFC0C0C0, "COND", 4, { 0 }, 0 },
    { 0xFFC0C0C0, "OCND", 4, { 0 }, 0 },
    { 0xFFC0C0C0, "DCND", 4, { 0 }, 0 },
};

char g_draw_with_depth = 0;                /* draw with depth */
NJS_TEXNAME g_8C12B084[1] = {       /* the debug print's font */
    { "BaseFont.pvr", 0x800000, 0 },
};
NJS_TEXLIST g_8C12B090 = { g_8C12B084, 1 };
long g_debug_palette = 0;                /* the palette being loaded */
long g_character_effects_step = 0;
long g_8C12B0A0 = 0;
long g_texture_queue_at = -1;               /* the second texture queue's place */
long g_texture_request = -1;
long g_8C12B0AC = 0;

extern unsigned long g_debug_bits[];  /* drawing flags */
extern unsigned long g_8C12ABEC[];  /* the colour of each kind of box */
float depth_front(void);
void draw_line_strip(float w, unsigned long col, long a, float *pts, float z, long n);
void draw_lines(float w, unsigned long col, long a, float *pts, float z, long n);
void draw_flat(PVTX *v, long n, long a);

/* the file's variables, in the order they have in RAM (8C25B250-8C27CA80) */
unsigned short g_texture_reads_count;
TEXENT g_texture_users[256];
unsigned short g_texture_users_count;
unsigned short g_texture_queue_count;              /* how many are queued */
unsigned short g_texture_queue2_count;
QUEUED g_texture_queue[4096];
PEND g_texture_reads[1024];
unsigned short g_8C27CA5C;              /* how many were queued last frame */
unsigned short g_8C27CA5E;
QUEUED g_texture_queue2[1];                   /* the second queue */
unsigned long g_8C27CA7C;               /* texture memory in use */

/* draw a fighter's boxes, a cross where it is and where it was pushed from, arrows for the
 * way it faces, and the frames of its parts in its player's colour */
void debug_draw_boxes(OBJ *o, float f)
{
    float pts[10];
    short x;
    short y;
    long i;
    long bx;
    long by;
    float z;
    PART *part;
    PVTX pv[5];
    unsigned long col[4] = { 0x80FF0000, 0x8000FF00, 0x80FF0000, 0x8000FF00 };
    unsigned long pl;
    short py;
    short px;
    short dx;
    short dy;

    if (g_debug_bits[0] & 2048) {
        x = o->x;
        y = o->y;
        for (i = 0; i < 4; i++) {
            if (o->b645 & (1 << i)) {
                if (o->flips & 2) {
                    bx = x + o->h[i].w0 * o->scale_x;
                } else {
                    bx = x - o->h[i].w0 * o->scale_x;
                }
                if (o->flips & 1) {
                    by = y + o->h[i].w2 * o->scale_y;
                } else {
                    by = y - o->h[i].w2 * o->scale_y;
                }
                pts[0] = bx - o->h[i].b7 * o->scale_x;
                pts[2] = bx - o->h[i].b7 * o->scale_x;
                pts[4] = bx + o->h[i].b7 * o->scale_x;
                pts[6] = bx + o->h[i].b7 * o->scale_x;
                pts[8] = bx - o->h[i].b7 * o->scale_x;
                pts[1] = by - o->h[i].b8 * o->scale_y;
                pts[3] = by + o->h[i].b8 * o->scale_y;
                pts[5] = by + o->h[i].b8 * o->scale_y;
                pts[7] = by - o->h[i].b8 * o->scale_y;
                pts[9] = by - o->h[i].b8 * o->scale_y;
                z = depth_front();
                draw_line_strip(1.0f, g_8C12ABEC[o->h[i].b4], 0, pts, z, 5);
            }
        }
        for (i = 4; i < 6; i++) {
            if (o->b645 & (1 << i)) {
                if (o->flips & 2) {
                    bx = x + o->h[i].w0 * o->scale_x;
                } else {
                    bx = x - o->h[i].w0 * o->scale_x;
                }
                if (o->flips & 1) {
                    by = y + o->h[i].w2 * o->scale_y;
                } else {
                    by = y - o->h[i].w2 * o->scale_y;
                }
                pts[0] = bx - o->h[i].b7 * o->scale_x;
                pts[2] = bx - o->h[i].b7 * o->scale_x;
                pts[4] = bx + o->h[i].b7 * o->scale_x;
                pts[6] = bx + o->h[i].b7 * o->scale_x;
                pts[8] = bx - o->h[i].b7 * o->scale_x;
                pts[1] = by - o->h[i].b8 * o->scale_y;
                pts[3] = by + o->h[i].b8 * o->scale_y;
                pts[5] = by + o->h[i].b8 * o->scale_y;
                pts[7] = by - o->h[i].b8 * o->scale_y;
                pts[9] = by - o->h[i].b8 * o->scale_y;
                z = depth_front();
                draw_line_strip(1.0f, 0xFFFF00, 0, pts, z, 5);
            }
        }
        i = 6;
        if (o->flips & 2) {
            bx = x + o->h[i].w0 * o->scale_x;
        } else {
            bx = x - o->h[i].w0 * o->scale_x;
        }
        if (o->flips & 1) {
            by = y + o->h[i].w2 * o->scale_y;
        } else {
            by = y - o->h[i].w2 * o->scale_y;
        }
        pts[0] = bx - o->h[i].b7 * o->scale_x;
        pts[2] = bx - o->h[i].b7 * o->scale_x;
        pts[4] = bx + o->h[i].b7 * o->scale_x;
        pts[6] = bx + o->h[i].b7 * o->scale_x;
        pts[8] = bx - o->h[i].b7 * o->scale_x;
        pts[1] = by - o->h[i].b8 * o->scale_y;
        pts[3] = by + o->h[i].b8 * o->scale_y;
        pts[5] = by + o->h[i].b8 * o->scale_y;
        pts[7] = by - o->h[i].b8 * o->scale_y;
        pts[9] = by - o->h[i].b8 * o->scale_y;
        z = depth_front();
        draw_line_strip(1.0f, 0xFFFFFF, 0, pts, z, 5);
    }
    if (g_debug_bits[0] & 1024) {
        if (o->push_x || o->push_y) {
            if (o->flips & 2) {
                x = o->x + o->push_x * o->scale_x;
            } else {
                x = o->x - o->push_x * o->scale_x;
            }
            if (o->flips & 1) {
                y = o->y + o->push_y * o->scale_y;
            } else {
                y = o->y - o->push_y * o->scale_y;
            }
            pts[0] = x - 8;
            pts[1] = y;
            pts[2] = x + 8;
            pts[3] = y;
            pts[4] = x;
            pts[5] = y - 8;
            pts[6] = x;
            pts[7] = y + 8;
            z = depth_front();
            draw_lines(1.0f, 0xFF00, 0, pts, z, 4);
        }
        x = o->x;
        y = o->y;
        pts[0] = x - 8;
        pts[1] = y;
        pts[2] = x + 8;
        pts[3] = y;
        pts[4] = x;
        pts[5] = y - 8;
        pts[6] = x;
        pts[7] = y + 8;
        z = depth_front();
        draw_lines(1.0f, 0xFF0000, 0, pts, z, 4);
        if (o->id & 0x01E0BF00) {
            if (o->flips & 2) {
                pts[0] = x + 8;
                pts[1] = y + 8;
                pts[2] = x + 8;
                pts[3] = y - 8;
                pts[4] = x + 16;
                pts[5] = y;
                pts[6] = pts[0];
                pts[7] = pts[1];
                z = depth_front();
                draw_line_strip(1.0f, 0xFF0000, 0, pts, z, 4);
            } else {
                pts[0] = x - 8;
                pts[1] = y + 8;
                pts[2] = x - 8;
                pts[3] = y - 8;
                pts[4] = x - 16;
                pts[5] = y;
                pts[6] = pts[0];
                pts[7] = pts[1];
                z = depth_front();
                draw_line_strip(1.0f, 0xFF0000, 0, pts, z, 4);
            }
            if (o->flips & 1) {
                pts[0] = x - 8;
                pts[1] = y + 8;
                pts[2] = x + 8;
                pts[3] = y + 8;
                pts[4] = x;
                pts[5] = y + 16;
                pts[6] = pts[0];
                pts[7] = pts[1];
                z = depth_front();
                draw_line_strip(1.0f, 0xFF0000, 0, pts, z, 4);
            } else {
                pts[0] = x - 8;
                pts[1] = y - 8;
                pts[2] = x + 8;
                pts[3] = y - 8;
                pts[4] = x;
                pts[5] = y - 16;
                pts[6] = pts[0];
                pts[7] = pts[1];
                z = depth_front();
                draw_line_strip(1.0f, 0xFF0000, 0, pts, z, 4);
            }
        }
    }
    if (g_debug_bits[1] & 2) {
        pl = (o->id & 12) >> 2;
        part = &o->part[0];
        for (i = 0; i < 2; i++) {
            if (part->b17) {
                if (o->flips & 2) {
                    px = x - (short)(part->w12 * o->scale_x);
                    dx = -(short)(o->scale_x * 8.0f);
                } else {
                    px = x + (short)(part->w12 * o->scale_x);
                    dx = o->scale_x * 8.0f;
                }
                if (o->flips & 1) {
                    py = y - (short)(part->w14 * o->scale_y);
                    dy = -(short)(o->scale_y * 8.0f);
                } else {
                    py = y + (short)(part->w14 * o->scale_y);
                    dy = o->scale_y * 8.0f;
                }
                pv[0].x = px;
                pv[0].y = py;
                pv[0].z = depth_front();
                pv[0].col = col[pl];
                pv[1].x = px;
                pv[1].y = py + dy * part->b23;
                pv[1].z = pv[0].z;
                pv[1].col = pv[0].col;
                pv[2].x = px + dx * part->b22;
                pv[2].y = py;
                pv[2].z = pv[0].z;
                pv[2].col = pv[0].col;
                pv[3].x = px + dx * part->b22;
                pv[3].y = py + dy * part->b23;
                pv[3].z = pv[0].z;
                pv[3].col = pv[0].col;
                draw_flat(pv, 4, 1);
            }
            part++;
        }
    }
}

/* show a fighter's character, action and conditions next to it */
void debug_draw_state(OBJ *o)
{
    long i;
    long l16;
    long l12;
    long l8;
    long px;
    long py;

    if (!(g_debug_bits[1] & 256)) {
        return;
    }
    if (o->id & 0x01E0BF00) {
        px = (float)(o->x - g_camera.x0) / (float)(g_camera.x1 - g_camera.x0) * 640.0f / 8.0f;
        py = (float)(o->y - g_camera.y0) / (float)(g_camera.y1 - g_camera.y0) * 480.0f / 8.0f;
        py -= 4;
        i = 0;
        g_debug_state_watch[i++].val = o->chr;
        g_debug_state_watch[i++].val = o->w628;
        g_debug_state_watch[i++].val = o->action;
        g_debug_state_watch[i++].val = o->last_action;
        g_debug_state_watch[i++].val = o->doing;
        debug_print_names(px, py, g_debug_state_watch, 5);
        for (i = 0; i < sizeof(g_debug_state_watch) / sizeof(g_debug_state_watch[0]); i++) {
            njPrintColor(g_debug_state_watch[i].col);
            switch (g_debug_state_watch[i].size) {
            case 2:
                njPrint((px + 5) << 16 | (py + i), "%02XH", g_debug_state_watch[i].val);
                break;
            case 4:
                njPrint((px + 5) << 16 | (py + i), "%04XH", g_debug_state_watch[i].val);
                break;
            case 8:
                njPrint((px + 5) << 16 | (py + i), "%08XH", g_debug_state_watch[i].val);
                break;
            }
        }
    }
}

long debug_palette_load(void *a)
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

void texture_queue_mark(void)
{
    g_8C27CA5C = g_texture_queue_count;
    g_8C27CA5E = g_texture_queue2_count;
}

long fixed_font_load_ok(void)
{
    if (fixed_font_load() < 0) {
        return -1;
    }
    return 0;
}

long textures_are_loaded(void)
{
    if (g_texture_queue_at == -1) {
        return 1;
    }
    return 0;
}

/* empty the queue */
void texture_queue_clear(void)
{
    long i;
    QUEUED *q;

    g_texture_queue_count = 0;
    g_texture_queue2_count = 0;
    g_texture_queue_at = -1;
    for (i = 0; i < 4096; i++) {
        q = &g_texture_queue[i];
        syMemSet(q, 0, 28);
        q->w22 = 255;
    }
}

void texture_queue2_clear(void)
{
    long l0;

    if (g_texture_queue_at == -1) {
        g_texture_queue2_count = 0;
    }
}

/* queue something of kind 0 */
long texture_queue_add(long a)
{
    long n;

    n = g_texture_queue_count;
    if (n == 4096) {
        return -1;
    }
    g_texture_queue[n].l0 = a;
    g_texture_queue[n].b24 = 0;
    g_texture_queue[n].w20 = 0;
    g_texture_queue[n].l4 = 0;
    g_texture_queue[n].l12 = 0;
    g_texture_queue[n].l16 = 0;
    g_texture_queue[n].l8 = 0;
    g_texture_queue_count++;
    return 0;
}

/* of kind 16 */
long texture_queue_add16(long a, long b, unsigned char c)
{
    long n;

    n = g_texture_queue_count;
    if (n == 4096) {
        return -1;
    }
    g_texture_queue[n].l0 = a;
    g_texture_queue[n].b24 = 16;
    g_texture_queue[n].w20 = 0;
    g_texture_queue[n].l4 = 0;
    g_texture_queue[n].l12 = 0;
    g_texture_queue[n].l16 = 0;
    g_texture_queue[n].l8 = b;
    g_texture_queue[n].b25 = c;
    g_texture_queue_count++;
    return 0;
}

/* of kind 32 */
long texture_queue_add32(long a, short b)
{
    long n;

    n = g_texture_queue_count;
    if (n == 4096) {
        return -1;
    }
    g_texture_queue[n].l0 = a;
    g_texture_queue[n].b24 = 32;
    g_texture_queue[n].w20 = 0;
    g_texture_queue[n].l4 = 0;
    g_texture_queue[n].l12 = 0;
    g_texture_queue[n].l16 = 0;
    g_texture_queue[n].l8 = 0;
    g_texture_queue[n].b25 = 0;
    g_texture_queue[n].w22 = b;
    g_texture_queue_count++;
    return 0;
}

/* free what last frame's queue left behind */
void texture_queue_free_last(void)
{
    long i;
    long j;
    void **p;

    for (i = 0; i < g_8C27CA5C; i++) {
        if (g_texture_queue[i].b24 & 16) {
            p = (void **)g_texture_queue[i].l8;
            for (j = 0; j < g_texture_queue[i].b25; j++) {
                if (*p) {
                    syFree(*p);
                    *p = 0;
                }
                p++;
            }
        }
        if (g_texture_queue[i].b24 & 32) {
            character_pixels_free(g_texture_queue[i].w22);
        }
    }
    for (i = 0; i < g_8C27CA5E; i++) {
        if (g_texture_queue[i].b24 & 16) {
            p = (void **)g_texture_queue[i].l8;
            for (j = 0; j < g_texture_queue[i].b25; j++) {
                if (*p) {
                    syFree(*p);
                    *p = 0;
                }
                p++;
            }
        }
        if (g_texture_queue[i].b24 & 32) {
            character_pixels_free(g_texture_queue[i].w22);
        }
    }
}

/* of kind 1 */
long texture_queue_add1(long a, short b, long c, long d, long e)
{
    long n;

    n = g_texture_queue_count;
    if (n == 4096) {
        return -1;
    }
    g_texture_queue[n].l0 = a;
    g_texture_queue[n].b24 = 1;
    g_texture_queue[n].w20 = b;
    g_texture_queue[n].l4 = c;
    g_texture_queue[n].l12 = d;
    g_texture_queue[n].l16 = e;
    g_texture_queue[n].l8 = 0;
    g_texture_queue_count++;
    return 0;
}

/* of kind 2 */
long texture_queue_add2(long a, short b, long c, long d, long e)
{
    long n;

    n = g_texture_queue_count;
    if (n == 4096) {
        return -1;
    }
    g_texture_queue[n].l0 = a;
    g_texture_queue[n].b24 = 2;
    g_texture_queue[n].w20 = b;
    g_texture_queue[n].l4 = c;
    g_texture_queue[n].l12 = d;
    g_texture_queue[n].l16 = e;
    g_texture_queue[n].l8 = 0;
    g_texture_queue_count++;
    return 0;
}

/* do what is queued, loading textures while there is time left in the frame; returns 1 once
 * the queue is empty */
unsigned char texture_queue_run(void)
{
    long i;
    long j;
    long n;
    void **p;
    long l16;
    long kind;
    long done;
    unsigned short t;
    short w4;
    unsigned long mem;

    n = g_texture_queue_count;
    if (g_texture_queue_at == -1) {
        g_texture_queue_at = 0;
    }
    for (i = g_texture_queue_at; i < n; i++) {
        done = 1;
        switch (kind = g_texture_queue[i].b24 & 15) {
        case 0:
            done = 0;
            mem = njCalcTexture(0);
            njSetTexture((void *)g_texture_queue[i].l0);
            while ((t = frame_time_ms()) < 13) {
                done = nuLoadTextureReq((void *)g_texture_queue[i].l0);
                if (done == -1) {
                    done = nuLoadTextureReq((void *)g_texture_queue[i].l0);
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
            njSetTexture((void *)g_texture_queue[i].l0);
            njSetTextureNum(0);
            nuReLoadTextureNum(g_texture_queue[i].w20, g_texture_queue[i].l4, g_texture_queue[i].l12, g_texture_queue[i].l16);
            break;
        case 2:
            njSetTexture((void *)g_texture_queue[i].l0);
            njSetTextureNum(0);
            njReLoadTexturePartNum(g_texture_queue[i].w20, g_texture_queue[i].l4, g_texture_queue[i].l12, g_texture_queue[i].l16);
            break;
        }
        if (!done) {
            break;
        }
        if (g_texture_queue[i].b24 & 16) {
            p = (void **)g_texture_queue[i].l8;
            for (j = 0; j < g_texture_queue[i].b25; j++) {
                if (*p) {
                    syFree(*p);
                    *p = 0;
                }
                p++;
            }
        }
        if (g_texture_queue[i].b24 & 32) {
            character_pixels_free(g_texture_queue[i].w22);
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
/* the same for the second queue, once the first is empty */
void texture_queue2_run(void)
{
    long i;
    long j;
    long n;
    void **p;
    long l16;
    long kind;
    long done;
    unsigned short t;
    short w4;
    unsigned long mem;

    if (g_texture_queue_count) {
        return;
    }
    n = g_texture_queue2_count;
    if (g_texture_queue_at == -1) {
        g_texture_queue_at = 0;
    }
    for (i = g_texture_queue_at; i < n; i++) {
        done = 1;
        switch (kind = g_texture_queue2[i].b24 & 15) {
        case 0:
            done = 0;
            mem = njCalcTexture(0);
            njSetTexture((void *)g_texture_queue2[i].l0);
            while ((t = frame_time_ms()) < 13) {
                done = nuLoadTextureReq((void *)g_texture_queue2[i].l0);
                if (done == -1) {
                    done = nuLoadTextureReq((void *)g_texture_queue2[i].l0);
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
            njSetTexture((void *)g_texture_queue2[i].l0);
            njSetTextureNum(0);
            nuReLoadTextureNum(g_texture_queue2[i].w20, g_texture_queue2[i].l4, g_texture_queue2[i].l12, g_texture_queue2[i].l16);
            break;
        case 2:
            njSetTexture((void *)g_texture_queue[i].l0);    /* the first queue's: SNK's slip */
            njSetTextureNum(0);
            njReLoadTexturePartNum(g_texture_queue2[i].w20, g_texture_queue2[i].l4, g_texture_queue2[i].l12, g_texture_queue2[i].l16);
            break;
        }
        if (!done) {
            break;
        }
        if (g_texture_queue2[i].b24 & 16) {
            p = (void **)g_texture_queue2[i].l8;
            for (j = 0; j < g_texture_queue2[i].b25; j++) {
                if (*p) {
                    syFree(*p);
                    *p = 0;
                }
                p++;
            }
        }
        if (g_texture_queue2[i].b24 & 32) {
            character_pixels_free(g_texture_queue2[i].w22);
        }
    }
    if (i >= n) {
        g_texture_queue_at = -1;
        g_texture_queue2_count = 0;
    } else {
        g_texture_queue_at = i;
    }
}

void texture_queues_run(void)
{
    if (texture_queue_run()) {
        texture_queue2_run();
    }
}

void texture_reads_clear(void)
{
    long i;
    PEND *p;

    g_texture_reads_count = 0;
    p = g_texture_reads;
    for (i = 0; i < 1024; i++) {
        p->l0 = 0;
        p->l4 = 0;
        p->l16 = 0;
        p->l8 = 0;
        p->l12 = 0;
    }
}

void texture_reads_forget(void)
{
    g_texture_reads_count = 0;
}

/* note a part of a texture to read back at the end of the frame */
long texture_read_add(void *tl, unsigned long tex, long d, long off, long n)
{
    long k;

    k = g_texture_reads_count;
    if (k >= 1024) {
        halt();
    } else {
        g_texture_reads[k].l0 = tl;
        g_texture_reads[k].l4 = tex;
        g_texture_reads[k].l16 = d;
        g_texture_reads[k].l8 = off;
        g_texture_reads[k].l12 = n;
        g_texture_reads_count++;
    }
    if (tex >= 0x40000) {
        halt();
    }
    return 0;
}

/* read them back */
void texture_reads_do(void)
{
    long i;
    long n;

    n = g_texture_reads_count;
    for (i = 0; i < n; i++) {
        njSetTexture(g_texture_reads[i].l0);
        njReadTexturePartNum(g_texture_reads[i].l4, g_texture_reads[i].l16, g_texture_reads[i].l8, g_texture_reads[i].l12);
    }
    g_texture_reads_count = 0;
}

/* set up where a sprite's pixels come from */
void sprite_source_clear(SPRSRC *x)
{
    long i;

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
    long i;
    TEXENT *p;

    p = g_texture_users;
    for (i = 0; i < 256; i++) {
        p->l0 = 0;
        p->w4 = 0;
        p++;
    }
    g_texture_users_count = 0;
}

long texture_user_add(TEXUSER *x, short b)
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

long texture_user_remove(TEXUSER *x)
{
    long i;

    if (x->l4->nbTexture > x->w128) {
        for (i = 0; i < 256; i++) {
            if (g_texture_users[i].l0 == x) {
                g_texture_users[i].l0 = 0;
                g_texture_users[g_texture_users_count].w4 = 0;
                break;
            }
        }
        return 1;
    }
    return 0;
}

/* draw everything that was put down this frame */
void draw_frame(void)
{
    long i;
    long j;
    long unused;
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

    x = p->v[0].x - (float)g_view_left;
    y = p->v[0].y - (float)g_view_top;
    draw_disc(p->v[0].l20, 1.0f, x, y, p->v[0].z, njAbs(p->v[0].x - p->v[2].x) / 2.0f, 56);
}

/* one made of tiles: the same four corners, moved along */
void draw_tiled_shape(TEXUSER *p)
{
    long unused;
    CORNER v[4];
    long unused2;
    long col;
    long row;
    long w;
    long h;
    long tex;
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
void draw_textured(CORNER *v, long n, long a, long b)
{
    long i;
    CORNER buf[4];
    CORNER *q;

    q = buf;
    if (g_draw_with_depth) {
        for (i = 0; i < n; i++) {
            q->x = v->x - (float)g_view_left;
            q->y = -v->y + (float)g_view_top + 480.0f;
            q->z = v->z;
            q->u = v->u;
            q->v = v->v;
            q->l20 = v->l20;
            q->l24 = v->l24;
            v++;
            q++;
        }
        njDrawTexture3DHEx(buf, n, a);
    } else {
        for (i = 0; i < n; i++) {
            q->x = v->x - (float)g_view_left;
            q->y = v->y - (float)g_view_top;
            q->z = v->z;
            q->u = v->u;
            q->v = v->v;
            q->l20 = v->l20;
            q->l24 = v->l24;
            v++;
            q++;
        }
        njDrawTextureHEx(buf, n, a);
    }
    return;
}

/* loose lines */
void draw_lines(float w, unsigned long col, long a, float *pts, float z, long n)
{
    NJS_POINT3 p3[16];
    NJS_POINT2 p2[16];
    NJS_POINT2 *p;
    long i;

    njDrawLineExStart(w, col, a);
    if (g_draw_with_depth) {
        p = (NJS_POINT2 *)pts;
        for (i = 0; i < n; i++) {
            p3[i].x = p->x - (float)g_view_left;
            p3[i].y = -p->y + (float)g_view_top + 480.0f;
            p3[i].z = z;
            p++;
        }
        njDrawLine3DExSetList(p3, n);
    } else {
        p = (NJS_POINT2 *)pts;
        for (i = 0; i < n; i++) {
            p2[i].x = p->x - (float)g_view_left;
            p2[i].y = p->y - (float)g_view_top;
            p++;
        }
        njDrawLine2DExSetList(p2, z, n);
    }
    njDrawLineExEnd();
}

/* a line through all of them */
void draw_line_strip(float w, unsigned long col, long a, float *pts, float z, long n)
{
    NJS_POINT3 p3[16];
    NJS_POINT2 p2[16];
    NJS_POINT2 *p;
    long i;

    njDrawLineExStart(w, col, a);
    if (g_draw_with_depth) {
        p = (NJS_POINT2 *)pts;
        for (i = 0; i < n; i++) {
            p3[i].x = p->x - (float)g_view_left;
            p3[i].y = -p->y + (float)g_view_top + 480.0f;
            p3[i].z = z;
            p++;
        }
        njDrawLine3DExSetStrip(p3, n);
    } else {
        p = (NJS_POINT2 *)pts;
        for (i = 0; i < n; i++) {
            p2[i].x = p->x - (float)g_view_left;
            p2[i].y = p->y - (float)g_view_top;
            p++;
        }
        njDrawLine2DExSetStrip(p2, z, n);
    }
    njDrawLineExEnd();
}

/* a flat shape */
void draw_flat(PVTX *v, long n, long a)
{
    PVTX *p;
    PVTX buf[56];
    long i;

    if (g_draw_with_depth) {
        p = v;
        for (i = 0; i < n; i++) {
            buf[i].x = p->x - (float)g_view_left;
            buf[i].y = -p->y + (float)g_view_top + 480.0f;
            buf[i].z = p->z;
            buf[i].col = p->col;
            p++;
        }
        njDrawPolygon3DEx(buf, n, a);
    } else {
        p = v;
        for (i = 0; i < n; i++) {
            buf[i].x = p->x - (float)g_view_left;
            buf[i].y = p->y - (float)g_view_top;
            buf[i].z = p->z;
            buf[i].col = p->col;
            p++;
        }
        njDrawPolygon((NJS_POLYGON_VTX *)buf, n, a);
    }
}

long sprite_source_set(SPRSRC *x, NJS_TEXLIST *tl, unsigned char **src)
{
    sprite_source_clear(x);
    x->l4 = tl;
    x->l0 = src;
    return 0;
}

/* one colour for its four corners */
void sprite_source_color(SPRSRC *x, unsigned long col, unsigned long ocol)
{
    long i;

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

/* set up a sprite's source for one kind of thing */
long sprite_source_of_kind(unsigned long kind, short n, SPRSRC *x)
{
    long i;
    unsigned long k;
    unsigned char **r;

    k = kind & 0xFFFFFF00;
    switch (k) {
    SRC_CASES_A:
        r = character_data(n);
        x->l0 = r;
        break;
    SRC_CASES_B:
        x->l0 = 0;
        break;
    case 0x4000:
        x->l0 = 0;
        break;
    default:
        break;
    }
    switch (k) {
    SRC_CASES_A:
        x->l4 = &g_common_textures;
        break;
    SRC_CASES_B:
        x->l4 = &g_effect_textures;
        break;
    case 0x4000:
        x->l4 = 0;
        break;
    default:
        break;
    }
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
    x->l12 = 1;
    for (i = 0; i < 4; i++) {
        x->col[i] = 0xFFFFFF;
    }
    x->l16 = 0;
    x->w56 = 0;
    x->w58 = 0;
    x->b60 = 0;
    switch (k) {
    SRC_CASES_A:
        x->b61 = 1;
        break;
    SRC_CASES_B:
        x->b61 = 0;
        break;
    case 0x4000:
        x->b61 = 0;
        break;
    default:
        break;
    }
    x->l20 = 0xA5A5F00F;
    return 0;
}

/* the same from another source, checking that it is one of that kind */
long sprite_source_copy(unsigned long kind, short n, SPRSRC *x, SPRSRC *src)
{
    long i;
    unsigned long k;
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
    unsigned long col[4];       /* 36 */
    unsigned long ocol[4];      /* 52 */
    NJS_POINT3 centre;          /* 68: what it turns around */
    long ax;                    /* 80: how it is turned */
    long ay;
    long az;
    long filter;                /* 92 */
} PIECE;
void point_turn(NJS_POINT3 *c, NJS_POINT3 *p, long *ang, NJS_POINT3 *out);

/* draw the pieces of a picture */
void draw_pieces(PIECE *a, unsigned long n, short ox, short oy, float z)
{
    CORNER v[4];
    unsigned long i;
    long j;
    long x;
    long y;
    long w;
    long h;
    float fu;
    float fv;
    float u1;
    float v1;
    float u0;
    float v0;
    float tw;
    float th;
    unsigned char flip;
    NJS_POINT3 unused;
    NJS_POINT3 c;
    NJS_POINT3 p;
    long ang[3];
    NJS_POINT3 out;

    for (i = 0; i < n; i++) {
        switch (a[i].filter) {
        case 0:
            njTextureFilterMode(0);
            break;
        case 0x2000:
            njTextureFilterMode(0x2000);
            break;
        case 0x4000:
            njTextureFilterMode(0x4000);
            break;
        case 0x6000:
            njTextureFilterMode(0x6000);
            break;
        }
        v[0].z = z + a[i].z;
        v[1].z = z + a[i].z;
        v[2].z = z + a[i].z;
        v[3].z = z + a[i].z;
        njSetTextureNum(a[i].tex);
        x = ox + a[i].x;
        y = oy + a[i].y;
        w = a[i].w;
        h = a[i].h;
        fu = (float)a[i].u;
        fv = (float)a[i].v;
        v[0].l20 = a[i].col[0];
        v[1].l20 = a[i].col[1];
        v[2].l20 = a[i].col[2];
        v[3].l20 = a[i].col[3];
        v[0].l24 = a[i].ocol[0];
        v[1].l24 = a[i].ocol[1];
        v[2].l24 = a[i].ocol[2];
        v[3].l24 = a[i].ocol[3];
        v[0].x = (float)x;
        v[0].y = (float)y;
        v[1].x = (float)x;
        v[1].y = (float)y + (float)h * a[i].sy;
        v[2].x = (float)x + (float)w * a[i].sx;
        v[2].y = (float)y;
        v[3].x = (float)x + (float)w * a[i].sx;
        v[3].y = (float)y + (float)h * a[i].sy;
        tw = (float)a[i].tw;
        th = (float)a[i].th;
        u0 = fu / tw;
        u1 = (float)w / tw + u0;
        v0 = fv / th;
        v1 = (float)h / th + v0;
        flip = a[i].flip;
        if (flip & 1) {
            v[0].u = u1;
            v[1].u = u1;
            v[2].u = u0;
            v[3].u = u0;
            v[0].v = v0;
            v[1].v = v1;
            v[2].v = v0;
            v[3].v = v1;
        } else {
            v[0].u = u0;
            v[1].u = u0;
            v[2].u = u1;
            v[3].u = u1;
            v[0].v = v0;
            v[1].v = v1;
            v[2].v = v0;
            v[3].v = v1;
        }
        c.x = a[i].centre.x + (float)x;
        c.y = a[i].centre.y + (float)y;
        c.z = a[i].centre.z + 0.0f;
        for (j = 0; j < 4; j++) {
            p.x = v[j].x;
            p.y = v[j].y;
            p.z = v[j].z;
            ang[0] = a[i].ax;
            ang[1] = a[i].ay;
            ang[2] = a[i].az;
            point_turn(&c, &p, ang, &out);
            v[j].x = out.x;
            v[j].y = out.y;
        }
        njDrawTextureHEx(v, 4, 1);
    }
}
