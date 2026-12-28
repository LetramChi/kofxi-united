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
    unsigned char members;      /* 5: the members still standing */
    char won;                   /* 6: bit 0, it won */
    char unk7[3];
    unsigned char played_by;    /* 10: 1 a human, 2 the CPU */
    char unk11[9];
    unsigned short wins;        /* 20: the wins in a row */
    char unk22[18];
    unsigned char order[3];     /* 40: the order of the members */
    char unk43[33];
    long score_total;           /* 76: the score */
    char unk80[172];
    SLOT team[3];               /* 252 */
    char unk348[150];
    char special_finishes;      /* 498: the special finishes */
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
extern char g_stage;
extern unsigned char g_scene_ending;
extern NJS_TEXLIST g_8C12F544;
extern short g_8C12F550[][2];
extern void *g_8C12F54C;
extern CLIPDEF g_8C12F758[];
extern PLAYER g_teams[4];
extern short g_round_timer[];   /* [0]: the time left */
extern unsigned char g_round_won_by;
extern unsigned char g_setting_wins_limit;
extern char g_stage_number;
extern unsigned char g_sides_playing;
extern void *g_loaded_files[32];

TASK *task_start(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
void task_end(TASK *t);
void task_set(void (*func)(TASK *t), TASK *t);
void task_rewind(TASK *t);
void tasks_clear(void);
void scene_set_next(void (*func)(TASK *t));
void scene_number_set(long n);
void players_give_records(void);
void join_forbid(void);
void sounds_cut_all(void);
void screen_reset(void);
void mode_reset(void);
void scene_after_stage(TASK *t);
void clip_sprites_depth(long first, long last, float z0, float dz);
void *file_read(char *name);
void *unpack_lz(void *p);
void free_and_clear(void **pp);
void file_list_clear(void);
short file_list_load(char **p, long n);
long textures_are_loaded(void);
void texture_queue_add(NJS_TEXLIST *tl);
void movies_clear(void);
void movie_add(void *a, long b, NJS_TEXLIST *tl, void *c, void *d, long e, long f);
void file_slots_clear(void);
void message_font_load(void);
void messages_load(long n);
char messages_are_loaded(void);
void clips_reset(void);
void clip_play(long n, long a, long b);
long clip_is_over(long n, long a);
unsigned char other_side(long side);
void join_allow_side(unsigned char n);
unsigned short pad_read(long pad, long kind);
void music_fade_out(void);
void movies_free(void);
void fonts_free(void);
void font_free(void);
void wins_add(long side);
void syMemSet(void *p, long c, long n);
void njReleaseTexture(NJS_TEXLIST *tl);
unsigned short pad_read_board(long pad, long kind);
void njPrint(long loc, const char *fmt, ...);
int sprintf(char *s, const char *fmt, ...);
void njSetTextureInfo(NJS_TEXINFO *info, void *tex, long type, long w, long h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned long index, unsigned long attr);

/* the movie and the table of the victory screen */
/* when something of this was made, then the pictures of the victory movie and its clips */
char g_8C12F530[] = "2005 08 07 18:11:24";

/* the file's variables, in the order they have in RAM (8C368980-8C3695F8) */
short g_victory_first_texture[6];                    /* the first texture of each picture */
unsigned char g_8C36898C[8];            /* nothing refers to it */
RESULT g_victory;
NJS_TEXNAME g_8C3689BC[64];
NJS_TEXINFO g_victory_texture_infos[64];
unsigned char g_8C3695BC[8];            /* nothing refers to it */
GRID g_victory_grids[3];
unsigned char g_victory_kind;
short g_victory_time;
unsigned char g_victory_over;
unsigned char g_victory_step;               /* the director's step */
void *g_victory_files[5];                    /* the five pictures */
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

void victory_start_menu(TASK *t);
void victory_start_kind1_menu(TASK *t);
void victory_wait(TASK *t);
void victory_end(TASK *t);
void victory_director(TASK *t);
void victory_play(TASK *t);
#ifdef KOFXI_PORT
int event_goes_on(void);
#endif
void victory_free(void);
void victory_result(long side);
void victory_results(void);
void victory_debug_start(TASK *t);
void victory_debug_wait(TASK *t);
void victory_debug_end(TASK *t);
void victory_debug_init(TASK *t);
void victory_debug_menu(TASK *t);

/* the four ways in: after the match (0 or 1 into g_victory_kind), going on to the menu or to
 * the next round */
void victory_start_menu(TASK *t)
{
    scene_number_set(776);
    players_give_records();
    screen_reset();
    tasks_clear();
    sounds_cut_all();
    g_victory_step = 0;
    g_victory_over = 0;
    g_victory_kind = 0;
    g_victory_time = 150;
    task_start(victory_director, "LeaderDirector", 9, 4, 0)->work;
    scene_set_next(victory_debug_start);
    task_set(victory_wait, t);
}

void victory_start_kind1_menu(TASK *t)
{
    scene_number_set(776);
    players_give_records();
    screen_reset();
    tasks_clear();
    sounds_cut_all();
    g_victory_step = 0;
    g_victory_over = 0;
    g_victory_kind = 1;
    g_victory_time = 150;
    task_start(victory_director, "LeaderDirector", 9, 4, 0)->work;
    scene_set_next(victory_debug_start);
    task_set(victory_wait, t);
}

void victory_start(TASK *t)
{
    scene_number_set(776);
    players_give_records();
    screen_reset();
    tasks_clear();
    sounds_cut_all();
    g_victory_step = 0;
    g_victory_over = 0;
    g_victory_kind = 0;
    g_victory_time = 150;
    task_start(victory_director, "LeaderDirector", 9, 4, 0)->work;
    scene_set_next(scene_after_stage);
    task_set(victory_wait, t);
}

void victory_start_kind1(TASK *t)
{
    scene_number_set(776);
    players_give_records();
    screen_reset();
    g_victory_step = 0;
    g_victory_over = 0;
    g_victory_kind = 1;
    g_victory_time = 150;
    task_start(victory_director, "LeaderDirector", 9, 4, 0)->work;
    scene_set_next(scene_after_stage);
    task_set(victory_wait, t);
}

/* waits for the director to be done */
void victory_wait(TASK *t)
{
    long u0;

    if (g_victory_over) {
        join_forbid();
        task_set(victory_end, t);
    }
}

void victory_end(TASK *t)
{
    g_scene_ending = 255;
    mode_reset();
    victory_free();
    task_rewind(t);
}

/* the director: loads the pictures and the movie, then plays it */
void victory_director(TASK *t)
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
    switch (g_victory_step) {
    case 0:
        victory_results();
        clip_sprites_depth(1, 100, 0.0f, 0.5f);
        g_victory_step++;
    case 1:
        p = file_read("win_000.lz");
        g_victory_files[0] = unpack_lz(p);
        free_and_clear(&p);
        sprintf(buf1, "win_b_%02d.Lz", g_stage);
        p = file_read(buf1);
        g_victory_files[1] = unpack_lz(p);
        free_and_clear(&p);
        x = g_victory.b34[2];
        sprintf(buf0, "win_c_s_%02X.lz", x);
        PORT_ONLY(sprintf(buf0, "win_c_s_%02X.lz", port_won(2, x));)
        p = file_read(buf0);
        g_victory_files[2] = unpack_lz(p);
        free_and_clear(&p);
        x = g_victory.b34[1];
        sprintf(buf0, "win_c_m_%02X.lz", x);
        PORT_ONLY(sprintf(buf0, "win_c_m_%02X.lz", port_won(1, x));)
        p = file_read(buf0);
        g_victory_files[3] = unpack_lz(p);
        free_and_clear(&p);
        x = g_victory.b34[0];
        sprintf(buf0, "win_c_l_%02X.lz", x);
        PORT_ONLY(sprintf(buf0, "win_c_l_%02X.lz", port_won(0, x));)
        p = file_read(buf0);
        g_victory_files[4] = unpack_lz(p);
        free_and_clear(&p);
        g_victory_step++;
        break;
    case 2:
        for (i = 0; i < 5; i++) {
            g_victory_first_texture[i] = 0;
        }
        njSetTextureName(g_8C3689BC, g_victory_files[0], i + 256, 0x40800000);
        g_victory_first_texture[1] = g_victory_first_texture[0] + 1;
        tex = g_victory_files[1];
        for (i = 0; i < tex->b20 * tex->b21; i++) {
            n = g_victory_first_texture[1] + i;
            njSetTextureInfo(&g_victory_texture_infos[n], (char *)tex + tex->l12 + tex->w16 * tex->w18 * i * 2,
                             256, tex->w16, tex->w18);
            njSetTextureName(&g_8C3689BC[n], &g_victory_texture_infos[n], n + 16, 0x40800000);
        }
        g_victory_first_texture[2] = g_victory_first_texture[1] + tex->b20 * tex->b21;
        tex = g_victory_files[2];
        for (i = 0; i < tex->b20 * tex->b21; i++) {
            n = g_victory_first_texture[2] + i;
            njSetTextureInfo(&g_victory_texture_infos[n], (char *)tex + tex->l12 + tex->w16 * tex->w18 * i * 2,
                             256, tex->w16, tex->w18);
            njSetTextureName(&g_8C3689BC[n], &g_victory_texture_infos[n], n + 16, 0x40800000);
        }
        g_victory_first_texture[3] = g_victory_first_texture[2] + tex->b20 * tex->b21;
        g_victory_grids[0].w0 = tex->b20;
        g_victory_grids[0].w2 = tex->b21;
        tex = g_victory_files[3];
        for (i = 0; i < tex->b20 * tex->b21; i++) {
            n = g_victory_first_texture[3] + i;
            njSetTextureInfo(&g_victory_texture_infos[n], (char *)tex + tex->l12 + tex->w16 * tex->w18 * i * 2,
                             256, tex->w16, tex->w18);
            njSetTextureName(&g_8C3689BC[n], &g_victory_texture_infos[n], n + 16, 0x40800000);
        }
        g_victory_first_texture[4] = g_victory_first_texture[3] + tex->b20 * tex->b21;
        g_victory_grids[1].w0 = tex->b20;
        g_victory_grids[1].w2 = tex->b21;
        tex = g_victory_files[4];
        for (i = 0; i < tex->b20 * tex->b21; i++) {
            n = g_victory_first_texture[4] + i;
            njSetTextureInfo(&g_victory_texture_infos[n], (char *)tex + tex->l12 + tex->w16 * tex->w18 * i * 2,
                             256, tex->w16, tex->w18);
            njSetTextureName(&g_8C3689BC[n], &g_victory_texture_infos[n], n + 16, 0x40800000);
        }
        g_victory_first_texture[5] = g_victory_first_texture[4] + tex->b20 * tex->b21;
        g_victory_grids[2].w0 = tex->b20;
        g_victory_grids[2].w2 = tex->b21;
        g_8C12F544.nbTexture = g_victory_first_texture[5];
        PORT_ONLY(port_winner_frames((short *)g_8C12F758, sizeof g_8C12F758[0], (short *)g_victory_grids,
                                     &g_8C12F550[0][0]);)
        texture_queue_add(&g_8C12F544);
        free_and_clear(&g_victory_files[0]);
        free_and_clear(&g_victory_files[1]);
        free_and_clear(&g_victory_files[2]);
        free_and_clear(&g_victory_files[3]);
        free_and_clear(&g_victory_files[4]);
        file_slots_clear();
        g_victory_step++;
        break;
    case 3:
        if (textures_are_loaded()) {
            movies_clear();
            file_list_clear();
            g_victory_step++;
        }
        break;
    case 4:
        if (file_list_load(&g_8C130450[0], 1)) {
            for (i = 0; (unsigned long)i < 1; i++) {
                PORT_ONLY(port_winner_movie(g_loaded_files[i]);)
                movie_add(g_loaded_files[i], 0, &g_8C12F544, g_8C12F550, g_8C12F758, 0, 0);
            }
            file_list_clear();
            g_victory_step++;
        }
        break;
    case 5:
        if (file_list_load(&g_8C130450[1], 1)) {
            g_8C12F54C = g_loaded_files[0];
            file_list_clear();
            g_victory_step++;
        }
        break;
    case 6:
        message_font_load();
        g_victory_step++;
    case 7:
        if (messages_are_loaded() == 1) {
            g_victory_step++;
        }
        break;
    case 8:
        messages_load(0);
        g_victory_step++;
    case 9:
        if (messages_are_loaded() == 1) {
            g_victory_step = 0;
            task_set(victory_play, t);
        }
        break;
    case 10:
        break;
    }
}

