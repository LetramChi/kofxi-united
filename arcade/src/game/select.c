/* select.c - the selects before a fight: "CharaDirector", the character select (its starting
 * values, the hidden characters the board's play time has unlocked, the computer's random teams),
 * "LeaderDirector", the leader select, and "OrderDirector", the order select; and their data.
 * @base 8C066624 */
#include "kofxi.h"
#include "sprite.h"

/* the port has room for the PS2 version's seven, 41 to 47: their texture is one place before their number */
#ifdef KOFXI_PORT
#define PLACES 48
#define NAME_X(c) (c > 40 ? 752 + 136 * ((c - 41) & 1) : (c % 7) * 136)
#define NAME_Y(c) (c > 40 ? 112 + (c - 41) / 2 * 24 : (c / 7) * 24 + 392)
#define PORT_ROW(c) (c > 40 ? c - 1 : c)
#define PORT_COMMA ,
#define PICTURES 54
#define PICTURE_COUNT port_pictures()
#define PICK port_pick(0)
#else
#define PLACES 40
#define NAME_X(c) (c % 7) * 136
#define NAME_Y(c) (c / 7) * 24 + 392
#define PORT_ROW(c) c
#define PICTURES 47
#define PICTURE_COUNT (sizeof g_8C1280DC / sizeof g_8C1280DC[0])
#define PICK rand() * (40.0f / 32768.0f)
#endif

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    long unk[4];
    void *work;
} TASK;

/* sx's SX_SYSTEM_TIMES: how long the board has been on */
typedef struct {
    unsigned long frame;
    unsigned long over;
    unsigned long count;
} SX_SYSTEM_TIMES;

/* the play time a hidden character needs */
typedef struct {
    unsigned long frame;
    unsigned long over;
    unsigned long unused;
} UNLOCK;

extern char g_8C2179A1;
extern char g_8C27CA9C;
extern unsigned char g_8C27CB70;   /* players */
extern char g_8C27CB71;
extern unsigned char g_8C27CAA4;
extern unsigned char g_8C369E19;
extern long g_8C35B158[1];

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

/* a team member's line in the player state (32 bytes) */
typedef struct {
    unsigned char b0;           /* 0: 1 computer pick, 2 team */
    unsigned char b1;           /* 1: the character, in fighting order */
    char b2;                    /* 2 */
    char b3;                    /* 3 */
    unsigned char b4;           /* 4: the character */
    unsigned char b5;           /* 5 */
    unsigned char b6;           /* 6 */
    char unk7[9];
    unsigned char b16;          /* 16 */
    char unk17[15];
} MEMBER;

/* KOF XI's player state (504 bytes) */
typedef struct {
    char unk0;
    unsigned char b1;           /* 1: the leader, 0-2 */
    unsigned char b2;           /* 2 */
    char unk3[2];
    unsigned char b5;           /* 5: how the team was made */
    char unk6[4];
    unsigned char b10;          /* 10 */
    char unk11[29];
    unsigned char b40[3];       /* 40 */
    char unk43[25];
    long l68;                   /* 68 */
    long l72;                   /* 72 */
    long l76;                   /* 76 */
    unsigned char f80;          /* 80: bit 1 a human plays */
    char unk81[171];
    MEMBER team[3];             /* 252 */
    char unk348[156];
} PLAYER;

extern PLAYER g_8C27CBA4[4];
/* the board's settings: bits 0-6 every hidden character, bit 7 ... */
extern unsigned long g_8C35AB40[];

/* a character on the select's grid (10 bytes) */
typedef struct {
    signed char b0;             /* 0: -1 hidden */
    char b1;
    short x;                    /* 2 */
    short y;                    /* 4 */
    unsigned char up;           /* 6 */
    unsigned char down;         /* 7 */
    unsigned char left;         /* 8 */
    unsigned char right;        /* 9 */
} GRID;

/* the work areas of the select's tasks */
typedef struct {
    long player;                /* 0 */
    unsigned short w4;          /* 4: the character under the cursor */
    unsigned short w6;          /* 6: how many are picked */
    short w8;                   /* 8: a wait before the next move sound */
    short w10;                  /* 10: inputs saved while it was not this player's turn */
    unsigned char b12;          /* 12: 0 pick, 1 random, 2 a whole team */
    unsigned char sel[3];       /* 13 */
    unsigned char how[3];       /* 16 */
    unsigned char b19;          /* 19: frames */
    short x;                    /* 20 */
    short y;                    /* 22 */
    float z;                    /* 24 */
} CURSOR_WORK;

/* the sprites a task collects in a frame, drawn at once by f_8C0941BC */
typedef struct {
    long count;
    void *ptr;
    char data[576];
} BATCH;

typedef struct {
    short u;
    short v;
} TEXPOS;

typedef struct {
    long player;                /* 0 */
    short w4;                   /* 4 */
    short w6;                   /* 6 */
    float z;                    /* 8 */
} PANEL_WORK;

typedef struct {
    long player;                /* 0 */
    long l4;                    /* 4: an angle, 0-359 */
    short w8;                   /* 8 */
    short w10;                  /* 10 */
    float z;                    /* 12 */
} FACE_WORK;

TASK *f_8C079918(void (*func)(TASK *t), const char *name, long a, long b, long c);
void f_8C079B32(void (*func)(TASK *t), TASK *t);
void f_8C079B50(TASK *t);
void f_8C060B48(void);
void f_8C060BF8(long a, long b, NJS_TEXLIST *tl, void *c, void *d, long e, long f);
long f_8C091E82(void);
void f_8C091F22(NJS_TEXLIST *tl);
void f_8C0A9CB8(void);
long f_8C0BD75E(char *name);
void f_8C0BEB70(void *p);
void f_8C0BEB96(void);
short f_8C0BEBCA(void *p, long n);
void *f_8C0EBEEC(long h);
void f_8C095750(void);
void f_8C0A1D8E(void);
void f_8C0A2060(long id, long n);
void f_8C0CFE40(long a, long b, long pal);
float f_8C0610EC(long i, long slot);
void f_8C060FF2(void);
TASK *f_8C06154C(long i, long mode, long slot);
void f_8C061622(long i, long slot);
long f_8C06175A(long i, long slot);
long f_8C0617A4(long i, long slot);
void f_8C067C98(TASK *t);
void f_8C068B40(TASK *t);
void f_8C068E1C(TASK *t);
void f_8C069364(TASK *t);
void njSetTexture(NJS_TEXLIST *tl);
void njSetPaletteMode(unsigned long mode);
void njSetPaletteBankNum(unsigned long bank, long n);
void njSetTextureName(NJS_TEXNAME *texname, void *addr, unsigned long globalIndex,
                      unsigned long attr);
void f_8C07A118(void (*func)(TASK *t));
void f_8C06793C(void);
void f_8C0699BC(TASK *t);
void f_8C066C00(TASK *t);
void f_8C066AB8(TASK *t);
void f_8C081BE8(TASK *t);
void f_8C085704(void);
void f_8C095800(void);
void f_8C0950CC(long n);
void f_8C095854(void);
void f_8C0DB304(void);
void f_8C0DB380(void);
void sxSysGetTimes(SX_SYSTEM_TIMES *out);
int rand(void);

void f_8C066646(long check);
void f_8C0666F0(long unused);
void f_8C0668E4(TASK *t);
void f_8C066974(TASK *t);
void f_8C066992(TASK *t);
void f_8C0669EE(TASK *t);
void f_8C066BCC(TASK *t);
void f_8C066F5E(TASK *t);
void f_8C067658(void);
long f_8C0676C0(void);
short f_8C0679F0(long player, unsigned short c, long dir);
long f_8C06779C(long player, unsigned short c, long check);
void f_8C06793C(void);
unsigned short f_8C07A47E(long player, long kind);
char f_8C06E2B4(unsigned short in);
char f_8C06E138(char c, char a);
void f_8C06DE4C(void *batch, short n, short x, short y, float z, float sx, float sy,
                unsigned short u, unsigned short v, short w, short h, char a4, unsigned short a5,
                char a6, short tw, short th, long c0, long c1, long c2, long c3);
void f_8C0941BC(void *data, long count, short x, short y, float z);
void f_8C06DF92(void *batch, short n, short x, short y, float z, float sx, float sy,
                unsigned short u, unsigned short v, short w, short h, char a4, unsigned short a5,
                char a6, short tw, short th, long c0, long c1, long c2, long c3, short cx, short cy,
                short a76, short a80, short a84, short a88, long a92);
extern unsigned char g_8C369E14;
void njReleaseTexture(NJS_TEXLIST *texlist);
void f_8C060E54(void);
void f_8C0BEC9C(void);

/* one quad of a draw batch (96 bytes) */
typedef struct {
    short n;                    /* 0 */
    short x;                    /* 2 */
    short y;                    /* 4 */
    short unk6;
    float z;                    /* 8 */
    short u;                    /* 12 */
    short v;                    /* 14 */
    short w;                    /* 16 */
    short h;                    /* 18 */
    char flags;                 /* 20 */
    char b21;                   /* 21 */
    short unk22;
    float sx;                   /* 24 */
    float sy;                   /* 28 */
    short tw;                   /* 32 */
    short th;                   /* 34 */
    long col[4];                /* 36 */
    long l52;                   /* 52 */
    long l56;                   /* 56 */
    long l60;                   /* 60 */
    long l64;                   /* 64 */
    float cx;                   /* 68 */
    float cy;                   /* 72 */
    float f76;                  /* 76 */
    long l80;                   /* 80 */
    long l84;                   /* 84 */
    long l88;                   /* 88 */
    long l92;                   /* 92 */
} QUAD_ENTRY;

/* the head of a draw batch: the quads so far and where they go */
typedef struct {
    long count;
    QUAD_ENTRY *ptr;
} QBATCH;

/* the work areas of the leader select's tasks */
typedef struct {
    unsigned char player;       /* 0 */
    char state;                 /* 1: 48 when the leader is chosen */
    char unk2[2];
    long l4;                    /* 4 */
    unsigned char spr;          /* 8: the sprite of the leader's portrait */
} LFACE_WORK;

typedef struct {
    unsigned char player;       /* 0 */
    char b1;                    /* 1 */
    char b2;                    /* 2 */
} LCURSOR_WORK;

typedef struct {
    unsigned char player;       /* 0 */
    char b1;                    /* 1 */
    char unk2[2];
    short x;                    /* 4 */
    short y;                    /* 6 */
    float z;                    /* 8 */
    char unk12[132];
    short w144;                 /* 144 */
    char b146;                  /* 146 */
} LPANEL_WORK;

typedef struct {
    long player;                /* 0 */
    long slot;                  /* 4 */
    long l8;                    /* 8 */
    long l12;                   /* 12 */
    long l16;                   /* 16 */
    long l20;                   /* 20 */
    long unk24;
    long l28;                   /* 28 */
    long l32;                   /* 32 */
    long blink;                 /* 36 */
    short x;                    /* 40 */
    short y;                    /* 42 */
    float z;                    /* 44 */
} LMEMBER_WORK;

/* the order select's tasks */
typedef struct {
    unsigned char player;       /* 0 */
    char state;                 /* 1: 50 when the order is in */
    char unk2[2];
    long l4;                    /* 4 */
    long spr;                   /* 8: the sprite it waits on */
} OFACE_WORK;

typedef struct {
    unsigned char player;       /* 0 */
    char b1;                    /* 1: members placed so far */
    unsigned char b2;           /* 2: the buttons used, a bit each */
    char b3;                    /* 3: 1 when done */
    unsigned char b4;           /* 4: bit 7 a random order, 0-5 which */
} OCURSOR_WORK;

extern unsigned long g_8C35AB38[];    /* the board's settings */
extern char g_8C27CA9D;
void f_8C06E0F2(TASK *t);
void f_8C06CAE0(TASK *t);
void f_8C06C984(TASK *t);
void f_8C06CA7C(TASK *t);
void f_8C06D068(TASK *t);
void f_8C06D89C(TASK *t);
void f_8C079850(void);
void f_8C07A156(const char *name);
void f_8C0A0906(void);
void f_8C0A9C54(void);
void f_8C0C9FAC(TASK *t);
void f_8C0CA038(TASK *t);
void f_8C066624(void);
void f_8C06C91C(TASK *t);
void f_8C094958(long player);
void f_8C06ABE8(long player, short c);
void f_8C0A2038(void);
void f_8C06A218(TASK *t);
void njSetBackColor(unsigned long c1, unsigned long c2, unsigned long c3);
void f_8C061388(void);
void f_8C06ACF4(TASK *t);
void f_8C06B1E0(TASK *t);
void f_8C06B4A2(TASK *t);
void f_8C06B886(TASK *t);
void f_8C06B94C(TASK *t);
void f_8C06C2A4(TASK *t);
void f_8C079A54(TASK *t);
void f_8C0B9354(void);
void f_8C069AD0(TASK *t);
void f_8C069A84(TASK *t);
void f_8C069AB0(TASK *t);

/* the computer's teams: 11 teams of three, then 7 characters alone */
char g_8C1280A4[18][3] = {
    { 0, 1, 2 }, { 3, 4, 5 }, { 6, 7, 8 }, { 9, 10, 11 }, { 12, 13, 14 }, { 15, 16, 17 },
    { 18, 19, 20 }, { 21, 22, 23 }, { 24, 25, 26 }, { 27, 28, 29 }, { 30, 31, 32 },
    { 33, -1, -1 }, { 34, -1, -1 }, { 35, -1, -1 }, { 36, -1, -1 }, { 37, -1, -1 },
    { 38, -1, -1 }, { 39, -1, -1 },
};

/* the character select's 47 texture files */
char *g_8C1280DC[PICTURES] = {
    "ps_000.lz", "ps_001_1p.lz", "ps_001_2p.lz", "ps_002_1p_1.lz", "ps_002_1p_2.lz",
    "ps_002_2p_1.lz", "ps_002_2p_2.lz", "ps_c_00.lz", "ps_c_01.lz", "ps_c_02.lz", "ps_c_03.lz",
    "ps_c_04.lz", "ps_c_05.lz", "PS_C_06.lz", "ps_c_07.lz", "ps_c_08.lz", "ps_c_09.lz",
    "ps_c_0a.lz", "ps_c_0b.lz", "ps_c_0c.lz", "ps_c_0d.lz", "PS_C_0E.lz", "ps_c_0f.lz",
    "ps_c_10.lz", "ps_c_11.lz", "ps_c_12.lz", "ps_c_13.lz", "ps_c_14.lz", "ps_c_15.lz",
    "ps_c_16.lz", "ps_c_17.lz", "ps_c_18.lz", "ps_c_19.lz", "ps_c_1a.lz", "ps_c_1b.lz",
    "ps_c_1c.lz", "ps_c_1d.lz", "ps_c_1e.lz", "ps_c_1f.lz", "ps_c_20.lz", "ps_c_21.lz",
    "ps_c_22.lz", "ps_c_23.lz", "ps_c_24.lz", "ps_c_25.lz", "ps_c_26.lz", "ps_c_27.lz",
    PORT_ONLY("ps_c_29.lz" PORT_COMMA "ps_c_2a.lz" PORT_COMMA "ps_c_2b.lz" PORT_COMMA "ps_c_2c.lz" PORT_COMMA "ps_c_2d.lz" PORT_COMMA "ps_c_2e.lz" PORT_COMMA "ps_c_2f.lz")
};

/* the select's grid: the 40 places, where they are drawn and where each direction leads */
GRID g_8C128198[PLACES] = {
    { 0, 0, 10, 377, 27, 27, 39, 1 }, { 0, 0, 48, 363, 28, 28, 0, 2 },
    { 0, 0, 86, 377, 29, 29, 1, 6 }, { 0, 0, 514, 377, 18, 18, 11, 4 },
    { 0, 0, 552, 363, 19, 19, 3, 5 }, { 0, 0, 590, 377, 20, 20, 4, 35 },
    { 0, 0, 136, 377, 12, 12, 2, 7 }, { 0, 0, 174, 363, 13, 13, 6, 8 },
    { 0, 0, 212, 377, 14, 14, 7, 21 }, { 0, 0, 388, 377, 24, 24, 23, 10 },
    { 0, 0, 426, 363, 25, 25, 9, 11 }, { 0, 0, 464, 377, 26, 26, 10, 3 },
    { 0, 0, 136, 417, 6, 6, 29, 13 }, { 0, 0, 174, 403, 7, 7, 12, 14 },
    { 0, 0, 212, 417, 8, 8, 13, 15 }, { 0, 0, 262, 417, 21, 30, 14, 16 },
    { 0, 0, 300, 403, 22, 31, 15, 17 }, { 0, 0, 338, 417, 23, 32, 16, 24 },
    { 0, 0, 514, 417, 3, 3, 26, 19 }, { 0, 0, 552, 403, 4, 4, 18, 20 },
    { 0, 0, 590, 417, 5, 5, 19, 27 }, { 0, 0, 262, 377, 30, 15, 8, 22 },
    { 0, 0, 300, 363, 31, 16, 21, 23 }, { 0, 0, 338, 377, 32, 17, 22, 9 },
    { 0, 0, 388, 417, 9, 9, 17, 25 }, { 0, 0, 426, 403, 10, 10, 24, 26 },
    { 0, 0, 464, 417, 11, 11, 25, 18 }, { 0, 0, 10, 417, 0, 0, 20, 28 },
    { 0, 0, 48, 403, 1, 1, 27, 29 }, { 0, 0, 86, 417, 2, 2, 28, 12 },
    { 0, 0, 262, 337, 15, 21, 32, 31 }, { 0, 0, 300, 323, 16, 22, 30, 32 },
    { 0, 0, 338, 337, 17, 23, 31, 30 }, { 1, 0, 700, 297, 33, 33, 35, 34 },
    { 2, 0, 700, 297, 34, 34, 33, 36 }, { 3, 0, 700, 283, 35, 35, 5, 33 },
    { 4, 0, 700, 257, 36, 36, 34, 37 }, { 5, 0, 700, 257, 37, 37, 36, 38 },
    { 6, 0, 700, 337, 38, 38, 37, 39 }, { 7, 0, 700, 337, 39, 39, 38, 0 },
};

