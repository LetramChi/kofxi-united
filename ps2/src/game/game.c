/* game.c - a round being played: the game play and demo tasks, the HUD tasks (timer, bars,
 * READY, hit combo, KO), the fighters' and stage's files
 * From kofxi-atomiswave's src/game/game.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct TASK {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

void scene_number_set(short n);
void ranking_which(int a, int b);
void task_after_current_set(void (*func)(TASK *t));
void ranking_start(TASK *t);
void round_scene_next(TASK *t);
void njSetBackColor(unsigned int c0, unsigned int c1, unsigned int c2);
void scene_set_name(const char *name);
void object_set_function(void (*func)(TASK *t), TASK *t);
void round_files_reset(void);
int round_files_load(void);

void round_files_loading(TASK *t);
void round_setup(TASK *t);
void round_first_frame(TASK *t);

/* a member of a team (32 bytes) */
typedef struct {
    char b0;
    unsigned char chr;          /* 1: the character */
    char unk2[6];
    short life;                 /* 8: its life */
    short red_life;             /* 10: the life shown */
    short stun;                 /* 12 */
    short guard;                /* 14 */
    char unk16[8];
    char b24;                   /* 24 */
    char b25;                   /* 25 */
    char unk26[6];
} MEMBER;

/* a player's slot (504 bytes) */
typedef struct {
    char unk0[1];
    unsigned char on_floor;               /* 1: the member on the floor */
    char unk2[1];
    unsigned char b3;            /* 3: the member on the floor */
    char unk4[1];
    unsigned char members;       /* 5: members in the team */
    unsigned char won;           /* 6 */
    char hits;                   /* 7: hits in the combo */
    char b8;                     /* 8 */
    char unk9[1];
    unsigned char played_by;     /* 10: 1 for a human, 2 for the CPU */
    char unkB[1];
    int l12;                     /* 12 */
    char unk10[2];
    short script_flags;          /* 18 */
    unsigned short wins;        /* 20: rounds won */
    char unk16[18];
    unsigned char order[3];      /* 40: the team order */
    unsigned char won_how;      /* 43: the rounds it won in a row */
    char b44;                    /* 44 */
    char unk2D[11];
    int gauge[2];                /* 56: the two gauges' totals */
    char unk40[4];
    int score;                   /* 68 */
    int combo_bonus;             /* 72 */
    int score_total;             /* 76 */
    unsigned char b80;           /* 80 */
    char unk51[3];
    int l84[4];                  /* 84 */ /* +0x54 here */
    TASK *floor_task;            /* 84: the member on the floor's task */ /* +0x64 here */
    TASK *side_task;             /* 88 */ /* +0x68 here */
    TASK *controls[3];           /* 92 */ /* +0x6C here */
    TASK *tasks[3];              /* 104: the members' tasks */ /* +0x78 here */
    char unk84[12];
    int helper_controls[6];      /* 128 */ /* +0x90 here */
    int helpers[6];              /* 152 */ /* +0xA8 here */
    int l176[8];                 /* 176 */ /* +0xC0 here */
    char unkE0[32];
    int l208[8];                 /* 208 */ /* +0x100 here */
    char unk120[32];
    TASK *afterimages[3];        /* 240 */ /* +0x140 here */
    MEMBER team[3];              /* 252 */ /* +0x14C here */
    char unk1AC[150];
    char special_finishes;       /* 498 */ /* +0x242 here */
    char unk243[1];
    int l500;                    /* 500 */ /* +0x244 here */
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */

/* a fighter's work area, as far as this file reads it */
typedef struct {
    char unk0[4];
    float z;                    /* 4 */
    unsigned char b8;                 /* 8 */
    char unk9[131];
    unsigned char flips;                 /* 140 */
    char unk141[3];
    float scale_x;              /* 144 */
    float scale_y;              /* 148 */
    char unk152[4];
    char x156[64];              /* 156 */
    int id;                    /* 220 */
    char unk224[10];
    unsigned short chr;         /* 234: the character */
    short action;               /* 236 */
    char unk238[926];
    int flags0;                /* 1164 */
    int flags1;
    int flags2;
    int flags3;
    int flags4;                /* 1180: flags */
    char unk1184[4];
    char b1188;                 /* 1188 */
    char unk1189[75];
    unsigned char round_flags;           /* 1264 */
} FIGHTER;

typedef struct {
    unsigned char b0;           /* 0 */
    unsigned char b1;           /* 1 */
} SETTINGS;

TASK *task_start(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void tasks_clear(void);
void sounds_cut_all(void);
void stage_start(void);
void camera_center(void);
void draw_list_clear(void);
void stage_objects_clear(void);
void links_clear(void);
void round_pose_reset(void);
void stage_effects_clear(void);
void attribute_colors_reset(void);
void clips_reset(void);
void clip_sprites_depth(int a, int b, float x, float y);
void links_move(TASK *t);
void held_fighters_follow(TASK *t);
void fighters_shake(TASK *t);
void camera_frame(TASK *t);
void fighters_keep_in_stage(TASK *t);
void fighters_note_height(TASK *t);
void links_push(TASK *t);
void fighters_turn_marked(TASK *t);
void fighters_shake_end(TASK *t);
void debug_frame(TASK *t);
void automatic_actions_frame(TASK *t);
void fade_boxes_start(int a, TASK *t);
void depths_reset(void);
void fighter_task(TASK *t);
void side_flags_shift(TASK *t);
void fighter_next_action(TASK *t);
void script_fighter_frame(TASK *t);
TASK *afterimage_task_start(TASK *t, int attr);
void member_states_start(FIGHTER *f, int side);
void fighter_init(int attr, unsigned short ch, FIGHTER *f);
void movement_place(FIGHTER *f, short x, short y);
float depth_next(int attr, unsigned char b);
short character_misc_word(unsigned short ch);
void gauge_rates_load(int attr, unsigned short ch, FIGHTER *f, unsigned char side, unsigned char member);
int character_data(int ch);
void sprite_source_set(void *p, void *q, int n);
void helpers_start(TASK *t);
void team_kind_find(int side);

/* a point (12 bytes) */
typedef struct {
    float x;
    float y;
    float z;
} VEC;

/* four points and a count (52 bytes) */
typedef struct {
    VEC v[4];
    float f48[3];
    short w48;                  /* 48 */
} QUAD;

/* the same with two more counts (56 bytes) */
typedef struct {
    VEC v[4];
    short w48;                  /* 48 */
    short w50;                  /* 50 */
    char b52;                   /* 52 */
} QUADX;

/* the work area of the timer and of a life bar */
typedef struct {
    char unk0[8];
    int l8;                    /* 8: the side */
    int l12;                   /* 12 */
    char unk16[4];
    short w20;                  /* 20: x */
    short w22;                  /* 22: y */
    float f24;                  /* 24: z */
    char unk28[156];
    char b184;                  /* 184 */
    char unk185;
    char b186;                  /* 186 */
} BAR;

/* the work area of a power gauge's stock */
typedef struct {
    char b0;                    /* 0: the side */
    unsigned char b1;                    /* 1 */
    char b2;                    /* 2 */
    char b3;                    /* 3 */
    char unk4;
    unsigned char b5;           /* 5 */
    unsigned char b6;           /* 6 */
    unsigned char b7;           /* 7 */
    unsigned char b8;           /* 8 */
    char unk9[3];
    int l12;                   /* 12 */
    int l16;                   /* 16 */
} STOCK;

extern PLAYER teams[4];
extern unsigned char g_round_won_by;
extern short g_round_timer[5];           /* the round's clock */
extern SETTINGS g_game_settings_as2;
extern int g_debug_tool_flags;
extern unsigned char g_sides_out;
extern unsigned char g_continues_used[];
extern int g_round_flags;
extern char g_round_wait[2];
extern short g_cpu_time;
extern unsigned char g_cpu_stage_setting;
extern unsigned short scene;
extern char g_cpu_level_setting;
extern char g_story_step;
extern char g_stage_number_as2;
extern char D_003C0770[][2];
extern char D_00415C68;
extern char D_003C0730[][8];
extern short g_round_balance;
extern char D_009BCEC0;
extern short g_shake_x;
extern short g_shake_y;
extern void (*g_side_state_tasks[])(TASK *t);
extern unsigned char D_009BD9D8;
extern short D_003C0790[];
extern int g_round_places[][3];
extern char g_common_textures[];
extern VEC g_timer_places[4];
extern short D_009BC8DC;
extern QUADX g_stun_places[4];
extern QUAD g_life_bar_places[4][3];
extern QUAD g_gauge_places[4][2];
extern unsigned char g_fade_state;
void depths_clear(void);
void hud_timer_task(TASK *t);
void hud_ex_movie_task(TASK *t);
void hud_life_task(TASK *t);
void hud_frames_task(TASK *t);
void hud_gauges_task(TASK *t);
void round_opening_task(TASK *t);
void combo_counter_task(TASK *t);
void hud_signs_task(TASK *t);
void hud_wins_score_task(TASK *t);
void round_play(TASK *t);
void sides_go_on(TASK *t);
void stage_music(int a);
void cpu_game_label_draw(void);
int round_winner(void);
void sound_play(int a, int b);
void round_end_task(TASK *t);
void time_over_task(TASK *t);
void join_forbid(void);
void round_after_ko(TASK *t);
void round_win_pose(TASK *t);
FIGHTER *side_fighter(int side);
extern int g_round_end_wait;
void round_result_screen(TASK *t);
void round_free(TASK *t);
int team_members_left(int side);
unsigned char sides_by_cpu(void);
void stage_next(void);
void round_what_next(void);
extern unsigned char g_scene_ending;
void mode_reset(void);
void behind_stop(void);
void movies_free(void);
void reaction_files_free(void);
void rndpose_nothing1(void);
void stage_effects_reset(void);
void character_free(unsigned short n);
void free_and_clear(void *p);
extern char g_palette_file[];
extern char g_debug_palette[];
void member_files_free(MEMBER *m, char n);
void hud_files_free(void);
void file_list_clear(void);
void stage_free(void);
void common_textures_free(void);
void njReleaseTexture(void *tl);
extern char g_effect_textures[];
void file_list_free(void);
void logos_back_after_screen_as2(void);
void next_stage_picture_free(void);
void task_rewind(TASK *t);
extern unsigned char g_sides_playing_as2;
extern unsigned char g_sides_count;            /* players */
unsigned char team_kind(int side);
unsigned char character_theme(int side);
extern unsigned short D_003C07B0[];
void music_stop(void);
void music_play(int n);
int sprintf(char *s, const char *fmt, ...);
int gdFsGetDirInfo(char *name, void *dir);
extern int g_character_sizes[64];
void *syMalloc(int size);
void syMallocStat(unsigned int *a, unsigned int *b);
extern unsigned char g_character_slot[];
extern unsigned char g_character_helpers[][2][2];
void fixed_font_color(int a);
int fixed_font_print_scaled(int x, ...);
void syMemCopy(void *d, void *s, unsigned int n);
unsigned int syTmrDiffCount(unsigned int a, unsigned int b);
unsigned int syTmrCountToMicro(unsigned int c);
short file_list_load(void *p, int a);
extern char g_8C12F2B4[];
extern char g_8C12F2B8[];
void *unpack_lz(void *p);
typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;
void njSetTextureName(NJS_TEXNAME *t, void *addr, int n, unsigned int attr);
extern char D_003D0C60[];
extern char D_003D0A20[];
extern char D_003D0A30[];
void texture_queue_add(void *tl);
int textures_are_loaded(void);
void file_slots_clear(void);
void movie_add(void *p, int a, void *b, void *c, void *d, int e, int f);
unsigned short clip_mark(int a, int b);
void clip_play(int a, int b, int c);
void movies_clear(void);
void character_slots_clear(void);
void stage_of_round(void);
extern char g_character_effects_step;
void join_forbidden_by_mode(void);
short stage_load(void);
int hud_load(void);
int motions_load(void);
int attribute_palette_load(void);
int common_data_load(void);
int fighters_files_load(unsigned char *step);
int clip_is_over(int a, int b);

/* what gdFsGetDirInfo fills in */
typedef struct {
    int l0;
    int size;                  /* 4 */
    int l8;
    int l12;
} DIRINFO;

extern int g_round_frames;         /* the round's time */
extern int g_round_load_step;         /* the start task's step */
extern unsigned char sides_in_play;        /* the players a human plays */
extern int D_009BDA10_2;

/* the file's variables, in the order they have in RAM (8C35C128-8C35C138) */
int g_round_free_step;
void command_play_clear(void);

void sounds_cut_all_players(void);

extern unsigned char game_mode;       /* the mode */
extern char D_00415D20;
/* the timer's and the difficulty's settings */
typedef struct {
    unsigned char b0;
    unsigned char b1;           /* 1: the difficulty */
    unsigned char b2;           /* 2: the round's time */
} GAMESET;
extern GAMESET g_options_game;
/* what PRACTICE was set to */
typedef struct {
    char unk0[4];
    float f4;                   /* 4: a time shown, in seconds */
    unsigned char b8;           /* 8: shows it */
    unsigned char b9;           /* 9: how many tries there are, shown when not 0 */
    char unk10[26];
    int l36;                    /* 36: the try */
    char unk40[18];
    short w58;                  /* 58: the clock; -1 for none */
    short w60[4];               /* 60: each side's life */
    char unk68;
    unsigned char b69;          /* 69: the CPU's level */
    unsigned char b70;
} TRAINING;
extern TRAINING g_challenge;
extern int D_01DC0398;
extern signed char D_009BDA00;
extern int D_01DDE8D0;
extern unsigned char g_join_forbidden;
int network_level_difference(int side);
int network_match_kind(void);
void clip_sprites_depths_set(int a, int b, float x, float y);
void practice_cpu_apply(void);
void practice_gauges_apply(void);
void practice_life_apply(void);
void leader_voices_load(void);
void fighters_keep_in_stage(TASK *t);
extern unsigned char D_0092F35A;
extern unsigned char g_player_side;
void challenge_rival_team_pick(void);
void cpu_team_repeats_replace(void);
void practice_rival_team_pick(void);
void stage_load_random(void);
void practice_stage_random(void);
void practice_teams_change(int side);
unsigned char sides_that_won(void);
void debug_frame(TASK *t);
void challenge_frame(void);
void side_voice_read_poll(unsigned char c, int side);

unsigned short music_side_for_stage(void);

void character_tables_clear(void);

int challenge_end_check(TASK *t);

void pause_check(void);

/* starts the attract mode's demo game */
void demo_game_start(TASK *t)
{
    scene_number_set(258);
    ranking_which(0, 0);
    task_after_current_set(ranking_start);
    g_round_frames = 1200;
    njSetBackColor(0, 0, 0);
    g_round_free_step = 0;
    g_round_load_step = 0;
    scene_set_name("GAME PLAY DEMO");
    object_set_function(round_files_loading, t);
}

/* starts a game */
void round_start(TASK *t)
{
    scene_number_set(771);
    task_after_current_set(round_scene_next);
    g_round_frames = 0;
    g_round_free_step = 0;
    g_round_load_step = 0;
    njSetBackColor(0, 0, 0);
    scene_set_name("GAME PLAY");
    object_set_function(round_files_loading, t);
}

/* loads what the round needs, then goes on to the round */
extern int order_select_load(void);
extern int round_files_load_now(void);
extern void match_loaded_wait_start(void (*func)(TASK *t));
extern void round_setup(TASK *t);
extern unsigned char g_credits_hidden;
extern char D_00403618[];
void round_files_loading(TASK *t)
{
    if (order_select_load()) {
        switch (g_round_load_step) {
        case 0:
        case 1:
            round_files_reset();
            fixed_font_color(-1);
            fixed_font_print_scaled(14, 14, 15.5, 12, D_00403618);
            g_credits_hidden |= 2;
            g_round_load_step++;
            break;
        case 2:
            if (round_files_load_now()) {
                g_round_load_step++;
            }
            break;
        case 3:
            if ((sides_in_play & 3) == 3) {
                D_009BDA10_2++;
            }
            if (game_mode == 13) {
                match_loaded_wait_start(round_setup);
            } else {
                object_set_function(round_setup, t);
            }
            g_round_load_step = 0;
            break;
        }
    } else {
        switch (g_round_load_step) {
        case 0:
            round_files_reset();
            g_round_load_step++;
            break;
        case 1:
            if (round_files_load()) {
                g_round_load_step++;
            }
            break;
        case 2:
            if ((sides_in_play & 3) == 3) {
                D_009BDA10_2++;
            }
            if (game_mode == 13) {
                match_loaded_wait_start(round_setup);
            } else {
                object_set_function(round_setup, t);
            }
            g_round_load_step = 0;
            break;
        }
    }
}

/* sets up a match's first round: the slots, the tasks and the fighters */
/* sets up a match's first round: the slots, the tasks and the fighters */
#ifdef KOFXI_PORT
int training_life(int side);            /* port/src/training.c */
#endif
void round_setup(TASK *t)
{
    TASK *tk;
    FIGHTER *f;
    unsigned char *bw;
    int side = 0;
    int i;
    int j;
    int i2;
    int j2;
    int attr;
    unsigned short ch;
    short *sw;
    PLAYER *p;
    int lvl;
    int v;

    D_01DC0398 = 0;
    tasks_clear();
    sounds_cut_all();
    D_009BDA00 = 0;
    stage_start();
    camera_center();
    g_round_won_by = 3;
    g_round_timer[0] = 99;
    g_round_timer[3] = 0;
    g_round_timer[4] = 0;
    if (game_mode == 8) {
        D_01DDE8D0 = 0;
    }
    if (g_game_settings_as2.b0 == 1) {
        switch (g_options_game.b2) {
        case 0:
            g_round_timer[1] = g_round_timer[2] = 126;
            break;
        case 1:
            g_round_timer[1] = g_round_timer[2] = 108;
            break;
        default:
        case 2:
            g_round_timer[1] = g_round_timer[2] = 90;
            break;
        case 3:
            g_round_timer[1] = g_round_timer[2] = 72;
            break;
        case 4:
            g_round_timer[1] = g_round_timer[2] = 54;
            break;
        case 5:
            g_round_timer[1] = g_round_timer[2] = -1;
            break;
        }
    } else {
        switch (g_options_game.b2) {
        case 0:
            g_round_timer[1] = g_round_timer[2] = 134;
            break;
        case 1:
            g_round_timer[1] = g_round_timer[2] = 126;
            break;
        default:
        case 2:
            g_round_timer[1] = g_round_timer[2] = 108;
            break;
        case 3:
            g_round_timer[1] = g_round_timer[2] = 90;
            break;
        case 4:
            g_round_timer[1] = g_round_timer[2] = 72;
            break;
        case 5:
            g_round_timer[1] = g_round_timer[2] = -1;
            break;
        }
    }
    switch (game_mode) {
    case 8:
    case 14:
    case 6:
        g_round_timer[1] = g_round_timer[2] = -1;
        break;
    case 7:
        if (g_challenge.w58 == -1) {
            g_round_timer[0] = 99;
            g_round_timer[1] = g_round_timer[2] = -1;
        } else {
            g_round_timer[0] = g_challenge.w58;
            g_round_timer[1] = g_round_timer[2] = 90;
        }
        break;
    case 13:
        if (g_game_settings_as2.b0 == 1) {
            g_round_timer[1] = g_round_timer[2] = 90;
        } else {
            g_round_timer[1] = g_round_timer[2] = 108;
        }
        break;
    }
    if (!g_game_settings_as2.b1 && game_mode != 7 && teams[0].members != teams[1].members) {
        g_round_timer[1] = g_round_timer[2] = -1;
    }
    if (scene == 258) {
        g_round_timer[1] = g_round_timer[2] = 90;
    }
    draw_list_clear();
    stage_objects_clear();
    links_clear();
    round_pose_reset();
    stage_effects_clear();
    g_debug_tool_flags = 0;
    attribute_colors_reset();
    for (i = 0; i < 4; i++) {
        p = &teams[i];
        p->b80 &= 247;
        p->won = 85;
        p->b44 = 0;
        p->hits = 0;
        p->b8 = 0;
        p->l12 = 0;
        p->script_flags = 0;
        p->b3 = p->order[0];
        p->floor_task = 0;
        p->side_task = 0;
        p->combo_bonus = 0;
        p->l84[0] = 0;
        p->l84[1] = 0;
        p->l84[2] = 0;
        p->l84[3] = 0;
        if (g_sides_out & 1 << i) {
            p->score_total += g_continues_used[i];
        }
        p->score = p->score_total;
        for (j = 0; j < 3; j++) {
            p->controls[j] = 0;
            p->tasks[j] = 0;
            p->afterimages[j] = 0;
            p->team[j].b24 = 0;
            p->team[j].b25 = 0;
        }
        for (j = 0; j < 6; j++) {
            p->helper_controls[j] = 0;
            p->helpers[j] = 0;
        }
        for (j = 0; j < 16; j++) {
            p->l176[j] = 0;
            p->l208[j] = 0;
        }
        if (p->played_by == 1) {
            side = i;
        }
    }
    g_sides_out = 0;
    g_round_flags = 0;
    g_round_wait[0] = 0;
    g_round_wait[1] = 0;
    clips_reset();
    clip_sprites_depth(1, 5, 3.0f, 0.01f);
    clip_sprites_depths_set(6, 100, 15.0f, 0.01f);
    clip_sprites_depth(256, 300, 2.6f, 0.0001f);
    if (game_mode == 6 || game_mode == 14) {
        g_cpu_time = 0;
        g_cpu_stage_setting = 0;
        g_cpu_level_setting = 0;
    } else if (game_mode == 7) {
        g_cpu_time = 0;
        g_cpu_stage_setting = g_challenge.b69;
        g_cpu_level_setting = g_challenge.b70;
    } else {
        g_cpu_time = 0;
        g_cpu_stage_setting = g_options_game.b1;
        if (scene == 258) {
            g_cpu_stage_setting = 3;
            g_cpu_level_setting = 3;
        } else {
            v = D_003C0770[g_story_step][0] * g_continues_used[side];
            if (v <= D_003C0770[g_story_step][1]) {
                v = D_003C0770[g_story_step][1];
            }
            D_00415C68 = v;
            lvl = D_003C0730[g_cpu_stage_setting][g_stage_number_as2] + v;
            if (lvl < 0) {
                lvl = 0;
            }
            if (lvl > 7) {
                lvl = 7;
            }
            g_cpu_level_setting = lvl;
        }
    }
    g_round_balance = 0;
    D_009BCEC0 = 0;
    g_shake_x = 0;
    g_shake_y = 0;
    tk = task_start(links_move, " ", 36, 0, 0);
    tk = task_start(held_fighters_follow, " ", 36, 0, 0);
    tk = task_start(fighters_shake, " ", 36, 0, 0);
    tk = task_start(camera_frame, " ", 36, 0, 0);
    tk = task_start(fighters_keep_in_stage, " ", 36, 0, 0);
    tk = task_start(fighters_note_height, " ", 36, 0, 0);
    tk = task_start(links_push, " ", 36, 0, 0);
    tk = task_start(fighters_turn_marked, " ", 38, 0, 0);
    tk = task_start(fighters_shake_end, " ", 56, 0, 0);
    tk = task_start(debug_frame, " ", 56, 0, 0);
    tk = task_start(automatic_actions_frame, " ", 18, 0, 0);
    fade_boxes_start(1, t);
    for (i = 0; i < 4; i++) {
        teams[i].gauge[0] = 0;
        teams[i].gauge[1] = 0;
        for (j = 0; j < 3; j++) {
            if (teams[i].played_by == 2) {
                if (D_009BD9D8 & 1) {
                    teams[i].team[j].life = D_003C0790[g_stage_number_as2];
                } else {
                    teams[i].team[j].life = 112;
                }
            } else {
                teams[i].team[j].life = 112;
            }
            if (game_mode == 13 && network_level_difference(i) > 0) {
                teams[i].team[j].life = 56;
            }
            if (game_mode == 7) {
                teams[i].team[j].life = g_challenge.w60[i];
            }
            PORT_ONLY(if (teams[i].team[j].life > training_life(i)) teams[i].team[j].life = training_life(i);)
            teams[i].team[j].red_life = teams[i].team[j].life;
            teams[i].team[j].stun = 112;
            teams[i].team[j].guard = 112;
        }
    }
    depths_reset();
    for (i = 0; i < 2; i++) {
        tk = task_start(fighter_task, " ", i + 2, 2, 0);
        sw = tk->work;
        *sw = i;
        tk = task_start(side_flags_shift, "SIDE PAUSE", i + 6, 1, 0);
        bw = tk->work;
        *bw = 256 | (i & 3 | i << 2 & 12);
        tk = task_start(g_side_state_tasks[0], " ", i + 10, 36, 0);
        teams[i].side_task = tk;
        for (j = 0; j < teams[i].members; j++) {
            if (game_mode == 13) {
                attr = i & 3 | i << 2 & 12 | j << 4 & 48 | 256;
            } else if (teams[i].played_by == 1) {
                attr = i & 3 | i << 2 & 12 | j << 4 & 48 | 256;
            } else {
                attr = i & 3 | i << 2 & 12 | j << 4 & 48 | 512;
            }
            tk = task_start(fighter_next_action, " ", i + 14, 1548, 0);
            teams[i].controls[j] = tk;
            tk = task_start(script_fighter_frame, " ", i + 19, 1548, 0);
            teams[i].tasks[j] = tk;
            tk = afterimage_task_start(tk, attr);
            teams[i].afterimages[j] = tk;
        }
        teams[i].floor_task = teams[i].tasks[teams[i].b3];
    }
    for (i2 = 0; i2 < 2; i2++) {
        if (game_mode == 13) {
            v = network_level_difference(i2);
            if (v < -1) {
                teams[i2].gauge[1] = 224;
            }
            if (v < -3) {
                teams[i2].gauge[0] = 336;
            }
        }
        tk = teams[i2].side_task;
        f = tk->work;
        member_states_start(f, i2);
        for (j2 = 0; j2 < teams[i2].members; j2++) {
            if (game_mode == 13) {
                attr = i2 & 3 | i2 << 2 & 12 | j2 << 4 & 48 | 256;
            } else if (teams[i2].played_by == 1) {
                attr = i2 & 3 | i2 << 2 & 12 | j2 << 4 & 48 | 256;
            } else {
                attr = i2 & 3 | i2 << 2 & 12 | j2 << 4 & 48 | 512;
            }
            ch = teams[i2].team[j2].chr;
            tk = teams[i2].controls[j2];
            f = tk->work;
            f->id = attr;
            f->chr = ch;
            f->action = 0;
            f->flags0 = 0;
            f->flags1 = 0;
            f->flags2 = 0;
            f->flags3 = 0;
            f->flags4 = 0;
            tk = teams[i2].tasks[j2];
            f = tk->work;
            fighter_init(attr, ch, f);
            movement_place(f, g_round_places[i2][j2], 672);
            f->b8 = 0;
            f->z = depth_next(f->id, f->b8);
            f->scale_x = 2.0f;
            f->scale_y = 2.0f;
            f->flags4 = f->flags4 | 256;
            f->b1188 = character_misc_word(f->chr) >> 8;
            gauge_rates_load(attr, ch, f, i2, j2);
            f->flips = 60;
            if (i2 == 0) {
                f->flips |= 2;
            }
            sprite_source_set(f->x156, g_common_textures, character_data(teams[i2].team[j2].chr));
            helpers_start(tk);
        }
        tk = teams[i2].floor_task;
        f = tk->work;
        f->flips &= 3;
        team_kind_find(i2);
    }
    if (game_mode == 8) {
        practice_cpu_apply();
        practice_gauges_apply();
        practice_life_apply();
        g_join_forbidden = 0;
    }
    if (game_mode == 4 || game_mode == 5) {
        leader_voices_load();
    }
    object_set_function(round_first_frame, t);
}

/* the same for the rounds after it */
/* the same for the rounds after it */
void round_restart(TASK *t)
{
    TASK *tk;
    FIGHTER *f;
    unsigned char *bw;
    int side = 0;
    int i;
    int j;
    int i2;
    int j2;
    int attr;
    unsigned short ch;
    short *sw;
    unsigned char w;
    PLAYER *p;
    int lvl;
    unsigned char m;
    int v;

    D_01DC0398 = 0;
    tasks_clear();
    sounds_cut_all();
    if (D_0092F35A == 3) {
        g_stage_number_as2++;
        if (g_stage_number_as2 > 64) {
            g_stage_number_as2 = 64;
        }
        D_009BDA10_2++;
        if (D_009BDA10_2 > 999) {
            D_009BDA10_2 = 999;
        }
        w = (sides_by_cpu() & 1) != 0;
        if (game_mode == 7) {
            teams[g_player_side].wins++;
            challenge_rival_team_pick();
        } else {
            teams[w].wins = D_009BDA10_2;
            cpu_team_repeats_replace();
            practice_rival_team_pick();
        }
        stage_load_random();
        join_forbidden_by_mode();
    }
    if (game_mode == 8) {
        D_01DDE8D0 = 0;
        practice_stage_random();
        practice_teams_change(sides_that_won());
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                teams[i].team[j].life = 112;
            }
        }
    }
    stage_start();
    camera_center();
    g_round_won_by = 3;
    g_round_timer[0] = 99;
    g_round_timer[3] = 0;
    g_round_timer[4] = 0;
    if (g_game_settings_as2.b0 == 1) {
        switch (g_options_game.b2) {
        case 0:
            g_round_timer[1] = g_round_timer[2] = 126;
            break;
        case 1:
            g_round_timer[1] = g_round_timer[2] = 108;
            break;
        default:
        case 2:
            g_round_timer[1] = g_round_timer[2] = 90;
            break;
        case 3:
            g_round_timer[1] = g_round_timer[2] = 72;
            break;
        case 4:
            g_round_timer[1] = g_round_timer[2] = 54;
            break;
        case 5:
            g_round_timer[1] = g_round_timer[2] = -1;
            break;
        }
    } else {
        switch (g_options_game.b2) {
        case 0:
            g_round_timer[1] = g_round_timer[2] = 134;
            break;
        case 1:
            g_round_timer[1] = g_round_timer[2] = 126;
            break;
        default:
        case 2:
            g_round_timer[1] = g_round_timer[2] = 108;
            break;
        case 3:
            g_round_timer[1] = g_round_timer[2] = 90;
            break;
        case 4:
            g_round_timer[1] = g_round_timer[2] = 72;
            break;
        case 5:
            g_round_timer[1] = g_round_timer[2] = -1;
            break;
        }
    }
    switch (game_mode) {
    case 8:
    case 14:
    case 6:
        g_round_timer[1] = g_round_timer[2] = -1;
        break;
    case 7:
        if (g_challenge.w58 == -1) {
            g_round_timer[0] = 99;
            g_round_timer[1] = g_round_timer[2] = -1;
        } else {
            g_round_timer[0] = g_challenge.w58;
            g_round_timer[1] = g_round_timer[2] = 90;
        }
        break;
    case 13:
        if (g_game_settings_as2.b0 == 1) {
            g_round_timer[1] = g_round_timer[2] = 90;
        } else {
            g_round_timer[1] = g_round_timer[2] = 108;
        }
        break;
    }
    if (D_009BDA00 == -1 && g_round_timer[1] >= 0) {
        g_round_timer[0] = 50;
    }
    if (!g_game_settings_as2.b1 && game_mode != 7 && teams[0].members != teams[1].members) {
        g_round_timer[1] = g_round_timer[2] = -1;
    }
    draw_list_clear();
    stage_objects_clear();
    links_clear();
    round_pose_reset();
    stage_effects_clear();
    g_debug_tool_flags = 0;
    attribute_colors_reset();
    for (j = 0; j < 4; j++) {
        p = &teams[j];
        p->b80 &= 247;
        p->won = 85;
        p->hits = 0;
        p->b8 = 0;
        p->l12 = 0;
        p->script_flags = 0;
        if (D_0092F35A == 2) {
            m = p->order[0];
            if (D_009BDA00 != -1) {
                if (p->team[m].life >= 0) {
                    p->team[m].life += 28;
                    if (p->team[m].life > 112) {
                        p->team[m].life = 112;
                    }
                } else {
                    p->order[0] = p->order[1];
                    p->order[1] = p->order[2];
                    p->order[2] = m;
                    m = p->order[0];
                }
            } else {
                m = p->order[0];
                p->team[m].life = 56;
            }
        } else if (D_0092F35A == 1) {
            m = p->order[0];
            if (D_009BDA00 != -1) {
                p->team[m].life = 112;
            } else {
                p->team[m].life = 56;
            }
        } else if (D_0092F35A == 3) {
            m = p->order[0];
            if (sides_in_play & 1 << j) {
                switch (p->won_how) {
                case 0:
                    p->team[m].life += 14;
                    break;
                case 1:
                    p->team[m].life += 28;
                    break;
                case 2:
                    p->team[m].life += 56;
                    break;
                case 3:
                    p->team[m].life += 74;
                    break;
                }
                if (p->team[m].life > 112) {
                    p->team[m].life = 112;
                }
            } else {
                p->team[m].life = 112;
            }
        } else {
            m = p->order[0];
        }
        p->b3 = m;
        p->floor_task = 0;
        p->side_task = 0;
        for (i = 0; i < 3; i++) {
            p->controls[i] = 0;
            p->tasks[i] = 0;
            p->afterimages[i] = 0;
            p->team[i].b24 = 0;
            p->team[i].b25 = 0;
        }
        for (i = 0; i < 6; i++) {
            p->helper_controls[i] = 0;
            p->helpers[i] = 0;
        }
        for (i = 0; i < 16; i++) {
            p->l176[i] = 0;
            p->l208[i] = 0;
        }
        if (p->played_by == 1) {
            side = j;
        }
    }
    join_forbidden_by_mode();
    g_sides_out = 0;
    g_round_flags = 0;
    g_round_wait[0] = 0;
    g_round_wait[1] = 0;
    clips_reset();
    clip_sprites_depth(1, 5, 3.0f, 0.01f);
    clip_sprites_depth(6, 100, 15.0f, 0.01f);
    clip_sprites_depth(256, 300, 2.6f, 0.0001f);
    if (game_mode == 6 || game_mode == 14) {
        g_cpu_time = 0;
        if (g_stage_number_as2 >= 64) {
            g_cpu_stage_setting = 7;
            g_cpu_level_setting = 7;
        } else {
            g_cpu_stage_setting = g_stage_number_as2 / 8;
            g_cpu_level_setting = g_stage_number_as2 % 8;
        }
    } else if (game_mode == 7) {
        g_cpu_time = 0;
        g_cpu_stage_setting = g_challenge.b69;
        g_cpu_level_setting = g_challenge.b70;
    } else {
        g_cpu_time = 0;
        g_cpu_stage_setting = g_options_game.b1;
        if (scene == 258) {
            g_cpu_level_setting = 3;
        } else {
            v = D_003C0770[g_story_step][0] * g_continues_used[side];
            if (v <= D_003C0770[g_story_step][1]) {
                v = D_003C0770[g_story_step][1];
            }
            D_00415C68 = v;
            lvl = D_003C0730[g_cpu_stage_setting][g_stage_number_as2] + v;
            if (lvl < 0) {
                lvl = 0;
            }
            if (lvl > 7) {
                lvl = 7;
            }
            g_cpu_level_setting = lvl;
        }
    }
    g_round_balance = 0;
    D_009BCEC0 = 0;
    g_shake_x = 0;
    g_shake_y = 0;
    tk = task_start(links_move, " ", 36, 0, 0);
    tk = task_start(held_fighters_follow, " ", 36, 0, 0);
    tk = task_start(fighters_shake, " ", 36, 0, 0);
    tk = task_start(camera_frame, " ", 36, 0, 0);
    tk = task_start(fighters_keep_in_stage, " ", 36, 0, 0);
    tk = task_start(fighters_note_height, " ", 36, 0, 0);
    tk = task_start(links_push, " ", 36, 0, 0);
    tk = task_start(fighters_turn_marked, " ", 38, 0, 0);
    tk = task_start(fighters_shake_end, " ", 56, 0, 0);
    tk = task_start(debug_frame, " ", 56, 0, 0);
    tk = task_start(automatic_actions_frame, " ", 18, 0, 0);
    fade_boxes_start(1, t);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            teams[i].team[j].red_life = teams[i].team[j].life;
            teams[i].team[j].stun = 112;
            teams[i].team[j].guard = 112;
        }
    }
    depths_reset();
    for (j = 0; j < 2; j++) {
        tk = task_start(fighter_task, " ", j + 2, 2, 0);
        sw = tk->work;
        *sw = j;
        tk = task_start(side_flags_shift, "SIDE PAUSE", j + 6, 1, 0);
        bw = tk->work;
        *bw = 256 | (j & 3 | j << 2 & 12);
        tk = task_start(g_side_state_tasks[0], " ", j + 10, 36, 0);
        teams[j].side_task = tk;
        for (i = 0; i < teams[j].members; i++) {
            if (game_mode == 13) {
                attr = j & 3 | j << 2 & 12 | i << 4 & 48 | 256;
            } else if (teams[j].played_by == 1) {
                attr = j & 3 | j << 2 & 12 | i << 4 & 48 | 256;
            } else {
                attr = j & 3 | j << 2 & 12 | i << 4 & 48 | 512;
            }
            tk = task_start(fighter_next_action, " ", j + 14, 1548, 0);
            teams[j].controls[i] = tk;
            tk = task_start(script_fighter_frame, " ", j + 19, 1548, 0);
            teams[j].tasks[i] = tk;
            tk = afterimage_task_start(tk, attr);
            teams[j].afterimages[i] = tk;
        }
        teams[j].floor_task = teams[j].tasks[teams[j].b3];
    }
    for (i2 = 0; i2 < 2; i2++) {
        tk = teams[i2].side_task;
        f = tk->work;
        member_states_start(f, i2);
        for (j2 = 0; j2 < teams[i2].members; j2++) {
            if (game_mode == 13) {
                attr = i2 & 3 | i2 << 2 & 12 | j2 << 4 & 48 | 256;
            } else if (teams[i2].played_by == 1) {
                attr = i2 & 3 | i2 << 2 & 12 | j2 << 4 & 48 | 256;
            } else {
                attr = i2 & 3 | i2 << 2 & 12 | j2 << 4 & 48 | 512;
            }
            ch = teams[i2].team[j2].chr;
            tk = teams[i2].controls[j2];
            f = tk->work;
            f->id = attr;
            f->chr = ch;
            f->action = 0;
            f->flags0 = 0;
            f->flags1 = 0;
            f->flags2 = 0;
            f->flags3 = 0;
            f->flags4 = 0;
            tk = teams[i2].tasks[j2];
            f = tk->work;
            fighter_init(attr, ch, f);
            movement_place(f, g_round_places[i2][j2], 672);
            f->b8 = 0;
            f->z = depth_next(f->id, f->b8);
            f->scale_x = 2.0f;
            f->scale_y = 2.0f;
            f->flags4 = f->flags4 | 256;
            f->b1188 = character_misc_word(f->chr) >> 8;
            gauge_rates_load(attr, ch, f, i2, j2);
            f->flips = 60;
            if (i2 == 0) {
                f->flips |= 2;
            }
            sprite_source_set(f->x156, g_common_textures, character_data(teams[i2].team[j2].chr));
            helpers_start(tk);
        }
        tk = teams[i2].floor_task;
        f = tk->work;
        f->flips &= 3;
        team_kind_find(i2);
    }
    if (game_mode == 8) {
        practice_cpu_apply();
        practice_gauges_apply();
        practice_life_apply();
        g_join_forbidden = 0;
    }
    if (game_mode == 4 || game_mode == 5) {
        leader_voices_load();
    }
    object_set_function(round_first_frame, t);
}

