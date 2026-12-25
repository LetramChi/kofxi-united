/* leader.c - "LeaderDirector": the victory screen after a match (the pictures win_*.lz and
 * its movie Win_Movie.Mdp), the winning side's bonuses and score, and SNK's "VICTORY DEMO"
 * menu that shows it with any fighters
 * @base 8C0D1BF8 */
#include "kofxi.h"

typedef struct {
    long unk[4];
    void *work;                 /* 16 */
} TASK;

/* Ninja's NJS_TEXNAME, NJS_TEXLIST and NJS_TEXINFO */
typedef struct {
    void *filename;
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned long nbTexture;
} NJS_TEXLIST;

typedef struct {
    char unk[36];
} NJS_TEXINFO;

/* the head of a win_*.lz picture: its tiles, a grid of b20 by b21 */
typedef struct {
    char unk0[12];
    long l12;                   /* 12: where the tiles start */
    short w16;                  /* 16: a tile's width */
    short w18;                  /* 18: a tile's height */
    unsigned char b20;          /* 20: tiles across */
    unsigned char b21;          /* 21: tiles down */
} WINPIC;

/* a picture's grid */
typedef struct {
    short w0;
    short w2;
} GRID;

/* a member of a team, as far as this file reads it (32 bytes) */
typedef struct {
    char b0;
    unsigned char b1;           /* 1: the character */
    char unk2[6];
    short w8;                   /* 8: the life left */
    char unk10[22];
} SLOT;

/* a player (504 bytes) */
typedef struct {
    char unk0[5];
    unsigned char b5;           /* 5: the members still standing */
    char b6;                    /* 6: who plays it */
    char unk7[3];
    unsigned char b10;          /* 10: how the player plays (2: by hand) */
    char unk11[9];
    unsigned short w20;         /* 20: the wins in a row */
    char unk22[18];
    unsigned char b40[3];       /* 40: the order of the members */
    char unk43[33];
    long l76;                   /* 76: the score */
    char unk80[172];
    SLOT team[3];               /* 252 */
    char unk348[150];
    char b498;                  /* 498: the special finishes */
    char unk499[5];
} PLAYER;

/* a line of the menu (3 bytes) */
typedef struct {
    char b0;                    /* 0: its value */
    char b1;                    /* 1: the highest */
    char b2;                    /* 2: the lowest */
} MENULINE;

/* the menu's work */
typedef struct {
    char b0;                    /* 0: the line the cursor is on */
    char b1;                    /* 1: the last line */
    char b2;                    /* 2: the first */
    MENULINE line[10];          /* 3 */
} MENU;

/* the result the screen shows (40 bytes) */
typedef struct {
    long l0;                    /* 0: how the winner played */
    long l4;                    /* 4: the winning side */
    long l8;                    /* 8: the life bonus */
    long l12;                   /* 12: the time bonus */
    long l16;                   /* 16: the special finish bonus */
    long l20;                   /* 20: the perfect bonus */
    long l24;                   /* 24: the total */
    long l28;                   /* 28: the wins in a row */
    unsigned char b32;          /* 32: the members still standing */
    char b33;                   /* 33: a bonus voice was played */
    unsigned char b34[3];       /* 34: its members' characters */
    unsigned char b37[3];       /* 37: the other side's */
} RESULT;
extern char g_8C2179A0;
extern unsigned char g_8C27CAA4;
extern NJS_TEXLIST g_8C12F544;
extern short g_8C12F550[][2];
extern void *g_8C12F54C;
extern CLIPDEF g_8C12F758[];
extern PLAYER g_8C27CBA4[4];
extern short g_8C27CB78[];   /* [0]: the time left */
extern unsigned char g_8C27D394;
extern unsigned char g_8C369E13;
extern char g_8C27CA9D;
extern unsigned char g_8C27CB5D;
extern void *g_8C35B158[32];