/* each character's small portrait on the select's texture */
TEXPOS g_8C128328[PLACES] = {
    { 0, 616 }, { 56, 616 }, { 112, 616 }, { 168, 616 }, { 224, 616 }, { 280, 616 }, { 336, 616 },
    { 392, 616 }, { 448, 616 }, { 504, 616 }, { 560, 616 }, { 616, 616 }, { 672, 616 },
    { 728, 616 }, { 784, 616 }, { 840, 616 }, { 896, 616 }, { 952, 616 }, { 0, 672 }, { 56, 672 },
    { 112, 672 }, { 168, 672 }, { 224, 672 }, { 280, 672 }, { 336, 672 }, { 392, 672 },
    { 448, 672 }, { 504, 672 }, { 560, 672 }, { 616, 672 }, { 672, 672 }, { 728, 672 },
    { 784, 672 }, { 840, 672 }, { 896, 672 }, { 952, 672 }, { 0, 728 }, { 56, 728 }, { 112, 728 },
    { 168, 728 },
#ifdef KOFXI_PORT
    { 0, 0 }, { 280, 728 }, { 336, 728 }, { 392, 728 }, { 448, 728 }, { 504, 728 }, { 560, 728 }, { 616, 728 },
#endif
};

/* the same, for a hidden character still locked */
TEXPOS g_8C1283C8[40] = {
    { 0, 888 }, { 56, 888 }, { 112, 888 }, { 168, 888 }, { 224, 888 }, { 280, 888 }, { 336, 888 },
    { 392, 888 }, { 448, 888 }, { 504, 888 }, { 560, 888 }, { 616, 888 }, { 672, 888 },
    { 728, 888 }, { 784, 888 }, { 840, 888 }, { 896, 888 }, { 952, 888 }, { 0, 944 }, { 56, 944 },
    { 112, 944 }, { 168, 944 }, { 224, 944 }, { 280, 944 }, { 336, 944 }, { 392, 944 },
    { 448, 944 }, { 504, 944 }, { 560, 944 }, { 616, 944 }, { 672, 944 }, { 728, 944 },
    { 784, 944 }, { 840, 944 }, { 896, 944 }, { 952, 944 }, { 224, 728 }, { 280, 728 },
    { 336, 728 }, { 392, 728 },
};

/* the sizes of the character select's 47 textures */
TEXSIZE g_8C128468[PICTURES] = {
    { 1024, 1024 }, { 64, 64 }, { 64, 64 }, { 64, 64 }, { 64, 64 }, { 64, 64 }, { 64, 64 },
    { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 },
    { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 },
    { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 },
    { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 },
    { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 },
    { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 },
    { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 },
#ifdef KOFXI_PORT
    { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 }, { 256, 256 },
#endif
};

/* the character select's sprite frames */
FRAME g_8C128524[200] = {
    { 0, 0, 0, 0, 0, 8, 16 }, { 0, 0, 0, 8, 0, 368, 368 }, { 0, 0, 0, 384, 0, 368, 368 },
    { 0, 0, 0, 904, 16, 120, 16 }, { 0, 0, 0, 752, 48, 272, 40 }, { 0, 0, 0, 856, 0, 40, 40 },
    { 0, 0, 0, 760, 0, 40, 40 }, { 0, 0, 0, 808, 0, 40, 40 }, { 0, 0, 0, 0, 24, 8, 24 },
    { 0, 0, 0, 904, 0, 72, 16 }, { 0, 0, 0, 0, 376, 24, 16 }, { 0, 0, 0, 24, 376, 24, 16 },
    { 0, 0, 0, 48, 376, 24, 16 }, { 0, 0, 0, 72, 376, 24, 16 }, { 0, 0, 0, 96, 376, 24, 16 },
    { 0, 0, 0, 120, 376, 24, 16 }, { 0, 0, 0, 144, 376, 24, 16 }, { 0, 0, 0, 168, 376, 24, 16 },
    { 0, 0, 0, 192, 376, 24, 16 }, { 0, 0, 0, 216, 376, 24, 16 }, { 0, 0, 0, 240, 376, 24, 16 },
    { 0, 0, 0, 264, 376, 24, 16 }, { 0, 0, 0, 288, 376, 24, 16 }, { 0, 0, 0, 312, 376, 24, 16 },
    { 0, 0, 0, 336, 376, 24, 16 }, { 0, 0, 0, 360, 376, 24, 16 }, { 0, 0, 0, 384, 376, 24, 16 },
    { 0, 0, 0, 408, 376, 24, 16 }, { 0, 0, 0, 432, 376, 24, 16 }, { 0, 0, 0, 456, 376, 24, 16 },
    { 0, 0, 0, 480, 376, 24, 16 }, { 0, 0, 0, 0, 392, 136, 24 }, { 0, 0, 0, 136, 392, 136, 24 },
    { 0, 0, 0, 272, 392, 136, 24 }, { 0, 0, 0, 408, 392, 136, 24 }, { 0, 0, 0, 544, 392, 136, 24 },
    { 0, 0, 0, 680, 392, 136, 24 }, { 0, 0, 0, 816, 392, 136, 24 }, { 0, 0, 0, 0, 416, 136, 24 },
    { 0, 0, 0, 136, 416, 136, 24 }, { 0, 0, 0, 272, 416, 136, 24 }, { 0, 0, 0, 408, 416, 136, 24 },
    { 0, 0, 0, 544, 416, 136, 24 }, { 0, 0, 0, 680, 416, 136, 24 }, { 0, 0, 0, 816, 416, 136, 24 },
    { 0, 0, 0, 0, 440, 136, 24 }, { 0, 0, 0, 136, 440, 136, 24 }, { 0, 0, 0, 272, 440, 136, 24 },
    { 0, 0, 0, 408, 440, 136, 24 }, { 0, 0, 0, 544, 440, 136, 24 }, { 0, 0, 0, 680, 440, 136, 24 },
    { 0, 0, 0, 816, 440, 136, 24 }, { 0, 0, 0, 0, 464, 136, 24 }, { 0, 0, 0, 136, 464, 136, 24 },
    { 0, 0, 0, 272, 464, 136, 24 }, { 0, 0, 0, 408, 464, 136, 24 }, { 0, 0, 0, 544, 464, 136, 24 },
    { 0, 0, 0, 680, 464, 136, 24 }, { 0, 0, 0, 816, 464, 136, 24 }, { 0, 0, 0, 0, 488, 136, 24 },
    { 0, 0, 0, 136, 488, 136, 24 }, { 0, 0, 0, 272, 488, 136, 24 }, { 0, 0, 0, 408, 488, 136, 24 },
    { 0, 0, 0, 544, 488, 136, 24 }, { 0, 0, 0, 680, 488, 136, 24 }, { 0, 0, 0, 816, 488, 136, 24 },
    { 0, 0, 0, 0, 512, 136, 24 }, { 0, 0, 0, 136, 512, 136, 24 }, { 0, 0, 0, 272, 512, 136, 24 },
    { 0, 0, 0, 408, 512, 136, 24 }, { 0, 0, 0, 544, 512, 136, 24 }, { 0, 0, 0, 680, 512, 136, 24 },
    { 0, 0, 0, 816, 512, 136, 24 }, { 0, 0, 0, 0, 536, 40, 40 }, { 0, 0, 0, 40, 536, 40, 40 },
    { 0, 0, 0, 80, 536, 40, 40 }, { 0, 0, 0, 120, 536, 40, 40 }, { 0, 0, 0, 160, 536, 40, 40 },
    { 0, 0, 0, 200, 536, 40, 40 }, { 0, 0, 0, 240, 536, 40, 40 }, { 0, 0, 0, 280, 536, 40, 40 },
    { 0, 0, 0, 320, 536, 40, 40 }, { 0, 0, 0, 360, 536, 40, 40 }, { 0, 0, 0, 400, 536, 40, 40 },
    { 0, 0, 0, 440, 536, 40, 40 }, { 0, 0, 0, 480, 536, 40, 40 }, { 0, 0, 0, 520, 536, 40, 40 },
    { 0, 0, 0, 560, 536, 40, 40 }, { 0, 0, 0, 600, 536, 40, 40 }, { 0, 0, 0, 640, 536, 40, 40 },
    { 0, 0, 0, 680, 536, 40, 40 }, { 0, 0, 0, 720, 536, 40, 40 }, { 0, 0, 0, 760, 536, 40, 40 },
    { 0, 0, 0, 800, 536, 40, 40 }, { 0, 0, 0, 840, 536, 40, 40 }, { 0, 0, 0, 880, 536, 40, 40 },
    { 0, 0, 0, 920, 536, 40, 40 }, { 0, 0, 0, 960, 536, 40, 40 }, { 0, 0, 0, 0, 576, 40, 40 },
    { 0, 0, 0, 40, 576, 40, 40 }, { 0, 0, 0, 80, 576, 40, 40 }, { 0, 0, 0, 120, 576, 40, 40 },
    { 0, 0, 0, 160, 576, 40, 40 }, { 0, 0, 0, 200, 576, 40, 40 }, { 0, 0, 0, 240, 576, 40, 40 },
    { 0, 0, 0, 280, 576, 40, 40 }, { 0, 0, 0, 320, 576, 40, 40 }, { 0, 0, 0, 360, 576, 40, 40 },
    { 0, 0, 0, 400, 576, 40, 40 }, { 0, 0, 0, 440, 576, 40, 40 }, { 0, 0, 0, 480, 576, 40, 40 },
    { 0, 0, 0, 520, 576, 40, 40 }, { 0, 0, 0, 560, 576, 40, 40 }, { 0, 0, 7, 0, 0, 256, 256 },
    { 0, 0, 12, 0, 0, 256, 256 }, { 0, 0, 0, 0, 616, 56, 56 }, { 0, 0, 0, 56, 616, 56, 56 },
    { 0, 0, 0, 112, 616, 56, 56 }, { 0, 0, 0, 168, 616, 56, 56 }, { 0, 0, 0, 224, 616, 56, 56 },
    { 0, 0, 0, 280, 616, 56, 56 }, { 0, 0, 0, 336, 616, 56, 56 }, { 0, 0, 0, 392, 616, 56, 56 },
    { 0, 0, 0, 448, 616, 56, 56 }, { 0, 0, 0, 504, 616, 56, 56 }, { 0, 0, 0, 560, 616, 56, 56 },
    { 0, 0, 0, 616, 616, 56, 56 }, { 0, 0, 0, 672, 616, 56, 56 }, { 0, 0, 0, 728, 616, 56, 56 },
    { 0, 0, 0, 784, 616, 56, 56 }, { 0, 0, 0, 840, 616, 56, 56 }, { 0, 0, 0, 896, 616, 56, 56 },
    { 0, 0, 0, 952, 616, 56, 56 }, { 0, 0, 0, 0, 672, 56, 56 }, { 0, 0, 0, 56, 672, 56, 56 },
    { 0, 0, 0, 112, 672, 56, 56 }, { 0, 0, 0, 168, 672, 56, 56 }, { 0, 0, 0, 224, 672, 56, 56 },
    { 0, 0, 0, 280, 672, 56, 56 }, { 0, 0, 0, 336, 672, 56, 56 }, { 0, 0, 0, 392, 672, 56, 56 },
    { 0, 0, 0, 448, 672, 56, 56 }, { 0, 0, 0, 504, 672, 56, 56 }, { 0, 0, 0, 560, 672, 56, 56 },
    { 0, 0, 0, 616, 672, 56, 56 }, { 0, 0, 0, 672, 672, 56, 56 }, { 0, 0, 0, 728, 672, 56, 56 },
    { 0, 0, 0, 784, 672, 56, 56 }, { 0, 0, 0, 840, 672, 56, 56 }, { 0, 0, 0, 896, 672, 56, 56 },
    { 0, 0, 0, 952, 672, 56, 56 }, { 0, 0, 0, 0, 728, 56, 56 }, { 0, 0, 0, 56, 728, 56, 56 },
    { 0, 0, 0, 112, 728, 56, 56 }, { 0, 0, 0, 168, 728, 56, 56 }, { 0, 0, 0, 0, 808, 40, 40 },
    { 0, 0, 0, 40, 808, 40, 40 }, { 0, 0, 0, 80, 808, 40, 40 }, { 0, 0, 0, 120, 808, 40, 40 },
    { 0, 0, 0, 160, 808, 40, 40 }, { 0, 0, 0, 200, 808, 40, 40 }, { 0, 0, 0, 240, 808, 40, 40 },
    { 0, 0, 0, 280, 808, 40, 40 }, { 0, 0, 0, 320, 808, 40, 40 }, { 0, 0, 0, 360, 808, 40, 40 },
    { 0, 0, 0, 400, 808, 40, 40 }, { 0, 0, 0, 440, 808, 40, 40 }, { 0, 0, 0, 480, 808, 40, 40 },
    { 0, 0, 0, 520, 808, 40, 40 }, { 0, 0, 0, 560, 808, 40, 40 }, { 0, 0, 0, 600, 808, 40, 40 },
    { 0, 0, 0, 640, 808, 40, 40 }, { 0, 0, 0, 680, 808, 40, 40 }, { 0, 0, 0, 720, 808, 40, 40 },
    { 0, 0, 0, 760, 808, 40, 40 }, { 0, 0, 0, 800, 808, 40, 40 }, { 0, 0, 0, 840, 808, 40, 40 },
    { 0, 0, 0, 880, 808, 40, 40 }, { 0, 0, 0, 920, 808, 40, 40 }, { 0, 0, 0, 960, 808, 40, 40 },
    { 0, 0, 0, 0, 848, 40, 40 }, { 0, 0, 0, 40, 848, 40, 40 }, { 0, 0, 0, 80, 848, 40, 40 },
    { 0, 0, 0, 120, 848, 40, 40 }, { 0, 0, 0, 160, 848, 40, 40 }, { 0, 0, 0, 200, 848, 40, 40 },
    { 0, 0, 0, 240, 848, 40, 40 }, { 0, 0, 0, 280, 848, 40, 40 }, { 0, 0, 0, 320, 848, 40, 40 },
    { 0, 0, 0, 360, 848, 40, 40 }, { 0, 0, 0, 400, 848, 40, 40 }, { 0, 0, 0, 440, 848, 40, 40 },
    { 0, 0, 0, 480, 848, 40, 40 }, { 0, 0, 0, 520, 848, 40, 40 }, { 0, 0, 0, 560, 848, 40, 40 },
    { 0, 0, 3, 0, 0, 64, 64 }, { 0, 0, 5, 0, 0, 64, 64 }, { 0, 0, 0, 752, 88, 16, 16 },
    { 0, 0, 1, 0, 0, 64, 64 }, { 0, 0, 2, 0, 0, 64, 64 },
};

char *g_8C129014 = "PlayerSelect_Movie.Mdp";

/* the sizes of the leader and order select's 7 textures */
TEXSIZE g_8C129018[7] = {
    { 1024, 1024 }, { 128, 128 }, { 128, 128 }, { 128, 128 }, { 128, 128 }, { 128, 128 },
    { 128, 128 },
};

