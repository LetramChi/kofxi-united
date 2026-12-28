/* cpu.c - the computer's play: what a fighter does when nobody holds its stick. From how far the
 * other is and what it is doing it picks a pack of actions, from the pack an action, and plays the
 * action's script; and it reacts (guards, dodges, jumps shots, calls its team) by the odds of
 * the level's tables
 * @base 8C0E23BC */
#include <mathf.h>
#include "kofxi.h"

/* a fighter, as far as the computer looks at it */
typedef struct FTR {
    short x;                    /* 0: x */
    short y;                    /* 2: y */
    char unk4[20];
    long vx;                    /* 24: how fast it goes sideways */
    long vy;                    /* 28: and up */
    char unk32[108];
    unsigned char flips;        /* 140: 2 facing left */
    char unk141[79];
    unsigned long id;           /* 220: who it is */
    char unk224[10];
    unsigned short chr;         /* 234: the character */
    short action;               /* 236: its move */
    char unk238[9];
    unsigned char form;
    char unk248[268];
    unsigned char doing;        /* 516: its condition: what it is doing */
    char unk517[3];
    unsigned char *cpu_script;  /* 520: the script of the action it plays ("PlayNo") */
    short cpu_timer;            /* 524: "PlayTimer" */
    short w526;
    unsigned char cpu_wait;     /* 528: how long it waits before the next action */
    unsigned char cpu_wait_step; /* 529: the wait's step */
    char unk530[2];
    long cpu_new;               /* 532: the command is new */
    long l536;
    unsigned char b540;         /* 540: the command */
    char unk541[3];
    long cpu_waited;            /* 544: the wait is over */
    short w548;
    unsigned short w550;
    short cpu_since;            /* 552: frames since the command */
    short w554;
    short w556;
    char unk558[2];
    unsigned char *p560;        /* 560: the command that goes with another */
    unsigned short cpu_failed;  /* 564: the conditions that failed */
    char unk566[2];
    unsigned long cpu_flags;    /* 568: the command's flags */
    unsigned long cpu_reacted;  /* 572: what it has reacted to already */
    short w576;                 /* 576: what it does about a shot */
    short cpu_action_timer;     /* 578: "ActionTimer" */
    short w580;
    short w582;                 /* 582: before it looks at the next shot */
    short cpu_buttons;          /* 584: the buttons it holds */
    unsigned short cpu_direction; /* 586: and in which direction */
    short cpu_move;             /* 588: the move it waits for */
    char unk590[2];
    unsigned char *p592;
    unsigned char b596;
    unsigned char cpu_distance; /* 597: "Distance" */
    unsigned short cpu_pack;    /* 598: "PackNo" */
    unsigned short cpu_action;  /* 600: "ActionNo" */
    unsigned char cpu_rival_doing; /* 602: "D_Cond": what the other is doing */
    unsigned char cpu_level;    /* 603: "Level" */
    unsigned char b604;
    unsigned char cpu_member;   /* 605: the member to call */
    unsigned char b606;
    unsigned char b607;
    unsigned char b608;
    char unk609[7];
    char b616;
    char unk617[24];
    unsigned char b641;         /* 641: the super's flags */
    char b642;
    char unk643[521];
    unsigned long flags0;       /* 1164: what it is doing, in bits */
    unsigned long flags1;
    unsigned long flags2;       /* 1172: what is happening to it */
    unsigned long flags3;
    char unk1180[148];
    unsigned long throw_flags;
} FTR;

typedef struct {
    long unk[4];
    FTR *work;                  /* 16 */
} TASK;

typedef struct {
    char unk0[8];
    short w8;                   /* 8 */
    char unk10[22];
} MEMB;

/* a side */
typedef struct {
    char b0;
    unsigned char on_floor;     /* 1: who came in first */
    char b2;
    unsigned char b3;           /* 3: who is in */
    char b4;
    unsigned char members;      /* 5: how many */
    char unk6[34];
    unsigned char order[3];     /* 40: their order */
    char unk43[3];
    short w46[5];               /* 46 */
    long gauge[2];              /* 56: its power */
    char unk64[88];
    TASK *helpers[6];           /* 152: its shots */
    char bullet_controls[32];
    TASK *bullets[8];           /* 208 */
    char afterimages[12];
    MEMB m[3];                  /* 252 */
    char unk348[156];
} PSLOT;

/* the stage's limits */
typedef struct {
    short w0;
    short ground;               /* 2 */
    short left;                 /* 4 */
    short right;                /* 6 */
} LIMITS;

typedef struct {
    short top;
    short bottom;
    short left;
    short right;
} EDGES;

extern PSLOT g_teams[4];
extern LIMITS g_stage_limits;
extern EDGES g_screen_limits;
extern long g_debug_bits2[];    /* the debug switches */
extern unsigned char g_debug_work[32];

void njPrint(long loc, const char *fmt, ...);
void cpu_debug_lines(long mode, FTR *o, FTR *q);
long pad_of(unsigned long id);
void cpu_command_feed(long port, short ch, long idx);
long motion_feed(long port, long ch, unsigned short m, unsigned short lv);
unsigned short command_field(long port, short ch, long idx, long which);
long cpu_copy_command(FTR *o);
short motion_is_over(void *a);
unsigned short screen_edges_passed(FTR *o);
FTR *rival_of(unsigned long id);
short member_life(unsigned long id);
long team_members_left(long side);
unsigned char change_in_combo_allowed(FTR *o, unsigned char dir);
unsigned char change_when_hit_allowed(FTR *o, unsigned char dir);
unsigned char change_in_pose_allowed(FTR *o, unsigned char dir);
short change_wait_over(unsigned long id);
long throw_range_members(FTR *b, long s);
long throw_range_helpers(FTR *b, long s);
long throw_range_partners(FTR *b, long s);
void *cpu_character_block(unsigned long id, long ch, long n, long k);
void *cpu_odds_block(unsigned char a, unsigned char k);
void *cpu_level_block(unsigned char k);
long rand(void);                  /* the library's rand */

void cpu_clear(FTR *o);
long cpu_frame(FTR *o);
long cpu_pick_action(long how, FTR *o);
void cpu_script_restart(FTR *o);
long cpu_react(FTR *o);
long cpu_react_to_bullets(FTR *o);
long cpu_bullet_ahead(long all, FTR *o, TASK *t, long *near);
long cpu_react_to_bullet(FTR *o, FTR *b);
void cpu_debug_lines(long mode, FTR *o, FTR *q);
void cpu_guard_always(FTR *o);
void cpu_guard_after_hit(FTR *o);
long cpu_ask_odds1(FTR *o);
long cpu_ask_odds2(FTR *o);
long cpu_bullet_answer(FTR *o);
long cpu_throw_answer(FTR *o);
long cpu_jump_sometimes(FTR *o);
long cpu_copy_sometimes(FTR *o);
long cpu_roll_sometimes(FTR *o);
long cpu_roll_forward(FTR *o);
long cpu_roll_back(FTR *o);
void cpu_member_to_call(FTR *o);
long cpu_answer_attack(FTR *o, FTR *b);
void cpu_pack_pick(FTR *o);
void cpu_step_do(unsigned char c, FTR *o);
long cpu_step_is_over(unsigned char c, FTR *o);
void cpu_guard_kind_set(FTR *o, FTR *q);
void cpu_guard_stick(FTR *o, FTR *q);
void cpu_hold_buttons(FTR *o);
void cpu_step_bullet_answer(FTR *o);
void cpu_step_call_member(FTR *o);
void cpu_step_keep_guard(FTR *o);
long cpu_step_answer(FTR *o, FTR *b);
long cpu_step_dodge(FTR *o, FTR *b);
long cpu_come_near(FTR *o, FTR *b, long n);
void cpu_step_punish(FTR *o);
long cpu_step_kind(unsigned char c);
long cpu_step_number(unsigned char c, long k);
long cpu_level(FTR *o);
long cpu_life_left(FTR *o);
long cpu_life_against(FTR *o);
long cpu_time_left(void);
unsigned char cpu_stance(FTR *o, unsigned char *p);
long cpu_distance_band(FTR *o);
long cpu_distance_to(FTR *o, FTR *b);
long cpu_situation(FTR *o);
long cpu_rival_near(FTR *o);
long cpu_attack_reaches(FTR *o, FTR *b);
long cpu_pick_level(void);
long cpu_pick_of_three(void);
long cpu_way(FTR *o);
long cpu_step_goes_back(unsigned char c);
long cpu_stage(void);
long cpu_difficulty(void);
long cpu_guard_needed(FTR *o, FTR *b);
long cpu_chance(long k);
long cpu_pick(long k, long n);
long cpu_guard_height_pick(FTR *b);
long cpu_wait_time(long n);
long cpu_odds_last(void);
unsigned char cpu_rival_action(FTR *o);
unsigned char cpu_rival_action_now(FTR *o);
unsigned char attack_guard_kind(unsigned char c);
unsigned char team_members_out(long side);
unsigned char cpu_match_level(FTR *o, FTR *q);
long cpu_step_is_kind(unsigned char c, long k);
long cpu_change_possible(FTR *o, unsigned char dir);
long cpu_change_in_combo_possible(FTR *o);
long cpu_corner(FTR *o, FTR *q, long near, long far);
void cpu_flags_note(FTR *o);
long cpu_ask_result(long n, FTR *o);
long cpu_ask_gauge(long n, FTR *o);
long cpu_ask_member_ready(long n, FTR *o);
long cpu_ask_chance(long n, FTR *o);
long cpu_ask_life(long n, FTR *o);
long cpu_ask_member(long n, FTR *o);
long cpu_ask_time(long n, FTR *o);
long cpu_ask_state(long n, FTR *o);
long cpu_ask_combo(long n, FTR *o);
long cpu_ask_waited(long n, FTR *o);
long cpu_wait_of_level(void);
long cpu_next_step_find(FTR *o);
void cpu_next_step_early(FTR *o);
long cpu_ask_next_kind(FTR *o);
void cpu_step_stand(long n, FTR *o);
void cpu_guard(long how, FTR *o);
void cpu_step_walk(long n, FTR *o);
void cpu_step_jump(long n, FTR *o);
void cpu_step_normal(long n, FTR *o);
void cpu_step_normal_held(long n, FTR *o);
void cpu_normal_input(long n, FTR *o);
void cpu_step_button(long n, FTR *o);
void cpu_step_until_distance(long n, FTR *o);
void cpu_step_wait(long n, FTR *o);
void cpu_step_special(long n, FTR *o);
void cpu_step_random(long n, FTR *o);
void cpu_step_none(long n, FTR *o);
void cpu_step_repeat(long n, FTR *o, long any);
long cpu_over_walk(long k, long n, FTR *o);
long cpu_over_timer(long k, long n, FTR *o);
long cpu_over_jump(long k, long n, FTR *o);
long cpu_over_move(long k, long n, FTR *o);
long cpu_over_distance(long k, long n, FTR *o);
long cpu_over_state(long k, long n, FTR *o);
long cpu_over_result(long k, long n, FTR *o);
long cpu_over_ask(long k, long n, FTR *o);
long cpu_over_end(long k, long n, FTR *o);

/* the actions of a pack that each level chooses from */
const unsigned char g_8C113050[8] = { 0, 1, 3, 5, 7, 9, 11, 12 };
const unsigned char g_8C113058[3] = { 16, 17, 18 };
const unsigned char g_8C11305B[3] = { 20, 21, 22 };

/* how each condition is guarded: 1 to 3 standing, 4 crouching */
const unsigned char g_8C11305E[256] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4,
    1, 2, 3, 4, 1, 2, 3, 4, 1, 2, 3, 4, 1, 2, 3, 4,
    1, 2, 3, 4, 1, 2, 3, 4, 1, 2, 3, 4, 1, 2, 3, 4,
    1, 2, 3, 4, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    3, 3, 3, 4, 4, 4, 3, 3, 3, 4, 4, 4, 3, 3, 3, 4,
    4, 4, 1, 1, 1, 3, 3, 3, 0, 0, 0, 0, 0, 0, 3, 4,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* and how far it reaches */