/* the first frame of a round: clears the shadows' and lights' points and makes the HUD */
void round_first_frame(TASK *t)
{
    TASK *tk;
    int u36;
    char *rw;
    BAR *w;
    char *hw;
    STOCK *gw;
    int *pw;
    int *iw;
    int i;
    int j;
    int k;

    depths_clear();
    if (g_round_flags & 2) {
        for (i = 0; i < 4; i++) {
            g_timer_places[i].x = 0.0f;
            g_timer_places[i].y = 0.0f;
            g_timer_places[i].z = 0.0f;
        }
        D_009BC8DC = 0;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                g_stun_places[i].v[j].x = 0.0f;
                g_stun_places[i].v[j].y = 0.0f;
                g_stun_places[i].v[j].z = 0.0f;
            }
            g_stun_places[i].w48 = 0;
            g_stun_places[i].w50 = 0;
            g_stun_places[i].b52 = 0;
            for (j = 0; j < 3; j++) {
                for (k = 0; k < 4; k++) {
                    g_life_bar_places[i][j].v[k].x = 0.0f;
                    g_life_bar_places[i][j].v[k].y = 0.0f;
                    g_life_bar_places[i][j].v[k].z = 0.0f;
                }
                g_life_bar_places[i][j].w48 = 0;
            }
            for (j = 0; j < 2; j++) {
                for (k = 0; k < 4; k++) {
                    g_gauge_places[i][j].v[k].x = 0.0f;
                    g_gauge_places[i][j].v[k].y = 0.0f;
                    g_gauge_places[i][j].v[k].z = 0.0f;
                }
                g_gauge_places[i][j].w48 = 0;
            }
        }
        tk = task_start(hud_timer_task, "TIMER", 66, 188, 0);
        w = tk->work;
        w->l8 = 0;
        w->w20 = 256;
        w->w22 = -128;
        w->f24 = 14.0f;
        w->l12 = -1;
        w->b184 = 0;
        w->b186 = 0;
        tk = task_start(hud_ex_movie_task, "HPBAR", 57, 188, 0);
        w = tk->work;
        w->l8 = 0;
        w->w20 = -296;
        w->w22 = 16;
        w->f24 = 14.95f;
        w->l12 = -1;
        w->b184 = 0;
        tk = task_start(hud_life_task, "POWBAR", 66, 4, 0);
        pw = tk->work;
        *pw = 0;
        tk = task_start(hud_ex_movie_task, "HPBAR", 57, 188, 0);
        w = tk->work;
        w->l8 = 1;
        w->w20 = 640;
        w->w22 = 16;
        w->f24 = 14.95f;
        w->l12 = -1;
        w->b184 = 0;
        tk = task_start(hud_life_task, "POWBAR", 66, 4, 0);
        pw = tk->work;
        *pw = 1;
        tk = task_start(hud_frames_task, "POWBAR", 57, 20, 0);
        gw = tk->work;
        gw->b5 = 255;
        gw->b6 = 255;
        gw->b7 = 255;
        gw->b8 = 255;
        gw->l12 = 0;
        gw->b0 = 0;
        gw->l16 = 0;
        gw->b1 = 0;
        gw->b2 = 1;
        gw->b3 = 0;
        tk = task_start(hud_frames_task, "POWBAR", 57, 20, 0);
        gw = tk->work;
        gw->b5 = 255;
        gw->b6 = 255;
        gw->b7 = 255;
        gw->b8 = 255;
        gw->l12 = 0;
        gw->b0 = 1;
        gw->l16 = 0;
        gw->b1 = 0;
        gw->b2 = 1;
        gw->b3 = 0;
        tk = task_start(hud_gauges_task, "POWBAR", 66, 4, 0);
        pw = tk->work;
        *pw = 0;
        tk = task_start(hud_gauges_task, "POWBAR", 66, 4, 0);
        pw = tk->work;
        *pw = 1;
        tk = task_start(round_opening_task, "READY", 57, 3, 0);
        rw = tk->work;
        rw[0] = 0;
        rw[1] = 0;
        sounds_cut_all_players();
        tk = task_start(combo_counter_task, "HitCombo", 57, 3, 0);
        hw = tk->work;
        hw[0] = 0;
        hw[1] = 64;
        tk = task_start(combo_counter_task, "HitCombo", 57, 3, 0);
        hw = tk->work;
        hw[0] = 1;
        hw[1] = 64;
        tk = task_start(hud_signs_task, "1P TELOP", 57, 3, 0);
        rw = tk->work;
        rw[0] = 0;
        rw[1] = 0;
        tk = task_start(hud_signs_task, "2P TELOP", 57, 3, 0);
        rw = tk->work;
        rw[0] = 1;
        rw[1] = 0;
        tk = task_start(hud_wins_score_task, "1P INFO", 66, 4, 0);
        iw = tk->work;
        *iw = 0;
        tk = task_start(hud_wins_score_task, "2P INFO", 66, 4, 0);
        iw = tk->work;
        *iw = 1;
        object_set_function(round_play, t);
    }
    sides_go_on(t);
    if (g_fade_state & 1) {
        if (!(g_round_flags & 1)) {
            stage_music(1);
        }
        g_round_flags |= 1;
        g_fade_state |= 2;
    }
}

