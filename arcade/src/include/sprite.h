/* sprite.h - the director's sprites: the quad a sprite task queues for drawing, a sprite
 * task's work area, and the director's control lines and script entries as the sprite code
 * sees them. Shared by sprite.c and dirtask.c. */
#ifndef KOFXI_SPRITE_H
#define KOFXI_SPRITE_H

/* Ninja's NJS_TEXTUREH_VTX */
typedef struct {
    float x, y, z;
    float u, v;
    unsigned long col;
    unsigned long offset;
} TEXTUREH_VTX;

typedef struct {
    float x, y, z;
} POINT3;

/* a sprite's four corners, handed to another part of the game. SNK writes most of them as
 * arrays (g[0].v[i]): as plain structs (g.v[i]) the code differs */
typedef struct {
    POINT3 v[4];
    short alpha;                /* 48 */
} QUAD;

/* the textured quad a sprite task hands to the drawing queue (152 bytes) */
typedef struct {
    long l0;                    /* 0 */
    long tex;                   /* 4 */
    TEXTUREH_VTX v[4];          /* 8 */
    long blend;                 /* 120 */
    long l124;                  /* 124 */
    short tex_index;            /* 128 */
    short s130;
    short s132;
    short s134;                 /* 134 */
    short s136;                 /* 136 */
    char b138;                  /* 138 */
    char kind;                  /* 139 */
    char b140;                  /* 140 */
    char b141;
    char b142;
    unsigned char sx;           /* 143: a power of two, 8 << sx */
    unsigned char sy;           /* 144 */
    char b145;
    short w;                    /* 146 */
    short h;                    /* 148 */
    short s150;
} DRAW;

/* one frame of a sprite's animation (14 bytes): a piece x, y, w x h of a texture, or the
 * whole texture when whole is set */
typedef struct {
    short whole;                /* 0 */
    unsigned short blend;       /* 2 */
    unsigned short tex_index;   /* 4 */
    short x;                    /* 6 */
    short y;                    /* 8 */
    unsigned short w;           /* 10 */
    unsigned short h;           /* 12 */
} FRAME;

/* a sprite's script and animation state */
typedef struct {
    FRAME *frames;              /* 0 */
    unsigned short *script;     /* 4 */
    unsigned short *pc;         /* 8 */
    unsigned short flags;       /* 12 */
    unsigned short f14;         /* 14: frames waited */
    unsigned short f16;         /* 16 */
    unsigned short line;        /* 18 */
} SPRITE_ANIM;

/* a corner of a stretched sprite: how far it is pulled in, and its colour */
typedef struct {
    float dx;                   /* 0 */
    float dy;                   /* 4 */
    float f8;
    unsigned long col;          /* 12 */
} CORNER;

/* a sprite task's work area */
typedef struct {
    unsigned short frame;       /* 0 */
    short quad;                 /* 2: a value to show (dirvalue), or where the corners go */
    unsigned short mode;        /* 4 */
    short s6;
    unsigned long col;          /* 8 */
    short x;                    /* 12 */
    short y;                    /* 14 */
    float z;                    /* 16 */
    short sx;                   /* 20 */
    short sy;                   /* 22 */
    long l24;
    unsigned char alpha;        /* 28 */
    float w;                    /* 32 */
    float h;                    /* 36 */
    short rot;                  /* 40 */
    short s42;
    long l44;
    DRAW draw;                  /* 48 */
    SPRITE_ANIM anim;           /* 200 */
    short slot;                 /* 220 */
    unsigned short spr;         /* 222: its line in the sprite table */
    unsigned short pos_mode;    /* 224 */
    unsigned short obj;         /* 226 */
    short ctrl;                 /* 228: a control line it follows */
    short s230;
    short s232;
    short tw;                   /* 234: the size the corners' offsets are given for */
    short th;                   /* 236 */
    short s238;
    long l240;
    long l244;
    CORNER corner[4];           /* 248 */
    unsigned long tex_col;      /* 312 */
} SPRITE_TASK;

/* a texture's size */
typedef struct {
    short w;
    short h;
} TEXSIZE;

/* a script: five values, then the offsets of its pieces */
typedef struct {
    short s0;
    short s2;
    short s4;
    short s6;
    short s8;
    unsigned short ofs[1];      /* 10 */
} SCRIPT;

/* director.c's control line and script entry, as far as used here */
typedef struct {
    void *task;                 /* 0 */
    char flag;                  /* 4 */
    short dx;                   /* 6 */
    short dy;                   /* 8 */
    short hidden;               /* 10 */
    unsigned short w;           /* 12 */
    unsigned short h;           /* 14 */
    unsigned short f16;         /* 16 */
    short count;                /* 18 */
} DIR_CTRL;

typedef struct {
    SCRIPT *script;             /* 0 */
    long tex;                   /* 4 */
    short c;
    TEXSIZE *texlist;           /* 12 */
} DIR_ENTRY;

DIR_CTRL *clip_ctrl(long i, long slot);
DIR_ENTRY *clip_entry(long i, long slot);
void texture_user_add(DRAW *d, long n);

/* the camera */
extern short g_view_left;
extern short g_view_top;

#endif