const unsigned char g_8C11315E[256] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1,
    2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5,
    1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4,
    5, 5, 5, 5, 1, 2, 3, 4, 5, 1, 2, 3, 4, 5, 1, 2,
    3, 4, 5, 1, 2, 3, 4, 5, 1, 2, 3, 4, 5, 1, 2, 3,
    4, 5, 0, 0, 0, 0, 0, 0, 6, 6, 6, 6, 0, 0, 0, 0,
    2, 2, 2, 3, 3, 3, 2, 2, 2, 3, 3, 3, 1, 2, 3, 4,
    5, 2, 2, 2, 3, 3, 3, 2, 2, 2, 5, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    2, 2, 3, 2, 2, 3, 3, 3, 3, 3, 3, 3, 2, 2, 3, 2,
    2, 3, 2, 2, 3, 2, 2, 3, 2, 2, 3, 2, 2, 3, 3, 2,
    1, 2, 3, 4, 5, 1, 2, 3, 4, 5, 1, 2, 3, 4, 5, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* how high it goes */
const unsigned char g_8C11325E[256] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 2, 3, 1, 2, 3, 1, 2, 3, 1, 2, 3, 0, 0, 0, 0,
    0, 1, 2, 3, 1, 2, 3, 1, 2, 3, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 2, 3, 1, 2, 3, 1, 2, 3, 1, 2, 3, 1, 2, 3, 0,
    1, 2, 3, 1, 2, 3, 1, 2, 3, 1, 2, 3, 1, 2, 3, 1,
    2, 3, 1, 2, 3, 1, 2, 3, 1, 2, 3, 1, 2, 3, 4, 4,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* and what kind of shot it is */
const unsigned char g_8C11335E[256] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 8, 8, 8, 9, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 5, 5, 5, 5, 5, 0,
    1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3,
    3, 3, 3, 3, 3, 4, 4, 4, 6, 6, 6, 6, 6, 6, 7, 7,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

const long g_8C113460[2] = { 21, 43 };
/* the last command of each kind */
const long g_8C113468[20] = {
    9, 15, 35, 47, 62, 73, 79, 121, 127, 175,
    191, 193, 200, 208, 215, 229, 237, 242, 253, 255,
};

/* how each kind of command is played */
void (*g_cpu_steps[20])(long n, FTR *o) = {
    cpu_step_stand, cpu_guard, cpu_step_walk, cpu_step_jump,
    cpu_step_normal, cpu_step_button, cpu_step_until_distance, cpu_step_wait,
    cpu_step_none, cpu_step_special, cpu_step_random, cpu_step_none,
    cpu_step_none, cpu_step_none, cpu_step_none, cpu_step_none,
    cpu_step_none, cpu_step_none, cpu_step_none, cpu_step_none,
};

/* when it is over: 0 not yet, 1 yes, 2 yes and the next one starts at once */
long (*g_cpu_steps_over[20])(long k, long n, FTR *o) = {
    cpu_over_walk, cpu_over_timer, cpu_over_walk, cpu_over_jump,
    cpu_over_move, cpu_over_move, cpu_over_distance, cpu_over_timer,
    cpu_over_state, cpu_over_move, cpu_over_move, cpu_over_ask,
    cpu_over_ask, cpu_over_ask, cpu_over_ask, cpu_over_ask,
    cpu_over_result, cpu_over_ask, cpu_over_ask, cpu_over_end,
};

/* and those that only ask something */
#define NONE ((long (*)(long, FTR *))cpu_step_none)
long (*g_cpu_asks[20])(long n, FTR *o) = {
    NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE,
    cpu_ask_state, NONE, NONE, cpu_ask_member_ready,
    cpu_ask_chance, cpu_ask_life, cpu_ask_gauge, cpu_ask_member,
    cpu_ask_result, cpu_ask_time, cpu_ask_combo, NONE,
};

/* the option's settings and the test menu's */
unsigned char g_cpu_debug_row = 0;          /* the debug lines' row */
unsigned char g_cpu_level_setting = 0;          /* the difficulty */
unsigned char g_cpu_stage_setting = 0;          /* the stage */
unsigned short g_cpu_time = 0;         /* the time left */
char g_8C131E2E = 0;                   /* what the test menu adds to the level */
long g_8C131E30 = 0;
unsigned short g_8C131E34 = 0;                  /* the action the test menu plays */
long g_8C131E38 = 0;
long g_8C131E3C = 0;
long g_8C131E40 = 0;
long g_8C131E44 = 0;                   /* guarding by itself since it was hit */
unsigned char g_8C131E48 = 0;          /* and for how long it has not been */
char g_8C131E49 = 0;                   /* the grade's parts */
char g_8C131E4A = 0;
char g_8C131E4B = 0;
char g_8C131E4C = 0;
char g_8C131E4D = 0;
char g_8C131E4E = 0;

/* the file's variables, in the order they have in RAM (8C36A294-8C36A320) */
unsigned char g_cpu_grade;               /* the grade */
unsigned char g_cpu_guard;               /* the guard */
FTR *g_cpu_guard_from;                        /* who it guards from */
FTR *g_8C36A29C;                        /* the shot it has seen */
unsigned char g_8C36A2A0[128];          /* nothing refers to it */

void cpu_clear(FTR *o)
{
    o->cpu_script = 0;
    o->cpu_timer = 0;
    o->w526 = 0;
    o->cpu_wait = 0;
    o->cpu_wait_step = 0;
    o->cpu_new = 1;
    o->l536 = 1;
    o->b540 = 255;
    o->cpu_waited = 0;
    o->w548 = 0;
    o->w550 = 0;
    o->p560 = 0;
    o->cpu_failed = 0;
    o->cpu_flags = 0;
    o->cpu_reacted = 0;
    o->w576 = 0;
    o->cpu_action_timer = 0;
    o->w580 = 0;
    o->cpu_since = 0;
    o->w554 = 0;
    o->cpu_buttons = 0;
    o->cpu_direction = 0;
    o->w556 = 0;
    o->b596 = 0;
    o->cpu_move = 0;
    o->b606 = 0;
    o->b607 = 0;
    o->b608 = 0;
}

long cpu_frame(FTR *o)
{
    long next;
    FTR *q;
    long wait;
    long again;
    long r;
    long side;
    long mine;
    long n;

    if (!o) {
        return 0;
    }
    q = rival_of(o->id);
    if (!q) {
        return 0;
    }
    side = (q->id & 12) >> 2;
    mine = (o->id & 12) >> 2;
    if (o->flags3 & 64 && o->b606 != o->form) {
        cpu_clear(o);
        o->b606 = o->form;
    }
    o->cpu_action_timer++;
    next = 0;
    o->cpu_reacted &= ~65536;
    g_cpu_grade = cpu_level(o);
    if (!g_8C131E30) {
    }
    if (o->flags2 & 1 || o->flags0 & 8192) {
        o->cpu_flags |= 32;
    }
    if (o->flags2 & 1) {
        if (!(o->cpu_reacted & 0x40000)) {
            o->cpu_script = 0;
            o->cpu_reacted |= 0x40000;
        }
    } else {
        o->cpu_reacted &= ~0x40000;
    }
    if (o->flags0 & 8192 && screen_edges_passed(o)) {
        o->cpu_script = 0;
    }
    if (cpu_react(o)) {
        o->cpu_buttons = 0;
        o->cpu_direction = 0;
        return 0;
    }
    if (!(o->cpu_flags & 64) && cpu_react_to_bullets(o)) {
        o->cpu_buttons = 0;
        o->cpu_direction = 0;
        return 0;
    }
    if (o->cpu_action_timer > 2400) {
        next = 1;
    }
    if (!o->cpu_script) {
        next = 1;
    } else if (o->cpu_script[0] == 255) {
        next = 1;
    }
    if (next) {
        switch (o->cpu_wait_step) {
        case 0:
            wait = cpu_wait_of_level();
            if (wait < 0) {
                wait = 0;
            }
            o->cpu_wait = wait;
            o->cpu_wait_step = 1;
        case 1:
            if (o->cpu_wait) {
                o->cpu_wait--;
                return 0;
            }
            o->cpu_wait_step = 2;
        case 2:
            if (!(o->flags1 & 2) || o->flags0 & 8192 || o->flags2 & 1 || o->flags2 & 512) {
                cpu_pack_pick(o);
                cpu_script_restart(o);
            } else {
                return 0;
            }
            break;
        }
    }
    cpu_flags_note(o);
    n = 0;
    do {
        again = 0;
        if (n > 10) {
            break;
        }
        if (!o->cpu_script) {
            o->b540 = 255;
        } else {
            o->b540 = o->cpu_script[0];
        }
        cpu_step_do(o->b540, o);
        r = cpu_step_is_over(o->b540, o);
        if (r) {
            if (o->cpu_script) {
                o->cpu_script++;
                n++;
                if (r == 2) {
                    again = 1;
                }
            }
            o->w550 = 0;
            o->w580 = o->cpu_action_timer;
            o->cpu_action_timer = 0;
        }
    } while (again);
    cpu_hold_buttons(o);
    return 0;
}

long cpu_pick_action(long how, FTR *o)
{
    long next;
    FTR *q;
    unsigned char *p;
    unsigned short *tbl;
    long side;

    q = rival_of(o->id);
    if (q == 0) {
        return 1;
    }
    side = (q->id & 12) >> 2;
    next = 0;
    if (o->flags2 & 1) {
        o->cpu_script = 0;
        return 0;
    }
    if (o->cpu_script == 0) {
        next = 1;
    } else if (o->cpu_script[0] == 255) {
        next = 1;
    }
    o->cpu_rival_doing = cpu_rival_action(o);
    cpu_distance_band(o);
    if (next != 0) {
        if (!(o->flags1 & 2) || o->flags0 & 8192 && !(o->flags0 & 16384)) {
            switch (how) {
            case 0:
                tbl = cpu_character_block(o->id, o->chr, o->form, 5);
                tbl += g_8C131E34 + 1;
                p = cpu_character_block(o->id, o->chr, o->form, 5);
                p += tbl[0];
                o->cpu_script = p;
                o->cpu_action = g_8C131E34;
                break;
            case 1:
                o->cpu_script = g_debug_work;
                o->cpu_action = 0;
                break;
            }
            cpu_script_restart(o);
        } else {
            return 1;
        }
    }
    return 0;
}

void cpu_script_restart(FTR *o)
{
    o->w580 = o->cpu_action_timer;
    o->cpu_action_timer = 0;
    o->cpu_wait_step = 0;
    o->w550 = 0;
    o->cpu_flags = 0;
    o->cpu_failed = 0;
    o->cpu_new = 1;
    o->w556 = 0;
    o->cpu_move = 0;
    o->cpu_reacted &= ~0x20000;
    o->cpu_since = 0;
    o->w554 = 0;
    o->cpu_buttons = 0;
    o->cpu_direction = 0;
    o->b607 = 0;
    o->b608 = 0;
}

long cpu_react(FTR *o)
{
    FTR *q;
    long side;

    q = rival_of(o->id);
    if (q == 0) {
        return 1;
    }
    side = (q->id & 12) >> 2;
    if (q->flags3 & 16384) {
        if (!(o->cpu_reacted & 2) && o->flags2 & 1) {
            o->cpu_reacted |= 2;
            if (cpu_copy_sometimes(o) != 0) {
            }
        }
        o->cpu_script = 0;
        return 1;
    }
    o->cpu_reacted &= ~2;
    if (o->flags3 & 8192) {
        if (!(o->cpu_reacted & 1) && o->vy < 0) {
            o->cpu_reacted |= 1;
            if (cpu_roll_sometimes(o) != 0) {
            }
        }
        o->cpu_script = 0;
        return 1;
    }
    o->cpu_reacted &= ~1;
    if (o->flags2 & 128) {
        if (cpu_jump_sometimes(o) != 0) {
        }
        return 1;
    }
    if (g_8C131E3C != 0) {
        if (o->flags2 & 1 || o->flags2 & 1024) {
            if (!(o->cpu_reacted & 16384)) {
                o->cpu_reacted |= 16384;
                cpu_member_to_call(o);
            }
            if (o->cpu_reacted & 32768) {
                cpu_step_call_member(o);
                return 1;
            }
        } else {
            o->cpu_reacted &= ~16384;
            o->cpu_reacted &= ~32768;
        }
    }
    return 0;
}