/* the leader and order select's sprite frames */
FRAME g_8C129034[69] = {
    { 0, 0, 0, 0, 0, 200, 200 }, { 0, 0, 0, 208, 48, 96, 80 }, { 0, 0, 0, 208, 136, 112, 16 },
    { 0, 0, 0, 208, 160, 24, 24 }, { 0, 0, 0, 240, 160, 8, 24 }, { 0, 0, 0, 256, 160, 8, 16 },
    { 0, 0, 0, 376, 0, 192, 24 }, { 0, 0, 0, 288, 32, 248, 16 }, { 0, 0, 0, 312, 56, 64, 24 },
    { 0, 0, 0, 416, 56, 104, 24 }, { 0, 0, 0, 312, 88, 184, 8 }, { 0, 0, 0, 376, 56, 40, 24 },
    { 0, 0, 0, 312, 104, 40, 24 }, { 0, 0, 0, 360, 104, 40, 24 }, { 0, 0, 0, 408, 104, 112, 24 },
    { 0, 0, 0, 328, 136, 56, 8 }, { 0, 0, 0, 272, 152, 56, 56 }, { 0, 0, 0, 336, 152, 64, 56 },
    { 0, 0, 0, 408, 152, 64, 56 }, { 0, 0, 0, 576, 0, 168, 24 }, { 0, 0, 0, 752, 0, 168, 24 },
    { 0, 0, 0, 544, 32, 120, 24 }, { 0, 0, 0, 672, 32, 120, 24 }, { 0, 0, 0, 528, 64, 176, 24 },
    { 0, 0, 0, 712, 64, 176, 24 }, { 0, 0, 0, 528, 96, 168, 24 }, { 0, 0, 0, 704, 96, 168, 24 },
    { 0, 0, 0, 528, 128, 120, 24 }, { 0, 0, 0, 656, 128, 120, 24 }, { 0, 0, 0, 528, 160, 176, 24 },
    { 0, 0, 0, 712, 160, 176, 24 }, { 0, 0, 0, 0, 208, 144, 144 }, { 0, 0, 0, 152, 208, 144, 144 },
    { 0, 0, 0, 304, 208, 144, 144 }, { 0, 0, 0, 456, 208, 144, 144 },
    { 0, 0, 0, 608, 208, 144, 144 }, { 0, 0, 0, 760, 208, 144, 144 },
    { 0, 0, 0, 0, 360, 144, 144 }, { 0, 0, 0, 152, 360, 144, 144 },
    { 0, 0, 0, 304, 360, 144, 144 }, { 0, 0, 0, 456, 360, 144, 144 },
    { 0, 0, 0, 608, 360, 144, 144 }, { 0, 0, 0, 760, 360, 144, 144 },
    { 0, 0, 0, 0, 512, 144, 144 }, { 0, 0, 0, 0, 664, 176, 360 }, { 0, 0, 0, 174, 664, 176, 360 },
    { 0, 0, 0, 152, 512, 144, 144 }, { 0, 0, 0, 304, 512, 144, 144 },
    { 0, 0, 0, 456, 512, 144, 144 }, { 0, 0, 0, 360, 664, 584, 136 },
    { 0, 0, 0, 360, 800, 560, 136 }, { 0, 0, 1, 0, 0, 128, 128 }, { 0, 0, 2, 0, 0, 128, 128 },
    { 0, 0, 3, 0, 0, 128, 128 }, { 0, 0, 4, 0, 0, 128, 128 }, { 0, 0, 5, 0, 0, 128, 128 },
    { 0, 0, 6, 0, 0, 128, 128 }, { 0, 0, 0, 208, 0, 16, 16 }, { 0, 0, 0, 224, 0, 16, 16 },
    { 0, 0, 0, 240, 0, 16, 16 }, { 0, 0, 0, 256, 0, 16, 16 }, { 0, 0, 0, 272, 0, 16, 16 },
    { 0, 0, 0, 288, 0, 16, 16 }, { 0, 0, 0, 304, 0, 16, 16 }, { 0, 0, 0, 320, 0, 16, 16 },
    { 0, 0, 0, 336, 0, 16, 16 }, { 0, 0, 0, 352, 0, 16, 16 }, { 0, 0, 0, 208, 24, 72, 16 },
    { 0, 0, 1, 0, 0, 1536, 704 },
};

/* the leader and order select's portraits, by character (0 none) */
char *g_8C1293FC[PORT_ONLY(7 +) 42] = {
    "od_000.lz", "od_c_00.lz", "od_c_01.lz", "od_c_02.lz", "od_c_03.lz", "od_c_04.lz",
    "od_c_05.lz", "od_c_06.lz", "od_c_07.lz", "od_c_08.lz", "od_c_09.lz", "od_c_0a.lz",
    "od_c_0b.lz", "od_c_0c.lz", "od_c_0d.lz", "od_c_0e.lz", "od_c_0f.lz", "od_c_10.lz",
    "od_c_11.lz", "od_c_12.lz", "od_c_13.lz", "od_c_14.lz", "od_c_15.lz", "od_c_16.lz",
    "od_c_17.lz", "od_c_18.lz", "od_c_19.lz", "od_c_1a.lz", "od_c_1b.lz", "od_c_1c.lz",
    "od_c_1d.lz", "od_c_1e.lz", "od_c_1f.lz", "od_c_20.lz", "od_c_21.lz", "od_c_22.lz",
    "od_c_23.lz", "od_c_24.lz", "od_c_25.lz", "od_c_26.lz", "od_c_27.lz", "od_c_FF.lz",
#ifdef KOFXI_PORT
    "od_c_29.lz", "od_c_2a.lz", "od_c_2b.lz", "od_c_2c.lz", "od_c_2d.lz", "od_c_2e.lz", "od_c_2f.lz",
#endif
};

/* the file's variables, in the order they have in RAM (8C18EF28-8C18F444) */
short g_8C18EF28[2];
short g_8C18EF2C[2];
TASK *g_8C18EF30[2];
TASK *g_8C18EF38[2][3];
TASK *g_8C18EF50[2];
TASK *g_8C18EF58[2];
TASK *g_8C18EF60[2];
TASK *g_8C18EF68[2];
TASK *g_8C18EF70[2];
TASK *g_8C18EF78[2];
unsigned char g_8C18EF80;
unsigned short g_8C18EF82[9][4][3];
char g_8C18F05A[64];                    /* the computer's picks so far */
unsigned char g_8C18F09A;               /* the hidden characters unlocked, a bit each */
void *g_8C18F09C[47];
unsigned char g_8C18F158;               /* frames */
unsigned char g_8C18F159[2];            /* each player's slot, bit 7 when just chosen */
unsigned char g_8C18F15B[3];            /* each slot: 255 free, else the player in it */
unsigned char g_8C18F15E[4];
unsigned char g_8C18F162[4];
unsigned short g_8C18F166[4][3];
short g_8C18F17E[2];                    /* the select's time: seconds, frames */
short g_8C18F182;
long g_8C18F184;
long g_8C18F188;
void *g_8C18F18C[7];
NJS_TEXNAME g_8C18F1A8[7];
unsigned char g_8C18F1FC;
char g_8C18F1FD;
unsigned char g_8C18F1FE;
char g_8C18F1FF;                        /* set when both orders are in */
char g_8C18F200[4];                     /* each player: 1 a human picks the leader */
long g_8C18F204;
NJS_TEXNAME g_8C18F208[47];
long g_8C18F43C;
unsigned char g_8C18F440[4];            /* nothing refers to it */

NJS_TEXLIST g_8C1294A4 = { g_8C18F1A8, 7 };
char *g_8C1294AC = "Order_Movie.Mdp";
#ifdef KOFXI_PORT                       /* longer, and so not among the game's variables, that keep their places: guest.c */
extern void *port_select_files[PICTURES];
extern NJS_TEXNAME port_select_names[PICTURES];
#define g_8C18F09C port_select_files
#define g_8C18F208 port_select_names
#endif
NJS_TEXLIST g_8C1294B0 = { g_8C18F208, 47 };

/* the play time each hidden character needs */
UNLOCK g_8C1294B8[5] = {
    { 0x0C5C1000, 0, 0 }, { 0x128A1800, 0, 0 }, { 0x09450C00, 0, 0 }, { 0x0F731400, 0, 0 },
    { 0x0F731400, 0, 0 },
};

/* the character select's starting values */
void f_8C066624(void)
{
    g_8C18EF28[1] = 90;
    g_8C18EF28[0] = 20;
    g_8C18EF2C[1] = 60;
    g_8C18EF2C[0] = 10;
    g_8C18F182 = 0;
}

const long g_8C110528[5] = { 1, 2, 4, 8, 16 };

/* which of the five hidden characters the board's play time has unlocked */
void f_8C066646(long check)
{
    SX_SYSTEM_TIMES tm;
    SX_SYSTEM_TIMES *tp;
    long i;

    tp = &tm;
    sxSysGetTimes(tp);
    g_8C18F09A = 0;
    if (check) {
        for (i = 0; i < 5; i++) {
            if (tp->frame >= g_8C1294B8[i].frame && tp->over >= g_8C1294B8[i].over) {
                g_8C18F09A |= g_8C110528[i];
            }
        }
    }
}

/* the computer's teams for 9 stages, 4 at a time: a random team not taken yet */
void f_8C0666F0(long unused)
{
    unsigned char r;
    unsigned char c;
    char pick;
    long i;
    long j;
    long p;
    long k;
    long ok;
    char used[21];

    r = 0;
    c = 0;
    pick = -1;
    f_8C06793C();
    for (p = 0; p < 4; p++) {
        for (i = 0; i < 21; i++) {
            used[i] = 0;
        }
        for (i = 0; i < 9; i++) {
            r = rand() * (11.0f / 32768.0f);
            for (j = 0; j < 11; j++) {
                c = (r + j) % 11;
                ok = 1;
                for (k = 0; k < p; k++) {
                    if (g_8C18EF82[i][k][0] == g_8C1280A4[c][0]) {
                        ok = 0;
                    }
                }
                if (ok) {
                    if (!used[c]) {
                        pick = c;
                        used[c] = 1;
                        break;
                    }
                }
            }
            if (pick == -1) {
                pick = r;
            }
            for (j = 0; j < 3; j++) {
                g_8C18EF82[i][p][j] = g_8C1280A4[pick][j];
            }
        }
    }
}

void f_8C0668B8(TASK *t)
{
    f_8C095854();
    f_8C079B32(f_8C0668E4, t);
}

/* new game: reset, unlock, pick the teams, then on to the character select */
void f_8C0668E4(TASK *t)
{
    long unused;

    f_8C095854();
    f_8C095800();
    g_8C27CB71 = 0;
    g_8C27CB70 = 2;
    g_8C2179A1 = 0;
    g_8C27CA9C = 0;
    f_8C085704();
    f_8C0666F0(0);
    f_8C066646(1);
    njSetBackColor(0, 0, 0);
    f_8C0950CC(768);
    f_8C079B32(f_8C066974, t);
}

void f_8C066974(TASK *t)
{
    f_8C095800();
    f_8C079B32(f_8C066992, t);
}

void f_8C066992(TASK *t)
{
    g_8C27CAA4 = 255;
    f_8C0DB380();
    if (g_8C369E19 & 0x40) {
        f_8C079B32(f_8C081BE8, t);
    } else {
        f_8C079B32(f_8C0669EE, t);
    }
}

/* start "CharaDirector" */
void f_8C0669EE(TASK *t)
{
    char unused[84];

    f_8C095854();
    f_8C095800();
    f_8C0DB304();
    njSetBackColor(0, 0, 0);
    f_8C0950CC(769);
    f_8C07A118(f_8C0699BC);
    g_8C18F184 = 0;
    g_8C18F188 = 0;
    f_8C079918(f_8C066C00, "CharaDirector", 9, 4, 0);
    f_8C079B32(f_8C066AB8, t);
    g_8C18F1FC = 0;
    f_8C066624();
    g_8C18F182 = 0;
    return;
}

/* each frame of the character select: the player whose turn it is takes the first free slot */
void f_8C066AB8(TASK *t)
{
    long unused8;
    long i;
    unsigned char s;

    g_8C18F159[0] &= 0x7F;
    g_8C18F159[1] &= 0x7F;
    if (g_8C18F158 & 1) {
        s = g_8C18F159[0];
        for (i = 0; i < 3; i++) {
            if (g_8C18F15B[i] == 255) {
                g_8C18F15B[i] = 0;
                g_8C18F15B[s] = 255;
                g_8C18F159[0] = (unsigned char)i | 0x80;
                break;
            }
        }
    } else {
        s = g_8C18F159[1];
        for (i = 0; i < 3; i++) {
            if (g_8C18F15B[i] == 255) {
                g_8C18F15B[i] = 1;
                g_8C18F15B[s] = 255;
                g_8C18F159[1] = (unsigned char)i | 0x80;
                break;
            }
        }
    }
    g_8C18F158++;
    if (g_8C18F188) {
        f_8C095800();
        f_8C079B32(f_8C066BCC, t);
    }
}

void f_8C066BCC(TASK *t)
{
    g_8C27CAA4 = 255;
    f_8C0DB380();
    f_8C067658();
    f_8C079B50(t);
}

/* "CharaDirector": reset the slots and the players' teams, load the 47 textures and the faces'
 * palette, then hand over to f_8C066F5E */
void f_8C066C00(TASK *t)
{
    long h;
    long unused32;
    long unused28;
    long i;
    long j;
    long unused16;
    short unused14;
    char a;
    char b;
    char c;
    long unused4;
    PLAYER *p;

    a = 0;
    b = 0;
    c = -1;
    switch (g_8C18F184) {
    case 0:
        PORT_ONLY(port_select(g_8C128198, &g_8C1294B0);)
        g_8C18F158 = 0;
        g_8C18F159[0] = 0;
        g_8C18F159[1] = 1;
        g_8C18F15B[0] = 0;
        g_8C18F15B[1] = 1;
        g_8C18F15B[2] = 255;
        g_8C18F184 = 16;
        for (i = 0; i < 4; i++) {
            g_8C18F15E[i] = 255;
        }
        for (i = 0; i < 4; i++) {
            p = &g_8C27CBA4[i];
            if (!(p->f80 & 1) || p->b10 != 1) {
                for (j = 0; j < 3; j++) {
                    g_8C27CBA4[i].team[j].b1 = 255;
                    g_8C27CBA4[i].team[j].b4 = 255;
                }
                p->b5 = 3;
                p->f80 &= 254;
            }
            p->f80 &= 253;
        }
        g_8C18EF80 = 0;
    case 16:
        for (i = 0; i < PICTURE_COUNT; i++) {
            h = f_8C0BD75E(g_8C1280DC[i]);
            g_8C18F09C[i] = f_8C0EBEEC(h);
            f_8C0BEB70(&h);
        }
        g_8C18F184 = 32;
        break;
    case 32:
        for (i = 0; i < PICTURE_COUNT; i++) {
            njSetTextureName(&g_8C18F208[i], g_8C18F09C[i], i + 16, 0x40800000);
        }
        g_8C18F184 = 33;
    case 33:
        f_8C091F22(&g_8C1294B0);
        g_8C18F184 = 34;
        break;
    case 34:
        if (f_8C091E82()) {
            for (i = 0; i < PICTURE_COUNT; i++) {
                f_8C0BEB70(&g_8C18F09C[i]);
            }
            f_8C0A9CB8();
            f_8C0BEB96();
            g_8C18F184 = 35;
        }
        break;
    case 35:
        g_8C18F43C = 0;
        g_8C18F43C = f_8C0BD75E("FACE.PAL");
        f_8C060B48();
        g_8C18F184 = 48;
        break;
    case 48:
        if (f_8C0BEBCA(&g_8C129014, 1)) {
            for (i = 0; i < sizeof g_8C35B158 / sizeof g_8C35B158[0]; i++) {
                f_8C060BF8(g_8C35B158[i], 0, &g_8C1294B0, g_8C128468, g_8C128524, 0, 0);
            }
            f_8C0BEB96();
            g_8C18F184 = 0;
            f_8C079B32(f_8C066F5E, t);
        }
        break;
    }
}

/* the character select itself: set up, start the cursors, panels and faces, count the time down
 * until both players are done, then the leader select (f_8C0A1D8E) */