/* after the movie: the voices, then waits for a button or the time */
void victory_play(TASK *t)
{
    unsigned short key;

    switch (g_victory_step) {
    case 0:
        join_forbid();
        clips_reset();
        if (g_victory.b32 == 3) {
            clip_play(0, 1, 0);
        } else {
            clip_play(6, 1, 0);
        }
        clip_play(4, 1, 0);
        clip_play(8, 1, 0);
        switch (g_victory_kind) {
        case 0:
            if (g_victory.l0 == 1) {
                clip_play(1, 1, 0);
            } else {
                clip_play(5, 1, 0);
            }
            break;
        case 1:
            clip_play(2, 1, 0);
            g_victory.b33 = 0;
            switch (g_setting_wins_limit) {
            case 1:
                if (g_victory.l28 >= 10) {
                    clip_play(3, 1, 0);
                    g_victory.b33 = 1;
                }
                break;
            case 2:
                if (g_victory.l28 >= 20) {
                    clip_play(3, 1, 0);
                    g_victory.b33 = 1;
                }
                break;
            case 3:
                if (g_victory.l28 >= 30) {
                    clip_play(3, 1, 0);
                    g_victory.b33 = 1;
                }
                break;
            case 4:
                if (g_victory.l28 >= 1) {
#ifdef KOFXI_PORT
                    if (!event_goes_on())       /* port/src/event.c: this is not the end */
#endif
                    clip_play(3, 1, 0);
                    g_victory.b33 = 1;
                }
                break;
            case 0:
            default:
                break;
            }
            break;
        }
        switch (g_victory.b32) {
        case 3:
            clip_play(g_victory.b34[2] + 89, 1, 0);
        case 2:
            clip_play(g_victory.b34[1] + 49, 1, 0);
        case 1:
            clip_play(g_victory.b34[0] + 9, 1, 0);
            break;
        }
        g_victory_step = 1;
        break;
    case 1:
        if (g_victory.l0 == 1) {
            if (g_stage_number != 7) {
                if (!g_victory.b33) {
                    join_allow_side(other_side(g_victory.l4));
                }
            } else {
                join_forbid();
            }
        }
        if (clip_is_over(4, 0)) {
            g_victory_step = 10;
        }
        if (g_victory_time < 0) {
            key = 0;
            if (g_sides_playing & 1) {
                key = pad_read(0, 2);
            } else if (g_sides_playing & 2) {
                key = pad_read(1, 2);
            } else if (g_sides_playing & 4) {
                key = pad_read(2, 2);
            } else if (g_sides_playing & 8) {
                key = pad_read(3, 2);
            }
            if (key & 0x1F00) {
                g_victory_step = 10;
            }
        } else {
            g_victory_time--;
        }
        break;
    case 10:
        music_fade_out();
        clip_play(7, 1, 0);
        g_victory_step++;
    case 11:
        if (clip_is_over(7, 0)) {
            g_victory_step = 32;
        }
        break;
    case 32:
        g_victory_over = 1;
        break;
    }
}