/* the round being fought: ends it on a KO or when the time runs out */
void round_play(TASK *t)
{
    short u70;
    unsigned short s;
    int u60[2];
    TASK *tk;
    int u52;
    char *kw;
    int u8[10];
    int a = -1;
    int b = -1;

    pause_check();
    cpu_game_label_draw();
    depths_clear();
    sides_go_on(t);
    challenge_frame();
    if (g_round_flags & 128) {
        g_round_flags |= 256;
    } else if (g_round_flags & 0x40000) {
        g_round_flags |= 0x10000;
        sound_play(295, 0);
    }
    if (g_round_flags & 256) {
        tk = task_start(round_end_task, "KO", 57, 3, 0);
        kw = tk->work;
        kw[1] = 0;
    } else if (g_round_flags & 0x10000) {
        tk = task_start(time_over_task, "TimeOver", 57, 3, 0);
        kw = tk->work;
        kw[1] = 0;
    }
    s = scene;
    if (s == 258) {
        if (--g_round_frames <= 0) {
            join_forbid();
            object_set_function(round_after_ko, t);
            return;
        }
    }
    if (g_round_flags & 0x10100) {
        join_forbid();
        g_round_won_by = 3;
        switch (round_winner()) {
        case 0:
            teams[0].won = 1;
            teams[1].won = 0;
            g_round_won_by = 0;
            if (game_mode != 8) {
                D_00415D20 = 1;
                side_voice_read_poll(teams[0].team[teams[0].b3].chr, 0);
            }
            break;
        case 1:
            teams[0].won = 0;
            teams[1].won = 1;
            g_round_won_by = 1;
            if (game_mode != 8) {
                D_00415D20 = 1;
                side_voice_read_poll(teams[1].team[teams[1].b3].chr, 1);
            }
            break;
        default:
            teams[0].won = 0;
            teams[1].won = 0;
            g_round_won_by = 2;
            break;
        }
        g_round_end_wait = 900;
        object_set_function(round_after_ko, t);
        return;
    }
    return;
}