long cpu_react_to_bullets(FTR *o)
{
    FTR *q;
    long side;
    TASK *t;
    long i;
    long near;
    long r;

    q = rival_of(o->id);
    if (q == 0) {
        return 1;
    }
    side = (q->id & 12) >> 2;
    near = 0;
    for (i = 0; i < 6; i++) {
        t = g_teams[side].helpers[i];
        if (cpu_bullet_ahead(1, o, t, &near) != 0) {
            return 1;
        }
    }
    for (i = 0; i < 8; i++) {
        t = g_teams[side].bullets[i];
        if (cpu_bullet_ahead(0, o, t, &near) != 0) {
            return 1;
        }
    }
    if (near == 0) {
        o->cpu_reacted &= ~16;
        o->cpu_reacted &= ~32;
        o->cpu_reacted &= ~64;
    }
    if ((q->doing >= 120 && q->doing <= 127) || (q->doing >= 140 && q->doing <= 150) || (q->doing >= 176 && q->doing <= 181) || (q->doing >= 216 && q->doing <= 221)) {
        o->cpu_reacted |= 2048;
    } else {
        o->cpu_reacted &= ~2048;
    }
    if (throw_range_members(o, side) != 0) {
        if (!(o->flags2 & 512)) {
            r = 0;
            if (!(o->cpu_reacted & 256)) {
                o->cpu_reacted |= 256;
                r = cpu_ask_odds1(o);
            } else if (q->flags3 & 128) {
                r = cpu_ask_odds2(o);
            }
            if (r != 0) {
                cpu_step_punish(o);
                return 1;
            }
        }
    } else {
        o->cpu_reacted &= ~512;
        o->cpu_reacted &= ~1024;
        o->cpu_reacted &= ~256;
    }
    if (o->flags2 & 1024) {
        if (!(o->cpu_reacted & 4)) {
            o->cpu_reacted |= 4;
            if (cpu_bullet_answer(o) != 0) {
                o->cpu_reacted |= 8;
            }
        }
        if (o->cpu_reacted & 8) {
            cpu_step_bullet_answer(o);
        }
        o->cpu_script = 0;
    } else {
        o->cpu_reacted &= ~4;
        o->cpu_reacted &= ~8;
    }
    if (o->cpu_reacted & 1024) {
        cpu_step_keep_guard(o);
    }
    if (o->flags2 & 512) {
        o->cpu_reacted |= 512;
        if (q->flags3 & 128 && cpu_throw_answer(o) != 0) {
            o->cpu_script = 0;
        }
        return 1;
    }
    return 0;
}

long cpu_bullet_ahead(long all, FTR *o, TASK *t, long *near)
{
    FTR *b;

    if (t == 0) {
        return 0;
    }
    b = t->work;
    if (b == 0) {
        return 0;
    }
    if (!(b->flags1 & 1)) {
        return 0;
    }
    if (o->flips & 2) {
        if (o->x > b->x) {
            return 0;
        }
    } else if (o->x < b->x) {
        return 0;
    }
    *near = 1;
    o->cpu_reacted |= 4;
    if (cpu_react_to_bullet(o, b) != 0) {
        if (all == 0) {
        } else {
        }
        return 1;
    }
    return 0;
}

long cpu_react_to_bullet(FTR *o, FTR *b)
{
    long unk0[2];

    o->w582--;
    if ((b->doing >= 120 && b->doing <= 127) || (b->doing >= 140 && b->doing <= 152) || (b->doing >= 216 && b->doing <= 221) || b->doing == 191) {
        o->cpu_reacted |= 2048;
    } else {
        o->cpu_reacted &= ~2048;
    }
    g_8C36A29C = b;
    if (!(o->cpu_reacted & 32)) {
        if (o->w582 <= 0) {
            o->cpu_reacted &= ~16;
        }
        if (!(o->cpu_reacted & 16)) {
            o->cpu_reacted |= 16;
            o->w582 = cpu_odds_last();
            cpu_answer_attack(o, b);
        }
    }
    if (o->cpu_reacted & 32) {
        if (o->w582 <= 0) {
            o->cpu_reacted &= ~32;
        }
        if (cpu_step_answer(o, b) != 0) {
            return 1;
        }
    }
    return 0;
}

/* the test menu's lines: what the computer is doing, and why */
void cpu_debug_lines(long mode, FTR *o, FTR *q)
{
    long y = 13;
    long n;
    unsigned char lv;
    unsigned char no;
    char *type[3] = { "", "STAND", "CROUCH" };
    char *range[6] = { "", "S.SHORT", "SHORT", "MIDDLE", "LONG", "S.LONG" };
    char *flag[2] = { "Off", "On" };
    char *level[3] = { "Ground", "Up    ", "Down  " };

    if ((g_debug_bits2[0] & 32) == 0) {
        return;
    }
    switch (mode) {
    case 0:
        njPrint(LOC(y, g_cpu_debug_row), "Mode : Play");
        njPrintColor(0xFFFF0000);
        njPrint(LOC(y + 4, g_cpu_debug_row), "Distance %d", o->cpu_distance);
        njPrintColor(0xFF0088FF);
        njPrint(LOC(y + 5, g_cpu_debug_row), "PackNo   %X", o->cpu_pack);
        njPrintColor(0xFFDDDD00);
        njPrint(LOC(y + 6, g_cpu_debug_row), "ActionNo %X", o->cpu_action);
        njPrintColor(0xFFFF0000);
        njPrint(LOC(y + 7, g_cpu_debug_row), "PlayNo   %X", o->b540);
        njPrint(LOC(y + 8, g_cpu_debug_row), "PlayTimer %d", o->cpu_timer);
        njPrint(LOC(y + 9, g_cpu_debug_row), "ActionTimer %d", o->cpu_action_timer);
        break;
    case 1:
        njPrintColor(0xFFFF0000);
        njPrint(LOC(y, g_cpu_debug_row), "Mode : TestPlay");
        njPrint(LOC(y + 4, g_cpu_debug_row), "Distance %d", o->cpu_distance);
        njPrintColor(0xFFDDDD00);
        njPrint(LOC(y + 5, g_cpu_debug_row), "ActionNo %X", o->cpu_action);
        njPrintColor(0xFFFF0000);
        njPrint(LOC(y + 6, g_cpu_debug_row), "PlayNo   %X", o->b540);
        njPrint(LOC(y + 7, g_cpu_debug_row), "PlayTimer %d", o->cpu_timer);
        break;
    case 2:
        njPrintColor(0xFFFFFFFF);
        njPrint(LOC(y, g_cpu_debug_row), "Mode : Wait %d/%d", o->cpu_wait, cpu_wait_of_level());
        break;
    case 3:
        njPrintColor(0xFFFFFF00);
        njPrint(LOC(y, g_cpu_debug_row), "Mode : Guard");
        break;
    case 4:
        njPrintColor(0xFF00FF00);
        njPrint(LOC(y, g_cpu_debug_row), "Mode : HGuard");
        break;
    case 5:
        njPrintColor(0xFF0000FF);
        njPrint(LOC(y, g_cpu_debug_row), "Mode : Down");
        break;
    case 6:
        njPrintColor(0xFF0000FF);
        njPrint(LOC(y, g_cpu_debug_row), "Mode : Throw");
        break;
    case 13:
        njPrintColor(0xFF0000FF);
        njPrint(LOC(y, g_cpu_debug_row), "Mode : Piyo");
        break;
    case 7:
        njPrintColor(0xFF00FFFF);
        njPrint(LOC(y, g_cpu_debug_row), "Mode : Bullet");
        njPrintColor(0xFFFF0000);
        break;
    case 8:
        njPrintColor(0xFF888888);
        break;
    case 9:
        njPrintColor(0xFFFF0000);
        njPrint(LOC(y, g_cpu_debug_row), "Mode : Deffence");
        break;
    case 10:
        njPrintColor(0xFF00FFFF);
        switch (o->w576) {
        case 0:
            njPrint(LOC(y + 10, g_cpu_debug_row), "Flag : BulletGuard");
            break;
        case 1:
            njPrint(LOC(y + 10, g_cpu_debug_row), "Flag : BulletStep");
            break;
        default:
            njPrint(LOC(y + 10, g_cpu_debug_row), "Flag : BulletJump");
            break;
        }
        break;
    case 11:
        njPrintColor(0xFFFF8800);
        njPrint(LOC(y, g_cpu_debug_row), "Mode : Option");
        njPrintColor(0xFFFF0000);
        njPrint(LOC(y + 4, g_cpu_debug_row), "OptionD_Cond %X", q->doing);
        break;
    case 12:
        if (g_cpu_guard_from) {
            n = g_cpu_guard_from->doing;
        } else {
            n = o->doing;
        }
        njPrintColor(0xFFFF0000);
        njPrint(LOC(y, g_cpu_debug_row), "Mode : AutoGuard");
        njPrint(LOC(y + 1, g_cpu_debug_row), "D_Cond     %X", n);
        njPrint(LOC(y + 2, g_cpu_debug_row), "Distance   %d", o->cpu_distance);
        njPrint(LOC(y + 3, g_cpu_debug_row), "GuardType  %s", type[g_cpu_guard]);
        njPrint(LOC(y + 4, g_cpu_debug_row), "GuardRange %s", range[g_8C11315E[n]]);
        return;
        break;
    case 14:
        if (g_cpu_guard_from) {
            n = g_cpu_guard_from->doing;
        } else {
            n = o->doing;
        }
        njPrintColor(0xFFFF0000);
        njPrint(LOC(y, g_cpu_debug_row), "Mode : FirstAutoGuard");
        njPrint(LOC(y + 1, g_cpu_debug_row), "D_Cond     %X", n);
        njPrint(LOC(y + 2, g_cpu_debug_row), "Distance   %d", o->cpu_distance);
        njPrint(LOC(y + 3, g_cpu_debug_row), "GuardType  %s", type[g_cpu_guard]);
        njPrint(LOC(y + 4, g_cpu_debug_row), "GuardRange %s", range[g_8C11315E[n]]);
        if (g_8C131E44 == 0) {
            njPrintColor(0xFF0000FF);
        }
        njPrint(LOC(y + 5, g_cpu_debug_row), "GuardFlag   %s", flag[g_8C131E44]);
        return;
        break;
    }
    njPrintColor(0xFFFF0000);
    njPrint(LOC(y + 1, g_cpu_debug_row), "Grade %2d(%d+%d+%d+%d+%d+%d)", g_cpu_grade, g_8C131E49, g_8C131E4A,
        g_8C131E4B, g_8C131E4C, g_8C131E4D, g_8C131E4E);
    lv = o->cpu_level >> 6;
    no = o->cpu_level & 63;
    njPrint(LOC(y + 2, g_cpu_debug_row), "Level %s %d(%d)", level[lv], no, g_8C131E2E);
    if (mode != 7 && mode != 10) {
        njPrintColor(0xFFDD00DD);
        njPrint(LOC(y + 3, g_cpu_debug_row), "D_Cond   %X", o->cpu_rival_doing);
    }
    njPrintColor(0xFFFF0000);
    njPrint(LOC(y + 9, g_cpu_debug_row), "ActionTimer %d", o->cpu_action_timer);
}

void cpu_guard_always(FTR *o)
{
    FTR *q;
    long side;
    long mine;
    long unk0;

    q = rival_of(o->id);
    if (q == 0) {
        return;
    }
    side = (q->id & 12) >> 2;
    mine = (o->id & 12) >> 2;
    g_cpu_guard = 0;
    g_cpu_guard_from = 0;
    cpu_distance_band(o);
    cpu_guard(2, o);
}

void cpu_guard_after_hit(FTR *o)
{
    FTR *q;
    long side;
    long mine;
    long unk0;

    q = rival_of(o->id);
    if (q == 0) {
        return;
    }
    side = (q->id & 12) >> 2;
    mine = (o->id & 12) >> 2;
    g_cpu_guard = 0;
    g_cpu_guard_from = 0;
    cpu_distance_band(o);
    if (!(o->flags2 & 512) && !(o->flags2 & 1)) {
        g_8C131E48++;
    } else if (o->flags2 & 1) {
        g_8C131E48 = 0;
        g_8C131E44 = 1;
    }
    if (o->flags2 & 512) {
        g_8C131E48 = 0;
    }
    if (g_8C131E48 > 15) {
        g_8C131E44 = 0;
    }
    if (g_8C131E44 != 0) {
        cpu_guard(2, o);
    }
}

long cpu_ask_odds1(FTR *o)
{
    long unk8[4];
    FTR *q;
    long mine;

    mine = (o->id & 12) >> 2;
    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    if (o->cpu_reacted & 2048) {
        return 0;
    }
    if (cpu_chance(1) == 0) {
        return 0;
    }
    return 1;
}

long cpu_ask_odds2(FTR *o)
{
    long unk8[4];
    FTR *q;
    long mine;

    mine = (o->id & 12) >> 2;
    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    if (o->cpu_reacted & 2048) {
        return 0;
    }
    if (cpu_chance(2) == 0) {
        return 0;
    }
    return 1;
}