TASK *f_8C079918(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
void f_8C079A54(TASK *t);
void f_8C079B32(void (*func)(TASK *t), TASK *t);
void f_8C079B50(TASK *t);
void f_8C079850(void);
void f_8C07A118(void (*func)(TASK *t));
void f_8C0950CC(long n);
void f_8C095854(void);
void f_8C095800(void);
void f_8C0A0906(void);
void f_8C0DB304(void);
void f_8C0DB380(void);
void f_8C0CDB98(TASK *t);
void f_8C061084(long first, long last, float z0, float dz);
void *f_8C0BD75E(char *name);
void *f_8C0EBEEC(void *p);
void f_8C0BEB70(void **pp);
void f_8C0BEB96(void);
short f_8C0BEBCA(char **p, long n);
long f_8C091E82(void);
void f_8C091F22(NJS_TEXLIST *tl);
void f_8C060B48(void);
void f_8C060BF8(void *a, long b, NJS_TEXLIST *tl, void *c, void *d, long e, long f);
void f_8C0A9CB8(void);
void f_8C0C9590(void);
void f_8C0C99A0(long n);
char f_8C0C9BE6(void);
void f_8C060FF2(void);
void f_8C06154C(long n, long a, long b);
long f_8C06175A(long n, long a);
unsigned char f_8C0A3614(long side);
void f_8C09576C(unsigned char n);
unsigned short f_8C07A47E(long pad, long kind);
void f_8C0A1D8E(void);
void f_8C060E54(void);
void f_8C0C7488(void);
void f_8C0C7570(void);
void f_8C0A49EC(long side);
void syMemSet(void *p, long c, long n);
void njReleaseTexture(NJS_TEXLIST *tl);
unsigned short f_8C07A52A(long pad, long kind);
void njPrint(long loc, const char *fmt, ...);
int sprintf(char *s, const char *fmt, ...);
void njSetTextureInfo(NJS_TEXINFO *info, void *tex, long type, long w, long h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned long index, unsigned long attr);

/* the movie and the table of the victory screen */
/* when something of this was made, then the pictures of the victory movie and its clips */
char g_8C12F530[] = "2005 08 07 18:11:24";

/* the file's variables, in the order they have in RAM (8C368980-8C3695F8) */
short g_8C368980[6];                    /* the first texture of each picture */
unsigned char g_8C36898C[8];            /* nothing refers to it */
RESULT g_8C368994;
NJS_TEXNAME g_8C3689BC[64];
NJS_TEXINFO g_8C368CBC[64];
unsigned char g_8C3695BC[8];            /* nothing refers to it */
GRID g_8C3695C4[3];
unsigned char g_8C3695D0;
short g_8C3695D2;
unsigned char g_8C3695D4;
unsigned char g_8C3695D5;               /* the director's step */
void *g_8C3695D8[5];                    /* the five pictures */
unsigned char g_8C3695EC[8];            /* nothing refers to it */
unsigned char g_8C3695F4;               /* what the menu asked for */

NJS_TEXLIST g_8C12F544 = { g_8C3689BC, 64 };
void *g_8C12F54C = 0;
short g_8C12F550[][2] = {
    { 1024, 512 }, { 384, 512 }, { 384, 512 }, { 320, 448 }, { 384, 448 }, { 512, 448 },
    { 320, 576 }, { 320, 448 }, { 576, 448 }, { 320, 512 }, { 320, 448 }, { 384, 448 },
    { 256, 448 }, { 384, 448 }, { 448, 448 }, { 640, 448 }, { 448, 448 }, { 384, 448 },
    { 640, 512 }, { 384, 448 }, { 320, 448 }, { 320, 448 }, { 256, 448 }, { 256, 448 },
    { 384, 448 }, { 448, 448 }, { 320, 448 }, { 384, 448 }, { 448, 448 }, { 448, 384 },
    { 448, 512 }, { 384, 448 }, { 448, 512 }, { 384, 448 }, { 384, 448 }, { 512, 448 },
    { 448, 448 }, { 448, 512 }, { 576, 448 }, { 384, 512 }, { 448, 512 }, { 256, 320 },
    { 256, 320 }, { 192, 320 }, { 256, 256 }, { 320, 320 }, { 192, 320 }, { 192, 320 },
    { 384, 256 }, { 192, 320 }, { 192, 256 }, { 256, 256 }, { 192, 256 }, { 256, 256 },
    { 256, 320 }, { 384, 320 }, { 256, 320 }, { 256, 320 }, { 384, 256 }, { 256, 256 },
    { 192, 320 }, { 192, 256 }, { 192, 256 }, { 192, 256 }, { 256, 320 }, { 256, 256 },
    { 192, 256 }, { 256, 256 }, { 320, 320 }, { 256, 256 }, { 256, 320 }, { 256, 256 },
    { 256, 320 }, { 256, 320 }, { 256, 320 }, { 320, 320 }, { 256, 320 }, { 320, 320 },
    { 384, 256 }, { 256, 320 }, { 320, 320 }, { 192, 192 }, { 192, 192 }, { 128, 192 },
    { 192, 192 }, { 192, 192 }, { 128, 256 }, { 128, 192 }, { 256, 192 }, { 128, 192 },
    { 128, 192 }, { 192, 192 }, { 128, 192 }, { 192, 192 }, { 192, 192 }, { 256, 192 },
    { 192, 192 }, { 192, 192 }, { 256, 192 }, { 192, 192 }, { 128, 192 }, { 128, 192 },
    { 128, 192 }, { 128, 192 }, { 192, 192 }, { 192, 192 }, { 128, 192 }, { 192, 192 },
    { 192, 192 }, { 192, 192 }, { 192, 192 }, { 192, 192 }, { 192, 192 }, { 192, 192 },
    { 192, 192 }, { 256, 192 }, { 192, 192 }, { 192, 192 }, { 256, 192 }, { 192, 192 },
    { 192, 192 }, { 768, 384 }, { 768, 384 }, { 768, 384 }, { 768, 384 }, { 768, 384 },
    { 768, 384 }, { 768, 384 }, { 768, 384 }, { 768, 384 }
};
CLIPDEF g_8C12F758[PORT_ONLY(7 +) 237] = {
    { 0, 0, 0, 0, 0, 8, 8 },
    { 0, 0, 0, 0, 16, 8, 40 },
    { 0, 0, 0, 0, 64, 8, 112 },
    { 0, 0, 0, 16, 24, 8, 64 },
    { 0, 0, 0, 16, 0, 8, 16 },
    { 0, 0, 0, 16, 144, 176, 24 },
    { 0, 0, 0, 192, 0, 8, 88 },
    { 0, 0, 0, 776, 0, 96, 24 },
    { 0, 0, 0, 880, 0, 104, 24 },
    { 0, 0, 0, 776, 24, 136, 24 },
    { 0, 0, 0, 808, 56, 136, 32 },
    { 0, 0, 0, 808, 88, 128, 24 },
    { 0, 0, 0, 616, 0, 152, 48 },
    { 0, 0, 0, 208, 56, 592, 64 },
    { 0, 0, 0, 32, 0, 152, 104 },
    { 0, 0, 0, 16, 112, 16, 24 },
    { 0, 0, 0, 32, 112, 16, 24 },
    { 0, 0, 0, 48, 112, 16, 24 },
    { 0, 0, 0, 64, 112, 16, 24 },
    { 0, 0, 0, 80, 112, 16, 24 },
    { 0, 0, 0, 96, 112, 16, 24 },
    { 0, 0, 0, 112, 112, 16, 24 },
    { 0, 0, 0, 128, 112, 16, 24 },
    { 0, 0, 0, 144, 112, 16, 24 },
    { 0, 0, 0, 160, 112, 16, 24 },
    { 0, 0, 0, 208, 0, 40, 48 },
    { 0, 0, 0, 248, 0, 40, 48 },
    { 0, 0, 0, 288, 0, 40, 48 },
    { 0, 0, 0, 328, 0, 40, 48 },
    { 0, 0, 0, 368, 0, 40, 48 },
    { 0, 0, 0, 408, 0, 40, 48 },
    { 0, 0, 0, 448, 0, 40, 48 },
    { 0, 0, 0, 488, 0, 40, 48 },
    { 0, 0, 0, 528, 0, 40, 48 },
    { 0, 0, 0, 568, 0, 40, 48 },
    { 0, 0, 0, 16, 112, 16, 24 },
    { 0, 0, 0, 32, 112, 16, 24 },
    { 0, 0, 0, 48, 112, 16, 24 },
    { 0, 0, 0, 64, 112, 16, 24 },
    { 0, 0, 0, 80, 112, 16, 24 },
    { 0, 0, 0, 96, 112, 16, 24 },
    { 0, 0, 0, 16, 112, 16, 24 },
    { 0, 0, 0, 32, 112, 16, 24 },
    { 0, 0, 0, 48, 112, 16, 24 },
    { 0, 0, 0, 64, 112, 16, 24 },
    { 0, 0, 0, 80, 112, 16, 24 },
    { 0, 0, 0, 96, 112, 16, 24 },
    { 0, 0, 0, 16, 112, 16, 24 },
    { 0, 0, 0, 32, 112, 16, 24 },
    { 0, 0, 0, 48, 112, 16, 24 },
    { 0, 0, 0, 64, 112, 16, 24 },
    { 0, 0, 0, 80, 112, 16, 24 },
    { 0, 0, 0, 96, 112, 16, 24 },
    { 0, 0, 0, 16, 112, 16, 24 },
    { 0, 0, 0, 32, 112, 16, 24 },
    { 0, 0, 0, 48, 112, 16, 24 },
    { 0, 0, 0, 64, 112, 16, 24 },
    { 0, 0, 0, 80, 112, 16, 24 },
    { 0, 0, 0, 96, 112, 16, 24 },
    { 0, 0, 0, 16, 112, 16, 24 },
    { 0, 0, 0, 32, 112, 16, 24 },
    { 0, 0, 0, 48, 112, 16, 24 },
    { 0, 0, 0, 64, 112, 16, 24 },
    { 0, 0, 0, 80, 112, 16, 24 },
    { 0, 0, 0, 96, 112, 16, 24 },
    { 0, 0, 0, 112, 112, 16, 24 },
    { 0, 0, 0, 128, 112, 16, 24 },
    { 0, 0, 0, 0, 184, 104, 32 },
    { 0, 0, 0, 104, 184, 104, 32 },
    { 0, 0, 0, 208, 184, 104, 32 },
    { 0, 0, 0, 312, 184, 104, 32 },
    { 0, 0, 0, 416, 184, 104, 32 },
    { 0, 0, 0, 520, 184, 104, 32 },
    { 0, 0, 0, 624, 184, 104, 32 },
    { 0, 0, 0, 728, 184, 104, 32 },
    { 0, 0, 0, 832, 184, 104, 32 },
    { 0, 0, 0, 0, 216, 104, 32 },
    { 0, 0, 0, 104, 216, 104, 32 },
    { 0, 0, 0, 208, 216, 104, 32 },
    { 0, 0, 0, 312, 216, 104, 32 },
    { 0, 0, 0, 416, 216, 104, 32 },
    { 0, 0, 0, 520, 216, 104, 32 },
    { 0, 0, 0, 624, 216, 104, 32 },
    { 0, 0, 0, 728, 216, 104, 32 },
    { 0, 0, 0, 832, 216, 104, 32 },
    { 0, 0, 0, 0, 248, 104, 32 },
    { 0, 0, 0, 104, 248, 104, 32 },
    { 0, 0, 0, 208, 248, 104, 32 },
    { 0, 0, 0, 312, 248, 104, 32 },
    { 0, 0, 0, 416, 248, 104, 32 },
    { 0, 0, 0, 520, 248, 104, 32 },
    { 0, 0, 0, 624, 248, 104, 32 },
    { 0, 0, 0, 728, 248, 104, 32 },
    { 0, 0, 0, 832, 248, 104, 32 },
    { 0, 0, 0, 0, 280, 104, 32 },
    { 0, 0, 0, 104, 280, 104, 32 },
    { 0, 0, 0, 208, 280, 104, 32 },
    { 0, 0, 0, 312, 280, 104, 32 },
    { 0, 0, 0, 416, 280, 104, 32 },
    { 0, 0, 0, 520, 280, 104, 32 },
    { 0, 0, 0, 624, 280, 104, 32 },
    { 0, 0, 0, 728, 280, 104, 32 },
    { 0, 0, 0, 832, 280, 104, 32 },
    { 0, 0, 0, 0, 312, 104, 32 },
    { 0, 0, 0, 104, 312, 104, 32 },
    { 0, 0, 0, 208, 312, 104, 32 },
    { 0, 0, 0, 312, 312, 104, 32 },
    { 0, 0, 0, 416, 312, 104, 32 },
    { 1, 0, 17489, 2, 2, 192, 192 },
    { 1, 0, 17490, 2, 2, 192, 192 },
    { 1, 0, 17491, 1, 2, 128, 192 },
    { 1, 0, 17492, 2, 2, 192, 192 },
    { 1, 0, 17493, 2, 2, 192, 192 },
    { 1, 0, 17494, 1, 2, 128, 256 },
    { 1, 0, 17495, 1, 2, 128, 192 },
    { 1, 0, 17496, 2, 2, 256, 192 },
    { 1, 0, 17497, 1, 2, 128, 192 },
    { 1, 0, 17498, 1, 2, 128, 192 },
    { 1, 0, 17499, 2, 2, 192, 192 },
    { 1, 0, 17500, 1, 2, 128, 192 },
    { 1, 0, 17501, 2, 2, 192, 192 },
    { 1, 0, 17502, 2, 2, 192, 192 },
    { 1, 0, 17503, 2, 2, 256, 192 },
    { 1, 0, 17504, 2, 2, 192, 192 },
    { 1, 0, 17505, 2, 2, 192, 192 },
    { 1, 0, 17506, 2, 2, 256, 192 },
    { 1, 0, 17507, 2, 2, 192, 192 },
    { 1, 0, 17508, 1, 2, 128, 192 },
    { 1, 0, 17509, 1, 2, 128, 192 },
    { 1, 0, 17510, 1, 2, 128, 192 },
    { 1, 0, 17511, 1, 2, 128, 192 },
    { 1, 0, 17512, 2, 2, 192, 192 },
    { 1, 0, 17513, 2, 2, 192, 192 },
    { 1, 0, 17514, 1, 2, 128, 192 },
    { 1, 0, 17515, 2, 2, 192, 192 },
    { 1, 0, 17516, 2, 2, 192, 192 },
    { 1, 0, 17517, 2, 2, 192, 192 },
    { 1, 0, 17518, 2, 2, 192, 192 },
    { 1, 0, 17519, 2, 2, 192, 192 },
    { 1, 0, 17520, 2, 2, 192, 192 },
    { 1, 0, 17521, 2, 2, 192, 192 },
    { 1, 0, 17522, 2, 2, 192, 192 },
    { 1, 0, 17523, 2, 2, 256, 192 },
    { 1, 0, 17524, 2, 2, 192, 192 },
    { 1, 0, 17525, 2, 2, 192, 192 },
    { 1, 0, 17526, 2, 2, 256, 192 },
    { 1, 0, 17527, 2, 2, 192, 192 },
    { 1, 0, 17528, 2, 2, 192, 192 },
    { 1, 0, 17449, 2, 3, 256, 320 },
    { 1, 0, 17450, 2, 3, 256, 320 },
    { 1, 0, 17451, 2, 3, 192, 320 },
    { 1, 0, 17452, 2, 2, 256, 256 },
    { 1, 0, 17453, 3, 3, 320, 320 },
    { 1, 0, 17454, 2, 3, 192, 320 },
    { 1, 0, 17455, 2, 3, 192, 320 },
    { 1, 0, 17456, 3, 2, 384, 256 },
    { 1, 0, 17457, 2, 3, 192, 320 },
    { 1, 0, 17458, 2, 2, 192, 256 },
    { 1, 0, 17459, 2, 2, 256, 256 },
    { 1, 0, 17460, 2, 2, 192, 256 },
    { 1, 0, 17461, 2, 2, 256, 256 },
    { 1, 0, 17462, 2, 3, 256, 320 },
    { 1, 0, 17463, 3, 3, 384, 320 },
    { 1, 0, 17464, 2, 3, 256, 320 },
    { 1, 0, 17465, 2, 3, 256, 320 },
    { 1, 0, 17466, 3, 2, 384, 256 },
    { 1, 0, 17467, 2, 2, 256, 256 },
    { 1, 0, 17468, 2, 3, 192, 320 },
    { 1, 0, 17469, 2, 2, 192, 256 },
    { 1, 0, 17470, 2, 2, 192, 256 },
    { 1, 0, 17471, 2, 2, 192, 256 },
    { 1, 0, 17472, 2, 3, 256, 320 },
    { 1, 0, 17473, 2, 2, 256, 256 },
    { 1, 0, 17474, 2, 2, 192, 256 },
    { 1, 0, 17475, 2, 2, 256, 256 },
    { 1, 0, 17476, 3, 3, 320, 320 },
    { 1, 0, 17477, 2, 2, 256, 256 },
    { 1, 0, 17478, 2, 3, 256, 320 },
    { 1, 0, 17479, 2, 2, 256, 256 },
    { 1, 0, 17480, 2, 3, 256, 320 },
    { 1, 0, 17481, 2, 3, 256, 320 },
    { 1, 0, 17482, 2, 3, 256, 320 },
    { 1, 0, 17483, 3, 3, 320, 320 },
    { 1, 0, 17484, 2, 3, 256, 320 },
    { 1, 0, 17485, 3, 3, 320, 320 },
    { 1, 0, 17486, 3, 2, 384, 256 },
    { 1, 0, 17487, 2, 3, 256, 320 },
    { 1, 0, 17488, 3, 3, 320, 320 },
    { 1, 0, 17409, 3, 4, 384, 512 },
    { 1, 0, 17410, 3, 4, 384, 512 },
    { 1, 0, 17411, 3, 4, 320, 448 },
    { 1, 0, 17412, 3, 4, 384, 448 },
    { 1, 0, 17413, 4, 4, 512, 448 },
    { 1, 0, 17414, 3, 5, 320, 576 },
    { 1, 0, 17415, 3, 4, 320, 448 },
    { 1, 0, 17416, 5, 4, 576, 448 },
    { 1, 0, 17417, 3, 4, 320, 512 },
    { 1, 0, 17418, 3, 4, 320, 448 },
    { 1, 0, 17419, 3, 4, 384, 448 },
    { 1, 0, 17420, 2, 4, 256, 448 },
    { 1, 0, 17421, 3, 4, 384, 448 },
    { 1, 0, 17422, 4, 4, 448, 448 },
    { 1, 0, 17423, 5, 4, 640, 448 },
    { 1, 0, 17424, 4, 4, 448, 448 },
    { 1, 0, 17425, 3, 4, 384, 448 },
    { 1, 0, 17426, 5, 4, 640, 512 },
    { 1, 0, 17427, 3, 4, 384, 448 },
    { 1, 0, 17428, 3, 4, 320, 448 },
    { 1, 0, 17429, 3, 4, 320, 448 },
    { 1, 0, 17430, 2, 4, 256, 448 },
    { 1, 0, 17431, 2, 4, 256, 448 },
    { 1, 0, 17432, 3, 4, 384, 448 },
    { 1, 0, 17433, 4, 4, 448, 448 },
    { 1, 0, 17434, 3, 4, 320, 448 },
    { 1, 0, 17435, 3, 4, 384, 448 },
    { 1, 0, 17436, 4, 4, 448, 448 },
    { 1, 0, 17437, 4, 3, 448, 384 },
    { 1, 0, 17438, 4, 4, 448, 512 },
    { 1, 0, 17439, 3, 4, 384, 448 },
    { 1, 0, 17440, 4, 4, 448, 512 },
    { 1, 0, 17441, 3, 4, 384, 448 },
    { 1, 0, 17442, 3, 4, 384, 448 },
    { 1, 0, 17443, 4, 4, 512, 448 },
    { 1, 0, 17444, 4, 4, 448, 448 },
    { 1, 0, 17445, 4, 4, 448, 512 },
    { 1, 0, 17446, 5, 4, 576, 448 },
    { 1, 0, 17447, 3, 4, 384, 512 },
    { 1, 0, 17448, 4, 4, 448, 512 },
    { 1, 0, 17529, 6, 3, 768, 384 },
    { 1, 0, 17530, 6, 3, 768, 384 },
    { 1, 0, 17531, 6, 3, 768, 384 },
    { 1, 0, 17532, 6, 3, 768, 384 },
    { 1, 0, 17533, 6, 3, 768, 384 },
    { 1, 0, 17534, 6, 3, 768, 384 },
    { 1, 0, 17535, 6, 3, 768, 384 },
    { 1, 0, 17536, 6, 3, 768, 384 },
    { 1, 0, 17537, 6, 3, 768, 384 },
#ifdef KOFXI_PORT                       /* 237: the names of the PS2 version's seven */
    { 0, 0, 0, 520, 312, 104, 32 },
    { 0, 0, 0, 624, 312, 104, 32 },
    { 0, 0, 0, 728, 312, 104, 32 },
    { 0, 0, 0, 832, 312, 104, 32 },
    { 0, 0, 0, 0, 344, 104, 32 },
    { 0, 0, 0, 104, 344, 104, 32 },
    { 0, 0, 0, 208, 344, 104, 32 },
#endif
};

char *g_8C130450[] = { "Win_Movie.Mdp", "vstable.bin" };

void f_8C0D1BF8(TASK *t);
void f_8C0D1CAC(TASK *t);
void f_8C0D1EB4(TASK *t);
void f_8C0D1EEC(TASK *t);
void f_8C0D1F20(TASK *t);
void f_8C0D277C(TASK *t);
#ifdef KOFXI_PORT
int event_goes_on(void);
#endif
void f_8C0D2ADC(void);
void f_8C0D2B24(long side);
void f_8C0D2DFA(void);
void f_8C0D2E94(TASK *t);
void f_8C0D2EF4(TASK *t);
void f_8C0D2F68(TASK *t);
void f_8C0D2F8A(TASK *t);
void f_8C0D3104(TASK *t);

/* the four ways in: after the match (0 or 1 into g_8C3695D0), going on to the menu or to
 * the next round */
void f_8C0D1BF8(TASK *t)
{
    f_8C0950CC(776);
    f_8C095854();
    f_8C0DB304();
    f_8C079850();
    f_8C0A0906();
    g_8C3695D5 = 0;
    g_8C3695D4 = 0;
    g_8C3695D0 = 0;
    g_8C3695D2 = 150;
    f_8C079918(f_8C0D1F20, "LeaderDirector", 9, 4, 0)->work;
    f_8C07A118(f_8C0D2E94);
    f_8C079B32(f_8C0D1EB4, t);
}

void f_8C0D1CAC(TASK *t)
{
    f_8C0950CC(776);
    f_8C095854();
    f_8C0DB304();
    f_8C079850();
    f_8C0A0906();
    g_8C3695D5 = 0;
    g_8C3695D4 = 0;
    g_8C3695D0 = 1;
    g_8C3695D2 = 150;
    f_8C079918(f_8C0D1F20, "LeaderDirector", 9, 4, 0)->work;
    f_8C07A118(f_8C0D2E94);
    f_8C079B32(f_8C0D1EB4, t);
}

void f_8C0D1D60(TASK *t)
{
    f_8C0950CC(776);
    f_8C095854();
    f_8C0DB304();
    f_8C079850();
    f_8C0A0906();
    g_8C3695D5 = 0;
    g_8C3695D4 = 0;
    g_8C3695D0 = 0;
    g_8C3695D2 = 150;
    f_8C079918(f_8C0D1F20, "LeaderDirector", 9, 4, 0)->work;
    f_8C07A118(f_8C0CDB98);
    f_8C079B32(f_8C0D1EB4, t);
}

void f_8C0D1E14(TASK *t)
{
    f_8C0950CC(776);
    f_8C095854();
    f_8C0DB304();
    g_8C3695D5 = 0;
    g_8C3695D4 = 0;
    g_8C3695D0 = 1;
    g_8C3695D2 = 150;
    f_8C079918(f_8C0D1F20, "LeaderDirector", 9, 4, 0)->work;
    f_8C07A118(f_8C0CDB98);
    f_8C079B32(f_8C0D1EB4, t);
}

/* waits for the director to be done */
void f_8C0D1EB4(TASK *t)
{
    long u0;

    if (g_8C3695D4) {
        f_8C095800();
        f_8C079B32(f_8C0D1EEC, t);
    }
}

void f_8C0D1EEC(TASK *t)
{
    g_8C27CAA4 = 255;
    f_8C0DB380();
    f_8C0D2ADC();
    f_8C079B50(t);
}

/* the director: loads the pictures and the movie, then plays it */
void f_8C0D1F20(TASK *t)
{
    char buf1[64];
    long k;
    long i;
    long x;
    WINPIC *tex;
    long n;
    void *p;
    char buf0[32];

    k = 5;
    switch (g_8C3695D5) {
    case 0:
        f_8C0D2DFA();
        f_8C061084(1, 100, 0.0f, 0.5f);
        g_8C3695D5++;
    case 1:
        p = f_8C0BD75E("win_000.lz");
        g_8C3695D8[0] = f_8C0EBEEC(p);
        f_8C0BEB70(&p);
        sprintf(buf1, "win_b_%02d.Lz", g_8C2179A0);
        p = f_8C0BD75E(buf1);
        g_8C3695D8[1] = f_8C0EBEEC(p);
        f_8C0BEB70(&p);
        x = g_8C368994.b34[2];
        sprintf(buf0, "win_c_s_%02X.lz", x);
        PORT_ONLY(sprintf(buf0, "win_c_s_%02X.lz", port_won(2, x));)
        p = f_8C0BD75E(buf0);
        g_8C3695D8[2] = f_8C0EBEEC(p);
        f_8C0BEB70(&p);
        x = g_8C368994.b34[1];
        sprintf(buf0, "win_c_m_%02X.lz", x);
        PORT_ONLY(sprintf(buf0, "win_c_m_%02X.lz", port_won(1, x));)
        p = f_8C0BD75E(buf0);
        g_8C3695D8[3] = f_8C0EBEEC(p);
        f_8C0BEB70(&p);
        x = g_8C368994.b34[0];
        sprintf(buf0, "win_c_l_%02X.lz", x);
        PORT_ONLY(sprintf(buf0, "win_c_l_%02X.lz", port_won(0, x));)
        p = f_8C0BD75E(buf0);
        g_8C3695D8[4] = f_8C0EBEEC(p);
        f_8C0BEB70(&p);
        g_8C3695D5++;
        break;
    case 2:
        for (i = 0; i < 5; i++) {
            g_8C368980[i] = 0;
        }
        njSetTextureName(g_8C3689BC, g_8C3695D8[0], i + 256, 0x40800000);
        g_8C368980[1] = g_8C368980[0] + 1;
        tex = g_8C3695D8[1];
        for (i = 0; i < tex->b20 * tex->b21; i++) {
            n = g_8C368980[1] + i;
            njSetTextureInfo(&g_8C368CBC[n], (char *)tex + tex->l12 + tex->w16 * tex->w18 * i * 2,
                             256, tex->w16, tex->w18);
            njSetTextureName(&g_8C3689BC[n], &g_8C368CBC[n], n + 16, 0x40800000);
        }
        g_8C368980[2] = g_8C368980[1] + tex->b20 * tex->b21;
        tex = g_8C3695D8[2];
        for (i = 0; i < tex->b20 * tex->b21; i++) {
            n = g_8C368980[2] + i;
            njSetTextureInfo(&g_8C368CBC[n], (char *)tex + tex->l12 + tex->w16 * tex->w18 * i * 2,
                             256, tex->w16, tex->w18);
            njSetTextureName(&g_8C3689BC[n], &g_8C368CBC[n], n + 16, 0x40800000);
        }
        g_8C368980[3] = g_8C368980[2] + tex->b20 * tex->b21;
        g_8C3695C4[0].w0 = tex->b20;
        g_8C3695C4[0].w2 = tex->b21;
        tex = g_8C3695D8[3];
        for (i = 0; i < tex->b20 * tex->b21; i++) {
            n = g_8C368980[3] + i;
            njSetTextureInfo(&g_8C368CBC[n], (char *)tex + tex->l12 + tex->w16 * tex->w18 * i * 2,
                             256, tex->w16, tex->w18);
            njSetTextureName(&g_8C3689BC[n], &g_8C368CBC[n], n + 16, 0x40800000);
        }
        g_8C368980[4] = g_8C368980[3] + tex->b20 * tex->b21;
        g_8C3695C4[1].w0 = tex->b20;
        g_8C3695C4[1].w2 = tex->b21;
        tex = g_8C3695D8[4];
        for (i = 0; i < tex->b20 * tex->b21; i++) {
            n = g_8C368980[4] + i;
            njSetTextureInfo(&g_8C368CBC[n], (char *)tex + tex->l12 + tex->w16 * tex->w18 * i * 2,
                             256, tex->w16, tex->w18);
            njSetTextureName(&g_8C3689BC[n], &g_8C368CBC[n], n + 16, 0x40800000);
        }
        g_8C368980[5] = g_8C368980[4] + tex->b20 * tex->b21;
        g_8C3695C4[2].w0 = tex->b20;
        g_8C3695C4[2].w2 = tex->b21;
        g_8C12F544.nbTexture = g_8C368980[5];
        PORT_ONLY(port_winner_frames((short *)g_8C12F758, sizeof g_8C12F758[0], (short *)g_8C3695C4,
                                     &g_8C12F550[0][0]);)
        f_8C091F22(&g_8C12F544);
        f_8C0BEB70(&g_8C3695D8[0]);
        f_8C0BEB70(&g_8C3695D8[1]);
        f_8C0BEB70(&g_8C3695D8[2]);
        f_8C0BEB70(&g_8C3695D8[3]);
        f_8C0BEB70(&g_8C3695D8[4]);
        f_8C0A9CB8();
        g_8C3695D5++;
        break;
    case 3:
        if (f_8C091E82()) {
            f_8C060B48();
            f_8C0BEB96();
            g_8C3695D5++;
        }
        break;
    case 4:
        if (f_8C0BEBCA(&g_8C130450[0], 1)) {
            for (i = 0; (unsigned long)i < 1; i++) {
                f_8C060BF8(g_8C35B158[i], 0, &g_8C12F544, g_8C12F550, g_8C12F758, 0, 0);
            }
            f_8C0BEB96();
            g_8C3695D5++;
        }
        break;
    case 5:
        if (f_8C0BEBCA(&g_8C130450[1], 1)) {
            g_8C12F54C = g_8C35B158[0];
            f_8C0BEB96();
            g_8C3695D5++;
        }
        break;
    case 6:
        f_8C0C9590();
        g_8C3695D5++;
    case 7:
        if (f_8C0C9BE6() == 1) {
            g_8C3695D5++;
        }
        break;
    case 8:
        f_8C0C99A0(0);
        g_8C3695D5++;
    case 9:
        if (f_8C0C9BE6() == 1) {
            g_8C3695D5 = 0;
            f_8C079B32(f_8C0D277C, t);
        }
        break;
    case 10:
        break;
    }
}

/* after the movie: the voices, then waits for a button or the time */
void f_8C0D277C(TASK *t)
{
    unsigned short key;

    switch (g_8C3695D5) {
    case 0:
        f_8C095800();
        f_8C060FF2();
        if (g_8C368994.b32 == 3) {
            f_8C06154C(0, 1, 0);
        } else {
            f_8C06154C(6, 1, 0);
        }
        f_8C06154C(4, 1, 0);
        f_8C06154C(8, 1, 0);
        switch (g_8C3695D0) {
        case 0:
            if (g_8C368994.l0 == 1) {
                f_8C06154C(1, 1, 0);
            } else {
                f_8C06154C(5, 1, 0);
            }
            break;
        case 1:
            f_8C06154C(2, 1, 0);
            g_8C368994.b33 = 0;
            switch (g_8C369E13) {
            case 1:
                if (g_8C368994.l28 >= 10) {
                    f_8C06154C(3, 1, 0);
                    g_8C368994.b33 = 1;
                }
                break;
            case 2:
                if (g_8C368994.l28 >= 20) {
                    f_8C06154C(3, 1, 0);
                    g_8C368994.b33 = 1;
                }
                break;
            case 3:
                if (g_8C368994.l28 >= 30) {
                    f_8C06154C(3, 1, 0);
                    g_8C368994.b33 = 1;
                }
                break;
            case 4:
                if (g_8C368994.l28 >= 1) {
#ifdef KOFXI_PORT
                    if (!event_goes_on())       /* port/src/event.c: this is not the end */
#endif
                    f_8C06154C(3, 1, 0);
                    g_8C368994.b33 = 1;
                }
                break;
            case 0:
            default:
                break;
            }
            break;
        }
        switch (g_8C368994.b32) {
        case 3:
            f_8C06154C(g_8C368994.b34[2] + 89, 1, 0);
        case 2:
            f_8C06154C(g_8C368994.b34[1] + 49, 1, 0);
        case 1:
            f_8C06154C(g_8C368994.b34[0] + 9, 1, 0);
            break;
        }
        g_8C3695D5 = 1;
        break;
    case 1:
        if (g_8C368994.l0 == 1) {
            if (g_8C27CA9D != 7) {
                if (!g_8C368994.b33) {
                    f_8C09576C(f_8C0A3614(g_8C368994.l4));
                }
            } else {
                f_8C095800();
            }
        }
        if (f_8C06175A(4, 0)) {
            g_8C3695D5 = 10;
        }
        if (g_8C3695D2 < 0) {
            key = 0;
            if (g_8C27CB5D & 1) {
                key = f_8C07A47E(0, 2);
            } else if (g_8C27CB5D & 2) {
                key = f_8C07A47E(1, 2);
            } else if (g_8C27CB5D & 4) {
                key = f_8C07A47E(2, 2);
            } else if (g_8C27CB5D & 8) {
                key = f_8C07A47E(3, 2);
            }
            if (key & 0x1F00) {
                g_8C3695D5 = 10;
            }
        } else {
            g_8C3695D2--;
        }
        break;
    case 10:
        f_8C0A1D8E();
        f_8C06154C(7, 1, 0);
        g_8C3695D5++;
    case 11:
        if (f_8C06175A(7, 0)) {
            g_8C3695D5 = 32;
        }
        break;
    case 32:
        g_8C3695D4 = 1;
        break;
    }
}

/* frees the pictures and the movie */
void f_8C0D2ADC(void)
{
    njReleaseTexture(&g_8C12F544);
    f_8C060E54();
    f_8C0C7488();
    f_8C0C7570();
    f_8C0BEB70(&g_8C12F54C);
}

/* the winning side's members, its bonuses and its score */
void f_8C0D2B24(long side)
{
    long i;
    long n;
    unsigned char c;
    float life;
    float full;
    long k;

    life = 0.0f;
    full = 0.0f;
    k = 0;
    syMemSet(&g_8C368994, 0, 40);
    g_8C368994.l0 = 0;
    g_8C368994.l0 = g_8C27CBA4[side].b10;
    for (i = 0; i < 3; i++) {
        c = g_8C27CBA4[side].b40[i];
        (&g_8C368994.b34[0])[i] = g_8C27CBA4[side].team[c].b1;
        PORT_ONLY((&g_8C368994.b34[0])[i] = port_winner(i, g_8C27CBA4[side].team[c].b1);)
        life += g_8C27CBA4[side].team[i].w8;
    }
    g_8C368994.b32 = g_8C27CBA4[side].b5;
    if (g_8C3695D0) {
        f_8C0A49EC(side);
    }
    g_8C368994.l28 = g_8C27CBA4[side].w20;
    full = g_8C27CBA4[side].b5 * 112;
    g_8C368994.l4 = side;
    n = f_8C0A3614(side);
    for (i = 0; i < 3; i++) {
        c = g_8C27CBA4[n].b40[i];
        (&g_8C368994.b37[0])[i] = g_8C27CBA4[n].team[c].b1;
        PORT_ONLY((&g_8C368994.b37[0])[i] = port_beaten(i, g_8C27CBA4[n].team[c].b1);)
    }
    g_8C368994.l8 = (long)(life / full * 100.0f) * 300;
    if (life == full) {
        g_8C368994.l20 = 900000;
    } else {
        g_8C368994.l20 = 0;
    }
    g_8C368994.l16 = g_8C27CBA4[side].b498 * 100000;
    if (g_8C27CB78[0] >= 90) {
        k = 1000;
    } else if (g_8C27CB78[0] >= 80) {
        k = 600;
    } else if (g_8C27CB78[0] >= 60) {
        k = 400;
    } else if (g_8C27CB78[0] >= 40) {
        k = 300;
    } else if (g_8C27CB78[0] >= 20) {
        k = 2000;
    } else if (g_8C27CB78[0] >= 0) {
        k = 100;
    }
    g_8C368994.l12 = g_8C27CB78[0] * k;
    g_8C368994.l24 = g_8C368994.l8 + g_8C368994.l20 + g_8C368994.l16 + g_8C368994.l12;
    if (!g_8C3695D0) {
        g_8C27CBA4[side].l76 += g_8C368994.l24;
    }
}

/* the bonuses of the side or sides that won */
void f_8C0D2DFA(void)
{
    long i;

    switch (g_8C27D394) {
    case 0:
        f_8C0D2B24(0);
        break;
    case 1:
        f_8C0D2B24(1);
        break;
    case 2:
    case 3:
    default:
        for (i = 0; i < 4; i++) {
            if (g_8C27CBA4[i].b10 == 2) {
                f_8C0D2B24(i);
            }
        }
        break;
    }
}

/* SNK's victory demo menu */
void f_8C0D2E94(TASK *t)
{
    f_8C095854();
    f_8C0DB304();
    g_8C3695F4 = 0;
    f_8C079918(f_8C0D2F8A, "MenuDirector", 9, 33, 0);
    f_8C079B32(f_8C0D2EF4, t);
}

/* waits for the menu, then shows the screen it asked for */
void f_8C0D2EF4(TASK *t)
{
    switch (g_8C3695F4) {
    case 1:
        f_8C07A118(f_8C0D1BF8);
        f_8C079B32(f_8C0D2F68, t);
        break;
    case 2:
        f_8C07A118(f_8C0D1CAC);
        f_8C079B32(f_8C0D2F68, t);
        break;
    case 3:
        break;
    case 0:
    default:
        break;
    }
}

void f_8C0D2F68(TASK *t)
{
    g_8C27CAA4 = 255;
    f_8C0DB380();
    f_8C079B50(t);
}

/* the menu's first frame: its lines and their first values */
void f_8C0D2F8A(TASK *t)
{
    MENU *w;
    long i;

    w = t->work;
    w->b0 = 0;
    w->b2 = 0;
    w->b1 = 6;
    for (i = 0; i < 4; i++) {
        w->line[i].b0 = 0;
        w->line[i].b2 = 0;
        w->line[i].b1 = 39;
    }
    for (i = 4; i < 5; i++) {
        w->line[i].b0 = 0;
        w->line[i].b2 = 0;
        w->line[i].b1 = 8;
    }
    for (i = 5; i < 6; i++) {
        w->line[i].b0 = 0;
        w->line[i].b2 = 0;
        w->line[i].b1 = 3;
    }
    for (i = 6; i < 10; i++) {
        w->line[i].b0 = 0;
        w->line[i].b2 = 0;
        w->line[i].b1 = 0;
    }
    f_8C079B32(f_8C0D3104, t);
}

/* the menu, a frame: the fighters of each side, the stage and the kind of victory */
void f_8C0D3104(TASK *t)
{
    char *names[40] = {
        "ASH", "OSWALD", "SHEN", "ELISABETH", "DUOLON", "BENIMARU", "TERRY", "KIM", "DUCK",
        "RYO", "YURI", "KING", "JENET", "GATO", "GRIFFON", "RALF", "CLARK", "WHIP", "ATHENA",
        "KENSOU", "MOMOKO", "VANESSA", "MARY", "RAMON", "MALIN", "KASUMI", "EIJI", "K", "KULA",
        "MAXIMA", "KYO", "IORI", "SHINGO", "GAI", "HAYATE", "ADELHIDE", "SILBER", "JAZU",
        "SHION", "MAGAKI"
    };
    char *stages[9] = {
        "00 CAMBODIA", "01 JAPAN", "02 AMERICA", "03 RUSSIAN", "04 SOUTH", "05 ITALY",
        "06 SPAIN", "07 BOSS1", "08 BOSS2"
    };
    char *modes[4] = { "FGT Victory", "CPU Victory", "VS Victory", "VS LIMIT Victory" };
    long u16;
    long u12;
    MENU *w;
    unsigned short key;
    MENULINE *l;

    key = 0;
    w = t->work;
    key |= f_8C07A52A(0, 2);
    key |= f_8C07A52A(1, 2);
    key |= f_8C07A52A(2, 2);
    key |= f_8C07A52A(3, 2);
    if (key & 1) {
        w->b0--;
    }
    if (key & 2) {
        w->b0++;
    }
    if (w->b0 < w->b2) {
        w->b0 = w->b1;
    }
    if (w->b0 > w->b1) {
        w->b0 = w->b2;
    }
    l = &w->line[w->b0];
    if (key & 4) {
        l->b0--;
    }
    if (key & 8) {
        l->b0++;
    }
    if (l->b0 < l->b2) {
        l->b0 = l->b1;
    }
    if (l->b0 > l->b1) {
        l->b0 = l->b2;
    }
    if (key & 0x2000) {
        if (w->b0 == 6) {
            g_8C3695F4 = 3;
        } else {
            g_8C27CBA4[0].b6 = 1;
            g_8C27CBA4[0].b10 = 128;
            g_8C27CBA4[0].team[0].b1 = w->line[0].b0;
            g_8C27CBA4[0].team[1].b1 = w->line[1].b0;
            g_8C27CBA4[0].team[2].b1 = w->line[2].b0;
            if (w->line[5].b0 == 1) {
                g_8C27CBA4[0].b5 = 1;
            } else {
                g_8C27CBA4[0].b5 = 3;
            }
            if (w->line[5].b0 == 1) {
                switch (g_8C369E13) {
                case 1:
                    g_8C368994.l28 = 9;
                    break;
                case 2:
                    g_8C368994.l28 = 19;
                    break;
                case 3:
                    g_8C368994.l28 = 29;
                    break;
                case 4:
                    g_8C368994.l28 = 0;
                    break;
                case 0:
                    g_8C368994.l28 = 0;
                default:
                    break;
                }
            } else {
                g_8C368994.l28 = 0;
            }
            g_8C27CBA4[0].b40[0] = 0;
            g_8C27CBA4[0].b40[1] = 1;
            g_8C27CBA4[0].b40[2] = 2;
            g_8C27CBA4[1].b6 = 0;
            g_8C27CBA4[1].b10 = 128;
            g_8C27CBA4[1].team[0].b1 = w->line[3].b0;
            g_8C27CBA4[1].team[1].b1 = w->line[3].b0;
            g_8C27CBA4[1].team[2].b1 = w->line[3].b0;
            g_8C27CBA4[1].b40[0] = 0;
            g_8C27CBA4[1].b40[1] = 1;
            g_8C27CBA4[1].b40[2] = 2;
            g_8C27CBA4[2].b6 = 85;
            g_8C27CBA4[3].b6 = 85;
            g_8C2179A0 = w->line[4].b0;
            if (w->line[5].b0 >= 2) {
                g_8C3695F4 = 2;
            } else {
                g_8C3695F4 = 1;
            }
        }
    }
    njPrint(0x10001, "VICTORY DEMO");
    njPrint((w->b0 + 3) | 0x20000, ">");
    njPrint(0x30003, "L :%s", names[w->line[0].b0]);
    njPrint(0x30004, "M :%s", names[w->line[1].b0]);
    njPrint(0x30005, "S :%s", names[w->line[2].b0]);
    njPrint(0x30006, "T :%s", names[w->line[3].b0]);
    njPrint(0x30007, "ST:%s", stages[w->line[4].b0]);
    njPrint(0x30008, "MD:%s", modes[w->line[5].b0]);
    njPrint(0x30009, "Exit");
}

/* nothing calls it */
void f_8C0D3520(void)
{
}