/* after the KO: the winner's pose */
void round_after_ko(TASK *t)
{
    int u16;
    unsigned short s;
    short u12;
    int u4[2];
    FIGHTER *f;

    cpu_game_label_draw();
    depths_clear();
    sides_go_on(t);
    s = scene;
    if (s == 258) {
        if (--g_round_frames <= 0) {
            object_set_function(round_win_pose, t);
            return;
        }
    }
    if (g_round_flags & 512) {
        if (g_round_flags & 0x10000) {
            teams[0].team[teams[0].b3].b24 = 5;
            teams[1].team[teams[1].b3].b24 = 5;
        } else {
            switch (g_round_won_by) {
            case 0:
                teams[0].team[teams[0].b3].b24 = 1;
                f = side_fighter(1);
                if (f) {
                    f->flips &= 3;
                    f->flips |= 60;
                }
                break;
            case 1:
                teams[1].team[teams[1].b3].b24 = 1;
                f = side_fighter(0);
                if (f) {
                    f->flips &= 3;
                    f->flips |= 60;
                }
                break;
            case 2:
            case 3:
            default:
                teams[0].team[teams[0].b3].b24 = 5;
                teams[1].team[teams[1].b3].b24 = 5;
                break;
            }
        }
    }
    g_round_end_wait--;
    if (g_round_flags & 24 || g_round_end_wait <= 0) {
        g_round_end_wait = 900;
        command_play_clear();
        object_set_function(round_win_pose, t);
    }
}

