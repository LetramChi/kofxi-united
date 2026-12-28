/* record.c - what the game keeps for each player (its record, its state for the board, its
 * counts), flags, timing and fixed-point helpers, a fighter's inputs as new, and the things
 * that run a script (helpers and projectiles): their task, where they are out of, making them,
 * angles, aiming and homing, the script's 157 commands and its waits.
 * @base 8C0948FC */
#include "kofxi.h"
#include <mathf.h>
#include <math.h>
#include <stdlib.h>
#define njAbs(n) ((float)fabsf((float)(n)))

typedef struct {
    short w0;
    short w2;
    short w4;
} PLHIT;
typedef struct {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    unsigned char b4;
    unsigned char b5;
    unsigned char b6;
    unsigned char b7;
    short w8;
    short w10;
    short w12;
    short w14;
    unsigned char b16;
    unsigned char b17;
    long l20;
    unsigned char b24;
    unsigned char b25;
    short w26;
    short w28;
} PLCHAR;                       /* 32 bytes: one of its three fighters */
typedef struct {
    unsigned char b0;
    unsigned char on_floor;
    unsigned char b2;
    unsigned char b3;
    unsigned char b4;
    unsigned char members;
    unsigned char won;
    unsigned char hits;
    unsigned char b8;
    unsigned char b9;
    unsigned char played_by;
    long l12;
    unsigned char b16;
    unsigned short script_flags; /* 18: 1, 2 flags the scripts test and set */
    short wins;
    short w22;
    short w24;
    short w26;
    short w28[4];
    short w36;
    short w38;
    unsigned char order[3];
    unsigned char won_how;
    char unk44[12];
    long gauge[2];
    unsigned char b64[2];
    long score;
    long combo_bonus;
    long score_total;
    unsigned char b80;
    long floor_task;
    long side_task;
    long controls[3];
    long tasks[3];
    char unk116[12];
    long helper_controls[6];
    long helpers[6];
    long bullet_controls[8];
    long bullets[8];
    long afterimages[3];
    PLCHAR c[3];                /* 252 */
    PLHIT h[11];                /* 348 */
    char pad414[2];
    unsigned long l416;         /* 416: frames played */
    long l420;
    long l424;
    long l428[5];
    char unk448[4];
    short w452;
    short w454;
    short w456;
    short w458;
    short w460;
    short w462;
    short w464;
    short w466;
    short w468;
    short w470;
    short w472;
    short w474;
    short w476[2];
    short w480[2];
    short w484[4];
    unsigned char b492;
    char unk493[5];
    unsigned char special_finishes;
    long l500;
} PLAYER;                       /* 504 bytes */
extern unsigned char g_setting_wins_limit;

void player_nothing(unsigned char n);
unsigned long syTmrDiffCount(unsigned long a, unsigned long b);
unsigned long syTmrCountToMicro(unsigned long c);
void njPrint(long loc, const char *fmt, ...);
/* what a fighter keeps of its player's inputs */
typedef struct {
    short a;
    short b;
    short c;
} INTRY;
typedef struct {
    long l0;                    /* 0, 4: what it was made with */
    long l4;
    unsigned short *l8;         /* 8: its script */
    unsigned short *l12;
    unsigned short w16[2];      /* 16: frames it has run */
    unsigned short w20;         /* 20: frames since the script started */
    unsigned short w22[4];      /* 22: four numbers of its own */
    char pad30[2];
    long l32;
    short w36[13];
    unsigned short w62;
    short w64;
    short w66;
    short w68;
    short w70;
    unsigned char b72;
    unsigned short w74;         /* 74: where it is out of */
    INTRY t[8];                 /* 76 */
    unsigned short w124;        /* 124: which of the eight edge waits are set (low byte), and met */
    long l128[2];
    unsigned short *l136[2];    /* 136: where each kind of wait was asked */
} INPUTS;                       /* 144 bytes */

/* the motion it is playing (motion.c) */
typedef struct {
    long l0;
    long l4;
    unsigned long l8;
    char unk12[7];
    unsigned char b19;          /* 19: the frame it is on */
    char unk20[5];
    unsigned char b25;          /* 25: marks of the frame */
    char unk26[2];
} MOTST;

/* the bits of a fighter this file reads */
typedef struct {
    short x;                    /* 0 */
    short y;                    /* 2 */
    float z;                    /* 4: its depth */
    unsigned char b8;           /* 8: its row */
    char unk9[15];
    long vx;                    /* 24: its speed, 16.16 */
    long vy;
    long l32;
    long l36;
    char unk40[8];
    unsigned char b48;
    unsigned char b49;
    char unk50[10];
    short base_x;               /* 60: where it was put */
    short base_y;
    char unk64[8];
    long frac_x;
    long frac_y;
    char unk80[20];
    unsigned char b100;         /* 100: 1 only across, 2 only up and down */
    unsigned char b101;
    long l104;                  /* 104: how fast it goes, 16.16 halved */
    long l108;                  /* 108: how it speeds up */
    unsigned char b112;
    long l116;
    float ang;                  /* 120: where it is heading, in degrees */
    float turn;                 /* 124: how far it may turn at once */
    float turn2;                /* 128 */
    short w132;
    short w134;
    short tx;                   /* 136: where it goes */
    short ty;
    unsigned char flips;        /* 140: 1 down, 2 right */
    char unk141[3];
    float scale;                /* 144: its size, across and up */
    float scale2;
    char unk152[68];
    unsigned long id;           /* 220: bits 2-3 its player */
    char unk224[10];
    short chr;                  /* 234: its character */
    unsigned short action;
    char last_action[2];
    unsigned short new_action;
    unsigned short queued_action;
    char unk244[3];
    unsigned char form;
    char unk248[368];
    MOTST mot;                  /* 616 */
    char unk644[204];
    short w848;                 /* 848: the middle of its body, from where it stands */
    short w850;
    char unk852[3];
    unsigned char b855;         /* 855: half its body's size */
    unsigned char b856;
    char unk857[70];
    unsigned char b927;
    char unk928[4];
    unsigned short w932;
    char unk934[66];
    unsigned char b1000;
    unsigned char b1001;
    char unk1002[2];
    unsigned char b1004;
    INPUTS in;                  /* 1008 */
    char unk1152[2];
    unsigned short w1154;
    unsigned short w1156;       /* 1156-1161: flags the scripts set on a fighter */
    unsigned short w1158;
    unsigned short w1160;
    char unk1162[2];
    unsigned long fl[3];        /* 1164: flags */
    unsigned long fl2[3];       /* 1176: more flags */
    char unk1188[4];
    short w1192;                /* 1192-1249: numbers the scripts can add to */
    char unk1194[6];
    short w1200;
    char unk1202[10];
    short w1212;
    char unk1214[6];
    short w1220;
    char unk1222[20];
    short w1242[2];
    char unk1246[2];
    short w1248[5];
    unsigned char b1258;
    char unk1259[245];
    unsigned short end_flags;
    char unk1506[2];
    unsigned char slot;
    char unk1509[11];
    unsigned char b1520;
    unsigned char helper_slot;
    char unk1522[2];
    long l1524;
    char x1528[4];
} FTR;
typedef struct { float x; float y; } NJS_POINT2;
typedef struct TASK {
    char unk0[16];
    FTR *l16;
    char unk20[12];
    short w32;
} TASK;
void fighter_check_facing(FTR *o);
void partner_throws_frame(FTR *o);
void bullet_control_end(TASK *t);
short script_wait_action(FTR *o);
void action_start_own(FTR *o);
void tasks_clear(void);
void task_set(void (*func)(TASK *t), TASK *t);
void sounds_cut_all(void);
void sxSysStop(void);
void game_reset_keep_screen(void);
void fixed_font_palette(void);
void scene_after_stage(TASK *t);
void fixed_font_color(unsigned long col);
void fixed_font_print(long x, ...);
typedef struct {
    unsigned char b0;
    unsigned char b1;           /* 1: each player has its own credits */
    char unk2[18];
} SX_SETTING;
void sxCreditGetSetting(SX_SETTING *s);
void sxCreditGet(void *c);
void sxCreditSetFlag(long f, unsigned char port);
void sxSysCountStart(void);
void player_state0(unsigned char n);
void player_state2(unsigned char n);
void player_state3(unsigned char n);

typedef struct {
    short top;
    short bottom;
    short left;
    short right;
} LIMITS;

/* where helpers are made at random (like stevent.c's g_object_area) */
typedef struct {
    short x;
    short y;
    unsigned short w4;          /* 4: how far either way, at random */
    unsigned short w6;
    char b8;
} RNDPOS;

typedef struct {
    short a;
    short b;
} SHORT2;

/* the file's variables, in the order they have in RAM (8C27CA80-8C27D3B0) */
LIMITS g_screen_limits;                      /* the screen's */
unsigned char g_credits_hidden;
unsigned char g_join_forbidden;
unsigned short g_records_made;
unsigned char g_join_notices;
short g_join_countdown[2];
short g_continue_countdown[2];
short g_wins_limit;
long g_8C27CA98;
char g_story_step;
char g_stage_number;
unsigned char g_8C27CA9E;
unsigned char g_8C27CA9F;
unsigned char g_8C27CAA0[1];            /* nothing refers to it */
unsigned char g_8C27CAA1;
unsigned char g_8C27CAA2;
unsigned char g_8C27CAA3[1];            /* nothing refers to it */
unsigned char g_scene_ending;
unsigned long g_camera[1];
unsigned char g_8C27CAAC[4];            /* nothing refers to it */
SHORT2 g_8C27CAB0;
short g_view_top;                       /* what the camera shows: top, bottom, left, right */
short g_view_bottom;
short g_view_left;
short g_view_right;
unsigned char g_8C27CABC[8];            /* nothing refers to it */
unsigned long g_camera_corner[1];
short g_8C27CAC8;
unsigned char g_8C27CACA[6];            /* nothing refers to it */
short g_camera_entrance;
short g_8C27CAD2;
unsigned char g_8C27CAD4[2];            /* nothing refers to it */
char g_8C27CAD6;
unsigned char g_8C27CAD7[133];          /* nothing refers to it */
unsigned char g_sides_new;
unsigned char g_sides_playing;
unsigned char g_sides_out;
unsigned char g_side_joined;
unsigned char g_8C27CB60[1];            /* nothing refers to it */
unsigned char g_8C27CB61;
unsigned char g_credits_new_now;
unsigned char g_credits_new;
unsigned short g_scene_number;
short g_scene_number_before;
unsigned char g_8C27CB68[4];
unsigned char g_player_states[4];
unsigned char g_sides_count;
char g_8C27CB71;
unsigned char g_continues_used[4];
unsigned char g_8C27CB76[2];            /* nothing refers to it */
short g_round_timer[6];
long g_frame_count;
unsigned char g_8C27CB88[4];            /* nothing refers to it */
long g_round_end_wait;
long g_round_frames;
unsigned long g_frame_start;
long g_round_load_step;
short g_8C27CB9C;
unsigned char g_8C27CB9E[6];            /* nothing refers to it */
PLAYER g_teams[1];
unsigned char g_second_team[1512];
unsigned char g_name_entry_wanted[4];
unsigned char g_fade_flags;
float g_fade_level;
unsigned char g_8C27D390;
short g_round_balance;
unsigned char g_round_won_by;
unsigned long g_8C27D398;
unsigned long g_8C27D39C;
unsigned char g_8C27D3A0[4];            /* nothing refers to it */
RNDPOS g_script_area;

void level_from_setting(void)
{
    switch (g_setting_wins_limit) {
    case 0:
        g_wins_limit = -1;
        break;
    case 1:
        g_wins_limit = 10;
        break;
    case 2:
        g_wins_limit = 20;
        break;
    case 3:
        g_wins_limit = 30;
        break;
    case 4:
        g_wins_limit = 1;
        break;
    }
}

void combo_moves_clear(long n)
{
    long i;
    PLAYER *p;

    p = &g_teams[n];
    for (i = 0; i < 11; i++) {
        p->h[i].w0 = 0;
        p->h[i].w2 = 0;
        p->h[i].w4 = 0;
    }
}