void f_8C066F5E(TASK *t)
{
    long i;
    long j;
    TASK *nt;
    CURSOR_WORK *cur;
    FACE_WORK *face;
    PANEL_WORK *plate;
    PANEL_WORK *mem;
    long unused8;
    long unused4;
    long r;

    switch (g_8C18F184) {
    case 0:
        f_8C095750();
        njSetTexture(&g_8C1294B0);
        njSetPaletteMode(0);
        f_8C0CFE40(256, 256, g_8C18F43C);
        f_8C0CFE40(512, 256, g_8C18F43C + 2560);
        njSetPaletteBankNum(7, 16);
        njSetPaletteBankNum(12, 32);
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        f_8C060FF2();
        f_8C06154C(1, 1, 0);
        f_8C06154C(0, 1, 0);
        f_8C06154C(3, 1, 0);
        f_8C06154C(2, 1, 0);
        f_8C0A2060(1034, 0);
        f_8C0A2060(356, 0);
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                g_8C18F166[i][j] = 255;
            }
        }
        for (i = 0; i < 4; i++) {
            r = rand() * (11.0f / 32768.0f);
            if (!(g_8C27CBA4[i].f80 & 8)) {
                for (j = 0; j < 3; j++) {
                    if (g_8C27CBA4[i].team[j].b4 != 255) {
                        switch (g_8C27CBA4[i].team[j].b0) {
                        case 0:
                        break;
                        case 1:
                        g_8C27CBA4[i].team[j].b4 = f_8C0679F0(i, g_8C27CBA4[i].team[j].b4, 4);
                        break;
                        case 2:
                        g_8C27CBA4[i].team[j].b4 = g_8C1280A4[r][j];
                        break;
                        }
                    }
                }
            }
        }
        g_8C18F184 = 1;
        break;
    case 1:
        if (f_8C06175A(0, 0)) {
            g_8C18F184 = 16;
        } else {
            break;
        }
    case 16:
        nt = f_8C079918(f_8C067C98, "1P CTRL", 12, 28, 0);
        cur = nt->work;
        cur->player = 0;
        cur->w6 = 0;
        cur->w4 = 0;
        cur->z = f_8C0610EC(94, 0);
        cur->w10 = 0;
        cur->b12 = 0;
        cur->w8 = 0;
        cur->b19 = 0;
        cur->sel[0] = cur->w4;
        nt = f_8C079918(f_8C067C98, "2P CTRL", 12, 28, 0);
        cur = nt->work;
        cur->player = 1;
        cur->w6 = 0;
        cur->w4 = 5;
        cur->w10 = 0;
        cur->z = f_8C0610EC(104, 0);
        cur->b12 = 0;
        cur->w8 = 0;
        cur->b19 = 0;
        cur->sel[0] = cur->w4;
        nt = f_8C079918(f_8C069364, "MEMBER", 12, 12, 0);
        mem = nt->work;
        mem->player = 0;
        mem->w4 = 0;
        mem->w6 = 0;
        mem->z = f_8C0610EC(108, 0);
        nt = f_8C079918(f_8C069364, "MEMBER", 12, 12, 0);
        mem = nt->work;
        mem->player = 1;
        mem->w4 = 0;
        mem->w6 = 0;
        mem->z = f_8C0610EC(111, 0);
        nt = f_8C079918(f_8C068E1C, "1P Plate", 12, 12, 0);
        plate = nt->work;
        plate->player = 0;
        plate->w4 = 0;
        plate->w6 = 0;
        plate->z = f_8C0610EC(114, 0);
        nt = f_8C079918(f_8C068E1C, "2P Plate", 12, 12, 0);
        plate = nt->work;
        plate->player = 1;
        plate->w4 = 0;
        plate->w6 = 0;
        plate->z = f_8C0610EC(115, 0);
        nt = f_8C079918(f_8C068B40, "1P FACE", 12, 16, 0);
        face = nt->work;
        face->player = 0;
        face->w8 = 0;
        face->w10 = 0;
        face->z = f_8C0610EC(3, 0);
        nt = f_8C079918(f_8C068B40, "2P FACE", 12, 16, 0);
        face = nt->work;
        face->player = 1;
        face->w8 = 0;
        face->w10 = 0;
        face->z = f_8C0610EC(5, 0);
        g_8C18F184 = 17;
        break;
    case 17:
        if (f_8C0676C0()) {
            if (!f_8C0617A4(4, 0)) {
                f_8C06154C(4, 1, 0);
            }
        } else {
            if (f_8C0617A4(4, 0)) {
                f_8C061622(4, 0);
            }
        }
        g_8C18EF28[1]--;
        if (g_8C18EF28[1] < 0) {
            g_8C18EF28[1] = 90;
            g_8C18EF28[0]--;
        }
        if (g_8C18EF28[0] == 0 && g_8C18EF28[1] == 0) {
            f_8C095800();
        }
        if (g_8C18EF28[0] < 0) {
            f_8C095800();
            g_8C18F182 = 1;
            g_8C18EF28[0] = 0;
        }
        if (g_8C18EF80 == 3) {
            f_8C095800();
            g_8C18F17E[1] = 60;
            g_8C18F17E[0] = 0;
            g_8C18F182 = 0;
            g_8C18F184 = 18;
        }
        break;
    case 18:
        g_8C18F17E[1]--;
        if (g_8C18F17E[1] < 0) {
            g_8C18F17E[1] = 60;
            g_8C18F17E[0]--;
        }
        if (g_8C18F17E[0] < 0) {
            g_8C18F182 = 1;
            g_8C18F17E[0] = 0;
        }
        if (g_8C18F182) {
            g_8C18F184 = 19;
        }
        break;
    case 19:
        f_8C0A1D8E();
        f_8C06154C(5, 1, 0);
        g_8C18F184 = 20;
        break;
    case 20:
        if (f_8C06175A(5, 0)) {
            g_8C18F184 = 48;
        }
        break;
    case 48:
        g_8C18F188 = 1;
        njSetBackColor(0, 0, 0);
        break;
    }
}

/* free the select's textures and palette */
void f_8C067658(void)
{
    long i;

    for (i = 0; i < PICTURE_COUNT; i++) {
        f_8C0BEB70(&g_8C18F09C[i]);
    }
    njReleaseTexture(&g_8C1294B0);
    f_8C0BEB70(&g_8C18F43C);
    f_8C060E54();
    f_8C0BEC9C();
}

/* whether any hidden character is open (by the settings or the play time) */
long f_8C0676C0(void)
{
    long r;

    r = 0;
    if (g_8C35AB40[0] & 1) {
        r = 1;
    }
    if (g_8C35AB40[0] & 2) {
        r = 1;
    }
    if (g_8C35AB40[0] & 4) {
        r = 1;
    }
    if (g_8C35AB40[0] & 8) {
        r = 1;
    }
    if (g_8C35AB40[0] & 16) {
        r = 1;
    }
    if (g_8C35AB40[0] & 32) {
        r = 1;
    }
    if (g_8C35AB40[0] & 64) {
        r = 1;
    }
    if (g_8C18F09A & 1) {
        r = 1;
    }
    if (g_8C18F09A & 2) {
        r = 1;
    }
    if (g_8C18F09A & 4) {
        r = 1;
    }
    if (g_8C18F09A & 8) {
        r = 1;
    }
    if (g_8C18F09A & 16) {
        r = 1;
    }
    if (g_8C18F09A & 32) {
        r = 1;
    }
    if (g_8C18F09A & 64) {
        r = 1;
    }
    return r;
}

/* whether character c can't be picked by player: hidden and locked, or already in the team */
long f_8C06779C(long player, unsigned short c, long check)
{
    long j;
    long bad;

    bad = 0;
    if (check && g_8C128198[c].b0 == -1) {
        bad = 1;
    }
    if (g_8C128198[c].b0 >= 1) {
        switch (c) {
        case 33:
            if (!(g_8C18F09A & 1)) {
                bad = 1;
            }
            if (g_8C35AB40[0] & 1) {
                bad = 0;
            }
            break;
        case 34:
            if (!(g_8C18F09A & 2)) {
                bad = 1;
            }
            if (g_8C35AB40[0] & 2) {
                bad = 0;
            }
            break;
        case 35:
            if (!(g_8C18F09A & 4)) {
                bad = 1;
            }
            if (g_8C35AB40[0] & 4) {
                bad = 0;
            }
            break;
        case 36:
            if (!(g_8C18F09A & 8)) {
                bad = 1;
            }
            if (g_8C35AB40[0] & 8) {
                bad = 0;
            }
            break;
        case 37:
            if (!(g_8C18F09A & 16)) {
                bad = 1;
            }
            if (g_8C35AB40[0] & 16) {
                bad = 0;
            }
            break;
        case 38:
            if (!(g_8C18F09A & 32)) {
                bad = 1;
            }
            if (g_8C35AB40[0] & 32) {
                bad = 0;
            }
            break;
        case 39:
            if (!(g_8C18F09A & 64)) {
                bad = 1;
            }
            if (g_8C35AB40[0] & 64) {
                bad = 0;
            }
            break;
        }
    }
    if (!bad && !(g_8C35AB40[0] & 128)) {
        for (j = 0; j < 3; j++) {
            if (g_8C27CBA4[player].team[j].b4 == c) {
                bad = 1;
            }
        }
    }
    return bad;
}

/* forget the computer's picks */
void f_8C06793C(void)
{
    long i;

    for (i = 0; i < 64; i++) {
        g_8C18F05A[i] = 0;
    }
}

/* a random character the computer has not picked yet and player can take */
short f_8C06796C(long player)
{
    unsigned short c;
    long bad;
    long n;

    c = 0;
    n = 0;
    do {
        c = PICK;
        if (g_8C18F05A[c]) {
            bad = 1;
            if (++n > 64) {
                f_8C06793C();
            }
        } else {
            bad = f_8C06779C(player, c, 1);
#ifdef KOFXI_PORT
            if (c >= 38 && c < 41) {              /* the port's option opens the bosses for the player only */
                bad = 1;
            }
#endif
        }
    } while (bad);
    g_8C18F05A[c] = 1;
    return c;
}

/* move player's cursor from c (0 up, 1 down, 2 left, 3 right, 4 random, 5 next) to a
 * character it can take */
short f_8C0679F0(long player, unsigned short c, long dir)
{
    unsigned short next;
    unsigned short cur;
    unsigned short start;
    long unused4;
    long bad;

    cur = c;
    start = c;
    switch (dir) {
    case 0:
        do {
            cur = next = g_8C128198[cur].up;
            if (start == cur) {
                cur = next = g_8C128198[cur].up;
                cur = next = g_8C128198[cur].right;
                start = cur;
            }
            bad = f_8C06779C(player, next, 0);
        } while (bad);
        break;
    case 1:
        do {
            cur = next = g_8C128198[cur].down;
            if (start == cur) {
                cur = next = g_8C128198[cur].down;
                cur = next = g_8C128198[cur].right;
                start = cur;
            }
            bad = f_8C06779C(player, next, 0);
        } while (bad);
        break;
    case 2:
        do {
            cur = next = g_8C128198[cur].left;
            if (start == cur) {
                cur = next = g_8C128198[cur].left;
                cur = next = g_8C128198[cur].down;
                start = cur;
            }
            bad = f_8C06779C(player, next, 0);
        } while (bad);
        break;
    case 3:
        do {
            cur = next = g_8C128198[cur].right;
            if (start == cur) {
                cur = next = g_8C128198[cur].right;
                cur = next = g_8C128198[cur].down;
                start = cur;
            }
            bad = f_8C06779C(player, next, 0);
        } while (bad);
        break;
    case 4:
        do {
            cur = next = PICK;
            bad = f_8C06779C(player, next, 1);
        } while (bad);
        break;
    case 5:
        do {
            cur = next = g_8C128198[cur].right;
            if (start == cur) {
                cur = next = g_8C128198[cur].right;
                cur = next = g_8C128198[cur].down;
                break;
            }
            bad = f_8C06779C(player, next, 1);
        } while (bad);
        break;
    }
    return cur;
}

/* a player's cursor on the select, each frame: pick a character (or a random one, or a whole
 * team), draw the cursor and the picked ones, and say when the player is done */
void f_8C067C98(TASK *t)
{
    unsigned short in;
    CURSOR_WORK *cur;
    long player;
    long unused612;
    long j;
    long n;
    long r;
    BATCH batch;
    PLAYER *p;
    char a;
    char b;
    float z;
    TEXPOS *pos;

    batch.count = 0;
    batch.ptr = batch.data;
    cur = t->work;
    player = cur->player;
    p = &g_8C27CBA4[player];
    if (g_8C27CBA4[player].b10 == 1) {
        if (p->f80 & 1) {
            if (p->f80 & 8) {
                g_8C18F15E[player] = p->team[0].b4;
                g_8C18EF80 |= 1 << player;
                p->f80 |= 1;
                for (j = 0; j < 3; j++) {
                g_8C18F166[player][j] = g_8C27CBA4[player].team[j].b4;
                }
            } else {
                if (g_8C18F159[player & 1] & 128) {
                    r = rand() * (11.0f / 32768.0f);
                    g_8C18F162[player] = 0;
                    for (j = 0; j < 3; j++) {
                        switch (g_8C27CBA4[player].team[j].b0) {
                        case 0:
                        g_8C18F166[player][j] = g_8C27CBA4[player].team[j].b4;
                        break;
                        case 1:
                        g_8C18F162[player] = 1;
                        cur->w4 = f_8C0679F0(player, cur->w4, 4);
                        g_8C18F166[player][j] = cur->w4;
                        break;
                        case 2:
                        g_8C18F162[player] = 2;
                        cur->w4 = g_8C1280A4[r][j];
                        g_8C18F166[player][j] = g_8C1280A4[r][j];
                        break;
                        }
                    }
                    if (!g_8C18F162[player]) {
                        p->f80 |= 9;
                    }
                }
            g_8C18F15E[player] = g_8C18F166[player][0];
                in = f_8C07A47E(player, 2);
                if (g_8C18F182) {
                    in = 256;
                }
                if (~(1 << player) & g_8C18EF80 & 3) {
                    in = 256;
                }
                if (in & 0xF00) {
                    g_8C18EF80 |= 1 << player;
                    p->f80 |= 9;
                    f_8C0A2060(294, 0);
                    for (j = 0; j < 3; j++) {
                    g_8C18F166[player][j] = g_8C27CBA4[player].team[j].b4;
                    }
                }
            }
        } else {
            if (cur->w6 >= 3) {
                g_8C18F15E[player] = p->team[2].b4;
                g_8C18EF80 |= 1 << player;
                p->f80 |= 9;
            } else {
                in = f_8C07A47E(player, 1);
                unused612 = 0;
                if (in & 0x2000) {
                    in = f_8C07A47E(player, 2);
                    if (in & 1) {
                        if (cur->b12) {
                        cur->b12 = 0;
                        } else {
                        cur->b12 = 1;
                        }
                    }
                    if (in & 2) {
                        if (cur->b12) {
                        cur->b12 = 0;
                        } else {
                        cur->b12 = 1;
                        }
                    }
                    if (in & 12) {
                        if (cur->b12) {
                        cur->b12 = 0;
                        } else if (cur->w6 == 0) {
                        cur->b12 = 2;
                        } else {
                        cur->b12 = 1;
                        }
                    }
                }
                if (g_8C18F159[player & 1] & 128) {
                    in |= cur->w10;
                    in = f_8C07A47E(player, 7);
                    in |= cur->w10;
                    if (g_8C18F182) {
                        in = 256;
                    }
                    switch (cur->b12) {
                    case 0:
                        if (in & 1) {
                        cur->w4 = f_8C0679F0(player, cur->w4, 0);
                        }
                        if (in & 2) {
                        cur->w4 = f_8C0679F0(player, cur->w4, 1);
                        }
                        if (in & 4) {
                        cur->w4 = f_8C0679F0(player, cur->w4, 2);
                        }
                        if (in & 8) {
                        cur->w4 = f_8C0679F0(player, cur->w4, 3);
                        }
                        if ((in & 0xFF) && cur->w8 == 0) {
                        f_8C0A2060(293, 0);
                        cur->w8 = 3;
                        }
                        cur->sel[0] = cur->w4;
                        cur->how[0] = 0;
                        break;
                    case 1:
                        if (!(in & 0x2000)) {
                        if (in & 0xFF) {
                            cur->b12 = 0;
                        }
                        }
                        f_8C0A2060(293, 0);
                        cur->w4 = f_8C0679F0(player, cur->w4, 4);
                        cur->sel[0] = cur->w4;
                        cur->how[0] = 1;
                        break;
                    case 2:
                        if (!(in & 0x2000)) {
                        if (in & 0xFF) {
                            cur->b12 = 0;
                        }
                        }
                        f_8C0A2060(293, 0);
                        r = rand() * (11.0f / 32768.0f);
                        cur->w4 = g_8C1280A4[r][0];
                        cur->sel[0] = g_8C1280A4[r][0];
                        cur->sel[1] = g_8C1280A4[r][1];
                        cur->sel[2] = g_8C1280A4[r][2];
                        cur->how[0] = 2;
                        cur->how[1] = 2;
                        cur->how[2] = 2;
                        break;
                    }
                    cur->w10 = 0;
                } else {
                    cur->w10 |= f_8C07A47E(player, 7);
                }
                switch (cur->b12) {
                case 0:
                case 1:
                    n = 1;
                    break;
                case 2:
                    n = 3;
                    break;
                }
                in = f_8C07A47E(player, 2);
                if (g_8C18F182) {
                    in = 256;
                }
                for (j = 0; j < n; j++) {
                    cur->w4 = cur->sel[j];
                    if (in & 0xF00) {
                        if (g_8C128198[cur->w4].b0 != -1) {
                        in = f_8C07A47E(player, 1);
                        if (g_8C18F182) {
                            in = 256;
                        }
                        a = f_8C06E2B4(in);
                        g_8C27CBA4[player].team[cur->w6].b5 = 255;
                        b = f_8C06E138(cur->w4, a);
                        g_8C18F166[player][cur->w6] = cur->w4;
                        g_8C27CBA4[player].team[cur->w6].b4 = cur->w4;
                        g_8C27CBA4[player].team[cur->w6].b5 = b;
                        g_8C27CBA4[player].team[cur->w6].b6 = b;
                        g_8C27CBA4[player].team[cur->w6].b0 = cur->how[j];
                        cur->w6++;
                        }
                    }
                }
                z = 0.0f;
                for (j = 0; j < n; j++) {
                    cur->w4 = cur->sel[j];
                    if (g_8C128198[cur->w4].b0 == -1) {
                        pos = &g_8C1283C8[cur->w4];
                    } else {
                        pos = &g_8C128328[cur->w4];
                    }
                    cur->x = g_8C128198[cur->w4].x;
                    cur->y = g_8C128198[cur->w4].y;
                    switch (player) {
                    case 0:
                        if (cur->b19 & 8) {
                        f_8C06DE4C(&batch, 3, -11, -11, z, 1.0f, 1.0f, 0, 0, 64, 64, 0, 0, 0, 64,
                                   64,
                                   -1, -1, -1, -1);
                        } else {
                        f_8C06DE4C(&batch, 4, -11, -11, z, 1.0f, 1.0f, 0, 0, 64, 64, 0, 0, 0, 64,
                                   64,
                                   -1, -1, -1, -1);
                        }
                    f_8C06DE4C(&batch, 0, -7, -7, z + 0.03f, 1.0f, 1.0f, pos->u, pos->v, 56, 56, 1,
                               0,
                               0, 1024, 1024, -1, -1, -1, -1);
                        break;
                    case 1:
                        if (cur->b19 & 8) {
                        f_8C06DE4C(&batch, 5, -11, -11, z, 1.0f, 1.0f, 0, 0, 64, 64, 0, 0, 0, 64,
                                   64,
                                   -1, -1, -1, -1);
                        } else {
                        f_8C06DE4C(&batch, 6, -11, -11, z, 1.0f, 1.0f, 0, 0, 64, 64, 0, 0, 0, 64,
                                   64,
                                   -1, -1, -1, -1);
                        }
                    f_8C06DE4C(&batch, 0, -7, -7, z + 0.03f, 1.0f, 1.0f, pos->u, pos->v, 56, 56, 0,
                               0,
                               0, 1024, 1024, -1, -1, -1, -1);
                        break;
                    }
                    njSetTexture(&g_8C1294B0);
                    f_8C0941BC(batch.data, batch.count, cur->x, cur->y, cur->z);
                }
                cur->w4 = cur->sel[0];
                g_8C18F15E[player] = cur->w4;
                g_8C18F162[player] = cur->b12 & 3;
                g_8C18EF80 &= ~(1 << player);
                if (in & 0xF00) {
                    if (g_8C128198[cur->w4].b0 != -1) {
                        f_8C0A2060(294, 0);
                    } else if (!g_8C18F182) {
                        f_8C0A2060(295, 0);
                    }
                    cur->w4 = f_8C0679F0(player, cur->w4, 5);
                    cur->sel[0] = cur->w4;
                }
            }
        }
    } else {
        g_8C18EF80 |= 1 << player;
    }
    if (cur->w8) {
        cur->w8--;
    }
    cur->b19++;
}