/* the winner's pose: waits for it to end */
void round_win_pose(TASK *t)
{
    short u6;
    unsigned short s;
    int u0;

    depths_clear();
    sides_go_on(t);
    cpu_game_label_draw();
    s = scene;
    if (s == 258) {
        if (--g_round_frames <= 0) {
            fade_boxes_start(0, t);
            g_fade_state = 0;
            g_round_end_wait = 300;
            object_set_function(round_result_screen, t);
            return;
        }
    }
    g_round_end_wait--;
    if (g_round_flags & 64 || g_round_end_wait <= 0 || game_mode == 8) {
        if (game_mode == 7 && challenge_end_check(t)) {
            return;
        }
        fade_boxes_start(0, t);
        g_fade_state = 0;
        g_round_end_wait = 300;
        object_set_function(round_result_screen, t);
        return;
    }
    return;
}

/* the round is over: counts it for each player */
extern unsigned char D_0092F35A;
extern unsigned char D_0092F35D;
extern short D_009BDA68;
extern signed char D_009BDA00;
extern void njSetBackColor_as2(int r, int g, int b);
extern void round_restart_next_frame(TASK *t);
extern void round_restart(TASK *t);
extern void victory_bonus_count(PLAYER *p);
extern void challenge_characters_unlock(int side);
extern void gallery_unlock_by_win(void);
void round_result_screen(TASK *t)
{
    int i;
    int n;
    unsigned char b;

    depths_clear();
    sides_go_on(t);
    if (game_mode != 7) {
        cpu_game_label_draw();
    }
    g_round_end_wait--;
    if (!(g_fade_state & 1) && g_round_end_wait > 0) {
        return;
    }
    njSetBackColor_as2(0, 0, 0);
    for (i = 0; i < 4; i++) {
        teams[i].score_total = teams[i].score;
        if ((sides_in_play & 3) != 3) {
            teams[i].l500 += D_009BDA68;
            teams[i].special_finishes++;
        }
        if (teams[i].members != team_members_left((unsigned char)i)) {
            teams[i].special_finishes = 0;
        }
    }
    if (game_mode == 8) {
        fixed_font_color(-1);
        fixed_font_print_scaled(14, 14, 15.5, 12, D_00403618);
        object_set_function(round_restart_next_frame, t);
        return;
    }
    n = D_0092F35A;
    if (n) {
        if (n == 2) {
            switch (g_round_won_by) {
            case 0:
                victory_bonus_count(&teams[0]);
                break;
            case 1:
                victory_bonus_count(&teams[1]);
                break;
            }
            for (i = 0; i < 2; i++) {
                if (teams[i].won == 0) {
                    teams[i].team[teams[i].b3].life = -1;
                }
            }
            n = 0;
            for (i = 0; i < 2; i++) {
                if (team_members_left((unsigned char)i) == 0) {
                    n += i + 1;
                }
            }
            switch (n) {
            case 0:
            D_009BDA00++;
            object_set_function(round_restart, t);
            return;
            case 1:
            teams[0].won = 0;
            teams[1].won = 1;
            g_round_won_by = 1;
            break;
            case 2:
            teams[0].won = 1;
            teams[1].won = 0;
            g_round_won_by = 0;
            break;
            case 3:
            if (D_009BDA00 != -1) {
                teams[0].team[teams[0].b3].life = 0;
                teams[1].team[teams[1].b3].life = 0;
                D_009BDA00 = -1;
            object_set_function(round_restart, t);
            return;
            }
            teams[0].won = 0;
            teams[1].won = 0;
            g_round_won_by = 3;
            break;
            }
        } else if (n == 1) {
            switch (g_round_won_by) {
            case 0:
                ((unsigned char *)&teams[0])[0x2C]++;
                victory_bonus_count(&teams[0]);
                break;
            case 1:
                ((unsigned char *)&teams[1])[0x2C]++;
                victory_bonus_count(&teams[1]);
                break;
            case 2:
            case 3:
                ((unsigned char *)&teams[0])[0x2C]++;
                ((unsigned char *)&teams[1])[0x2C]++;
                break;
            }
            n = 0;
            for (i = 0; i < 2; i++) {
                if (((unsigned char *)&teams[i])[0x2C] > D_0092F35D) {
                    n += i + 1;
                }
            }
            if (n == 3) {
                if (((unsigned char *)&teams[0])[0x2C] > ((unsigned char *)&teams[1])[0x2C]) {
                    n = 1;
                }
                if (((unsigned char *)&teams[1])[0x2C] > ((unsigned char *)&teams[0])[0x2C]) {
                    n = 2;
                }
            }
            switch (n) {
            case 0:
            D_009BDA00++;
            object_set_function(round_restart, t);
            return;
            case 1:
            teams[0].won = 1;
            teams[1].won = 0;
            g_round_won_by = 0;
            break;
            case 2:
            teams[0].won = 0;
            teams[1].won = 1;
            g_round_won_by = 1;
            break;
            case 3:
            if (D_009BDA00 != -1) {
                D_009BDA00 = -1;
            object_set_function(round_restart, t);
            return;
            }
            teams[0].won = 0;
            teams[1].won = 0;
            g_round_won_by = 3;
            break;
            }
        } else {
            b = sides_by_cpu();
            switch (g_round_won_by) {
            case 0:
                if (b & 1) {
            teams[0].won = 1;
            teams[1].won = 0;
            g_round_won_by = 0;
            break;
                }
                gallery_unlock_by_win();
                challenge_characters_unlock(1);
            object_set_function(round_restart, t);
            return;
            case 1:
                if (b & 2) {
            teams[0].won = 0;
            teams[1].won = 1;
            g_round_won_by = 1;
            break;
                }
                gallery_unlock_by_win();
                challenge_characters_unlock(0);
            object_set_function(round_restart, t);
            return;
            case 2:
            case 3:
            teams[0].won = 0;
            teams[1].won = 0;
            g_round_won_by = 3;
            break;
            }
        }
    }
    b = sides_by_cpu();
    if (b) {
        if (b & 1) {
            if (teams[1].won) {
                challenge_characters_unlock(0);
            }
        }
        if (b & 2) {
            if (teams[0].won) {
                challenge_characters_unlock(1);
            }
        }
        stage_next();
    }
    round_what_next();
    object_set_function(round_free, t);
}