long cpu_bullet_answer(FTR *o)
{
    long unk8[2];
    long r;
    long unk0;

    if (cpu_chance(3) == 0) {
        return 0;
    }
    r = cpu_pick(1, 3);
    switch (r) {
    case 0:
        o->w576 = 0;
        break;
    case 1:
        o->w576 = 1;
        break;
    case 2:
        o->w576 = 2;
        break;
    }
    return 1;
}

long cpu_throw_answer(FTR *o)
{
    long unk16[2];
    long r;
    long unk8;
    FTR *q;
    long side;

    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    side = (q->id & 12) >> 2;
    if (o->cpu_reacted & 2048) {
        return 0;
    }
    if (throw_range_members(o, side) == 0) {
        return 0;
    }
    r = cpu_pick(2, 3);
    switch (r) {
    case 0:
        o->cpu_reacted &= ~1024;
        break;
    case 1:
        o->cpu_reacted |= 1024;
        break;
    case 2:
        o->cpu_reacted &= ~1024;
        return 0;
    }
    return 1;
}

long cpu_jump_sometimes(FTR *o)
{
    long unk12;
    long r;
    long unk4;
    long port;

    port = pad_of(o->id);
    if (cpu_chance(0) == 0) {
        return 0;
    }
    r = (long)((float)rand() * 0.000244140630f);
    motion_feed(port, (r + 2), 0, 1);
    return 1;
}

long cpu_copy_sometimes(FTR *o)
{
    FTR *q;

    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    if (cpu_chance(6) == 0) {
        return 0;
    }
    cpu_copy_command(o);
    return 1;
}

long cpu_roll_sometimes(FTR *o)
{
    if (cpu_roll_forward(o) != 0) {
        return 1;
    }
    if (cpu_roll_back(o) != 0) {
        return 1;
    }
    return 0;
}

long cpu_roll_forward(FTR *o)
{
    long unk8[3];
    long port;
    FTR *q;

    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    port = pad_of(o->id);
    if (cpu_chance(4) == 0) {
        return 0;
    }
    motion_feed(port, 4, 768, 1);
    return 1;
}

long cpu_roll_back(FTR *o)
{
    long unk8[3];
    long port;
    FTR *q;

    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    port = pad_of(o->id);
    if (cpu_chance(5) == 0) {
        return 0;
    }
    motion_feed(port, 8, 768, 1);
    return 1;
}

void cpu_member_to_call(FTR *o)
{
    long side;
    long i;
    long max;
    long best;
    long v;
    long r;

    r = (long)((float)rand() * 0.00012207031251f);
    if (r != 0) {
        return;
    }
    side = (o->id & 12) >> 2;
    max = 0;
    best = g_teams[side].b3;
    for (i = 0; i < g_teams[side].members; i++) {
        v = g_teams[side].m[g_teams[side].order[i]].w8;
        if (max < v) {
            max = v;
            best = i;
        }
    }
    o->cpu_member = g_teams[side].order[best];
    o->cpu_reacted |= 32768;
}

long cpu_answer_attack(FTR *o, FTR *b)
{
    long unk24[2];
    long r;
    long unk16;
    long n;
    long high;
    long type;
    long kind;

    if (cpu_chance(7) == 0 && !(o->cpu_reacted & 8192)) {
        return 0;
    }
    r = cpu_pick(4, 3);
    o->cpu_reacted |= 32;
    o->w582 = 500;
    high = g_8C11325E[b->doing];
    type = g_8C11305E[b->doing];
    kind = g_8C11335E[b->doing];
    switch (r) {
    case 0:
        if (kind == 5) {
            o->cpu_reacted &= ~16;
            o->cpu_reacted &= ~32;
            o->cpu_reacted |= 8192;
            return 0;
        }
        o->w576 = 0;
        break;
    case 1:
        if (high == 4 || kind == 2 || kind == 9) {
            o->cpu_reacted &= ~16;
            o->cpu_reacted &= ~32;
            o->cpu_reacted |= 8192;
            return 0;
        }
        o->w576 = 1;
        break;
    case 2:
        if (high == 4 || high == 3 || kind == 4 || type == 1 || kind == 8 || kind == 9) {
            o->cpu_reacted &= ~16;
            o->cpu_reacted &= ~32;
            o->cpu_reacted |= 8192;
            return 0;
        }
        o->cpu_reacted &= ~64;
        n = cpu_guard_height_pick(b);
        o->w576 = n + 2;
        break;
    }
    o->cpu_reacted &= ~8192;
    return 1;
}

void cpu_pack_pick(FTR *o)
{
    long dist;
    FTR *q;
    long cond;
    unsigned char *p;
    unsigned short *tbl;
    long unk8;
    long pack;
    long act;

    q = rival_of(o->id);
    if (q == 0) {
        return;
    }
    cond = cpu_rival_action(o);
    o->cpu_rival_doing = cond;
    if (cond == 255) {
        o->cpu_script = 0;
        return;
    }
    dist = cpu_distance_band(o);
    p = cpu_character_block(o->id, o->chr, o->form, 4);
    if (p == 0) {
        return;
    }
    p += cond * 8 + dist + 2;
    pack = p[0];
    o->cpu_pack = pack;
    p = cpu_character_block(o->id, o->chr, o->form, 3);
    if (p == 0) {
        return;
    }
    p += pack * 24 + 2;
    act = cpu_stance(o, p);
    o->cpu_action = act;
    tbl = cpu_character_block(o->id, o->chr, o->form, 5);
    if (tbl == 0) {
        return;
    }
    tbl += act + 1;
    p = cpu_character_block(o->id, o->chr, o->form, 5);
    if (p == 0) {
        return;
    }
    p += tbl[0];
    o->cpu_script = p;
}

void cpu_step_do(unsigned char c, FTR *o)
{
    long k;
    long n;

    k = cpu_step_kind(c);
    n = cpu_step_number(c, k);
    if (o->cpu_timer > 0) {
        o->cpu_timer--;
    } else {
        o->cpu_timer = 0;
    }
    g_cpu_steps[k](n, o);
}

long cpu_step_is_over(unsigned char c, FTR *o)
{
    long n;
    long k;
    long r;

    k = cpu_step_kind(c);
    n = cpu_step_number(c, k);
    r = g_cpu_steps_over[k](k, n, o);
    return r;
}

void cpu_guard_kind_set(FTR *o, FTR *q)
{
    long type;

    if (q == 0) {
        q = rival_of(o->id);
        if (q == 0) {
            return;
        }
    }
    g_cpu_guard_from = q;
    type = g_8C11305E[q->doing];
    switch (type) {
    case 1:
    case 2:
    case 3:
        g_cpu_guard = 1;
        break;
    case 4:
        g_cpu_guard = 2;
        break;
    default:
        g_cpu_guard = 1;
        break;
    }
}

void cpu_guard_stick(FTR *o, FTR *q)
{
    long type;
    long port;

    o->cpu_reacted |= 128;
    port = pad_of(o->id);
    type = g_8C11305E[q->doing];
    switch (type) {
    case 1:
    case 2:
    case 3:
        motion_feed(port, 8, 0, 1);
        break;
    case 4:
        motion_feed(port, 7, 0, 1);
        break;
    default:
        motion_feed(port, 8, 0, 1);
        break;
    }
}

void cpu_hold_buttons(FTR *o)
{
    long port;

    if (!o->cpu_buttons && !o->cpu_direction) {
        return;
    }
    port = pad_of(o->id);
    motion_feed(port, o->cpu_direction, o->cpu_buttons, 1);
}

void cpu_step_bullet_answer(FTR *o)
{
    long mine;

    mine = (o->id & 12) >> 2;
    switch (o->w576) {
    case 0:
        o->cpu_new = 1;
        cpu_step_normal(8, o);
        break;
    case 1:
        o->cpu_new = 1;
        cpu_step_normal(6, o);
        break;
    case 2:
        o->cpu_new = 1;
        cpu_step_normal(7, o);
        break;
    }
}

void cpu_step_call_member(FTR *o)
{
    long side;
    long at;
    long i;
    unsigned char none;

    at = 0;
    none = 255;
    side = (o->id & 12) >> 2;
    for (i = 0; i < g_teams[side].members; i++) {
        if (g_teams[side].order[i] == o->cpu_member) {
            at = i;
            break;
        }
    }
    switch (at) {
    case 0:
        return;
    case 1:
        if (cpu_change_possible(o, 0) != 0) {
            o->cpu_new = 1;
            cpu_step_normal(9, o);
        }
        break;
    case 2:
        if (cpu_change_possible(o, 1) != 0) {
            o->cpu_new = 1;
            cpu_step_normal(10, o);
        }
        break;
    }
}

void cpu_step_keep_guard(FTR *o)
{
    FTR *q;
    long unk0[3];

    q = rival_of(o->id);
    if (q == 0) {
        return;
    }
    if (o->cpu_reacted & 128) {
        cpu_guard(2, o);
    } else if (o->b540 == 11) {
        cpu_guard(1, o);
    } else {
        cpu_guard(0, o);
    }
    o->cpu_flags &= ~64;
}

long cpu_step_answer(FTR *o, FTR *b)
{
    long mine;
    long dist;
    long range;
    long unk8;
    long cond;
    long unk0;

    mine = (o->id & 12) >> 2;
    dist = cpu_distance_to(o, b);
    cond = b->doing;
    range = cpu_guard_needed(o, b);
    if (o->cpu_reacted & 2048) {
        return 0;
    }
    if (cpu_attack_reaches(o, b) == 0) {
        return 0;
    }
    if (range < dist) {
        return 0;
    }
    if (o->flags1 & 8192 && o->cpu_timer == 0) {
        o->cpu_reacted &= ~32;
        return 0;
    }
    switch (o->w576) {
    case 0:
        o->cpu_reacted |= 512;
        cpu_guard(2, o);
        o->cpu_flags &= ~64;
        break;
    case 1:
        if (cpu_step_dodge(o, b) == 0) {
            return 0;
        }
        break;
    case 2:
    case 3:
        if (cpu_come_near(o, b, (o->w576 - 2)) == 0) {
            return 0;
        }
        break;
    case 4:
    case 5:
        if (cpu_come_near(o, b, (o->w576 + 5)) == 0) {
            return 0;
        }
        break;
    }
    return 1;
}

long cpu_step_dodge(FTR *o, FTR *b)
{
    long dist;

    dist = cpu_distance_to(o, b);
    if (dist < 1) {
        o->cpu_reacted &= ~16;
        o->cpu_reacted &= ~32;
        o->cpu_reacted |= 8192;
        return 0;
    }
    if (!(o->cpu_reacted & 64)) {
        o->cpu_reacted |= 64;
        o->cpu_new = 1;
        cpu_step_normal(3, o);
    }
    return 1;
}

long cpu_come_near(FTR *o, FTR *b, long n)
{
    long dist;

    dist = cpu_distance_to(o, b);
    if (dist < 1) {
        o->cpu_reacted &= ~16;
        o->cpu_reacted &= ~32;
        o->cpu_reacted |= 8192;
        return 0;
    }
    if (!(o->cpu_reacted & 64)) {
        o->cpu_reacted |= 64;
        o->cpu_timer = 5;
        o->cpu_new = 1;
    }
    if (o->cpu_timer > 0) {
        o->cpu_timer--;
    } else {
        o->cpu_timer = 0;
    }
    cpu_step_jump(n, o);
    if (!o->cpu_timer) {
        o->cpu_new = 1;
    }
    return 1;
}

void cpu_step_punish(FTR *o)
{
    long mine;
    long r;

    mine = (o->id & 12) >> 2;
    r = cpu_pick(3, 3);
    switch (r) {
    case 0:
        o->cpu_reacted |= 1024;
        cpu_guard(2, o);
        o->cpu_flags &= ~64;
        break;
    case 1:
        o->cpu_new = 1;
        cpu_step_normal(3, o);
        break;
    case 2:
        o->cpu_new = 1;
        cpu_step_normal(4, o);
        break;
    }
}

long cpu_step_kind(unsigned char c)
{
    long i;

    for (i = 0; i < 20; i++) {
        if (c <= g_8C113468[i] && c >= 0) {
            break;
        }
    }
    if (i == 20) {
        i = 19;
    }
    return i;
}

long cpu_step_number(unsigned char c, long k)
{
    long r;

    if (k >= 20) {
        r = 0;
    }
    if (k > 0) {
        r = (c - g_8C113468[k - 1]) - 1;
    } else {
        r = c;
    }
    return r;
}