/* a player's face on the select: the picked character's portrait with its palette, in a turning
 * frame */
void f_8C068B40(TASK *t)
{
    long unused244;
    FACE_WORK *face;
    long player;
    long bank2;
    long unused228;
    struct {
        long count;
        void *ptr;
        char data[192];
    } batch;
    long c;
    long unused4[5];
    long bank;

    unused228 = 0;
    batch.count = 0;
    batch.ptr = batch.data;
    face = t->work;
    player = face->player;
    face->l4++;
    face->l4 = face->l4 % 360;
    c = g_8C18F15E[player];
    if (c != 255) {
        bank2 = (c & 63) + 7;
        PORT_ONLY(if (c > 40) bank2--;)
        njSetTexture(&g_8C1294B0);
        bank = ((g_8C18F159[player & 1] & 127) + 1) * 16;
        f_8C0CFE40(bank * 16, 256, PORT_ROW(c) * 512 + g_8C18F43C);
        njSetPaletteBankNum(bank2, bank);
    }
    switch (player) {
    case 0:
        f_8C06DF92(&batch, 0, -75, -15, 0.0f, 1.0f, 1.0f, 9, 1, 366, 366, 0, 0, 0, 1024, 1024, -1,
                   -1,
                   -1, -1, 183, 183, 0, 0, 0, face->l4, 8192);
        if (c != 255) {
        f_8C06DE4C(&batch, bank2, -19, 40, 0.0f, 1.0f, 1.0f, 0, 0, 256, 256, 1, 0, 0, 256, 256,
                       -1, -1, -1, -1);
        }
        break;
    case 1:
        f_8C06DF92(&batch, 0, 348, -15, 0.0f, 1.0f, 1.0f, 385, 1, 366, 366, 0, 0, 0, 1024, 1024, -1,
                   -1, -1, -1, 183, 183, 0, 0, 0, 360 - face->l4, 8192);
        if (c != 255) {
        f_8C06DE4C(&batch, bank2, 404, 40, 0.0f, 1.0f, 1.0f, 0, 0, 256, 256, 0, 0, 0, 256, 256,
                       -1, -1, -1, -1);
        }
        break;
    }
    f_8C0941BC(batch.data, batch.count, face->w8, face->w10, face->z);
}

/* a player's name plate: the picked character's name (or "random", "team") */
void f_8C068E1C(TASK *t)
{
    PANEL_WORK *plate;
    long player;
    long unused124;
    struct {
        long count;
        void *ptr;
        char data[96];
    } batch;
    long c;
    long unused4[3];
    unsigned char mode;

    unused124 = 0;
    batch.count = 0;
    batch.ptr = batch.data;
    plate = t->work;
    player = plate->player;
    c = g_8C18F15E[player];
    if (c != 255) {
        mode = g_8C18F162[player];
        switch (player) {
        case 0:
            switch (mode) {
            case 0:
                if (c == 14) {
                    switch (g_8C369E14) {
                    case 0:
                    f_8C06DE4C(&batch, 0, 54, 328, 0.0f, 1.0f, 1.0f, NAME_X(c),
                               NAME_Y(c), 136, 24, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
                        break;
                    case 1:
                    case 2:
                    default:
                    f_8C06DE4C(&batch, 0, 54, 328, 0.0f, 1.0f, 1.0f, 0, 784, 136, 24, 0, 0, 0,
                               1024, 1024, -1, -1, -1, -1);
                        break;
                    }
                } else {
                f_8C06DE4C(&batch, 0, 54, 328, 0.0f, 1.0f, 1.0f, NAME_X(c), NAME_Y(c),
                           136, 24, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
                }
                break;
            case 1:
            f_8C06DE4C(&batch, 0, 54, 328, 0.0f, 1.0f, 1.0f, 816, 512, 136, 24, 0, 0, 0, 1024,
                       1024, -1, -1, -1, -1);
                break;
            case 2:
            f_8C06DE4C(&batch, 0, 54, 328, 0.0f, 1.0f, 1.0f, 680, 512, 136, 24, 0, 0, 0, 1024,
                       1024, -1, -1, -1, -1);
                break;
            }
            break;
        case 1:
            switch (mode) {
            case 0:
                if (c == 14) {
                    switch (g_8C369E14) {
                    case 0:
                    f_8C06DE4C(&batch, 0, 484, 328, 0.0f, 1.0f, 1.0f, NAME_X(c),
                               NAME_Y(c), 136, 24, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
                        break;
                    case 1:
                    case 2:
                    default:
                    f_8C06DE4C(&batch, 0, 484, 328, 0.0f, 1.0f, 1.0f, 0, 784, 136, 24, 0, 0, 0,
                               1024, 1024, -1, -1, -1, -1);
                        break;
                    }
                } else {
                f_8C06DE4C(&batch, 0, 484, 328, 0.0f, 1.0f, 1.0f, NAME_X(c),
                           NAME_Y(c), 136, 24, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
                }
                break;
            case 1:
            f_8C06DE4C(&batch, 0, 484, 328, 0.0f, 1.0f, 1.0f, 816, 512, 136, 24, 0, 0, 0, 1024,
                       1024, -1, -1, -1, -1);
                break;
            case 2:
            f_8C06DE4C(&batch, 0, 484, 328, 0.0f, 1.0f, 1.0f, 680, 512, 136, 24, 0, 0, 0, 1024,
                       1024, -1, -1, -1, -1);
                break;
            }
            break;
        }
    }
    njSetTexture(&g_8C1294B0);
    f_8C0941BC(batch.data, batch.count, plate->w4, plate->w6, plate->z);
}

/* a player's three members on the select, small, in the order picked */
void f_8C069364(TASK *t)
{
    PANEL_WORK *mem;
    long player;
    BATCH batch;

    mem = t->work;
    player = mem->player;
    batch.count = 0;
    batch.ptr = batch.data;
    switch (player) {
    case 0:
        if (g_8C18F166[player][0] != 255) {
            f_8C06DE4C(&batch, 0, 260, 91, 0.0f, 1.0f, 1.0f, g_8C18F166[player][0] % 18 * 56,
                       g_8C18F166[player][0] / 18 * 56 + 616, 56, 56, 1, 0, 0, 1024, 1024, -1, -1,
                       -1, -1);
        }
        if (g_8C18F166[player][1] != 255) {
            f_8C06DE4C(&batch, 0, 260, 148, 0.01f, 1.0f, 1.0f, g_8C18F166[player][1] % 18 * 56,
                       g_8C18F166[player][1] / 18 * 56 + 616, 56, 56, 1, 0, 0, 1024, 1024, -1, -1,
                       -1, -1);
        }
        if (g_8C18F166[player][2] != 255) {
            f_8C06DE4C(&batch, 0, 260, 204, 0.02f, 1.0f, 1.0f, g_8C18F166[player][2] % 18 * 56,
                       g_8C18F166[player][2] / 18 * 56 + 616, 56, 56, 1, 0, 0, 1024, 1024, -1, -1,
                       -1, -1);
        }
        break;
    case 1:
        if (g_8C18F166[player][0] != 255) {
            f_8C06DE4C(&batch, 0, 325, 91, 0.0f, 1.0f, 1.0f, g_8C18F166[player][0] % 18 * 56,
                       g_8C18F166[player][0] / 18 * 56 + 616, 56, 56, 0, 0, 0, 1024, 1024, -1, -1,
                       -1, -1);
        }
        if (g_8C18F166[player][1] != 255) {
            f_8C06DE4C(&batch, 0, 325, 148, 0.01f, 1.0f, 1.0f, g_8C18F166[player][1] % 18 * 56,
                       g_8C18F166[player][1] / 18 * 56 + 616, 56, 56, 0, 0, 0, 1024, 1024, -1, -1,
                       -1, -1);
        }
        if (g_8C18F166[player][2] != 255) {
            f_8C06DE4C(&batch, 0, 325, 204, 0.02f, 1.0f, 1.0f, g_8C18F166[player][2] % 18 * 56,
                       g_8C18F166[player][2] / 18 * 56 + 616, 56, 56, 0, 0, 0, 1024, 1024, -1, -1,
                       -1, -1);
        }
        break;
    }
    njSetTexture(&g_8C1294B0);
    f_8C0941BC(batch.data, batch.count, mem->w4, mem->w6, mem->z);
}

/* which players pick their leader themselves */
void f_8C069854(void)
{
    long i;
    PLAYER *p;

    for (i = 0; i < 4; i++) {
        p = &g_8C27CBA4[i];
        if (p->f80 & 2) {
            g_8C18F200[i] = 1;
        } else {
            g_8C18F200[i] = 0;
        }
    }
}

/* the leader select straight from the debug menu */
void f_8C0698A8(TASK *t)
{
    long unused;

    f_8C095854();
    f_8C0DB304();
    f_8C079850();
    f_8C0A0906();
    f_8C0A9C54();
    g_8C18F1FC = 0;
    g_8C18F1FD = 0;
    f_8C095854();
    g_8C27CB71 = 0;
    g_8C27CB70 = 2;
    g_8C2179A1 = 0;
    g_8C27CA9C = 0;
    f_8C085704();
    f_8C0666F0(0);
    f_8C066646(0);
    f_8C079918(f_8C069AD0, "LeaderDirector", 9, 4, 0);
    f_8C0950CC(260);
    f_8C07A118(f_8C0C9FAC);
    f_8C095800();
    f_8C069854();
    f_8C07A156("LEADER SEL DEBUG");
    f_8C079B32(f_8C069A84, t);
}

/* the leader select after the character select */
void f_8C0699BC(TASK *t)
{
    f_8C095854();
    f_8C0DB304();
    f_8C079850();
    f_8C0A0906();
    f_8C0A9C54();
    g_8C18F1FC = 0;
    g_8C18F1FD = 0;
    f_8C079918(f_8C069AD0, "LeaderDirector", 9, 4, 0)->work;
    f_8C0950CC(770);
    f_8C066624();
    f_8C069854();
    f_8C07A156("LEADER SELECT");
    f_8C07A118(f_8C0CA038);
    f_8C079B32(f_8C069A84, t);
}

/* waits for the leaders */
void f_8C069A84(TASK *t)
{
    long unused;

    if (g_8C18F1FD) {
        f_8C079B32(f_8C069AB0, t);
    }
}

void f_8C069AB0(TASK *t)
{
    f_8C079B32(f_8C06C91C, t);
}

/* "LeaderDirector": the computer's and the debug teams, then load the seven faces the select
 * shows and hand over to f_8C06A218 */
void f_8C069AD0(TASK *t)
{
    long h;
    unsigned char lv[7];
    long i;
    long j;
    long unused24;
    char x;
    char y;
    long ret;
    short r;
    char c;
    MEMBER *m;
    PLAYER *p;
    char ch;

    c = -1;
    switch (g_8C18F1FC) {
    case 0:
        for (i = 0; i < g_8C27CB70; i++) {
            p = &g_8C27CBA4[i];
            switch (p->b10) {
            case 1:
                if (!(p->f80 & 8)) {
                    c = rand() * (11.0f / 32768.0f);
                    for (j = 0; j < 3; j++) {
                        m = &p->team[j];
                        switch (m->b0) {
                        case 0:
                            break;
                        case 1:
                            do {
                                r = PICK;
                                ret = f_8C06779C(i, r, 1);
                            } while (ret != 0);
                            m->b4 = r;
                            break;
                        case 2:
                            m->b4 = g_8C1280A4[c][j];
                            break;
                        }
                        switch (m->b0) {
                        case 0:
                            break;
                        case 1:
                        case 2:
                            x = m->b5;
                            m->b5 = 255;
                            y = f_8C06E138(m->b4, x);
                            m->b5 = y;
                            m->b6 = y;
                            break;
                        }
                    }
                }
                if (p->f80 & 2) {
                    if (p->b2 & 1) {
                        g_8C27CBA4[i].b1 = (float)rand() * g_8C27CBA4[i].b5 * (1.0f / 32768.0f);
                    }
                }
                break;
            case 2:
            default:
                switch (g_8C27CA9C) {
                case 1:
                    g_8C27CBA4[i].b5 = 1;
                    f_8C06ABE8(i, 33);
                    break;
                case 2:
                    g_8C27CBA4[i].b5 = 1;
                    f_8C06ABE8(i, 34);
                    break;
                case 3:
                    g_8C27CBA4[i].b5 = 1;
                    f_8C06ABE8(i, 35);
                    break;
                case 4:
                    g_8C27CBA4[i].b5 = 1;
                    f_8C06ABE8(i, 36);
                    break;
                case 5:
                    g_8C27CBA4[i].b5 = 1;
                    f_8C06ABE8(i, 37);
                    break;
                case 6:
                    g_8C27CBA4[i].b5 = 1;
                    f_8C06ABE8(i, 38);
                    break;
                case 7:
                    g_8C27CBA4[i].b5 = 1;
                    f_8C06ABE8(i, 39);
                    break;
                default:
                    g_8C27CBA4[i].b5 = 3;
                    g_8C27CBA4[i].b1 = (float)rand() * g_8C27CBA4[i].b5 * (1.0f / 32768.0f);
                    for (j = 0; j < 3; j++) {
                        m = &g_8C27CBA4[i].team[j];
                        m->b5 = 255;
                        m->b4 = 255;
                    }
                    for (j = 0; j < 3; j++) {
                        m = &g_8C27CBA4[i].team[j];
                        m->b0 = 0;
                        m->b5 = 255;
                        ch = g_8C18EF82[g_8C27CA9D][i][j];
                        y = f_8C06E138(ch, x = f_8C06E2B4(256));
                        m->b4 = ch;
                        m->b5 = y;
                        m->b6 = y;
                    }
                }
                g_8C27CBA4[i].b10 = 2;
                g_8C27CBA4[i].l68 = 0;
                g_8C27CBA4[i].l72 = 0;
                g_8C27CBA4[i].l76 = 0;
                f_8C094958(i);
                break;
            }
        }
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                g_8C27CBA4[i].team[j].b16 = 255;
                g_8C27CBA4[i].b40[j] = 255;
            }
        }
        lv[0] = 0;
        lv[1] = g_8C27CBA4[0].team[0].b4 + 1;
        lv[2] = g_8C27CBA4[0].team[1].b4 + 1;
        lv[3] = g_8C27CBA4[0].team[2].b4 + 1;
        lv[4] = g_8C27CBA4[1].team[0].b4 + 1;
        lv[5] = g_8C27CBA4[1].team[1].b4 + 1;
        lv[6] = g_8C27CBA4[1].team[2].b4 + 1;
        for (i = 0; i < 7; i++) {
            PORT_ONLY(if (lv[i] > 41 && lv[i] < 49) continue;)
            if (lv[i] >= 41) {
                lv[i] = 41;
            }
        }
        f_8C060B48();
        g_8C18F1FC = 16;
        g_8C18EF80 = 0;
    case 16:
        for (i = 0; i < 7; i++) {
            h = f_8C0BD75E(g_8C1293FC[lv[i]]);
            g_8C18F18C[i] = f_8C0EBEEC(h);
            f_8C0BEB70(&h);
        }
        g_8C18F1FC = 32;
        break;
    case 32:
        for (i = 0; i < 7; i++) {
            njSetTextureName(&g_8C18F1A8[i], g_8C18F18C[i], i + 16, 0x40800000);
        }
        g_8C18F1FC = 33;
    case 33:
        f_8C091F22(&g_8C1294A4);
        g_8C18F1FC = 34;
        break;
    case 34:
        if (f_8C091E82()) {
            g_8C18F1FC = 48;
            f_8C0A9CB8();
            f_8C0BEB96();
        }
        break;
    case 48:
        if (f_8C0BEBCA(&g_8C1294AC, 1)) {
            for (i = 0; i < sizeof g_8C35B158 / sizeof g_8C35B158[0]; i++) {
                f_8C060BF8(g_8C35B158[i], 0, &g_8C1294A4, g_8C129018, g_8C129034, 0, 0);
            }
            f_8C0BEB96();
            g_8C18F1FC = 0;
            f_8C079B32(f_8C06A218, t);
        }
        break;
    }
}

/* the leader select: start its sprites, the faces, cursors, lines, members and arrows, then
 * count the time down until both leaders are chosen */
void f_8C06A218(TASK *t)
{
    TASK *nt;
    long unused312;
    long unused308;
    LCURSOR_WORK *cur;
    LPANEL_WORK *lr;
    LPANEL_WORK *arrow;
    LMEMBER_WORK *mw;
    LFACE_WORK *face;
    LPANEL_WORK *line;
    long unused280;
    long n;
    long i;
    long j;
    long x[6][3] = {
        {52, 0, 0}, {150, 150, 0}, {150, 52, 150}, {444, 0, 0}, {346, 346, 0}, {346, 444, 346}
    };
    long y[6][3] = {
        {137, 0, 0}, {32, 241, 0}, {32, 137, 241}, {137, 0, 0}, {32, 241, 0}, {32, 137, 241}
    };
    long k;
    long bg[2][3] = {{2, 3, 4}, {31, 32, 33}};
    long frame[2][3] = {{69, 73, 73}, {75, 79, 79}};
    long sel[2][3][3] = {
        {{1, 1, 1}, {0, 2, 0}, {0, 1, 2}}, {{4, 4, 4}, {3, 5, 3}, {3, 4, 5}}
    };

    switch (g_8C18F1FC) {
    case 0:
        f_8C095750();
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        f_8C060FF2();
        f_8C06154C(0, 1, 0);
        f_8C06154C(60, 1, 0);
        f_8C06154C(81, 1, 0);
        f_8C06154C(bg[0][g_8C27CBA4[0].b5 - 1], 1, 0);
        f_8C06154C(bg[1][g_8C27CBA4[1].b5 - 1], 1, 0);
        if (!g_8C18F200[0]) {
            f_8C06154C(frame[0][g_8C27CBA4[0].b5 - 1], 1, 0);
        }
        if (!g_8C18F200[1]) {
            f_8C06154C(frame[1][g_8C27CBA4[1].b5 - 1], 1, 0);
        }
        g_8C18F1FC = 1;
        break;
    case 1:
        if (f_8C06175A(bg[0][g_8C27CBA4[0].b5 - 1], 0) &&
            f_8C06175A(bg[1][g_8C27CBA4[1].b5 - 1], 0)) {
            g_8C18F1FC++;
            } else {
            break;
            }
    case 2:
        f_8C06154C(89, 1, 0);
        g_8C18F1FC++;
    case 3:
        if (f_8C06175A(89, 0)) {
            f_8C061388();
            g_8C18F1FC = 16;
        } else {
            break;
        }
    case 16:
        f_8C06154C(1, 1, 0);
        f_8C06154C(61, 1, 0);
        f_8C06154C(82, 1, 0);
        nt = f_8C079918(f_8C06ACF4, "", 10, 12, 0);
        face = nt->work;
        face->player = 0;
        face->state = 0;
        face->l4 = 0;
        g_8C18EF58[face->player] = nt;
        nt = f_8C079918(f_8C06ACF4, "", 10, 12, 0);
        face = nt->work;
        face->player = 1;
        face->state = 0;
        face->l4 = 0;
        g_8C18EF58[face->player] = nt;
        nt = f_8C079918(f_8C06B1E0, "LSelCorsol1P", 11, 3, 0);
        cur = nt->work;
        cur->player = 0;
        cur->b1 = 0;
        cur->b2 = -1;
        g_8C18EF50[cur->player] = nt;
        nt = f_8C079918(f_8C06B1E0, "LSelCorsol2P", 11, 3, 0);
        cur = nt->work;
        cur->player = 1;
        cur->b1 = 0;
        cur->b2 = -1;
        g_8C18EF50[cur->player] = nt;
        nt = f_8C079918(f_8C06C2A4, "LSelLine1P", 12, 144, 0);
        line = nt->work;
        line->player = 0;
        line->b1 = -1;
        line->x = 0;
        line->y = 0;
        line->z = 10.0f;
        g_8C18EF78[line->player] = nt;
        nt = f_8C079918(f_8C06C2A4, "LSelLine2P", 12, 144, 0);
        line = nt->work;
        line->player = 1;
        line->b1 = -1;
        line->x = 0;
        line->y = 0;
        line->z = 10.0f;
        g_8C18EF78[line->player] = nt;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < g_8C27CBA4[i].b5; j++) {
                k = i * 3 + g_8C27CBA4[i].b5 - 1;
                nt = f_8C079918(f_8C06B94C, "", 13, 180, 0);
                mw = nt->work;
                mw->player = i;
                mw->slot = j;
                mw->l8 = i + 1;
                mw->l12 = -1;
                mw->l16 = -1;
                mw->l20 = sel[i][g_8C27CBA4[i].b5 - 1][j];
                mw->x = x[k][j];
                mw->y = y[k][j];
                mw->z = 10.0f;
                mw->l28 = 255;
                mw->l32 = -1;
                g_8C18EF38[mw->player][mw->slot] = nt;
            }
        }
        nt = f_8C079918(f_8C06B4A2, "LR", 14, 148, 0);
        lr = nt->work;
        lr->player = 0;
        lr->b1 = -1;
        lr->x = 3;
        lr->y = 399;
        lr->z = 15.0f;
        lr->b146 = 0;
        lr->w144 = 248;
        g_8C18EF30[0] = nt;
        nt = f_8C079918(f_8C06B4A2, "LR", 14, 148, 0);
        lr = nt->work;
        lr->player = 1;
        lr->b1 = -1;
        lr->x = 389;
        lr->y = 399;
        lr->z = 15.0f;
        lr->b146 = 2;
        lr->w144 = 248;
        g_8C18EF30[1] = nt;
        nt = f_8C079918(f_8C06B886, "LR", 15, 144, 0);
        arrow = nt->work;
        arrow->player = 0;
        arrow->b1 = 0;
        arrow->x = 224;
        arrow->y = 409;
        arrow->z = 15.0f;
        g_8C18EF70[arrow->player] = nt;
        nt = f_8C079918(f_8C06B886, "LR", 15, 144, 0);
        arrow = nt->work;
        arrow->player = 1;
        arrow->b1 = 0;
        arrow->x = 342;
        arrow->y = 409;
        arrow->z = 15.0f;
        g_8C18EF70[arrow->player] = nt;
        g_8C18F1FC = 32;
    case 32:
        g_8C18EF2C[1]--;
        if (g_8C18EF2C[1] < 0) {
            g_8C18EF2C[1] = 60;
            g_8C18EF2C[0]--;
        }
        if (g_8C18EF2C[0] < 0) {
            g_8C18F182 = 1;
            g_8C18EF2C[0] = 0;
        }
        n = 0;
        for (i = 0; i < 2; i++) {
            nt = g_8C18EF58[i];
            face = nt->work;
            if (face->state == 48) {
                n++;
            }
        }
        if (n == 2) {
            g_8C18F1FC = 48;
        }
        break;
    case 48:
        g_8C18F1FD = 1;
        break;
    }
}