void hud_free(void);

void effect_textures_free(void);

/* between rounds: frees the round's files and tasks, step by step */
void round_free(TASK *t)
{
    int i;
    int j;

    g_scene_ending = 255;
    njSetBackColor(0, 0, 0);
    switch (g_round_free_step) {
    case 0:
        mode_reset();
        behind_stop();
        g_round_free_step++;
        break;
    case 1:
        movies_free();
        reaction_files_free();
        rndpose_nothing1();
        stage_effects_reset();
        character_free(48);
        free_and_clear(g_palette_file);
        free_and_clear(g_debug_palette);
        g_round_free_step++;
        break;
    case 2:
        member_files_free(&teams[0].team[0], 0);
        member_files_free(&teams[0].team[1], 1);
        member_files_free(&teams[0].team[2], 2);
        member_files_free(&teams[1].team[0], 3);
        member_files_free(&teams[1].team[1], 4);
        member_files_free(&teams[1].team[2], 5);
        hud_files_free();
        character_tables_clear();
        character_free(49);
        g_round_free_step++;
        break;
    case 3:
        stage_free();
        common_textures_free();
        njReleaseTexture(g_effect_textures);
        file_list_free();
        hud_free();
        effect_textures_free();
        for (i = 0; i < 4; i++) {
            teams[i].floor_task = 0;
            teams[i].side_task = 0;
            for (j = 0; j < 3; j++) {
                teams[i].controls[j] = 0;
                teams[i].tasks[j] = 0;
                teams[i].afterimages[j] = 0;
            }
            for (j = 0; j < 6; j++) {
                teams[i].helper_controls[j] = 0;
                teams[i].helpers[j] = 0;
            }
            for (j = 0; j < 16; j++) {
                teams[i].l176[j] = 0;
                teams[i].l208[j] = 0;
            }
        }
        D_009BD9D8 = 0;
        g_round_free_step++;
        break;
    case 4:
        task_rewind(t);
        break;
    }
    return;
}

