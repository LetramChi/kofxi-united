/* game.c - a round being played: the game play and demo tasks, the HUD tasks (timer, bars,
 * READY, hit combo, KO), the fighters' and stage's files
 * @base 8C0C9FAC */
#include "kofxi.h"

typedef struct TASK {
    long unk[4];
    void *work;                 /* 16 */
} TASK;

void scene_number_set(short n);
void ranking_which(long a, long b);
void scene_set_next(void (*func)(TASK *t));
void ranking_start(TASK *t);
void round_scene_next(TASK *t);
void njSetBackColor(unsigned long c0, unsigned long c1, unsigned long c2);
void scene_set_name(const char *name);
void task_set(void (*func)(TASK *t), TASK *t);
void round_files_reset(void);
long round_files_load(void);

void round_load(TASK *t);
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
    char unk0;
    char on_floor;              /* 1: the member on the floor */
    char unk2;
    unsigned char b3;           /* 3: the member on the floor */
    char unk4;
    unsigned char members;      /* 5: members in the team */
    char won;                   /* 6 */
    char hits;                  /* 7: hits in the combo */
    char b8;                    /* 8 */
    char unk9;
    unsigned char played_by;    /* 10: 1 for a human, 2 for the CPU */
    char unk11;
    long l12;                   /* 12 */
    char unk16[2];
    short script_flags;         /* 18 */
    char unk20[20];
    char order[3];              /* 40: the team order */
    char unk43[13];
    long gauge[2];              /* 56: the two gauges' totals */
    char unk64[4];
    long score;                 /* 68 */
    long combo_bonus;           /* 72 */
    long score_total;           /* 76 */
    unsigned char b80;          /* 80 */
    char unk81[3];
    TASK *floor_task;           /* 84: the member on the floor's task */
    TASK *side_task;            /* 88 */
    TASK *controls[3];          /* 92 */
    TASK *tasks[3];             /* 104: the members' tasks */
    char unk116[12];
    long helper_controls[6];    /* 128 */
    long helpers[6];            /* 152 */
    long bullet_controls[8];    /* 176 */
    long bullets[8];            /* 208 */
    TASK *afterimages[3];       /* 240 */
    MEMBER team[3];             /* 252 */
    char unk348[150];
    char special_finishes;      /* 498 */
    char unk499;
    long l500;                  /* 500 */
} PLAYER;

/* a fighter's work area, as far as this file reads it */
typedef struct {
    char unk0[4];
    float z;                    /* 4 */
    char b8;                    /* 8 */
    char unk9[131];
    char flips;                 /* 140 */
    char unk141[3];
    float scale_x;              /* 144 */
    float scale_y;              /* 148 */
    char unk152[4];
    char x156[64];              /* 156 */
    long id;                    /* 220 */
    char unk224[10];
    short chr;                  /* 234: the character */
    short action;               /* 236 */
    char unk238[926];
    long flags0;                /* 1164 */
    long flags1;
    long flags2;
    long flags3;
    long flags4;                /* 1180: flags */
    char unk1184[4];
    char b1188;                 /* 1188 */
    char unk1189[75];
    char round_flags;           /* 1264 */
} FIGHTER;

typedef struct {
    unsigned char b0;           /* 0 */
    unsigned char b1;           /* 1 */
} SETTINGS;