/* the leader select's end: free its textures and files */
void f_8C06AB6C(void)
{
    long i;

    f_8C079850();
    f_8C0A0906();
    f_8C0A2038();
    njReleaseTexture(&g_8C1294A4);
    f_8C060E54();
    f_8C0BEC9C();
    for (i = 0; i < 7; i++) {
        f_8C0BEB70(&g_8C18F18C[i]);
    }
}

/* a debug team: character c leads, the two others empty */
void f_8C06ABE8(long player, short c)
{
    long j;
    MEMBER *m;
    char x;
    char y;

    g_8C27CBA4[player].b1 = 0;
    g_8C27CBA4[player].b2 = 0;
    for (j = 0; j < 3; j++) {
        m = &g_8C27CBA4[player].team[j];
        m->b5 = 255;
        m->b4 = 255;
    }
    for (j = 0; j < 3; j++) {
        m = &g_8C27CBA4[player].team[j];
        m->b0 = 0;
        if (j) {
            m->b4 = c;
            m->b5 = 0;
            m->b6 = 0;
        } else {
            m->b4 = c;
            m->b5 = 255;
            y = f_8C06E138(c, x = f_8C06E2B4(256));
            m->b5 = y;
            m->b6 = y;
        }
    }
}

/* a player's leader: wait for the cursor's pick, then put the leader's portrait up */
void f_8C06ACF4(TASK *t)
{
    long j;
    TASK *nt;
    LCURSOR_WORK *cur;
    LPANEL_WORK *lr;
    LMEMBER_WORK *mw;
    LPANEL_WORK *line;
    LFACE_WORK *face;
    char order[3][3] = {{0, 1, 2}, {1, 0, 2}, {2, 1, 0}};
    char line_of[3][3] = {{1, 0, 0}, {0, 2, 0}, {0, 1, 2}};
    long face_spr[2][3][3] = {
        {{14, 14, 14}, {17, 17, 16}, {21, 19, 20}}, {{43, 43, 43}, {46, 46, 45}, {50, 48, 49}}
    };
    long name_spr[2][3][3] = {
        {{70, 70, 70}, {74, 74, 72}, {74, 70, 72}}, {{76, 76, 76}, {80, 80, 78}, {80, 76, 78}}
    };

    face = t->work;
    switch (face->state) {
    case 0:
        nt = g_8C18EF50[face->player];
        cur = nt->work;
        cur->b2 = 0;
        nt = g_8C18EF30[face->player];
        lr = nt->work;
        lr->b1 = 0;
        face->state = 1;
        break;
    case 1:
        nt = g_8C18EF50[face->player];
        cur = nt->work;
        nt = g_8C18EF78[face->player];
        line = nt->work;
        if (g_8C18F200[face->player] == 0) {
            line->b1 = line_of[g_8C27CBA4[face->player].b5 - 1][cur->b1];
        } else {
            line->b1 = -1;
        }
        for (j = 0; j < g_8C27CBA4[face->player].b5; j++) {
            nt = g_8C18EF38[face->player][j];
            mw = nt->work;
            if (g_8C27CBA4[face->player].b10 == 1) {
                if (cur->b1 == j) {
                    mw->l8 = 6;
                } else {
                    mw->l8 = face->player + 1;
                }
            } else {
                mw->l8 = face->player + 1;
            }
        }
        if (cur->b2) {
            face->state = 2;
            face->l4 = 0;
        }
        break;
    case 2:
        nt = g_8C18EF30[face->player];
        lr = nt->work;
        lr->b1 = 64;
        nt = g_8C18EF78[face->player];
        line = nt->work;
        line->b1 = -1;
        for (j = 0; j < g_8C27CBA4[face->player].b5; j++) {
            nt = g_8C18EF38[face->player][j];
            mw = nt->work;
            mw->l8 = -1;
            mw->l32 = -1;
            mw->l20 = -1;
            mw->l16 = -1;
            f_8C079A54(nt);
        }
        nt = g_8C18EF50[face->player];
        cur = nt->work;
        if (g_8C18F200[face->player] == 0) {
            face->spr = name_spr[face->player][g_8C27CBA4[face->player].b5 - 1][cur->b1];
            f_8C06154C(face->spr, 1, 0);
        }
        face->spr = face_spr[face->player][g_8C27CBA4[face->player].b5 - 1][cur->b1];
        f_8C06154C(face->spr, 1, 0);
        face->state = 3;
        break;
    case 3:
        if (f_8C06175A(face->spr, 0)) {
            face->state = 48;
        } else {
            break;
        }
    case 48:
        break;
    }
}

/* a player's cursor on the leader select: left and right move it, a button picks, the
 * random button jumps; the computer picks at random */
void f_8C06B1E0(TASK *t)
{
    unsigned short in;
    unsigned short trig;
    LCURSOR_WORK *cur;
    PLAYER *p;
    long pick[3][2] = {{1, 2}, {0, 2}, {0, 1}};
    long r;

    cur = t->work;
    p = &g_8C27CBA4[cur->player];
    if (cur->b2 >= 0) {
        if (p->b10 == 1) {
            if (!(p->f80 & 2)) {
                in = f_8C07A47E(cur->player, 2);
                trig = f_8C07A47E(cur->player, 1);
                if (g_8C18F182) {
                    in = 256;
                }
                if (in & 0x1F00) {
                    p->f80 |= 2;
                    p->b1 = cur->b1;
                    f_8C0A2060(294, 0);
                    cur->b2 = 1;
                    if (trig & 0x2000) {
                        p->b2 = 1;
                    }
                    return;
                } else if (in & 1) {
                    cur->b1--;
                    f_8C0A2060(293, 0);
                } else if (in & 2) {
                    cur->b1++;
                    f_8C0A2060(293, 0);
                } else if (trig & 0x2000) {
                    r = rand() * (2.0f / 32768.0f);
                    cur->b1 = pick[cur->b1][r];
                    f_8C0A2060(293, 0);
                }
                if (cur->b1 < 0) {
                    cur->b1 = g_8C27CBA4[cur->player].b5 - 1;
                }
                if (cur->b1 >= g_8C27CBA4[cur->player].b5) {
                    cur->b1 = 0;
                }
                g_8C18F15E[cur->player] = cur->b1;
            } else {
                cur->b2 = 1;
                cur->b1 = p->b1;
                g_8C18F15E[cur->player] = cur->b1;
                return;
            }
        } else {
            if (cur->b2 == 0) {
                if (g_8C27CBA4[cur->player].b5 != 1) {
                    p->b1 = (long)(rand() * (18.0f / 32768.0f)) % 3;
                } else {
                    p->b1 = 0;
                }
            }
            cur->b2 = 1;
            cur->b1 = p->b1;
            g_8C18F15E[cur->player] = cur->b1;
            return;
        }
    }
    return;
}

/* the banner over a player's side: which of five it shows (0 pick your leader, 16 ..., 64 the
 * leader is chosen), each step once */