long cpu_level(FTR *o)
{
    long grade;
    unsigned char *p;
    long mine;
    FTR *q;
    long side;
    long stage;
    long level;
    long lead;
    long life;
    long time;
    long men;
    long his;
    long match;

    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    side = (q->id & 12) >> 2;
    mine = (o->id & 12) >> 2;
    stage = cpu_stage();
    level = cpu_difficulty();
    life = cpu_life_left(o);
    lead = cpu_life_against(o);
    time = cpu_time_left();
    men = team_members_out(mine);
    his = team_members_out(side);
    match = cpu_match_level(o, q);
    grade = 0;
    p = cpu_level_block(0);
    if (p == 0) {
        return 0;
    }
    p += level * 8 + stage;
    g_8C131E49 = p[0];
    grade += p[0];
    p = cpu_level_block(1);
    if (p == 0) {
        return 0;
    }
    p += stage;
    g_8C131E4A = p[0];
    grade += p[0];
    p = cpu_level_block(2);
    if (p == 0) {
        return 0;
    }
    p += time;
    g_8C131E4B = p[0];
    grade += p[0];
    p += lead * 5;
    g_8C131E4B += p[0];
    grade += p[0];
    p = cpu_level_block(3);
    if (p == 0) {
        return 0;
    }
    p += life;
    g_8C131E4C = p[0];
    grade += p[0];
    p += lead * 4;
    g_8C131E4C += p[0];
    grade += p[0];
    p = cpu_level_block(4);
    if (p == 0) {
        return 0;
    }
    p += his * 3 + men;
    g_8C131E4D = p[0];
    grade += p[0];
    g_8C131E4E = match;
    grade += match;
    if (grade >= 16) {
        grade = 15;
    }
    return grade;
}

/* in quarters: 0 nearly all, 3 almost none */
long cpu_life_left(FTR *o)
{
    long life;

    life = member_life(o->id);
    if (life >= 84) {
        return 0;
    } else if (life >= 56) {
        return 1;
    } else if (life >= 28) {
        return 2;
    } else {
        return 3;
    }
}

long cpu_life_against(FTR *o)
{
    FTR *q;
    long mine;
    long his;

    q = rival_of(o->id);
    if (q == 0) {
        return 1;
    }
    mine = (short)member_life(o->id);
    his = (short)member_life(q->id);
    if (mine > his) {
        return 1;
    }
    return 2;
}

long cpu_time_left(void)
{
    long time;

    time = g_cpu_time;
    if (time >= 50) {
        return 0;
    } else if (time >= 40) {
        return 1;
    } else if (time >= 30) {
        return 2;
    } else if (time >= 20) {
        return 3;
    } else {
        return 4;
    }
}

unsigned char cpu_stance(FTR *o, unsigned char *p)
{
    long where;
    long n;
    long unk8;
    long r;
    long lv;

    if (!(o->flags1 & 8192)) {
        where = 0;
    } else if (o->vy < 0) {
        where = 2;
    } else {
        where = 1;
    }
    switch (where) {
    case 0:
        lv = cpu_pick_level();
        lv += g_8C131E2E;
        if (lv < 0) {
            lv = 0;
        }
        if (lv >= 8) {
            lv = 7;
        }
        o->cpu_level = lv;
        p += g_8C113050[lv];
        n = 4;
        break;
    case 1:
        lv = cpu_pick_of_three();
        o->cpu_level = lv;
        o->cpu_level |= 64;
        p += g_8C113058[lv];
        n = 2;
        break;
    case 2:
        lv = cpu_pick_of_three();
        o->cpu_level = lv;
        o->cpu_level |= 128;
        p += g_8C11305B[lv];
        n = 2;
        break;
    }
    r = (long)(((float)rand() * (float)n) * 3.0517579e-05f);
    p += r;
    return p[0];
}

long cpu_distance_band(FTR *o)
{
    long r;
    FTR *q;
    long k;
    unsigned char *p;
    long lim;
    long dist;
    long i;
    long near;
    long far;

    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    p = cpu_character_block(o->id, o->chr, o->form, 0);
    if (p == 0) {
        return 0;
    }
    p += PORT_HOST(q->chr) * 72;
    near = p[60] * 2;
    far = p[66] * 2;
    if ((r = cpu_corner(o, q, near, far)) != 0) {
        o->cpu_distance = r + 4;
        return r + 4;
    }
    dist = (long)(fabsf((float)(q->x - o->x)));
    k = cpu_situation(o);
    p = cpu_character_block(o->id, o->chr, o->form, 0);
    if (p == 0) {
        return 0;
    }
    p += PORT_HOST(q->chr) * 72;
    p += k * 6;
    lim = 0;
    for (i = 0; i < 4; i++) {
        lim = p[0] * 2;
        if (lim >= dist) {
            break;
        }
        p++;
    }
    r = i;
    o->cpu_distance = r;
    return r;
}

long cpu_distance_to(FTR *o, FTR *b)
{
    long r;
    FTR *q;
    long k;
    unsigned char *p;
    long lim;
    long dist;
    long i;

    r = 0;
    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    dist = (long)(fabsf((float)(b->x - o->x)));
    if (!(o->flags1 & 8192)) {
        k = 8;
    } else {
        k = 9;
    }
    p = cpu_character_block(o->id, o->chr, o->form, 0);
    if (p == 0) {
        return 0;
    }
    p += PORT_HOST(q->chr) * 72;
    p += k * 6;
    lim = 0;
    for (i = 0; i < 4; i++) {
        lim = p[0] * 2;
        if (lim >= dist) {
            break;
        }
        p++;
    }
    r = i;
    return r;
}

long cpu_situation(FTR *o)
{
    long k;
    long unk8[2];
    FTR *q;
    long side;

    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    side = (q->id & 12) >> 2;
    k = 0;
    if (o->flags1 & 8192) {
        k += 4;
    }
    if (q->flags1 & 8192) {
        k += 2;
    }
    if (throw_range_members(o, side) != 0) {
        k++;
    }
    return k;
}

long cpu_rival_near(FTR *o)
{
    long unk28;
    FTR *q;
    long k;
    unsigned char *p;
    long unk12;
    long up;
    long down;
    long y;

    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    k = cpu_situation(o);
    p = cpu_character_block(o->id, o->chr, o->form, 0);
    if (p == 0) {
        return 0;
    }
    p += PORT_HOST(q->chr) * 72;
    p += k * 6;
    up = p[4] * 2;
    down = p[5] * 2;
    if (up == 0 && down == 0) {
        return 1;
    }
    y = g_stage_limits.ground - q->y;
    if (k < 6) {
        if (q->y <= (g_stage_limits.ground - up) && q->y >= (g_stage_limits.ground - down)) {
            return 1;
        }
    } else if (q->y <= (o->y + up) && q->y >= (o->y - down)) {
        return 1;
    }
    return 0;
}

long cpu_attack_reaches(FTR *o, FTR *b)
{
    long unk24;
    FTR *q;
    long k;
    unsigned char *p;
    long unk8;
    long up;
    long down;

    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    if (!(o->flags1 & 8192)) {
        k = 8;
    } else {
        k = 9;
    }
    p = cpu_character_block(o->id, o->chr, o->form, 0);
    if (p == 0) {
        return 0;
    }
    p += PORT_HOST(q->chr) * 72;
    p += k * 6;
    up = p[4] * 2;
    down = p[5] * 2;
    if (up == 0 && down == 0) {
        return 1;
    }
    if (k == 8) {
        if (b->y <= (g_stage_limits.ground - up) && b->y >= (g_stage_limits.ground - down)) {
            return 1;
        }
    } else if (b->y <= (o->y + up) && b->y >= (o->y - down)) {
        return 1;
    }
    return 0;
}

long cpu_pick_level(void)
{
    unsigned char *p;
    long r;
    long sum;
    long i;

    p = cpu_level_block(7);
    if (p == 0) {
        return 0;
    }
    p += g_cpu_grade * 8;
    r = (long)((float)rand() * 0.0077819827f);
    sum = 0;
    for (i = 0; i < 8; i++) {
        sum += p[0];
        if (r <= sum) {
            break;
        }
        p++;
    }
    if (i >= 8) {
        i = 7;
    }
    return i;
}

long cpu_pick_of_three(void)
{
    unsigned char *p;
    long r;
    long sum;
    long i;

    p = cpu_level_block(8);
    if (p == 0) {
        return 0;
    }
    p += g_cpu_grade * 3;
    r = (long)((float)rand() * 0.0077819827f);
    sum = 0;
    for (i = 0; i < 3; i++) {
        sum += p[0];
        if (r <= sum) {
            break;
        }
        p++;
    }
    if (i >= 3) {
        i = 2;
    }
    return i;
}

long cpu_way(FTR *o)
{
    long unk0[2];

    if (o->flags0 & 0x20000000) {
        return 0;
    }
    if (o->flags0 & 0x40000000) {
        return 1;
    }
    return 2;
}

long cpu_step_goes_back(unsigned char c)
{
    long n;
    long k;

    if (cpu_step_is_kind(c, 2) != 0) {
        n = cpu_step_number(c, 2);
        k = n / 5;
        if (k == 1 || k == 3) {
            return 1;
        }
        return 0;
    }
    return 2;
}

long cpu_stage(void)
{
    if (g_cpu_stage_setting > 7) {
        g_cpu_stage_setting = 7;
    }
    return g_cpu_stage_setting;
}

long cpu_difficulty(void)
{
    if (g_cpu_level_setting > 7) {
        g_cpu_level_setting = 7;
    }
    return g_cpu_level_setting;
}

long cpu_guard_needed(FTR *o, FTR *b)
{
    long r;
    long unk4;
    long cond;

    cond = b->doing;
    r = g_8C11315E[cond];
    if (r == 0) {
        r = 3;
    }
    return r;
}

long cpu_chance(long k)
{
    unsigned char *p;
    long r;
    long lim;

    p = cpu_odds_block(255, 0);
    if (p == 0) {
        return 0;
    }
    p += g_cpu_grade * 9 + k;
    r = (long)((float)rand() * 0.0078125f);
    lim = p[0];
    if (r > lim) {
        return 0;
    }
    return 1;
}

long cpu_pick(long k, long n)
{
    unsigned char *p;
    long r;
    long sum;
    long i;

    p = cpu_odds_block(255, k);
    if (p == 0) {
        return 0;
    }
    p += g_cpu_grade * n;
    r = (long)((float)rand() * 0.0078125f);
    sum = 0;
    for (i = 0; i < n; i++) {
        sum += p[0];
        if (r <= sum) {
            break;
        }
        p++;
    }
    if (i >= n) {
        i = n - 1;
    }
    return i;
}

long cpu_guard_height_pick(FTR *b)
{
    long high;
    long cond;
    long odds[4];
    long i;
    long r;
    long sum;

    cond = b->doing;
    high = g_8C11325E[cond];
    switch (high) {
    case 1:
        odds[0] = 40;
        odds[1] = 86;
        odds[2] = 40;
        odds[3] = 90;
        break;
    case 2:
    default:
        odds[0] = 64;
        odds[1] = 64;
        odds[2] = 64;
        odds[3] = 64;
        break;
    case 3:
        odds[0] = 72;
        odds[1] = 56;
        odds[2] = 72;
        odds[3] = 56;
        break;
    }
    sum = 0;
    r = (long)((float)rand() * 0.0078125f);
    for (i = 0; i < 4; i++) {
        sum += odds[i];
        if (r <= sum) {
            break;
        }
    }
    if (i >= 4) {
        i = 3;
    }
    return i;
}

long cpu_wait_time(long n)
{
    long r;
    long a;
    long b;

    if (n < 30) {
        r = n + 1;
    } else if (n < 36) {
        a = (long)(((float)rand() * 0.00027465823f)) + 1;
        b = (n - 30) * 10;
        r = a + b;
    } else {
        a = (long)(((float)rand() * 0.0009155274f)) + 1;
        if (n == 36) {
            r = a + 30;
        } else {
            r = a;
        }
    }
    return r;
}

long cpu_odds_last(void)
{
    unsigned char *p;
    long unk0[2];

    p = cpu_odds_block(255, 0);
    if (p == 0) {
        return 0;
    }
    p += g_cpu_grade * 9 + 8;
    return p[0];
}

unsigned char cpu_rival_action(FTR *o)
{
    long r;

    if (o->cpu_reacted & 16) {
        r = g_8C36A29C->doing;
        if (r >= 151 && r <= 152) {
            r = cpu_rival_action_now(o);
        }
    } else {
        r = cpu_rival_action_now(o);
    }
    if (r == 245 && (short)motion_is_over(&o->b616) == 0) {
        r = 255;
    }
    return r;
}

