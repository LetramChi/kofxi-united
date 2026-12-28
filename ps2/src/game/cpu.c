/* cpu.c - the computer's play: what a fighter does when nobody holds its stick. From how far the
 * other is and what it is doing it picks a pack of actions, from the pack an action, and plays the
 * action's script; and it reacts (guards, dodges, jumps shots, calls its team) by the odds of
 * the level's tables
 * From kofxi-atomiswave's src/game/cpu.c, the same game on another board. */
#include "game/lib.h"
#include "game/kofxi.h"

float njRandom(void);         /* 0 to 1 */

/* a fighter, as far as the computer looks at it */
typedef struct FTR {
    short x;                    /* 0: x */
    short y;                    /* 2: y */
    char unk4[20];
    int vx;                    /* 24: how fast it goes sideways */
    int vy;                    /* 28: and up */
    char unk32[108];
    unsigned char flips;        /* 140: 2 facing left */
    char unk141[79];
    unsigned int id;           /* 220: who it is */
    char unk224[10];
    unsigned short chr;         /* 234: the character */
    unsigned short action;               /* 236: its move */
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
    int cpu_new;               /* 532: the command is new */
    int l536;
    unsigned char b540;         /* 540: the command */
    char unk541[3];
    int cpu_waited;            /* 544: the wait is over */
    unsigned short w548;
    unsigned short w550;
    short cpu_since;            /* 552: frames since the command */
    short w554;
    short w556;
    char unk558[2];
    unsigned char *p560;        /* 560: the command that goes with another */
    unsigned short cpu_failed;  /* 564: the conditions that failed */
    char unk566[2];
    unsigned int cpu_flags;    /* 568: the command's flags */
    unsigned int cpu_reacted;  /* 572: what it has reacted to already */
    short w576;                 /* 576: what it does about a shot */
    short cpu_action_timer;     /* 578: "ActionTimer" */
    short w580;
    short w582;                 /* 582: before it looks at the next shot */
    unsigned short cpu_buttons;          /* 584: the buttons it holds */
    unsigned short cpu_direction; /* 586: and in which direction */
    unsigned short cpu_move;             /* 588: the move it waits for */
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
    unsigned char b642;
    char unk643[521];
    unsigned int flags0;       /* 1164: what it is doing, in bits */
    unsigned int flags1;
    unsigned int flags2;       /* 1172: what is happening to it */
    unsigned int flags3;
    char unk1180[148];
    unsigned int throw_flags;
} FTR;

typedef struct {
    int unk[4];
    FTR *work;                  /* 16 */
} TASK;

typedef struct {
    char b0;
    signed char chr;            /* 1: the character */
    char unk2[6];
    short life;                 /* 8 */
    char unk10[22];
} MEMB;

/* a side */
typedef struct {
    char b0;
    unsigned char on_floor;      /* 1: who came in first */
    char b2;
    unsigned char b3;            /* 3: who is in */
    char b4;
    unsigned char members;       /* 5: how many */
    char unk6[34];
    unsigned char order[3];      /* 40: their order */
    char unk2B[5];
    short w46[4];                /* 46 */ /* +0x30 here */
    int gauge[2];                /* 56: its power */
    char unk40[56];
    TASK *tasks[3];             /* 104: its members' tasks */ /* +0x78 here */
    char unk84[36];
    TASK *helpers[6];            /* 152: its shots */ /* +0xA8 here */
    char bullet_controls[64];
    TASK *t208[8];               /* 208 */ /* +0x100 here */
    char unk120[44];
    MEMB m[3];                   /* 252 */ /* +0x14C here */
    char unk1AC[156];
} PSLOT;                       /* 0x248 bytes; a field's name carries its place on the arcade */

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

extern PSLOT teams[4];
extern LIMITS g_stage_limits;
extern EDGES g_screen_limits;
extern int g_debug_bits2[];    /* the debug switches */
extern unsigned char g_8C35AB50[32];

void njPrint(int loc, const char *fmt, ...);
void cpu_debug_lines(int mode, FTR *o, FTR *q);
int pad_of(unsigned int id);
void cpu_command_feed(int port, unsigned short ch, int idx);
int motion_feed(int port, int ch, unsigned short m, unsigned short lv);
unsigned short command_field(int port, unsigned short ch, int idx, int which);
int cpu_copy_command(FTR *o);
unsigned char motion_is_over(void *a);
unsigned short screen_edges_passed(FTR *o);
FTR *rival_of(unsigned int id);
short member_life(unsigned int id);
int team_members_left(unsigned char side);
unsigned char change_in_combo_allowed(FTR *o, unsigned char dir);
unsigned char change_when_hit_allowed(FTR *o, unsigned char dir);
unsigned char change_in_pose_allowed(FTR *o, unsigned char dir);
unsigned char change_wait_over(unsigned int id);
int throw_range_members(FTR *b, int s);
int throw_range_helpers(FTR *b, int s);
int throw_range_partners(FTR *b, int s);
void *cpu_character_block(unsigned int id, int ch, int n, int k);
void *cpu_odds_block(unsigned char a, int k);
void *cpu_level_block(unsigned char k);
int rand(void);                  /* the library's rand */

