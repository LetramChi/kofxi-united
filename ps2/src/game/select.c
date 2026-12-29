/* select.c - the selects before a fight: "CharaDirector", the character select (its starting
 * values, the hidden characters the board's play time has unlocked, the computer's random teams),
 * "LeaderDirector", the leader select, and "OrderDirector", the order select; and their data.
 * From kofxi-atomiswave's src/game/select.c, the same game on another board. */
#include "game/kofxi.h"
#include "game/sprite.h"

float njRandom(void);         /* 0 to 1 */

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    int unk[4];
    void *work;
} TASK;

/* sx's SX_SYSTEM_TIMES: how long the board has been on */
typedef struct {
    unsigned int frame;
    unsigned int over;
    unsigned int count;
} SX_SYSTEM_TIMES;

/* the play time a hidden character needs */
typedef struct {
    unsigned int frame;
    unsigned int over;
    unsigned int unused;
} UNLOCK;

extern char g_stage_chosen_as2;
extern char g_story_step;
extern unsigned char g_sides_count;   /* players */
extern char D_009BDA98;
extern unsigned char g_scene_ending;
extern unsigned char g_setting_switches;
extern int g_loaded_files[1];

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

/* a team member's line in the player state (32 bytes) */
typedef struct {
    unsigned char b0;           /* 0: 1 computer pick, 2 team */
    unsigned char chr;          /* 1: the character, in fighting order */
    char b2;                    /* 2 */
    char b3;                    /* 3 */
    unsigned char b4;           /* 4: the character */
    unsigned char color;        /* 5 */
    unsigned char color2;       /* 6 */
    char unk7[9];
    unsigned char place;        /* 16 */
    char unk17[15];
} MEMBER;

/* KOF XI's player state (504 bytes) */
typedef struct {
    char unk0[1];
    unsigned char on_floor;      /* 1: the leader, 0-2 */
    unsigned char b2;            /* 2 */
    char unk3[2];
    unsigned char members;       /* 5: how the team was made */
    char unk6[4];
    unsigned char played_by;     /* 10 */
    char unkB[29];
    unsigned char order[3];      /* 40 */
    char unk2B[25];
    int score;                   /* 68 */
    int combo_bonus;             /* 72 */
    int score_total;             /* 76 */
    unsigned char f80;           /* 80: bit 1 a human plays */
    char unk51[251];
    MEMBER team[3];              /* 252 */ /* +0x14C here */
    char unk1AC[156];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */

extern PLAYER teams[4];
/* the board's settings: bits 0-6 every hidden character, bit 7 ... */
extern unsigned int g_character_switches[];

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
    int player;                /* 0 */
    unsigned short w4;          /* 4: the character under the cursor */
    unsigned short w6;          /* 6: how many are picked */
    unsigned short w8;          /* 8: a wait before the next move sound */
    unsigned short w10;         /* 10: inputs saved while it was not this player's turn */
    unsigned char b12;          /* 12: 0 pick, 1 random, 2 a whole team */
    unsigned char sel[3];       /* 13 */
    unsigned char how[3];       /* 16 */
    unsigned char b19;          /* 19: frames */
    short x;                    /* 20 */
    short y;                    /* 22 */
    float z;                    /* 24 */
} CURSOR_WORK;

/* the sprites a task collects in a frame, drawn at once by draw_pieces */
typedef struct {
    int count;
    void *ptr;
    char data[576];
} BATCH;

typedef struct {
    short u;
    short v;
} TEXPOS;

typedef struct {
    int player;                /* 0 */
    short w4;                   /* 4 */
    short w6;                   /* 6 */
    float z;                    /* 8 */
} PANEL_WORK;

typedef struct {
    int player;                /* 0 */
    int l4;                    /* 4: an angle, 0-359 */
    short w8;                   /* 8 */
    short w10;                  /* 10 */
    float z;                    /* 12 */
} FACE_WORK;

TASK *task_start(void (*func)(TASK *t), const char *name, int a, int b, int c);
void object_set_function(void (*func)(TASK *t), TASK *t);
void task_rewind(TASK *t);
void movies_clear(void);
void movie_add(int a, int b, NJS_TEXLIST *tl, void *c, void *d, int e, int f);
int textures_are_loaded(void);
void texture_queue_add(NJS_TEXLIST *tl);
void file_slots_clear(void);
int file_read(char *name);
void free_and_clear(void *p);
void file_list_clear(void);
short file_list_load(void *p, int n);
void *unpack_lz(int h);
void join_forbidden_by_mode(void);
void music_fade_out(void);
void sound_play(int id, int n);
void palette_upload_add(int a, int b, int pal);
float clip_depth(int i, int slot);
void clips_reset(void);
TASK *clip_play(int i, int mode, int slot);
void clip_stop(int i, int slot);
int clip_is_over(int i, int slot);
int clip_is_playing(int i, int slot);
void select_cursor_task(TASK *t);
void select_face_task(TASK *t);
void select_plate_task(TASK *t);
void select_members_task(TASK *t);
void njSetTexture(NJS_TEXLIST *tl);
void njSetPaletteMode(unsigned int mode);
void njSetPaletteBankNum(unsigned int bank, int n);
void njSetTextureName(NJS_TEXNAME *texname, void *addr, unsigned int globalIndex,
                      unsigned int attr);
void task_after_current_set(void (*func)(TASK *t));
void rival_picks_clear(void);
void leader_select_start(TASK *t);
void select_director(TASK *t);
void select_take_slot(TASK *t);
void how_to_start_before_select(TASK *t);
void stage_order_pick(void);
void join_forbid(void);
void scene_number_set(int n);
void players_give_records(void);
void screen_reset(void);
void mode_reset(void);
void sxSysGetTimes(SX_SYSTEM_TIMES *out);
int rand(void);

void hidden_characters_by_play_time(int check);
void rival_teams_pick(int unused);
void new_game(TASK *t);
void new_game_start(TASK *t);
void select_go(TASK *t);
void select_start(TASK *t);
void select_end(TASK *t);
void select_play(TASK *t);
void select_free(void);
int hidden_characters_open(void);
unsigned short select_cursor_move(int player, unsigned short c, int dir);
int character_not_allowed(int player, unsigned short c, int check);
void rival_picks_clear(void);
unsigned short pad_read(int player, int kind);
unsigned char color_from_buttons(unsigned short in);
unsigned char color_not_taken(unsigned char c, unsigned char want);
void batch_add_quad(void *batch, unsigned short n, short x, short y, float z, unsigned short u, unsigned short v,
           short w, short h, float sx, float sy, unsigned short a4, unsigned short a5, unsigned char a6,
           unsigned short tw, unsigned short th, int c0, int c1, int c2, int c3);
void draw_pieces(void *data, int count, short x, short y, float z);
void batch_add_turned_quad(void *batch, short n, short x, short y, float z, unsigned short u, unsigned short v, short w,
           short h, float sx, float sy, unsigned short a4, unsigned short a5, unsigned char a6,
           unsigned short tw, unsigned short th, int c0, int c1, int c2, int c3, short cx, short cy,
           short a76, short a80, short a84, short a88, int a92);
extern unsigned char game_language;
void njReleaseTexture(NJS_TEXLIST *texlist);
void movies_free(void);
void file_list_free(void);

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
    int col[4];                /* 36 */
    int l52;                   /* 52 */
    int l56;                   /* 56 */
    int l60;                   /* 60 */
    int l64;                   /* 64 */
    float cx;                   /* 68 */
    float cy;                   /* 72 */
    float f76;                  /* 76 */
    int l80;                   /* 80 */
    int l84;                   /* 84 */
    int l88;                   /* 88 */
    int l92;                   /* 92 */
} QUAD_ENTRY;

/* the head of a draw batch: the quads so far and where they go */
typedef struct {
    int count;
    QUAD_ENTRY *ptr;
} QBATCH;

/* the work areas of the leader select's tasks */
typedef struct {
    unsigned char player;       /* 0 */
    char state;                 /* 1: 48 when the leader is chosen */
    char unk2[2];
    int l4;                    /* 4 */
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
    int player;                /* 0 */
    int slot;                  /* 4 */
    int l8;                    /* 8 */
    int l12;                   /* 12 */
    int l16;                   /* 16 */
    int l20;                   /* 20 */
    int unk24;
    int l28;                   /* 28 */
    int l32;                   /* 32 */
    int blink;                 /* 36 */
    short x;                    /* 40 */
    short y;                    /* 42 */
    float z;                    /* 44 */
} LMEMBER_WORK;

/* the order select's tasks */
typedef struct {
    unsigned char player;       /* 0 */
    char state;                 /* 1: 50 when the order is in */
    char unk2[2];
    int l4;                    /* 4 */
    int spr;                   /* 8: the sprite it waits on */
} OFACE_WORK;

typedef struct {
    unsigned char player;       /* 0 */
    char b1;                    /* 1: members placed so far */
    unsigned char b2;           /* 2: the buttons used, a bit each */
    char b3;                    /* 3: 1 when done */
    unsigned char b4;           /* 4: bit 7 a random order, 0-5 which */
} OCURSOR_WORK;

extern unsigned int g_debug_bits[];    /* the board's settings */
extern char g_stage_number_as2;
void order_debug_wait(TASK *t);
void order_select_play(TASK *t);
void order_select_wait(TASK *t);
void order_select_end(TASK *t);
void order_panel_task(TASK *t);
void order_cursor_task(TASK *t);
void tasks_clear(void);
void scene_set_name(const char *name);
void sounds_cut_all(void);
void file_slots_close(void);
void demo_game_start(TASK *t);
void round_start(TASK *t);
void select_timers_default(void);
void order_select_start(TASK *t);
void combo_moves_clear(int player);
void team_debug_set(int player, short c);
void music_stop(void);
void leader_select_play(TASK *t);
void njSetBackColor(unsigned int c1, unsigned int c2, unsigned int c3);
void clips_stop_all(void);
void leader_portrait_task(TASK *t);
void leader_cursor_task(TASK *t);
void leader_banner_task(TASK *t);
void leader_arrow_task(TASK *t);
void leader_member_task(TASK *t);
void leader_lines_task(TASK *t);
void task_end(TASK *t);
void debug_stage_select(void);
void leader_select_load(TASK *t);
void leader_select_wait_as2(TASK *t);
void leader_select_done(TASK *t);

/* the computer's teams: 11 teams of three, then 7 characters alone */
char g_team_lists[18][3] = {
    { 0, 1, 2 }, { 3, 4, 5 }, { 6, 7, 8 }, { 9, 10, 11 }, { 12, 13, 14 }, { 15, 16, 17 },
    { 18, 19, 20 }, { 21, 22, 23 }, { 24, 25, 26 }, { 27, 28, 29 }, { 30, 31, 32 },
    { 33, -1, -1 }, { 34, -1, -1 }, { 35, -1, -1 }, { 36, -1, -1 }, { 37, -1, -1 },
    { 38, -1, -1 }, { 39, -1, -1 },
};

/* the character select's 47 texture files */
extern char *g_8C1280DC[47];

/* the select's grid: the 40 places, where they are drawn and where each direction leads */
extern GRID g_select_grid[40];

/* each character's small portrait on the select's texture */
TEXPOS D_0035C730[40] = {
    { 0, 616 }, { 56, 616 }, { 112, 616 }, { 168, 616 }, { 224, 616 }, { 280, 616 }, { 336, 616 },
    { 392, 616 }, { 448, 616 }, { 504, 616 }, { 560, 616 }, { 616, 616 }, { 672, 616 },
    { 728, 616 }, { 784, 616 }, { 840, 616 }, { 896, 616 }, { 952, 616 }, { 0, 672 }, { 56, 672 },
    { 112, 672 }, { 168, 672 }, { 224, 672 }, { 280, 672 }, { 336, 672 }, { 392, 672 },
    { 448, 672 }, { 504, 672 }, { 560, 672 }, { 616, 672 }, { 672, 672 }, { 728, 672 },
    { 784, 672 }, { 840, 672 }, { 896, 672 }, { 952, 672 }, { 0, 728 }, { 56, 728 }, { 112, 728 },
    { 168, 728 },
};

/* the same, for a hidden character still locked */
TEXPOS D_0035C7F0[40] = {
    { 0, 888 }, { 56, 888 }, { 112, 888 }, { 168, 888 }, { 224, 888 }, { 280, 888 }, { 336, 888 },
    { 392, 888 }, { 448, 888 }, { 504, 888 }, { 560, 888 }, { 616, 888 }, { 672, 888 },
    { 728, 888 }, { 784, 888 }, { 840, 888 }, { 896, 888 }, { 952, 888 }, { 0, 944 }, { 56, 944 },
    { 112, 944 }, { 168, 944 }, { 224, 944 }, { 280, 944 }, { 336, 944 }, { 392, 944 },
    { 448, 944 }, { 504, 944 }, { 560, 944 }, { 616, 944 }, { 672, 944 }, { 728, 944 },
    { 784, 944 }, { 840, 944 }, { 896, 944 }, { 952, 944 }, { 224, 728 }, { 280, 728 },
    { 336, 728 }, { 392, 728 },
};