void f_8C06B4A2(TASK *t)
{
    LPANEL_WORK *lr;

    lr = t->work;
    switch (lr->b1) {
    case 0:
        if (!lr->player) {
            f_8C061622(5, 0);
            f_8C061622(6, 0);
            f_8C061622(7, 0);
            f_8C061622(8, 0);
            f_8C061622(9, 0);
            f_8C06154C(5, 1, 0);
        } else {
            f_8C061622(34, 0);
            f_8C061622(35, 0);
            f_8C061622(36, 0);
            f_8C061622(37, 0);
            f_8C061622(38, 0);
            f_8C06154C(34, 1, 0);
        }
        lr->b1++;
        break;
    case 1:
        break;
    case 16:
        if (!lr->player) {
            f_8C061622(5, 0);
            f_8C061622(6, 0);
            f_8C061622(7, 0);
            f_8C061622(8, 0);
            f_8C061622(9, 0);
            f_8C06154C(6, 1, 0);
        } else {
            f_8C061622(34, 0);
            f_8C061622(35, 0);
            f_8C061622(36, 0);
            f_8C061622(37, 0);
            f_8C061622(38, 0);
            f_8C06154C(35, 1, 0);
        }
        lr->b1++;
        break;
    case 17:
        break;
    case 32:
        if (!lr->player) {
            f_8C061622(5, 0);
            f_8C061622(6, 0);
            f_8C061622(7, 0);
            f_8C061622(8, 0);
            f_8C061622(9, 0);
            f_8C06154C(7, 1, 0);
        } else {
            f_8C061622(34, 0);
            f_8C061622(35, 0);
            f_8C061622(36, 0);
            f_8C061622(37, 0);
            f_8C061622(38, 0);
            f_8C06154C(36, 1, 0);
        }
        lr->b1++;
        break;
    case 33:
        break;
    case 48:
        if (!lr->player) {
            f_8C061622(5, 0);
            f_8C061622(6, 0);
            f_8C061622(7, 0);
            f_8C061622(8, 0);
            f_8C061622(9, 0);
            f_8C06154C(8, 1, 0);
        } else {
            f_8C061622(34, 0);
            f_8C061622(35, 0);
            f_8C061622(36, 0);
            f_8C061622(37, 0);
            f_8C061622(38, 0);
            f_8C06154C(37, 1, 0);
        }
        lr->b1++;
        break;
    case 49:
        break;
    case 64:
        if (!lr->player) {
            f_8C061622(5, 0);
            f_8C061622(6, 0);
            f_8C061622(7, 0);
            f_8C061622(8, 0);
            f_8C061622(9, 0);
            f_8C06154C(9, 1, 0);
        } else {
            f_8C061622(34, 0);
            f_8C061622(35, 0);
            f_8C061622(36, 0);
            f_8C061622(37, 0);
            f_8C061622(38, 0);
            f_8C06154C(38, 1, 0);
        }
        lr->b1++;
        break;
    case 65:
        break;
    default:
        break;
    }
}

/* where a thing w wide starts in total: 0 left, 1 right, 2 centred */
short f_8C06B818(unsigned char align, unsigned char total, unsigned short w)
{
    short x;

    switch (align) {
    case 0:
        x = 0;
        break;
    case 1:
        x = (long)(total - w);
        break;
    case 2:
        x = (total - w) / 2;
        break;
    }
    return x;
}

/* the arrow under a player's side: which one it shows */
void f_8C06B886(TASK *t)
{
    LPANEL_WORK *arrow;
    long side;
    long spr[2][3] = {{63, 64, 65}, {66, 67, 68}};

    arrow = t->work;
    side = arrow->player & 1;
    switch (arrow->b1) {
    case 0:
        break;
    case 16:
        f_8C06154C(spr[side][0], 1, 0);
        arrow->b1 = 64;
        break;
    case 32:
        f_8C06154C(spr[side][1], 1, 0);
        arrow->b1 = 64;
        break;
    case 48:
        f_8C06154C(spr[side][2], 1, 0);
        arrow->b1 = 64;
        break;
    case 64:
        break;
    }
}