TASK *task_start(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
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
void clip_sprites_depth(long a, long b, float x, float y);
void links_move(TASK *t);
void held_fighters_follow(TASK *t);
void fighters_shake(TASK *t);
void camera_frame(TASK *t);
void fighters_keep_in_stage(TASK *t);
void fighters_note_height(TASK *t);
void links_push(TASK *t);
void fighters_turn_marked(TASK *t);
void fighters_shake_end(TASK *t);
void boxes_frame(TASK *t);
void automatic_actions_frame(TASK *t);
void fade_boxes_start(long a, TASK *t);
void depths_reset(void);
void fighter_task(TASK *t);
void side_flags_shift(TASK *t);
void fighter_next_action(TASK *t);
void script_fighter_frame(TASK *t);
TASK *afterimage_task_start(TASK *t, long attr);
void member_states_start(FIGHTER *f, long side);
void fighter_init(long attr, short ch, FIGHTER *f);
void movement_place(FIGHTER *f, void *data, long size);
float depth_next(long attr, char b);
short character_misc_word(short ch);
void gauge_rates_load(long attr, short ch, FIGHTER *f, long side, long member);
long character_data(long ch);
void sprite_source_set(void *p, void *q, long n);
void helpers_start(TASK *t);
void team_kind_find(long side);

/* a point (12 bytes) */
typedef struct {
    float x;
    float y;
    float z;
} VEC;

/* four points and a count (52 bytes) */
typedef struct {
    VEC v[4];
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
    long l8;                    /* 8: the side */
    long l12;                   /* 12 */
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
    char b1;                    /* 1 */
    char b2;                    /* 2 */
    char b3;                    /* 3 */
    char unk4;
    unsigned char b5;           /* 5 */
    unsigned char b6;           /* 6 */
    unsigned char b7;           /* 7 */
    unsigned char b8;           /* 8 */
    char unk9[3];
    long l12;                   /* 12 */
    long l16;                   /* 16 */
} STOCK;

extern PLAYER g_teams[4];
extern unsigned char g_round_won_by;
extern short g_round_timer[5];           /* the round's clock */
extern SETTINGS g_game_settings;
extern long g_debug_tool_flags;
extern unsigned char g_sides_out;
extern unsigned char g_continues_used[];
extern long g_round_flags;
extern char g_round_wait[2];
extern short g_cpu_time;
extern unsigned char g_cpu_stage_setting;
extern unsigned short g_scene_number;
extern char g_cpu_level_setting;
extern char g_story_step;
extern char g_stage_number;
extern char g_8C12EFFC[][2];
extern char g_8C131E2E;
extern char g_8C12EFBC[][8];
extern short g_round_balance;
extern char g_8C3599DD;
extern short g_shake_x;
extern short g_shake_y;
extern void (*g_side_state_tasks[])(TASK *t);
extern unsigned char g_8C27CAA2;
extern short g_8C12F00E[];
extern void *g_round_places[][3];
extern char g_common_textures[];
extern VEC g_timer_places[4];
extern short g_8C359F00;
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
void stage_music(long a);
void draw_stage_number(void);
long round_winner(void);
void sound_play(long a, long b);
void round_end_task(TASK *t);
void time_over_task(TASK *t);
void join_forbid(void);
void round_after_ko(TASK *t);
void round_win_pose(TASK *t);
FIGHTER *side_fighter(long side);
extern long g_round_end_wait;
void round_over(TASK *t);
void round_free(TASK *t);
long team_members_left(long side);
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
void common_data_free(void);
void file_list_clear(void);
void stage_free(void);
void common_textures_free(void);
void njReleaseTexture(void *tl);
extern char g_effect_textures[];
void file_list_free(void);
void hud_free(void);
void next_stage_picture_free(void);
void task_rewind(TASK *t);
extern unsigned char g_side_joined;
extern unsigned char g_sides_count;            /* players */
unsigned char team_kind(long side);
unsigned char character_theme(long side);
extern unsigned short g_8C12F028[];
void music_stop(void);
void music_play(long n);
int sprintf(char *s, const char *fmt, ...);
long gdFsGetDirInfo(char *name, void *dir);
extern long g_character_sizes[64];
void *syMalloc(long size);
void syMallocStat(unsigned long *a, unsigned long *b);
extern unsigned char g_character_slot[];
extern unsigned char g_character_helpers[][2][2];
void fixed_font_color(long a);
long fixed_font_print_scaled(long x, ...);
void syMemCopy(void *d, void *s, unsigned long n);
unsigned long syTmrDiffCount(unsigned long a, unsigned long b);
unsigned long syTmrCountToMicro(unsigned long c);
short file_list_load(void *p, long a);
extern char g_8C12F2B4[];
extern char g_8C12F2B8[];
void *unpack_lz(void *p);
typedef struct {
    void *filename;
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;
void njSetTextureName(NJS_TEXNAME *t, void *addr, long n, unsigned long attr);
extern char g_8C12F2BC[];
extern char g_8C12F15C[];
extern char g_8C12F164[];
void texture_queue_add(void *tl);
long textures_are_loaded(void);
void file_slots_clear(void);
void movie_add(void *p, long a, void *b, void *c, void *d, long e, long f);
unsigned short clip_mark(long a, long b);
void clip_play(long a, long b, long c);
void movies_clear(void);
void character_slots_clear(void);
void stage_of_round(void);
extern char g_character_effects_step;
void join_allow(void);
short stage_load(void);
long hud_load(void);
long motions_load(void);
long attribute_palette_load(void);
long common_data_load(void);
long fighters_files_load(unsigned char *step);
long clip_is_over(long a, long b);

/* what gdFsGetDirInfo fills in */
typedef struct {
    long l0;
    long size;                  /* 4 */
    long l8;
    long l12;
} DIRINFO;

extern long g_round_frames;         /* the round's time */
extern long g_round_load_step;         /* the start task's step */
extern unsigned char g_sides_playing;        /* the players a human plays */
extern long g_8C27CA98;

/* the file's variables, in the order they have in RAM (8C35C128-8C35C138) */
long g_round_free_step;
long g_8C35C12C;
long g_8C35C130;
long g_8C35C134;

/* starts the attract mode's demo game */
void demo_game_start(TASK *t)
{
    scene_number_set(258);
    ranking_which(0, 0);
    scene_set_next(ranking_start);
    g_round_frames = 1200;
    njSetBackColor(0, 0, 0);
    g_round_free_step = 0;
    g_round_load_step = 0;
    scene_set_name("GAME PLAY DEMO");
    task_set(round_load, t);
}

/* starts a game */
PORT_ONLY(void replay_fight(void);)
void round_start(TASK *t)
{
    PORT_ONLY(replay_fight();)
    scene_number_set(771);
    scene_set_next(round_scene_next);
    g_round_frames = 0;
    g_round_free_step = 0;
    g_round_load_step = 0;
    njSetBackColor(0, 0, 0);
    scene_set_name("GAME PLAY");
    task_set(round_load, t);
}

void game_nothing1(TASK *t)
{
}

void game_nothing2(TASK *t)
{
}

/* loads what the round needs, then goes on to the round */
void round_load(TASK *t)
{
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
        if ((g_sides_playing & 3) == 3) {
            g_8C27CA98++;
        }
        task_set(round_setup, t);
        g_round_load_step = 0;
        break;
    }
}

/* sets the round up: the time, the players' slots, the fighters and the HUD's tasks */
void round_setup(TASK *t)
{
    TASK *tk;
    FIGHTER *f;
    long u80;
    unsigned char *bw;
    long side = 0;
    long i;
    long j;
    long u60;
    long i2;
    long j2;
    long u40[3];
    long attr;
    short ch;
    short u32;
    short *sw;
    long u12[4];
    PLAYER *p;
    long lvl;
    long v;

    g_8C35C134 = 0;
    tasks_clear();
    sounds_cut_all();
    stage_start();
    camera_center();
    g_round_won_by = 3;
    g_round_timer[0] = 99;
    g_round_timer[3] = 0;
    g_round_timer[4] = 0;
    switch (g_game_settings.b0) {
    case 0:
    default:
        g_round_timer[1] = g_round_timer[2] = 126;
        break;
    case 1:
        g_round_timer[1] = g_round_timer[2] = 108;
        break;
    case 2:
        g_round_timer[1] = g_round_timer[2] = 90;
        break;
    case 3:
        g_round_timer[1] = g_round_timer[2] = 72;
        break;
    case 4:
        g_round_timer[1] = g_round_timer[2] = 54;
        break;
    }
    draw_list_clear();
    stage_objects_clear();
    links_clear();
    round_pose_reset();
    stage_effects_clear();
    g_debug_tool_flags = 0;
    attribute_colors_reset();
    for (i = 0; i < 4; i++) {
        p = &g_teams[i];
        p->b80 &= 247;
        p->won = 85;
        p->hits = 0;
        p->b8 = 0;
        p->l12 = 0;
        p->script_flags = 0;
        p->b3 = p->order[0];
        p->floor_task = 0;
        p->side_task = 0;
        p->combo_bonus = 0;
        if (1 << i & g_sides_out) {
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
        for (j = 0; j < 8; j++) {
            p->bullet_controls[j] = 0;
            p->bullets[j] = 0;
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
    clip_sprites_depth(6, 100, 15.0f, 0.01f);
    clip_sprites_depth(256, 300, 2.6f, 0.0001f);
    g_cpu_time = 0;
    g_cpu_stage_setting = g_game_settings.b1;
    if (g_scene_number == 258) {
        g_cpu_level_setting = 3;
    } else {
        v = g_8C12EFFC[g_story_step][0] * g_continues_used[side];
        if (v <= g_8C12EFFC[g_story_step][1]) {
            v = g_8C12EFFC[g_story_step][1];
        }
        g_8C131E2E = v;
        lvl = g_8C12EFBC[g_cpu_stage_setting][g_stage_number] + v;
        if (lvl < 0) {
            lvl = 0;
        }
        if (lvl > 7) {
            lvl = 7;
        }
        g_cpu_level_setting = lvl;
    }
    g_round_balance = 0;
    g_8C3599DD = 0;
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
    tk = task_start(boxes_frame, " ", 56, 0, 0);
    tk = task_start(automatic_actions_frame, " ", 18, 0, 0);
    fade_boxes_start(1, t);
    for (i = 0; i < 4; i++) {
        g_teams[i].gauge[0] = 0;
        g_teams[i].gauge[1] = 0;
        for (j = 0; j < 3; j++) {
            if (g_teams[i].played_by == 2) {
                if (g_8C27CAA2 & 1) {
                    g_teams[i].team[j].life = g_8C12F00E[g_stage_number];
                } else {
                    g_teams[i].team[j].life = 112;
                }
            } else {
                g_teams[i].team[j].life = 112;
            }
            PORT_ONLY(if (g_teams[i].team[j].life > training_life(i)) g_teams[i].team[j].life = training_life(i);)
            g_teams[i].team[j].red_life = g_teams[i].team[j].life;
            g_teams[i].team[j].stun = 112;
            g_teams[i].team[j].guard = 112;
        }
    }
    depths_reset();
    for (i = 0; i < 2; i++) {
        tk = task_start(fighter_task, " ", i + 2, 2, 0);
        sw = tk->work;
        *sw = i;
        tk = task_start(side_flags_shift, "SIDE PAUSE", i + 6, 1, 0);
        bw = tk->work;
        *bw = (unsigned char)(i << 2 & 12) | (unsigned char)i & 3;
        tk = task_start(g_side_state_tasks[0], " ", i + 10, 36, 0);
        g_teams[i].side_task = tk;
        for (j = 0; j < g_teams[i].members; j++) {
            if (g_teams[i].played_by == 1) {
                attr = i << 2 & 12 | j << 4 & 48 | i & 3 | 256;
            } else {
                attr = i << 2 & 12 | j << 4 & 48 | i & 3 | 512;
            }
            tk = task_start(fighter_next_action, " ", i + 14, 1548, 0);
            g_teams[i].controls[j] = tk;
            tk = task_start(script_fighter_frame, " ", i + 19, 1548, 0);
            g_teams[i].tasks[j] = tk;
            tk = afterimage_task_start(tk, attr);
            g_teams[i].afterimages[j] = tk;
        }
        g_teams[i].floor_task = g_teams[i].tasks[g_teams[i].b3];
    }
    for (i2 = 0; i2 < 2; i2++) {
        tk = g_teams[i2].side_task;
        f = tk->work;
        member_states_start(f, i2);
        for (j2 = 0; j2 < g_teams[i2].members; j2++) {
            if (g_teams[i2].played_by == 1) {
                attr = i2 << 2 & 12 | j2 << 4 & 48 | i2 & 3 | 256;
            } else {
                attr = i2 << 2 & 12 | j2 << 4 & 48 | i2 & 3 | 512;
            }
            ch = g_teams[i2].team[j2].chr;
            tk = g_teams[i2].controls[j2];
            f = tk->work;
            f->id = attr;
            f->chr = ch;
            f->action = 0;
            f->flags0 = 0;
            f->flags1 = 0;
            f->flags2 = 0;
            f->flags3 = 0;
            f->flags4 = 0;
            tk = g_teams[i2].tasks[j2];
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
            sprite_source_set(f->x156, g_common_textures, character_data(g_teams[i2].team[j2].chr));
            helpers_start(tk);
        }
        tk = g_teams[i2].floor_task;
        f = tk->work;
        f->flips &= 3;
        team_kind_find(i2);
    }
    task_set(round_first_frame, t);
}

/* the first frame of a round: clears the shadows' and lights' points and makes the HUD */
void round_first_frame(TASK *t)
{
    TASK *tk;
    long u36;
    char *rw;
    BAR *w;
    char *hw;
    STOCK *gw;
    long *pw;
    long *iw;
    long i;
    long j;
    long k;

    depths_clear();
    if (g_round_flags & 2) {
        for (i = 0; i < 4; i++) {
            g_timer_places[i].x = 0.0f;
            g_timer_places[i].y = 0.0f;
            g_timer_places[i].z = 0.0f;
        }
        g_8C359F00 = 0;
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
        tk = task_start(hud_wins_score_task, "1P INFO", 57, 4, 0);
        iw = tk->work;
        *iw = 0;
        tk = task_start(hud_wins_score_task, "2P INFO", 57, 4, 0);
        iw = tk->work;
        *iw = 1;
        task_set(round_play, t);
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

#ifdef KOFXI_PORT
int select_asked(void);                 /* port/src/event.c: back to the character select */
#endif

/* the round being fought: ends it on a KO or when the time runs out */
void round_play(TASK *t)
{
    short u70;
    unsigned short s;
    long u60[2];
    TASK *tk;
    long u52;
    char *kw;
    long u8[10];
    long a = -1;
    long b = -1;

    draw_stage_number();
    depths_clear();
    sides_go_on(t);
#ifdef KOFXI_PORT
    if (select_asked()) {
        join_forbid();
        fade_boxes_start(0, t);
        g_fade_state = 0;
        g_round_end_wait = 300;
        task_set(round_over, t);
        return;
    }
#endif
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
    s = g_scene_number;
    if (s == 258) {
        if (--g_round_frames <= 0) {
            join_forbid();
            task_set(round_after_ko, t);
            return;
        }
    }
    if (g_round_flags & 0x10100) {
        join_forbid();
        g_round_won_by = 3;
        switch (round_winner()) {
        case 0:
            g_teams[0].won = 1;
            g_teams[1].won = 0;
            g_round_won_by = 0;
            break;
        case 1:
            g_teams[0].won = 0;
            g_teams[1].won = 1;
            g_round_won_by = 1;
            break;
        default:
            g_teams[0].won = 0;
            g_teams[1].won = 0;
            g_round_won_by = 2;
            break;
        }
        g_round_end_wait = 900;
        task_set(round_after_ko, t);
        return;
    }
    return;
}

/* after the KO: the winner's pose */
void round_after_ko(TASK *t)
{
    long u16;
    unsigned short s;
    short u12;
    long u4[2];
    FIGHTER *f;

    draw_stage_number();
    depths_clear();
    sides_go_on(t);
    s = g_scene_number;
    if (s == 258) {
        if (--g_round_frames <= 0) {
            task_set(round_win_pose, t);
            return;
        }
    }
    if (g_round_flags & 512) {
        if (g_round_flags & 0x10000) {
            g_teams[0].team[g_teams[0].b3].b24 = 5;
            g_teams[1].team[g_teams[1].b3].b24 = 5;
        } else {
            switch (g_round_won_by) {
            case 0:
                g_teams[0].team[g_teams[0].b3].b24 = 1;
                f = side_fighter(1);
                if (f) {
                    f->flips &= 3;
                    f->flips |= 60;
                }
                break;
            case 1:
                g_teams[1].team[g_teams[1].b3].b24 = 1;
                f = side_fighter(0);
                if (f) {
                    f->flips &= 3;
                    f->flips |= 60;
                }
                break;
            case 2:
            case 3:
            default:
                g_teams[0].team[g_teams[0].b3].b24 = 5;
                g_teams[1].team[g_teams[1].b3].b24 = 5;
                break;
            }
        }
    }
    g_round_end_wait--;
    if (g_round_flags & 24 || g_round_end_wait <= 0) {
        g_round_end_wait = 900;
        task_set(round_win_pose, t);
    }
}

/* the winner's pose: waits for it to end */
void round_win_pose(TASK *t)
{
    short u6;
    unsigned short s;
    long u0;

    depths_clear();
    sides_go_on(t);
    draw_stage_number();
    s = g_scene_number;
    if (s == 258) {
        if (--g_round_frames <= 0) {
            fade_boxes_start(0, t);
            g_fade_state = 0;
            g_round_end_wait = 300;
            task_set(round_over, t);
            return;
        }
    }
    g_round_end_wait--;
    if (g_round_flags & 64 || g_round_end_wait <= 0) {
        fade_boxes_start(0, t);
        g_fade_state = 0;
        g_round_end_wait = 300;
        task_set(round_over, t);
        return;
    }
    return;
}

/* the round is over: counts it for each player */
void round_over(TASK *t)
{
    unsigned char b;
    long i;

    depths_clear();
    sides_go_on(t);
    draw_stage_number();
    g_round_end_wait--;
    if (g_fade_state & 1 || g_round_end_wait <= 0) {
        njSetBackColor(0, 0, 0);
#ifdef KOFXI_PORT
        if (select_asked()) {
            task_set(round_free, t);
            return;
        }
#endif
        for (i = 0; i < 4; i++) {
            g_teams[i].score_total = g_teams[i].score;
            if ((g_sides_playing & 3) != 3) {
                g_teams[i].l500 += g_round_timer[4];
                g_teams[i].special_finishes++;
            }
            if (team_members_left(i) != g_teams[i].members) {
                g_teams[i].special_finishes = 0;
            }
        }
        b = sides_by_cpu();
        if (b) {
            stage_next();
        }
        round_what_next();
        task_set(round_free, t);
        return;
    }
}

/* between rounds: frees the round's files and tasks, step by step */
void round_free(TASK *t)
{
    long i;
    long j;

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
        member_files_free(&g_teams[0].team[0], 0);
        member_files_free(&g_teams[0].team[1], 1);
        member_files_free(&g_teams[0].team[2], 2);
        member_files_free(&g_teams[1].team[0], 3);
        member_files_free(&g_teams[1].team[1], 4);
        member_files_free(&g_teams[1].team[2], 5);
        common_data_free();
        character_free(49);
        g_round_free_step++;
        break;
    case 3:
        stage_free();
        common_textures_free();
        njReleaseTexture(g_effect_textures);
        file_list_free();
        hud_free();
        next_stage_picture_free();
        for (i = 0; i < 4; i++) {
            g_teams[i].floor_task = 0;
            g_teams[i].side_task = 0;
            for (j = 0; j < 3; j++) {
                g_teams[i].controls[j] = 0;
                g_teams[i].tasks[j] = 0;
                g_teams[i].afterimages[j] = 0;
            }
            for (j = 0; j < 6; j++) {
                g_teams[i].helper_controls[j] = 0;
                g_teams[i].helpers[j] = 0;
            }
            for (j = 0; j < 8; j++) {
                g_teams[i].bullet_controls[j] = 0;
                g_teams[i].bullets[j] = 0;
            }
        }
        g_8C27CAA2 = 0;
        g_round_free_step++;
        break;
    case 4:
        task_rewind(t);
        break;
    }
    return;
}

/* the music of the stage: on (a) or off for the boss stage */
void stage_music(long a)
{
    unsigned char b;
    unsigned short m;
    long i;
    long side;

    side = 0;
    if ((g_sides_playing & 3) == 3) {
        for (i = 0; i < 4; i++) {
            if (g_teams[i].played_by == 1) {
                if (1 << i & g_side_joined) {
                    side = i;
                    break;
                }
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (g_teams[i].played_by != 1) {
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
    m = g_8C12F028[b];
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

/* the size of each character's .UNI file, from the disc's directory */
void character_sizes_find(void)
{
    long i;
    long u32;
    char buf[12];
    DIRINFO dir;
    long r;

    for (i = 0; i < 64; i++) {
        sprintf(buf, "%04x.UNI", i);
        g_character_sizes[i] = -1;
        r = gdFsGetDirInfo(buf, &dir);
        if (r == 0) {
            g_character_sizes[i] = dir.size + 31 & -32;
        }
    }
    return;
}

/* the size of a character's .UNI file */
long character_size(unsigned short ch)
{
    long r;

    r = g_character_sizes[ch];
    return r;
}

/* room for a character's .UNI file, in whole sectors */
void *character_room(unsigned short ch)
{
    long size;
    void *p = 0;

    size = g_character_sizes[ch];
    size = size + 2047 >> 11;
    p = syMalloc(size << 11);
    return p;
}

/* a member whose file would not fit takes the first character already loaded */
long member_fit_or_replace(MEMBER *m)
{
    long i;
    long u8[4];
    unsigned long a;
    unsigned long b;

    if (m->chr == 255) {
        m->chr = 0;
    }
    if (g_character_slot[m->chr] == 255) {
        syMallocStat(&a, &b);
        if (b < g_character_sizes[m->chr] + 0x8000) {
            for (i = 0; i < 63; i++) {
                if (g_character_slot[i] != 255) {
                    m->chr = i;
                    break;
                }
            }
        }
    }
    return 1;
}

/* frees a member's files */
void member_files_free(MEMBER *m, char n)
{
    long i;
    long u4[5];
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
void draw_stage_number(void)
{
    if ((g_sides_playing & 3) == 3) {
    } else if ((g_sides_playing & 3) == 1 || (g_sides_playing & 3) == 2) {
        fixed_font_color(-1);
        fixed_font_print_scaled(16, 28, 15.5f, 12, "STAGE %02d", g_stage_number + 1);
    }
}

/* who won the round: 0 or 1, or 2 for a draw (members still standing, then the life left) */
long round_winner(void)
{
    long u36[5];
    long i;
    long j;
    TASK *tk;
    FIGHTER *f;
    unsigned char flag[4][3];
    unsigned char cnt[4];
    char x[4];

    for (i = 0; i < g_sides_count; i++) {
        for (j = 0; j < 3; j++) {
            flag[i][j] = 0;
        }
        cnt[i] = 0;
        x[i] = 0;
    }
    for (i = 0; i < g_sides_count; i++) {
        for (j = 0; j < 3; j++) {
            tk = g_teams[i].tasks[(unsigned char)g_teams[i].order[j]];
            if (j < g_teams[i].members) {
                if (tk) {
                    f = tk->work;
                    flag[i][j] = f->round_flags & 128;
                    if (flag[i][j]) {
                        if (g_teams[i].order[j] == g_teams[i].on_floor) {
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
            } else if (g_round_balance > 0) {
                return 0;
            } else if (g_round_balance < 0) {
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
            } else if (g_round_balance > 0) {
                return 0;
            } else if (g_round_balance < 0) {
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
        } else if (g_round_balance > 0) {
            return 0;
        } else if (g_round_balance < 0) {
            return 1;
        }
        return 2;
    }
}

/* unpacks a file: a run of bytes, or a copy from back in what is out (the top bit of the
 * count); makes room for it if dst is 0 */
void *unpack_bytes(void *dst, long *src)
{
    long u72[2];
    unsigned long off;
    unsigned long len;
    long u52[3];
    long u48 = 0;
    unsigned char *back;
    long u36[2];
    unsigned char *in;
    long u28;
    unsigned char *d = 0;
    unsigned char *end = 0;
    long u16 = 0;
    long u12 = 0;
    long size;
    long asize;
    void *buf;

    buf = dst;
    size = *src;
    asize = size + 31 & -32;
    if (!buf) {
        buf = syMalloc(asize);
    }
    g_8C35C12C = size;
    in = (unsigned char *)(src + 1);
    d = buf;
    end = d + size;
    while (1) {
        if (d >= end) {
            break;
        }
        len = *in++;
        if (len & 128) {
            len &= 127;
            off = *in++;
            back = d - off;
            syMemCopy(d, back, len);
            d += len;
        } else {
            syMemCopy(d, in, len);
            d += len;
        l1:
            in += len;
        }
    }
    return buf;
}

/* SNK's test of the timer: four loops of 65536 */
void timer_test(long a)
{
    long u68[20];
    unsigned long i;
    long j;
    long n = 50;
    long x;
    long m = 50;
    long y;
    long c = 0;
    unsigned long t0;
    unsigned long t1;
    unsigned long t2;
    unsigned long t3;
    unsigned long t4;
    unsigned long d;
    unsigned long us0;
    unsigned long us1;
    unsigned long us2;
    unsigned long us3;

    t0 = syTmrGetCount();
    n = 0;
    for (i = 0; i < 0x10000; i++) {
        n++;
    }
    t1 = syTmrGetCount();
    n = 0;
    for (j = 0; j < 0x10000; j++) {
        n++;
    }
    t2 = syTmrGetCount();
    for (j = 0; j < 0x10000; j++) {
        x = n * 8;
    }
    t3 = syTmrGetCount();
    for (j = 0; j < 0x10000; j++) {
        y = m << 8;
    }
    t4 = syTmrGetCount();
    d = syTmrDiffCount(t0, t1);
    us0 = syTmrCountToMicro(d);
    d = syTmrDiffCount(t1, t2);
    us1 = syTmrCountToMicro(d);
    d = syTmrDiffCount(t2, t3);
    us2 = syTmrCountToMicro(d);
    d = syTmrDiffCount(t3, t4);
    us3 = syTmrCountToMicro(d);
    while (1) {
    }
}

/* the data */
char g_8C12EFBC[][8] = {
    { 0, 0, 1, 3, 2, 3, 4, 4 }, { 0, 1, 1, 4, 3, 4, 4, 5 }, { 1, 1, 2, 5, 4, 5, 5, 6 },
    { 1, 2, 3, 5, 4, 5, 6, 7 }, { 2, 3, 3, 6, 5, 6, 7, 7 }, { 2, 3, 4, 6, 5, 7, 7, 7 },
    { 3, 4, 5, 7, 6, 7, 7, 7 }, { 3, 4, 5, 7, 6, 7, 7, 7 }
};
char g_8C12EFFC[9][2] = {
    { -1, -3 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
    { -1, -1 }, { -1, -3 }
};
short g_8C12F00E[9] = { 84, 84, 84, 56, 84, 84, 72, 56, 84 };
char g_8C12F020[8] = { 0, 10, 20, 35, 50, 60, 70, 80 };
unsigned short g_8C12F028[] = { 5, 17, 1, 4, 11, 2, 25, 0, 12, 6, 3, 8, 9, 8, 7, 7, 24, 23, 0, 0, 0, 0 };
long g_character_sizes[64] = {
    1896866, 1899906, 1510818, 1697570, 1669890, 1390786, 1703426, 1275586, 1432290, 1476738,
    1414434, 1069698, 1836610, 1427650, 1869058, 1301314, 1214754, 1775842, 1795938, 1464418,
    1739682, 1371970, 1437026, 1346242, 1237474, 1188706, 1416514, 1703298, 1712194, 1848770,
    1630274, 1960706, 1090818, 1271330, 1361730, 1346338, 1339490, 1883010, 1739170, 1798946,
    1036002, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