/* the sizes of the leader and order select's 7 textures */
extern TEXSIZE g_8C129018[7];

/* the leader and order select's sprite frames */
extern FRAME g_8C129034[69];

/* the leader and order select's portraits, by character (0 none) */
extern char *g_8C1293FC[42];

/* the file's variables, in the order they have in RAM (8C18EF28-8C18F444) */
short g_select_time_full[2];
short g_order_time_full[2];
TASK *g_leader_portraits[2];
TASK *D_00415C30[2][3];
TASK *D_00415C28[2];
TASK *D_00415C20[2];
TASK *D_00415C18_2[2];
TASK *D_00415C10[2];
TASK *D_00415C08[2];
TASK *D_00415C00[2];
unsigned char g_select_done;
unsigned short D_00415AE0[9][4][3];
char g_rival_picks[64];                    /* the computer's picks so far */
unsigned short g_hidden_open;               /* the hidden characters unlocked, a bit each */
void *g_8C18F09C[47];
unsigned char D_004159B8;               /* frames */
unsigned char g_select_slot_of[2];            /* each player's slot, bit 7 when just chosen */
unsigned char g_select_slots[3];            /* each slot: 255 free, else the player in it */
unsigned char g_select_chosen[4];
unsigned char D_00415998[4];
unsigned short g_select_picks[4][3];
short g_select_time[2];                    /* the select's time: seconds, frames */
unsigned short g_select_timer_on;
int g_select_step;
int D_00415950;
void *g_8C18F18C[7];
NJS_TEXNAME g_8C18F1A8[7];
unsigned char g_leader_select_step;
char g_leader_select_over_as2;
unsigned char g_order_select_step;
char g_order_select_over;                        /* set when both orders are in */
char D_004158A0[4];                     /* each player: 1 a human picks the leader */
int D_00415898;
int D_00415608;

extern NJS_TEXLIST g_8C1294A4;
extern char *g_8C1294AC;
extern NJS_TEXLIST g_select_textures_as2;

/* the play time each hidden character needs */
extern UNLOCK g_8C1294B8[5];
extern unsigned char game_mode;       /* the mode */
extern unsigned char g_voice_read_step;
extern unsigned char g_preload_step;
extern unsigned char D_0092F35A;       /* 1 and 3: one against one, no teams */
void preload_members_step(TASK *t);
void texture_reads_forget_as2(void);
void clip_sprites_add(void *tex, void *data, int count, float x, float y, float z);
extern char D_0035D838[];
extern unsigned char g_practice_side;       /* the side of the one who plays when one chooses for both */
int match_leader_send(void);
int match_leader_receive(void);

int network_match_free(void);
void challenge_rival_choose(int player, void *cur);
void files_forget_all(void);
void task_set(void *fn);
extern char g_select_textures[];
void match_color_sets_arrange(TASK *t);

extern unsigned int g_challenge_rules;       /* the practice mode's inputs */
extern unsigned char g_player_side;       /* the practice dummy's side */
int pads_pressed(int player, int kind, int mask);
int match_team_send(void);
int match_team_receive(void);

extern char g_stage_number;
extern int D_009BDA10;
extern unsigned char g_game_settings;
extern unsigned char D_0092F35C;
extern unsigned char g_options_game;
extern unsigned char D_009CB273;

extern TASK *D_00415C18[];
int match_order_send(void);
int match_order_receive(void);

void textured_sprite_texture_set(int bank, int pal);

/* the character select's starting values */
void select_timers_default(void)
{
    g_select_time_full[1] = 90;
    g_select_time_full[0] = 20;
    g_order_time_full[1] = 60;
    g_order_time_full[0] = 10;
    g_select_timer_on = 0;
}

extern const int g_8C110528[5];

extern unsigned short g_hidden_open; extern unsigned char game_mode; extern unsigned short save_unlock_mask; extern unsigned int g_challenge_rules; extern int network_rule_setting(void);
#ifdef KOFXI_PORT
extern unsigned short port_unlocked(void);
#else
#define port_unlocked() save_unlock_mask
#endif
/* which of the five hidden characters the board's play time has unlocked */
void hidden_characters_by_play_time(int check)
{
    int v;
    g_hidden_open = 0;
    if (game_mode == 13 && network_rule_setting() == 0)
        return;
    g_hidden_open = port_unlocked() & 0x1F;
    g_hidden_open |= port_unlocked() & 0x3F80;
    if (game_mode == 13 && network_rule_setting() == 1)
        return;
    g_hidden_open |= port_unlocked() & 0x60;
    if (game_mode == 7) {
        v = g_challenge_rules;
        if (v & 0x200)
            g_hidden_open |= 0x80;
        if (v & 0x400)
            g_hidden_open |= 0x100;
        if (v & 0x800)
            g_hidden_open |= 0x400;
        if (v & 0x1000)
            g_hidden_open |= 0x800;
    }
}

/* the computer's teams for 9 stages, 4 at a time: a random team not taken yet */
void rival_teams_pick(int unused)
{
    unsigned char r;
    unsigned char c;
    char pick;
    int i;
    int j;
    int p;
    int k;
    int ok;
    char used[21];

    r = 0;
    c = 0;
    pick = -1;
    rival_picks_clear();
    for (p = 0; p < 4; p++) {
        for (i = 0; i < 21; i++) {
            used[i] = 0;
        }
        for (i = 0; i < 9; i++) {
            r = (int)(njRandom() * 11.0f);
            for (j = 0; j < 11; j++) {
                c = (r + j) % 11;
                ok = 1;
                for (k = 0; k < p; k++) {
                    if (D_00415AE0[i][k][0] == g_team_lists[c][0]) {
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
                D_00415AE0[i][p][j] = g_team_lists[pick][j];
            }
        }
    }
}

void new_game_start(TASK *t)
{
    join_forbid();
    object_set_function(select_go, t);
}

#ifdef KOFXI_PORT
int port_how_to_play(void);                 /* port/src/language.c: Vans's pictures are there */
int port_practice_again(void);              /* port/src/practice.c: it only comes to change the version */
#endif

void select_go(TASK *t)
{
    g_scene_ending = 255;
    mode_reset();
    if (PORT_ONLY(!port_practice_again() &&) (g_setting_switches & 0x40 PORT_ONLY(|| port_how_to_play()))) {
        object_set_function(how_to_start_before_select, t);
    } else {
        object_set_function(select_start, t);
    }
}

void heap_reset(void); void files_forget_all(void);
void leader_select_start(TASK *t);
void select_pictures_load(TASK *t);
/* start "CharaDirector" */
void select_start(TASK *t)
{
    char unused[84];
    heap_reset();
    files_forget_all();
    players_give_records();
    join_forbid();
    screen_reset();
    njSetBackColor(0, 0, 0);
    scene_number_set(769);
    task_after_current_set(leader_select_start);
    g_select_step = 0;
    D_00415950 = 0;
    task_start(select_pictures_load, "CharaDirector", 9, 4, 0);
    object_set_function(select_take_slot, t);
    g_leader_select_step = 0;
    select_timers_default();
    g_select_timer_on = 0;
    return;
}

/* each frame of the character select: the player whose turn it is takes the first free slot */
void select_take_slot(TASK *t)
{
    int unused8;
    int i;
    unsigned char s;

    g_select_slot_of[0] &= 0x7F;
    g_select_slot_of[1] &= 0x7F;
    if (D_004159B8 & 1) {
        s = g_select_slot_of[0];
        for (i = 0; i < 3; i++) {
            if (g_select_slots[i] == 255) {
                g_select_slots[i] = 0;
                g_select_slots[s] = 255;
                g_select_slot_of[0] = i | 0x80;
                break;
            }
        }
    } else {
        s = g_select_slot_of[1];
        for (i = 0; i < 3; i++) {
            if (g_select_slots[i] == 255) {
                g_select_slots[i] = 1;
                g_select_slots[s] = 255;
                g_select_slot_of[1] = i | 0x80;
                break;
            }
        }
    }
    D_004159B8++;
    if (D_00415950) {
        join_forbid();
        object_set_function(select_end, t);
    }
}

void select_end(TASK *t)
{
    g_scene_ending = 255;
    mode_reset();
    select_free();
    if (game_mode == 13) {
        task_set(match_color_sets_arrange);
    } else {
        task_rewind(t);
    }
}

/* the character select itself: set up, start the cursors, panels and faces, count the time down
 * until both players are done, then the leader select (music_fade_out) */
void select_play(TASK *t)
{
    int i;
    int j;
    TASK *nt;
    CURSOR_WORK *cur;
    FACE_WORK *face;
    PANEL_WORK *plate;
    PANEL_WORK *mem;
    int unused8;
    int unused4;
    int r;

    switch (g_select_step) {
    case 0:
        join_forbidden_by_mode();
        njSetTexture(&g_select_textures_as2);
        njSetPaletteMode(0);
        palette_upload_add(256, 256, D_00415608);
        palette_upload_add(512, 256, D_00415608 + 2560);
        njSetPaletteBankNum(7, 16);
        njSetPaletteBankNum(12, 32);
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        clips_reset();
        clip_play(1, 1, 0);
        clip_play(0, 1, 0);
        clip_play(3, 1, 0);
        clip_play(2, 1, 0);
        sound_play(1034, 0);
        sound_play(356, 0);
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                g_select_picks[i][j] = 255;
            }
        }
        for (i = 0; i < 4; i++) {
            r = njRandom() * 11.0f;
            if (!(teams[i].f80 & 8)) {
                for (j = 0; j < 3; j++) {
                    if (teams[i].team[j].b4 != 255) {
                        switch (teams[i].team[j].b0) {
                        case 0:
                        break;
                        case 1:
                        teams[i].team[j].b4 = select_cursor_move(i, teams[i].team[j].b4, 4);
                        break;
                        case 2:
                        teams[i].team[j].b4 = g_team_lists[r][j];
                        break;
                        }
                    }
                }
            }
        }
        g_select_step = 1;
        break;
    case 1:
        if (clip_is_over(0, 0)) {
            g_select_step = 16;
        } else {
            break;
        }
    case 16:
        if (game_mode == 13) {
            texture_reads_forget_as2();
        }
        nt = task_start(select_cursor_task, "1P CTRL", 12, 28, 0);
        cur = nt->work;
        cur->player = 0;
        cur->w6 = 0;
        cur->w4 = 0;
        cur->z = clip_depth(94, 0);
        cur->w10 = 0;
        cur->b12 = 0;
        cur->w8 = 0;
        cur->b19 = 0;
        cur->sel[0] = cur->w4;
        if (game_mode == 7) {
            challenge_rival_choose(0, cur);
        }
        if (game_mode == 13) {
            if (network_match_free()) {
                if (teams[0].played_by == 1) {
                    cur->b12 = 1;
                }
            }
        }
        nt = task_start(select_cursor_task, "2P CTRL", 12, 28, 0);
        cur = nt->work;
        cur->player = 1;
        cur->w6 = 0;
        cur->w4 = 5;
        cur->w10 = 0;
        cur->z = clip_depth(104, 0);
        cur->b12 = 0;
        cur->w8 = 0;
        cur->b19 = 0;
        cur->sel[0] = cur->w4;
        if (game_mode == 7) {
            challenge_rival_choose(1, cur);
        }
        if (game_mode == 13) {
            if (network_match_free()) {
                if (teams[1].played_by == 1) {
                    cur->b12 = 1;
                }
            }
        }
        nt = task_start(select_members_task, "MEMBER", 12, 12, 0);
        mem = nt->work;
        mem->player = 0;
        mem->w4 = 0;
        mem->w6 = 0;
        mem->z = clip_depth(108, 0);
        nt = task_start(select_members_task, "MEMBER", 12, 12, 0);
        mem = nt->work;
        mem->player = 1;
        mem->w4 = 0;
        mem->w6 = 0;
        mem->z = clip_depth(111, 0);
        nt = task_start(select_plate_task, "1P Plate", 12, 12, 0);
        plate = nt->work;
        plate->player = 0;
        plate->w4 = 0;
        plate->w6 = 0;
        plate->z = clip_depth(114, 0);
        nt = task_start(select_plate_task, "2P Plate", 12, 12, 0);
        plate = nt->work;
        plate->player = 1;
        plate->w4 = 0;
        plate->w6 = 0;
        plate->z = clip_depth(115, 0);
        nt = task_start(select_face_task, "1P FACE", 12, 16, 0);
        face = nt->work;
        face->player = 0;
        face->w8 = 0;
        face->w10 = 0;
        face->z = clip_depth(3, 0);
        nt = task_start(select_face_task, "2P FACE", 12, 16, 0);
        face = nt->work;
        face->player = 1;
        face->w8 = 0;
        face->w10 = 0;
        face->z = clip_depth(5, 0);
        g_select_step = 17;
        break;
    case 17:
        if (hidden_characters_open()) {
            if (!clip_is_playing(4, 0)) {
                clip_play(4, 1, 0);
            }
        } else {
            if (clip_is_playing(4, 0)) {
                clip_stop(4, 0);
            }
        }
        if (game_mode == 13) {
            g_select_time_full[1]--;
            if (g_select_time_full[1] < 0) {
                g_select_time_full[1] = 60;
                g_select_time_full[0]--;
            }
        }
        if (g_select_time_full[0] < 0) {
            join_forbid();
            g_select_timer_on = 1;
            g_select_time_full[0] = 0;
        }
        if (g_select_done == 3) {
            join_forbid();
            g_select_time[1] = 60;
            g_select_time[0] = 0;
            g_select_timer_on = 0;
            g_select_step = 18;
        }
        break;
    case 18:
        g_select_time[1]--;
        if (g_select_time[1] < 0) {
            g_select_time[1] = 60;
            g_select_time[0]--;
        }
        if (g_select_time[0] < 0) {
            g_select_timer_on = 1;
            g_select_time[0] = 0;
        }
        if (g_select_timer_on) {
            g_select_step = 19;
        }
        break;
    case 19:
        music_fade_out();
        clip_play(5, 1, 0);
        g_select_step = 20;
        break;
    case 20:
        if (clip_is_over(5, 0)) {
            g_select_step = 48;
        }
        break;
    case 48:
        D_00415950 = 1;
        njSetBackColor(0, 0, 0);
        break;
    }
}