void cpu_clear(FTR *o);
int cpu_frame(FTR *o);
int cpu_pick_action(int how, FTR *o);
void cpu_script_restart(FTR *o);
int cpu_react(FTR *o);
int cpu_react_to_bullets(FTR *o);
unsigned short cpu_bullet_ahead(int all, FTR *o, TASK *t, int *near);
int cpu_react_to_bullet(FTR *o, FTR *b);
void cpu_debug_lines(int mode, FTR *o, FTR *q);
void cpu_guard_always(FTR *o);
void cpu_guard_after_hit(FTR *o);
int cpu_ask_odds1(FTR *o);
int cpu_ask_odds2(FTR *o);
int cpu_bullet_answer(FTR *o);
int cpu_throw_answer(FTR *o);
int cpu_jump_sometimes(FTR *o);
int cpu_copy_sometimes(FTR *o);
int cpu_roll_sometimes(FTR *o);
int cpu_roll_forward(FTR *o);
int cpu_roll_back(FTR *o);
void cpu_member_to_call(FTR *o);
int cpu_answer_attack(FTR *o, FTR *b);
void cpu_pack_pick(FTR *o);
void cpu_step_do(unsigned char c, FTR *o);
int cpu_step_is_over(unsigned char c, FTR *o);
void cpu_guard_kind_set(FTR *o, FTR *q);
void cpu_guard_stick(FTR *o, FTR *q);
void cpu_hold_buttons(FTR *o);
void cpu_step_bullet_answer(FTR *o);
void cpu_step_call_member(FTR *o);
void cpu_step_keep_guard(FTR *o);
int cpu_step_answer(FTR *o, FTR *b);
int cpu_step_dodge(FTR *o, FTR *b);
int cpu_come_near(FTR *o, FTR *b, int n);
void cpu_step_punish(FTR *o);
int cpu_step_kind(unsigned char c);
int cpu_step_number(unsigned char c, int k);
int cpu_level(FTR *o);
int cpu_life_left(FTR *o);
int cpu_life_against(FTR *o);
int cpu_time_left(void);
unsigned char cpu_stance(FTR *o, unsigned char *p);
int cpu_distance_band(FTR *o);
int cpu_distance_to(FTR *o, FTR *b);
int cpu_situation(FTR *o);
int cpu_rival_near(FTR *o);
int cpu_attack_reaches(FTR *o, FTR *b);
int cpu_pick_level(void);
int cpu_pick_of_three(void);
int cpu_way(FTR *o);
int cpu_step_goes_back(unsigned char c);
int cpu_stage(void);
int cpu_difficulty(void);
int cpu_guard_needed(FTR *o, FTR *b);
int cpu_chance(int k);
int cpu_pick(int k, int n);
int cpu_guard_height_pick(FTR *b);
int cpu_wait_time(int n);
int cpu_odds_last(void);
unsigned char cpu_rival_action(FTR *o);
unsigned char cpu_rival_action_now(FTR *o);
unsigned char attack_guard_kind(unsigned char c);
unsigned char team_members_out(int side);
unsigned char cpu_match_level(FTR *o, FTR *q);
int cpu_step_is_kind(unsigned char c, int k);
int cpu_change_possible(FTR *o, unsigned char dir);
int cpu_change_in_combo_possible(FTR *o);
int cpu_corner(FTR *o, FTR *q, int near, int far);
void cpu_flags_note(FTR *o);
int cpu_ask_result(int n, FTR *o);
int cpu_ask_gauge(int n, FTR *o);
int cpu_ask_member_ready(int n, FTR *o);
int cpu_ask_chance(int n, FTR *o);
int cpu_ask_life(int n, FTR *o);
int cpu_ask_member(int n, FTR *o);
int cpu_ask_time(int n, FTR *o);
int cpu_ask_state(int n, FTR *o);
int cpu_ask_combo(int n, FTR *o);
int cpu_ask_waited(int n, FTR *o);
int cpu_wait_of_level(void);
int cpu_next_step_find(FTR *o);
void cpu_next_step_early(FTR *o);
int cpu_ask_next_kind(FTR *o);
void cpu_step_stand(int n, FTR *o);
void cpu_guard_keep(int how, FTR *o);
void cpu_step_walk(int n, FTR *o);
void cpu_step_jump(int n, FTR *o);
void cpu_step_normal(int n, FTR *o);
void cpu_step_normal_held(int n, FTR *o);
void cpu_normal_input(int n, FTR *o);
void cpu_step_button(int n, FTR *o);
void cpu_step_until_distance(int n, FTR *o);
void cpu_step_wait(int n, FTR *o);
void cpu_step_special(int n, FTR *o);
void cpu_step_random(int n, FTR *o);
void cpu_step_none(int n, FTR *o);
void cpu_step_repeat(int n, FTR *o, int any);
int cpu_over_walk(int k, int n, FTR *o);
int cpu_over_timer(int k, int n, FTR *o);
int cpu_over_jump(int k, int n, FTR *o);
int cpu_over_move(int k, int n, FTR *o);
int cpu_over_distance(int k, int n, FTR *o);
int cpu_over_state(int k, int n, FTR *o);
int cpu_over_result(int k, int n, FTR *o);
int cpu_over_ask(int k, int n, FTR *o);
int cpu_over_end(int k, int n, FTR *o);

/* the actions of a pack that each level chooses from */
const unsigned char D_003DC750[8] = { 0, 1, 3, 5, 7, 9, 11, 12 };
const unsigned char D_003DC758[3] = { 16, 17, 18 };
const unsigned char D_003DC760[3] = { 20, 21, 22 };

