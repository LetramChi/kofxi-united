/* leader.c - "LeaderDirector": the victory screen after a match (the pictures win_*.lz and
 * its movie Win_Movie.Mdp), the winning side's bonuses and score, and SNK's "VICTORY DEMO"
 * menu that shows it with any fighters
 * From kofxi-atomiswave's src/game/leader.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

/* Ninja's NJS_TEXNAME, NJS_TEXLIST and NJS_TEXINFO */
typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned int nbTexture;
} NJS_TEXLIST;

typedef struct {
    char unk[36];
} NJS_TEXINFO;

/* the head of a win_*.lz picture: its tiles, a grid of b20 by b21 */
typedef struct {
    char unk0[12];
    int l12;                   /* 12: where the tiles start */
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
    unsigned char members;       /* 5: the members still standing */
    char won;                    /* 6: who plays it */
    char unk7[3];
    unsigned char played_by;     /* 10: how the player plays (2: by hand) */
    char unkB[9];
    unsigned short wins;         /* 20: the wins in a row */
    char unk16[18];
    unsigned char order[3];      /* 40: the order of the members */
    char unk2B[33];
    int score_total;             /* 76: the score */
    int unk80;
    int l84;                    /* 84: the score's parts, kept when there are no teams */
    int l88;                    /* 88 */
    int l92;                    /* 92 */
    int l96;                    /* 96 */
    char unk100[232];
    SLOT team[3];                /* 252 */ /* +0x14C here */
    char unk1AC[150];
    char special_finishes;       /* 498: the special finishes */ /* +0x242 here */
    char unk243[5];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */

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
    int l0;                    /* 0: how the winner played */
    int l4;                    /* 4: the winning side */
    int l8;                    /* 8: the life bonus */
    int l12;                   /* 12: the time bonus */
    int l16;                   /* 16: the special finish bonus */
    int l20;                   /* 20: the perfect bonus */
    int l24;                   /* 24: the total */
    int l28;                   /* 28: the wins in a row */
    unsigned char b32;          /* 32: the members still standing */
    unsigned char b33;                   /* 33: a bonus voice was played */
    unsigned char b34[3];       /* 34: its members' characters */
    unsigned char b37[3];       /* 37: the other side's */
} RESULT;
extern char g_stage;
extern unsigned char g_scene_ending;
extern NJS_TEXLIST g_8C12F544;
extern short g_8C12F550[][2];
extern void *D_009B4108;
extern CLIPDEF g_8C12F758[];
extern PLAYER teams[4];
extern short g_round_timer[];   /* [0]: the time left */
extern unsigned char g_round_won_by;
extern unsigned char g_setting_wins_limit_as2;
extern char g_stage_number_as2;
extern unsigned char sides_in_play;
extern void *g_loaded_files[32];
#ifdef KOFXI_PORT
void winner_place(void *movie, int which, int clip, int ch, int wide, int high);
#endif

TASK *task_start(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void task_end(TASK *t);
void object_set_function(void (*func)(TASK *t), TASK *t);
void task_rewind(TASK *t);
void tasks_clear(void);
void task_after_current_set(void (*func)(TASK *t));
void scene_number_set(int n);
void players_give_records(void);
void join_forbid(void);
void sounds_cut_all(void);
void screen_reset(void);
void mode_reset(void);
void scene_after_stage(TASK *t);
void clip_sprites_depth(int first, int last, float z0, float dz);
void *file_read(char *name);
void *unpack_lz(void *p);
void free_and_clear(void **pp);
void file_list_clear(void);
short file_list_load(char **p, int n);
int textures_are_loaded(void);
void texture_queue_add(NJS_TEXLIST *tl);
void movies_clear(void);
void movie_add(void *a, int b, NJS_TEXLIST *tl, void *c, void *d, int e, int f);
void file_slots_clear(void);
void message_font_load(void);
void messages_load(int n);
char messages_are_loaded_as2(void);
void clips_reset(void);
void clip_play(int n, int a, int b);
int clip_is_over(int n, int a);
unsigned char other_side(int side);
void join_allow_side(unsigned char n);
unsigned short pad_read(int pad, int kind);
void music_fade_out(void);
void movies_free(void);
void fonts_free(void);
void font_free(void);
void wins_add_as2(unsigned char side);
void syMemSet(void *p, int c, int n);
void njReleaseTexture(NJS_TEXLIST *tl);
unsigned short pad_read_board(int pad, int kind);
void njPrint(int loc, const char *fmt, ...);
int sprintf(char *s, const char *fmt, ...);
void njSetTextureInfo(NJS_TEXINFO *info, void *tex, int type, int w, int h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned int index, unsigned int attr);

/* the file's variables, in the order they have in RAM (8C368980-8C3695F8) */
short g_8C368980[6];                    /* the first texture of each picture */
RESULT g_victory;
NJS_TEXNAME g_8C3689BC[64];
NJS_TEXINFO g_8C368CBC[64];
GRID g_8C3695C4[3];
unsigned char g_victory_kind;
short g_victory_time;
unsigned char g_victory_over;
unsigned char g_victory_step;               /* the director's step */
void *g_8C3695D8[5];                    /* the five pictures */
unsigned char g_8C3695F4;               /* what the menu asked for */

extern NJS_TEXLIST g_8C12F544;
extern void *D_009B4108;
extern short g_8C12F550[][2];
extern CLIPDEF g_8C12F758[237];

extern char *g_8C130450[];

void victory_start(TASK *t);
void victory_start_kind1_menu(TASK *t);
void victory_wait(TASK *t);
void victory_end(TASK *t);
void victory_director(TASK *t);
void victory_play(TASK *t);
void victory_free(void);
void victory_result(int side);
void victory_results(void);
void scene_after_stage_as2(TASK *t);
void victory_debug_wait(TASK *t);
void victory_debug_end(TASK *t);
void victory_debug_init(TASK *t);
void victory_debug_menu(TASK *t);

extern unsigned char game_mode;       /* the mode */
extern unsigned char D_0092F35A;       /* 1 and 3: one against one, no teams */
extern unsigned char D_009E9498;

extern unsigned char g_setting_wins_limit;

/* the four ways in: after the match (0 or 1 into g_victory_kind), going on to the menu or to
 * the next round */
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
    task_after_current_set(scene_after_stage_as2);
    object_set_function(victory_wait, t);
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
    task_after_current_set(scene_after_stage);
    object_set_function(victory_wait, t);
}