unsigned char cpu_rival_action_now(FTR *o)
{
    FTR *q;
    long r;
    long cond;

    q = rival_of(o->id);
    if (q == 0) {
        PORT_ONLY(return 0;)
        return;
    }
    if (o->cpu_flags & 32) {
        cond = o->doing;
        if (cond >= 160 && cond <= 169) {
            r = cond + 80;
        } else if (cond == 21) {
            r = 253;
        } else {
            r = q->doing;
        }
    } else {
        r = q->doing;
        if (cpu_rival_near(o) == 0 && !(q->flags2 & 1)) {
            o->cpu_script = 0;
            PORT_ONLY(return (unsigned char)520;)     /* the member's offset */
            return;
        }
    }
    return r;
}

unsigned char attack_guard_kind(unsigned char c)
{
    return g_8C11315E[c];
}

unsigned char team_members_out(long side)
{
    long n;

    n = team_members_left(side);
    return 3 - n;
}

unsigned char cpu_match_level(FTR *o, FTR *q)
{
    unsigned char *p;
    long n;

    n = 40;
    p = cpu_level_block(6);
    if (p == 0) {
        return 0;
    }
    p += PORT_HOST(o->chr) * n;
    p += PORT_HOST(q->chr);
    return p[0];
}

long cpu_step_is_kind(unsigned char c, long k)
{
    if (k == 0) {
        if (c <= g_8C113468[k]) {
            return 1;
        }
    } else {
        if (k >= 20) {
            return 0;
        }
        if (c > g_8C113468[k - 1] && c <= g_8C113468[k]) {
            return 1;
        }
    }
    return 0;
}

long cpu_change_possible(FTR *o, unsigned char dir)
{
    unsigned char r;

    r = 255;
    r = change_when_hit_allowed(o, dir);
    if (r != 255) {
        return 1;
    }
    r = change_in_pose_allowed(o, dir);
    if (r != 255) {
        return 1;
    }
    return 0;
}

long cpu_change_in_combo_possible(FTR *o)
{
    unsigned char r;

    r = 255;
    r = change_in_combo_allowed(o, 0);
    if (r != 255) {
        return 1;
    }
    r = change_in_combo_allowed(o, 1);
    if (r != 255) {
        return 1;
    }
    return 0;
}

long cpu_corner(FTR *o, FTR *q, long near, long far)
{
    if (o->x <= (g_stage_limits.left + near) && q->x <= (g_stage_limits.left + near) && q->x < o->x) {
        return 2;
    }
    if (o->x <= (g_stage_limits.left + far) && q->x <= (g_stage_limits.left + far) && o->x < q->x) {
        return 1;
    }
    if (o->x >= (g_stage_limits.right - near) && q->x >= (g_stage_limits.right - near) && o->x < q->x) {
        return 2;
    }
    if (o->x >= (g_stage_limits.right - far) && q->x >= (g_stage_limits.right - far) && q->x < o->x) {
        return 1;
    }
    return 0;
}

void cpu_flags_note(FTR *o)
{
    FTR *q;

    q = rival_of(o->id);
    if (!q) {
        return;
    }
    if (o->flags2 & 0x80000) {
        o->cpu_flags |= 1;
    }
    if (o->flags2 & 0x1000000) {
        o->cpu_flags |= 0x20000;
    }
    if (q->flags2 & 512) {
        o->cpu_flags |= 2;
    }
    if (o->flags2 & 0x20000) {
        o->cpu_flags |= 4;
    }
    if (q->throw_flags & 65536) {
        o->cpu_flags |= 16;
    }
    if (o->flags3 & 32) {
        if (o->w548 != o->action) {
            o->cpu_reacted &= ~4096;
        }
        if (o->cpu_reacted & 0x20000) {
            if (o->action == o->cpu_move || !o->cpu_move) {
                if (!(o->cpu_reacted & 4096)) {
                    o->cpu_flags |= 16384;
                    o->w548 = o->action;
                    o->cpu_move = 0;
                    o->cpu_reacted &= ~0x20000;
                }
            } else if (o->action) {
                if (o->b607 > 10) {
                    o->cpu_script = 0;
                }
                o->b607++;
            }
        }
        o->cpu_reacted |= 4096;
    } else {
        o->cpu_reacted &= ~4096;
    }
}

long cpu_ask_result(long n, FTR *o)
{
    FTR *q;

    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    switch (n) {
    case 0:
        if (o->cpu_flags & 1) {
            o->cpu_failed &= 65534;
            return 1;
        }
        break;
    case 1:
        if (o->cpu_flags & 2) {
            o->cpu_failed &= 65534;
            return 1;
        }
        break;
    case 2:
        if (o->cpu_flags & 4) {
            o->cpu_failed &= 65534;
            return 1;
        }
        break;
    case 3:
        if (o->cpu_flags & 16) {
            o->cpu_failed &= 65534;
            return 1;
        }
        break;
    case 4:
        if (o->cpu_flags & 1) {
            o->cpu_failed |= 1;
            return 0;
        }
        break;
    case 5:
        if (o->cpu_flags & 2) {
            o->cpu_failed |= 1;
            return 0;
        }
        break;
    case 6:
        if (o->cpu_flags & 4) {
            o->cpu_failed |= 1;
            return 0;
        }
        break;
    case 7:
        if (o->cpu_flags & 16) {
            o->cpu_failed |= 1;
            return 0;
        }
        break;
    }
    if (n < 4) {
        o->cpu_failed |= 1;
        return 0;
    } else {
        o->cpu_failed &= 65534;
        return 0;
    }
}

long cpu_ask_gauge(long n, FTR *o)
{
    long which;
    long lim;
    long mine;

    if (n < 5) {
        which = 0;
        lim = (n + 1) * 112;
    } else {
        which = 1;
        lim = (n - 4) * 112;
    }
    mine = (o->id & 12) >> 2;
    if (g_teams[mine].gauge[which] >= lim) {
        o->cpu_failed &= 65533;
        return 1;
    }
    o->cpu_failed |= 2;
    return 0;
}

long cpu_ask_member_ready(long n, FTR *o)
{
    long mine;

    if (n == 0) {
        if ((short)change_wait_over(o->id) == 0) {
            o->cpu_failed |= 128;
            return 0;
        }
    } else {
        mine = (o->id & 12) >> 2;
        if (g_teams[mine].w46[g_teams[mine].b3] > 0) {
            o->cpu_failed |= 128;
            return 0;
        }
    }
    o->cpu_failed &= 65407;
    return 1;
}

long cpu_ask_chance(long n, FTR *o)
{
    long r;
    long range;

    if (o->cpu_flags & 8) {
        if (o->cpu_failed & 4) {
            return 0;
        }
        return 1;
    } else {
        o->cpu_flags |= 8;
        if (n < 4) {
            range = 1 << (n + 1);
        } else {
            range = 1 << (n - 2);
        }
        r = (long)(((float)rand() * (float)range) * 3.0517579e-05f);
        if (n < 4) {
            if (r == 0) {
                o->cpu_failed &= 65531;
                return 1;
            } else {
                o->cpu_failed |= 4;
                return 0;
            }
        } else {
            if (r == 0) {
                o->cpu_failed |= 4;
                return 0;
            } else {
                o->cpu_failed &= 65531;
                return 1;
            }
        }
        return 0;
    }
}

long cpu_ask_life(long n, FTR *o)
{
    FTR *q;
    long mine;
    long his;

    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    mine = (short)member_life(o->id);
    his = (short)member_life(q->id);
    switch (n) {
    case 0:
        if (mine > his) {
            o->cpu_failed |= 8;
            return 0;
        }
        break;
    case 1:
        if (mine < his) {
            o->cpu_failed |= 8;
            return 0;
        }
        break;
    case 2:
        if (mine < 84) {
            o->cpu_failed |= 8;
            return 0;
        }
        break;
    case 3:
        if (mine < 56) {
            o->cpu_failed |= 8;
            return 0;
        }
        break;
    case 4:
        if (mine < 28) {
            o->cpu_failed |= 8;
            return 0;
        }
        break;
    case 5:
        if (mine >= 84) {
            o->cpu_failed |= 8;
            return 0;
        }
        break;
    case 6:
        if (mine >= 56) {
            o->cpu_failed |= 8;
            return 0;
        }
        break;
    case 7:
        if (mine >= 28) {
            o->cpu_failed |= 8;
            return 0;
        }
        break;
    }
    o->cpu_failed &= 65527;
    return 1;
}

long cpu_ask_member(long n, FTR *o)
{
    long side;
    long k;
    FTR *q;

    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    if (n < 2) {
        if (n == 0) {
            side = (o->id & 12) >> 2;
        } else {
            side = (q->id & 12) >> 2;
        }
        if (g_teams[side].on_floor != g_teams[side].b3) {
            o->cpu_failed |= 16;
            return 0;
        } else {
            o->cpu_failed &= 65519;
            return 1;
        }
    } else {
        if (n < 8) {
            side = (o->id & 12) >> 2;
            k = n - 2;
        } else {
            side = (q->id & 12) >> 2;
            k = n - 8;
        }
        switch (k) {
        case 0:
            if (team_members_left(side) < 3) {
                o->cpu_failed |= 32;
                return 0;
            }
            break;
        case 1:
            if (team_members_left(side) < 2) {
                o->cpu_failed |= 32;
                return 0;
            }
            break;
        case 2:
            if (team_members_left(side) < 2) {
                o->cpu_failed |= 32;
                return 0;
            }
            break;
        case 3:
            if (team_members_left(side) >= 3) {
                o->cpu_failed |= 32;
                return 0;
            }
            break;
        case 4:
            if (team_members_left(side) >= 2) {
                o->cpu_failed |= 32;
                return 0;
            }
            break;
        case 5:
            if (team_members_left(side) >= 2) {
                o->cpu_failed |= 32;
                return 0;
            }
            break;
        }
        o->cpu_failed &= 65503;
        return 1;
    }
}

long cpu_ask_time(long n, FTR *o)
{
    long time;

    time = g_cpu_time;
    switch (n) {
    case 0:
        if (time > 50) {
            o->cpu_failed |= 64;
            return 0;
        }
        break;
    case 1:
        if (time > 40) {
            o->cpu_failed |= 64;
            return 0;
        }
        break;
    case 2:
        if (time > 30) {
            o->cpu_failed |= 64;
            return 0;
        }
        break;
    case 3:
        if (time > 20) {
            o->cpu_failed |= 64;
            return 0;
        }
        break;
    case 4:
        if (time > 10) {
            o->cpu_failed |= 64;
            return 0;
        }
        break;
    }
    o->cpu_failed &= 65471;
    return 1;
}

long cpu_ask_state(long n, FTR *o)
{
    switch (n) {
    case 0:
        if (o->flags1 & 8192) {
            o->cpu_flags |= 256;
            return 1;
        }
        break;
    case 1:
        if (!(o->flags1 & 2)) {
            o->cpu_flags |= 256;
            return 1;
        }
        break;
    case 2:
        if (o->b642 != 0) {
            o->cpu_flags |= 256;
            return 1;
        }
        break;
    case 3:
        if (o->b641 & 16) {
            o->cpu_flags |= 256;
            return 1;
        }
        break;
    case 4:
        if (o->vy < 0) {
            o->cpu_flags |= 256;
            return 1;
        }
        break;
    case 5:
        if (!(o->flags1 & 8192)) {
            o->cpu_flags |= 256;
            return 1;
        }
        break;
    }
    o->cpu_flags &= ~256;
    return 0;
}

long cpu_ask_combo(long n, FTR *o)
{
    switch (n) {
    case 0:
        if (o->cpu_flags & 0x20000) {
            o->cpu_failed &= 65279;
            return 1;
        } else {
            o->cpu_failed |= 256;
            return 0;
        }
        break;
    case 1:
        if (o->cpu_flags & 0x20000) {
            o->cpu_failed |= 256;
            return 0;
        } else {
            o->cpu_failed &= 65279;
            return 0;
        }
        break;
    }
    PORT_ONLY(return 0;)
}

long cpu_ask_waited(long n, FTR *o)
{
    if (!(o->cpu_flags & 4096)) {
        o->cpu_flags |= 4096;
        o->w556 += cpu_wait_time(n);
    }
    if (o->w556 > o->cpu_since) {
        return 1;
    }
    o->cpu_flags &= ~4096;
    return 0;
}