/* frees the pictures and the movie */
void victory_free(void)
{
    njReleaseTexture(&g_8C12F544);
    movies_free();
    fonts_free();
    font_free();
    free_and_clear(&g_8C12F54C);
}

/* the winning side's members, its bonuses and its score */
void victory_result(long side)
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
    syMemSet(&g_victory, 0, 40);
    g_victory.l0 = 0;
    g_victory.l0 = g_teams[side].played_by;
    for (i = 0; i < 3; i++) {
        c = g_teams[side].order[i];
        (&g_victory.b34[0])[i] = g_teams[side].team[c].b1;
        PORT_ONLY((&g_victory.b34[0])[i] = port_winner(i, g_teams[side].team[c].b1);)
        life += g_teams[side].team[i].w8;
    }
    g_victory.b32 = g_teams[side].members;
    if (g_victory_kind) {
        wins_add(side);
    }
    g_victory.l28 = g_teams[side].wins;
    full = g_teams[side].members * 112;
    g_victory.l4 = side;
    n = other_side(side);
    for (i = 0; i < 3; i++) {
        c = g_teams[n].order[i];
        (&g_victory.b37[0])[i] = g_teams[n].team[c].b1;
        PORT_ONLY((&g_victory.b37[0])[i] = port_beaten(i, g_teams[n].team[c].b1);)
    }
    g_victory.l8 = (long)(life / full * 100.0f) * 300;
    if (life == full) {
        g_victory.l20 = 900000;
    } else {
        g_victory.l20 = 0;
    }
    g_victory.l16 = g_teams[side].special_finishes * 100000;
    if (g_round_timer[0] >= 90) {
        k = 1000;
    } else if (g_round_timer[0] >= 80) {
        k = 600;
    } else if (g_round_timer[0] >= 60) {
        k = 400;
    } else if (g_round_timer[0] >= 40) {
        k = 300;
    } else if (g_round_timer[0] >= 20) {
        k = 2000;
    } else if (g_round_timer[0] >= 0) {
        k = 100;
    }
    g_victory.l12 = g_round_timer[0] * k;
    g_victory.l24 = g_victory.l8 + g_victory.l20 + g_victory.l16 + g_victory.l12;
    if (!g_victory_kind) {
        g_teams[side].score_total += g_victory.l24;
    }
}