/* the music of the stage: on (a) or off for the boss stage */
void stage_music(int a)
{
    unsigned char b;
    unsigned short m;
    int i;
    int side;

    side = 0;
    m = music_side_for_stage();
    if (!m) {
        if ((sides_in_play & 3) == 3) {
            for (i = 0; i < 4; i++) {
                if (teams[i].played_by == 1) {
                    if (g_sides_playing_as2 & 1 << i) {
                        side = i;
                        break;
                    }
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (teams[i].played_by != 1) {
                    side = i;
                    break;
                }
            }
        }
        b = team_kind(side);
        switch (b) {
        case 18:
        case 19:
        case 20:
            b = character_theme(side);
            break;
        }
        if (b > 20) {
            b = 18;
        }
        m = D_003C07B0[b];
    }
    if (a) {
        if (g_story_step == 7) {
            music_stop();
            music_play(m & 255 | 1024);
        }
    } else {
        if (g_story_step != 7) {
            music_stop();
            music_play(m & 255 | 1024);
        }
    }
}

/* the size of a character's .UNI file */
int character_size(unsigned short ch)
{
    int r;

    r = g_character_sizes[ch];
    return r;
}

/* frees a member's files */
void member_files_free(MEMBER *m, char n)
{
    int i;
    int u4[5];
    unsigned short ch;
    unsigned char b;
    char u0;

    ch = m->chr;
    character_free(ch);
    for (i = 0; i < 2; i++) {
        b = g_character_helpers[ch][i][0];
        if (b != 255) {
            character_free(b);
        }
    }
}

/* the stage number on screen, in a game against the CPU */
/* what is being played, on screen in a game against the CPU */
void cpu_game_label_draw(void)
{
    float f;
    int n;
    int c;

    if ((sides_in_play & 3) != 3) {
        if (game_mode == 13) {
            fixed_font_color(-1);
            fixed_font_print_scaled(15, 28, 15.5, 12, "NEOGEO %02d", network_match_kind() + 1);
        } else if (game_mode == 6 || game_mode == 14) {
        } else if (game_mode == 7) {
            fixed_font_color(-1);
            if (g_challenge.b8) {
                f = g_challenge.f4;
                n = 100.0 * f;
                c = n % 100;
                n = f;
                fixed_font_print_scaled(16, 28, 15.5, 12, "%02d'%02d\"%02d", n / 60, n % 60, c);
            } else if (g_challenge.b9) {
                fixed_font_print_scaled(17, 28, 15.5, 12, "%02d/%02d", g_challenge.l36, g_challenge.b9);
            }
        } else if ((sides_in_play & 3) == 1 || (sides_in_play & 3) == 2) {
            fixed_font_color(-1);
            fixed_font_print_scaled(16, 28, 15.5, 12, "STAGE %02d", g_stage_number_as2 + 1);
        }
    }
}

/* who won the round: 0 or 1, or 2 for a draw (members still standing, then the life left) */
extern unsigned char D_0092F35A;
extern unsigned char D_0092F35C;
int round_winner(void)
{
    int i;
    int j;
    TASK *tk;
    FIGHTER *f;
    unsigned char cnt[4];
    unsigned char x[4];
    short sum[4];
    short dead[4];
    unsigned char flag[4][3];
    short a;
    short b;

    if (D_0092F35C == 0) {
        if (D_0092F35A == 0) {
            sum[0] = sum[1] = sum[2] = sum[3] = 0;
            dead[0] = dead[1] = dead[2] = dead[3] = 0;
            for (i = 0; i < g_sides_count; i++) {
                for (j = 0; j < teams[i].members; j++) {
                    if (teams[i].team[j].life >= 0) {
                        sum[i] += teams[i].team[j].life;
                    } else {
                        dead[i]++;
                    }
                }
            }
            if (dead[0] == teams[0].members && dead[1] == teams[1].members) {
                return 2;
            }
            if (dead[0] == teams[0].members) {
                return 1;
            }
            if (dead[1] == teams[1].members) {
                return 0;
            }
            if (teams[1].members > teams[0].members) {
                if (sum[0] > 0) {
                    return 0;
                }
            }
            if (teams[0].members > teams[1].members) {
                if (sum[1] > 0) {
                    return 1;
                }
            }
            if (sum[0] > sum[1]) {
                return 0;
            }
            if (sum[1] > sum[0]) {
                return 1;
            }
            return 2;
        } else {
i = teams[0].order[0];
j = teams[1].order[0];
b = teams[1].team[j].life;
a = teams[0].team[i].life;
            if (a > b) {
                return 0;
            }
            if (b > a) {
                return 1;
            }
            return 2;
        }
    }
    if (D_0092F35A) {
i = teams[0].order[0];
j = teams[1].order[0];
b = teams[1].team[j].life;
a = teams[0].team[i].life;
        if (a < 0 && b < 0) {
            return 2;
        }
        if (a < 0) {
            return 1;
        }
        if (b < 0) {
            return 0;
        }
        if (g_round_balance > 0) {
            return 0;
        }
        if (g_round_balance < 0) {
            return 1;
        }
        return 2;
    }
    for (i = 0; i < g_sides_count; i++) {
        for (j = 0; j < 3; j++) {
            flag[i][j] = 0;
        }
        cnt[i] = 0;
        x[i] = 0;
    }
    for (i = 0; i < g_sides_count; i++) {
        for (j = 0; j < 3; j++) {
            tk = teams[i].tasks[teams[i].order[j]];
            if (j < teams[i].members) {
                if (tk) {
                    f = tk->work;
                    flag[i][j] = f->round_flags & 128;
                    if (flag[i][j]) {
                        if (teams[i].order[j] == teams[i].on_floor) {
                            x[i] = flag[i][j];
                        }
                    }
                } else {
                    flag[i][j] = 0;
                }
            } else {
                flag[i][j] = 128;
            }
        }
    }
    for (i = 0; i < g_sides_count; i++) {
        for (j = 0; j < 3; j++) {
            if (flag[i][j]) {
                cnt[i]++;
            }
        }
    }
    if (cnt[0] != cnt[1]) {
        if (cnt[0] < cnt[1]) {
            if (cnt[1] >= 3) {
                return 0;
            }
            if (g_round_balance == 0) {
                if (x[0] == x[1]) {
                    return 2;
                }
                if (!x[0]) {
                    return 0;
                }
                return 1;
            }
            if (g_round_balance > 0) {
                return 0;
            }
            if (g_round_balance < 0) {
                return 1;
            }
            return 2;
        } else {
            if (cnt[0] >= 3) {
                return 1;
            }
            if (g_round_balance == 0) {
                if (x[0] == x[1]) {
                    return 2;
                }
                if (!x[0]) {
                    return 0;
                }
                return 1;
            }
            if (g_round_balance > 0) {
                return 0;
            }
            if (g_round_balance < 0) {
                return 1;
            }
            return 2;
        }
    } else {
        if (cnt[0] >= 3) {
            return 2;
        }
        if (g_round_balance == 0) {
            if (x[0] == x[1]) {
                return 2;
            }
            if (!x[0]) {
                return 0;
            }
            return 1;
        }
        if (g_round_balance > 0) {
            return 0;
        }
        if (g_round_balance < 0) {
            return 1;
        }
        return 2;
    }
}
unsigned short D_003C07B0[] = { 5, 17, 1, 4, 11, 2, 25, 0, 12, 6, 3, 8, 9, 8, 7, 7, 24, 23, 0, 0, 0, 0 };
int g_character_sizes[64] = {
    1896866, 1899906, 1510818, 1697570, 1669890, 1390786, 1703426, 1275586, 1432290, 1476738,
    1414434, 1069698, 1836610, 1427650, 1869058, 1301314, 1214754, 1775842, 1795938, 1464418,
    1739682, 1371970, 1437026, 1346242, 1237474, 1188706, 1416514, 1703298, 1712194, 1848770,
    1630274, 1960706, 1090818, 1271330, 1361730, 1346338, 1339490, 1883010, 1739170, 1798946,
    1036002, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