/* a team member's portrait on the leader select, its colour frame and number */
void f_8C06B94C(TASK *t)
{
    LMEMBER_WORK *mw;
    struct {
        long count;
        void *ptr;
        char data[960];
    } batch;
    long unused4;
    long col;

    batch.count = 0;
    batch.ptr = batch.data;
    mw = t->work;
    switch (mw->l20) {
    case 0:
        f_8C06DE4C(&batch, 0, 0, 0, 0.0f, 1.0f, 1.0f, 0, 208, 144, 144, 0, 0, 0, 1024, 1024, -1,
                   -1, -1, -1);
        break;
    case 1:
        f_8C06DE4C(&batch, 0, 0, 0, 0.0f, 1.0f, 1.0f, 152, 208, 144, 144, 0, 0, 0, 1024, 1024, -1,
                   -1, -1, -1);
        break;
    case 2:
        f_8C06DE4C(&batch, 0, 0, 0, 0.0f, 1.0f, 1.0f, 304, 208, 144, 144, 0, 0, 0, 1024, 1024, -1,
                   -1, -1, -1);
        break;
    case 3:
        f_8C06DE4C(&batch, 0, 0, 0, 0.0f, 1.0f, 1.0f, 456, 208, 144, 144, 0, 0, 0, 1024, 1024, -1,
                   -1, -1, -1);
        break;
    case 4:
        f_8C06DE4C(&batch, 0, 0, 0, 0.0f, 1.0f, 1.0f, 608, 208, 144, 144, 0, 0, 0, 1024, 1024, -1,
                   -1, -1, -1);
        break;
    case 5:
        f_8C06DE4C(&batch, 0, 0, 0, 0.0f, 1.0f, 1.0f, 760, 208, 144, 144, 0, 0, 0, 1024, 1024, -1,
                   -1, -1, -1);
        break;
    }
    switch (mw->l8) {
    case 0:
        f_8C06DE4C(&batch, 0, 0, 0, 0.0f, 1.0f, 1.0f, 0, 360, 144, 144, 0, 0, 0, 1024, 1024, -1,
                   -1, -1, -1);
        break;
    case 1:
        f_8C06DE4C(&batch, 0, 0, 0, 0.0f, 1.0f, 1.0f, 152, 360, 144, 144, 0, 0, 0, 1024, 1024, -1,
                   -1, -1, -1);
        break;
    case 2:
        f_8C06DE4C(&batch, 0, 0, 0, 0.0f, 1.0f, 1.0f, 304, 360, 144, 144, 0, 0, 0, 1024, 1024, -1,
                   -1, -1, -1);
        break;
    case 3:
        f_8C06DE4C(&batch, 0, 0, 0, 0.0f, 1.0f, 1.0f, 456, 360, 144, 144, 0, 0, 0, 1024, 1024, -1,
                   -1, -1, -1);
        break;
    case 4:
        f_8C06DE4C(&batch, 0, 0, 0, 0.0f, 1.0f, 1.0f, 608, 360, 144, 144, 0, 0, 0, 1024, 1024, -1,
                   -1, -1, -1);
        break;
    case 5:
        f_8C06DE4C(&batch, 0, 0, 0, 0.0f, 1.0f, 1.0f, 760, 360, 144, 144, 0, 0, 0, 1024, 1024, -1,
                   -1, -1, -1);
        break;
    case 6:
        if (mw->l12 != mw->l8) {
            mw->blink = 1;
        }
        if (mw->blink % 2) {
            f_8C06DE4C(&batch, 0, 0, 0, 0.0f, 1.0f, 1.0f, 0, 360, 144, 144, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
        } else if (mw->player) {
            f_8C06DE4C(&batch, 0, 0, 0, 0.0f, 1.0f, 1.0f, 304, 360, 144, 144, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
        } else {
            f_8C06DE4C(&batch, 0, 0, 0, 0.0f, 1.0f, 1.0f, 152, 360, 144, 144, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
        }
        mw->blink++;
        break;
    }
    switch (mw->player) {
    case 0:
    case 2:
        f_8C06DE4C(&batch, mw->player * 3 + mw->slot + 1, 8, 8, 0.0f, 1.0f, 1.0f, 0, 0, 128, 128,
                   1, 0, 0, 128, 128, -1, -1, -1, -1);
        break;
    case 1:
    case 3:
        f_8C06DE4C(&batch, mw->player * 3 + mw->slot + 1, 8, 8, 0.0f, 1.0f, 1.0f, 0, 0, 128, 128,
                   0, 0, 0, 128, 128, -1, -1, -1, -1);
        break;
    }
    switch (mw->l16) {
    case 0:
        f_8C06DE4C(&batch, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 512, 144, 144, 0, 0, 0, 1024, 1024,
                   0x4CFFFFFF, 0x4CFFFFFF, 0x4CFFFFFF, 0x4CFFFFFF);
        f_8C06DE4C(&batch, 0, 43, 41, 2.0f, 1.0f, 1.0f, 272, 152, 56, 56, 0, 0, 0, 1024, 1024, -1,
                   -1, -1, -1);
        break;
    case 1:
        f_8C06DE4C(&batch, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 512, 144, 144, 0, 0, 0, 1024, 1024,
                   0x4CFFFFFF, 0x4CFFFFFF, 0x4CFFFFFF, 0x4CFFFFFF);
        f_8C06DE4C(&batch, 0, 42, 41, 2.0f, 1.0f, 1.0f, 336, 152, 64, 56, 0, 0, 0, 1024, 1024, -1,
                   -1, -1, -1);
        break;
    case 2:
        f_8C06DE4C(&batch, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 512, 144, 144, 0, 0, 0, 1024, 1024,
                   0x4CFFFFFF, 0x4CFFFFFF, 0x4CFFFFFF, 0x4CFFFFFF);
        f_8C06DE4C(&batch, 0, 43, 41, 2.0f, 1.0f, 1.0f, 408, 152, 64, 56, 0, 0, 0, 1024, 1024, -1,
                   -1, -1, -1);
        break;
    }
    switch (mw->l32) {
    case 0:
        col = mw->l28 << 24 | 0xFFFFFF;
        f_8C06DE4C(&batch, 0, 0, 0, 0.0f, 1.0f, 1.0f, 0, 360, 144, 144, 0, 0, 0, 1024, 1024, col,
                   col, col, col);
        mw->l28 -= 18;
        if (mw->l28 < 0) {
            mw->l28 = 255;
            mw->l32 = -1;
        }
        break;
    }
    njSetTexture(&g_8C1294A4);
    f_8C0941BC(batch.data, batch.count, mw->x, mw->y, mw->z);
    mw->l12 = mw->l8;
}

/* the lines from a player's chosen leader to the three member slots */
void f_8C06C2A4(TASK *t)
{
    LPANEL_WORK *line;
    struct {
        long count;
        void *ptr;
        char data[960];
    } batch;

    batch.count = 0;
    batch.ptr = batch.data;
    line = t->work;
    switch (line->player) {
    case 0:
        switch (line->b1) {
        case 0:
            f_8C06DE4C(&batch, 0, 0, 47, 0.0f, 1.0f, 1.0f, 528, 96, 168, 24, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            break;
        case 1:
            f_8C06DE4C(&batch, 0, 0, 120, 0.0f, 1.0f, 1.0f, 528, 128, 120, 24, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            break;
        case 2:
            f_8C06DE4C(&batch, 0, 0, 353, 0.0f, 1.0f, 1.0f, 528, 160, 176, 24, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            break;
        case 3:
            f_8C06DE4C(&batch, 0, 0, 47, 0.0f, 1.0f, 1.0f, 576, 0, 168, 24, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            f_8C06DE4C(&batch, 0, 0, 120, 0.0f, 1.0f, 1.0f, 544, 32, 120, 24, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            f_8C06DE4C(&batch, 0, 0, 353, 0.0f, 1.0f, 1.0f, 528, 64, 176, 24, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            break;
        case 4:
            f_8C06DE4C(&batch, 0, 0, 47, 0.0f, 1.0f, 1.0f, 576, 0, 168, 24, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            f_8C06DE4C(&batch, 0, 0, 353, 0.0f, 1.0f, 1.0f, 528, 64, 176, 24, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            break;
        case 5:
            f_8C06DE4C(&batch, 0, 0, 120, 0.0f, 1.0f, 1.0f, 544, 32, 120, 24, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            break;
        }
        break;
    case 1:
        switch (line->b1) {
        case 0:
            f_8C06DE4C(&batch, 0, 472, 47, 0.0f, 1.0f, 1.0f, 704, 96, 168, 24, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            break;
        case 1:
            f_8C06DE4C(&batch, 0, 520, 120, 0.0f, 1.0f, 1.0f, 656, 128, 120, 24, 0, 0, 0, 1024,
                       1024, -1, -1, -1, -1);
            break;
        case 2:
            f_8C06DE4C(&batch, 0, 464, 353, 0.0f, 1.0f, 1.0f, 712, 160, 176, 24, 0, 0, 0, 1024,
                       1024, -1, -1, -1, -1);
            break;
        case 3:
            f_8C06DE4C(&batch, 0, 472, 47, 0.0f, 1.0f, 1.0f, 752, 0, 168, 24, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            f_8C06DE4C(&batch, 0, 520, 120, 0.0f, 1.0f, 1.0f, 672, 32, 120, 24, 0, 0, 0, 1024,
                       1024, -1, -1, -1, -1);
            f_8C06DE4C(&batch, 0, 464, 353, 0.0f, 1.0f, 1.0f, 712, 64, 176, 24, 0, 0, 0, 1024,
                       1024, -1, -1, -1, -1);
            break;
        case 4:
            f_8C06DE4C(&batch, 0, 472, 47, 0.0f, 1.0f, 1.0f, 752, 0, 168, 24, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            f_8C06DE4C(&batch, 0, 464, 353, 0.0f, 1.0f, 1.0f, 712, 64, 176, 24, 0, 0, 0, 1024,
                       1024, -1, -1, -1, -1);
            break;
        case 5:
            f_8C06DE4C(&batch, 0, 520, 120, 0.0f, 1.0f, 1.0f, 672, 32, 120, 24, 0, 0, 0, 1024,
                       1024, -1, -1, -1, -1);
            break;
        }
        break;
    }
    njSetTexture(&g_8C1294A4);
    f_8C0941BC(batch.data, batch.count, line->x, line->y, line->z);
}
/* start the order select */
void f_8C06C91C(TASK *t)
{
    f_8C095854();
    g_8C18F1FE = 0;
    g_8C18F1FF = 0;
    f_8C079918(f_8C06CAE0, "OrderDirector", 9, 4, 0);
    f_8C066624();
    f_8C079B32(f_8C06C984, t);
}

/* wait for the orders, then copy each team's picks into their fighting order */
void f_8C06C984(TASK *t)
{
    long i;
    long j;

    if (g_8C18F1FF) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                g_8C27CBA4[i].team[j].b1 = g_8C27CBA4[i].team[j].b4;
                g_8C27CBA4[i].team[j].b2 = g_8C27CBA4[i].team[j].b5;
                g_8C27CBA4[i].team[j].b3 = g_8C27CBA4[i].team[j].b6;
            }
        }
        f_8C095800();
        f_8C079B32(f_8C06CA7C, t);
    }
}

/* the order select's end: free the leader select's textures, then on to the next scene */
void f_8C06CA7C(TASK *t)
{
    g_8C27CAA4 = 255;
    f_8C0DB380();
    f_8C06AB6C();
    if (g_8C35AB38[0] & 0x100000) {
        f_8C079B32(f_8C06E0F2, t);
    } else {
        f_8C079B50(t);
    }
}

/* "OrderDirector": the background and frames, each side's order panel and cursor, then count
 * the time down until both orders are in */
void f_8C06CAE0(TASK *t)
{
    long i;
    long unused36;
    long n;
    TASK *nt2;
    TASK *nt;
    OCURSOR_WORK *cw;
    OFACE_WORK *ow;
    long unused12;
    long unused8;
    LPANEL_WORK *arrow;
    LPANEL_WORK *line;

    switch (g_8C18F1FE) {
    case 0:
        f_8C06154C(90, 1, 0);
        g_8C18F1FE++;
    case 1:
        if (f_8C06175A(90, 0)) {
            g_8C18F1FE++;
        } else {
            break;
        }
    case 2:
        switch (g_8C27CBA4[0].b5) {
        case 1:
            f_8C06154C(10, 1, 0);
            f_8C06154C(83, 1, 0);
            g_8C18F204 = 83;
            break;
        case 2:
            f_8C06154C(11, 1, 0);
            f_8C06154C(84, 1, 0);
            g_8C18F204 = 84;
            break;
        case 3:
            f_8C06154C(12, 1, 0);
            f_8C06154C(85, 1, 0);
            g_8C18F204 = 85;
            break;
        }
        switch (g_8C27CBA4[1].b5) {
        case 1:
            f_8C06154C(39, 1, 0);
            f_8C06154C(86, 1, 0);
            break;
        case 2:
            f_8C06154C(40, 1, 0);
            f_8C06154C(87, 1, 0);
            break;
        case 3:
            f_8C06154C(41, 1, 0);
            f_8C06154C(88, 1, 0);
            break;
        }
        g_8C18F1FE++;
    case 3:
        if (f_8C06175A(g_8C18F204, 0)) {
            nt = f_8C079918(f_8C06D068, "", 10, 12, 0);
            ow = nt->work;
            ow->player = 0;
            ow->state = 0;
            ow->l4 = 0;
            g_8C18EF68[ow->player] = nt;
            nt = f_8C079918(f_8C06D068, "", 10, 12, 0);
            ow = nt->work;
            ow->player = 1;
            ow->state = 0;
            ow->l4 = 0;
            g_8C18EF68[ow->player] = nt;
            nt = f_8C079918(f_8C06D89C, "LR", 11, 5, 0);
            cw = nt->work;
            cw->player = 0;
            cw->b1 = 0;
            cw->b2 = 0;
            cw->b3 = 0;
            cw->b4 = 0;
            g_8C18EF60[cw->player] = nt;
            nt = f_8C079918(f_8C06D89C, "LR", 11, 5, 0);
            cw = nt->work;
            cw->player = 1;
            cw->b1 = 0;
            cw->b2 = 0;
            cw->b3 = 0;
            cw->b4 = 0;
            g_8C18EF60[cw->player] = nt;
            nt2 = g_8C18EF78[0];
            line = nt2->work;
            line->b1 = -1;
            nt2 = g_8C18EF78[1];
            line = nt2->work;
            line->b1 = -1;
            g_8C18F1FE++;
        }
        break;
    case 4:
        g_8C18EF2C[1]--;
        if (g_8C18EF2C[1] < 0) {
            g_8C18EF2C[1] = 60;
            g_8C18EF2C[0]--;
        }
        if (g_8C18EF2C[0] < 0) {
            g_8C18F182 = 1;
            g_8C18EF2C[0] = 0;
        }
        for (i = 0; i < 2; i++) {
            nt2 = g_8C18EF60[i];
            cw = nt2->work;
            nt2 = g_8C18EF70[i];
            arrow = nt2->work;
            arrow->b1 = cw->b1;
            switch (cw->b1) {
            case 0:
                arrow->b1 = 0;
                break;
            case 1:
                arrow->b1 = 16;
                break;
            case 2:
                arrow->b1 = 32;
                break;
            case 3:
                arrow->b1 = 48;
                break;
            }
        }
        n = 0;
        for (i = 0; i < 2; i++) {
            nt = g_8C18EF68[i];
            ow = nt->work;
            if (ow->state == 50) {
                n++;
            }
        }
        if (n == 2) {
            g_8C18F1FE++;
        }
        break;
    case 5:
        for (i = 0; i < 2; i++) {
            nt = g_8C18EF68[i];
            ow = nt->work;
            ow->state = 64;
        }
        g_8C18F1FE++;
        break;
    case 6:
        n = 0;
        for (i = 0; i < 2; i++) {
            nt = g_8C18EF68[i];
            ow = nt->work;
            if (ow->state == 80) {
                n++;
            }
        }
        if (n == 2) {
            g_8C18F17E[1] = 60;
            g_8C18F17E[0] = 0;
            g_8C18F1FE++;
        }
        break;
    case 7:
        g_8C18F17E[1]--;
        if (g_8C18F17E[1] < 0) {
            g_8C18F17E[1] = 60;
            g_8C18F17E[0]--;
        }
        if (g_8C18F17E[0] < 0) {
            g_8C18F182 = 1;
            g_8C18F17E[0] = 0;
        }
        if (g_8C18F182) {
            g_8C18F1FE++;
        }
        break;
    case 8:
        f_8C0A1D8E();
        f_8C06154C(62, 1, 0);
        g_8C18F1FE++;
    case 9:
        if (f_8C06175A(62, 0)) {
            g_8C18F1FE++;
            njSetBackColor(0, 0, 0);
        } else {
            break;
        }
    case 10:
        g_8C18F1FF = 1;
        break;
    }
}

/* a player's order panel: each member's portrait comes up as the cursor passes it, then all
 * three in the chosen order */
void f_8C06D068(TASK *t)
{
    long j;
    TASK *nt;
    OCURSOR_WORK *cw;
    LPANEL_WORK *lr;
    long unused160;
    long unused156;
    OFACE_WORK *ow;
    char ch = 0;
    unsigned char m;
    long unused144;
    long row;
    long spr;
    long k;
    long name_spr[2][3][3] = {
        {{28, 29, 30}, {22, 23, 24}, {25, 26, 27}}, {{57, 58, 59}, {51, 52, 53}, {54, 55, 56}}
    };
    long face_spr[2][3] = {{13, 15, 18}, {42, 44, 47}};
    long rows[3][3] = {{1, 1, 1}, {0, 2, 0}, {0, 1, 2}};

    ow = t->work;
    switch (ow->state) {
    case 0:
        nt = g_8C18EF30[ow->player];
        lr = nt->work;
        lr->b1 = 16;
        ow->state++;
    case 1:
        nt = g_8C18EF60[ow->player];
        cw = nt->work;
        if (cw->b1 >= 1) {
            ow->l4 = 0;
            m = g_8C27CBA4[ow->player].b40[0];
            ch = g_8C27CBA4[ow->player].team[m].b16;
            spr = face_spr[ow->player][g_8C27CBA4[ow->player].b5 - 1];
            f_8C06154C(spr, 1, 0);
            ow->spr = spr;
            if (ch & 0x80) {
                k = m;
                row = rows[g_8C27CBA4[ow->player].b5 - 1][k];
                spr = name_spr[ow->player][row][0];
                f_8C06154C(spr, 1, 0);
            }
            if (cw->b3) {
                ow->state = 48;
            } else {
                ow->state = 16;
            }
        }
        break;
    case 16:
        nt = g_8C18EF30[ow->player];
        lr = nt->work;
        lr->b1 = 32;
        ow->state++;
    case 17:
        nt = g_8C18EF60[ow->player];
        cw = nt->work;
        if (cw->b1 >= 2) {
            ow->l4 = 0;
            m = g_8C27CBA4[ow->player].b40[1];
            ch = g_8C27CBA4[ow->player].team[m].b16;
            spr = face_spr[ow->player][g_8C27CBA4[ow->player].b5 - 1];
            f_8C06154C(spr, 1, 0);
            ow->spr = spr;
            if (ch & 0x80) {
                k = m;
                row = rows[g_8C27CBA4[ow->player].b5 - 1][k];
                spr = name_spr[ow->player][row][1];
                f_8C06154C(spr, 1, 0);
            }
            if (cw->b3) {
                ow->state = 48;
            } else {
                ow->state = 32;
            }
        }
        break;
    case 32:
        nt = g_8C18EF30[ow->player];
        lr = nt->work;
        lr->b1 = 48;
        ow->state++;
    case 33:
        nt = g_8C18EF60[ow->player];
        cw = nt->work;
        if (cw->b1 >= 3) {
            ow->l4 = 0;
            m = g_8C27CBA4[ow->player].b40[2];
            ch = g_8C27CBA4[ow->player].team[m].b16;
            spr = face_spr[ow->player][g_8C27CBA4[ow->player].b5 - 1];
            f_8C06154C(spr, 1, 0);
            ow->spr = spr;
            if (ch & 0x80) {
                k = m;
                row = rows[g_8C27CBA4[ow->player].b5 - 1][k];
                spr = name_spr[ow->player][row][2];
                f_8C06154C(spr, 1, 0);
            }
            ow->state = 48;
        }
        break;
    case 48:
        nt = g_8C18EF30[ow->player];
        lr = nt->work;
        lr->b1 = 64;
        ow->state++;
    case 49:
        if (f_8C06175A(ow->spr, 0)) {
            ow->state++;
        }
        break;
    case 50:
        break;
    case 64:
        spr = face_spr[ow->player][g_8C27CBA4[ow->player].b5 - 1];
        f_8C06154C(spr, 1, 0);
        ow->spr = spr;
        for (j = 0; j < g_8C27CBA4[ow->player].b5; j++) {
            m = g_8C27CBA4[ow->player].b40[j];
            ch = g_8C27CBA4[ow->player].team[m].b16;
            row = rows[g_8C27CBA4[ow->player].b5 - 1][m];
            spr = name_spr[ow->player][row][j];
            f_8C06154C(spr, 1, 0);
        }
        ow->state++;
    case 65:
        if (f_8C06175A(ow->spr, 0)) {
            ow->state = 80;
        }
        break;
    case 80:
        break;
    }
}

#ifdef KOFXI_PORT
void teams_ordered(long side, int all);  /* port/src/teams.c */
#endif

/* a player's order: buttons A, B and C put the next member in the slot they stand for; the
 * random button picks one of the six orders; the computer orders at random */
void f_8C06D89C(TASK *t)
{
    unsigned short in;
    OCURSOR_WORK *cw;
    long unused52;
    long flag = 0;
    unsigned short none;
    unsigned short keys[3] = {0x200, 0x500, 0x700};
    unsigned short n;
    unsigned char slot;
    char map[3][3] = {{0, 0, 0}, {0, 0, 1}, {0, 1, 2}};
    unsigned char perms[6][3] = {{0, 1, 2}, {0, 2, 1}, {1, 0, 2}, {1, 2, 0}, {2, 0, 1}, {2, 1, 0}};
    long r;
    long i;

    cw = t->work;
    if (g_8C27CBA4[cw->player].b10 == 1) {
        if (cw->b1 < g_8C27CBA4[cw->player].b5) {
            if (g_8C27CBA4[cw->player].b5 == 1) {
                in = none;
            } else {
                in = f_8C07A47E(cw->player, 1);
                if (in & 0x1000) {
                    flag = 128;
                }
                if ((in & 0x2000) && (in & 0x700) && !cw->b2) {
                    cw->b4 = (long)(rand() * (36.0f / 32768.0f)) % 6;
                    cw->b4 |= 0x80;
                }
                if (g_8C18F182) {
                    in = keys[2];
                }
            }
            n = g_8C27CBA4[cw->player].b5 - 1;
            if (cw->b4 & 0x80) {
                for (i = 0; i < 3; i++) {
                    switch (perms[cw->b4 & 0x7F][i]) {
                    case 0:
                        if (!(cw->b2 & 1) && (keys[n] & 0x100)) {
                            in = 0x100;
                        }
                        break;
                    case 1:
                        if (!(cw->b2 & 2) && (keys[n] & 0x200)) {
                            in = 0x200;
                        }
                        break;
                    case 2:
                        if (!(cw->b2 & 4) && (keys[n] & 0x400)) {
                            in = 0x400;
                        }
                        break;
                    }
                }
            }
            if ((in & 0x100) && !(cw->b2 & 1) && (keys[n] & 0x100)) {
                slot = map[n][0];
                g_8C27CBA4[cw->player].b40[cw->b1] = slot;
                g_8C27CBA4[cw->player].team[slot].b16 = cw->b1 | flag;
                cw->b2 |= 1;
                f_8C0A2060(312, 0);
                cw->b1++;
            } else if ((in & 0x200) && !(cw->b2 & 2) && (keys[n] & 0x200)) {
                slot = map[n][1];
                g_8C27CBA4[cw->player].b40[cw->b1] = slot;
                g_8C27CBA4[cw->player].team[slot].b16 = cw->b1 | flag;
                cw->b2 |= 2;
                f_8C0A2060(312, 0);
                cw->b1++;
            } else if ((in & 0x400) && !(cw->b2 & 4) && (keys[n] & 0x400)) {
                slot = map[n][2];
                g_8C27CBA4[cw->player].b40[cw->b1] = slot;
                g_8C27CBA4[cw->player].team[slot].b16 = cw->b1 | flag;
                cw->b2 |= 4;
                f_8C0A2060(312, 0);
                cw->b1++;
            }
        }
        if (cw->b1 >= g_8C27CBA4[cw->player].b5) {
            cw->b3 = 1;
        }
#ifdef KOFXI_PORT
        teams_ordered(cw->player, cw->b1 >= g_8C27CBA4[cw->player].b5);
#endif
    } else {
        cw->b3 = 1;
        if (cw->b1 < g_8C27CBA4[cw->player].b5) {
            if (g_8C27CBA4[cw->player].b5 != 1) {
                r = (long)(rand() * (36.0f / 32768.0f)) % 6;
            } else {
                r = 0;
            }
            for (i = 0; i < 3; i++) {
                g_8C27CBA4[cw->player].b40[i] = perms[r][i];
                g_8C27CBA4[cw->player].team[perms[r][i]].b16 = i;
            }
            f_8C0A2060(312, 0);
        }
        cw->b1 = 3;
    }
}

/* add a quad to a draw batch */
void f_8C06DE4C(void *batch, short n, short x, short y, float z, float sx, float sy,
                unsigned short u, unsigned short v, short w, short h, char a4, unsigned short a5,
                char a6, short tw, short th, long c0, long c1, long c2, long c3)
{
    QUAD_ENTRY *q;

    q = &((QBATCH *)batch)->ptr[((QBATCH *)batch)->count];
    q->n = n;
    q->x = x;
    q->y = y;
    q->z = z;
    q->u = u;
    q->v = v;
    q->w = w;
    q->h = h;
    q->flags = a5 << 1 | a4;
    q->b21 = a6;
    q->sx = sx;
    q->sy = sy;
    q->tw = tw;
    q->th = th;
    q->col[0] = c0;
    q->col[1] = c1;
    q->col[2] = c2;
    q->col[3] = c3;
    q->l52 = 0;
    q->l56 = 0;
    q->l60 = 0;
    q->l64 = 0;
    q->cx = 0.0f;
    q->cy = 0.0f;
    q->f76 = 0.0f;
    q->l80 = 0;
    q->l84 = 0;
    q->l88 = 0;
    q->l92 = 0;
    ((QBATCH *)batch)->count++;
}

/* add a quad that turns about (cx, cy) to a draw batch */
void f_8C06DF92(void *batch, short n, short x, short y, float z, float sx, float sy,
                unsigned short u, unsigned short v, short w, short h, char a4, unsigned short a5,
                char a6, short tw, short th, long c0, long c1, long c2, long c3, short cx, short cy,
                short a76, short a80, short a84, short a88, long a92)
{
    QUAD_ENTRY *q;

    q = &((QBATCH *)batch)->ptr[((QBATCH *)batch)->count];
    q->n = n;
    q->x = x;
    q->y = y;
    q->z = z;
    q->u = u;
    q->v = v;
    q->w = w;
    q->h = h;
    q->flags = a5 << 1 | a4;
    q->b21 = a6;
    q->sx = sx;
    q->sy = sy;
    q->tw = tw;
    q->th = th;
    q->col[0] = c0;
    q->col[1] = c1;
    q->col[2] = c2;
    q->col[3] = c3;
    q->l52 = 0;
    q->l56 = 0;
    q->l60 = 0;
    q->l64 = 0;
    q->cx = cx;
    q->cy = cy;
    q->f76 = a76;
    q->l80 = a80;
    q->l84 = a84;
    q->l88 = a88;
    q->l92 = a92;
    ((QBATCH *)batch)->count++;
}

/* after the order select: wait for a button, then on (f_8C0CA038) */
void f_8C06E0F2(TASK *t)
{
    long in;

    f_8C0B9354();
    in = f_8C07A47E(0, 2);
    if (in & 0x100) {
        f_8C079B32(f_8C0CA038, t);
    }
}

/* the colour a character gets: the one asked for, or when another player already has the same
 * character in that colour, the first colour of the character's list nobody uses */
char f_8C06E138(char c, char want)
{
    long i;
    long j;
    long found = 0;
    char order[4][12] = {
        {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}, {4, 5, 6, 7, 8, 0, 1, 2, 3, 9, 10, 11},
        {8, 9, 10, 11, 0, 1, 2, 3, 4, 5, 6, 7}, {0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3}
    };
    char used[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    char b5;
    char b4;
    unsigned char row;
    char v;
    char ret;

    PORT_ONLY(if (c >= 41 && c < 48 && want >= 0 && want < 12) want %= 6;)      /* the PS2 version's seven have six colours: the rest is empty */
    ret = want;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            b5 = g_8C27CBA4[i].team[j].b5;
            b4 = g_8C27CBA4[i].team[j].b4;
#ifdef KOFXI_PORT
            if ((unsigned char)b5 >= 12) {  /* 255: it has none yet. The board writes it on its stack */
                continue;
            }
#endif
            if (b4 == c && b5 == want) {
                found = 1;
                used[(unsigned char)b5] = 1;
            } else if (b4 == c) {
                used[(unsigned char)b5] = 1;
            }
        }
    }
    if (found) {
        row = 3;
        PORT_ONLY(row = 0;)             /* all twelve, not only the first four: with SAME CHARACTERS there may be six alike */
        for (i = 0; i < 12; i++) {
            v = order[row][i];
            PORT_ONLY(if (c >= 41 && c < 48 && v >= 6) continue;)
            if (!used[(unsigned char)v]) {
                ret = v;
                break;
            }
        }
    }
    return ret;
}

/* the colour a button picks: A-D, plus 4 with start held, 8 with the other one */
char f_8C06E2B4(unsigned short in)
{
    long base = 0;
    long r = 0;

    if (in & 0x1000) {
        base = 4;
    } else if (in & 0x2000) {
        base = 8;
    }
    if (in & 0x100) {
        r = base;
    } else if (in & 0x200) {
        r = base + 1;
    } else if (in & 0x400) {
        r = base + 2;
    } else if (in & 0x800) {
        r = base + 3;
    }
    return r;
}