/* the bonuses of the side or sides that won */
void victory_results(void)
{
    long i;

    switch (g_round_won_by) {
    case 0:
        victory_result(0);
        break;
    case 1:
        victory_result(1);
        break;
    case 2:
    case 3:
    default:
        for (i = 0; i < 4; i++) {
            if (g_teams[i].played_by == 2) {
                victory_result(i);
            }
        }
        break;
    }
}

/* SNK's victory demo menu */
void victory_debug_start(TASK *t)
{
    players_give_records();
    screen_reset();
    g_8C3695F4 = 0;
    task_start(victory_debug_init, "MenuDirector", 9, 33, 0);
    task_set(victory_debug_wait, t);
}

/* waits for the menu, then shows the screen it asked for */
void victory_debug_wait(TASK *t)
{
    switch (g_8C3695F4) {
    case 1:
        scene_set_next(victory_start_menu);
        task_set(victory_debug_end, t);
        break;
    case 2:
        scene_set_next(victory_start_kind1_menu);
        task_set(victory_debug_end, t);
        break;
    case 3:
        break;
    case 0:
    default:
        break;
    }
}

void victory_debug_end(TASK *t)
{
    g_scene_ending = 255;
    mode_reset();
    task_rewind(t);
}

/* the menu's first frame: its lines and their first values */
void victory_debug_init(TASK *t)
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
    task_set(victory_debug_menu, t);
}