/* waits for the director to be done */
void victory_wait(TASK *t)
{
    int u0;

    if (g_victory_over) {
        join_forbid();
        object_set_function(victory_end, t);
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
typedef struct {
    WINPIC *p;
    int unk4[2];
} WINTEX;
extern WINPIC *g_victory_files[];
extern WINTEX D_009B4188[];
extern short g_victory_first_texture[];
extern NJS_TEXLIST D_00360D70;
extern char D_00360D80[];
extern char D_00360F90[];
extern char D_00361CE8[];
extern char D_00361CF0[];
extern signed char g_stage_loaded;
extern void common_sounds_load(int k);
extern void heap_stat_print(void);
void victory_director(TASK *t)
{
    int i;
    int x;
    void *p;
    char buf1[64];
    char buf0[32];

    switch (g_victory_step) {
    case 0:
        victory_results();
        clip_sprites_depth(1, 100, 0.0f, 0.5f);
        g_victory_step++;
    case 1:
        p = file_read("WIN\\WIN_000.LZ");
        g_victory_files[0] = unpack_lz(p);
        free_and_clear(&p);
        sprintf(buf1, "WIN\\BG%02X.LZ", g_stage_loaded);
        p = file_read(buf1);
        g_victory_files[1] = unpack_lz(p);
        free_and_clear(&p);
        x = g_victory.b34[2];
        sprintf(buf0, "WIN\\SBUST%02X.LZ", x);
        p = file_read(buf0);
        g_victory_files[2] = unpack_lz(p);
        free_and_clear(&p);
        x = g_victory.b34[1];
        sprintf(buf0, "WIN\\MBUST%02X.LZ", x);
        p = file_read(buf0);
        g_victory_files[3] = unpack_lz(p);
        free_and_clear(&p);
        x = g_victory.b34[0];
        sprintf(buf0, "WIN\\LBUST%02X.LZ", x);
        p = file_read(buf0);
        g_victory_files[4] = unpack_lz(p);
        free_and_clear(&p);
        g_victory_step++;
        break;
    case 2:
        g_victory_first_texture[0] = 0;
        D_009B4188[0].p = g_victory_files[0];
        g_victory_first_texture[1] = g_victory_first_texture[0] + 1;
        D_009B4188[1].p = g_victory_files[1];
        g_victory_first_texture[2] = g_victory_first_texture[1] + 1;
        D_009B4188[2].p = g_victory_files[2];
        g_victory_first_texture[3] = g_victory_first_texture[2] + 1;
        D_009B4188[3].p = g_victory_files[3];
        g_victory_first_texture[4] = g_victory_first_texture[3] + 1;
        D_009B4188[4].p = g_victory_files[4];
        g_victory_first_texture[5] = g_victory_first_texture[4] + 1;
        D_00360D70.nbTexture = g_victory_first_texture[5];
        texture_queue_add(&D_00360D70);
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
        if (file_list_load(D_00361CE8, 1)) {
            for (i = 0; (unsigned int)i < 1; i++) {
#ifdef KOFXI_PORT                       /* 41 to 47 are shown with Ash's clips: with their own height (port/src/winner.c) */
                winner_place(g_loaded_files[i], 0, 0, g_victory.b34[0], 384, 512);
                winner_place(g_loaded_files[i], 1, 0, g_victory.b34[1], 256, 320);
                winner_place(g_loaded_files[i], 2, 0, g_victory.b34[2], 192, 192);
#endif
                movie_add(g_loaded_files[i], 0, &D_00360D70, D_00360D80, D_00360F90, 0, 0);
            }
            file_list_clear();
            g_victory_step++;
        }
        break;
    case 5:
        if (file_list_load(D_00361CF0, 1)) {
            D_009B4108 = g_loaded_files[0];
            file_list_clear();
            g_victory_step++;
        }
        break;
    case 6:
        message_font_load();
        g_victory_step++;
    case 7:
        if (messages_are_loaded_as2() == 1) {
            g_victory_step++;
        }
        break;
    case 8:
        messages_load(0);
        g_victory_step++;
    case 9:
        if (messages_are_loaded_as2() == 1) {
            g_victory_step++;
        }
        break;
    case 10:
        common_sounds_load(1);
        g_victory_step = 0;
        heap_stat_print();
        object_set_function(victory_play, t);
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
                if (g_victory.l28 > 0) {
                    clip_play(3, 1, 0);
                    g_victory.b33 = 1;
                }
                break;
            case 0:
            default:
                break;
            }
            break;
        case 2:
            clip_play(5, 1, 0);
            break;
        }
        switch (g_victory.b32) {
        case 3:
            if (g_victory.b34[2] >= 41) {
                clip_play(89, 1, 0);
            } else {
                clip_play(g_victory.b34[2] + 89, 1, 0);
            }
        case 2:
            if (g_victory.b34[1] >= 41) {
                clip_play(49, 1, 0);
            } else {
                clip_play(g_victory.b34[1] + 49, 1, 0);
            }
        case 1:
            if (g_victory.b34[0] >= 41) {
                clip_play(9, 1, 0);
            } else {
                clip_play(g_victory.b34[0] + 9, 1, 0);
            }
            break;
        }
        g_victory_step = 1;
        break;
    case 1:
        if (g_victory.l0 == 1) {
            if (g_stage_number_as2 != 7) {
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
            if (sides_in_play & 1) {
                key = pad_read(0, 2);
            } else if (sides_in_play & 2) {
                key = pad_read(1, 2);
            } else if (sides_in_play & 4) {
                key = pad_read(2, 2);
            } else if (sides_in_play & 8) {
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

#ifdef NON_MATCHING
/* 0x15E550, not matching yet */
/* frees the pictures and the movie */
void victory_free(void)
{
    njReleaseTexture(&g_8C12F544);
    movies_free();
    fonts_free();
    font_free();
    free_and_clear(&D_009B4108);
}
#endif

/* the winning side's members, its bonuses and its score */
void victory_result(int side)
{
    int i;
    int n;
    unsigned char c;
    float life;
    float full;
    int k;

    life = 0.0f;
    full = 0.0f;
    k = 0;
    syMemSet(&g_victory, 0, 40);
    g_victory.l0 = 0;
    g_victory.l0 = teams[side].played_by;
    for (i = 0; i < 3; i++) {
        c = teams[side].order[i];
        (&g_victory.b34[0])[i] = teams[side].team[c].b1;
        life += teams[side].team[i].w8;
    }
    g_victory.b32 = teams[side].members;
    if (g_victory_kind) {
        wins_add_as2(side);
    }
    g_victory.l28 = teams[side].wins;
    if (game_mode == 13) {
        g_victory.l28 = D_009E9498;
    }
    full = teams[side].members * 112;
    g_victory.l4 = side;
    n = other_side(side);
    for (i = 0; i < 3; i++) {
        c = teams[n].order[i];
        (&g_victory.b37[0])[i] = teams[n].team[c].b1;
    }
    if (D_0092F35A) {
        g_victory.l8 = teams[side].l84;
        g_victory.l20 = teams[side].l92;
        g_victory.l16 = teams[side].l88;
        g_victory.l12 = teams[side].l96;
    } else {
        g_victory.l8 = (int)(life / full * 100.0f) * 300;
        if (life == full) {
            g_victory.l20 = 900000;
        } else {
            g_victory.l20 = 0;
        }
        g_victory.l16 = teams[side].special_finishes * 100000;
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
    }
    g_victory.l24 = g_victory.l8 + g_victory.l20 + g_victory.l16 + g_victory.l12;
    if (!g_victory_kind) {
        teams[side].score_total += g_victory.l24;
    }
}

/* the bonuses of the side or sides that won */
void victory_results(void)
{
    int i;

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
            if (teams[i].played_by == 2) {
                victory_result(i);
            }
        }
        break;
    }
}
