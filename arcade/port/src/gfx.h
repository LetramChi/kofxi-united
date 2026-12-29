/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* gfx.h - between ninja.c, which takes the game's drawing calls, and who draws them: raster.c in main
 * memory, or gpu.c and its own with the graphics card. */
#ifndef PORT_GFX_H
#define PORT_GFX_H

typedef struct TEX {
    struct TEX *next;
    unsigned long gix;                  /* the game's own number for it */
    unsigned long type;                 /* pixels (low byte) and order (NJD_TEXFMT_*) */
    unsigned long w, h, size;
    int bank, refs, dirty;
    unsigned char *raw;                 /* as in texture memory */
    unsigned long *pix;                 /* in rows: ARGB 8888, or numbers of colours */
    int kept;                           /* how many points have it (point.c) */
    int back;                           /* it is one of those of the point that comes back */
    int text;                           /* 1 and which of hd.h's pictures it is; 0: none. Known once pix is made */
    int face;                           /* and which of portraits.c's */
    int seen;                           /* it was looked at before it is drawn */
    int fresh;                          /* pix is not the same the card has, */
    int rows;                           /* in this many rows; 0: in all */
    int sent;                           /* and it has the first ones of what is new already (gfx_soon) */
    void *card;                         /* what gpu_sdl.c or gpu_gl.c keeps of it */
} TEX;

typedef struct {
    float x, y, z;                      /* z: 1/w */
    float u, v;
    unsigned long col, off;             /* ARGB; off is added */
} VTX;

/* a strip of triangles, as the game gave it */
typedef struct {
    TEX *tex;
    int first, n, trans, src, dst, filter, clamp, bank, joined, sprite;
    float z;
} STRIP;

extern unsigned long gfx_palette[1024];
extern int gfx_palette_mode;            /* 0 ARGB1555, 1 RGB565, 2 ARGB4444, 6 ARGB8888 */
extern unsigned long gfx_back[3];
extern int gfx_skip;                    /* the next frame is not going to be looked at */
extern float gfx_fade;                  /* 1: none */
extern unsigned long gfx_screen[480][640];

void gfx_begin(void);
void gfx_nothing(void);                 /* the board starts again: nothing of the last picture is left, and it is black until there is one */
VTX *gfx_strip(int n, TEX *tex, int trans, int src, int dst, int filter, int clamp);
void gfx_drop(VTX *v);                  /* the last strip is not wanted */
void gfx_end(int here);                 /* the frame is complete. here: it is wanted in gfx_screen */
/* HIT COMBO, until it begins to leave, and COUNTER!, under it */
typedef struct { int combo, counter; } SIGNS;
void gfx_signs(SIGNS *to);              /* of this frame, 1P's side and 2P's */
extern int gfx_card;                    /* the graphics card draws the frames */
extern int gfx_waiting;                 /* the last frame is not in gfx_screen: the card is to draw it */
void gfx_here(void);                    /* it is wanted there after all */

/* for the card: the last frame in the order it is drawn, */
extern STRIP **gfx_sorted;
extern int gfx_sorted_n;
void gfx_edges(const STRIP *s, int times, float *e);     /* the part of the texture it may read, in dots: left, top, right, bottom */
extern VTX *gfx_vtx;
extern int gfx_vtx_n;
extern unsigned long gfx_colours[1024]; /* and the palette in ARGB 8888 */
void gfx_hd(int times);                 /* the signs, from hd.c, if they are ready: before drawing it that much larger */
TEX *tex_all(void);                     /* those loaded, one after another by next */
void gfx_forget(TEX *t);                /* it is about to be freed */
/* The large pictures go to the card some rows in each frame, before they are drawn: the life bars came in with 40 MB at once, and the fight stopped there for 2 or 3 frames.
 * One of hd.c is not drawn until all of it is there; meanwhile there is the game's own */
extern int gfx_parts;                   /* the card takes them so */
#define GFX_LARGE (512 << 10)           /* dots * 4: from here on */
TEX *gfx_soon(int *hurry);              /* the next one, after gfx_hd, or 0. hurry: this frame would have it already */

#endif