/* the menu, a frame: the fighters of each side, the stage and the kind of victory */
void victory_debug_menu(TASK *t)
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
    key |= pad_read_board(0, 2);
    key |= pad_read_board(1, 2);
    key |= pad_read_board(2, 2);
    key |= pad_read_board(3, 2);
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
            g_teams[0].won = 1;
            g_teams[0].played_by = 128;
            g_teams[0].team[0].b1 = w->line[0].b0;
            g_teams[0].team[1].b1 = w->line[1].b0;
            g_teams[0].team[2].b1 = w->line[2].b0;
            if (w->line[5].b0 == 1) {
                g_teams[0].members = 1;
            } else {
                g_teams[0].members = 3;
            }
            if (w->line[5].b0 == 1) {
                switch (g_setting_wins_limit) {
                case 1:
                    g_victory.l28 = 9;
                    break;
                case 2:
                    g_victory.l28 = 19;
                    break;
                case 3:
                    g_victory.l28 = 29;
                    break;
                case 4:
                    g_victory.l28 = 0;
                    break;
                case 0:
                    g_victory.l28 = 0;
                default:
                    break;
                }
            } else {
                g_victory.l28 = 0;
            }
            g_teams[0].order[0] = 0;
            g_teams[0].order[1] = 1;
            g_teams[0].order[2] = 2;
            g_teams[1].won = 0;
            g_teams[1].played_by = 128;
            g_teams[1].team[0].b1 = w->line[3].b0;
            g_teams[1].team[1].b1 = w->line[3].b0;
            g_teams[1].team[2].b1 = w->line[3].b0;
            g_teams[1].order[0] = 0;
            g_teams[1].order[1] = 1;
            g_teams[1].order[2] = 2;
            g_teams[2].won = 85;
            g_teams[3].won = 85;
            g_stage = w->line[4].b0;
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
void victory_nothing(void)
{
}