long cpu_wait_of_level(void)
{
    unsigned char *p;
    long level;
    long stage;

    stage = cpu_stage();
    level = cpu_difficulty();
    p = cpu_level_block(5);
    if (p == 0) {
        return 0;
    }
    p += level * 8 + stage;
    return p[0];
}

long cpu_next_step_find(FTR *o)
{
    long n;
    long k;

    if (!(o->cpu_flags & 32768)) {
        o->cpu_flags |= 32768;
        o->p592 = o->cpu_script + 1;
        if (o->p592 == 0) {
            return -1;
        }
        o->w556 = 0;
        o->b604 = 0;
    }
    do {
        if (o->b604 > 10) {
            return -1;
        }
        k = cpu_step_kind(o->p592[0]);
        n = cpu_step_number(o->p592[0], k);
        switch (k) {
        case 0:
        case 2:
        case 4:
        case 5:
        case 9:
        case 10:
            o->p560 = o->p592;
            return k;
            break;
        case 8:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            if (g_cpu_asks[k](n, o) != 0) {
                o->p592++;
                o->b604++;
                continue;
            }
            if (k == 12) {
                o->cpu_script = 0;
            }
            break;
        case 7:
            o->cpu_flags |= 65536;
            if (cpu_ask_waited(n, o) != 0) {
                return -1;
            } else {
                o->p592++;
                o->b604++;
                continue;
            }
            break;
        }
        if (o->p592[0] == 254) {
            o->p592++;
            o->b604++;
        } else {
            return -1;
        }
    } while (o->p592[0] != 255);
    return -1;
}

void cpu_next_step_early(FTR *o)
{
    unsigned char *p;
    long k;
    long n;
    long first;
    long timer;
    long flags;
    long t554;
    long t552;

    k = cpu_next_step_find(o);
    p = o->p560;
    first = o->cpu_new;
    timer = o->cpu_timer;
    flags = o->cpu_flags;
    t554 = o->w554;
    t552 = o->cpu_since;
    o->cpu_new = 1;
    if (k >= 0) {
        n = cpu_step_number(p[0], k);
        g_cpu_steps[k](n, o);
    } else {
        o->cpu_new = first;
        o->cpu_timer = timer;
        return;
    }
    o->cpu_new = first;
    o->cpu_timer = timer;
    o->w554 = t554;
    o->cpu_since = t552;
    o->cpu_flags &= 512;
    o->cpu_flags |= flags & -513;
    o->cpu_flags &= ~16384;
    o->cpu_flags |= 128;
    o->w550++;
}

long cpu_ask_next_kind(FTR *o)
{
    unsigned char *p;
    unsigned char n;

    p = o->cpu_script + 1;
    if (cpu_step_is_kind(p[0], 8) == 0) {
        return 0;
    }
    n = cpu_step_number(p[0], 8);
    switch (n) {
    case 0:
        return 6;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    }
    return 0;
}

void cpu_step_stand(long n, FTR *o)
{
    long port;
    long k;

    if (o->cpu_new != 0) {
        o->cpu_timer = 1;
        o->cpu_new = 0;
        o->cpu_flags = 0;
        o->cpu_waited = 0;
        o->w554 = o->cpu_since;
        o->cpu_since = 0;
    }
    port = pad_of(o->id);
    k = n / 5;
    if (k != 0) {
        motion_feed(port, 6, 0, 1);
    }
}

void cpu_guard(long how, FTR *o)
{
    long port;
    FTR *q;
    long found;
    long i;
    TASK *t;
    FTR *b;
    long side;
    long unk12;
    long dist;
    long range;
    FTR *who;

    found = 0;
    who = 0;
    port = pad_of(o->id);
    q = rival_of(o->id);
    if (!q) {
        return;
    }
    side = (q->id & 12) >> 2;
    if (how == 1) {
        motion_feed(port, 6, 0, 1);
    }
    if (throw_range_members(o, side)) {
        found = 1;
        who = q;
    }
    if (throw_range_helpers(o, side)) {
        for (i = 0; i < 6; i++) {
            t = g_teams[side].helpers[i];
            if (t == 0) {
                continue;
            }
            b = t->work;
            if (b == 0) {
                continue;
            }
            if (b->flags1 & 1) {
                dist = cpu_distance_to(o, b);
                range = cpu_guard_needed(o, b);
                found = 1;
                who = b;
            }
        }
    }
    if (throw_range_partners(o, side)) {
        for (i = 0; i < 8; i++) {
            t = g_teams[side].bullets[i];
            if (t == 0) {
                continue;
            }
            b = t->work;
            if (b == 0) {
                continue;
            }
            if (b->flags1 & 1) {
                dist = cpu_distance_to(o, b);
                range = cpu_guard_needed(o, b);
                found = 1;
                who = b;
            }
        }
    }
    cpu_guard_kind_set(o, who);
    if (!found) {
        return;
    }
    o->cpu_flags |= 64;
    switch (how) {
    case 0:
        o->cpu_reacted &= ~128;
        motion_feed(port, 8, 0, 1);
        break;
    case 1:
        o->cpu_reacted &= ~128;
        motion_feed(port, 7, 0, 1);
        break;
    case 2:
        o->cpu_reacted |= 128;
        cpu_guard_stick(o, who);
        break;
    }
    if (o->cpu_timer) {
        o->cpu_timer = 1;
    }
    o->w554 = o->cpu_since;
    o->cpu_since = 0;
}

void cpu_step_walk(long n, FTR *o)
{
    long port;
    long k;
    long c;

    port = pad_of(o->id);
    k = n / 5;
    if (o->cpu_new != 0) {
        c = o->cpu_script[1];
        if (cpu_step_is_kind(c, 6) != 0) {
            o->cpu_timer = 0;
            o->cpu_new = 0;
            o->cpu_flags = 0;
            return;
        }
        switch (k) {
        case 0:
            motion_feed(port, 4, 0, 1);
            break;
        case 1:
            motion_feed(port, 8, 0, 1);
            break;
        case 2:
            if (!(o->flags0 & 0x80000) && !(o->flags0 & 0x100000) && !(o->flags0 & 0x200000)) {
                motion_feed(port, 35, 0, 1);
            } else {
                motion_feed(port, 4, 0, 1);
            }
            break;
        case 3:
            if (!(o->flags0 & 0x400000)) {
                motion_feed(port, 36, 0, 1);
            }
            break;
        }
        o->cpu_timer = 1;
        o->cpu_new = 0;
        o->cpu_flags = 0;
        o->cpu_waited = 0;
        o->w554 = o->cpu_since;
        o->cpu_since = 0;
    } else {
        switch (k) {
        case 0:
            motion_feed(port, 4, 0, 1);
            break;
        case 1:
            motion_feed(port, 8, 0, 1);
            break;
        case 2:
            if (o->flags0 & 0x80000 || o->flags0 & 0x100000 || o->flags0 & 0x200000) {
                motion_feed(port, 4, 0, 1);
            }
            break;
        }
    }
}

void cpu_step_jump(long n, FTR *o)
{
    long port;
    long how;
    long k;
    long ch;

    port = pad_of(o->id);
    how = n / 3;
    k = n % 3;
    switch (k) {
    case 0:
        ch = 2;
        break;
    case 1:
        ch = 3;
        break;
    case 2:
        ch = 9;
        break;
    }
    if (o->cpu_new != 0 && !(o->flags1 & 8192)) {
        switch (how) {
        case 0:
        case 1:
            motion_feed(port, 0, 0, 1);
            motion_feed(port, ch, 0, 1);
            o->cpu_flags = 0;
            break;
        case 2:
        case 3:
            motion_feed(port, 0, 0, 1);
            motion_feed(port, 48, 0, 1);
            motion_feed(port, ch, 0, 1);
            break;
        }
        o->cpu_timer = 6;
        o->cpu_new = 0;
        o->cpu_waited = 0;
        o->w554 = o->cpu_since;
        o->cpu_since = 0;
    } else if (how == 0 || how == 3) {
        motion_feed(port, 0, 0, 1);
        motion_feed(port, ch, 0, 1);
    }
}

void cpu_step_normal(long n, FTR *o)
{
    cpu_normal_input(n, o);
}

void cpu_step_normal_held(long n, FTR *o)
{
    long port;
    long mine;

    mine = (o->id & 12) >> 2;
    port = pad_of(o->id);
    if (o->cpu_new != 0) {
        o->cpu_reacted |= 0x20000;
        o->cpu_move = 0;
        o->w554 = o->cpu_since;
        o->cpu_since = 0;
        motion_feed(port, 0, 0, 1);
        switch (n) {
        case 0:
            motion_feed(port, 0, 3072, 1);
            break;
        case 1:
            motion_feed(port, 0, 3072, 1);
            break;
        case 2:
            motion_feed(port, 0, 8192, 1);
            break;
        case 3:
            if (g_teams[mine].gauge[0] < 0x700000) {
                motion_feed(port, 35, 0, 1);
                break;
            }
            motion_feed(port, 0, 768, 1);
            break;
        case 4:
            motion_feed(port, 36, 0, 1);
            break;
        case 5:
        case 8:
            motion_feed(port, 0, 4096, 1);
            break;
        case 6:
            motion_feed(port, 35, 0, 1);
            break;
        case 7:
            break;
        case 9:
            motion_feed(port, 0, 4096, 1);
            break;
        case 10:
            motion_feed(port, 0, 4096, 1);
            break;
        }
        o->cpu_timer = 2;
        o->cpu_new = 0;
        o->cpu_flags = 0;
    }
    if (o->cpu_waited != 0) {
        o->cpu_flags = 0;
        o->cpu_waited = 0;
    }
}

void cpu_normal_input(long n, FTR *o)
{
    long port;

    port = pad_of(o->id);
    if (o->cpu_new != 0) {
        o->cpu_reacted |= 0x20000;
        o->cpu_move = 0;
        o->w554 = o->cpu_since;
        o->cpu_since = 0;
        motion_feed(port, 0, 0, 1);
        switch (n) {
        case 0:
            motion_feed(port, 4, 1024, 1);
            break;
        case 1:
            motion_feed(port, 4, 2048, 1);
            break;
        case 2:
            motion_feed(port, 0, 8192, 1);
            break;
        case 3:
        case 6:
            motion_feed(port, 4, 768, 1);
            break;
        case 4:
        case 7:
            motion_feed(port, 8, 768, 1);
            break;
        case 5:
        case 8:
            motion_feed(port, 0, 4096, 1);
            break;
        case 9:
            motion_feed(port, 0, 1280, 1);
            break;
        case 10:
            motion_feed(port, 0, 2560, 1);
            break;
        }
        o->cpu_timer = 2;
        o->cpu_new = 0;
        o->cpu_flags = 0;
    }
    if (o->cpu_waited != 0) {
        o->cpu_flags = 0;
        o->cpu_waited = 0;
    }
}

void cpu_step_button(long n, FTR *o)
{
    long port;
    long btn;
    long how;
    long ch;

    if (o->cpu_new != 0) {
        port = pad_of(o->id);
        if (n == 0) {
            o->cpu_reacted |= 0x20000;
            o->cpu_move = 0;
            o->cpu_buttons = 0;
            o->cpu_direction = 0;
        } else {
            how = (n - 1) / 5;
            btn = (n - 1) % 5;
            if (how == 0) {
                ch = 0;
            } else {
                ch = 6;
            }
            o->cpu_reacted |= 0x20000;
            o->cpu_move = 0;
            o->w554 = o->cpu_since;
            o->cpu_since = 0;
            motion_feed(port, ch, 0, 1);
            switch (btn) {
            case 0:
                motion_feed(port, ch, 256, 1);
                break;
            case 1:
                motion_feed(port, ch, 512, 1);
                break;
            case 2:
                motion_feed(port, ch, 1024, 1);
                break;
            case 3:
                motion_feed(port, ch, 2048, 1);
                break;
            case 4:
                motion_feed(port, ch, 4096, 1);
                break;
            }
        }
        o->cpu_timer = 2;
        o->cpu_new = 0;
        o->cpu_flags = 0;
        o->cpu_flags |= 512;
    }
    if (o->cpu_waited != 0) {
        o->cpu_flags = 0;
        o->cpu_waited = 0;
    }
}

void cpu_step_until_distance(long n, FTR *o)
{
    if (cpu_over_distance(6, n, o) != 0) {
        return;
    }
    cpu_step_repeat(n, o, 1);
}