#ifdef NON_MATCHING
/* 0x131C70, not matching yet */
/* free the select's textures and palette */
void select_free(void)
{
    int i;

    for (i = 0; i < sizeof g_8C1280DC / sizeof g_8C1280DC[0]; i++) {
        free_and_clear(&g_8C18F09C[i]);
    }
    njReleaseTexture(&g_select_textures_as2);
    free_and_clear(&D_00415608);
    movies_free();
    file_list_free();
}
#endif

/* whether any hidden character is open (by the settings or the play time) */
int hidden_characters_open(void)
{
    int r;

    r = 0;
    if (g_character_switches[0] & 1) {
        r = 1;
    }
    if (g_character_switches[0] & 2) {
        r = 1;
    }
    if (g_character_switches[0] & 4) {
        r = 1;
    }
    if (g_character_switches[0] & 8) {
        r = 1;
    }
    if (g_character_switches[0] & 16) {
        r = 1;
    }
    if (g_character_switches[0] & 32) {
        r = 1;
    }
    if (g_character_switches[0] & 64) {
        r = 1;
    }
    if (g_hidden_open & 1) {
        r = 1;
    }
    if (g_hidden_open & 2) {
        r = 1;
    }
    if (g_hidden_open & 4) {
        r = 1;
    }
    if (g_hidden_open & 8) {
        r = 1;
    }
    if (g_hidden_open & 16) {
        r = 1;
    }
    if (g_hidden_open & 32) {
        r = 1;
    }
    if (g_hidden_open & 64) {
        r = 1;
    }
    if (g_hidden_open & 128) {
        r = 1;
    }
    if (g_hidden_open & 256) {
        r = 1;
    }
    if (g_hidden_open & 512) {
        r = 1;
    }
    if (g_hidden_open & 1024) {
        r = 1;
    }
    if (g_hidden_open & 2048) {
        r = 1;
    }
    if (g_hidden_open & 4096) {
        r = 1;
    }
    if (g_hidden_open & 8192) {
        r = 1;
    }
    return r;
}

/* whether character c can't be picked by player: hidden and locked, or already in the team */
int character_not_allowed(int player, unsigned short c, int check)
{
    int j;
    int bad;

    bad = 0;
    if (check && g_select_grid[c].b0 == -1) {
        bad = 1;
    }
    if (g_select_grid[c].b0 >= 1) {
        switch (c) {
        case 33:
            if (!(g_hidden_open & 1)) {
                bad = 1;
            }
            if (g_character_switches[0] & 1) {
                bad = 0;
            }
            break;
        case 34:
            if (!(g_hidden_open & 2)) {
                bad = 1;
            }
            if (g_character_switches[0] & 2) {
                bad = 0;
            }
            break;
        case 35:
            if (!(g_hidden_open & 4)) {
                bad = 1;
            }
            if (g_character_switches[0] & 4) {
                bad = 0;
            }
            break;
        case 36:
            if (!(g_hidden_open & 8)) {
                bad = 1;
            }
            if (g_character_switches[0] & 8) {
                bad = 0;
            }
            break;
        case 37:
            if (!(g_hidden_open & 16)) {
                bad = 1;
            }
            if (g_character_switches[0] & 16) {
                bad = 0;
            }
            break;
        case 38:
            if (!(g_hidden_open & 32)) {
                bad = 1;
            }
            if (g_character_switches[0] & 32) {
                bad = 0;
            }
            break;
        case 39:
            if (!(g_hidden_open & 64)) {
                bad = 1;
            }
            if (g_character_switches[0] & 64) {
                bad = 0;
            }
            break;
        case 40:
            break;
        case 41:
            if (!(g_hidden_open & 128)) {
                bad = 1;
            }
            break;
        case 42:
            if (!(g_hidden_open & 256)) {
                bad = 1;
            }
            break;
        case 43:
            if (!(g_hidden_open & 512)) {
                bad = 1;
            }
            break;
        case 44:
            if (!(g_hidden_open & 1024)) {
                bad = 1;
            }
            break;
        case 45:
            if (!(g_hidden_open & 2048)) {
                bad = 1;
            }
            break;
        case 46:
            if (!(g_hidden_open & 4096)) {
                bad = 1;
            }
            break;
        case 47:
            if (!(g_hidden_open & 8192)) {
                bad = 1;
            }
            break;
        }
    }
    if (!bad && !(g_character_switches[0] & 128)) {
        for (j = 0; j < 3; j++) {
            if (teams[player].team[j].b4 == c) {
                bad = 1;
            }
        }
    }
#ifndef KOFXI_PORT                      /* in the PC port they are two characters as any other */
    if (!bad && c == 47) {
        for (j = 0; j < 3; j++) {
            if (teams[player].team[j].b4 == 30) {
                bad = 1;
            }
        }
    }
    if (!bad && c == 30) {
        for (j = 0; j < 3; j++) {
            if (teams[player].team[j].b4 == 47) {
                bad = 1;
            }
        }
    }
#endif
    return bad;
}

/* forget the computer's picks */
void rival_picks_clear(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        g_rival_picks[i] = 0;
    }
}

/* move player's cursor from c (0 up, 1 down, 2 left, 3 right, 4 random, 5 next) to a
 * character it can take */
unsigned short select_cursor_move(int player, unsigned short c, int dir)
{
    unsigned short next;
    unsigned short cur;
    unsigned short start;
    int unused4;
    int bad;

    cur = c;
    start = c;
    switch (dir) {
    case 0:
        do {
            cur = next = g_select_grid[cur].up;
            if (start == cur) {
                cur = next = g_select_grid[cur].up;
                cur = next = g_select_grid[cur].right;
                start = cur;
            }
            bad = character_not_allowed(player, next, 0);
        } while (bad);
        break;
    case 1:
        do {
            cur = next = g_select_grid[cur].down;
            if (start == cur) {
                cur = next = g_select_grid[cur].down;
                cur = next = g_select_grid[cur].right;
                start = cur;
            }
            bad = character_not_allowed(player, next, 0);
        } while (bad);
        break;
    case 2:
        do {
            cur = next = g_select_grid[cur].left;
            if (start == cur) {
                cur = next = g_select_grid[cur].left;
                cur = next = g_select_grid[cur].down;
                start = cur;
            }
            bad = character_not_allowed(player, next, 0);
        } while (bad);
        break;
    case 3:
        do {
            cur = next = g_select_grid[cur].right;
            if (start == cur) {
                cur = next = g_select_grid[cur].right;
                cur = next = g_select_grid[cur].down;
                start = cur;
            }
            bad = character_not_allowed(player, next, 0);
        } while (bad);
        break;
    case 4:
        do {
            cur = next = njRandom() * 48.0f;
            bad = character_not_allowed(player, next, 1);
        } while (bad);
        break;
    case 5:
        do {
            cur = next = g_select_grid[cur].right;
            if (start == cur) {
                cur = next = g_select_grid[cur].right;
                cur = next = g_select_grid[cur].down;
                break;
            }
            bad = character_not_allowed(player, next, 1);
        } while (bad);
        break;
    }
    return cur;
}

unsigned short pad_read_b(int player, int kind);

/* a player's cursor on the select, each frame: pick a character (or a random one, or a whole
 * team), draw the cursor and the picked ones, and say when the player is done */