/* how each condition is guarded: 1 to 3 standing, 4 crouching */
const unsigned char D_003DC770[256] = {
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
const unsigned char D_003DC870[256] = {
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
const unsigned char D_003DC970[256] = {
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
const unsigned char D_003DCA70[256] = {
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
/* the last command of each kind */
const int D_003DCB70[20] = {
    9, 15, 35, 47, 62, 73, 79, 121, 127, 175,
    191, 193, 200, 208, 215, 229, 237, 242, 253, 255,
};

/* how each kind of command is played */
void (*g_cpu_steps[20])(int n, FTR *o) = {
    cpu_step_stand, cpu_guard_keep, cpu_step_walk, cpu_step_jump,
    cpu_step_normal, cpu_step_button, cpu_step_until_distance, cpu_step_wait,
    cpu_step_none, cpu_step_special, cpu_step_random, cpu_step_none,
    cpu_step_none, cpu_step_none, cpu_step_none, cpu_step_none,
    cpu_step_none, cpu_step_none, cpu_step_none, cpu_step_none,
};

/* when it is over: 0 not yet, 1 yes, 2 yes and the next one starts at once */
int (*g_cpu_steps_over[20])(int k, int n, FTR *o) = {
    cpu_over_walk, cpu_over_timer, cpu_over_walk, cpu_over_jump,
    cpu_over_move, cpu_over_move, cpu_over_distance, cpu_over_timer,
    cpu_over_state, cpu_over_move, cpu_over_move, cpu_over_ask,
    cpu_over_ask, cpu_over_ask, cpu_over_ask, cpu_over_ask,
    cpu_over_result, cpu_over_ask, cpu_over_ask, cpu_over_end,
};

/* and those that only ask something */
#define NONE ((int (*)(int, FTR *))cpu_step_none)
int (*g_cpu_asks[20])(int n, FTR *o) = {
    NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE,
    cpu_ask_state, NONE, NONE, cpu_ask_member_ready,
    cpu_ask_chance, cpu_ask_life, cpu_ask_gauge, cpu_ask_member,
    cpu_ask_result, cpu_ask_time, cpu_ask_combo, NONE,
};
unsigned char g_cpu_level_setting = 0;          /* the difficulty */
unsigned char g_cpu_stage_setting = 0;          /* the stage */
unsigned short g_cpu_time = 0;         /* the time left */
char D_00415C68 = 0;                   /* what the test menu adds to the level */
int g_8C131E30 = 0;
int D_00415C70 = 0;
char D_00415C78 = 0;                   /* the grade's parts */
char D_00415C80 = 0;
char D_00415C88 = 0;
char D_00415C90 = 0;
char D_00415C98 = 0;
char D_00415CA0 = 0;

/* the file's variables, in the order they have in RAM (8C36A294-8C36A320) */
unsigned char g_cpu_grade;               /* the grade */
unsigned char g_cpu_guard;               /* the guard */
FTR *g_cpu_guard_from;                        /* who it guards from */
FTR *D_00415CA8;                        /* the shot it has seen */
int practice_dummy_frame(FTR *o);
int challenge_rival_frame(FTR *o);
extern unsigned char D_0092F35A;
extern unsigned char g_game_settings;

extern unsigned char game_mode;       /* the mode */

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

int cpu_frame(FTR *o)
{
    int next;
    FTR *q;
    int wait;
    int again;
    int r;
    int side;
    int mine;
    int n;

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
    if (!practice_dummy_frame(o)) {
        return 0;
    }
    if (!challenge_rival_frame(o)) {
        return 0;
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

int cpu_react(FTR *o)
{
    FTR *q;
    int side;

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
    if (D_00415C70 != 0) {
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

int cpu_react_to_bullets(FTR *o)
{
    FTR *q;
    int side;
    TASK *t;
    int i;
    int near;
    int r;

    q = rival_of(o->id);
    if (q == 0) {
        return 1;
    }
    side = (q->id & 12) >> 2;
    near = 0;
    for (i = 0; i < 6; i++) {
        t = teams[side].helpers[i];
        if (cpu_bullet_ahead(1, o, t, &near)) {
            return 1;
        }
    }
    for (i = 0; i < (g_game_settings == 1 ? 8 : 16); i++) {
        t = teams[side].t208[i];
        if (cpu_bullet_ahead(0, o, t, &near)) {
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

unsigned short cpu_bullet_ahead(int all, FTR *o, TASK *t, int *near)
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

int cpu_react_to_bullet(FTR *o, FTR *b)
{
    int unk0[2];

    o->w582--;
    if ((b->doing >= 120 && b->doing <= 127) || (b->doing >= 140 && b->doing <= 152) || (b->doing >= 216 && b->doing <= 221) || b->doing == 191) {
        o->cpu_reacted |= 2048;
    } else {
        o->cpu_reacted &= ~2048;
    }
    D_00415CA8 = b;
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

void cpu_guard_always(FTR *o)
{
    FTR *q;
    int side;
    int mine;
    int unk0;

    q = rival_of(o->id);
    if (q == 0) {
        PORT_ONLY(return 0;)
        return;
    }
    side = (q->id & 12) >> 2;
    mine = (o->id & 12) >> 2;
    g_cpu_guard = 0;
    g_cpu_guard_from = 0;
    cpu_distance_band(o);
    if (game_mode == 8) {
        cpu_guard_keep(0, o);
    } else {
        cpu_guard_keep(2, o);
    }
}

int cpu_ask_odds1(FTR *o)
{
    int unk8[4];
    FTR *q;
    int mine;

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

int cpu_ask_odds2(FTR *o)
{
    int unk8[4];
    FTR *q;
    int mine;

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

int cpu_bullet_answer(FTR *o)
{
    int unk8[2];
    int r;
    int unk0;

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

int cpu_throw_answer(FTR *o)
{
    int unk16[2];
    int r;
    int unk8;
    FTR *q;
    int side;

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

int cpu_jump_sometimes(FTR *o)
{
    int unk12;
    int r;
    int unk4;
    int port;

    port = pad_of(o->id);
    if (cpu_chance(0) == 0) {
        return 0;
    }
    r = (int)(njRandom() * 8.0f);
    motion_feed(port, (r + 2), 0, 1);
    return 1;
}

int cpu_copy_sometimes(FTR *o)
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

int cpu_roll_sometimes(FTR *o)
{
    if (cpu_roll_forward(o) != 0) {
        return 1;
    }
    if (cpu_roll_back(o) != 0) {
        return 1;
    }
    return 0;
}

int cpu_roll_forward(FTR *o)
{
    int unk8[3];
    int port;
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

int cpu_roll_back(FTR *o)
{
    int unk8[3];
    int port;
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
    int side;
    int i;
    int max;
    int best;
    int v;
    int r;

    r = (int)(njRandom() * 4.0f);
    if (r != 0) {
        return;
    }
    side = (o->id & 12) >> 2;
    max = 0;
    best = teams[side].b3;
    for (i = 0; i < teams[side].members; i++) {
        v = teams[side].m[teams[side].order[i]].life;
        if (max < v) {
            max = v;
            best = i;
        }
    }
    o->cpu_member = teams[side].order[best];
    o->cpu_reacted |= 32768;
}

int cpu_answer_attack(FTR *o, FTR *b)
{
    int unk24[2];
    int r;
    int unk16;
    int n;
    int high;
    int type;
    int kind;

    if (cpu_chance(7) == 0 && !(o->cpu_reacted & 8192)) {
        return 0;
    }
    r = cpu_pick(4, 3);
    o->cpu_reacted |= 32;
    o->w582 = 500;
    high = D_003DC970[b->doing];
    type = D_003DC770[b->doing];
    kind = D_003DCA70[b->doing];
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
    int dist;
    FTR *q;
    int cond;
    unsigned char *p;
    unsigned short *tbl;
    int unk8;
    int pack;
    int act;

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
    p += 2 + cond * 8 + dist;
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
    int k;
    int n;

    k = cpu_step_kind(c);
    n = cpu_step_number(c, k);
    if (o->cpu_timer > 0) {
        o->cpu_timer--;
    } else {
        o->cpu_timer = 0;
    }
    g_cpu_steps[k](n, o);
}

int cpu_step_is_over(unsigned char c, FTR *o)
{
    int n;
    int k;
    int r;

    k = cpu_step_kind(c);
    n = cpu_step_number(c, k);
    r = g_cpu_steps_over[k](k, n, o);
    return r;
}

void cpu_guard_kind_set(FTR *o, FTR *q)
{
    int type;

    if (q == 0) {
        q = rival_of(o->id);
        if (q == 0) {
            return;
        }
    }
    g_cpu_guard_from = q;
    type = D_003DC770[q->doing];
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
    int type;
    int port;

    o->cpu_reacted |= 128;
    port = pad_of(o->id);
    type = D_003DC770[q->doing];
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
    int port;

    if (!o->cpu_buttons && !o->cpu_direction) {
        return;
    }
    port = pad_of(o->id);
    motion_feed(port, o->cpu_direction, o->cpu_buttons, 1);
}

void cpu_step_bullet_answer(FTR *o)
{
    int mine;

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
    int side;
    int at;
    int i;
    unsigned char none;

    at = 0;
    none = 255;
    side = (o->id & 12) >> 2;
    for (i = 0; i < teams[side].members; i++) {
        if (teams[side].order[i] == o->cpu_member) {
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
    int unk0[3];

    q = rival_of(o->id);
    if (q == 0) {
        return;
    }
    if (o->cpu_reacted & 128) {
        cpu_guard_keep(2, o);
    } else if (o->b540 == 11) {
        cpu_guard_keep(1, o);
    } else {
        cpu_guard_keep(0, o);
    }
    o->cpu_flags &= ~64;
}

int cpu_step_answer(FTR *o, FTR *b)
{
    int mine;
    int dist;
    int range;
    int unk8;
    int cond;
    int unk0;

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
        cpu_guard_keep(2, o);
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

int cpu_step_dodge(FTR *o, FTR *b)
{
    int dist;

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

int cpu_come_near(FTR *o, FTR *b, int n)
{
    int dist;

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
    int mine;
    int r;

    mine = (o->id & 12) >> 2;
    r = cpu_pick(3, 3);
    switch (r) {
    case 0:
        o->cpu_reacted |= 1024;
        cpu_guard_keep(2, o);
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

int cpu_step_kind(unsigned char c)
{
    int i;

    for (i = 0; i < 20; i++) {
        if (c <= D_003DCB70[i] && c >= 0) {
            break;
        }
    }
    if (i == 20) {
        i = 19;
    }
    return i;
}

int cpu_step_number(unsigned char c, int k)
{
    int r;

    if (k >= 20) {
        r = 0;
    }
    if (k > 0) {
        r = c - (D_003DCB70[k - 1] + 1);
    } else {
        r = c;
    }
    return r;
}

int cpu_level(FTR *o)
{
    int grade;
    unsigned char *p;
    int mine;
    FTR *q;
    int side;
    int stage;
    int level;
    int lead;
    int life;
    int time;
    int men;
    int his;
    int match;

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
    D_00415C78 = p[0];
    grade += (unsigned char)p[0];
    p = cpu_level_block(1);
    if (p == 0) {
        return 0;
    }
    p += stage;
    D_00415C80 = p[0];
    grade += (unsigned char)p[0];
    p = cpu_level_block(2);
    if (p == 0) {
        return 0;
    }
    p += time;
    D_00415C88 = p[0];
    grade += (unsigned char)p[0];
    p += lead * 5;
    D_00415C88 += p[0];
    grade += (unsigned char)p[0];
    p = cpu_level_block(3);
    if (p == 0) {
        return 0;
    }
    p += life;
    D_00415C90 = p[0];
    grade += (unsigned char)p[0];
    p += lead * 4;
    D_00415C90 += p[0];
    grade += (unsigned char)p[0];
    p = cpu_level_block(4);
    if (p == 0) {
        return 0;
    }
    p += his * 3 + men;
    D_00415C98 = p[0];
    grade += (unsigned char)p[0];
    D_00415CA0 = match;
    grade += match;
    if (grade >= 16) {
        grade = 15;
    }
    return grade;
}

/* in quarters: 0 nearly all, 3 almost none */
int cpu_life_left(FTR *o)
{
    int life;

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

int cpu_life_against(FTR *o)
{
    FTR *q;
    int mine;
    int his;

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

int cpu_time_left(void)
{
    int time;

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
    int where;
    int n;
    int unk8;
    int r;
    int lv;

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
        lv += D_00415C68;
        if (lv < 0) {
            lv = 0;
        }
        if (lv >= 8) {
            lv = 7;
        }
        o->cpu_level = lv;
        p += D_003DC750[lv];
        n = 4;
        break;
    case 1:
        lv = cpu_pick_of_three();
        o->cpu_level = lv;
        o->cpu_level |= 64;
        p += D_003DC758[lv];
        n = 2;
        break;
    case 2:
        lv = cpu_pick_of_three();
        o->cpu_level = lv;
        o->cpu_level |= 128;
        p += D_003DC760[lv];
        n = 2;
        break;
    }
    r = (int)((njRandom() * (float)n));
    p += r;
    return p[0];
}

int cpu_distance_band(FTR *o)
{
    int r;
    FTR *q;
    int k;
    unsigned char *p;
    int lim;
    int dist;
    int i;
    int near;
    int far;

    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    p = cpu_character_block(o->id, o->chr, o->form, 0);
    if (p == 0) {
        return 0;
    }
    p += q->chr * 72;
    near = p[60] * 2;
    far = p[66] * 2;
    if ((r = cpu_corner(o, q, near, far)) != 0) {
        o->cpu_distance = r + 4;
        return r + 4;
    }
    dist = (int)(game_fabsf((float)(q->x - o->x)));
    k = cpu_situation(o);
    p = cpu_character_block(o->id, o->chr, o->form, 0);
    if (p == 0) {
        return 0;
    }
    p += q->chr * 72;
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

int cpu_distance_to(FTR *o, FTR *b)
{
    int r;
    FTR *q;
    int k;
    unsigned char *p;
    int lim;
    int dist;
    int i;

    r = 0;
    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    dist = (int)(game_fabsf((float)(b->x - o->x)));
    if (!(o->flags1 & 8192)) {
        k = 8;
    } else {
        k = 9;
    }
    p = cpu_character_block(o->id, o->chr, o->form, 0);
    if (p == 0) {
        return 0;
    }
    p += q->chr * 72;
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

int cpu_situation(FTR *o)
{
    int k;
    int unk8[2];
    FTR *q;
    int side;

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

int cpu_rival_near(FTR *o)
{
    int unk28;
    FTR *q;
    int k;
    unsigned char *p;
    int unk12;
    int up;
    int down;
    int y;

    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    k = cpu_situation(o);
    p = cpu_character_block(o->id, o->chr, o->form, 0);
    if (p == 0) {
        return 0;
    }
    p += q->chr * 72;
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

int cpu_attack_reaches(FTR *o, FTR *b)
{
    int unk24;
    FTR *q;
    int k;
    unsigned char *p;
    int unk8;
    int up;
    int down;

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
    p += q->chr * 72;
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

int cpu_pick_level(void)
{
    unsigned char *p;
    int r;
    int sum;
    int i;

    p = cpu_level_block(7);
    if (p == 0) {
        return 0;
    }
    p += g_cpu_grade * 8;
    r = (int)((float)njRandom() * 255.0f);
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

int cpu_pick_of_three(void)
{
    unsigned char *p;
    int r;
    int sum;
    int i;

    p = cpu_level_block(8);
    if (p == 0) {
        return 0;
    }
    p += g_cpu_grade * 3;
    r = (int)((float)njRandom() * 255.0f);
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

int cpu_way(FTR *o)
{
    int unk0[2];

    if (o->flags0 & 0x20000000) {
        return 0;
    }
    if (o->flags0 & 0x40000000) {
        return 1;
    }
    return 2;
}

int cpu_step_goes_back(unsigned char c)
{
    int n;
    int k;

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

int cpu_stage(void)
{
    if (g_cpu_stage_setting > 7) {
        g_cpu_stage_setting = 7;
    }
    return g_cpu_stage_setting;
}

int cpu_difficulty(void)
{
    if (g_cpu_level_setting > 7) {
        g_cpu_level_setting = 7;
    }
    return g_cpu_level_setting;
}

int cpu_guard_needed(FTR *o, FTR *b)
{
    int r;
    int unk4;
    int cond;

    cond = b->doing;
    r = D_003DC870[cond];
    if (r == 0) {
        r = 3;
    }
    return r;
}

int cpu_chance(int k)
{
    unsigned char *p;
    int r;
    int lim;

    p = cpu_odds_block(255, 0);
    if (p == 0) {
        return 0;
    }
    p += g_cpu_grade * 9 + k;
    r = (int)(njRandom() * 256.0f);
    lim = p[0];
    if (r > lim) {
        return 0;
    }
    return 1;
}

int cpu_pick(int k, int n)
{
    unsigned char *p;
    int r;
    int sum;
    int i;

    p = cpu_odds_block(255, k);
    if (p == 0) {
        return 0;
    }
    p += g_cpu_grade * n;
    r = (int)(njRandom() * 256.0f);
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

int cpu_guard_height_pick(FTR *b)
{
    int high;
    int cond;
    int odds[4];
    int i;
    int r;
    int sum;

    cond = b->doing;
    high = D_003DC970[cond];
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
    r = (int)(njRandom() * 256.0f);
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

int cpu_wait_time(int n)
{
    int r;
    int a;
    int b;

    if (n < 30) {
        r = n + 1;
    } else if (n < 36) {
        a = (int)((njRandom() * 9.0f)) + 1;
        b = (n - 30) * 10;
        r = b + a;
    } else {
        a = (int)((njRandom() * 30.0f)) + 1;
        if (n == 36) {
            r = a + 30;
        } else {
            r = a;
        }
    }
    return r;
}

int cpu_odds_last(void)
{
    unsigned char *p;
    int unk0[2];

    p = cpu_odds_block(255, 0);
    if (p == 0) {
        return 0;
    }
    p += g_cpu_grade * 9 + 8;
    return p[0];
}

unsigned char cpu_rival_action(FTR *o)
{
    int r;

    if (o->cpu_reacted & 16) {
        r = D_00415CA8->doing;
        if (r >= 151 && r <= 152) {
            r = cpu_rival_action_now(o);
        }
    } else {
        r = cpu_rival_action_now(o);
    }
    if (r == 245 && !((short)motion_is_over(&o->b616))) {
        r = 255;
    }
    return r;
}

unsigned char cpu_rival_action_now(FTR *o)
{
    FTR *q;
    int r;
    int cond;

    q = rival_of(o->id);
    if (q == 0) {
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
            PORT_ONLY(return 0;)        /* what cpu_rival_near gave */
            return;
        }
    }
    return r;
}

unsigned char attack_guard_kind(unsigned char c)
{
    return D_003DC870[c];
}

unsigned char team_members_out(int side)
{
    int n;

    n = team_members_left(side);
    return 3 - n;
}

unsigned char cpu_match_level(FTR *o, FTR *q)
{
    unsigned char *p;
    int n;

    n = 48;
    p = cpu_level_block(6);
    if (p == 0) {
        return 0;
    }
    p += o->chr * n;
    p += q->chr;
    return p[0];
}

int cpu_step_is_kind(unsigned char c, int k)
{
    if (k == 0) {
        if (c <= D_003DCB70[k]) {
            return 1;
        }
    } else {
        if (k >= 20) {
            return 0;
        }
        if (c > D_003DCB70[k - 1] && c <= D_003DCB70[k]) {
            return 1;
        }
    }
    return 0;
}

int cpu_change_possible(FTR *o, unsigned char dir)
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

int cpu_change_in_combo_possible(FTR *o)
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

int cpu_corner(FTR *o, FTR *q, int near, int far)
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

int cpu_ask_result(int n, FTR *o)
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

int cpu_ask_gauge(int n, FTR *o)
{
    int which;
    int lim;
    int mine;

    if (n < 5) {
        which = 0;
        lim = (n + 1) * 112;
    } else {
        which = 1;
        lim = (n - 4) * 112;
    }
    mine = (o->id & 12) >> 2;
    if (teams[mine].gauge[which] >= lim) {
        o->cpu_failed &= 65533;
        return 1;
    }
    o->cpu_failed |= 2;
    return 0;
}

int cpu_ask_member_ready(int n, FTR *o)
{
    int mine;

    if (n == 0) {
        if (!((short)change_wait_over(o->id))) {
            o->cpu_failed |= 128;
            return 0;
        }
    } else {
        mine = (o->id & 12) >> 2;
        if (teams[mine].w46[teams[mine].b3] > 0) {
            o->cpu_failed |= 128;
            return 0;
        }
    }
    o->cpu_failed &= 65407;
    return 1;
}

int cpu_ask_chance(int n, FTR *o)
{
    int r;
    int range;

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
        r = (int)((njRandom() * (float)range));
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

int cpu_ask_life(int n, FTR *o)
{
    FTR *q;
    int mine;
    int his;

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

int cpu_ask_member(int n, FTR *o)
{
    int side;
    int k;
    FTR *q;

    q = rival_of(o->id);
    if (q == 0) {
        return 0;
    }
    if (n < 2) {
        if (!n) {
            side = (o->id & 12) >> 2;
        } else {
            side = (q->id & 12) >> 2;
        }
        if (!D_0092F35A) {
            if (teams[side].on_floor != teams[side].b3) {
                o->cpu_failed |= 16;
                return 0;
            } else {
                o->cpu_failed &= 65519;
                return 1;
            }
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

int cpu_ask_time(int n, FTR *o)
{
    int time;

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

int cpu_ask_state(int n, FTR *o)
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

int cpu_ask_combo(int n, FTR *o)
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
}

int cpu_ask_waited(int n, FTR *o)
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

int cpu_wait_of_level(void)
{
    unsigned char *p;
    int level;
    int stage;

    stage = cpu_stage();
    level = cpu_difficulty();
    p = cpu_level_block(5);
    if (p == 0) {
        return 0;
    }
    p += level * 8 + stage;
    return p[0];
}

int cpu_next_step_find(FTR *o)
{
    int n;
    int k;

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
    int k;
    int n;
    int first;
    int timer;
    int flags;
    int t554;
    int t552;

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

int cpu_ask_next_kind(FTR *o)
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

void cpu_step_stand(int n, FTR *o)
{
    int port;
    int k;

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

extern int D_01DDE8D0;
extern int D_01DDE8D8;
extern unsigned int g_challenge_rules;
extern unsigned char g_practice_side;
extern unsigned char g_player_side;
extern unsigned char g_practice_control;
extern unsigned char g_practice_dummy_action;
extern unsigned char g_practice_life;
void cpu_guard_keep(int how, FTR *o)
{
    int port;
    FTR *q;
    int found;
    int i;
    TASK *t;
    FTR *b;
    int side;
    FTR *who;
    signed char ch;
    FTR *foe;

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
    if (game_mode == 8) {
        ch = teams[g_practice_side].m[(signed char)teams[g_practice_side].b3].chr;
        foe = teams[g_practice_side].tasks[(signed char)teams[g_practice_side].b3]->work;
    }
    if (game_mode == 7) {
        ch = teams[g_player_side].m[(signed char)teams[g_player_side].b3].chr;
        foe = teams[g_player_side].tasks[(signed char)teams[g_player_side].b3]->work;
    }
    if (throw_range_members(o, side)) {
        D_01DDE8D0 = 5;
        who = q;
        found = 1;
        if (game_mode == 7 || game_mode == 8) {
            if (ch == 0x1E) {
                if (*(unsigned short *)((char *)foe + 0x482) == 0x86 || *(unsigned short *)((char *)foe + 0x482) == 0x87) {
                    found = 0;
                    D_01DDE8D0 = 0;
                }
            }
        }
    } else {
        if (game_mode == 8 && g_practice_control == 0 && (g_practice_dummy_action == 0 || g_practice_dummy_action == 1) && (g_practice_life == 1 || g_practice_life == 3 || g_practice_life == 5 || g_practice_life == 6)) {
            if (D_01DDE8D0 > 0) {
                found = 1;
                who = q;
                D_01DDE8D0--;
            } else if (ch == 1) {
                if (*(unsigned short *)((char *)foe + 0x482) == 0x8E || *(unsigned short *)((char *)foe + 0x482) == 0x8F) {
                    who = q;
                    found = 1;
                    D_01DDE8D0 = 5;
                }
            } else if (ch == 0x26) {
                if (*(unsigned short *)((char *)foe + 0x482) == 0x85 || *(unsigned short *)((char *)foe + 0x482) == 0x86) {
                    who = q;
                    found = 1;
                    D_01DDE8D0 = 5;
                }
            } else if (ch == 0x29) {
                if (*(unsigned short *)((char *)foe + 0x482) == 0xA4 || *(unsigned short *)((char *)foe + 0x482) == 0x9E || *(unsigned short *)((char *)foe + 0x482) == 0x9C) {
                    found = 1;
                    who = q;
                    D_01DDE8D0 = 5;
                }
            }
        } else if (game_mode == 8 && g_practice_control == 0 && (g_practice_dummy_action == 0 || g_practice_dummy_action == 1) && g_practice_life == 2 && D_01DDE8D8 > 0) {
            if (D_01DDE8D0 > 0) {
                found = 1;
                who = q;
                D_01DDE8D0--;
            }
        }
        if (game_mode == 7 && (g_challenge_rules & 0x80)) {
            if (D_01DDE8D0 > 0) {
                who = q;
                found = 1;
                D_01DDE8D0--;
            } else if (ch == 1) {
                if (*(unsigned short *)((char *)foe + 0x482) == 0x8E || *(unsigned short *)((char *)foe + 0x482) == 0x8F) {
                    who = q;
                    found = 1;
                    D_01DDE8D0 = 5;
                }
            } else if (ch == 0x26) {
                if (*(unsigned short *)((char *)foe + 0x482) == 0x85 || *(unsigned short *)((char *)foe + 0x482) == 0x86) {
                    who = q;
                    found = 1;
                    D_01DDE8D0 = 5;
                }
            } else if (ch == 0x29) {
                if (*(unsigned short *)((char *)foe + 0x482) == 0xA4 || *(unsigned short *)((char *)foe + 0x482) == 0x9E || *(unsigned short *)((char *)foe + 0x482) == 0x9C) {
                    who = q;
                    found = 1;
                    D_01DDE8D0 = 5;
                }
            }
        }
    }
    if (throw_range_helpers(o, side)) {
        for (i = 0; i < 6; i++) {
            t = teams[side].helpers[i];
            if (t == 0) {
                continue;
            }
            b = t->work;
            if (b == 0) {
                continue;
            }
            if (b->flags1 & 1) {
                cpu_distance_to(o, b);
                cpu_guard_needed(o, b);
                who = b;
                found = 1;
                D_01DDE8D0 = 5;
            }
        }
    }
    if (throw_range_partners(o, side)) {
        for (i = 0; i < (g_game_settings == 1 ? 8 : 16); i++) {
            t = teams[side].t208[i];
            if (t == 0) {
                continue;
            }
            b = t->work;
            if (b == 0) {
                continue;
            }
            if (b->flags1 & 1) {
                cpu_distance_to(o, b);
                cpu_guard_needed(o, b);
                who = b;
                found = 1;
                D_01DDE8D0 = 5;
            }
        }
    }
    if (game_mode == 7 && (g_challenge_rules & 0x80)) {
        if (*(unsigned short *)((char *)foe + 0x482) == 0x3F && !(o->flags1 & 0x2000)) {
            how = 1;
        } else if (ch == 0xB) {
            if (*(unsigned short *)((char *)foe + 0x482) == 0x7F || *(unsigned short *)((char *)foe + 0x482) == 0x80 || *(unsigned short *)((char *)foe + 0x482) == 0x70 || *(unsigned short *)((char *)foe + 0x482) == 0x71) {
                how = 1;
            }
        } else if (ch == 0x27) {
            if ((*(unsigned short *)((char *)foe + 0x482) == 0x45 || *(unsigned short *)((char *)foe + 0x482) == 0x46) && !(o->flags1 & 0x2000)) {
                how = 1;
            }
        } else if (ch == 0x25) {
            if (*(unsigned short *)((char *)foe + 0x482) == 0x6E || *(unsigned short *)((char *)foe + 0x482) == 0x6F) {
                how = 1;
            }
        } else if (ch == 0x11) {
            if (*(unsigned short *)((char *)foe + 0x482) == 0x3E) {
                how = 1;
            }
        } else if (ch == 3) {
            if (*(unsigned short *)((char *)foe + 0x482) == 0x40) {
                how = 1;
            }
        } else if (ch == 0x14) {
            if (*(unsigned short *)((char *)foe + 0x482) == 0x47) {
                how = 1;
            }
        } else if (ch == 0x2D) {
            if (*(unsigned short *)((char *)foe + 0x482) == 0x47) {
                how = 1;
            }
        } else if (ch == 0x2A) {
            if (*(unsigned short *)((char *)foe + 0x482) == 0x7B || *(unsigned short *)((char *)foe + 0x482) == 0x7C) {
                how = 1;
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

void cpu_step_walk(int n, FTR *o)
{
    int port;
    int k;
    int c;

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

void cpu_step_jump(int n, FTR *o)
{
    int port;
    int how;
    int k;
    int ch;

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

void cpu_step_normal(int n, FTR *o)
{
    cpu_normal_input(n, o);
}

void cpu_normal_input(int n, FTR *o)
{
    int port;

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

void cpu_step_button(int n, FTR *o)
{
    int port;
    int btn;
    int how;
    int ch;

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
            if (!how) {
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

void cpu_step_until_distance(int n, FTR *o)
{
    if (cpu_over_distance(6, n, o) != 0) {
        return;
    }
    cpu_step_repeat(n, o, 1);
}

void cpu_step_wait(int n, FTR *o)
{
    int unk4[3];
    int t;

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

void cpu_step_special(int n, FTR *o)
{
    unsigned char *p;
    int port;
    unsigned char mv;
    int hold;
    int unk0;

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

void cpu_step_random(int n, FTR *o)
{
    unsigned short *p;
    int unk64;
    int r;
    int sum;
    int i;
    int cmd;
    int mine;
    int unk0[11];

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
        r = (int)(njRandom() * 256.0f);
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

void cpu_step_none(int n, FTR *o)
{
}

void cpu_step_repeat(int n, FTR *o, int any)
{
    unsigned char c;
    int first;
    int timer;
    int back;
    int k;
    int ok;
    int t554;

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

int cpu_over_walk(int k, int n, FTR *o)
{
    int mine;
    int r;
    FTR *q;
    int side;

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

int cpu_over_timer(int k, int n, FTR *o)
{
    int unk0;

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

int cpu_over_jump(int k, int n, FTR *o)
{
    int r;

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

int cpu_over_move(int k, int n, FTR *o)
{
    int what;
    int unk8;
    int c;
    int mine;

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

int cpu_over_distance(int k, int n, FTR *o)
{
    unsigned char *p;
    FTR *q;
    int dist;
    int t;
    int unk12;
    int lim;
    int i;
    int back;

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
    p += q->chr * 72;
    p += t * 6;
    lim = 0;
    if (n != 4) {
        for (i = 0; i < (n + 1); i++) {
            lim = p[0] * 2;
            p++;
        }
    }
    dist = (int)(game_fabsf((float)(q->x - o->x)));
    if ((o->cpu_script - 1) == 0) {
        PORT_ONLY(return q->x - o->x;)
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
            if (o->cpu_script) {
                back = cpu_step_goes_back(o->cpu_script[-1]);
            } else {
                back = 0;
            }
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

int cpu_over_state(int k, int n, FTR *o)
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

int cpu_over_result(int k, int n, FTR *o)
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

int cpu_over_ask(int k, int n, FTR *o)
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

int cpu_over_end(int k, int n, FTR *o)
{
    if (!n) {
        return 2;
    }
    return 0;
}