void cpu_step_wait(long n, FTR *o)
{
    long unk4[3];
    long t;

    if (o->cpu_waited) {
        o->cpu_new = 1;
    }
    if (o->cpu_new) {
        t = cpu_wait_time(n);
        if (o->cpu_flags & 65536) {
            o->cpu_timer = t - o->w554;
            o->w554 -= t;
            if (o->w554 < 0) {
                o->w554 = 0;
            }
            if (!o->w554) {
                o->cpu_flags = 0;
            } else {
                o->cpu_flags &= 65536;
            }
        } else {
            o->cpu_timer = t;
            o->cpu_flags = 0;
        }
        o->cpu_new = 0;
        o->l536 = 1;
        o->cpu_waited = 0;
    }
    if (o->cpu_timer >= 0) {
        cpu_step_repeat(n, o, 0);
    } else {
        o->cpu_timer = 0;
    }
}

void cpu_step_special(long n, FTR *o)
{
    unsigned char *p;
    long port;
    unsigned char mv;
    long hold;
    long unk0;

    if (o->cpu_waited != 0) {
        o->cpu_flags &= 65536;
        o->cpu_waited = 0;
        return;
    }
    if (o->cpu_reacted & 65536) {
        return;
    }
    if (o->cpu_new != 0) {
        port = pad_of(o->id);
        p = cpu_character_block(o->id, o->chr, o->form, 1);
        if (p == 0) {
            return;
        }
        p += n;
        mv = p[0] & 127;
        motion_feed(port, 0, 0, 16);
        cpu_command_feed(port, o->chr, mv);
        o->cpu_move = command_field(port, o->chr, mv, 2);
        o->cpu_reacted |= 0x20000;
        o->cpu_new = 0;
        o->cpu_flags = 0;
        o->w554 = o->cpu_since;
        o->cpu_since = 0;
        o->cpu_buttons = 0;
        o->cpu_direction = 0;
        o->cpu_timer = 2;
    } else {
        o->cpu_since++;
    }
    if (!(o->cpu_flags & 8192)) {
        port = pad_of(o->id);
        p = cpu_character_block(o->id, o->chr, o->form, 1);
        if (p == 0) {
            return;
        }
        p += n;
        mv = p[0] & 127;
        hold = p[0] >> 7;
        if (hold != 0 && o->cpu_flags & 16384) {
            o->cpu_flags |= 8192;
            o->cpu_buttons = command_field(port, o->chr, mv, 0);
            o->cpu_direction = command_field(port, o->chr, mv, 1);
        }
    }
}

void cpu_step_random(long n, FTR *o)
{
    unsigned short *p;
    long unk64;
    long r;
    long sum;
    long i;
    long cmd;
    long mine;
    long unk0[11];

    if (o->cpu_waited != 0) {
        o->cpu_flags = 0;
        o->cpu_waited = 0;
    }
    if (o->cpu_new != 0) {
        mine = (o->id & 12) >> 2;
        p = cpu_character_block(o->id, o->chr, o->form, 2);
        if (p == 0) {
            return;
        }
        p += n * 4;
        r = (long)((float)rand() * 0.0078125f);
        sum = 0;
        for (i = 0; i < 4; i++) {
            sum += p[0] & 255;
            if (r <= sum) {
                break;
            }
            p++;
        }
        cmd = p[0] >> 8;
        o->cpu_flags = 0;
        if (cmd < 2) {
            n = cmd * 5 + 10;
            cpu_step_walk(n, o);
        } else if (cmd < 8) {
            n = cmd - 2;
            cpu_step_normal(n, o);
        } else if (cmd < 10) {
            n = cmd + 1;
            cpu_step_normal(n, o);
        } else if (cmd < 20) {
            n = cmd - 9;
            cpu_step_button(n, o);
        } else {
            n = cmd - 20;
            cpu_step_special(n, o);
        }
        o->b596 = cmd;
        o->cpu_new = 0;
        o->cpu_timer = 1;
    } else {
        if (o->b596 >= 20) {
            n = o->b596 - 20;
            cpu_step_special(n, o);
        }
        return;
    }
}

void cpu_step_none(long n, FTR *o)
{
}

void cpu_step_repeat(long n, FTR *o, long any)
{
    unsigned char c;
    long first;
    long timer;
    long back;
    long k;
    long ok;
    long t554;

    first = o->cpu_new;
    o->cpu_new = o->l536;
    timer = o->cpu_timer;
    o->cpu_timer = o->w526;
    t554 = o->w554;
    ok = 1;
    back = 1;
    do {
        c = *(o->cpu_script - back);
        back++;
        if (back > 10) {
            return;
        }
    } while (cpu_step_is_kind(c, 7) != 0);
    if (any == 0) {
        k = cpu_step_kind(c);
        switch (k) {
        case 3:
        case 4:
        case 6:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            ok = 0;
            break;
        }
    }
    if (cpu_step_is_kind(c, 19) != 0 || cpu_step_is_kind(c, 6) != 0 || cpu_step_is_kind(c, 7) != 0) {
        ok = 0;
    }
    if (ok != 0) {
        cpu_step_do(c, o);
        if (cpu_step_is_over(c, o) != 0) {
            o->cpu_new = 1;
        }
    }
    o->l536 = o->cpu_new;
    o->cpu_new = first;
    o->w526 = o->cpu_timer;
    o->cpu_timer = timer;
    o->w554 = t554;
}

long cpu_over_walk(long k, long n, FTR *o)
{
    long mine;
    long r;
    FTR *q;
    long side;

    mine = (o->id & 12) >> 2;
    r = n % 5;
    q = rival_of(o->id);
    if (!q) {
        return 0;
    }
    side = (q->id & 12) >> 2;
    switch (r) {
    case 0:
        break;
    case 1:
        if (o->cpu_flags & 1024) {
            return 1;
        }
        if (throw_range_members(o, side)) {
            o->cpu_new = 1;
            o->cpu_flags |= 1024;
            return 1;
        }
        break;
    case 2:
        if (throw_range_members(o, side)) {
            o->cpu_script = 0;
            o->cpu_new = 1;
            return 1;
        }
        break;
    case 3:
        if (o->cpu_flags & 2048) {
            return 1;
        }
        if (q->flags3 & 128) {
            o->cpu_new = 1;
            o->cpu_flags |= 2048;
            return 1;
        }
        break;
    case 4:
        if (q->flags3 & 128) {
            o->cpu_script = 0;
            o->cpu_new = 1;
            return 1;
        }
        break;
    }
    if (!o->cpu_timer) {
        o->cpu_new = 1;
        return 1;
    }
    return 0;
}

long cpu_over_timer(long k, long n, FTR *o)
{
    long unk0;

    if (o->cpu_flags & 1024 || o->cpu_flags & 2048) {
        o->cpu_new = 1;
        return 2;
    }
    if (!o->cpu_timer) {
        o->cpu_new = 1;
        return 2;
    }
    return 0;
}

long cpu_over_jump(long k, long n, FTR *o)
{
    long r;

    r = n % 3;
    if (r == 2) {
        if (o->flags0 & 0x80000 || o->flags0 & 0x100000 || o->flags0 & 0x200000) {
            o->cpu_new = 1;
            o->b608 = 0;
            return 1;
        }
    }
    if (!o->cpu_timer) {
        o->cpu_new = 1;
        if (o->b608 > 3) {
            o->cpu_new = 1;
            o->b608 = 0;
            return 1;
        }
        o->b608++;
    }
    if (o->flags1 & 8192) {
        o->cpu_new = 1;
        o->b608 = 0;
        return 1;
    }
    return 0;
}

long cpu_over_move(long k, long n, FTR *o)
{
    long what;
    long unk8;
    long c;
    long mine;

    if (o->cpu_timer != 0) {
        return 0;
    }
    mine = (o->id & 12) >> 2;
    what = cpu_ask_next_kind(o);
    c = o->cpu_script[1];
    if (cpu_step_is_kind(c, 6) != 0 || cpu_step_is_kind(o->cpu_script[0], 6) != 0) {
        o->cpu_timer = 0;
        o->cpu_new = 0;
        o->cpu_flags = 0;
        return 2;
    }
    if (!(o->flags1 & 2) && !(o->flags1 & 8192)) {
        o->cpu_buttons = 0;
        o->cpu_direction = 0;
        if (!(o->cpu_flags & 128)) {
            o->cpu_new = 1;
        } else if (o->cpu_flags & 512) {
            o->cpu_new = 1;
        } else {
            o->cpu_new = 0;
            o->cpu_waited = 1;
        }
        return 2;
    }
    if (what == 1) {
        return 0;
    }
    if (o->cpu_flags & 128) {
        if (o->cpu_flags & 16384) {
            o->cpu_new = 0;
            o->cpu_waited = 1;
            o->w554 = o->cpu_since;
            o->cpu_since = 0;
            return 2;
        }
    }
    if (o->b642 != 0) {
        cpu_next_step_early(o);
    } else if (o->b641 & 16) {
        cpu_next_step_early(o);
    } else if (o->flags2 & 0x20000 && o->flags2 & 0x8000000 && cpu_change_in_combo_possible(o) != 0) {
        o->cpu_reacted |= 65536;
        cpu_next_step_early(o);
    }
    if (o->w550 > 100) {
        o->cpu_new = 1;
        return 1;
    }
    return 0;
}

long cpu_over_distance(long k, long n, FTR *o)
{
    unsigned char *p;
    FTR *q;
    long dist;
    long t;
    long unk12;
    long lim;
    long i;
    long back;

    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    if (o->cpu_flags & 1024 || o->cpu_flags & 2048) {
        o->cpu_new = 1;
        return 1;
    }
    t = cpu_situation(o);
    p = cpu_character_block(o->id, o->chr, o->form, 0);
    if (p == 0) {
        return 0;
    }
    p += PORT_HOST(q->chr) * 72;
    p += t * 6;
    lim = 0;
    if (n != 4) {
        for (i = 0; i < (n + 1); i++) {
            lim = p[0] * 2;
            p++;
        }
    }
    dist = (long)(fabsf((float)(q->x - o->x)));
    if ((o->cpu_script - 1) == 0) {
        PORT_ONLY(return 520;)      /* the member's offset */
        return;
    }
    back = cpu_way(o);
    if (back == 2) {
        if (o->vx > 0) {
            back = 0;
        } else if (o->vx < 0) {
            back = 1;
        } else {
            /* without a script SNK reads the byte before address 0 */
            PORT_ONLY(if (!o->cpu_script) { back = cpu_step_goes_back(0); } else)
            back = cpu_step_goes_back(o->cpu_script[-1]);
        }
    }
    if (back == 2) {
        o->cpu_new = 1;
        return 1;
    }
    if (n != 4) {
        switch (back) {
        case 0:
            if (dist <= lim) {
                o->cpu_new = 1;
                return 1;
            }
            break;
        case 1:
            if (dist >= lim) {
                o->cpu_new = 1;
                return 1;
            }
            break;
        }
    }
    if (back == 1 || n == 4) {
        if (o->flips & 2) {
            lim = g_screen_limits.left + 45;
            switch (back) {
            case 0:
                if (o->x >= lim) {
                    o->cpu_new = 1;
                    return 1;
                }
                break;
            case 1:
                if (o->x <= lim) {
                    o->cpu_new = 1;
                    return 1;
                }
                break;
            }
        } else {
            lim = g_screen_limits.right - 45;
            switch (back) {
            case 0:
                if (o->x <= lim) {
                    o->cpu_new = 1;
                    return 1;
                }
                break;
            case 1:
                if (o->x >= lim) {
                    o->cpu_new = 1;
                    return 1;
                }
                break;
            }
        }
    }
    return 0;
}

long cpu_over_state(long k, long n, FTR *o)
{
    if (!(o->flags1 & 2) && !(o->flags1 & 8192)) {
        return 2;
    }
    if (o->cpu_waited == 0) {
        cpu_ask_state(n, o);
        o->cpu_new = 1;
    }
    if (o->cpu_flags & 256) {
        return 2;
    }
    return 0;
}

long cpu_over_result(long k, long n, FTR *o)
{
    cpu_ask_result(n, o);
    if (!o->cpu_waited) {
        o->cpu_new = 1;
    }
    if (o->cpu_failed) {
        o->cpu_script = 0;
    }
    return 2;
}

long cpu_over_ask(long k, long n, FTR *o)
{
    if (!o->cpu_waited) {
        g_cpu_asks[k](n, o);
        o->cpu_new = 1;
    }
    if (o->cpu_failed) {
        o->cpu_script = 0;
    }
    return 2;
}

long cpu_over_end(long k, long n, FTR *o)
{
    if (n == 0) {
        return 2;
    }
    return 0;
}