void player_counts_clear(long n)
{
    long i;
    PLAYER *p;

    p = &g_teams[n];
    p->b492 = 255;
    p->w452 = 0;
    for (i = 0; i < 5; i++) {
        p->l428[i] = 0;
    }
    p->l416 = 0;
    p->l420 = 0;
    p->l424 = 0;
    p->l420 = 0;
    p->l424 = 0;
    for (i = 0; i < 5; i++) {
        p->l428[i] = 0;
    }
    p->w454 = 0;
    p->w456 = 0;
    p->w458 = 0;
    p->w460 = 0;
    p->w462 = 0;
    p->w464 = 0;
    p->w466 = 0;
    p->w468 = 0;
    p->w470 = 0;
    p->w472 = 0;
    p->w474 = 0;
    for (i = 0; i < 2; i++) {
        p->w476[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        p->w480[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        p->w484[i] = 0;
    }
    p->b492 = 0;
}

void players_nothing(void)
{
    unsigned char i;

    for (i = 0; i < 4; i++) {
        player_nothing(i);
    }
}

void player_nothing(unsigned char n)
{
}

void player_nothing_b(long a, unsigned char b)
{
}

void player_nothing_c(unsigned char n)
{
}

/* a player's record, as new */
void player_reset(long n)
{
    long unused;
    long i;
    long j;
    PLAYER *p;
    PLCHAR *c;

    p = &g_teams[n];
    p->b0 = 0;
    p->on_floor = 0;
    p->b2 = 0;
    p->b3 = 0;
    p->b4 = 255;
    p->won = 255;
    p->hits = 0;
    p->b8 = 0;
    p->b9 = 0;
    p->l12 = 0;
    p->b16 = 0;
    p->script_flags = 0;
    p->wins = 0;
    p->w22 = 0;
    p->w24 = 0;
    p->w26 = 0;
    p->score = 0;
    p->combo_bonus = 0;
    p->score_total = 0;
    p->b80 = 0;
    p->members = 3;
    p->won_how = 0;
    p->floor_task = 0;
    p->side_task = 0;
    for (i = 0; i < 4; i++) {
        p->w28[i] = 0;
    }
    p->w36 = 0;
    p->w38 = 0;
    for (i = 0; i < 3; i++) {
        c = &p->c[i];
        c->b0 = 255;
        c->b1 = 255;
        c->b2 = 255;
        c->b3 = 255;
        c->b4 = 255;
        c->b5 = 255;
        c->b6 = 255;
        c->b7 = 255;
        c->w8 = 0;
        c->w10 = 0;
        c->w12 = -1;
        c->w14 = -1;
        c->b16 = 255;
        c->b17 = 255;
        c->l20 = 0;
        c->b24 = 0;
        c->b25 = 0;
        c->w26 = 0;
        c->w28 = 0;
        p->order[i] = 255;
        p->controls[i] = 0;
        p->tasks[i] = 0;
        p->afterimages[i] = 0;
    }
    for (j = 0; j < 6; j++) {
        p->helper_controls[j] = 0;
        p->helpers[j] = 0;
    }
    for (j = 0; j < 8; j++) {
        p->bullet_controls[j] = 0;
        p->bullets[j] = 0;
    }
    for (j = 0; j < 2; j++) {
        p->gauge[j] = 0;
        p->b64[j] = 0;
    }
    combo_moves_clear(n);
    player_counts_clear(n);
    p->special_finishes = 0;
    p->l500 = 0;
}

void player_out(long n)
{
    PLAYER *p;

    p = &g_teams[n];
    p->played_by = 0;
    player_reset(n);
}

/* all four, as new */
void players_reset(void)
{
    long i;
    long unused;
    long unused2;

    for (i = 0; i < 4; i++) {
        g_8C27CB68[i] = 0;
        g_player_states[i] = 0;
        g_continues_used[i] = 0;
        player_out(i);
    }
}

/* a set of numbered flags, 32 to a long */
long bit_is_set(unsigned long *bits, unsigned short n)
{
    long bit;
    unsigned long word;

    bit = n % 32;
    word = n >> 5;
    if (bits[word] & (1 << bit)) {
        return 1;
    } else {
        return 0;
    }
}

void bit_set(unsigned long *bits, unsigned short n)
{
    long bit;
    unsigned long word;

    bit = n % 32;
    word = n >> 5;
    bits[word] |= 1 << bit;
}

void bit_clear(unsigned long *bits, unsigned short n)
{
    long bit;
    unsigned long word;

    bit = n % 32;
    word = n >> 5;
    bits[word] &= ~(1 << bit);
}

/* timing a stretch of code */
void stopwatch_start(void)
{
    g_8C27D398 = syTmrGetCount();
}

void stopwatch_stop(void)
{
    g_8C27D39C = syTmrGetCount();
}

void stopwatch_print(void)
{
    unsigned long t;

    t = syTmrDiffCount(g_8C27D398, g_8C27D39C);
    t = syTmrCountToMicro(t);
    njPrint(0x10001, "TIME : %dus", t);
}

/* milliseconds since the frame's mark */
float frame_time_ms(void)
{
    unsigned long now;
    unsigned long d;
    float r;

    now = syTmrGetCount();
    d = syTmrDiffCount(g_frame_start, now);
    d = syTmrCountToMicro(d);
    r = (float)d / 1000.0f;
    return r;
}

/* go to another part of the game */
void scene_number_set(short n)
{
    g_scene_number_before = g_scene_number;
    g_scene_number = n;
    g_scene_ending = 0;
}

/* something that must not happen: stop here */
void halt(void)
{
    long x;

    x = 1;
    while (x) {
    }
}

/* 8.8 fixed point to float */
float fixed8_to_float(unsigned short n)
{
    float r;
    unsigned char b[2];

    b[0] = n >> 8;
    b[1] = n;
    r = (float)b[1] / 256.0f + (float)b[0];
    return r;
}

/* float to 16.16 */
long to_fixed(float f)
{
    long r;

    r = f * 65536.0f;
    return r;
}

/* 16.16 to float */
float fixed_to_float(long n)
{
    float r;
    long unused;

    r = (float)n / 65536.0f;
    return r;
}

/* a signed 8.8 number as a signed 16.8 one */
long fixed8_widen(short n)
{
    long r;

    r = n << 8;
    if (n < 0) {
        r |= 0xFF000000;
    }
    return r;
}

void board_error_restart(TASK *t);
void coin_error_show(TASK *t);

void board_error_start(TASK *t)
{
    tasks_clear();
    sounds_cut_all();
    njSetBackColor(0, 0, 0);
    scene_number_set(5);
    task_set(board_error_restart, t);
}

void board_error_restart(TASK *t)
{
    sxSysStop();
    game_reset_keep_screen();
    task_set(scene_after_stage, t);
    return;
}

/* the coin mechanism failed */
void coin_error_start(TASK *t)
{
    tasks_clear();
    sounds_cut_all();
    njSetBackColor(0, 0, 0);
    scene_number_set(6);
    fixed_font_palette();
    task_set(coin_error_show, t);
}

void coin_error_show(TASK *t)
{
    fixed_font_color(-1);
    fixed_font_print(15, 16, "COIN ERROR");
}

void players_state_keep(void)
{
    unsigned char i;

    for (i = 0; i < g_sides_count; i++) {
        g_8C27CB68[i] = g_player_states[i];
    }
}

void continue_count(unsigned char n)
{
    if ((1 << n) & g_sides_out) {
        g_continues_used[n]++;
    }
}

void other_player_mark(unsigned char n)
{
    unsigned char b;

    if ((g_sides_out & 3) == 3) {
        b = g_sides_out;
        b &= ~(1 << n);
        g_join_notices |= b;
    }
}

/* once a frame: count the time of those playing and tell the board who is playing */
void play_time_frame(void)
{
    SX_SETTING set;
    char cr[48];
    unsigned char i;
    unsigned char j;
    unsigned char st;
    PLAYER *p;

    sxCreditGetSetting(&set);
    sxCreditGet(cr);
    for (j = 0; j < 4; j++) {
        if ((1 << j) & g_sides_playing) {
            p = &g_teams[j];
            if (p->l416 < 0xFFFFFFFF) {
                p->l416++;
            } else {
                p->l416 = 0xFFFFFFFF;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        st = g_player_states[i];
        if (set.b1 == 0) {
            if (g_player_states[i] != g_8C27CB68[i]) {
                switch (st) {
                case 0:
                    break;
                case 1:
                    sxSysCountStart();
                    sxCreditSetFlag(0, 4);
                    break;
                case 2:
                    sxCreditSetFlag(1, 4);
                    break;
                case 3:
                    sxCreditSetFlag(0, 4);
                    break;
                case 4:
                    sxCreditSetFlag(0, 4);
                    break;
                }
            }
        } else {
            if (g_player_states[i] != g_8C27CB68[i]) {
                switch (st) {
                case 0:
                    break;
                case 1:
                    sxSysCountStart();
                    sxCreditSetFlag(0, i);
                    break;
                case 2:
                    sxCreditSetFlag(1, i);
                    break;
                case 3:
                    sxCreditSetFlag(0, i);
                    break;
                case 4:
                    sxCreditSetFlag(0, i);
                    break;
                }
            }
        }
    }
}

void players_all_out(void)
{
    long i;

    if (g_sides_playing) {
        g_sides_out = g_sides_playing;
    }
    g_sides_playing = 0;
    g_sides_new = 0;
    g_8C27CB61 = 0;
    for (i = 0; i < g_sides_count; i++) {
        g_teams[i].played_by = 0;
    }
}

void players_state_reset(void)
{
    unsigned char i;

    for (i = 0; i < g_sides_count; i++) {
        player_state0(i);
    }
}

void players_out_state2(void)
{
    unsigned char i;

    for (i = 0; i < g_sides_count; i++) {
        if ((1 << i) & g_sides_out) {
            g_join_notices &= ~(1 << i);
            g_join_notices &= ~(1 << (i + 2));
            player_state2(i);
        }
    }
}

void players_out_state3(void)
{
    unsigned char i;

    for (i = 0; i < g_sides_count; i++) {
        if ((1 << i) & g_sides_out) {
            g_join_notices &= ~(1 << i);
            g_join_notices &= ~(1 << (i + 2));
            player_state3(i);
        }
    }
}

/* a player's state for the board: 0 out, 2 and 3 playing */
void player_state0(unsigned char n)
{
    g_player_states[n] = 0;
    g_sides_out &= ~(1 << n);
}

void player_state2(unsigned char n)
{
    g_player_states[n] = 2;
}

void player_state3(unsigned char n)
{
    g_player_states[n] = 3;
}

void join_allow(void)
{
    g_credits_hidden &= 0xFC;
    g_join_forbidden &= 0xFC;
}

void join_allow_side(unsigned char n)
{
    unsigned char m;

    g_credits_hidden &= 0xFC;
    m = 1 << n;
    g_join_forbidden &= ~m;
}

void join_allow_quiet(void)
{
    g_credits_hidden |= 2;
    g_credits_hidden &= 0xFE;
    g_join_forbidden &= 0xFC;
}

void join_allow_side_quiet(unsigned char n)
{
    unsigned char m;

    g_credits_hidden |= 2;
    g_credits_hidden &= 0xFE;
    m = 1 << n;
    g_join_forbidden &= ~m;
}

void join_forbid(void)
{
    g_credits_hidden &= 0xFC;
    g_join_forbidden |= 3;
}

void join_forbid_quiet(void)
{
    g_credits_hidden |= 2;
    g_credits_hidden &= 0xFE;
    if ((g_scene_number & 0xFF00) == 0x300) {
        g_join_forbidden |= 3;
    }
}

/* give a new record to those who asked for one */
void players_give_records(void)
{
    long i;

    for (i = 0; i < 4; i++) {
        if ((1 << i) & g_sides_new) {
            player_reset(i);
            g_sides_new &= ~(1 << i);
        }
    }
}

void player_count_win_kind(long n)
{
    long unused;
    PLAYER *p;

    p = &g_teams[n];
    p->w28[p->won_how]++;
}

void player_count_member(long n, long who)
{
    long unused;
    PLAYER *p;

    p = &g_teams[n];
    if (p->on_floor == who) {
        p->w36++;
    } else {
        p->w38++;
    }
}

/* count how a round ended for the fighter's player */
void player_count_round(FTR *o, long win)
{
    long unused;
    PLAYER *p;
    long k;
    long port;
    long b;

    k = 0;
    port = (o->id & 12) >> 2;
    b = o->b1258;
    p = &g_teams[port];
    if (win) {
        switch (o->b1004) {
        case 0:
        case 16:
        case 32:
            k = 2;
            break;
        case 48:
            k = 4;
            break;
        case 64:
            k = 6;
            break;
        case 80:
            k = 8;
            break;
        case 96:
            k = 10;
            break;
        }
    } else {
        switch (o->b1004) {
        case 0:
        case 16:
        case 32:
            if ((b & 3) == 0) {
                k = 0;
            } else {
                k = 1;
            }
            break;
        case 48:
            k = 3;
            break;
        case 64:
            k = 5;
            break;
        case 80:
            k = 7;
            break;
        case 96:
            k = 9;
            break;
        }
    }
    p->h[k].w0++;
    p->h[k].w2 = p->hits;
}

/* compare n bytes */
char memory_compare(char *a, char *b, unsigned char n)
{
    char *pa;
    char *pb;

    pa = a;
    pb = b;
    while (*pa == *pb) {
        pa++;
        pb++;
        if (--n <= 0) {
            return 0;
        }
    }
    return *pa - *pb;
    return 0;
}

void partner_frame(TASK *t)
{
    FTR *o;
    short w;

    o = t->l16;
    o->fl[2] &= 0xFDFFFFFF;
    o->fl2[0] &= ~32;
    o->fl2[0] &= ~128;
    fighter_check_facing(o);
    partner_throws_frame(o);
    if (o->end_flags & 0x8000) {
        bullet_control_end(t);
        return;
    }
    w = script_wait_action(o);
    if (w != -1) {
        o->new_action = w;
        action_start_own(o);
    }
    if (o->queued_action != 0xFFFF) {
        o->new_action = o->queued_action;
        action_start_own(o);
    }
}

/* the state of a fighter's script, as new */
void script_state_clear(FTR *o)
{
    unsigned char i;
    INPUTS *q;

    q = &o->in;
    o->queued_action = 0xFFFF;
    q->w74 = 0;
    for (i = 0; i < 13; i++) {
        q->w36[i] = 0;
    }
    q->l32 = 0;
    for (i = 0; i < 4; i++) {
        q->w22[i] = 0;
    }
    q->b72 = 3;
    q->l8 = 0;
    q->w64 = 0;
    q->w66 = 0;
    q->l12 = 0;
    q->l0 = 0;
    q->l4 = 0;
    q->w62 = 0;
    q->w20 = 0;
    for (i = 0; i < 2; i++) {
        q->w16[i] = 0;
    }
    q->w68 = 0;
    q->w70 = 0;
    q->w124 = 0;
    for (i = 0; i < 8; i++) {
        q->t[i].a = 0;
        q->t[i].b = 0;
        q->t[i].c = 0;
    }
    for (i = 0; i < 2; i++) {
        q->l128[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        q->l136[i] = 0;
    }
}

/* the same, keeping what is being held */
void script_state_restart(FTR *o)
{
    long i;
    INPUTS *q;

    q = &o->in;
    o->queued_action = 0xFFFF;
    q->b72 = 3;
    q->l8 = 0;
    q->l12 = 0;
    q->w62 = 0;
    q->w64 = 0;
    q->w66 = 0;
    q->w68 = 0;
    q->w70 = 0;
    for (i = 0; i < 13; i++) {
        q->w36[i] = 0;
    }
    q->l32 = 0;
    q->w124 = 0;
    for (i = 0; i < 8; i++) {
        q->t[i].a = 0;
        q->t[i].b = 0;
        q->t[i].c = 0;
    }
}

void script_state_restart2(FTR *o)
{
    unsigned char i;
    INPUTS *q;
    FTR *o2;

    o2 = o;
    q = &o->in;
    o->queued_action = 0xFFFF;
    q->w74 = 0;
    for (i = 0; i < 13; i++) {
        q->w36[i] = 0;
    }
    q->l32 = 0;
    for (i = 0; i < 4; i++) {
        q->w22[i] = 0;
    }
    q->b72 = 3;
    q->l8 = 0;
    q->w64 = 0;
    q->w66 = 0;
    q->l12 = 0;
    q->l0 = 0;
    q->l4 = 0;
    q->w62 = 0;
    q->w20 = 0;
    for (i = 0; i < 2; i++) {
        q->w16[i] = 0;
    }
    q->w68 = 0;
    q->w70 = 0;
    q->w124 = 0;
    for (i = 0; i < 8; i++) {
        q->t[i].a = 0;
        q->t[i].b = 0;
        q->t[i].c = 0;
    }
    for (i = 0; i < 2; i++) {
        q->l128[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        q->l136[i] = 0;
    }
}

void script_state_mark(FTR *o)
{
    o->in.l8 = o->in.l12;
    o->in.b72 &= ~4;
    o->in.b72 |= 2;
    o->in.w20 = 0;
}

unsigned short *character_script_table(short id, long a);

/* the n-th entry of one of a character's tables */
char *character_script_entry(short id, long a, long n)
{
    char *q;
    unsigned short *p;
    unsigned short cnt;
    unsigned long off;

    p = character_script_table(id, a);
    cnt = *p++;
    off = p[n];
    p += cnt;
    q = (char *)p;
    q += off;
    return q;
}

void action_start_plain(FTR *o);
void partner_follow(FTR *o, long a);
void motion_hold_flags(FTR *o, TASK *t);
long script_body_frame(unsigned short *p, FTR *o, TASK *t);
void script_waits_restart(FTR *o);
unsigned short *character_script(unsigned long fl, short id, unsigned char b);
void bullet_end(TASK *t);
void effect_end(TASK *t);
FTR *fighter_owner(FTR *o);
typedef struct {
    short x;
    short y;
} POINT;
/* the stage now (stage.c) */
typedef struct {
    char b0;
    char b1;
    unsigned short w;           /* 2: width */
    unsigned short h;           /* 4: height */
    short hw;
    short hh;
    POINT centre;
    short top;                  /* 14 */
    short bottom;
    short left;
    short right;
    char pad22[2];
    unsigned char *data;
    unsigned char *mdata;
} STAGE;
extern STAGE g_stage;
unsigned short stage_size_passed(FTR *o);
unsigned short stage_edges_passed(FTR *o);
unsigned short screen_edges_passed(FTR *o);
TASK *helper_body_task(unsigned long fl, unsigned char b);
FTR *fighter_of(unsigned long fl);
long (*g_script_commands[157])(unsigned short *p, FTR *o, TASK *t);

/* a fighter's task while the machine drives it: run its script */
void script_fighter_frame(TASK *t)
{
    unsigned char i;
    MOTST *st;
    FTR *o;
    FTR *other;
    long unused;
    unsigned short *p;
    unsigned short cmd;
    unsigned short hist[32];
    unsigned short n;
    long r;
    unsigned short w30;
    char *p24;
    unsigned long cnt;
    long l16;
    long unused2;
    long unused3;
    long b;
    short w;

    w30 = 0xFFFF;
    p24 = 0;
    l16 = 0;
    o = t->l16;
    if (o->id & 0x01803000) {
        fighter_check_facing(o);
        w = script_wait_action(o);
        if (w != -1) {
            o->new_action = w;
            action_start_plain(o);
        } else if (o->queued_action != 0xFFFF) {
            o->new_action = o->queued_action;
            o->queued_action = 0xFFFF;
            action_start_plain(o);
        }
    }
    if (o->id & 0x01E03C00) {
        if (t->w32 == 0) {
            partner_follow(o, o->l1524);
        }
    }
    motion_hold_flags(o, t);
    o->in.b72 &= 31;
    if (o->mot.l8 & 0x49200) {
        script_body_frame(0, o, t);
    } else if ((o->fl[2] & 0x08000000) && !(o->fl2[0] & 32)) {
        script_body_frame(0, o, t);
    } else {
        o->in.b72 |= 32;
        o->queued_action = 0xFFFF;
        st = &o->mot;
        b = o->in.b72;
        script_waits_restart(o);
        if (o->in.b72 & 1) {
            p24 = (char *)character_script(o->id, o->chr, o->form);
            cnt = *(unsigned short *)p24;
            if (o->action < cnt) {
                p24 += 4;
                p24 += o->action * 4;
                p24 += 2;
                w30 = *(unsigned short *)p24;
                o->w1154 = w30;
            }
            o->in.l8 = (unsigned short *)character_script_entry(o->chr, o->id, o->w1154);
            o->in.l12 = o->in.l8;
            o->in.b72 &= 254;
            o->in.w20 = 0;
        }
        o->in.w16[0]++;
        o->in.l32 = 0;
        o->in.w124 = 0;
        o->in.l128[0] = 0;
        o->in.l128[1] = 0;
        for (i = 0; i < 32; i++) {
            hist[i] = 0xFFFF;
        }
        n = 0;
        p = o->in.l8;
        for (;;) {
            cmd = *p++;
            if (cmd == 0xFFFF) {
                break;
            }
            if ((cmd & 0xF000) == 0xA000) {
                cmd &= 0xFFF;
            } else {
                halt();
            }
            r = g_script_commands[cmd](p, o, t);
            p += r & 15;
            if ((r & 240) == 32) {
                if (o->id & 0x600C00) {
                    bullet_end(t);
                } else if (o->id & 0x01803000) {
                    effect_end(t);
                }
                return;
            }
            if ((r & 240) == 16) {
                break;
            }
            hist[n] = cmd;
            n++;
            if (n >= 32) {
                n = 31;
                for (i = 1; i < 32; i++) {
                    hist[i - 1] = hist[i];
                }
            }
        }
        o->in.w20++;
    }
    if (o->id & 0x300) {
        o->b1001 = 0;
    } else if (o->id & 0x608C00) {
        other = fighter_owner(o);
        other->b1001 |= o->b1001;
    }
    return;
}

/* where a fighter is out of: the screen (1-8), the stage (16-128), the stage and its size */
unsigned short all_edges_passed(FTR *o)
{
    unsigned short r;

    r = 0;
    r = stage_edges_passed(o) | screen_edges_passed(o) | stage_size_passed(o);
    if (!(r & 240)) {
        o->in.b72 |= 8;
    }
    if (!(r & 15)) {
        o->in.b72 |= 16;
    }
    return r;
}

unsigned short stage_size_passed(FTR *o)
{
    unsigned short r;

    r = 0;
    if (o->y < g_stage.top - g_stage.h) {
        r |= 0x1000;
    }
    if (o->y > g_stage.bottom + g_stage.h) {
        r |= 0x2000;
    }
    if (o->x < g_stage.left - g_stage.w) {
        r |= 0x4000;
    }
    if (o->x > g_stage.right + g_stage.w) {
        r |= 0x8000;
    }
    return r;
}

unsigned short stage_edges_passed(FTR *o)
{
    unsigned short r;

    r = 0;
    if (o->y < g_stage.top) {
        r |= 16;
    }
    if (o->y > g_stage.bottom) {
        r |= 32;
    }
    if (o->x < g_stage.left) {
        r |= 64;
    }
    if (o->x > g_stage.right) {
        r |= 128;
    }
    return r;
}

unsigned short screen_edges_passed(FTR *o)
{
    unsigned short r;

    r = 0;
    if (o->y < g_view_top) {
        r |= 1;
    }
    if (o->y > g_view_bottom) {
        r |= 2;
    }
    if (o->x < g_view_left) {
        r |= 4;
    }
    if (o->x > g_view_right) {
        r |= 8;
    }
    return r;
}

/* the fighter a helper belongs to */
FTR *fighter_owner(FTR *o)
{
    TASK *q;
    FTR *r;

    if (o->id & 0x01E00000) {
        q = helper_body_task(o->id, o->helper_slot);
        r = q->l16;
    } else {
        r = fighter_of(o->id);
    }
    return r;
}

TASK *member_task_of(unsigned long fl);
TASK *effect_start(TASK *parent, unsigned long fl, void (*fn)(TASK *t), short a, short b, FTR *o);
float depth_next(unsigned long fl, unsigned char row);

/* make something that runs a script: a helper of a fighter's, in front of it or behind */
long helper_object_start(short act, short front, unsigned short kind, short a, short b, FTR *o)
{
    TASK *nt;
    FTR *n;
    TASK *parent;

    if (o->id & 0x01E08000) {
        parent = helper_body_task(o->id, o->helper_slot);
        if (front) {
            nt = effect_start(parent, 0x01000000, script_fighter_frame, a, b, o);
        } else {
            nt = effect_start(parent, 0x00800000, script_fighter_frame, a, b, o);
        }
    } else {
        parent = member_task_of(o->id);
        if (front) {
            nt = effect_start(parent, 0x2000, script_fighter_frame, a, b, o);
        } else {
            nt = effect_start(parent, 0x1000, script_fighter_frame, a, b, o);
        }
    }
    if (nt) {
        n = nt->l16;
        n->new_action = act;
        n->in.l0 = a;
        n->in.l4 = b;
        switch (kind) {
        case 0:
            if (o->id & 0x300) {
                n->b8 = 1;
            } else {
                n->b8 = o->b8;
            }
            n->z = depth_next(n->id, n->b8);
            break;
        case 1:
            if (o->id & 0x300) {
                n->b8 = 130;
            } else {
                n->b8 = o->b8 | 128;
            }
            n->z = depth_next(n->id, n->b8);
            break;
        case 2:
            n->b8 = 3;
            n->z = depth_next(n->id, n->b8);
            break;
        case 3:
            n->b8 = 4;
            n->z = depth_next(n->id, n->b8);
            break;
        case 4:
            n->b8 = 5;
            n->z = depth_next(n->id, n->b8);
            break;
        case 5:
            n->b8 = 6;
            n->z = depth_next(n->id, n->b8);
            break;
        default:
            break;
        }
        action_start_plain(n);
        return 1;
    }
    return 0;
}

/* the same for one that takes hits: it gets the task that ends it too */
TASK *bullet_start(TASK *parent, unsigned long fl, void (*end)(TASK *t), void (*fn)(TASK *t), short a, short b, FTR *o);

long helper_object_start_hitting(short act, short front, unsigned short kind, short a, short b, short c, FTR *o)
{
    TASK *nt;
    FTR *n;
    FTR *pf;
    TASK *parent;

    if (o->id & 0x01E08000) {
        parent = helper_body_task(o->id, o->helper_slot);
        if (front) {
            nt = bullet_start(parent, 0x00400000, partner_frame, script_fighter_frame, a, b, o);
        } else {
            nt = bullet_start(parent, 0x00200000, partner_frame, script_fighter_frame, a, b, o);
        }
    } else {
        parent = member_task_of(o->id);
        if (front) {
            nt = bullet_start(parent, 0x800, partner_frame, script_fighter_frame, a, b, o);
        } else {
            nt = bullet_start(parent, 0x400, partner_frame, script_fighter_frame, a, b, o);
        }
    }
    if (nt) {
        n = nt->l16;
        n->new_action = act;
        n->in.l0 = a;
        n->in.l4 = b;
        n->b1520 = c;
        switch (kind) {
        case 0:
            if (o->id & 0x300) {
                n->b8 = 1;
            } else {
                n->b8 = o->b8;
            }
            n->z = depth_next(n->id, n->b8);
            break;
        case 1:
            if (o->id & 0x300) {
                n->b8 = 130;
            } else {
                n->b8 = o->b8 | 128;
            }
            n->z = depth_next(n->id, n->b8);
            break;
        case 2:
            n->b8 = 3;
            n->z = depth_next(n->id, n->b8);
            break;
        case 3:
            n->b8 = 4;
            n->z = depth_next(n->id, n->b8);
            break;
        case 4:
            n->b8 = 5;
            n->z = depth_next(n->id, n->b8);
            break;
        case 5:
            n->b8 = 6;
            n->z = depth_next(n->id, n->b8);
            break;
        default:
            break;
        }
        n->fl2[2] |= 32;
        action_start_own(n);
        n->b1000 = 0;
        pf = parent->l16;
        n->b1001 = pf->b1000;
        return 1;
    }
    return 0;
}

/* the angle of a direction, in degrees, by its quarter */
float angle_of(float x, float y)
{
    long q;
    float r;

    q = 0;
    if (x < 0.0f && y >= 0.0f) {
        q = 1;
    } else if (x < 0.0f && y < 0.0f) {
        q = 2;
    } else if (x >= 0.0f && y < 0.0f) {
        q = 3;
    }
    switch (q) {
    case 0:
        r = (float)(long)(atan(njAbs(y) / njAbs(x)) * 10430.3809f) * 0.0054931640625f;
        break;
    case 1:
        r = -((float)(long)(atan(njAbs(y) / njAbs(x)) * 10430.3809f) * 0.0054931640625f) + 180.0f;
        break;
    case 2:
        r = (float)(long)(atan(njAbs(y) / njAbs(x)) * 10430.3809f) * 0.0054931640625f + 180.0f;
        break;
    case 3:
        r = -((float)(long)(atan(njAbs(y) / njAbs(x)) * 10430.3809f) * 0.0054931640625f) + 360.0f;
        break;
    }
    return r;
}

/* an angle as the one in its first quarter */
float angle_first_quarter(float a)
{
    long q;
    float r;

    q = 0;
    if (a <= 90.0f) {
        q = 0;
        r = a;
    } else if (a <= 180.0f) {
        q = 1;
        r = 180.0f - a;
    } else if (a <= 270.0f) {
        r = a + -180.0f;
        q = 2;
    } else if (a <= 320.0f) {
        q = 3;
        r = 360.0f - a;
    }
    return r;
}

/* its quarter */
long angle_quarter(float a)
{
    long q;

    q = 0;
    if (a <= 90.0f) {
        q = 0;
    } else if (a <= 180.0f) {
        q = 1;
    } else if (a <= 270.0f) {
        q = 2;
    } else if (a <= 320.0f) {
        q = 3;
    }
    return q;
}

/* an angle brought into 0-360 */
float angle_wrap(float a)
{
    float r;

    r = a;
    if (a >= 360.0f) {
        r = a - (float)((long)(a / 360.0f) * 360);
    }
    if (a < 0.0f) {
        r = a - (float)((long)(a / 360.0f) * 360) + 360.0f;
    }
    return r;
}

float njSqrt(float f);

/* set something going toward its target */
long aim_at_target(FTR *o, TASK *t)
{
    long unused;
    float speed;
    float v;
    float k;
    float dist;
    long fl;
    long l20;
    short tx;
    short ty;
    float dx;
    float dy;
    float vx;
    float vy;

    tx = o->tx;
    ty = o->ty;
    l20 = o->l104 << 1;
    speed = (float)(short)(l20 >> 16);
    speed += (float)(unsigned short)l20 / 65536.0f;
    dx = (float)(tx - o->x);
    dy = (float)(ty - o->y);
    if (dx == 0.0f && dy == 0.0f) {
        o->vx = 0;
        o->vy = 0;
    } else {
        dist = njSqrt(dx * dx + dy * dy);
        if (dist != 0.0f) {
            fl = o->flips;
            if (dist <= speed) {
                speed = dist;
            }
            k = speed / dist;
            vx = k * dx / 2.0f;
            vy = dy * k / 2.0f;
            if (fl & 2) {
                v = vx;
            } else {
                v = -vx;
            }
            o->vx = to_fixed(v);
            if (fl & 1) {
                v = vy;
            } else {
                v = -vy;
            }
            o->vy = to_fixed(v);
        } else {
            o->vx = 0;
            o->vy = 0x10000;
        }
    }
    o->ang = angle_of(dx, dy);
    o->l32 = 0;
    o->l36 = 0;
    o->b48 = 0;
    o->b49 = 0;
    switch (o->b100) {
    case 0:
        break;
    case 1:
        o->vy = 0;
        break;
    case 2:
        o->vx = 0;
        break;
    }
    return 0;
}

float njCos(long a);
float njSin(long a);

/* turn something toward its target, no more than it may turn at once */
long turn_to_target(FTR *o, TASK *t)
{
    long unused;
    float speed;
    float v;
    long fl;
    short tx;
    short ty;
    float dx;
    float dy;
    long l36;
    float dist;
    float want;
    float d[2];
    float a16;
    float hi;
    float lo;
    long unused2;
    long q;

    q = 0;
    tx = o->tx;
    ty = o->ty;
    l36 = o->l104 << 1;
    speed = (float)(short)(l36 >> 16);
    speed += (float)(unsigned short)l36 / 65536.0f;
    dx = (float)(tx - o->x);
    dy = (float)(ty - o->y);
    want = angle_of(dx, dy);
    d[0] = o->ang - want;
    d[1] = want - o->ang;
    hi = angle_wrap(o->ang + o->turn2);
    if (want <= hi) {
        lo = angle_wrap(o->ang + o->turn);
        if (want <= lo) {
            dist = njSqrt(dx * dx + dy * dy);
            if (dist != 0.0f) {
                fl = o->flips;
                if (dist <= speed) {
                    speed = dist;
                }
                if (fl & 2) {
                    v = dx / dist * speed / 2.0f;
                } else {
                    v = -(dx / dist * speed / 2.0f);
                }
                o->vx = to_fixed(v);
                if (fl & 1) {
                    v = dy / dist * speed / 2.0f;
                } else {
                    v = -(dy / dist * speed / 2.0f);
                }
                o->vy = to_fixed(v);
            } else {
                o->vx = 0;
                o->vy = 0x10000;
            }
            o->ang = angle_of(dx, dy);
        } else {
            a16 = angle_first_quarter(lo);
            q = angle_quarter(lo);
            dx = speed * njCos((long)a16);
            dy = speed * njSin((long)a16);
            switch (q) {
            case 0:
                break;
            case 1:
                dx = -dx;
                break;
            case 2:
                dx = -dx;
                dy = -dy;
                break;
            case 3:
                dy = -dy;
                break;
            }
            fl = o->flips;
            if (fl & 2) {
                v = dx;
            } else {
                v = -dx;
            }
            o->vx = to_fixed(v);
            if (fl & 1) {
                v = dy;
            } else {
                v = -dy;
            }
            o->vy = to_fixed(v);
            o->ang = lo;
        }
    }
    hi = angle_wrap(o->ang - o->turn2);
    if (hi <= want) {
        lo = angle_wrap(o->ang - o->turn);
        if (lo <= want) {
            dist = njSqrt(dx * dx + dy * dy);
            if (dist != 0.0f) {
                fl = o->flips;
                if (dist <= speed) {
                    speed = dist;
                }
                if (fl & 2) {
                    v = dx / dist * speed / 2.0f;
                } else {
                    v = -(dx / dist * speed / 2.0f);
                }
                o->vx = to_fixed(v);
                if (fl & 1) {
                    v = dy / dist * speed / 2.0f;
                } else {
                    v = -(dy / dist * speed / 2.0f);
                }
                o->vy = to_fixed(v);
            } else {
                o->vx = 0;
                o->vy = 0x10000;
            }
            o->ang = angle_of(dx, dy);
        } else {
            a16 = angle_first_quarter(lo);
            q = angle_quarter(lo);
            dx = speed * njCos((long)a16);
            dy = speed * njSin((long)a16);
            switch (q) {
            case 0:
                break;
            case 1:
                dx = -dx;
                break;
            case 2:
                dx = -dx;
                dy = -dy;
                break;
            case 3:
                dy = -dy;
                break;
            }
            fl = o->flips;
            if (fl & 2) {
                v = dx;
            } else {
                v = -dx;
            }
            o->vx = to_fixed(v);
            if (fl & 1) {
                v = dy;
            } else {
                v = -dy;
            }
            o->vy = to_fixed(v);
            o->ang = lo;
        }
    }
    o->l32 = 0;
    o->l36 = 0;
    o->b48 = 0;
    o->b49 = 0;
    switch (o->b100) {
    case 0:
        break;
    case 1:
        o->vy = 0;
        break;
    case 2:
        o->vx = 0;
        break;
    }
    return 0;
}
extern LIMITS g_stage_limits;       /* the stage's limits for these */
TASK *rival_task_of(unsigned long fl);
extern long (*g_8C131A70[])(FTR *o);

/* going down and within m of the bottom (of the stage or of the screen) */
long near_bottom(FTR *o, short stage, unsigned short m)
{
    if (o->vy < 0) {
        if (stage) {
            if (o->y >= g_stage_limits.bottom - m) {
                return 1;
            }
        } else {
            if (o->y >= g_screen_limits.bottom - m) {
                return 1;
            }
        }
    }
    return 0;
}

/* within m of the edge behind it */
long near_edge_behind(FTR *o, short stage, unsigned short m)
{
    if (o->flips & 2) {
        if (stage) {
            if (o->x <= g_stage_limits.left + m) {
                return 1;
            }
        } else {
            if (o->x <= g_screen_limits.left + m) {
                return 1;
            }
        }
    } else {
        if (stage) {
            if (o->x >= g_stage_limits.right - m) {
                return 1;
            }
        } else {
            if (o->x >= g_screen_limits.right - m) {
                return 1;
            }
        }
    }
    return 0;
}

/* within m of the edge ahead */
long near_edge_ahead(FTR *o, short stage, unsigned short m)
{
    if (o->flips & 2) {
        if (stage) {
            if (o->x >= g_stage_limits.right - m) {
                return 1;
            }
        } else {
            if (o->x >= g_screen_limits.right - m) {
                return 1;
            }
        }
    } else {
        if (stage) {
            if (o->x <= g_stage_limits.left + m) {
                return 1;
            }
        } else {
            if (o->x <= g_screen_limits.left + m) {
                return 1;
            }
        }
    }
    return 0;
}

/* going up and within m of the top */
long near_top(FTR *o, short stage, unsigned short m)
{
    if (o->vy > 0) {
        if (stage) {
            if (o->y <= g_stage_limits.top + m) {
                return 1;
            }
        } else {
            if (o->y <= g_screen_limits.top + m) {
                return 1;
            }
        }
    }
    return 0;
}

/* the other fighter is between it and a point ahead */
long rival_is_between(FTR *o, unsigned short *p)
{
    short w14;
    short d;
    TASK *t;
    FTR *other;
    short unused;
    short x;

    w14 = *p++;
    d = (float)*p++ * o->scale;
    t = rival_task_of(o->id);
    other = t->l16;
    if (o->flips & 2) {
        x = o->x + d;
    } else {
        x = o->x - d;
    }
    if (x < o->x) {
        if (x <= other->x && o->x >= other->x) {
            return 1;
        }
    } else {
        if (o->x <= other->x && x >= other->x) {
            return 1;
        }
    }
    return 0;
}

/* the other fighter is that far ahead (or, with a negative distance, that near) */
long rival_is_at(FTR *o, unsigned short *p)
{
    short w54;
    short d;
    TASK *t;
    FTR *other;
    short dist;
    char unused[40];

    w54 = *p++;
    d = (float)*p++ * o->scale;
    t = rival_task_of(o->id);
    other = t->l16;
    if (o->flips & 2) {
        dist = other->x - o->x;
    } else {
        dist = o->x - other->x;
    }
    if (d < 0) {
        if (dist <= d) {
            return 1;
        }
    } else {
        if (dist >= d) {
            return 1;
        }
    }
    return 0;
}

/* ask for an action, or for the script to end */
long script_ask_action(FTR *o, unsigned short act)
{
    if (act != 0xFFFF) {
        o->queued_action = act;
    } else {
        o->in.b72 |= 4;
    }
    return 1;
}

long script_call(FTR *o, long n)
{
    long r;

    r = g_8C131A70[n](o);
    return 1;
}

/* compare two numbers the way a script asks */
long script_compare(long a, long b, long op)
{
    switch (op) {
    case 0:
        if (a == b) {
            return 1;
        }
        break;
    case 1:
        if (a != b) {
            return 1;
        }
        break;
    case 2:
        if (a > b) {
            return 1;
        }
        break;
    case 3:
        if (a < b) {
            return 1;
        }
        break;
    case 4:
        if (a >= b) {
            return 1;
        }
        break;
    case 5:
        if (a <= b) {
            return 1;
        }
        break;
    case 6:
        return 1;
    default:
        break;
    }
    return 0;
}

void motion_set(unsigned short n, MOTST *st);

/* ---- the script's commands: each gets where its arguments are, the thing and its task, and
 * says how many words it used (and, from 16 up, that the script stops here) ---- */

/* the action to take next */
long script_cmd_action(unsigned short *p, FTR *o, TASK *t)
{
    o->queued_action = *p;
    return 1;
}

long script_cmd_motion(unsigned short *p, FTR *o, TASK *t)
{
    MOTST *st;

    if (o->in.b72 & 2) {
        st = &o->mot;
        motion_set(*p, st);
    }
    return 1;
}

/* make a helper */
long script_cmd_helper(unsigned short *p, FTR *o, TASK *t)
{
    short act;
    short front;
    unsigned short kind;
    short a;
    short b;
    short unused;

    if (o->in.b72 & 2) {
        act = *p++;
        front = *p++;
        kind = *p++;
        a = (float)*p++ * o->scale;
        b = (float)*p++ * o->scale2;
        helper_object_start(act, front, kind, a, b, o);
    }
    return 5;
}

/* make one that takes hits */
long script_cmd_helper_hitting(unsigned short *p, FTR *o, TASK *t)
{
    short act;
    short front;
    unsigned short kind;
    short a;
    short b;
    short c;

    if (o->in.b72 & 2) {
        act = *p++;
        front = *p++;
        kind = *p++;
        a = (float)*p++ * o->scale;
        b = (float)*p++ * o->scale2;
        c = *p++;
        helper_object_start_hitting(act, front, kind, a, b, c, o);
    }
    return 6;
}

/* what the script waits for: which, and its number */
long script_cmd_wait0(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 1;
    o->in.w36[0] = *p++;
    return 1;
}

long script_cmd_wait1(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 2;
    o->in.w36[1] = *p++;
    return 1;
}

long script_cmd_wait2(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 4;
    o->in.w36[2] = *p++;
    return 1;
}

long script_cmd_wait3(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 8;
    o->in.w36[3] = *p++;
    return 1;
}

long script_cmd_none8(unsigned short *p, FTR *o, TASK *t)
{
    return 0;
}

void side_mark_set(unsigned long port, short n);

long script_cmd_side_mark(unsigned short *p, FTR *o, TASK *t)
{
    short n;

    n = *p++;
    side_mark_set((o->id & 12) >> 2, n);
    return 1;
}

long script_cmd_wait4(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 16;
    o->in.w36[4] = *p++;
    return 1;
}

extern unsigned long g_debug_bits[];  /* debug switches: 0x800 draw what the scripts test */
void draw_line_strip(float w, unsigned long col, long a, float *pts, float z, long n);

/* wait for the other fighter between here and a point ahead (the test is made elsewhere;
 * here only the debug drawing of the stretch) */
long script_cmd_wait_rival_between(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    short d;
    TASK *tk;
    FTR *other;
    long unused;
    float pt[10];
    short x;

    o->in.l128[0] |= 1;
    o->in.l136[0] = p;
    act = *p++;
    d = (float)*p++ * o->scale;
    tk = rival_task_of(o->id);
    other = tk->l16;
    if (o->flips & 2) {
        x = o->x + d;
    } else {
        x = o->x - d;
    }
    if (g_debug_bits[0] & 0x800) {
        pt[0] = (float)o->x;
        pt[2] = (float)o->x;
        pt[4] = (float)x;
        pt[6] = (float)x;
        pt[8] = (float)o->x;
        pt[1] = (float)g_stage.top;
        pt[3] = (float)g_stage.bottom;
        pt[5] = (float)g_stage.bottom;
        pt[7] = (float)g_stage.top;
        pt[9] = (float)g_stage.top;
        draw_line_strip(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 2;
}

/* take an action once the other fighter is that far ahead */
long script_cmd_wait_rival_at(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    short d;
    TASK *tk;
    FTR *other;
    short dist;
    float pt[10];

    o->in.l128[0] |= 2;
    o->in.l136[1] = p;
    act = *p++;
    d = (float)*p++ * o->scale;
    tk = rival_task_of(o->id);
    other = tk->l16;
    if (o->flips & 2) {
        dist = other->x - o->x;
    } else {
        dist = o->x - other->x;
    }
    if (d < 0) {
        if (dist <= d) {
            script_ask_action(o, act);
        }
    } else {
        if (dist >= d) {
            script_ask_action(o, act);
        }
    }
    if (g_debug_bits[0] & 0x800) {
        pt[0] = (float)o->x;
        pt[2] = (float)o->x;
        pt[4] = (float)o->x + (float)d * o->scale;
        pt[6] = (float)o->x + (float)d * o->scale;
        pt[8] = (float)o->x;
        pt[1] = (float)o->y;
        pt[3] = (float)o->y + (float)d * o->scale2;
        pt[5] = (float)o->y + (float)d * o->scale2;
        pt[7] = (float)o->y;
        pt[9] = (float)o->y;
        draw_line_strip(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 2;
}

long script_cmd_count_restart(unsigned short *p, FTR *o, TASK *t)
{
    o->in.w16[0] = 0;
    return 0;
}

FTR *rival_of(unsigned long fl);

/* put it at a place counted from its owner, the way the owner faces */
long script_cmd_place_from_owner(unsigned short *p, FTR *o, TASK *t)
{
    short dx;
    short dy;
    FTR *own;

    dx = (float)*p++ * o->scale;
    dy = (float)*p++ * o->scale2;
    own = fighter_owner(o);
    if (own->flips & 2) {
        o->x = own->x + o->in.l0 + dx;
        o->frac_x = 0;
    } else {
        o->x = own->x - o->in.l0 - dx;
        o->frac_x = 0;
    }
    if (own->flips & 1) {
        o->y = own->y + o->in.l4 + dy;
        o->frac_y = 0;
    } else {
        o->y = own->y - o->in.l4 - dy;
        o->frac_y = 0;
    }
    o->base_x = o->x;
    o->base_y = o->y;
    o->in.b72 |= 128;
    return 2;
}

/* the same from the other fighter */
long script_cmd_place_from_rival(unsigned short *p, FTR *o, TASK *t)
{
    short dx;
    short dy;
    long unused;
    FTR *own;

    dx = (float)*p++ * o->scale;
    dy = (float)*p++ * o->scale2;
    own = rival_of(o->id);
    if (own->flips & 2) {
        o->x = own->x + o->in.l0 + dx;
        o->frac_x = 0;
    } else {
        o->x = own->x - o->in.l0 - dx;
        o->frac_x = 0;
    }
    if (own->flips & 1) {
        o->y = own->y + o->in.l4 + dy;
        o->frac_y = 0;
    } else {
        o->y = own->y - o->in.l4 - dy;
        o->frac_y = 0;
    }
    o->base_x = o->x;
    o->base_y = o->y;
    o->in.b72 |= 128;
    return 2;
}

void afterimage_on(unsigned long fl, long a, long b, long c, long d, long e);
short motion_is_over(MOTST *st);

long script_cmd_flag64(unsigned short *p, FTR *o, TASK *t)
{
    if (o->in.b72 & 2) {
        o->in.b72 |= 64;
    }
    return 0;
}

long script_cmd_set_w62(unsigned short *p, FTR *o, TASK *t)
{
    o->in.w62 = *p++;
    o->in.w62 |= 0xF000;
    return 1;
}

/* call one of the game's own routines, the first time through */
long script_cmd_call_once(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short n;

    if (o->in.b72 & 2) {
        n = *p++;
        script_call(o, n);
    }
    return 1;
}

/* the same every frame */
long script_cmd_call(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short n;

    n = *p++;
    script_call(o, n);
    return 1;
}

long script_cmd_afterimage(unsigned short *p, FTR *o, TASK *t)
{
    long a;
    long b;
    long c;
    long d;

    if (o->in.b72 & 2) {
        a = *p++;
        b = *p++;
        c = *p++;
        d = *p++;
        afterimage_on(o->id, a, b, c, d, 0);
        o->fl2[0] |= 0x200;
    }
    return 4;
}

long script_cmd_afterimage_mark_off(unsigned short *p, FTR *o, TASK *t)
{
    o->fl2[0] &= ~0x200;
    return 0;
}

long script_cmd_escape_bit_on(unsigned short *p, FTR *o, TASK *t)
{
    o->w932 |= 16;
    return 0;
}

long script_cmd_escape_bit_off(unsigned short *p, FTR *o, TASK *t)
{
    o->w932 &= ~16;
    return 0;
}

long script_cmd_command_held(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short n;

    n = *p;
    if (n) {
        o->b1001 = 1 << (n - 1);
    } else {
        o->b1001 = 0;
    }
    return 1;
}

long script_cmd_skip25(unsigned short *p, FTR *o, TASK *t)
{
    return 1;
}

/* take an action once its motion has reached a frame */
long script_cmd_action_at_frame(unsigned short *p, FTR *o, TASK *t)
{
    MOTST *st;
    unsigned short act;
    unsigned short n;

    act = *p++;
    n = *p++;
    if (n) {
        n--;
    }
    st = &o->mot;
    if (motion_is_over(st)) {
        if (n <= st->b19) {
            script_ask_action(o, act);
        }
    }
    return 2;
}

/* take an action on a frame with one of these marks */
long script_cmd_action_at_mark(unsigned short *p, FTR *o, TASK *t)
{
    MOTST *st;
    unsigned short act;
    unsigned short n;

    act = *p++;
    n = *p++;
    st = &o->mot;
    if (o->mot.b25 & n) {
        script_ask_action(o, act);
    }
    return 2;
}

/* eight waits of one kind, each with its own slot: two numbers and a height */
long script_cmd_wait_height1(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[1].a = *p++;
    o->in.t[1].b = *p++;
    o->in.t[1].c = (float)*p++ * o->scale2;
    o->in.w124 |= 2;
    return 3;
}

long script_cmd_wait_height5(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[5].a = *p++;
    o->in.t[5].b = *p++;
    o->in.t[5].c = (float)*p++ * o->scale2;
    o->in.w124 |= 32;
    return 3;
}

long script_cmd_wait_height3(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[3].a = *p++;
    o->in.t[3].b = *p++;
    o->in.t[3].c = (float)*p++ * o->scale2;
    o->in.w124 |= 8;
    return 3;
}

long script_cmd_wait_height7(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[7].a = *p++;
    o->in.t[7].b = *p++;
    o->in.t[7].c = (float)*p++ * o->scale2;
    o->in.w124 |= 128;
    return 3;
}

long script_cmd_wait_height2(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[2].a = *p++;
    o->in.t[2].b = *p++;
    o->in.t[2].c = (float)*p++ * o->scale2;
    o->in.w124 |= 4;
    return 3;
}

long script_cmd_wait_height6(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[6].a = *p++;
    o->in.t[6].b = *p++;
    o->in.t[6].c = (float)*p++ * o->scale2;
    o->in.w124 |= 64;
    return 3;
}

long script_cmd_wait_height0(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[0].a = *p++;
    o->in.t[0].b = *p++;
    o->in.t[0].c = (float)*p++ * o->scale2;
    o->in.w124 |= 1;
    return 3;
}

long script_cmd_wait_height4(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[4].a = *p++;
    o->in.t[4].b = *p++;
    o->in.t[4].c = (float)*p++ * o->scale2;
    o->in.w124 |= 16;
    return 3;
}

/* take an action once it has run that many frames */
long script_cmd_action_after(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    unsigned short n;

    act = *p++;
    n = *p++;
    if (o->in.w16[0] >= n) {
        script_ask_action(o, act);
    }
    return 2;
}

/* take an action if its owner was hit */
long script_cmd_action_owner_hit(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    FTR *own;

    act = *p++;
    own = fighter_owner(o);
    if (own->fl2[0] & 32) {
        script_ask_action(o, act);
    }
    return 1;
}

/* take an action when two of its numbers compare as asked */
long script_cmd_action_position(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    unsigned short w52;
    unsigned short opx;
    unsigned short opy;
    short dx;
    short dy;
    short rx;
    short ry;
    float pt[10];

    rx = 0;
    ry = 0;
    act = *p++;
    w52 = *p++;
    opx = *p++;
    dx = (float)*p++ * o->scale;
    opy = *p++;
    dy = (float)*p++ * o->scale2;
    rx = script_compare(o->in.w64, dx, opx);
    ry = script_compare(o->in.w66, dy, opy);
    if (rx && ry) {
        script_ask_action(o, act);
    }
    if (g_debug_bits[0] & 0x800) {
        pt[0] = (float)o->x;
        pt[2] = (float)o->x;
        pt[4] = (float)o->x + (float)dx * o->scale;
        pt[6] = (float)o->x + (float)dx * o->scale;
        pt[8] = (float)o->x;
        pt[1] = (float)o->y;
        pt[3] = (float)o->y + (float)dy * o->scale2;
        pt[5] = (float)o->y + (float)dy * o->scale2;
        pt[7] = (float)o->y;
        pt[9] = (float)o->y;
        draw_line_strip(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 6;
}

/* take an action when it is out of the stage, or of the screen */
long script_cmd_action_out(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    short stage;
    unsigned long r;

    r = 0;
    act = *p++;
    stage = *p++;
    if (stage) {
        r = stage_edges_passed(o);
        if (r) {
            script_ask_action(o, act);
        }
    } else {
        r = screen_edges_passed(o);
        if (r) {
            script_ask_action(o, act);
        }
    }
    return 2;
}

/* the script waits here until next frame */
long script_cmd_wait_frame(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l12 = p;
    if (o->in.b72 & 4) {
        script_state_mark(o);
    } else {
        o->in.b72 &= ~2;
    }
    return 16;
}

void motion_frame(FTR *o, TASK *t);
void movement_frame(FTR *o, MOTST *st, unsigned char fl);
void shake_frame(char *x);
void queued_effects_start(FTR *o);
void queued_sounds_play(FTR *o);
void draw_list_add(FTR *o);
void fighter_systems_frame(FTR *o);
void box_list_add(FTR *o);
void fighter_voice_frame(FTR *o);
void voice_script_frame(FTR *o);

/* a frame of something that runs a script: move it, play its motion, and unless it has
 * left, draw it and let it hit */
long script_body_frame(unsigned short *p, FTR *o, TASK *t)
{
    short dx;
    short dy;
    FTR *own;
    unsigned short w;

    if (o->id & 0x01402800) {
        own = fighter_owner(o);
        if (own->fl[2] & 0x08000000) {
            o->mot.l8 |= 0x18000;
        } else {
            o->mot.l8 &= 0xFFFE7FFF;
        }
    }
    motion_frame(o, t);
    dx = o->x - o->in.w68;
    dy = o->y - o->in.w70;
    o->in.w64 += dx;
    o->in.w66 += dy;
    movement_frame(o, &o->mot, o->flips);
    shake_frame(&o->x1528[0]);
    if (o->id & 0x01E03C00) {
        o->in.w74 = all_edges_passed(o);
    } else {
        o->in.w74 = 0;
    }
    o->in.w62 &= 4095;
    w = o->in.w74 & ~o->in.w62;
    if (w) {
        if (o->queued_action != 0xFFFF) {
            return 0;
        }
        return 32;
    } else {
        all_edges_passed(o);
        queued_effects_start(o);
        queued_sounds_play(o);
        draw_list_add(o);
        fighter_systems_frame(o);
        box_list_add(o);
        fighter_voice_frame(o);
        voice_script_frame(o);
        return 0;
    }
    return 0;
}

/* take an action when its speed passes a value: across down to it, up to it; then up and down */
long script_cmd_action_vx_down_to(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    long v;

    act = *p++;
    v = *p << 16;
    if (o->vx <= v) {
        script_ask_action(o, act);
    }
    return 2;
}

long script_cmd_action_vx_up_to(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    long v;

    act = *p++;
    v = *p << 16;
    if (o->vx >= v) {
        script_ask_action(o, act);
    }
    return 2;
}

long script_cmd_action_vy_down_to(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    long v;

    act = *p++;
    v = *p << 16;
    if (o->vy <= v) {
        script_ask_action(o, act);
    }
    return 2;
}

long script_cmd_action_vy_up_to(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    long v;

    act = *p++;
    v = *p << 16;
    if (o->vy >= v) {
        script_ask_action(o, act);
    }
    return 2;
}

/* one of four actions, each with its chance out of 256 */
long script_cmd_action_random(unsigned short *p, FTR *o, TASK *t)
{
    short no[4];
    short w[4];
    unsigned short v;
    short r;
    unsigned short i;

    no[0] = *p++;
    no[1] = *p++;
    no[2] = *p++;
    no[3] = *p++;
    v = *p++;
    w[0] = (unsigned char)(v >> 8);
    w[1] = (unsigned char)v;
    v = *p++;
    w[2] = (unsigned char)(v >> 8);
    w[3] = (unsigned char)v;
    r = rand() * 0.0078125f;
    v = 0;
    for (i = 0; i < 4; i++) {
        v += w[i];
        if ((unsigned long)r <= (short)v) {
            break;
        }
    }
    v = i & 3;
    o->queued_action = no[v];
    return 6;
}

FTR *helper_work(unsigned long fl, short n);
void effects_begin(FTR *o, unsigned long v);

/* give an action to one of its owner's other helpers */
long script_cmd_helper_action(unsigned short *p, FTR *o, TASK *t)
{
    short n;
    short act;
    FTR *q;

    if (o->in.b72 & 2) {
        n = *p++;
        act = *p++;
        q = helper_work(o->id, n);
        q->queued_action = act;
    }
    return 2;
}

long script_cmd_end_helper(unsigned short *p, FTR *o, TASK *t)
{
    if (o->id & 0x01E73C00) {
        return 32;
    }
    return 0;
}

long script_cmd_form(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;

    if (o->id & 0x01E03C00) {
        own = fighter_owner(o);
        own->form = *p++;
        own->fl2[0] |= 64;
    } else {
        o->form = *p++;
        o->fl2[0] |= 64;
    }
    return 1;
}

long script_cmd_effects_begin(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    FTR *who;
    unsigned long v;
    unsigned short k;

    v = *p++;
    v |= *p++ << 16;
    k = *p++;
    if (o->in.b72 & 2) {
        who = o;
        switch (k) {
        case 0:
            who = o;
            break;
        case 1:
            who = rival_of(o->id);
            break;
        }
        if (o->id & 0x01E03C00) {
            own = fighter_owner(who);
            effects_begin(own, v);
        } else {
            effects_begin(who, v);
        }
    }
    return 3;
}

/* put it at a height counted from the bottom of the stage, or of the screen */
long script_cmd_height(unsigned short *p, FTR *o, TASK *t)
{
    short y;
    short stage;
    long l0;

    stage = *p++;
    y = *p++ * o->scale2;
    if (stage) {
        o->y = g_stage_limits.bottom + y;
    } else {
        o->y = g_screen_limits.bottom + y;
    }
    o->frac_y = 0;
    return 2;
}

/* its four numbers: set, add, take away, and take an action on a comparison */
long script_cmd_var_set(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    o->in.w22[i] = v;
    return 2;
}

long script_cmd_var_add(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    o->in.w22[i] += v;
    return 2;
}

long script_cmd_var_sub(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    o->in.w22[i] -= v;
    return 2;
}

long script_cmd_action_var(unsigned short *p, FTR *o, TASK *t)
{
    short no;
    unsigned short i;
    unsigned short a;
    unsigned short b;
    unsigned short r;

    r = 0;
    no = *p++;
    i = *p++;
    a = *p++;
    b = *p++;
    if (r = script_compare(o->in.w22[i], a, b)) {
        script_ask_action(o, no);
    }
    return 4;
}

/* take an action on a mark of its owner's motion */
long script_cmd_action_owner_motion_over(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    FTR *own;

    act = *p++;
    own = fighter_owner(o);
    if (own->mot.l8 & 16) {
        script_ask_action(o, act);
    }
    return 1;
}

long script_cmd_action_owner_stepped(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    FTR *own;

    act = *p++;
    own = fighter_owner(o);
    if (own->mot.l8 & 32) {
        script_ask_action(o, act);
    }
    return 1;
}

/* the same on its owner's numbers */
long script_cmd_owner_var_set(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    own = fighter_owner(o);
    own->in.w22[i] = v;
    return 2;
}

long script_cmd_owner_var_add(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    own = fighter_owner(o);
    own->in.w22[i] += v;
    return 2;
}

long script_cmd_owner_var_sub(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    own = fighter_owner(o);
    own->in.w22[i] -= v;
    return 2;
}

long script_cmd_action_owner_var(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    short no;
    unsigned short i;
    unsigned short a;
    unsigned short b;
    unsigned short r;

    r = 0;
    no = *p++;
    i = *p++;
    a = *p++;
    b = *p++;
    own = fighter_owner(o);
    if (r = script_compare(own->in.w22[i], a, b)) {
        script_ask_action(o, no);
    }
    return 4;
}

void fighter_turn(FTR *o);

/* put it at a place: from the corner of the stage or of the screen, from where it is, and
 * both again the way it faces */
long script_cmd_place_once(unsigned short *p, FTR *o, TASK *t)
{
    short stage;
    unsigned short k;
    short dx;
    short dy;

    stage = *p++;
    k = *p++;
    dx = *p++ * 2;
    dy = *p++ * 2;
    if (o->in.b72 & 2) {
        switch (k) {
        case 0:
            if (stage) {
                o->x = g_stage_limits.left + dx;
                o->y = g_stage_limits.bottom - dy;
                o->frac_x = 0;
                o->frac_y = 0;
            } else {
                o->x = g_screen_limits.left + dx;
                o->y = g_screen_limits.bottom - dy;
                o->frac_x = 0;
                o->frac_y = 0;
            }
            break;
        case 1:
            o->x += dx;
            o->y -= dy;
            break;
        case 2:
            if (stage) {
                if (o->flips & 2) {
                    o->x = g_stage_limits.left + dx;
                } else {
                    o->x = g_stage_limits.right - dx;
                }
                if (o->flips & 1) {
                    o->y = g_stage_limits.top + dy;
                } else {
                    o->y = g_stage_limits.bottom - dy;
                }
                o->frac_x = 0;
                o->frac_y = 0;
            } else {
                if (o->flips & 2) {
                    o->x = g_screen_limits.left + dx;
                } else {
                    o->x = g_screen_limits.right - dx;
                }
                if (o->flips & 1) {
                    o->y = g_screen_limits.top + dy;
                } else {
                    o->y = g_screen_limits.bottom - dy;
                }
                o->frac_x = 0;
                o->frac_y = 0;
            }
            break;
        case 3:
            if (o->flips & 2) {
                o->x += dx;
            } else {
                o->x -= dx;
            }
            if (o->flips & 1) {
                o->y += dy;
            } else {
                o->y -= dy;
            }
            break;
        }
    }
    return 4;
}

long script_cmd_turn(unsigned short *p, FTR *o, TASK *t)
{
    if (o->in.b72 & 2) {
        fighter_turn(o);
    }
    return 0;
}

/* take an action on a frame of its owner's motion with one of these marks */
long script_cmd_action_owner_mark(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    long unused;
    unsigned short act;
    unsigned short n;

    act = *p++;
    n = *p++;
    own = fighter_owner(o);
    if (own->mot.b25 & n) {
        script_ask_action(o, act);
    }
    return 2;
}

/* put it where its owner or the other fighter is, across and up, each its own way */
long script_cmd_place_by_fighter(unsigned short *p, FTR *o, TASK *t)
{
    short w34;
    short w32;
    long unused;
    short kx;
    short ky;
    short d;
    short mid;
    short midy;
    short unused2;
    long unused3;
    long unused4;
    FTR *own;
    FTR *other;

    w34 = *p++;
    w32 = *p++;
    kx = *p++;
    ky = *p++;
    if (o->in.b72 & 2) {
        switch (kx) {
        case 0:
            break;
        case 1:
            own = fighter_owner(o);
            o->x = own->x;
            o->frac_x = 0;
            break;
        case 2:
            other = rival_of(o->id);
            o->x = other->x;
            o->frac_x = 0;
            break;
        case 3:
            own = fighter_owner(o);
            if (o->flips & 2) {
                o->x += -own->y + 672;
            } else {
                o->x -= -own->y + 672;
            }
            o->frac_x = 0;
            break;
        case 4:
            mid = (g_stage_limits.right - g_stage_limits.left) / 2;
            d = mid - o->x;
            o->x = mid + d;
            o->frac_x = 0;
            break;
        }
        switch (ky) {
        case 0:
            break;
        case 1:
            own = fighter_owner(o);
            o->y = own->y;
            o->frac_y = 0;
            break;
        case 2:
            other = rival_of(o->id);
            o->y = other->y;
            o->frac_y = 0;
            break;
        case 3:
            own = fighter_owner(o);
            if (own->flips & 2) {
                o->y += own->x - g_view_left;
            } else {
                o->y += g_view_right - own->x;
            }
            o->frac_y = 0;
            break;
        case 4:
            midy = (g_stage_limits.bottom - g_stage_limits.top) / 2;
            d = midy - o->y;
            o->y = midy + d;
            o->frac_y = 0;
            break;
        }
    }
    return 4;
}

/* end the script */
long script_cmd_end(unsigned short *p, FTR *o, TASK *t)
{
    o->in.b72 |= 4;
    return 0;
}

/* how it moves toward its target: its speed; with how it speeds up; with a limit */
long script_cmd_aim_speed(unsigned short *p, FTR *o, TASK *t)
{
    short a;
    unsigned short b;

    if (o->in.b72 & 2) {
        a = *p++;
        b = *p++;
        o->b100 = a;
        o->b101 = 0;
        o->l104 = b << 8;
        o->l108 = 0;
        o->l116 = 0;
        o->b112 = 0;
        o->turn = 0.0f;
        o->turn2 = 0.0f;
        o->w132 = 0;
        o->w134 = 0;
        if (o->flips & 2) {
            o->ang = 0.0f;
        } else {
            o->ang = 180.0f;
        }
    }
    return 2;
}

long script_cmd_aim_speed_accel(unsigned short *p, FTR *o, TASK *t)
{
    short a;
    short unused;
    unsigned short c;
    unsigned short b;

    if (o->in.b72 & 2) {
        a = *p++;
        b = *p++;
        c = *p++;
        o->b100 = a;
        o->b101 = 0;
        o->l104 = b << 8;
        o->l108 = c << 4;
        o->l116 = 0;
        o->b112 = 0;
        o->turn = 0.0f;
        o->turn2 = 0.0f;
        o->w132 = 0;
        o->w134 = 0;
        if (o->flips & 2) {
            o->ang = 0.0f;
        } else {
            o->ang = 180.0f;
        }
    }
    return 3;
}

long script_cmd_aim_speed_limit(unsigned short *p, FTR *o, TASK *t)
{
    short a;
    short unused;
    unsigned short c;
    unsigned short b;

    if (o->in.b72 & 2) {
        a = *p++;
        b = *p++;
        c = *p++;
        o->b100 = a;
        o->b101 = 0;
        o->l104 = b << 8;
        o->l108 = 0;
        o->l116 = c << 1;
        o->b112 = 1;
        o->turn = 0.0f;
        o->turn2 = 0.0f;
        o->w132 = 0;
        o->w134 = 0;
        if (o->flips & 2) {
            o->ang = 0.0f;
        } else {
            o->ang = 180.0f;
        }
    }
    return 3;
}

/* where it heads and how far it may turn */
long script_cmd_aim_angle(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short a;

    a = *p++;
    if (o->flips & 2) {
        o->ang = (float)a;
    } else if (a > 180) {
        o->ang = (float)(360 - a % 180);
    } else {
        o->ang = (float)(180 - a % 180);
    }
    o->turn = (float)*p++;
    o->turn2 = (float)*p++;
    return 3;
}

long script_cmd_aim_offset(unsigned short *p, FTR *o, TASK *t)
{
    o->w132 = *p++;
    o->w134 = *p++;
    return 2;
}

/* go toward a point counted from its owner, or from the other fighter; then the same
 * turning toward it */
long script_cmd_aim_owner(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    long unused1[4];
    long fl;
    long unused2;
    short x;
    short y;
    long unused3[2];

    who = fighter_owner(o);
    fl = who->flips;
    x = who->x;
    y = who->y;
    if (fl & 2) {
        x += (float)o->w132 * o->scale;
    } else {
        x -= (float)o->w132 * o->scale;
    }
    if (fl & 1) {
        y += (float)o->w134 * o->scale2;
    } else {
        y -= (float)o->w134 * o->scale2;
    }
    o->tx = x;
    o->ty = y;
    aim_at_target(o, t);
    return 0;
}

long script_cmd_aim_rival(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    long unused1[3];
    long fl;
    long unused2;
    short x;
    short y;
    long unused3[2];

    who = rival_of(o->id);
    fl = who->flips;
    x = who->x;
    y = who->y;
    if (fl & 2) {
        x += (float)o->w132 * o->scale;
    } else {
        x -= (float)o->w132 * o->scale;
    }
    if (fl & 1) {
        y += (float)o->w134 * o->scale2;
    } else {
        y -= (float)o->w134 * o->scale2;
    }
    o->tx = x;
    o->ty = y;
    aim_at_target(o, t);
    return 0;
}

long script_cmd_turn_to_owner(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    long unused1[5];
    long fl;
    short x;
    short y;
    long unused3[4];

    who = fighter_owner(o);
    fl = who->flips;
    x = who->x;
    y = who->y;
    if (fl & 2) {
        x += (float)o->w132 * o->scale;
    } else {
        x -= (float)o->w132 * o->scale;
    }
    if (fl & 1) {
        y += (float)o->w134 * o->scale2;
    } else {
        y -= (float)o->w134 * o->scale2;
    }
    o->tx = x;
    o->ty = y;
    turn_to_target(o, t);
    return 0;
}

long script_cmd_turn_to_rival(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    long unused1[5];
    long fl;
    short x;
    short y;
    long unused3[4];

    who = rival_of(o->id);
    fl = who->flips;
    x = who->x;
    y = who->y;
    if (fl & 2) {
        x += (float)o->w132 * o->scale;
    } else {
        x -= (float)o->w132 * o->scale;
    }
    if (fl & 1) {
        y += (float)o->w134 * o->scale2;
    } else {
        y -= (float)o->w134 * o->scale2;
    }
    o->tx = x;
    o->ty = y;
    turn_to_target(o, t);
    return 0;
}

void partner_hand_over(unsigned long fl, long n, unsigned long fl2);

long script_cmd_b927_on(unsigned short *p, FTR *o, TASK *t)
{
    short n;

    n = *p++;
    o->b927 |= (unsigned char)n;
    return 1;
}

long script_cmd_b927_off(unsigned short *p, FTR *o, TASK *t)
{
    short n;

    n = *p++;
    o->b927 &= ~n;
    return 1;
}

/* take an action if it was made with a number that small */
long script_cmd_action_number(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    unsigned short n;

    act = *p++;
    n = *p++;
    if (o->b1520 <= n) {
        script_ask_action(o, act);
    }
    return 2;
}

/* change sides: it is now the other player's */
long script_cmd_change_sides(unsigned short *p, FTR *o, TASK *t)
{
    TASK *tk;
    FTR *other;
    long unused[4];

    tk = rival_task_of(o->id);
    other = tk->l16;
    if (o->id & 0x600C00) {
        partner_hand_over(o->id, o->slot, other->id);
    } else {
        o->id = (o->id & ~12) | (other->id & 12);
    }
    return 0;
}

/* take an action when its owner's body is within a box around a point ahead (or is not) */
long script_cmd_action_owner_in_box(unsigned short *p, FTR *o, TASK *t)
{
    long unused;
    FTR *own;
    short cx;
    short cy;
    short ox;
    short oy;
    float pt[10];
    short r;
    unsigned short act;
    short dx;
    short dy;
    short ddx;
    short ddy;
    short w;
    short h;
    short ow;
    short oh;
    short k;
    short unused2;

    r = 0;
    act = *p++;
    dx = (float)*p++ * o->scale;
    dy = (float)*p++ * o->scale;
    w = (float)*p++ * o->scale;
    h = (float)*p++ * o->scale2;
    k = *p++;
    own = fighter_owner(o);
    ow = (float)own->b855 * own->scale;
    oh = (float)own->b856 * own->scale2;
    if (o->flips & 2) {
        cx = (float)o->x + (float)dx * o->scale;
    } else {
        cx = (float)o->x - (float)dx * o->scale;
    }
    if (o->flips & 1) {
        cy = (float)o->y + (float)dy * o->scale2;
    } else {
        cy = (float)o->y - (float)dy * o->scale2;
    }
    if (own->flips & 2) {
        ox = (float)own->x + (float)own->w848 * own->scale;
    } else {
        ox = (float)own->x - (float)own->w848 * own->scale;
    }
    if (own->flips & 1) {
        oy = (float)own->y + (float)own->w850 * own->scale2;
    } else {
        oy = (float)own->y - (float)own->w850 * own->scale2;
    }
    ddx = njAbs(ox - cx);
    ddy = njAbs(oy - cy);
    if (ddx <= ow + w && ddy <= oh + h) {
        r = 1;
    }
    if (k == 0 && r == 1) {
        script_ask_action(o, act);
    } else if (k == 1 && r == 0) {
        script_ask_action(o, act);
    }
    if (g_debug_bits[0] & 0x800) {
        pt[0] = (float)(cx - w);
        pt[2] = (float)(cx - w);
        pt[4] = (float)(cx + w);
        pt[6] = (float)(cx + w);
        pt[8] = (float)(cx - w);
        pt[1] = (float)(cy - h);
        pt[3] = (float)(cy + h);
        pt[5] = (float)(cy + h);
        pt[7] = (float)(cy - h);
        pt[9] = (float)(cy - h);
        draw_line_strip(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 6;
}

/* the same with the other fighter's body */
long script_cmd_action_rival_in_box(unsigned short *p, FTR *o, TASK *t)
{
    TASK *tk;
    FTR *other;
    short cx;
    short cy;
    float pt[10];
    short r;
    unsigned short act;
    short dx;
    short dy;
    short ddx;
    short ddy;
    short w;
    short h;
    short ow;
    short oh;
    short k;
    short unused2;

    r = 0;
    act = *p++;
    dx = (float)*p++ * o->scale;
    dy = (float)*p++ * o->scale;
    w = (float)*p++ * o->scale;
    h = (float)*p++ * o->scale;
    k = *p++;
    tk = rival_task_of(o->id);
    other = tk->l16;
    ow = (float)other->b855 * other->scale;
    oh = (float)other->b856 * other->scale2;
    if (o->flips & 2) {
        cx = o->x + dx;
    } else {
        cx = o->x - dx;
    }
    if (o->flips & 1) {
        cy = o->y + dy;
    } else {
        cy = o->y - dy;
    }
    ddx = njAbs(other->x - cx);
    ddy = njAbs(other->y - cy);
    if (ddx <= ow + w && ddy <= oh + h) {
        r = 1;
    }
    if (k == 0 && r == 1) {
        script_ask_action(o, act);
    } else if (k == 1 && r == 0) {
        script_ask_action(o, act);
    }
    if (g_debug_bits[0] & 0x800) {
        pt[0] = (float)(cx - w);
        pt[2] = (float)(cx - w);
        pt[4] = (float)(cx + w);
        pt[6] = (float)(cx + w);
        pt[8] = (float)(cx - w);
        pt[1] = (float)(cy - h);
        pt[3] = (float)(cy + h);
        pt[5] = (float)(cy + h);
        pt[7] = (float)(cy - h);
        pt[9] = (float)(cy - h);
        draw_line_strip(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 6;
}

long script_cmd_wait5(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 32;
    o->in.w36[5] = *p++;
    return 1;
}

long script_cmd_wait6(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 64;
    o->in.w36[6] = *p++;
    return 1;
}

long script_cmd_wait7(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 128;
    o->in.w36[7] = *p++;
    return 1;
}

/* take an action when its owner is between it and a point ahead */
long script_cmd_action_owner_between(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    short d;
    FTR *own;
    long unused;
    float pt[10];
    short x;

    act = *p++;
    d = (float)*p++ * o->scale;
    own = fighter_owner(o);
    if (o->flips & 2) {
        x = o->x + d;
    } else {
        x = o->x - d;
    }
    if (x < o->x) {
        if (x <= own->x && o->x >= own->x) {
            script_ask_action(o, act);
        }
    } else {
        if (o->x <= own->x && x >= own->x) {
            script_ask_action(o, act);
        }
    }
    if (g_debug_bits[0] & 0x800) {
        pt[0] = (float)o->x;
        pt[2] = (float)o->x;
        pt[4] = (float)x;
        pt[6] = (float)x;
        pt[8] = (float)o->x;
        pt[1] = (float)g_stage.top;
        pt[3] = (float)g_stage.bottom;
        pt[5] = (float)g_stage.bottom;
        pt[7] = (float)g_stage.top;
        pt[9] = (float)g_stage.top;
        draw_line_strip(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 2;
}

/* take an action when its owner is that far ahead (or, with a negative distance, that near) */
long script_cmd_action_owner_at(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    short d;
    FTR *own;
    short dist;
    float pt[10];

    act = *p++;
    d = (float)*p++ * o->scale;
    own = fighter_owner(o);
    if (o->flips & 2) {
        dist = own->x - o->x;
    } else {
        dist = o->x - own->x;
    }
    if (d < 0) {
        if (dist <= d) {
            script_ask_action(o, act);
        }
    } else {
        if (dist >= d) {
            script_ask_action(o, act);
        }
    }
    if (g_debug_bits[0] & 0x800) {
        pt[0] = (float)o->x;
        pt[2] = (float)o->x;
        pt[4] = (float)(o->x + d);
        pt[6] = (float)(o->x + d);
        pt[8] = (float)o->x;
        pt[1] = (float)o->y;
        pt[3] = (float)(o->y + d);
        pt[5] = (float)(o->y + d);
        pt[7] = (float)o->y;
        pt[9] = (float)o->y;
        draw_line_strip(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 2;
}

/* what its player's side keeps (the gauges and the like) */
typedef struct {
    char unk0[30];
    unsigned short w30;
    unsigned short w32;
    unsigned short w34;
} SIDE;
SIDE *side_work_of(unsigned long fl);

long script_cmd_side_bits_on(unsigned short *p, FTR *o, TASK *t)
{
    SIDE *s;

    s = side_work_of(o->id);
    s->w32 |= *p++;
    return 1;
}

long script_cmd_side_bits_off(unsigned short *p, FTR *o, TASK *t)
{
    SIDE *s;

    s = side_work_of(o->id);
    s->w34 |= *p++;
    return 1;
}

long script_cmd_action_side_bits(unsigned short *p, FTR *o, TASK *t)
{
    SIDE *s;
    unsigned short act;
    unsigned short n;

    act = *p++;
    n = *p++;
    s = side_work_of(o->id);
    if (s->w30 & n) {
        script_ask_action(o, act);
    }
    return 2;
}

long script_cmd_call_once2(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short n;

    if (o->in.b72 & 2) {
        n = *p++;
        script_call(o, n);
    }
    return 1;
}

long script_cmd_call2(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short n;

    n = *p++;
    script_call(o, n);
    return 1;
}

/* go on here next frame, or start again from the top */
long script_cmd_loop_from_here(unsigned short *p, FTR *o, TASK *t)
{
    if (o->in.b72 & 4) {
        o->in.l8 = p;
        o->in.b72 &= ~4;
        o->in.b72 |= 2;
    } else {
        o->in.b72 &= ~2;
    }
    return 16;
}

long script_cmd_loops_clear(unsigned short *p, FTR *o, TASK *t)
{
    o->in.w64 = 0;
    o->in.w66 = 0;
    o->in.w68 = 0;
    o->in.w70 = 0;
    return 0;
}

long script_cmd_fl1_bit0_off(unsigned short *p, FTR *o, TASK *t)
{
    o->fl[1] &= ~1;
    return 0;
}

/* take an action when a number of its player's fighter compares as asked */
long script_cmd_action_member_number(unsigned short *p, FTR *o, TASK *t)
{
    long port;
    long ch;
    unsigned short r;
    short act;
    short a;
    unsigned short b;

    r = 0;
    port = (o->id & 12) >> 2;
    ch = (o->id & 48) >> 4;
    act = *p++;
    a = *p++;
    b = *p++;
    if (r = script_compare(g_teams[port].c[ch].w8, a, b)) {
        script_ask_action(o, act);
    }
    return 3;
}

long script_cmd_motion_bit19_on(unsigned short *p, FTR *o, TASK *t)
{
    o->mot.l8 |= 0x80000;
    return 0;
}

long script_cmd_motion_bit19_off(unsigned short *p, FTR *o, TASK *t)
{
    o->mot.l8 &= ~0x80000;
    return 0;
}

void afterimage_off(unsigned long fl);

long script_cmd_afterimage_off(unsigned short *p, FTR *o, TASK *t)
{
    afterimage_off(o->id);
    return 0;
}

long script_cmd_area_set(unsigned short *p, FTR *o, TASK *t)
{
    g_script_area.x = *p++;
    g_script_area.y = *p++;
    g_script_area.w4 = *p++;
    g_script_area.w6 = *p++;
    g_script_area.b8 = *(char *)p++;
    return 5;
}

long script_cmd_area_set2(unsigned short *p, FTR *o, TASK *t)
{
    g_script_area.x = *p++;
    g_script_area.y = *p++;
    g_script_area.w4 = *p++;
    g_script_area.w6 = *p++;
    g_script_area.b8 = *(char *)p++;
    return 5;
}

/* make one of two helpers, at random, somewhere at random in the area set above */
long script_cmd_helper_random(unsigned short *p, FTR *o, TASK *t)
{
    long i;
    long dx;
    long dy;
    short no[2];
    short a[2];
    short kind[2];
    short x;
    short y;

    if (o->in.b72 & 2) {
        no[0] = *p++;
        a[0] = *p++;
        kind[0] = *p++;
        no[1] = *p++;
        a[1] = *p++;
        kind[1] = *p++;
        i = rand() * 6.103515625e-05f;
        dx = (long)((float)rand() * g_script_area.w4 * 6.103515625e-05f) - g_script_area.w4;
        dy = (long)((float)rand() * g_script_area.w6 * 6.103515625e-05f) - g_script_area.w6;
        x = g_script_area.x + (short)dx;
        y = g_script_area.y + dy;
        helper_object_start(no[i], a[i], kind[i], x, y, o);
    }
    return 6;
}

/* the same for helpers that take hits */
long script_cmd_helper_hitting_random(unsigned short *p, FTR *o, TASK *t)
{
    long i;
    long dx;
    long dy;
    short no[2];
    short a[2];
    short kind[2];
    short c[2];
    short x;
    short y;

    if (o->in.b72 & 2) {
        no[0] = *p++;
        a[0] = *p++;
        kind[0] = *p++;
        c[0] = *p++;
        no[1] = *p++;
        a[1] = *p++;
        kind[1] = *p++;
        c[1] = *p++;
        i = rand() * 6.103515625e-05f;
        dx = (long)((float)rand() * g_script_area.w4 * 6.103515625e-05f) - g_script_area.w4;
        dy = (long)((float)rand() * g_script_area.w6 * 6.103515625e-05f) - g_script_area.w6;
        x = g_script_area.x + (short)dx;
        y = g_script_area.y + dy;
        helper_object_start_hitting(no[i], a[i], kind[i], x, y, c[i], o);
    }
    return 8;
}

long team_members_left(long port);
unsigned char rival_side_of(unsigned long fl);

/* take an action when a number of its player (or of the other player) compares as asked */
long script_cmd_action_members_left(unsigned short *p, FTR *o, TASK *t)
{
    long port;
    short act;
    unsigned short a;
    unsigned short b;
    long v;
    unsigned short r;

    r = 0;
    port = (o->id & 12) >> 2;
    v = team_members_left(port);
    act = *p++;
    a = *p++;
    b = *p++;
    if (r = script_compare(v, a, b)) {
        script_ask_action(o, act);
    }
    return 3;
}

long script_cmd_action_rival_members_left(unsigned short *p, FTR *o, TASK *t)
{
    long port;
    short act;
    unsigned short a;
    unsigned short b;
    long v;
    unsigned short r;

    r = 0;
    port = rival_side_of(o->id);
    v = team_members_left(port);
    act = *p++;
    a = *p++;
    b = *p++;
    if (r = script_compare(v, a, b)) {
        script_ask_action(o, act);
    }
    return 3;
}

unsigned char motion_state_flags(long id, char b, short c);
void pad_lock(long port, long n);
void pad_unlock(long port, long n);
char fighter_faces_away(FTR *o);
short team_life(long port);

long script_cmd_camera_offset(unsigned short *p, FTR *o, TASK *t)
{
    g_8C27CAB0.a = (short)*p++ << 1;
    g_8C27CAB0.b = (short)*p++ << 1;
    return 2;
}

/* take an action on a flag of its player's record; set it */
long script_cmd_action_player_flag(unsigned short *p, FTR *o, TASK *t)
{
    long port;
    short act;

    act = *p++;
    port = (o->id & 12) >> 2;
    if (g_teams[port].script_flags & 1) {
        script_ask_action(o, act);
    }
    return 1;
}

long script_cmd_player_flag2_on(unsigned short *p, FTR *o, TASK *t)
{
    long port;

    port = (o->id & 12) >> 2;
    g_teams[port].script_flags |= 2;
    return 0;
}

/* one of three actions for its owner by what the owner is doing (in the air, crouching,
 * standing), if the owner is in one of the states asked for */
long script_cmd_owner_action_by_stance(unsigned short *p, FTR *o, TASK *t)
{
    short unused;
    short act2;
    short act1;
    short act0;
    FTR *own;
    unsigned short mask;
    unsigned char k;
    char hit;
    char all;
    unsigned short got;

    hit = 0;
    all = 0;
    got = 0;
    act0 = *p++;
    act1 = *p++;
    act2 = *p++;
    mask = *p++;
    own = fighter_owner(o);
    if (mask == 0 || mask == 1) {
        hit = 1;
    } else {
        if (mask & 1) {
            all = 1;
        }
        if ((mask & 2)) {
            if (!(own->fl[2] & 1)) {
                k = motion_state_flags((unsigned short)own->chr, own->form, own->action);
                if (k == 0) {
                    got |= 2;
                }
            }
        }
        if ((mask & 4)) {
            if ((own->fl[2] & 1)) {
                got |= 4;
                hit = 1;
            }
        }
        if ((mask & 8)) {
            if (!(own->fl[2] & 1)) {
                k = motion_state_flags((unsigned short)own->chr, own->form, own->action);
                if (k == 80) {
                    got |= 8;
                }
            }
        }
        if ((mask & 16) && !(own->fl[2] & 1)) {
            k = motion_state_flags((unsigned short)own->chr, own->form, own->action);
            if (k == 48) {
                got |= 16;
            }
        }
        if ((mask & 32) && !(own->fl[2] & 1)) {
            k = motion_state_flags((unsigned short)own->chr, own->form, own->action);
            if (k == 64) {
                got |= 32;
            }
        }
        if (all) {
            got |= 1;
            if (got == mask) {
                hit = 1;
            }
        } else if (got & mask) {
            hit = 1;
        }
    }
    if (hit) {
        if (own->fl[1] & 0x2000) {
            script_ask_action(own, act2);
        } else if (own->fl[0] & 8) {
            script_ask_action(own, act1);
        } else {
            script_ask_action(own, act0);
        }
    }
    return 4;
}

long script_cmd_pad_lock(unsigned short *p, FTR *o, TASK *t)
{
    long port;

    port = (o->id & 12) >> 2;
    pad_lock(port, 16);
    return 0;
}

long script_cmd_pad_unlock(unsigned short *p, FTR *o, TASK *t)
{
    long port;

    port = (o->id & 12) >> 2;
    pad_unlock(port, 16);
    return 0;
}

long script_cmd_action_faces_away(unsigned short *p, FTR *o, TASK *t)
{
    short act;

    act = *p++;
    if (fighter_faces_away(o)) {
        script_ask_action(o, act);
    }
    return 1;
}

/* the same tests on the other fighter's numbers */
long script_cmd_action_rival_number(unsigned short *p, FTR *o, TASK *t)
{
    long port;
    long ch;
    unsigned short r;
    FTR *other;
    short act;
    short a;
    unsigned short b;

    r = 0;
    other = rival_of(o->id);
    port = (other->id & 12) >> 2;
    ch = (other->id & 48) >> 4;
    act = *p++;
    a = *p++;
    b = *p++;
    if (r = script_compare(g_teams[port].c[ch].w8, a, b)) {
        script_ask_action(o, act);
    }
    return 3;
}

long script_cmd_action_team_life(unsigned short *p, FTR *o, TASK *t)
{
    long port;
    long ch;
    unsigned short r;
    long v;
    short act;
    short a;
    unsigned short b;

    r = 0;
    port = (o->id & 12) >> 2;
    ch = (o->id & 48) >> 4;
    act = *p++;
    a = *p++;
    b = *p++;
    v = team_life(port);
    if (r = script_compare(v, a, b)) {
        script_ask_action(o, act);
    }
    return 3;
}

long script_cmd_action_rival_team_life(unsigned short *p, FTR *o, TASK *t)
{
    long port;
    long ch;
    unsigned short r;
    FTR *other;
    long v;
    short act;
    short a;
    unsigned short b;

    r = 0;
    act = *p++;
    a = *p++;
    b = *p++;
    other = rival_of(o->id);
    port = (other->id & 12) >> 2;
    ch = (other->id & 48) >> 4;
    v = team_life(port);
    if (r = script_compare(v, a, b)) {
        script_ask_action(o, act);
    }
    return 3;
}

/* the same on a number of one of its player's fighters: 0 the other two together, 1 or 2 the
 * one in that place of the team */
long script_cmd_action_mate_number(unsigned short *p, FTR *o, TASK *t)
{
    long port;
    long ch;
    unsigned short r;
    long v;
    unsigned short k;
    long i;
    short act;
    short a;
    unsigned short b;

    r = 0;
    port = (o->id & 12) >> 2;
    ch = (o->id & 48) >> 4;
    act = *p++;
    a = *p++;
    b = *p++;
    k = *p++;
    switch (k) {
    case 0:
        v = 0;
        for (i = 1; i < 3; i++) {
            ch = g_teams[port].order[i];
            v += g_teams[port].c[ch].w8;
        }
        break;
    case 1:
        ch = g_teams[port].order[1];
        v = g_teams[port].c[ch].w8;
        break;
    case 2:
        ch = g_teams[port].order[2];
        v = g_teams[port].c[ch].w8;
        break;
    }
    if (r = script_compare(v, a, b)) {
        script_ask_action(o, act);
    }
    return 4;
}

/* the same on the other player's fighters */
long script_cmd_action_rival_mate_number(unsigned short *p, FTR *o, TASK *t)
{
    long port;
    long ch;
    unsigned short r;
    FTR *other;
    long v;
    short act;
    short a;
    unsigned short b;
    unsigned short k;

    r = 0;
    other = rival_of(o->id);
    port = (other->id & 12) >> 2;
    ch = (other->id & 48) >> 4;
    act = *p++;
    a = *p++;
    b = *p++;
    k = *p++;
    switch (k) {
    case 0:
        ch = g_teams[port].order[1];
        v = g_teams[port].c[ch].w8;
        ch = g_teams[port].order[2];
        v += g_teams[port].c[ch].w8;
        break;
    case 1:
        ch = g_teams[port].order[1];
        v = g_teams[port].c[ch].w8;
        break;
    case 2:
        ch = g_teams[port].order[2];
        v = g_teams[port].c[ch].w8;
        break;
    }
    if (r = script_compare(v, a, b)) {
        script_ask_action(o, act);
    }
    return 4;
}

long script_cmd_action_time(unsigned short *p, FTR *o, TASK *t)
{
    short act;
    unsigned short a;
    unsigned short b;
    unsigned short r;

    r = 0;
    act = *p++;
    a = *p++;
    b = *p++;
    if (r = script_compare(g_round_timer[0], a, b)) {
        script_ask_action(o, act);
    }
    return 3;
}

/* take an action when where it stands, from the corner of the stage or of the screen,
 * compares as asked across and up */
long script_cmd_action_place(unsigned short *p, FTR *o, TASK *t)
{
    short act;
    short stage;
    short unused1;
    unsigned short opx;
    unsigned short opy;
    short dx;
    short dy;
    short x;
    short y;
    short unused2;
    short unused3;
    short rx;
    short ry;

    rx = 0;
    ry = 0;
    act = *p++;
    stage = *p++;
    opx = *p++;
    dx = (short)*p++ << 1;
    opy = *p++;
    dy = (short)*p++ << 1;
    if (stage) {
        x = o->x - g_stage_limits.left;
        y = g_stage_limits.bottom - o->y;
    } else {
        x = o->x - g_screen_limits.left;
        y = g_screen_limits.bottom - o->y;
    }
    rx = script_compare(x, dx, opx);
    ry = script_compare(y, dy, opy);
    if (rx && ry) {
        script_ask_action(o, act);
    }
    return 6;
}

/* take an action once it has run a number of frames chosen at random between two */
long script_cmd_action_after_random(unsigned short *p, FTR *o, TASK *t)
{
    short no;
    short w4;
    unsigned short hi;
    unsigned short lo;

    no = *p++;
    lo = *p++;
    hi = *p++;
    if (o->in.b72 & 2) {
        o->in.w16[1] = lo + (long)((float)rand() * (hi - lo) * 3.0517578125e-05f);
    }
    if ((unsigned long)o->in.w16[0] >= o->in.w16[1]) {
        script_ask_action(o, no);
    }
    return 3;
}

long script_cmd_wait8(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 256;
    o->in.w36[8] = *p++;
    return 1;
}

/* its numbers at random: set, add, take away; then its owner's */
long script_cmd_var_set_random(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    o->in.w22[i] = (float)rand() * m * 3.0517578125e-05f;
    return 2;
}

long script_cmd_var_add_random(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    o->in.w22[i] += (float)rand() * m * 3.0517578125e-05f;
    return 2;
}

long script_cmd_var_sub_random(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    o->in.w22[i] -= (float)rand() * m * 3.0517578125e-05f;
    return 2;
}

FTR *task_parent_work(TASK *t);

long script_cmd_owner_var_set_random(unsigned short *p, FTR *o, TASK *t)
{
    long unused;
    FTR *po;
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    po = task_parent_work(t);
    po->in.w22[i] = (float)rand() * m * 3.0517578125e-05f;
    return 2;
}

long script_cmd_owner_var_add_random(unsigned short *p, FTR *o, TASK *t)
{
    FTR *po;
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    po = task_parent_work(t);
    po->in.w22[i] += (float)rand() * m * 3.0517578125e-05f;
    return 2;
}

long script_cmd_owner_var_sub_random(unsigned short *p, FTR *o, TASK *t)
{
    FTR *po;
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    po = task_parent_work(t);
    po->in.w22[i] -= (float)rand() * m * 3.0517578125e-05f;
    return 2;
}

/* turn it round, or back */
long script_cmd_face(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short k;

    k = *p++;
    switch (k) {
    case 0:
        o->flips |= 2;
        break;
    case 1:
        o->flips &= ~2;
        break;
    }
    return 1;
}

/* take an action when its owner was hit by a given move */
long script_cmd_action_owner_hit_by(unsigned short *p, FTR *o, TASK *t)
{
    short act;
    short n;
    FTR *own;

    act = *p++;
    n = *p++;
    own = fighter_owner(o);
    if ((own->fl2[0] & 32) && (short)own->action == n) {
        script_ask_action(o, act);
    }
    return 2;
}

/* take an action once it has reached its target (across, up, or both) */
long script_cmd_action_on_target(unsigned short *p, FTR *o, TASK *t)
{
    short act;

    act = *p++;
    switch (o->b100) {
    case 0:
        if (o->tx == o->x && o->ty == o->y) {
            script_ask_action(o, act);
        }
        break;
    case 1:
        if (o->tx == o->x) {
            script_ask_action(o, act);
        }
        break;
    case 2:
        if (o->ty == o->y) {
            script_ask_action(o, act);
        }
        break;
    }
    return 1;
}

/* take an action while its owner (or the other fighter) is guarding */
long script_cmd_action_guarding(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    short act;
    short k;

    act = *p++;
    k = *p++;
    if (k) {
        who = rival_of(o->id);
    } else {
        who = fighter_of(o->id);
    }
    if (who->fl[0] & 0x6000) {
        script_ask_action(o, act);
    }
    return 2;
}

long script_cmd_aim_run(unsigned short *p, FTR *o, TASK *t)
{
    aim_at_target(o, t);
    return 0;
}

long script_cmd_turn_run(unsigned short *p, FTR *o, TASK *t)
{
    turn_to_target(o, t);
    return 0;
}

/* add to one of the numbers of its owner (or of the other fighter): always, the first time
 * through, or every m frames */
long script_cmd_fighter_number_add(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short kind;
    short v;
    short k;
    short m;
    short hit;
    short sel;
    FTR *who;

    hit = 0;
    kind = *p++;
    v = *p++;
    k = *p++;
    m = *p++;
    sel = *p++;
    if (sel) {
        who = rival_of(o->id);
    } else {
        who = fighter_of(o->id);
    }
    if (o->in.b72 & 2) {
    }
    switch (k) {
    case 0:
        if (o->in.b72 & 2) {
            hit = 1;
        }
        break;
    case 1:
        hit = 1;
        break;
    case 2:
        if (o->in.w20 % m == 0) {
            hit = 1;
        }
        break;
    }
    if (hit) {
        switch (kind) {
        case 0:
            who->w1192 += v;
            break;
        case 1:
            who->w1200 += v;
            break;
        case 2:
            who->w1242[0] += v;
            break;
        case 3:
            who->w1220 += v;
            break;
        case 4:
            who->w1248[0] += v;
            break;
        case 5:
            who->w1212 += v;
            break;
        }
    }
    return 5;
}

/* put one of its owner's other helpers at a place counted from the owner */
long script_cmd_helper_place(unsigned short *p, FTR *o, TASK *t)
{
    short n;
    short dx;
    short dy;
    FTR *q;
    FTR *own;

    if (o->in.b72 & 2) {
        n = *p++;
        dx = *p++;
        dy = *p++;
        own = fighter_owner(o);
        q = helper_work(o->id, n);
        if (own->flips & 2) {
            q->x = (float)own->x + (float)dx * own->scale;
        } else {
            q->x = (float)own->x - (float)dx * own->scale;
        }
        if (own->flips & 1) {
            q->y = (float)own->y + (float)dy * own->scale2;
        } else {
            q->y = (float)own->y - (float)dy * own->scale2;
        }
        q->frac_x = 0;
        q->frac_y = 0;
    }
    return 3;
}

long script_cmd_wait10(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 1024;
    o->in.w36[10] = *p++;
    return 1;
}

long script_cmd_wait9(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 512;
    o->in.w36[9] = *p++;
    return 1;
}

void effects_end(FTR *o, unsigned long v);

long script_cmd_effects_end(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    FTR *who;
    unsigned long v;
    unsigned short k;

    v = *p++;
    v |= *p++ << 16;
    k = *p++;
    if (o->in.b72 & 2) {
        switch (k) {
        case 0:
            who = o;
            break;
        case 1:
            who = rival_of(o->id);
            break;
        }
        if (o->id & 0x01E03C00) {
            own = fighter_owner(who);
            effects_end(own, v);
        } else {
            effects_end(who, v);
        }
    }
    return 3;
}

/* stop moving toward its target */
long script_cmd_aim_stop(unsigned short *p, FTR *o, TASK *t)
{
    if (o->in.b72 & 2) {
        o->b101 = 0;
        o->l104 = 0;
        o->l108 = 0;
        o->l116 = 0;
        o->b112 = 0;
        o->ang = 0.0f;
        o->turn = 0.0f;
        o->turn2 = 0.0f;
        o->w132 = 0;
        o->w134 = 0;
    }
    return 0;
}

/* the motion's colour effects (motion.c): which, toward which player, and their numbers */
void movement_command(long a, long b, short c, short d, FTR *o);

long script_cmd_move_stop(unsigned short *p, FTR *o, TASK *t)
{
    short k;

    if (o->in.b72 & 2) {
        k = *p++;
        if (k) {
            movement_command(2, 1, 0, 0, o);
        } else {
            movement_command(1, 1, 0, 0, o);
        }
    }
    return 1;
}

long script_cmd_move_speed(unsigned short *p, FTR *o, TASK *t)
{
    short k;
    short n;

    if (o->in.b72 & 2) {
        k = *p++;
        n = *p++;
        if (k) {
            movement_command(2, 3, n, 0, o);
        } else {
            movement_command(1, 3, n, 0, o);
        }
    }
    return 2;
}

long script_cmd_move_speed_accel(unsigned short *p, FTR *o, TASK *t)
{
    short k;
    short unused;
    short m;
    short n;

    if (o->in.b72 & 2) {
        k = *p++;
        n = *p++;
        m = *p++;
        if (k) {
            movement_command(2, 4, n, m, o);
        } else {
            movement_command(1, 4, n, m, o);
        }
    }
    return 3;
}

long script_cmd_move_speed_to(unsigned short *p, FTR *o, TASK *t)
{
    short k;
    short unused;
    short m;
    short n;

    if (o->in.b72 & 2) {
        k = *p++;
        n = *p++;
        m = *p++;
        if (k) {
            movement_command(2, 6, n, m, o);
        } else {
            movement_command(1, 6, n, m, o);
        }
    }
    return 3;
}

/* set its target: from the corner of the stage or of the screen, from where it is, and both
 * again the way it faces */
long script_cmd_target_set(unsigned short *p, FTR *o, TASK *t)
{
    short stage;
    unsigned short k;
    short dx;
    short dy;

    stage = *p++;
    k = *p++;
    dx = (short)*p++ << 1;
    dy = (short)*p++ << 1;
    switch (k) {
    case 0:
        if (stage) {
            o->tx = g_stage_limits.left + dx;
            o->ty = g_stage_limits.bottom - dy;
        } else {
            o->tx = g_screen_limits.left + dx;
            o->ty = g_screen_limits.bottom - dy;
        }
        break;
    case 1:
        o->tx = o->x + dx;
        o->ty = o->y - dy;
        break;
    case 2:
        if (stage) {
            if (o->flips & 2) {
                o->tx = g_stage_limits.left + dx;
            } else {
                o->tx = g_stage_limits.right - dx;
            }
            if (o->flips & 1) {
                o->ty = g_stage_limits.top + dy;
            } else {
                o->ty = g_stage_limits.bottom - dy;
            }
        } else {
            if (o->flips & 2) {
                o->tx = g_screen_limits.left + dx;
            } else {
                o->tx = g_screen_limits.right - dx;
            }
            if (o->flips & 1) {
                o->ty = g_screen_limits.top + dy;
            } else {
                o->ty = g_screen_limits.bottom - dy;
            }
        }
        break;
    case 3:
        if (o->flips & 2) {
            o->tx = o->x + dx;
        } else {
            o->tx = o->x - dx;
        }
        if (o->flips & 1) {
            o->ty = o->y + dy;
        } else {
            o->ty = o->y - dy;
        }
        break;
    }
    return 4;
}

/* take an action while its owner (or the other fighter) is in the air */
long script_cmd_action_in_air(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    short act;
    short k;

    act = *p++;
    k = *p++;
    if (k) {
        who = rival_of(o->id);
    } else {
        who = fighter_of(o->id);
    }
    if (who->fl[0] & 0x20000) {
        script_ask_action(o, act);
    }
    return 2;
}

/* which way it faces across and up: leave, clear or set */
long script_cmd_facing_flags(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short a;
    unsigned short b;

    a = *p++;
    b = *p++;
    switch (a) {
    case 0:
        break;
    case 1:
        o->flips &= ~8;
        break;
    case 2:
        o->flips |= 8;
        break;
    }
    switch (b) {
    case 0:
        break;
    case 1:
        o->flips &= ~4;
        break;
    case 2:
        o->flips |= 4;
        break;
    }
    return 2;
}

long script_cmd_fighter_bits_on(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;

    who = fighter_of(o->id);
    who->w1158 |= *p++;
    return 1;
}

long script_cmd_fighter_bits_off(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;

    who = fighter_of(o->id);
    who->w1160 |= *p++;
    return 1;
}

long script_cmd_action_fighter_bits(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    short act;
    unsigned short m;

    act = *p++;
    m = *p++;
    who = fighter_of(o->id);
    if (who->w1156 & m) {
        script_ask_action(o, act);
    }
    return 2;
}

/* put it at an edge: behind it, then ahead of it (of the stage or of the screen) */
long script_cmd_place_edge_behind(unsigned short *p, FTR *o, TASK *t)
{
    short stage;
    short d;

    stage = *p++;
    d = *p++;
    if (o->flips & 2) {
        if (stage) {
            o->x = g_stage_limits.right - d;
        } else {
            o->x = g_screen_limits.right - d;
        }
    } else {
        if (stage) {
            o->x = g_stage_limits.left + d;
        } else {
            o->x = g_screen_limits.left + d;
        }
    }
    o->frac_x = 0;
    return 2;
}

long script_cmd_place_edge_ahead(unsigned short *p, FTR *o, TASK *t)
{
    short stage;
    short d;

    stage = *p++;
    d = *p++;
    if (o->flips & 2) {
        if (stage) {
            o->x = g_stage_limits.left + d;
        } else {
            o->x = g_screen_limits.left + d;
        }
    } else {
        if (stage) {
            o->x = g_stage_limits.right - d;
        } else {
            o->x = g_screen_limits.right - d;
        }
    }
    o->frac_x = 0;
    return 2;
}

/* going up: put it at the top */
long script_cmd_place_top(unsigned short *p, FTR *o, TASK *t)
{
    short stage;
    short d;

    stage = *p++;
    d = *p++;
    if (o->vy > 0) {
        if (stage) {
            o->y = g_stage_limits.top + d;
        } else {
            o->y = g_screen_limits.top + d;
        }
    }
    o->frac_y = 0;
    return 2;
}

/* face the way its fighter faces */
long script_cmd_face_as_fighter(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;

    who = fighter_of(o->id);
    o->flips &= 0xFC;
    o->flips |= who->flips & 3;
    return 0;
}

/* numbers of its player's fighter */
long script_cmd_member_number_add(unsigned short *p, FTR *o, TASK *t)
{
    short a;
    short b;
    long port;
    long ch;
    PLCHAR *c;

    a = *p++;
    b = *p++;
    port = (o->id & 12) >> 2;
    ch = (o->id & 48) >> 4;
    c = &g_teams[port].c[ch];
    if (a) {
        c->b24 = a - 1;
    }
    if (b) {
        c->b25 = b - 1;
    }
    c->w26 = *p++;
    c->w28 = *p;
    return 4;
}

/* the same, every frame */
long script_cmd_place(unsigned short *p, FTR *o, TASK *t)
{
    short stage;
    unsigned short k;
    short dx;
    short dy;

    stage = *p++;
    k = *p++;
    dx = *p++ * 2;
    dy = *p++ * 2;
    switch (k) {
    case 0:
        if (stage) {
            o->x = g_stage_limits.left + dx;
            o->y = g_stage_limits.bottom - dy;
            o->frac_x = 0;
            o->frac_y = 0;
        } else {
            o->x = g_screen_limits.left + dx;
            o->y = g_screen_limits.bottom - dy;
            o->frac_x = 0;
            o->frac_y = 0;
        }
        break;
    case 1:
        o->x += dx;
        o->y -= dy;
        break;
    case 2:
        if (stage) {
            if (o->flips & 2) {
                o->x = g_stage_limits.left + dx;
            } else {
                o->x = g_stage_limits.right - dx;
            }
            if (o->flips & 1) {
                o->y = g_stage_limits.top + dy;
            } else {
                o->y = g_stage_limits.bottom - dy;
            }
            o->frac_x = 0;
            o->frac_y = 0;
        } else {
            if (o->flips & 2) {
                o->x = g_screen_limits.left + dx;
            } else {
                o->x = g_screen_limits.right - dx;
            }
            if (o->flips & 1) {
                o->y = g_screen_limits.top + dy;
            } else {
                o->y = g_screen_limits.bottom - dy;
            }
            o->frac_x = 0;
            o->frac_y = 0;
        }
        break;
    case 3:
        if (o->flips & 2) {
            o->x += dx;
        } else {
            o->x -= dx;
        }
        if (o->flips & 1) {
            o->y += dy;
        } else {
            o->y -= dy;
        }
        break;
    }
    return 4;
}

long script_cmd_flips32(unsigned short *p, FTR *o, TASK *t)
{
    short n;

    n = *p;
    if (p) {
        o->flips |= 32;
    } else {
        o->flips &= ~32;
    }
    return 1;
}

long script_cmd_flips16(unsigned short *p, FTR *o, TASK *t)
{
    short n;

    n = *p;
    if (p) {
        o->flips |= 16;
    } else {
        o->flips &= ~16;
    }
    return 1;
}

/* a command that does nothing; it is not in the table */
long script_cmd_unused(unsigned short *p, FTR *o, TASK *t)
{
    return 0;
}

/* the action a script's waits ask for now, if any of them is met: -1 if none */
short script_wait_action(FTR *o)
{
    FTR *f;
    FTR *own;
    FTR *other;
    unsigned short r;
    short a;
    unsigned short b;
    short unused;
    unsigned short *q;

    f = o;
    f->in.l32 &= 2047;
    f->in.w124 &= 255;
    f->in.l128[1] = 0;
    own = fighter_owner(f);
    if (f->id & 0x01E0BC00) {
        if ((f->in.l32 & 16)) {
            if ((own->fl[2] & 1)) {
                r = f->in.w36[4];
                if (r == 0xFFFF) {
                    f->in.l32 |= 0x200000;
                } else {
                    f->in.l32 &= ~0x200000;
                }
                return r;
            }
        }
        if ((f->in.l32 & 32)) {
            if ((own->fl[2] & 512)) {
                r = f->in.w36[5];
                if (r == 0xFFFF) {
                    f->in.l32 |= 0x400000;
                } else {
                    f->in.l32 &= ~0x400000;
                }
                return r;
            }
        }
        if ((f->in.l32 & 64)) {
            if ((own->fl[2] & 0x20000) && (own->fl[2] & 0x80000)) {
                r = f->in.w36[6];
                if (r == 0xFFFF) {
                    f->in.l32 |= 0x800000;
                } else {
                    f->in.l32 &= ~0x800000;
                }
                return r;
            }
        }
        if ((f->in.l32 & 128)) {
            if ((own->fl[2] & 0x20000) && !(own->fl[2] & 0x80000) && !(own->fl[2] & 0x100000) && !(own->fl[2] & 0x200000)) {
                r = f->in.w36[7];
                if (r == 0xFFFF) {
                    f->in.l32 |= 0x1000000;
                } else {
                    f->in.l32 &= ~0x1000000;
                }
                return r;
            }
        }
    }
    if (f->fl[2] & 0x08000000) {
        return -1;
    }
    if ((f->in.l32 & 1)) {
        if ((f->fl[2] & 1)) {
            r = f->in.w36[0];
            if (r == 0xFFFF) {
                f->in.l32 |= 0x20000;
            } else {
                f->in.l32 &= ~0x20000;
            }
            return r;
        }
    }
    if ((f->in.l32 & 2)) {
        if ((f->fl[2] & 512)) {
            r = f->in.w36[1];
            if (r == 0xFFFF) {
                f->in.l32 |= 0x40000;
            } else {
                f->in.l32 &= ~0x40000;
            }
            return r;
        }
    }
    if ((f->in.l32 & 4)) {
        if ((f->fl[2] & 0x20000) && (f->fl[2] & 0x80000)) {
            r = f->in.w36[2];
            if (r == 0xFFFF) {
                f->in.l32 |= 0x80000;
            } else {
                f->in.l32 &= ~0x80000;
            }
            return r;
        }
    }
    if ((f->in.l32 & 8)) {
        if ((f->fl[2] & 0x20000) && !(f->fl[2] & 0x80000) && !(f->fl[2] & 0x100000) && !(f->fl[2] & 0x200000) && !(f->fl[2] & 0x08000000)) {
            r = f->in.w36[3];
            if (r == 0xFFFF) {
                f->in.l32 |= 0x100000;
            } else {
                f->in.l32 &= ~0x100000;
            }
            return r;
        }
    }
    if ((f->in.l32 & 256)) {
        if ((f->fl[2] & 0x02000000)) {
            r = f->in.w36[8];
            if (r == 0xFFFF) {
                f->in.l32 |= 0x2000000;
            } else {
                f->in.l32 &= ~0x2000000;
            }
            return r;
        }
    }
    if ((f->in.l32 & 1024)) {
        if ((f->fl[2] & 0x200000)) {
            r = f->in.w36[10];
            if (r == 0xFFFF) {
                f->in.l32 |= 0x8000000;
            } else {
                f->in.l32 &= ~0x8000000;
            }
            return r;
        }
    }
    if ((f->in.l32 & 512)) {
        if ((f->fl[2] & 0x100000)) {
            r = f->in.w36[9];
            if (r == 0xFFFF) {
                f->in.l32 |= 0x4000000;
            } else {
                f->in.l32 &= ~0x4000000;
            }
            return r;
        }
    }
    if (f->in.l128[0] & 1) {
        q = f->in.l136[0];
        if (rival_is_between(f, q)) {
            r = *q;
            if (r == 0xFFFF) {
                f->in.l128[1] |= 1;
            } else {
                f->in.l128[1] &= ~1;
            }
            return r;
        }
    }
    if (f->in.l128[0] & 2) {
        q = f->in.l136[1];
        if (rival_is_at(f, q)) {
            r = *q;
            if (r == 0xFFFF) {
                f->in.l128[1] |= 2;
            } else {
                f->in.l128[1] &= ~2;
            }
            return r;
        }
    }
    if (f->in.w124 & 1) {
        r = f->in.t[0].a;
        a = f->in.t[0].b;
        b = f->in.t[0].c;
        if (near_top(f, a, b)) {
            if (r == 0xFFFF) {
                f->in.w124 |= 256;
            } else {
                f->in.w124 &= ~256;
            }
            return r;
        }
    }
    if (f->in.w124 & 2) {
        r = f->in.t[1].a;
        a = f->in.t[1].b;
        b = f->in.t[1].c;
        if (near_bottom(f, a, b)) {
            if (r == 0xFFFF) {
                f->in.w124 |= 512;
            } else {
                f->in.w124 &= ~512;
            }
            return r;
        }
    }
    if (f->in.w124 & 4) {
        r = f->in.t[2].a;
        a = f->in.t[2].b;
        b = f->in.t[2].c;
        if (near_edge_behind(f, a, b)) {
            if (r == 0xFFFF) {
                f->in.w124 |= 1024;
            } else {
                f->in.w124 &= ~1024;
            }
            return r;
        }
    }
    if (f->in.w124 & 8) {
        r = f->in.t[3].a;
        a = f->in.t[3].b;
        b = f->in.t[3].c;
        if (near_edge_ahead(f, a, b)) {
            if (r == 0xFFFF) {
                f->in.w124 |= 2048;
            } else {
                f->in.w124 &= ~2048;
            }
            return r;
        }
    }
    if (f->in.w124 & 16) {
        r = f->in.t[4].a;
        a = f->in.t[4].b;
        b = f->in.t[4].c;
        other = rival_of(f->id);
        if (near_top(other, a, b)) {
            if (r == 0xFFFF) {
                f->in.w124 |= 4096;
            } else {
                f->in.w124 &= ~4096;
            }
            return r;
        }
    }
    if (f->in.w124 & 32) {
        r = f->in.t[5].a;
        a = f->in.t[5].b;
        b = f->in.t[5].c;
        other = rival_of(f->id);
        if (near_bottom(other, a, b)) {
            if (r == 0xFFFF) {
                f->in.w124 |= 8192;
            } else {
                f->in.w124 &= ~8192;
            }
            return r;
        }
    }
    if (f->in.w124 & 64) {
        r = f->in.t[6].a;
        a = f->in.t[6].b;
        b = f->in.t[6].c;
        other = rival_of(f->id);
        if (near_edge_behind(other, a, b)) {
            if (r == 0xFFFF) {
                f->in.w124 |= 16384;
            } else {
                f->in.w124 &= ~16384;
            }
            return r;
        }
    }
    if (f->in.w124 & 128) {
        r = f->in.t[7].a;
        a = f->in.t[7].b;
        b = f->in.t[7].c;
        other = rival_of(f->id);
        if (near_edge_ahead(other, a, b)) {
            if (r == 0xFFFF) {
                f->in.w124 |= 32768;
            } else {
                f->in.w124 &= ~32768;
            }
            return r;
        }
    }
    return -1;
}

/* a wait that was met with no action ends the script's wait: start it again from there */
void script_waits_restart(FTR *o)
{
    if (o->in.l32 & 0x200000) {
        script_state_mark(o);
    }
    if (o->in.l32 & 0x400000) {
        script_state_mark(o);
    }
    if (o->in.l32 & 0x800000) {
        script_state_mark(o);
    }
    if (o->in.l32 & 0x1000000) {
        script_state_mark(o);
    }
    if (o->in.l32 & 0x20000) {
        script_state_mark(o);
    }
    if (o->in.l32 & 0x40000) {
        script_state_mark(o);
    }
    if (o->in.l32 & 0x80000) {
        script_state_mark(o);
    }
    if (o->in.l32 & 0x100000) {
        script_state_mark(o);
    }
    if (o->in.l32 & 0x2000000) {
        script_state_mark(o);
    }
    if (o->in.w124 & 256) {
        script_state_mark(o);
    }
    if (o->in.w124 & 512) {
        script_state_mark(o);
    }
    if (o->in.w124 & 1024) {
        script_state_mark(o);
    }
    if (o->in.w124 & 2048) {
        script_state_mark(o);
    }
    if (o->in.w124 & 4096) {
        script_state_mark(o);
    }
    if (o->in.w124 & 8192) {
        script_state_mark(o);
    }
    if (o->in.w124 & 16384) {
        script_state_mark(o);
    }
    if (o->in.w124 & 32768) {
        script_state_mark(o);
    }
    if (o->in.l128[1] & 1) {
        script_state_mark(o);
    }
    if (o->in.l128[1] & 2) {
        script_state_mark(o);
    }
}

/* the script's commands, by number */
long (*g_script_commands[157])(unsigned short *p, FTR *o, TASK *t) = {
    script_cmd_action, script_cmd_motion, script_cmd_helper, script_cmd_helper_hitting,
    script_cmd_wait0, script_cmd_wait1, script_cmd_wait2, script_cmd_wait3,
    script_cmd_none8, script_cmd_side_mark, script_cmd_wait4, script_cmd_wait_rival_between,
    script_cmd_wait_rival_at, script_cmd_count_restart, script_cmd_place_from_owner, script_cmd_place_from_rival,
    script_cmd_flag64, script_cmd_set_w62, script_cmd_call_once, script_cmd_call,
    script_cmd_afterimage, script_cmd_afterimage_mark_off, script_cmd_escape_bit_on, script_cmd_escape_bit_off,
    script_cmd_command_held, script_cmd_skip25, script_cmd_action_at_frame, script_cmd_action_at_mark,
    script_cmd_wait_height1, script_cmd_wait_height5, script_cmd_wait_height3, script_cmd_wait_height2,
    script_cmd_wait_height7, script_cmd_wait_height6, script_cmd_wait_height0, script_cmd_wait_height4,
    script_cmd_action_after, script_cmd_action_owner_hit, script_cmd_action_position, script_cmd_action_out,
    script_cmd_wait_frame, script_body_frame, script_cmd_action_vx_down_to, script_cmd_action_vx_up_to,
    script_cmd_action_vy_down_to, script_cmd_action_vy_up_to, script_cmd_action_random, script_cmd_helper_action,
    script_cmd_end_helper, script_cmd_form, script_cmd_effects_begin, script_cmd_height,
    script_cmd_var_set, script_cmd_var_add, script_cmd_var_sub, script_cmd_action_var,
    script_cmd_action_owner_motion_over, script_cmd_action_owner_stepped, script_cmd_owner_var_set, script_cmd_owner_var_add,
    script_cmd_owner_var_sub, script_cmd_action_owner_var, script_cmd_place_once, script_cmd_turn,
    script_cmd_action_owner_mark, script_cmd_place_by_fighter, script_cmd_end, script_cmd_aim_speed,
    script_cmd_aim_speed_accel, script_cmd_aim_speed_limit, script_cmd_aim_angle, script_cmd_aim_offset,
    script_cmd_aim_owner, script_cmd_aim_rival, script_cmd_turn_to_owner, script_cmd_turn_to_rival,
    script_cmd_b927_on, script_cmd_b927_off, script_cmd_action_number, script_cmd_change_sides,
    script_cmd_action_owner_in_box, script_cmd_action_rival_in_box, script_cmd_wait5, script_cmd_wait6,
    script_cmd_wait7, script_cmd_action_owner_between, script_cmd_action_owner_at, script_cmd_side_bits_on,
    script_cmd_side_bits_off, script_cmd_action_side_bits, script_cmd_call_once2, script_cmd_call2,
    script_cmd_loop_from_here, script_cmd_loops_clear, script_cmd_fl1_bit0_off, script_cmd_action_member_number,
    script_cmd_motion_bit19_on, script_cmd_motion_bit19_off, script_cmd_afterimage_off, script_cmd_area_set,
    script_cmd_area_set2, script_cmd_helper_random, script_cmd_helper_hitting_random, script_cmd_action_members_left,
    script_cmd_action_rival_members_left, script_cmd_camera_offset, script_cmd_action_player_flag, script_cmd_player_flag2_on,
    script_cmd_owner_action_by_stance, script_cmd_pad_lock, script_cmd_pad_unlock, script_cmd_action_faces_away,
    script_cmd_action_rival_number, script_cmd_action_team_life, script_cmd_action_rival_team_life, script_cmd_action_mate_number,
    script_cmd_action_rival_mate_number, script_cmd_action_time, script_cmd_action_place, script_cmd_action_after_random,
    script_cmd_wait8, script_cmd_var_set_random, script_cmd_var_add_random, script_cmd_var_sub_random,
    script_cmd_owner_var_set_random, script_cmd_owner_var_add_random, script_cmd_owner_var_sub_random, script_cmd_face,
    script_cmd_action_owner_hit_by, script_cmd_action_on_target, script_cmd_action_guarding, script_cmd_aim_run,
    script_cmd_turn_run, script_cmd_fighter_number_add, script_cmd_helper_place, script_cmd_wait10,
    script_cmd_wait9, script_cmd_effects_end, script_cmd_aim_stop, script_cmd_move_stop,
    script_cmd_move_speed, script_cmd_move_speed_accel, script_cmd_move_speed_to, script_cmd_target_set,
    script_cmd_action_in_air, script_cmd_facing_flags, script_cmd_fighter_bits_on, script_cmd_fighter_bits_off,
    script_cmd_action_fighter_bits, script_cmd_place_edge_behind, script_cmd_place_edge_ahead, script_cmd_place_top,
    script_cmd_face_as_fighter, script_cmd_member_number_add, script_cmd_place, script_cmd_flips32,
    script_cmd_flips16,
};