void select_cursor_task(TASK *t)
{
    unsigned short in;
    CURSOR_WORK *cur;
    int player;
    unsigned short k;
    int side;
    int j;
    int n;
    int r;
    struct {
        char data[584];
        int count;
        void *ptr;
    } batch;
    PLAYER *p;
    unsigned char a;
    char b;
    float z;
    TEXPOS *pos;

    batch.count = 0;
    batch.ptr = batch.data;
    cur = t->work;
    player = cur->player;
    p = &teams[player];
    if (teams[player].played_by == 1) {
        if (p->f80 & 1) {
            if (p->f80 & 8) {
                g_select_chosen[player] = p->team[0].b4;
                g_select_done |= 1 << player;
                p->f80 |= 1;
                for (j = 0; j < 3; j++) {
                g_select_picks[player][j] = teams[player].team[j].b4;
                }
            } else {
                if (g_select_slot_of[player & 1] & 128) {
                    r = njRandom() * 11.0f;
                    D_00415998[player] = 0;
                    for (j = 0; j < 3; j++) {
                        switch (teams[player].team[j].b0) {
                        case 0:
                        g_select_picks[player][j] = teams[player].team[j].b4;
                        break;
                        case 1:
                        D_00415998[player] = 1;
                        cur->w4 = select_cursor_move(player, cur->w4, 4);
                        g_select_picks[player][j] = cur->w4;
                        break;
                        case 2:
                        D_00415998[player] = 2;
                        cur->w4 = g_team_lists[r][j];
                        g_select_picks[player][j] = g_team_lists[r][j];
                        break;
                        }
                    }
                    if (!D_00415998[player]) {
                        p->f80 |= 9;
                    }
                }
            g_select_chosen[player] = g_select_picks[player][0];
                in = pad_read_b(player, 2);
                if (g_select_timer_on) {
                    in = 256;
                }
                if (g_select_done & ~(1 << player) & 3) {
                    in = 256;
                }
                if (in & 0xF00) {
                    g_select_done |= 1 << player;
                    p->f80 |= 9;
                    sound_play(312, 0);
                    for (j = 0; j < 3; j++) {
                    g_select_picks[player][j] = teams[player].team[j].b4;
                    }
                }
            }
        } else {
            if (cur->w6 >= p->members) {
                g_select_chosen[player] = p->team[p->members - 1].b4;
                if (game_mode == 13) {
                    if (!(g_select_done & (1 << player)) && match_team_send()) {
                        g_select_done |= 1 << player;
                        p->f80 |= 9;
                    }
                } else {
                    g_select_done |= 1 << player;
                    p->f80 |= 9;
                }
            } else {
                in = pad_read_b(player, 1);
                if (!(game_mode == 7 && (g_challenge_rules & 0xB01E00)) && !(game_mode == 13 && network_match_free())
                    && (in & 0x2000)) {
                    k = pad_read_b(player, 2);
                    if (k & 1) {
                        if (cur->b12) {
                        cur->b12 = 0;
                        } else {
                        cur->b12 = 1;
                        }
                    }
                    if (k & 2) {
                        if (cur->b12) {
                        cur->b12 = 0;
                        } else {
                        cur->b12 = 1;
                        }
                    }
                    if (k & 12) {
                        if (cur->b12) {
                        cur->b12 = 0;
                        } else if (cur->w6 == 0) {
                        if (D_0092F35A == 1) {
                            cur->b12 = 1;
                        } else if (D_0092F35A == 3) {
                            cur->b12 = 1;
                        } else {
                            cur->b12 = 2;
                        }
                        } else {
                        cur->b12 = 1;
                        }
                    }
                }
                if (g_select_slot_of[player & 1] & 128) {
                    in = pad_read_b(player, 7);
                    in |= cur->w10;
                    if (g_select_timer_on) {
                        in = 256;
                    }
                    if (game_mode == 7) {
                        if (player == g_player_side && (g_challenge_rules & 0x901E00)) {
                            in &= 0xFF00;
                        }
                        if (player == g_player_side && (g_challenge_rules & 0x200000)) {
                            in &= 0xFF00;
                            cur->b12 = 1;
                        }
                    }
                    switch (cur->b12) {
                    case 0:
                        if (in & 1) {
                        cur->w4 = select_cursor_move(player, cur->w4, 0);
                        }
                        if (in & 2) {
                        cur->w4 = select_cursor_move(player, cur->w4, 1);
                        }
                        if (in & 4) {
                        cur->w4 = select_cursor_move(player, cur->w4, 2);
                        }
                        if (in & 8) {
                        cur->w4 = select_cursor_move(player, cur->w4, 3);
                        }
                        if ((in & 0xFF) && cur->w8 == 0) {
                        sound_play(293, 0);
                        cur->w8 = 3;
                        }
                        cur->sel[0] = cur->w4;
                        cur->how[0] = 0;
                        break;
                    case 1:
                        if (!(in & 0x2000)) {
                        if (in & 0xFF) {
                            cur->b12 = 0;
                            if (game_mode == 13 && network_match_free()) {
                                cur->b12 = 1;
                            }
                        }
                        }
                        sound_play(293, 0);
                        cur->w4 = select_cursor_move(player, cur->w4, 4);
                        cur->sel[0] = cur->w4;
                        cur->how[0] = 1;
                        break;
                    case 2:
                        if (!(in & 0x2000)) {
                        if (in & 0xFF) {
                            cur->b12 = 0;
                            if (game_mode == 13 && network_match_free()) {
                                cur->b12 = 1;
                            }
                        }
                        }
                        sound_play(293, 0);
                        r = njRandom() * 11.0f;
                        cur->w4 = g_team_lists[r][0];
                        cur->sel[0] = g_team_lists[r][0];
                        cur->sel[1] = g_team_lists[r][1];
                        cur->sel[2] = g_team_lists[r][2];
                        cur->how[0] = 2;
                        cur->how[1] = 2;
                        cur->how[2] = 2;
                        break;
                    }
                    cur->w10 = 0;
                } else {
                    cur->w10 = pad_read_b(player, 7) | cur->w10;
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
                in = pad_read_b(player, 2);
                if (g_select_timer_on) {
                    in = 256;
                }
                for (j = 0; j < n; j++) {
                    cur->w4 = cur->sel[j];
                    if (in & 0xCF00) {
                        if (!character_not_allowed(player, cur->w4, 1)) {
                        in = pad_read_b(player, 1);
                        if (g_select_timer_on) {
                            in = 256;
                        }
                        in &= 0xDFFF;
                        side = player;
                        if (game_mode == 8) {
                            side = g_practice_side;
                        }
                        if (pads_pressed(side, 1, 0x400)) {
                            in |= 0x2000;
                        }
                        a = color_from_buttons(in);
                        teams[player].team[cur->w6].color = 255;
                        b = color_not_taken(cur->w4, a);
                        g_select_picks[player][cur->w6] = cur->w4;
                        teams[player].team[cur->w6].b4 = cur->w4;
                        teams[player].team[cur->w6].color = b;
                        teams[player].team[cur->w6].color2 = b;
                        teams[player].team[cur->w6].b0 = cur->how[j];
                        cur->w6++;
                        }
                    }
                }
                z = 0.0f;
                for (j = 0; j < n; j++) {
                    cur->w4 = cur->sel[j];
                    if (g_select_grid[cur->w4].b0 == -1) {
                        pos = &D_0035C7F0[cur->w4];
                    } else {
                        pos = &D_0035C730[cur->w4];
                    }
                    cur->x = g_select_grid[cur->w4].x;
                    cur->y = g_select_grid[cur->w4].y;
                    switch (player) {
                    case 0:
                        if (cur->b19 & 8) {
                        batch_add_quad(&batch.count, 3, -11, -11, z, 0, 0, 64, 64, 1.0f, 1.0f, 0, 0, 0, 64, 64,
                                   -1, -1, -1, -1);
                        } else {
                        batch_add_quad(&batch.count, 4, -11, -11, z, 0, 0, 64, 64, 1.0f, 1.0f, 0, 0, 0, 64, 64,
                                   -1, -1, -1, -1);
                        }
                    batch_add_quad(&batch.count, 0, -7, -7, z + 0.03f, pos->u, pos->v, 56, 56, 1.0f, 1.0f, 1, 0,
                               0, 1024, 1024, -1, -1, -1, -1);
                        break;
                    case 1:
                        if (cur->b19 & 8) {
                        batch_add_quad(&batch.count, 5, -11, -11, z, 0, 0, 64, 64, 1.0f, 1.0f, 0, 0, 0, 64, 64,
                                   -1, -1, -1, -1);
                        } else {
                        batch_add_quad(&batch.count, 6, -11, -11, z, 0, 0, 64, 64, 1.0f, 1.0f, 0, 0, 0, 64, 64,
                                   -1, -1, -1, -1);
                        }
                    batch_add_quad(&batch.count, 0, -7, -7, z + 0.03f, pos->u, pos->v, 56, 56, 1.0f, 1.0f, 0, 0,
                               0, 1024, 1024, -1, -1, -1, -1);
                        break;
                    }
                    clip_sprites_add(g_select_textures, batch.data, batch.count, cur->x, cur->y, cur->z);
                }
                cur->w4 = cur->sel[0];
                g_select_chosen[player] = cur->w4;
                D_00415998[player] = cur->b12 & 3;
                g_select_done &= ~(1 << player);
                if (in & 0xCF00) {
                    if (g_select_grid[cur->w4].b0 != -1) {
                        sound_play(312, 0);
                    } else if (!g_select_timer_on) {
                        sound_play(295, 0);
                    }
                    cur->w4 = select_cursor_move(player, cur->w4, 5);
                    cur->sel[0] = cur->w4;
                }
            }
        }
    } else if (game_mode == 13) {
        if (!(g_select_done & (1 << player)) && match_team_receive()) {
            g_select_done |= 1 << player;
        }
    } else {
        g_select_done |= 1 << player;
    }
    if (cur->w8) {
        cur->w8--;
    }
    cur->b19++;
}

/* a player's face on the select: the picked character's portrait with its palette, in a turning
 * frame */
void select_face_task(TASK *t)
{
    int unused244;
    FACE_WORK *face;
    int player;
    int bank2;
    int unused228;
    struct {
        char data[200];
        int count;
        void *ptr;
    } batch;
    int c;
    int unused4[5];

    unused228 = 0;
    batch.count = 0;
    batch.ptr = batch.data;
    face = t->work;
    player = face->player;
    face->l4++;
    face->l4 = face->l4 % 360;
    c = g_select_chosen[player];
    if (c != 255) {
        bank2 = (c & 63) + 7;
        njSetTexture(&g_select_textures_as2);
        if (c >= 41) {
            textured_sprite_texture_set(bank2 - 1, D_00415608 + (c - 1) * 512);
        } else {
            textured_sprite_texture_set(bank2, D_00415608 + c * 512);
        }
    }
    switch (player) {
    case 0:
        batch_add_turned_quad(&batch.count, 0, -75, -15, 0.0f, 9, 1, 366, 366, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1, 183, 183, 0, 0, 0, face->l4, 8192);
        if (c != 255) {
            if (c >= 41) {
        batch_add_quad(&batch.count, bank2 - 1, -19, 40, 0.0f, 0, 0, 256, 256, 1.0f, 1.0f, 1, 0, 0, 256, 256, -1,
                   -1, -1, -1);
            } else {
        batch_add_quad(&batch.count, bank2, -19, 40, 0.0f, 0, 0, 256, 256, 1.0f, 1.0f, 1, 0, 0, 256, 256, -1, -1,
                   -1, -1);
            }
        }
        break;
    case 1:
        batch_add_turned_quad(&batch.count, 0, 348, -15, 0.0f, 385, 1, 366, 366, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                   -1, -1, -1, 183, 183, 0, 0, 0, 360 - face->l4, 8192);
        if (c != 255) {
            if (c >= 41) {
        batch_add_quad(&batch.count, bank2 - 1, 404, 40, 0.0f, 0, 0, 256, 256, 1.0f, 1.0f, 0, 0, 0, 256, 256, -1,
                   -1, -1, -1);
            } else {
        batch_add_quad(&batch.count, bank2, 404, 40, 0.0f, 0, 0, 256, 256, 1.0f, 1.0f, 0, 0, 0, 256, 256, -1, -1,
                   -1, -1);
            }
        }
        break;
    }
    clip_sprites_add(g_select_textures, batch.data, batch.count, face->w8, face->w10, face->z);
}

/* a player's name plate: the picked character's name (or "random", "team") */
void select_plate_task(TASK *t)
{
    PANEL_WORK *plate;
    int player;
    int unused124;
    struct {
        char data[104];
        int count;
        void *ptr;
    } batch;
    int c;
    int unused4[3];
    unsigned char mode;

    unused124 = 0;
    batch.count = 0;
    batch.ptr = batch.data;
    plate = t->work;
    player = plate->player;
    c = g_select_chosen[player];
    if (c != 255) {
        mode = D_00415998[player];
        switch (player) {
        case 0:
            switch (mode) {
            case 0:
                if (c == 14) {
                    switch (game_language) {
                    case 0:
                    batch_add_quad(&batch.count, 0, 54, 328, 0.0f, (c % 7) * 136, (c / 7) * 24 + 392, 136, 24,
                               1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
                        break;
                    case 1:
                    case 2:
                    default:
                    batch_add_quad(&batch.count, 0, 54, 328, 0.0f, 0, 784, 136, 24, 1.0f, 1.0f, 0, 0, 0, 1024,
                               1024, -1, -1, -1, -1);
                        break;
                    }
                } else if (c >= 41) {
                batch_add_quad(&batch.count, 0, 54, 328, 0.0f, (c - 41) * 136, 784, 136, 24, 1.0f, 1.0f, 0, 0, 0,
                           1024, 1024, -1, -1, -1, -1);
                } else {
                batch_add_quad(&batch.count, 0, 54, 328, 0.0f, (c % 7) * 136, (c / 7) * 24 + 392, 136, 24, 1.0f,
                           1.0f, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
                }
                break;
            case 1:
            batch_add_quad(&batch.count, 0, 54, 328, 0.0f, 816, 512, 136, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
                break;
            case 2:
            batch_add_quad(&batch.count, 0, 54, 328, 0.0f, 680, 512, 136, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
                break;
            }
            break;
        case 1:
            switch (mode) {
            case 0:
                if (c == 14) {
                    switch (game_language) {
                    case 0:
                    batch_add_quad(&batch.count, 0, 484, 328, 0.0f, (c % 7) * 136, (c / 7) * 24 + 392, 136, 24,
                               1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
                        break;
                    case 1:
                    case 2:
                    default:
                    batch_add_quad(&batch.count, 0, 484, 328, 0.0f, 0, 784, 136, 24, 1.0f, 1.0f, 0, 0, 0, 1024,
                               1024, -1, -1, -1, -1);
                        break;
                    }
                } else if (c >= 41) {
                batch_add_quad(&batch.count, 0, 484, 328, 0.0f, (c - 41) * 136, 784, 136, 24, 1.0f, 1.0f, 0, 0,
                           0, 1024, 1024, -1, -1, -1, -1);
                } else {
                batch_add_quad(&batch.count, 0, 484, 328, 0.0f, (c % 7) * 136, (c / 7) * 24 + 392, 136, 24, 1.0f,
                           1.0f, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
                }
                break;
            case 1:
            batch_add_quad(&batch.count, 0, 484, 328, 0.0f, 816, 512, 136, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
                break;
            case 2:
            batch_add_quad(&batch.count, 0, 484, 328, 0.0f, 680, 512, 136, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
                break;
            }
            break;
        }
    }
    clip_sprites_add(g_select_textures, batch.data, batch.count, plate->w4, plate->w6, plate->z);
}

/* a player's three members on the select, small, in the order picked */
void select_members_task(TASK *t)
{
    PANEL_WORK *mem;
    int player;
    struct {
        char data[584];
        int count;
        void *ptr;
    } batch;

    mem = t->work;
    player = mem->player;
    batch.count = 0;
    batch.ptr = batch.data;
    switch (player) {
    case 0:
        if (g_select_picks[player][0] != 255) {
            batch_add_quad(&batch.count, 0, 260, 91, 0.0f,
                       (g_select_picks[player][0] < 41 ? g_select_picks[player][0] : g_select_picks[player][0] - 1) % 18 * 56,
                       (g_select_picks[player][0] < 41 ? g_select_picks[player][0] : g_select_picks[player][0] - 1) / 18 * 56 + 616,
                       56, 56, 1.0f, 1.0f, 1, 0, 0, 1024, 1024, -1, -1, -1, -1);
        }
        if (D_0092F35A != 1 && D_0092F35A != 3) {
            if (g_select_picks[player][1] != 255) {
                batch_add_quad(&batch.count, 0, 260, 148, 0.01f,
                           (g_select_picks[player][1] < 41 ? g_select_picks[player][1] : g_select_picks[player][1] - 1) % 18 * 56,
                           (g_select_picks[player][1] < 41 ? g_select_picks[player][1] : g_select_picks[player][1] - 1) / 18 * 56 + 616,
                           56, 56, 1.0f, 1.0f, 1, 0, 0, 1024, 1024, -1, -1, -1, -1);
            }
            if (g_select_picks[player][2] != 255) {
                batch_add_quad(&batch.count, 0, 260, 204, 0.02f,
                           (g_select_picks[player][2] < 41 ? g_select_picks[player][2] : g_select_picks[player][2] - 1) % 18 * 56,
                           (g_select_picks[player][2] < 41 ? g_select_picks[player][2] : g_select_picks[player][2] - 1) / 18 * 56 + 616,
                           56, 56, 1.0f, 1.0f, 1, 0, 0, 1024, 1024, -1, -1, -1, -1);
            }
        }
        break;
    case 1:
        if (g_select_picks[player][0] != 255) {
            batch_add_quad(&batch.count, 0, 325, 91, 0.0f,
                       (g_select_picks[player][0] < 41 ? g_select_picks[player][0] : g_select_picks[player][0] - 1) % 18 * 56,
                       (g_select_picks[player][0] < 41 ? g_select_picks[player][0] : g_select_picks[player][0] - 1) / 18 * 56 + 616,
                       56, 56, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
        }
        if (D_0092F35A != 1 && D_0092F35A != 3) {
            if (g_select_picks[player][1] != 255) {
                batch_add_quad(&batch.count, 0, 325, 148, 0.01f,
                           (g_select_picks[player][1] < 41 ? g_select_picks[player][1] : g_select_picks[player][1] - 1) % 18 * 56,
                           (g_select_picks[player][1] < 41 ? g_select_picks[player][1] : g_select_picks[player][1] - 1) / 18 * 56 + 616,
                           56, 56, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
            }
            if (g_select_picks[player][2] != 255) {
                batch_add_quad(&batch.count, 0, 325, 204, 0.02f,
                           (g_select_picks[player][2] < 41 ? g_select_picks[player][2] : g_select_picks[player][2] - 1) % 18 * 56,
                           (g_select_picks[player][2] < 41 ? g_select_picks[player][2] : g_select_picks[player][2] - 1) / 18 * 56 + 616,
                           56, 56, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
            }
        }
        break;
    }
    clip_sprites_add(g_select_textures, batch.data, batch.count, mem->w4, mem->w6, mem->z);
}

/* which players pick their leader themselves */
void leaders_by_hand(void)
{
    int i;
    PLAYER *p;

    for (i = 0; i < 4; i++) {
        p = &teams[i];
        if (p->f80 & 2) {
            D_004158A0[i] = 1;
        } else {
            D_004158A0[i] = 0;
        }
    }
}

/* the leader select straight from the debug menu */
void leader_select_debug(TASK *t)
{
    int unused;

    players_give_records();
    screen_reset();
    tasks_clear();
    sounds_cut_all();
    file_slots_close();
    g_leader_select_step = 0;
    g_leader_select_over_as2 = 0;
    players_give_records();
    D_009BDA98 = 0;
    g_sides_count = 2;
    g_stage_chosen_as2 = 0;
    g_story_step = 0;
    g_stage_number = 0;
    D_009BDA10 = 0;
    stage_order_pick();
    rival_teams_pick(0);
    hidden_characters_by_play_time(0);
    game_mode = 0;
    D_0092F35A = 0;
    g_game_settings = g_options_game;
    D_0092F35C = D_009CB273;
    task_start(leader_select_load, "LeaderDirector", 9, 4, 0);
    scene_number_set(260);
    task_after_current_set(demo_game_start);
    join_forbid();
    leaders_by_hand();
    scene_set_name("LEADER SEL DEBUG");
    object_set_function(leader_select_wait_as2, t);
}

void leader_select_done(TASK *t)
{
    object_set_function(order_select_start, t);
}

/* "LeaderDirector": the computer's and the debug teams, then load the seven faces the select
 * shows and hand over to leader_select_play */
typedef struct {
    char unk0[0x2C];
    unsigned char b2C;
    unsigned char b2D[3];
    unsigned char b30;
} LINK2;
extern LINK2 g_challenge_as2;
extern void *D_00415930[7];
extern NJS_TEXNAME D_004158D8[7];
extern char D_0035D450[];
extern char D_0035D470[];
void cpu_character_deck_start(int n);
int file_load_unpacked(char *name, int size);
void file_slot_set(int n, int size);
void *file_part(int n, int i);
void afs_read_stop(void);
int common_sounds_read_poll(int n);
void leader_select_draw_teams(TASK *t);
/* "LeaderDirector": the computer's and the debug teams, then load the seven faces the select
 * shows and hand over to leader_select_play, or to leader_select_draw_teams when it is one against one */
void leader_select_load(TASK *t)
{
    MEMBER *m;
    unsigned char r;
    int j2;
    int x;
    int i;
    int j;
    unsigned short c;
    char p;
    unsigned char ch;
    unsigned char lv[7];

    switch (g_leader_select_step) {
    case 0:
    for (i = 0; i < g_sides_count; i++) {
        if (teams[i].played_by == 1 && !(teams[i].f80 & 8)) {
            p = 11.0f * njRandom();
            for (j = 0; j < 3; j++) {
                m = &teams[i].team[j];
                switch (m->b0) {
                case 0: break;
                case 1:
                    do { c = 48.0f * njRandom(); } while (character_not_allowed(i, c, 1));
                    m->b4 = c;
                    break;
                case 2: m->b4 = g_team_lists[p][j]; break;
                }
            }
        }
    }
    for (i = 0; i < g_sides_count; i++) {
        switch (teams[i].played_by) {
        case 1:
            if (teams[i].members == 1) { teams[i].team[1].b4 = teams[i].team[0].b4; teams[i].team[2].b4 = teams[i].team[0].b4; }
            if ((teams[i].f80 & 2) && D_0092F35A == 0 && (teams[i].b2 & 1)) teams[i].on_floor = teams[i].members * njRandom();
            break;
        case 2:
        default:
            switch (g_story_step) {
            case 1: teams[i].members = 1; team_debug_set(i, 0x21); break;
            case 2: teams[i].members = 1; team_debug_set(i, 0x22); break;
            case 3: teams[i].members = 1; team_debug_set(i, 0x23); break;
            case 4: teams[i].members = 1; team_debug_set(i, 0x24); break;
            case 5: teams[i].members = 1; team_debug_set(i, 0x25); break;
            case 6: teams[i].members = 1; team_debug_set(i, 0x26); break;
            case 7: teams[i].members = 1; team_debug_set(i, 0x27); break;
            case 0:
            default:
                if (game_mode == 13) break;
                if (D_0092F35A == 1) {
                    if (game_mode == 7 && g_challenge_as2.b2C != 0xFF) {
                        if (g_challenge_as2.b2C == 0xF0) { teams[i].members = 3; D_0092F35A = 0; }
                        else { teams[i].members = 1; r = g_challenge_as2.b2C; team_debug_set(i, r); break; }
                    } else {
                        teams[i].members = 1;
                        team_debug_set(i, (unsigned char)D_00415AE0[g_stage_number_as2][i][(unsigned char)(3.0f * njRandom())]);
                        break;
                    }
                } else if (D_0092F35A == 3) {
                    if (game_mode == 7 && g_challenge_as2.b2C != 0xFF) { teams[i].members = 1; team_debug_set(i, g_challenge_as2.b2C); }
                    else { teams[i].members = 1; cpu_character_deck_start(i); }
                    break;
                } else {
                    teams[i].members = 3;
                    if (D_0092F35A == 0) {
                        if (game_mode == 7 && g_challenge_as2.b2C != 0xFF) {
                            if (g_challenge_as2.b30 == 1) {
                                teams[i].members = 1;
                                if (g_challenge_as2.b2C == 0xFE) {
                                    team_debug_set(i, (unsigned char)D_00415AE0[g_stage_number_as2][i][(unsigned char)(3.0f * njRandom())]);
                                } else team_debug_set(i, g_challenge_as2.b2C);
                            } else {
                                teams[i].on_floor = 0;
                                for (j = 0; j < 3; j++) teams[i].team[j].b4 = teams[i].team[j].color = 0xFF;
                                for (j2 = 0; j2 < 3; j2++) {
                                    m = &teams[i].team[j2];
                                    m->b0 = 0;
                                    m->color = 0xFF;
                                    ch = g_challenge_as2.b2D[j2];
                                    x = color_from_buttons(0x100);
 r = color_not_taken(ch, x);
                                    m->b4 = ch; m->color = r; m->color2 = r;
                                }
                                teams[i].played_by = 2; teams[i].score = 0; teams[i].combo_bonus = 0; teams[i].score_total = 0;
                                combo_moves_clear(i);
                            }
                            break;
                        }
                        teams[i].on_floor = teams[i].members * njRandom();
                    } else teams[i].on_floor = 0xFF;
                }
                for (j = 0; j < 3; j++) teams[i].team[j].b4 = teams[i].team[j].color = 0xFF;
                for (j = 0; j < 3; j++) {
                    m = &teams[i].team[j];
                    m->b0 = 0;
                    m->color = 0xFF;
                    ch = (unsigned char)D_00415AE0[g_stage_number_as2][i][j];
                    x = color_from_buttons(0x100);
 r = color_not_taken(ch, x);
                    m->b4 = ch; m->color = r; m->color2 = r;
                }
                break;
            }
            teams[i].played_by = 2; teams[i].score = 0; teams[i].combo_bonus = 0; teams[i].score_total = 0;
            combo_moves_clear(i);
            break;
        }
    }
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                teams[i].team[j].place = 255;
                teams[i].order[j] = 255;
            }
        }
        lv[0] = 0;
        lv[1] = teams[0].team[0].b4 + 1;
        lv[2] = teams[0].team[1].b4 + 1;
        lv[3] = teams[0].team[2].b4 + 1;
        lv[4] = teams[1].team[0].b4 + 1;
        lv[5] = teams[1].team[1].b4 + 1;
        lv[6] = teams[1].team[2].b4 + 1;
        for (i = 0; i < 7; i++) {
            if (lv[i] >= 48) {
                lv[i] = 48;
            }
        }
        movies_clear();
        g_leader_select_step = 16;
        g_select_done = 0;
    case 16:
        file_slot_set(2, file_load_unpacked("PACK\\ORDER.GRC", 0x500000));
        for (i = 0; i < 7; i++) {
            if (lv[i] >= 41) {
                D_00415930[i] = file_part(2, lv[i]);
            } else {
                D_00415930[i] = file_part(2, lv[i] + 1);
            }
#ifdef KOFXI_PORT
            {       /* green is where there is nothing, and Robert and Geese have a dot of it that is seen */
                unsigned short *dot = (unsigned short *)((char *)D_00415930[i] + 32);
                int n;
                for (n = 0; n < 128 * 128; n++) if ((dot[n] & 0xFC1F) == 0x8000 && (dot[n] >> 5 & 31) >= 30) dot[n] = 0x03E0;
            }
#endif
        }
        g_leader_select_step = 32;
        break;
    case 32:
        for (i = 0; i < 7; i++) {
            D_004158D8[i].filename = D_00415930[i];
        }
        g_leader_select_step = 33;
    case 33:
        texture_queue_add((NJS_TEXLIST *)D_0035D838);
        g_leader_select_step = 34;
        break;
    case 34:
        if (textures_are_loaded()) {
            g_leader_select_step = 48;
            file_slots_clear();
            file_list_clear();
        }
        break;
    case 48:
        movie_add((int)file_part(2, 0), 0, (NJS_TEXLIST *)D_0035D838, D_0035D450, D_0035D470, 0, 0);
        file_list_clear();
        g_leader_select_step = 64;
        afs_read_stop();
        break;
    case 64:
        if (common_sounds_read_poll(1)) {
            g_leader_select_step = 0;
            if (D_0092F35A == 0) {
                object_set_function(leader_select_play, t);
            } else {
                object_set_function(leader_select_draw_teams, t);
            }
        }
        break;
    }
}

/* the leader select: start its sprites, the faces, cursors, lines, members and arrows, then
 * count the time down until both leaders are chosen */
void leader_select_play(TASK *t)
{
    TASK *nt;
    int unused312;
    int unused308;
    LCURSOR_WORK *cur;
    LPANEL_WORK *lr;
    LPANEL_WORK *arrow;
    LMEMBER_WORK *mw;
    LFACE_WORK *face;
    LPANEL_WORK *line;
    int unused280;
    int n;
    int i;
    int j;
    int x[6][3] = {
        {52, 0, 0}, {150, 150, 0}, {150, 52, 150}, {444, 0, 0}, {346, 346, 0}, {346, 444, 346}
    };
    int y[6][3] = {
        {137, 0, 0}, {32, 241, 0}, {32, 137, 241}, {137, 0, 0}, {32, 241, 0}, {32, 137, 241}
    };
    int k;
    int bg[2][3] = {{2, 3, 4}, {31, 32, 33}};
    int frame[2][3] = {{69, 73, 73}, {75, 79, 79}};
    int sel[2][3][3] = {
        {{1, 1, 1}, {0, 2, 0}, {0, 1, 2}}, {{4, 4, 4}, {3, 5, 3}, {3, 4, 5}}
    };

    switch (g_leader_select_step) {
    case 0:
        join_forbidden_by_mode();
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        clips_reset();
        clip_play(0, 1, 0);
        clip_play(60, 1, 0);
        clip_play(81, 1, 0);
        clip_play(bg[0][teams[0].members - 1], 1, 0);
        clip_play(bg[1][teams[1].members - 1], 1, 0);
        if (!D_004158A0[0]) {
            clip_play(frame[0][teams[0].members - 1], 1, 0);
        }
        if (!D_004158A0[1]) {
            clip_play(frame[1][teams[1].members - 1], 1, 0);
        }
        g_leader_select_step = 1;
        break;
    case 1:
        if (clip_is_over(bg[0][teams[0].members - 1], 0) &&
            clip_is_over(bg[1][teams[1].members - 1], 0)) {
            g_leader_select_step++;
            } else {
            break;
            }
    case 2:
        clip_play(89, 1, 0);
        g_voice_read_step = 1;
        g_preload_step = 0;
        task_start(preload_members_step, "LSelLine1P", 13, 0, 0);
        g_leader_select_step++;
    case 3:
        if (clip_is_over(89, 0)) {
            clips_stop_all();
            g_leader_select_step = 16;
        } else {
            break;
        }
    case 16:
        clip_play(1, 1, 0);
        clip_play(61, 1, 0);
        clip_play(82, 1, 0);
        if (game_mode == 13) {
            texture_reads_forget_as2();
        }
        nt = task_start(leader_portrait_task, "", 10, 12, 0);
        face = nt->work;
        face->player = 0;
        face->state = 0;
        face->l4 = 0;
        D_00415C20[face->player] = nt;
        nt = task_start(leader_portrait_task, "", 10, 12, 0);
        face = nt->work;
        face->player = 1;
        face->state = 0;
        face->l4 = 0;
        D_00415C20[face->player] = nt;
        nt = task_start(leader_cursor_task, "LSelCorsol1P", 11, 3, 0);
        cur = nt->work;
        cur->player = 0;
        cur->b1 = 0;
        cur->b2 = -1;
        D_00415C28[cur->player] = nt;
        nt = task_start(leader_cursor_task, "LSelCorsol2P", 11, 3, 0);
        cur = nt->work;
        cur->player = 1;
        cur->b1 = 0;
        cur->b2 = -1;
        D_00415C28[cur->player] = nt;
        nt = task_start(leader_lines_task, "LSelLine1P", 12, 144, 0);
        line = nt->work;
        line->player = 0;
        line->b1 = -1;
        line->x = 0;
        line->y = 0;
        line->z = 10.0f;
        D_00415C00[line->player] = nt;
        nt = task_start(leader_lines_task, "LSelLine2P", 12, 144, 0);
        line = nt->work;
        line->player = 1;
        line->b1 = -1;
        line->x = 0;
        line->y = 0;
        line->z = 10.0f;
        D_00415C00[line->player] = nt;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < teams[i].members; j++) {
                k = i * 3 + (teams[i].members - 1);
                nt = task_start(leader_member_task, "", 13, 180, 0);
                mw = nt->work;
                mw->player = i;
                mw->slot = j;
                mw->l8 = i + 1;
                mw->l12 = -1;
                mw->l16 = -1;
                mw->l20 = sel[i][teams[i].members - 1][j];
                mw->x = x[k][j];
                mw->y = y[k][j];
                mw->z = 10.0f;
                mw->l28 = 255;
                mw->l32 = -1;
                D_00415C30[mw->player][mw->slot] = nt;
            }
        }
        nt = task_start(leader_banner_task, "LR", 14, 148, 0);
        lr = nt->work;
        lr->player = 0;
        lr->b1 = -1;
        lr->x = 3;
        lr->y = 399;
        lr->z = 15.0f;
        lr->b146 = 0;
        lr->w144 = 248;
        g_leader_portraits[0] = nt;
        nt = task_start(leader_banner_task, "LR", 14, 148, 0);
        lr = nt->work;
        lr->player = 1;
        lr->b1 = -1;
        lr->x = 389;
        lr->y = 399;
        lr->z = 15.0f;
        lr->b146 = 2;
        lr->w144 = 248;
        g_leader_portraits[1] = nt;
        nt = task_start(leader_arrow_task, "LR", 15, 144, 0);
        arrow = nt->work;
        arrow->player = 0;
        arrow->b1 = 0;
        arrow->x = 224;
        arrow->y = 409;
        arrow->z = 15.0f;
        D_00415C08[arrow->player] = nt;
        nt = task_start(leader_arrow_task, "LR", 15, 144, 0);
        arrow = nt->work;
        arrow->player = 1;
        arrow->b1 = 0;
        arrow->x = 342;
        arrow->y = 409;
        arrow->z = 15.0f;
        D_00415C08[arrow->player] = nt;
        g_leader_select_step = 32;
    case 32:
        if (game_mode == 13) {
            g_order_time_full[1]--;
            if (g_order_time_full[1] < 0) {
                g_order_time_full[1] = 60;
                g_order_time_full[0]--;
            }
            if (g_order_time_full[0] < 0) {
                g_select_timer_on = 1;
                g_order_time_full[0] = 0;
            }
        }
        n = 0;
        for (i = 0; i < 2; i++) {
            nt = D_00415C20[i];
            face = nt->work;
            if (face->state == 48) {
                n++;
            }
        }
        if (n == 2) {
            g_leader_select_step = 48;
        }
        break;
    case 48:
        g_leader_select_over_as2 = 1;
        break;
    }
}

#ifdef NON_MATCHING
/* 0x1370B0, not matching yet */
/* the leader select's end: free its textures and files */
void leader_select_free(void)
{
    int i;

    sounds_cut_all();
    music_stop();
    njReleaseTexture(&g_8C1294A4);
    movies_free();
    file_list_free();
    for (i = 0; i < 7; i++) {
    }
}
#endif

/* a debug team: character c leads, the two others empty */
void team_debug_set(int player, short c)
{
    int j;
    MEMBER *m;
    unsigned char x;
    unsigned char y;

    if (!D_0092F35A) {
        teams[player].on_floor = 0;
    } else {
        teams[player].on_floor = 255;
    }
    teams[player].b2 = 0;
    for (j = 0; j < 3; j++) {
        m = &teams[player].team[j];
        m->color = 255;
        m->b4 = 255;
    }
    for (j = 0; j < 3; j++) {
        m = &teams[player].team[j];
        m->b0 = 0;
        if (j) {
            m->b4 = c;
            m->color = 0;
            m->color2 = 0;
        } else {
            m->b4 = c;
            m->color = 255;
            x = color_from_buttons(256);
            y = color_not_taken(c, x);
            m->color = y;
            m->color2 = y;
        }
    }
}

/* a player's leader: wait for the cursor's pick, then put the leader's portrait up */
void leader_portrait_task(TASK *t)
{
    int j;
    TASK *nt;
    LCURSOR_WORK *cur;
    LPANEL_WORK *lr;
    LMEMBER_WORK *mw;
    LPANEL_WORK *line;
    LFACE_WORK *face;
    char order[3][3] = {{0, 1, 2}, {1, 0, 2}, {2, 1, 0}};
    unsigned char line_of[3][3] = {{1, 0, 0}, {0, 2, 0}, {0, 1, 2}};
    int face_spr[2][3][3] = {
        {{14, 14, 14}, {17, 17, 16}, {21, 19, 20}}, {{43, 43, 43}, {46, 46, 45}, {50, 48, 49}}
    };
    int name_spr[2][3][3] = {
        {{70, 70, 70}, {74, 74, 72}, {74, 70, 72}}, {{76, 76, 76}, {80, 80, 78}, {80, 76, 78}}
    };

    face = t->work;
    switch (face->state) {
    case 0:
        nt = D_00415C28[face->player];
        cur = nt->work;
        cur->b2 = 0;
        nt = g_leader_portraits[face->player];
        lr = nt->work;
        lr->b1 = 0;
        face->state = 1;
        break;
    case 1:
        nt = D_00415C28[face->player];
        cur = nt->work;
        nt = D_00415C00[face->player];
        line = nt->work;
        if (D_004158A0[face->player] == 0) {
            line->b1 = line_of[teams[face->player].members - 1][cur->b1];
        } else {
            line->b1 = -1;
        }
        for (j = 0; j < teams[face->player].members; j++) {
            nt = D_00415C30[face->player][j];
            mw = nt->work;
            if (teams[face->player].played_by == 1) {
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
        nt = g_leader_portraits[face->player];
        lr = nt->work;
        lr->b1 = 64;
        nt = D_00415C00[face->player];
        line = nt->work;
        line->b1 = -1;
        for (j = 0; j < teams[face->player].members; j++) {
            nt = D_00415C30[face->player][j];
            mw = nt->work;
            mw->l8 = -1;
            mw->l32 = -1;
            mw->l20 = -1;
            mw->l16 = -1;
            task_end(nt);
        }
        nt = D_00415C28[face->player];
        cur = nt->work;
        if (D_004158A0[face->player] == 0) {
            face->spr = name_spr[face->player][teams[face->player].members - 1][cur->b1];
            clip_play(face->spr, 1, 0);
        }
        face->spr = face_spr[face->player][teams[face->player].members - 1][cur->b1];
        clip_play(face->spr, 1, 0);
        face->state = 3;
        break;
    case 3:
        if (clip_is_over(face->spr, 0)) {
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
void leader_cursor_task(TASK *t)
{
    unsigned short in;
    unsigned short trig;
    LCURSOR_WORK *cur;
    PLAYER *p;
    LCURSOR_WORK *o;
    int pick[3][2] = {{1, 2}, {0, 2}, {0, 1}};
    int r;

    cur = t->work;
    p = &teams[cur->player];
    if (cur->b2 >= 0) {
        if (p->played_by == 1) {
            if (!(p->f80 & 2)) {
                if (game_mode == 8) {
                    if (cur->player == g_practice_side) {
                        in = pad_read(cur->player, 2);
                        trig = pad_read(cur->player, 1);
                    } else {
                        o = D_00415C28[cur->player ^ 1]->work;
                        if (o->b2) {
                            in = pad_read(cur->player ^ 1, 2);
                            trig = pad_read(cur->player ^ 1, 1);
                        } else {
                            in = 0;
                            trig = 0;
                        }
                    }
                } else {
                    in = pad_read(cur->player, 2);
                    trig = pad_read(cur->player, 1);
                }
                if ((unsigned short)g_select_timer_on) {
                    in = 256;
                }
                if (in & 0x1F00) {
                    p->f80 |= 2;
                    p->on_floor = cur->b1;
                    sound_play(312, 0);
                    if (trig & 0x2000) {
                        p->b2 = 1;
                    }
                    return;
                } else if (in & 1) {
                    cur->b1--;
                    sound_play(293, 0);
                } else if (in & 2) {
                    cur->b1++;
                    sound_play(293, 0);
                } else if (trig & 0x2000) {
                    r = njRandom() * 2.0f;
                    cur->b1 = pick[cur->b1][r];
                    sound_play(293, 0);
                }
                if (cur->b1 < 0) {
                    cur->b1 = teams[cur->player].members - 1;
                }
                if (cur->b1 >= teams[cur->player].members) {
                    cur->b1 = 0;
                }
                g_select_chosen[cur->player] = cur->b1;
            } else {
              if (game_mode == 13) {
                if (cur->b2 != 1 && match_leader_send()) {
                    cur->b2 = 1;
                    cur->b1 = p->on_floor;
                    g_select_chosen[cur->player] = cur->b1;
                }
            } else {
                cur->b2 = 1;
                cur->b1 = p->on_floor;
                g_select_chosen[cur->player] = cur->b1;
            }
            return;
          }
        } else if (game_mode == 13) {
            if (cur->b2 != 1 && match_leader_receive()) {
                cur->b2 = 1;
                cur->b1 = p->on_floor;
                g_select_chosen[cur->player] = cur->b1;
            }
        } else {
            if (cur->b2 == 0) {
                if (teams[cur->player].members != 1) {
                    p->on_floor = (int)(njRandom() * 3.0f * 6.0f) % 3;
                } else {
                    p->on_floor = 0;
                }
            }
            cur->b2 = 1;
            cur->b1 = p->on_floor;
            g_select_chosen[cur->player] = cur->b1;
        }
    }
}

/* the banner over a player's side: which of five it shows (0 pick your leader, 16 ..., 64 the
 * leader is chosen), each step once */
void leader_banner_task(TASK *t)
{
    LPANEL_WORK *lr;

    lr = t->work;
    switch (lr->b1) {
    case 0:
        if (!lr->player) {
            clip_stop(5, 0);
            clip_stop(6, 0);
            clip_stop(7, 0);
            clip_stop(8, 0);
            clip_stop(9, 0);
            clip_play(5, 1, 0);
        } else {
            clip_stop(34, 0);
            clip_stop(35, 0);
            clip_stop(36, 0);
            clip_stop(37, 0);
            clip_stop(38, 0);
            clip_play(34, 1, 0);
        }
        lr->b1++;
        break;
    case 1:
        break;
    case 16:
        if (!lr->player) {
            clip_stop(5, 0);
            clip_stop(6, 0);
            clip_stop(7, 0);
            clip_stop(8, 0);
            clip_stop(9, 0);
            clip_play(6, 1, 0);
        } else {
            clip_stop(34, 0);
            clip_stop(35, 0);
            clip_stop(36, 0);
            clip_stop(37, 0);
            clip_stop(38, 0);
            clip_play(35, 1, 0);
        }
        lr->b1++;
        break;
    case 17:
        break;
    case 32:
        if (!lr->player) {
            clip_stop(5, 0);
            clip_stop(6, 0);
            clip_stop(7, 0);
            clip_stop(8, 0);
            clip_stop(9, 0);
            clip_play(7, 1, 0);
        } else {
            clip_stop(34, 0);
            clip_stop(35, 0);
            clip_stop(36, 0);
            clip_stop(37, 0);
            clip_stop(38, 0);
            clip_play(36, 1, 0);
        }
        lr->b1++;
        break;
    case 33:
        break;
    case 48:
        if (!lr->player) {
            clip_stop(5, 0);
            clip_stop(6, 0);
            clip_stop(7, 0);
            clip_stop(8, 0);
            clip_stop(9, 0);
            clip_play(8, 1, 0);
        } else {
            clip_stop(34, 0);
            clip_stop(35, 0);
            clip_stop(36, 0);
            clip_stop(37, 0);
            clip_stop(38, 0);
            clip_play(37, 1, 0);
        }
        lr->b1++;
        break;
    case 49:
        break;
    case 64:
        if (!lr->player) {
            clip_stop(5, 0);
            clip_stop(6, 0);
            clip_stop(7, 0);
            clip_stop(8, 0);
            clip_stop(9, 0);
            clip_play(9, 1, 0);
        } else {
            clip_stop(34, 0);
            clip_stop(35, 0);
            clip_stop(36, 0);
            clip_stop(37, 0);
            clip_stop(38, 0);
            clip_play(38, 1, 0);
        }
        lr->b1++;
        break;
    case 65:
        break;
    default:
        break;
    }
}

/* the arrow under a player's side: which one it shows */
void leader_arrow_task(TASK *t)
{
    LPANEL_WORK *arrow;
    int side;
    int spr[2][3] = {{63, 64, 65}, {66, 67, 68}};

    arrow = t->work;
    side = arrow->player & 1;
    switch (arrow->b1) {
    case 0:
        break;
    case 16:
        clip_play(spr[side][0], 1, 0);
        arrow->b1 = 64;
        break;
    case 32:
        clip_play(spr[side][1], 1, 0);
        arrow->b1 = 64;
        break;
    case 48:
        clip_play(spr[side][2], 1, 0);
        arrow->b1 = 64;
        break;
    case 64:
        break;
    }
}

/* a team member's portrait on the leader select, its colour frame and number */
void leader_member_task(TASK *t)
{
    LMEMBER_WORK *mw;
    struct {
        char data[968];
        int count;
        void *ptr;
    } batch;
    int unused4;
    int col;

    batch.count = 0;
    batch.ptr = batch.data;
    mw = t->work;
    switch (mw->l20) {
    case 0:
        batch_add_quad(&batch.count, 0, 0, 0, 0.0f, 0, 208, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 1:
        batch_add_quad(&batch.count, 0, 0, 0, 0.0f, 152, 208, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 2:
        batch_add_quad(&batch.count, 0, 0, 0, 0.0f, 304, 208, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 3:
        batch_add_quad(&batch.count, 0, 0, 0, 0.0f, 456, 208, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 4:
        batch_add_quad(&batch.count, 0, 0, 0, 0.0f, 608, 208, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 5:
        batch_add_quad(&batch.count, 0, 0, 0, 0.0f, 760, 208, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    }
    switch (mw->l8) {
    case 0:
        batch_add_quad(&batch.count, 0, 0, 0, 0.0f, 0, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 1:
        batch_add_quad(&batch.count, 0, 0, 0, 0.0f, 152, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 2:
        batch_add_quad(&batch.count, 0, 0, 0, 0.0f, 304, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 3:
        batch_add_quad(&batch.count, 0, 0, 0, 0.0f, 456, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 4:
        batch_add_quad(&batch.count, 0, 0, 0, 0.0f, 608, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 5:
        batch_add_quad(&batch.count, 0, 0, 0, 0.0f, 760, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 6:
        if (mw->l12 != mw->l8) {
            mw->blink = 1;
        }
        if (mw->blink % 2) {
            batch_add_quad(&batch.count, 0, 0, 0, 0.0f, 0, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
        } else if (mw->player) {
            batch_add_quad(&batch.count, 0, 0, 0, 0.0f, 304, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
        } else {
            batch_add_quad(&batch.count, 0, 0, 0, 0.0f, 152, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
        }
        mw->blink++;
        break;
    }
    switch (mw->player) {
    case 0:
    case 2:
        batch_add_quad(&batch.count, mw->player * 3 + mw->slot + 1, 8, 8, 0.0f, 0, 0, 128, 128, 1.0f, 1.0f, 1, 0,
                   0, 128, 128, -1, -1, -1, -1);
        break;
    case 1:
    case 3:
        batch_add_quad(&batch.count, mw->player * 3 + mw->slot + 1, 8, 8, 0.0f, 0, 0, 128, 128, 1.0f, 1.0f, 0, 0,
                   0, 128, 128, -1, -1, -1, -1);
        break;
    }
    switch (mw->l16) {
    case 0:
        batch_add_quad(&batch.count, 0, 0, 0, 1.0f, 0, 512, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                   0x4CFFFFFF, 0x4CFFFFFF, 0x4CFFFFFF, 0x4CFFFFFF);
        batch_add_quad(&batch.count, 0, 43, 41, 2.0f, 272, 152, 56, 56, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 1:
        batch_add_quad(&batch.count, 0, 0, 0, 1.0f, 0, 512, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                   0x4CFFFFFF, 0x4CFFFFFF, 0x4CFFFFFF, 0x4CFFFFFF);
        batch_add_quad(&batch.count, 0, 42, 41, 2.0f, 336, 152, 64, 56, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 2:
        batch_add_quad(&batch.count, 0, 0, 0, 1.0f, 0, 512, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                   0x4CFFFFFF, 0x4CFFFFFF, 0x4CFFFFFF, 0x4CFFFFFF);
        batch_add_quad(&batch.count, 0, 43, 41, 2.0f, 408, 152, 64, 56, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    }
    switch (mw->l32) {
    case 0:
        col = mw->l28 << 24 | 0xFFFFFF;
        batch_add_quad(&batch.count, 0, 0, 0, 0.0f, 0, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, col, col,
                   col, col);
        mw->l28 -= 18;
        if (mw->l28 < 0) {
            mw->l28 = 255;
            mw->l32 = -1;
        }
        break;
    }
    clip_sprites_add(D_0035D838, batch.data, batch.count, mw->x, mw->y, mw->z);
    mw->l12 = mw->l8;
}

/* the lines from a player's chosen leader to the three member slots */
void leader_lines_task(TASK *t)
{
    LPANEL_WORK *line;
    struct {
        char data[968];
        int count;
        void *ptr;
    } batch;

    batch.count = 0;
    batch.ptr = batch.data;
    line = t->work;
    switch (line->player) {
    case 0:
        switch (line->b1) {
        case 0:
            batch_add_quad(&batch.count, 0, 0, 47, 0.0f, 528, 96, 168, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            break;
        case 1:
            batch_add_quad(&batch.count, 0, 0, 120, 0.0f, 528, 128, 120, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            break;
        case 2:
            batch_add_quad(&batch.count, 0, 0, 353, 0.0f, 528, 160, 176, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            break;
        case 3:
            batch_add_quad(&batch.count, 0, 0, 47, 0.0f, 576, 0, 168, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            batch_add_quad(&batch.count, 0, 0, 120, 0.0f, 544, 32, 120, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            batch_add_quad(&batch.count, 0, 0, 353, 0.0f, 528, 64, 176, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            break;
        case 4:
            batch_add_quad(&batch.count, 0, 0, 47, 0.0f, 576, 0, 168, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            batch_add_quad(&batch.count, 0, 0, 353, 0.0f, 528, 64, 176, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            break;
        case 5:
            batch_add_quad(&batch.count, 0, 0, 120, 0.0f, 544, 32, 120, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            break;
        }
        break;
    case 1:
        switch (line->b1) {
        case 0:
            batch_add_quad(&batch.count, 0, 472, 47, 0.0f, 704, 96, 168, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            break;
        case 1:
            batch_add_quad(&batch.count, 0, 520, 120, 0.0f, 656, 128, 120, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            break;
        case 2:
            batch_add_quad(&batch.count, 0, 464, 353, 0.0f, 712, 160, 176, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            break;
        case 3:
            batch_add_quad(&batch.count, 0, 472, 47, 0.0f, 752, 0, 168, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            batch_add_quad(&batch.count, 0, 520, 120, 0.0f, 672, 32, 120, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            batch_add_quad(&batch.count, 0, 464, 353, 0.0f, 712, 64, 176, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            break;
        case 4:
            batch_add_quad(&batch.count, 0, 472, 47, 0.0f, 752, 0, 168, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            batch_add_quad(&batch.count, 0, 464, 353, 0.0f, 712, 64, 176, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            break;
        case 5:
            batch_add_quad(&batch.count, 0, 520, 120, 0.0f, 672, 32, 120, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            break;
        }
        break;
    }
    clip_sprites_add(D_0035D838, batch.data, batch.count, line->x, line->y, line->z);
}

/* start the order select */
void order_select_start(TASK *t)
{
    players_give_records();
    g_order_select_step = 0;
    g_order_select_over = 0;
    task_start(order_select_play, "OrderDirector", 9, 4, 0);
    select_timers_default();
    object_set_function(order_select_wait, t);
}

void order_select_end_wait(TASK *t);

/* wait for the orders, then copy each team's picks into their fighting order */
void order_select_wait(TASK *t)
{
    int i;
    int j;

    if (g_order_select_over) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                teams[i].team[j].chr = teams[i].team[j].b4;
                teams[i].team[j].b2 = teams[i].team[j].color;
                teams[i].team[j].b3 = teams[i].team[j].color2;
            }
        }
        join_forbid();
        object_set_function(order_select_end_wait, t);
    }
}

void leader_select_free(void);

/* the order select's end: free the leader select's textures, then on to the next scene */
void order_select_end(TASK *t)
{
    g_scene_ending = 255;
    mode_reset();
    leader_select_free();
    if (g_debug_bits[0] & 0x100000) {
        object_set_function(order_debug_wait, t);
    } else {
        task_rewind(t);
    }
}

/* "OrderDirector": the background and frames, each side's order panel and cursor, then count
 * the time down until both orders are in */
void order_select_play(TASK *t)
{
    int i;
    int unused36;
    int n;
    TASK *nt2;
    TASK *nt;
    OCURSOR_WORK *cw;
    OFACE_WORK *ow;
    int unused12;
    int unused8;
    LPANEL_WORK *arrow;
    LPANEL_WORK *line;

    switch (g_order_select_step) {
    case 0:
        if (D_0092F35A == 1 || D_0092F35A == 3) {
            g_order_select_step = 3;
            break;
        }
        clip_play(90, 1, 0);
        g_order_select_step++;
    case 1:
        if (clip_is_over(90, 0)) {
            g_order_select_step++;
        } else {
            break;
        }
    case 2:
        switch (teams[0].members) {
        case 1:
            clip_play(10, 1, 0);
            clip_play(83, 1, 0);
            D_00415898 = 83;
            break;
        case 2:
            clip_play(11, 1, 0);
            clip_play(84, 1, 0);
            D_00415898 = 84;
            break;
        case 3:
            clip_play(12, 1, 0);
            clip_play(85, 1, 0);
            D_00415898 = 85;
            break;
        }
        switch (teams[1].members) {
        case 1:
            clip_play(39, 1, 0);
            clip_play(86, 1, 0);
            break;
        case 2:
            clip_play(40, 1, 0);
            clip_play(87, 1, 0);
            break;
        case 3:
            clip_play(41, 1, 0);
            clip_play(88, 1, 0);
            break;
        }
        g_order_select_step++;
    case 3:
        if (clip_is_over(D_00415898, 0)) {
            if (game_mode == 13) {
                texture_reads_forget_as2();
            }
            nt = task_start(order_panel_task, "", 10, 12, 0);
            ow = nt->work;
            ow->player = 0;
            ow->state = 0;
            ow->l4 = 0;
            D_00415C10[ow->player] = nt;
            nt = task_start(order_panel_task, "", 10, 12, 0);
            ow = nt->work;
            ow->player = 1;
            ow->state = 0;
            ow->l4 = 0;
            D_00415C10[ow->player] = nt;
            nt = task_start(order_cursor_task, "LR", 11, 5, 0);
            cw = nt->work;
            cw->player = 0;
            cw->b1 = 0;
            cw->b2 = 0;
            cw->b3 = 0;
            cw->b4 = 0;
            D_00415C18_2[cw->player] = nt;
            nt = task_start(order_cursor_task, "LR", 11, 5, 0);
            cw = nt->work;
            cw->player = 1;
            cw->b1 = 0;
            cw->b2 = 0;
            cw->b3 = 0;
            cw->b4 = 0;
            D_00415C18_2[cw->player] = nt;
            nt2 = D_00415C00[0];
            line = nt2->work;
            line->b1 = -1;
            nt2 = D_00415C00[1];
            line = nt2->work;
            line->b1 = -1;
            g_order_select_step++;
        }
        break;
    case 4:
        if (game_mode == 13) {
            g_order_time_full[1]--;
            if (g_order_time_full[1] < 0) {
                g_order_time_full[1] = 60;
                g_order_time_full[0]--;
            }
            if (g_order_time_full[0] < 0) {
                g_select_timer_on = 1;
                g_order_time_full[0] = 0;
            }
        }
        for (i = 0; i < 2; i++) {
            nt2 = D_00415C18_2[i];
            cw = nt2->work;
            nt2 = D_00415C08[i];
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
            nt = D_00415C10[i];
            ow = nt->work;
            if (ow->state == 50) {
                n++;
            }
        }
        if (n == 2) {
            g_order_select_step++;
        }
        break;
    case 5:
        if (D_0092F35A == 1 || D_0092F35A == 3) {
            g_select_time[1] = 60;
            g_select_time[0] = 0;
            g_order_select_step = 7;
            break;
        }
        for (i = 0; i < 2; i++) {
            nt = D_00415C10[i];
            ow = nt->work;
            ow->state = 64;
        }
        g_order_select_step++;
        break;
    case 6:
        n = 0;
        for (i = 0; i < 2; i++) {
            nt = D_00415C10[i];
            ow = nt->work;
            if (ow->state == 80) {
                n++;
            }
        }
        if (n == 2) {
            g_select_time[1] = 60;
            g_select_time[0] = 0;
            g_order_select_step++;
        }
        break;
    case 7:
        g_select_time[1]--;
        if (g_select_time[1] < 0) {
            g_select_time[1] = 60;
            g_select_time[0]--;
        }
        if (g_select_time[0] < 0) {
            g_select_timer_on = 1;
            g_select_time[0] = 0;
        }
        if ((unsigned short)g_select_timer_on) {
            g_order_select_step++;
        }
        break;
    case 8:
        music_fade_out();
        clip_play(62, 1, 0);
        g_order_select_step++;
    case 9:
        if (clip_is_over(62, 0)) {
            g_order_select_step++;
            njSetBackColor(0, 0, 0);
        } else {
            break;
        }
    case 10:
        g_order_select_over = 1;
        break;
    }
}

/* a player's order panel: each member's portrait comes up as the cursor passes it, then all
 * three in the chosen order */
void order_panel_task(TASK *t)
{
    int j;
    TASK *nt;
    OCURSOR_WORK *cw;
    LPANEL_WORK *lr;
    int unused160;
    int unused156;
    OFACE_WORK *ow;
    char ch = 0;
    unsigned char m;
    int unused144;
    int row;
    int spr;
    int k;
    int name_spr[2][3][3] = {
        {{28, 29, 30}, {22, 23, 24}, {25, 26, 27}}, {{57, 58, 59}, {51, 52, 53}, {54, 55, 56}}
    };
    int face_spr[2][3] = {{13, 15, 18}, {42, 44, 47}};
    int rows[3][3] = {{1, 1, 1}, {0, 2, 0}, {0, 1, 2}};

    ow = t->work;
    switch (ow->state) {
    case 0:
        nt = g_leader_portraits[ow->player];
        lr = nt->work;
        lr->b1 = 16;
        ow->state++;
    case 1:
        nt = D_00415C18_2[ow->player];
        cw = nt->work;
        if (cw->b1 >= 1) {
            ow->l4 = 0;
            m = teams[ow->player].order[0];
            ch = teams[ow->player].team[m].place;
            spr = face_spr[ow->player][teams[ow->player].members - 1];
            clip_play(spr, 1, 0);
            ow->spr = spr;
            if (ch & 0x80) {
                k = m;
                row = rows[teams[ow->player].members - 1][k];
                spr = name_spr[ow->player][row][0];
                clip_play(spr, 1, 0);
            }
            if (cw->b3) {
                ow->state = 48;
            } else {
                ow->state = 16;
            }
        }
        break;
    case 16:
        nt = g_leader_portraits[ow->player];
        lr = nt->work;
        lr->b1 = 32;
        ow->state++;
    case 17:
        nt = D_00415C18_2[ow->player];
        cw = nt->work;
        if (cw->b1 >= 2) {
            ow->l4 = 0;
            m = teams[ow->player].order[1];
            ch = teams[ow->player].team[m].place;
            spr = face_spr[ow->player][teams[ow->player].members - 1];
            clip_play(spr, 1, 0);
            ow->spr = spr;
            if (ch & 0x80) {
                k = m;
                row = rows[teams[ow->player].members - 1][k];
                spr = name_spr[ow->player][row][1];
                clip_play(spr, 1, 0);
            }
            if (cw->b3) {
                ow->state = 48;
            } else {
                ow->state = 32;
            }
        }
        break;
    case 32:
        nt = g_leader_portraits[ow->player];
        lr = nt->work;
        lr->b1 = 48;
        ow->state++;
    case 33:
        nt = D_00415C18_2[ow->player];
        cw = nt->work;
        if (cw->b1 >= 3) {
            ow->l4 = 0;
            m = teams[ow->player].order[2];
            ch = teams[ow->player].team[m].place;
            spr = face_spr[ow->player][teams[ow->player].members - 1];
            clip_play(spr, 1, 0);
            ow->spr = spr;
            if (ch & 0x80) {
                k = m;
                row = rows[teams[ow->player].members - 1][k];
                spr = name_spr[ow->player][row][2];
                clip_play(spr, 1, 0);
            }
            ow->state = 48;
        }
        break;
    case 48:
        nt = g_leader_portraits[ow->player];
        lr = nt->work;
        lr->b1 = 64;
        ow->state++;
    case 49:
        if (clip_is_over(ow->spr, 0)) {
            ow->state++;
        }
        break;
    case 50:
        break;
    case 64:
        spr = face_spr[ow->player][teams[ow->player].members - 1];
        clip_play(spr, 1, 0);
        ow->spr = spr;
        for (j = 0; j < teams[ow->player].members; j++) {
            m = teams[ow->player].order[j];
            ch = teams[ow->player].team[m].place;
            row = rows[teams[ow->player].members - 1][m];
            spr = name_spr[ow->player][row][j];
            clip_play(spr, 1, 0);
        }
        ow->state++;
    case 65:
        if (clip_is_over(ow->spr, 0)) {
            ow->state = 80;
        }
        break;
    case 80:
        break;
    }
}

/* a player's order: buttons A, B and C put the next member in the slot they stand for; the
 * random button picks one of the six orders; the computer orders at random */
void order_cursor_task(TASK *t)
{
    unsigned short in;
    OCURSOR_WORK *cw;
    int unused52;
    int flag = 0;
    unsigned short held;
    OCURSOR_WORK *o;
    unsigned short keys[3] = {0x200, 0x500, 0x700};
    unsigned short n;
    unsigned char slot;
    unsigned char map[3][3] = {{0, 0, 0}, {0, 0, 1}, {0, 1, 2}};
    unsigned char perms[6][3] = {{0, 1, 2}, {0, 2, 1}, {1, 0, 2}, {1, 2, 0}, {2, 0, 1}, {2, 1, 0}};
    int r;
    int i;

    cw = t->work;
    if (teams[cw->player].played_by == 1) {
        if (cw->b1 < teams[cw->player].members) {
            if (teams[cw->player].members == 1) {
                in = keys[2];
            } else {
                if (game_mode == 8) {
                    if (cw->player == g_practice_side) {
                        in = pad_read_b(cw->player, 1);
                        held = pad_read_b(cw->player, 1);
                    } else {
                        o = D_00415C18[cw->player ^ 1]->work;
                        if (o->b3) {
                            in = pad_read_b(cw->player ^ 1, 2);
                            held = pad_read_b(cw->player ^ 1, 1);
                        } else {
                            in = 0;
                            held = 0;
                        }
                    }
                } else {
                    in = pad_read_b(cw->player, 1);
                    held = pad_read_b(cw->player, 1);
                }
                if (held & 0x1000) {
                    flag = 128;
                }
                if ((held & 0x2000) && (in & 0x700) && !cw->b2) {
                    cw->b4 = (int)(njRandom() * 6.0f * 6.0f) % 6;
                    cw->b4 |= 0x80;
                }
                if (g_select_timer_on) {
                    in = keys[2];
                }
            }
            n = teams[cw->player].members - 1;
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
                teams[cw->player].order[cw->b1] = slot;
                teams[cw->player].team[slot].place = cw->b1 | flag;
                cw->b2 |= 1;
                sound_play(294, 0);
                cw->b1++;
                return;
            } else if ((in & 0x200) && !(cw->b2 & 2) && (keys[n] & 0x200)) {
                slot = map[n][1];
                teams[cw->player].order[cw->b1] = slot;
                teams[cw->player].team[slot].place = cw->b1 | flag;
                cw->b2 |= 2;
                sound_play(294, 0);
                cw->b1++;
                return;
            } else if ((in & 0x400) && !(cw->b2 & 4) && (keys[n] & 0x400)) {
                slot = map[n][2];
                teams[cw->player].order[cw->b1] = slot;
                teams[cw->player].team[slot].place = cw->b1 | flag;
                cw->b2 |= 4;
                sound_play(294, 0);
                cw->b1++;
                return;
            }
        }
        if (cw->b1 >= teams[cw->player].members) {
            if (teams[cw->player].members == 1) {
                teams[cw->player].order[0] = 0;
                teams[cw->player].order[1] = 1;
                teams[cw->player].order[2] = 2;
                teams[cw->player].team[0].place = 0;
                teams[cw->player].team[1].place = 1;
                teams[cw->player].team[2].place = 2;
            }
            if (game_mode == 13) {
                if (cw->b3 != 1 && match_order_send()) {
                    cw->b3 = 1;
                    cw->b1 = 3;
                }
            } else {
                cw->b3 = 1;
                cw->b1 = 3;
            }
        }
    } else if (game_mode == 13) {
        if (cw->b3 != 1 && match_order_receive()) {
            sound_play(294, 0);
            cw->b3 = 1;
            cw->b1 = 3;
        }
    } else {
        cw->b3 = 1;
        if (cw->b1 < teams[cw->player].members) {
            if (teams[cw->player].members != 1) {
                r = (int)(njRandom() * 6.0f * 6.0f) % 6;
            } else {
                r = 0;
            }
            for (i = 0; i < 3; i++) {
                teams[cw->player].order[i] = perms[r][i];
                teams[cw->player].team[perms[r][i]].place = i;
            }
            sound_play(294, 0);
        }
        cw->b1 = 3;
    }
}

/* add a quad to a draw batch */
void batch_add_quad(void *batch, unsigned short n, short x, short y, float z, unsigned short u, unsigned short v,
           short w, short h, float sx, float sy, unsigned short a4, unsigned short a5, unsigned char a6,
           unsigned short tw, unsigned short th, int c0, int c1, int c2, int c3)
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
    q->flags = a4 | a5 << 1;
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
void batch_add_turned_quad(void *batch, short n, short x, short y, float z, unsigned short u, unsigned short v, short w,
           short h, float sx, float sy, unsigned short a4, unsigned short a5, unsigned char a6,
           unsigned short tw, unsigned short th, int c0, int c1, int c2, int c3, short cx, short cy,
           short a76, short a80, short a84, short a88, int a92)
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
    q->flags = a4 | a5 << 1;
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

/* after the order select: wait for a button, then on (round_start) */
void order_debug_wait(TASK *t)
{
    int in;

    debug_stage_select();
    in = pad_read(0, 2);
    if (in & 0x100) {
        object_set_function(round_start, t);
    }
}

/* the colour a character gets: the one asked for, or when another player already has the same
 * character in that colour, the first colour of the character's list nobody uses */
unsigned char color_not_taken(unsigned char c, unsigned char want)
{
    int i;
    int j;
    int found = 0;
    char order[4][12] = {
        {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}, {4, 5, 6, 7, 8, 0, 1, 2, 3, 9, 10, 11},
        {8, 9, 10, 11, 0, 1, 2, 3, 4, 5, 6, 7}, {0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3}
    };
    unsigned char used[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    unsigned char b5;
    unsigned char b4;
    unsigned char row;
    unsigned char v;
    unsigned char ret;

    PORT_ONLY(if (c >= 41 && c < 48 && want < 12) want %= 6;)       /* the seven added ones have six colours: the rest is empty */
    ret = want;
    if (game_mode == 13) {
        return ret;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            b5 = teams[i].team[j].color;
            b4 = teams[i].team[j].b4;
#ifdef KOFXI_PORT                       /* 12 and up are the player's own colours, and 255 none yet: `used` has no place for them */
            if (b4 == c && b5 >= 12) {
                found |= b5 == want;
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
            if (!used[v]) {
                ret = v;
                break;
            }
        }
    }
    return ret;
}

/* the colour a button picks: A-D, plus 4 with start held, 8 with the other one */
unsigned char color_from_buttons(unsigned short in)
{
    int base = 0;
    int r = 0;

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
    } else if (in & 0x4000) {
        r = 12;
    } else if (in & 0x8000) {
        r = 13;
    }
    return r;
}
