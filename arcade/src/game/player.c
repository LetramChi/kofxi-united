/* player.c - a fighter as the player drives it: the action asked for and its handlers, the pad
 * task, tagging a member in and out, the health, guard, stun and power gauges, the moves picked
 * off the pad (normals, throws, rolls, directions), the voice script and a fighter's setup.
 * @base 8C06E348 */
#include "kofxi.h"

/* a task of the game's scheduler: its work area at 16 */
typedef struct TASK {
    long unk[4];
    void *work;                 /* 16 */
    long unk20[2];
    struct TASK *t28;           /* 28: the task it belongs to */
} TASK;

/* a fighter's sprite (152 bytes), as far as this file uses it */
/* @FDRAW */
typedef struct {
    char unk0[73];
    char b73;                   /* 73 */
    char unk74[1];
    char b75;                   /* 75 */
    char unk76[13];
    char b89;                   /* 89 */
    char unk90[1];
    char b91;                   /* 91 */
    char unk92[42];
    short s134;                 /* 134 */
    short s136;                 /* 136 */
    char unk138[1];
    char kind;                  /* 139 */
    char unk140[4];
    unsigned short w144;        /* 144 */
    char unk146[6];
} FDRAW;

/* a fighter (1524 bytes at least), as far as this file uses it */
/* the gauge timers in a fighter at 1190 (74 bytes) */
typedef struct {
    short a0;                   /* 0 */
    short a2;                   /* 2 */
    short a4;                   /* 4: regen countdown */
    short a6;                   /* 6: its reload */
    short a8;                   /* 8: regen amount */
    short a10;                  /* 10 */
    short a12;                  /* 12: recoverable-bar countdown */
    short a14;                  /* 14: its reload */
    short a16;                  /* 16: its amount */
    short a18;                  /* 18 */
    short a20;                  /* 20: how long it cannot be stunned again */
    short a22;                  /* 22: stun damage this frame */
    short a24;                  /* 24: stun regen countdown */
    short a26;                  /* 26: its reload */
    short a28;                  /* 28: its amount */
    short a30;                  /* 30: guard damage this frame */
    short a32;                  /* 32: guard regen countdown */
    short a34;                  /* 34: its reload */
    short a36;                  /* 36: its amount */
    short a38;                  /* 38 */
    short a40;                  /* 40: power countdown */
    short a42;                  /* 42: its reload */
    short a44;                  /* 44: its amount */
    short k;                    /* 46: the tag-in gauge */
    short n;                    /* 48: frames left */
    short reload;               /* 50 */
    short a52[2][3];            /* 52; [0][2] the repeat timer fired */
    char b64;                   /* 64 */
    char b65;                   /* 65 */
    char b66;                   /* 66 */
    char b67;                   /* 67 */
    char b68;                   /* 68 */
    char b69;                   /* 69 */
    short a70;                  /* 70 */
    short a72;                  /* 72 */
} RPT;

/* @OBJ */
typedef struct {
    short x;                    /* 0 */
    short y;                    /* 2 */
    char unk4[68];
    long frac_x;                /* 72 */
    long frac_y;                /* 76 */
    char unk80[60];
    unsigned char flips;        /* 140 */
    char unk141[15];
    long l156;                  /* 156 */
    char unk160[60];
    unsigned long id;           /* 220: the player: bits 2-3 its port */
    long l224;                  /* 224 */
    long l228;                  /* 228 */
    unsigned short w232;        /* 232 */
    unsigned short chr;         /* 234: the character */
    unsigned short action;      /* 236: the action */
    unsigned short last_action; /* 238: the action before */
    unsigned short new_action;  /* 240: the action asked for */
    unsigned short queued_action; /* 242 */
    unsigned short queued_action2; /* 244 */
    unsigned char asked_state;  /* 246 */
    char form;                  /* 247 */
    char unk248[264];
    unsigned char *voice_script; /* 512: the voice script */
    char doing;                 /* 516 */
    char unk517[95];
    unsigned char b612;         /* 612 */
    char unk613[3];
    char x616[8];               /* 616 */
    long l624;                  /* 624 */
    char unk628[13];
    unsigned char b641;         /* 641 */
    char unk642[10];
    long l652;                  /* 652 */
    char unk656[2];
    short w658;                 /* 658 */
    short w660;                 /* 660 */
    char unk662[6];
    char x668[8];               /* 668 */
    char unk676[112];
    FDRAW draw;                 /* 788: its sprite */
    char unk940[64];
    unsigned char b1004;        /* 1004 */
    char unk1005[151];
    char x1156[8];              /* 1156 */
    long fl[3];                 /* 1164: flags */
    long fl2[3];                /* 1176: more flags */
    unsigned char b1188;        /* 1188 */
    char unk1189[1];
    RPT g;                      /* 1190: the gauge timers */
    unsigned char round_flags;  /* 1264 */
    char unk1265[5];
    short voice_timer;          /* 1270: voice timer */
    unsigned short voice;       /* 1272: voice to play */
    short w1274;                /* 1274 */
    short w1276;                /* 1276 */
    short w1278;                /* 1278 */
    short w1280;                /* 1280 */
    short w1282;                /* 1282 */
    char unk1284[3];
    unsigned char b1287;        /* 1287 */
    char unk1288[4];
    short w1292;                /* 1292 */
    char unk1294[42];
    unsigned long l1336;        /* 1336 */
    char unk1340[65];
    char b1405;                 /* 1405 */
    char unk1406[100];
    short w1506;                /* 1506 */
    char unk1508[13];
    char helper_slot;           /* 1521 */
    char unk1522[6];
    char x1528[8];              /* 1528 */
} OBJ;

/* a team member's line in the player state (32 bytes) */
typedef struct {
    char unk0;
    unsigned char chr;          /* 1 */
    char unk2[6];
    short life;                 /* 8: health */
    short red_life;             /* 10: its ceiling */
    short stun;                 /* 12: stun */
    short guard;                /* 14: guard */
    char place;                 /* 16: its place in the order */
    char unk17[7];
    char b24;                   /* 24 */
    char b25;                   /* 25 */
    char unk26[6];
} MEMBER;

/* KOF XI's player state (504 bytes) */
/* @PLAYER */
typedef struct {
    char unk0[3];
    unsigned char b3;           /* 3: the member on the floor */
    char unk4[1];
    unsigned char members;      /* 5: members in the team */
    char won[1];
    char hits;                  /* 7 */
    char unk8[4];
    long l12;                   /* 12 */
    unsigned char b16;          /* 16 */
    char unk17[7];
    short w24;                  /* 24 */
    short w26;                  /* 26 */
    char unk28[12];
    unsigned char order[3];     /* 40: the team order */
    char won_how;               /* 43 */
    short w44;                  /* 44 */
    short w46[3];               /* 46 */
    short w52;                  /* 52 */
    char unk54[6];
    long l60;                   /* 60: the power gauge */
    char unk64[20];
    TASK *floor_task;           /* 84 */
    TASK *side_task;            /* 88 */
    TASK *sub[3];               /* 92: the members' second tasks */
    TASK *tasks[3];             /* 104: the members' tasks */
    char unk116[136];
    MEMBER team[3];             /* 252 */
    char unk348[148];
    short w496;                 /* 496: where the team stands */
    char unk498[6];
} PLAYER;

/* the work of the task that reads a player's pad */
typedef struct {
    unsigned char id;           /* 0: port and team bits */
    char pad1[3];
    unsigned char st[3];        /* 4: each member's state */
    char pad7[3];
    unsigned char last[3];      /* 10: the previous pass's inputs */
    char pad13[3];
    unsigned char cur[3];       /* 16 */
    unsigned char b19;          /* 19: facing */
    short w20;                  /* 20 */
    unsigned char b22;          /* 22 */
    char pad23;
    short w24;                  /* 24 */
    short w26;                  /* 26 */
    unsigned short w28;         /* 28 */
    char buf[2];                /* 30 */
} PADW;


extern PLAYER g_teams[4];

void task_set(void (*func)(TASK *t), TASK *t);
void fighter_systems_frame(OBJ *p);
TASK *member_task_of(long player);
TASK *helper_body_task(long player, char b);
OBJ *rival_of(long player);
OBJ *fighter_of(long player);
void script_state_restart(OBJ *p);
void fighter_turn(OBJ *p);
unsigned char rival_side_of(unsigned long player);
void fighter_let_go(OBJ *p);
void side_mark_set(long port, long n);
void action_end(OBJ *p);
void action_flags_clear(OBJ *p);

OBJ *side_fighter(short id);
long pad_of(long n);
void pad_to_game_unless_fed(long obj);
void cpu_frame(OBJ *p);
extern unsigned long g_debug_bits[];
unsigned short side_flags_of(long id);
void side_flags_set(long id, unsigned short f);
void side_wait_round(TASK *t);
void members_take_asked(PADW *w);
PADW *side_work(short id);
void members_set_states(PADW *w);
void flags_apply(void *buf);
void side_do_change(TASK *t);
void side_do_move_change(TASK *t);
short round_entrance_over(TASK *t);
extern unsigned long g_round_flags;
long team_members_left(char id);
short change_asked(PADW *w);
unsigned char change_direction(OBJ *q);
unsigned char change_is_first(OBJ *q);
void change_member(PADW *w, short r);
TASK *rival_task_of(unsigned long id);
short move_change_asked(PADW *w);
unsigned char move_change_kind(OBJ *q);
unsigned char move_change_direction(OBJ *q);
void tag_member_call(PADW *w, short r);
void tag_member(PADW *w, short r);
unsigned char other_side(long id);
void order_swap(long id, long a, long b);
void order_rotate(long id);
extern short g_screen_limits_x;
extern short g_8C27CA86;
void effects_frame(OBJ *p);
void fighter_frame_begin(OBJ *p);
void fighter_effects_frame(OBJ *p);
unsigned char member_character(long n);
long character_data(short chr);
short actions_in_play(OBJ *p);
PADW *side_work_of(long id);
short actions_idle(OBJ *p);
short motion_is_over(void *x);
short reactions_frame(OBJ *p);
short script_wait_action(OBJ *p);
void fighter_walk_back_in(OBJ *p);
short actions_bench(OBJ *p);
short actions_win_pose(OBJ *p);
short actions_coming_in(OBJ *p);
short actions_waiting(OBJ *p);
short actions_leaving(OBJ *p);
short actions_out(OBJ *p);
extern short g_view_left;
extern short g_view_right;
void commands_clear(OBJ *p);
void gauges_add_frame(OBJ *p);
void debug_follow_stage(OBJ *p);
void boxes_timers_frame(OBJ *p);
void box_timer_frame(OBJ *p);
void box_state_frame(OBJ *p);
void box_state2_frame(OBJ *p);
void guard_break_timer(OBJ *p);
void landing_timer_frame(OBJ *p);
void landing_timer2_frame(OBJ *p);
void fighter_check_facing(OBJ *p);
void motions_seen_clear(void);
extern unsigned char g_sides_playing;
void player_count_win_kind(long side);
void player_count_member(long port, long slot);
short larger_of(short v, long n);
void player_nothing2(OBJ *p);
void life_take_damage(OBJ *p);
void life_regain(OBJ *p);
void red_life_regain(OBJ *p);
void red_life_follow(OBJ *p);
void stun_take_damage(OBJ *p);
void stun_refill(OBJ *p);
void guard_take_damage(OBJ *p);
void guard_refill(OBJ *p);
void player_nothing3(OBJ *p);
void power_gauge_fill(OBJ *p);
unsigned short throw_escape_entered(OBJ *p);
unsigned short hit_command_entered(OBJ *p);
unsigned short recovery_entered(OBJ *p);
unsigned short ground_command_entered(OBJ *p);
unsigned short throw_move_entered(OBJ *p);
short throw_break_allowed(OBJ *p);
unsigned short throw_entered(OBJ *p);
unsigned short special_entered(OBJ *p);
unsigned short quick_command_entered(OBJ *p);
unsigned short dash_entered(OBJ *p);
unsigned short pad_read(long player, long kind);
unsigned short motion_can_link(OBJ *p, long act, long n);
char dash_allowed(OBJ *p);
void fighter_afterimage(OBJ *p, long a, long b, long c, long d, long e);
char normal_allowed(OBJ *p);
char command_normal_allowed(OBJ *p);
char pad_throw_allowed(OBJ *p);
short screen_edge_of(OBJ *p);
char fighter_faces_away(OBJ *p);
char throw_side_ok(OBJ *p, short side);
char roll_allowed(OBJ *p);
char direction_move_allowed(OBJ *p);
unsigned short move_variant(OBJ *p, short act);
void movement_command(long a, long b, short c, short d, OBJ *p);
void fighter_voice_clear(OBJ *p);
unsigned short *character_voice_script(long player, long chr, long n);
short motion_attribute(long player, long chr, long idx);
long member_palette_no(unsigned long player);
void palette_request_clear(void *v, long n);
void parts_clear(void *v, long n);
void anim_clear(void *v);
void movement_clear(OBJ *p);
void fighter_new_round(OBJ *p);
void fighter_codes_clear(OBJ *p);
void script_state_clear(OBJ *p);
void effects_clear(OBJ *p);
void cpu_clear(OBJ *p);
void fighter_voice_reset(OBJ *p);
void fighter_boxes_clear(OBJ *p);
void gauge_timers_clear(OBJ *p);
void shake_clear(void *v);
void afterimage_on(unsigned long player, long a, long b, long c, long d, long e);
TASK *task_parent(TASK *t);
void afterimage_command_check(OBJ *p);
short afterimage_if_asked(OBJ *p);
void pose_boxes_default(OBJ *p);
void dark_screen_end(OBJ *p);
void dark_screen_start(OBJ *p);
void palette_request(void *a, long b, long c);
void pose_boxes_set(short a, short b, short c, short d, OBJ *p);
void effect_place(short chr, long a, long b, OBJ *p);
unsigned char *character_script(long player, unsigned short chr, char b);
unsigned char motion_byte(long player, unsigned short chr, char b, unsigned short act, long n);
short attack_value(unsigned short chr, short r, long n);
char motion_state_flags(long chr, char b, unsigned short act);
void score_add(long port, long n);
void voice_script_start(OBJ *p, unsigned short act);
extern void (*g_fighter_passes[])(TASK *t);
extern void (*g_action_classes[])(TASK *t);
extern short g_8C1296BC[];
extern short g_8C1296C0[];
extern short g_8C1296C6[];
extern short g_8C1296CC[];
extern short g_8C1296D2[];
extern short (*g_direction_moves[])(OBJ *p);
extern short (*g_8C129718[])(OBJ *p);
extern short (*g_8C129758[])(OBJ *p);
void action_start(OBJ *p);

void fighter_pass_systems(TASK *t)
{
    OBJ *p;

    p = t->work;
    fighter_systems_frame(p);
    return;
}

void fighter_stand(OBJ *p)
{
    p->action = 0;
    p->queued_action = 0xFFFF;
    p->new_action = 0;
    action_start(p);
}

/* take the action asked for: its handlers, its flags, the damage it adds */
void action_start(OBJ *p)
{
    TASK *nt = 0;
    OBJ *w = 0;
    FDRAW *draw;
    unsigned short act = 0;
    unsigned char a = 0;
    unsigned char b = 0;
    unsigned char *ptr = 0;
    unsigned long n = 0;
    long unused28;
    long unused24;
    long unused20;
    short unused18;
    unsigned char flags;
    short r;
    OBJ *x = 0;
    unsigned char c;
    long m;

    nt = member_task_of(p->id);
    w = nt->work;
    draw = &p->draw;
    x = rival_of(p->id);
    act = w->new_action;
    if (act >= 288) {
        if (p->w1292 == 0xFFFF) {
            p->w1292 = act;
        }
    }
    ptr = character_script(p->id, w->chr, p->form);
    n = *(unsigned long *)ptr;
    if (act < n) {
        ptr += 4;
        ptr += act * 4;
        a = *ptr++;
        b = *ptr++;
    }
    m = w->fl[0] & 0x1000000;
    task_set(g_fighter_passes[a], nt);
    draw->kind = draw->kind | 63;
    g_action_classes[b](nt);
    if (m) {
        m = w->fl[0] & 0x1000000;
        if (!m) {
            p->fl2[0] &= ~0x200;
        }
    }
    w->last_action = w->action;
    w->action = act;
    w->new_action = 0xFFFF;
    w->queued_action = 0xFFFF;
    w->queued_action2 = 0xFFFF;
    w->fl2[0] |= 32;
    r = motion_byte(w->id, w->chr, w->form, w->action, 1);
    w->g.a52[0][0] += attack_value(w->chr, r, 10);
    x->g.a52[0][0] += attack_value(w->chr, r, 12);
    flags = motion_byte(w->id, w->chr, w->form, w->action, 0);
    w->fl2[1] &= ~0xC00;
    if (flags & 1) {
        w->fl2[1] |= 1024;
    }
    if (flags & 2) {
        w->fl2[1] |= 2048;
    }
    w->g.b68 = (flags >> 5) & 7;
    if (flags & 8) {
        w->fl[1] |= 1;
    } else {
        w->fl[1] &= ~1;
    }
    c = motion_state_flags(w->chr, w->form, w->action);
    switch (c) {
    case 0:
    case 16:
        w->fl[1] &= ~2;
        break;
    case 32:
    case 48:
    case 64:
    case 80:
    case 96:
        w->fl[1] |= 2;
        break;
    }
    w->b1004 = c;
    score_add((w->id & 12) >> 2, attack_value(w->chr, r, 14) * 100);
    voice_script_start(p, act);
}

/* the same for a helper (helper_body_task) */
void helper_action_start(OBJ *p)
{
    TASK *nt = 0;
    OBJ *w = 0;
    FDRAW *draw;
    unsigned short act = 0;
    unsigned char a = 0;
    unsigned char b = 0;
    unsigned char *ptr = 0;
    unsigned long n = 0;
    short r;
    OBJ *x = 0;
    unsigned char flags;
    unsigned char c;

    nt = helper_body_task(p->id, p->helper_slot);
    w = nt->work;
    x = rival_of(p->id);
    draw = &p->draw;
    act = w->new_action;
    ptr = character_script(p->id, w->chr, w->form);
    n = *(unsigned long *)ptr;
    if (act < n) {
        ptr += 4;
        ptr += act * 4;
        a = *ptr++;
        b = *ptr++;
    }
    task_set(g_fighter_passes[a], nt);
    draw->kind = draw->kind | 63;
    g_action_classes[b](nt);
    w->last_action = w->action;
    w->action = act;
    w->new_action = 0xFFFF;
    w->queued_action = 0xFFFF;
    w->queued_action2 = 0xFFFF;
    w->fl2[0] |= 32;
    r = motion_byte(w->id, w->chr, w->form, w->action, 1);
    w->g.a52[0][0] += attack_value(w->chr, r, 10);
    x->g.a52[0][0] += attack_value(w->chr, r, 12);
    flags = motion_byte(w->id, w->chr, w->form, w->action, 0);
    w->fl2[1] &= ~0xC00;
    if (flags & 1) {
        w->fl2[1] |= 1024;
    }
    if (flags & 2) {
        w->fl2[1] |= 2048;
    }
    w->g.b68 = (flags >> 5) & 7;
    if (flags & 8) {
        w->fl[1] |= 1;
    } else {
        w->fl[1] &= ~1;
    }
    c = motion_state_flags(w->chr, w->form, w->action);
    switch (c) {
    case 0:
    case 16:
        w->fl[1] &= ~2;
        break;
    case 32:
    case 48:
    case 64:
    case 80:
    case 96:
        w->fl[1] |= 2;
        break;
    }
    score_add((w->id & 12) >> 2, attack_value(w->chr, r, 14) * 100);
    w->b1004 = c;
    voice_script_start(p, act);
}

/* an action the fighter takes on its own (no handlers): the flags it sets, the damage it adds */
void action_start_own(OBJ *p)
{
    TASK *nt = 0;
    FDRAW *draw;
    unsigned short act = 0;
    unsigned char a = 0;
    unsigned char b = 0;
    unsigned char *ptr = 0;
    unsigned long n = 0;
    short r;
    OBJ *x = 0;
    OBJ *y = 0;
    unsigned char flags;

    act = p->new_action;
    draw = &p->draw;
    y = fighter_of(p->id);
    x = rival_of(p->id);
    ptr = character_script(p->id, p->chr, p->form);
    n = *(unsigned long *)ptr;
    if (act < n) {
        ptr += 4;
        ptr += act * 4;
        a = *ptr++;
        b = *ptr++;
    }
    draw->kind = draw->kind | 63;
    p->l624 &= 1536;
    script_state_restart(p);
    p->last_action = p->action;
    p->action = act;
    p->new_action = 0xFFFF;
    p->queued_action = 0xFFFF;
    p->queued_action2 = 0xFFFF;
    p->fl2[0] |= 32;
    r = motion_byte(p->id, p->chr, p->form, p->action, 1);
    y->g.a52[0][0] += attack_value(p->chr, r, 10);
    x->g.a52[0][0] += attack_value(p->chr, r, 12);
    flags = motion_byte(p->id, p->chr, p->form, p->action, 0);
    p->fl2[1] &= ~0xC00;
    if (flags & 1) {
        p->fl2[1] |= 1024;
    }
    if (flags & 2) {
        p->fl2[1] |= 2048;
    }
    p->g.b68 = (flags >> 5) & 7;
    if (flags & 8) {
        p->fl[1] |= 1;
    } else {
        p->fl[1] &= ~1;
    }
    p->fl[1] |= 2;
    if (p->fl2[2] & 32) {
        p->b1004 = y->b1004;
    }
    p->fl2[2] &= ~32;
    score_add((y->id & 12) >> 2, attack_value(y->chr, r, 14) * 100);
    voice_script_start(p, act);
}

/* the same, for an action with nothing to add */
void action_start_plain(OBJ *p)
{
    TASK *nt = 0;
    FDRAW *draw;
    unsigned short act = 0;
    unsigned char a = 0;
    unsigned char b = 0;
    unsigned char *ptr = 0;
    unsigned long n = 0;
    short r;
    OBJ *x = 0;
    OBJ *y = 0;
    unsigned char flags;

    act = p->new_action;
    draw = &p->draw;
    y = fighter_of(p->id);
    x = rival_of(p->id);
    ptr = character_script(p->id, p->chr, p->form);
    n = *(unsigned long *)ptr;
    if (act < n) {
        ptr += 4;
        ptr += act * 4;
        a = *ptr++;
        b = *ptr++;
    }
    draw->kind = draw->kind | 63;
    p->l624 &= 1536;
    script_state_restart(p);
    p->last_action = p->action;
    p->action = act;
    p->new_action = 0xFFFF;
    p->queued_action = 0xFFFF;
    p->queued_action2 = 0xFFFF;
    p->fl2[0] |= 32;
    p->fl[1] &= ~1;
    p->fl[1] &= ~2;
    p->b1004 = 0;
}

/* the end of an action: the guard and hit states it leaves */
void action_end(OBJ *p)
{
    if (p->fl[0] & 1) {
        fighter_turn(p);
    }
    if (p->fl[2] & 1) {
        switch ((p->l1336 & 0xF0000) >> 16) {
        case 5:
            p->draw.s134 = 2;
            p->draw.s136 = 9;
            p->w1282 = 3;
            break;
        case 8:
            p->draw.s134 = 2;
            p->draw.s136 = 9;
            p->w1282 = 3;
            break;
        case 0:
            p->draw.s134 = 2;
            p->draw.s136 = 6;
            p->w1282 = 3;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        default:
            break;
        }
    }
    switch (p->last_action) {
    case 40:
    case 44:
    case 48:
    case 52:
    case 41:
    case 45:
    case 49:
    case 53:
    case 42:
    case 46:
    case 50:
    case 54:
        if (p->fl[2] & 1024) {
            p->draw.s134 = 0;
            p->draw.s136 = 6;
            p->w1282 = 3;
        }
        break;
    case 77:
        p->draw.s134 = 2;
        p->draw.s136 = 9;
        p->w1282 = 0;
        break;
    default:
        break;
    }
    p->fl[2] = p->fl[2] & 0xFDFFF010;
    p->fl[1] = p->fl[1] & ~0x3FF;
    if (!(p->fl[2] & 0x800000)) {
        p->fl[2] &= 0xFEFFFFFF;
    }
    p->w1278 = 0;
}

void action_flags_clear(OBJ *p)
{
    p->fl[2] = p->fl[2] & 0xFDFFF010;
    p->fl[0] = p->fl[0] & 0x80800001;
    if (!(p->fl[2] & 0x800000)) {
        p->fl[2] &= 0xFEFFFFFF;
    }
}

/* handler 6: back to standing; the member's two hit counts cleared */
void action_class_00_stand(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->w1278 = 0;
    p->w1280 = 0;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    side_mark_set((p->id & 12) >> 2, 0);
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* handler 1 */
void action_class_01(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xA0800002;
    p->fl[0] = p->fl[0] | 0x20000002;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 2 */
void action_class_02(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xC0800000;
    p->fl[0] = p->fl[0] | 0x40000002;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 3 */
void action_class_03(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x84800000;
    p->fl[0] = p->fl[0] | 0x4000000;
    p->w1278 = 60;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 4 */
void action_class_04(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800004;
    p->fl[0] = p->fl[0] | 4;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 5 */
void action_class_05(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->w1278 = 0;
    p->w1280 = 0;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 6 */
void action_class_06(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800010;
    p->fl[0] = p->fl[0] | 16;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 7 */
void action_class_07(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800020;
    p->fl[0] = p->fl[0] | 32;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
    p->b612 = 0;
}

/* handler 8 */
void action_class_08(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xA0B80020;
    p->fl[0] = p->fl[0] | 0x20000020;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
    p->b612 = 0;
}

/* handler 9 */
void action_class_09(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xC0800020;
    p->fl[0] = p->fl[0] | 0x40000020;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
    p->b612 = 0;
}

/* handler 10 */
void action_class_10(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800080;
    p->fl[0] = p->fl[0] | 128;
    effect_place(p->chr, 0, 0, p);
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 11 */
void action_class_11(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xA0800080;
    p->fl[0] = p->fl[0] | 0x20000080;
    effect_place(p->chr, 1, 0, p);
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 12 */
void action_class_12(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xA0800080;
    p->fl[0] = p->fl[0] | 0x40000080;
    effect_place(p->chr, 2, 0, p);
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 13 */
void action_class_13(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800100;
    p->fl[0] = p->fl[0] | 256;
    effect_place(p->chr, 0, 1, p);
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 14 */
void action_class_14(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xA0800100;
    p->fl[0] = p->fl[0] | 0x20000100;
    effect_place(p->chr, 1, 1, p);
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 15 */
void action_class_15(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xC0800000;
    p->fl[0] = p->fl[0] | 0x40000100;
    effect_place(p->chr, 2, 1, p);
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 16 */
void action_class_16(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800200;
    p->fl[0] = p->fl[0] | 512;
    effect_place(p->chr, 0, 2, p);
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 17 */
void action_class_17(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xA0800200;
    p->fl[0] = p->fl[0] | 0x20000200;
    effect_place(p->chr, 1, 2, p);
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 18 */
void action_class_18(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xC0800200;
    p->fl[0] = p->fl[0] | 0x40000200;
    effect_place(p->chr, 2, 2, p);
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 19 */
void action_class_19(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800400;
    p->fl[0] = p->fl[0] | 1024;
    effect_place(p->chr, 0, 3, p);
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 20 */
void action_class_20(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xA0800400;
    p->fl[0] = p->fl[0] | 0x20000400;
    effect_place(p->chr, 1, 3, p);
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 21 */
void action_class_21(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xC0800400;
    p->fl[0] = p->fl[0] | 0x40000400;
    effect_place(p->chr, 2, 3, p);
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 22 */
void action_class_22(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80801000;
    p->fl[0] = p->fl[0] | 4096;
    p->w1280 = 1;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 23 */
void action_class_23(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xA0801000;
    p->fl[0] = p->fl[0] | 0x20001000;
    p->w1280 = 1;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 24 */
void action_class_24(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xC0801000;
    p->fl[0] = p->fl[0] | 0x40001000;
    p->w1280 = 1;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 25 */
void action_class_25(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xA0880000;
    p->fl[0] = p->fl[0] | 0x20080000;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 26 */
void action_class_26(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xA0900000;
    p->fl[0] = p->fl[0] | 0x20100000;
    p->w1276 = 10;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 27 */
void action_class_27(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xA0A00000;
    p->fl[0] = p->fl[0] | 0x20200000;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 28 */
void action_class_28(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xC0C00000;
    p->fl[0] = p->fl[0] | 0x40400000;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 29 */
void action_class_29(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800041;
    p->fl[0] = p->fl[0] | 64;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 95 */
void action_class_95(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800801;
    p->fl[0] |= 2048;
    p->fl[0] |= 0x20000000;
    effect_place(p->chr, 1, 4, p);
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 30 */
void action_class_30(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl[0] |= 1;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 31 */
void action_class_31(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800009;
    p->fl[0] |= 9;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 32 */
void action_class_32(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* handler 33 */
void action_class_33(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* handler 34 */
void action_class_34(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 1536;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* handler 35 */
void action_class_35(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* handler 36 */
void action_class_36(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* handler 37 */
void action_class_37(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* handler 38 */
void action_class_38(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 1536;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* handler 39 */
void action_class_39(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* handler 40 */
void action_class_40(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* handler 41 */
void action_class_41(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* handler 42 */
void action_class_42(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 1536;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* handler 43 */
void action_class_43(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* handler 44 */
void action_class_44(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* handler 45 */
void action_class_45(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* handler 46 */
void action_class_46(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 1536;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* handler 47 */
void action_class_47(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800008;
    p->fl[0] = p->fl[0] | 8;
    p->fl[2] = p->fl[2] | 512;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* handler 48 */
void action_class_48(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x81800001;
    p->fl[0] = p->fl[0] | 0x1000000;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 49 */
void action_class_49(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] | 0x2000000;
    p->fl[0] = p->fl[0] & 0x82800001;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 50 */
void action_class_50(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x91800001;
    p->fl[0] = p->fl[0] | 0x11000000;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 51 */
void action_class_51(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x92800001;
    p->fl[0] = p->fl[0] | 0x12000000;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler: the fighter is out (the next member comes in) */
void action_class_52_out(TASK *t)
{
    unsigned char port;
    TASK *nt;
    void *q;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    p->fl[0] = p->fl[0] | 8192;
    port = (p->id & 12) >> 2;
    nt = g_teams[port].side_task;
    q = nt->work;
    pose_boxes_default(p);
    g_teams[port].w52 = 600;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    p->flips |= 60;
    fighter_let_go(p);
    if (g_teams[(p->id & 12) >> 2].w46[(p->id & 48) >> 4]) {
        p->g.k = 0;
    } else {
        p->g.k = p->g.k / 2;
    }
    script_state_restart(p);
    g_teams[(p->id & 12) >> 2].l12 |= 32;
}

/* handler: the fighter is out for good (the round's last member) */
void action_class_53_out_last(TASK *t)
{
    long port;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    port = (p->id & 12) >> 2;
    g_teams[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 8192;
    p->flips &= 195;
    p->y = 672;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    side_mark_set((p->id & 12) >> 2, 0);
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* handler 54, 58 */
void action_class_54(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80804001;
    p->fl[0] = p->fl[0] | 16384;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler: the fighter is knocked down and out */
void action_class_55_knocked_out(TASK *t)
{
    long port;
    unsigned short a = 0xF300;
    short b = 0;
    short c = 3072;
    unsigned short d = 0xF600;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80804001;
    port = (p->id & 12) >> 2;
    g_teams[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 16384;
    pose_boxes_set(a, b, c, d, p);
    p->flips |= 60;
    p->draw.w144 |= 128;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    fighter_let_go(p);
    p->fl2[0] &= ~0x18000;
    if (!p->b1287) {
        p->fl2[0] |= 0x8000;
    } else if (p->b1287 == 1) {
        p->fl2[0] |= 0x10000;
    }
    p->b1287 = 255;
    g_teams[port].w26++;
    g_teams[(p->id & 12) >> 2].w46[(p->id & 48) >> 4] = 1200;
    p->g.k = 0;
    script_state_restart(p);
}

/* handler: the fighter is out (the next member comes in) */
void action_class_91_out(TASK *t)
{
    unsigned char port;
    TASK *nt;
    void *q;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    p->fl[0] = p->fl[0] | 8192;
    port = (p->id & 12) >> 2;
    nt = g_teams[port].side_task;
    q = nt->work;
    pose_boxes_default(p);
    g_teams[port].w52 = 600;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    p->flips |= 60;
    fighter_let_go(p);
    script_state_restart(p);
    g_teams[(p->id & 12) >> 2].l12 |= 128;
}

/* handler: the fighter is out for good (the round's last member) */
void action_class_92_out_last(TASK *t)
{
    long port;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    port = (p->id & 12) >> 2;
    g_teams[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 8192;
    p->flips &= 195;
    p->y = 672;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    side_mark_set((p->id & 12) >> 2, 0);
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* a handler: knocked down */
void action_class_93_knocked_down(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80804001;
    p->fl[0] = p->fl[0] | 16384;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    p->fl2[0] &= ~0x60000;
    if (!p->b1287) {
        p->fl2[0] |= 0x20000;
    } else if (p->b1287 == 1) {
        p->fl2[0] |= 0x40000;
    }
    p->b1287 = 255;
    script_state_restart(p);
}

/* handler: the fighter is knocked down and out */
void action_class_94_knocked_out(TASK *t)
{
    long port;
    unsigned short a = 0xF300;
    short b = 0;
    short c = 3072;
    unsigned short d = 0xF600;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80804001;
    port = (p->id & 12) >> 2;
    g_teams[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 16384;
    pose_boxes_set(a, b, c, d, p);
    p->flips |= 60;
    p->draw.w144 |= 128;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler: the fighter is out (the next member comes in) */
void action_class_60_out(TASK *t)
{
    unsigned char port;
    TASK *nt;
    void *q;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    p->fl[0] = p->fl[0] | 8192;
    port = (p->id & 12) >> 2;
    nt = g_teams[port].side_task;
    q = nt->work;
    pose_boxes_default(p);
    g_teams[port].w52 = 600;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    p->flips |= 60;
    fighter_let_go(p);
    script_state_restart(p);
    g_teams[(p->id & 12) >> 2].l12 |= 256;
}

/* handler: the fighter is out for good (the round's last member) */
void action_class_61_out_last(TASK *t)
{
    long port;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    port = (p->id & 12) >> 2;
    g_teams[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 8192;
    p->flips &= 195;
    p->y = 672;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    side_mark_set((p->id & 12) >> 2, 0);
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* a handler: knocked down */
void action_class_62_knocked_down(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80804001;
    p->fl[0] = p->fl[0] | 16384;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    p->fl2[0] &= ~0x180000;
    if (!p->b1287) {
        p->fl2[0] |= 0x80000;
    } else if (p->b1287 == 1) {
        p->fl2[0] |= 0x100000;
    }
    p->b1287 = 255;
    palette_request(&p->l652, 1, 0);
    script_state_restart(p);
}

/* handler: the fighter is knocked down and out */
void action_class_63_knocked_out(TASK *t)
{
    long port;
    unsigned short a = 0xF300;
    short b = 0;
    short c = 3072;
    unsigned short d = 0xF600;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80804001;
    port = (p->id & 12) >> 2;
    g_teams[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 16384;
    pose_boxes_set(a, b, c, d, p);
    p->flips |= 60;
    p->draw.w144 |= 128;
    g_teams[port].w52 = 600;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler: the fighter is out (the next member comes in) */
void action_class_64_out(TASK *t)
{
    unsigned char port;
    TASK *nt;
    void *q;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    p->fl[0] = p->fl[0] | 8192;
    port = (p->id & 12) >> 2;
    nt = g_teams[port].side_task;
    q = nt->work;
    pose_boxes_default(p);
    g_teams[port].w52 = 600;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    p->flips |= 60;
    p->draw.s134 = 600;
    p->draw.s136 = 600;
    fighter_let_go(p);
    if (g_teams[(p->id & 12) >> 2].w46[(p->id & 48) >> 4]) {
        p->g.k = 0;
    } else {
        p->g.k = p->g.k / 2;
    }
    script_state_restart(p);
}

/* handler: the fighter is out for good (the round's last member) */
void action_class_65_out_last(TASK *t)
{
    long port;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    port = (p->id & 12) >> 2;
    g_teams[port].w44 = 1200;
    p->fl[0] = p->fl[0] | 8192;
    p->flips &= 195;
    p->y = 672;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->draw.s134 = 4;
    p->draw.s136 = 4;
    fighter_let_go(p);
    script_state_restart(p);
}

/* a handler: knocked down where the fighter stands */
void action_class_66_knocked_down_there(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x8080C001;
    port = (p->id & 12) >> 2;
    p->fl[0] = p->fl[0] | 0xC000;
    p->flips |= 60;
    p->draw.w144 |= 128;
    g_teams[port].w52 = 600;
    p->l624 = 4;
    fighter_let_go(p);
    script_state_restart(p);
}

/* a handler: blown away, the fighter is out */
void action_class_72_blown_away_out(TASK *t)
{
    short a = 3072;
    short b = 0;
    short c = 3072;
    unsigned short d = 0xF0A8;
    unsigned char port;
    TASK *nt;
    void *q;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80812001;
    p->fl[0] = p->fl[0] | 0x12000;
    port = (p->id & 12) >> 2;
    nt = g_teams[port].side_task;
    q = nt->work;
    pose_boxes_set(a, b, c, d, p);
    g_teams[port].w52 = 600;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    g_teams[port].w44 = 1200;
    p->l624 |= 16384;
    p->flips |= 60;
    fighter_let_go(p);
    dark_screen_start(p);
    script_state_restart(p);
}

/* a handler: blown away, out for good */
void action_class_73_blown_away_out_last(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80812001;
    p->fl[0] = p->fl[0] | 0x12000;
    p->flips |= 60;
    p->y = 672;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    port = (p->id & 12) >> 2;
    g_teams[port].w44 = 1200;
    g_teams[(p->id & 12) >> 2].w46[(p->id & 48) >> 4] = 1200;
    p->g.k = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* a handler: thrown */
void action_class_74_thrown(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80844001;
    p->fl[0] = p->fl[0] | 0x44000;
    p->flips |= 60;
    p->draw.w144 |= 128;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    port = (p->id & 12) >> 2;
    g_teams[port].w44 = 1200;
    fighter_let_go(p);
    p->flips |= 60;
    side_mark_set((p->id & 12) >> 2, 0);
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    g_teams[port].w46[(p->id & 48) >> 4] = 0;
    p->g.k = 1200;
    dark_screen_end(p);
    script_state_restart(p);
}

/* a handler: thrown and out */
void action_class_75_thrown_out(TASK *t)
{
    unsigned short a = 0xF300;
    short b = 0;
    short c = 3072;
    unsigned short d = 0xF600;
    unsigned char port;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80844001;
    p->fl[0] = p->fl[0] | 0x44000;
    pose_boxes_set(a, b, c, d, p);
    p->draw.w144 |= 128;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    port = (p->id & 12) >> 2;
    g_teams[port].w44 = 1200;
    p->l624 |= 16384;
    fighter_let_go(p);
    p->flips |= 60;
    p->flips |= 128;
    side_mark_set((p->id & 12) >> 2, 0);
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    g_teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    script_state_restart(p);
}

/* a handler: blown away */
void action_class_76_blown_away(TASK *t)
{
    short a = 3072;
    short b = 0;
    short c = 3072;
    unsigned short d = 0xF0A8;
    unsigned char port;
    TASK *nt;
    void *q;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80812001;
    p->fl[0] = p->fl[0] | 0x12000;
    port = (p->id & 12) >> 2;
    nt = g_teams[port].side_task;
    q = nt->work;
    pose_boxes_set(a, b, c, d, p);
    g_teams[port].w52 = 600;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    p->flips |= 60;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 77 */
void action_class_77(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80812001;
    p->fl[0] = p->fl[0] | 0x12000;
    p->flips &= 195;
    p->y = 672;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    g_teams[(p->id & 12) >> 2].w44 = 1200;
    g_teams[(p->id & 12) >> 2].w46[(p->id & 48) >> 4] = 1200;
    p->g.k = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 78 */
void action_class_78(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80844001;
    p->fl[0] = p->fl[0] | 0x44000;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* a handler: thrown down */
void action_class_79_thrown_down(TASK *t)
{
    unsigned char port;
    unsigned short a = 0xF300;
    short b = 0;
    short c = 3072;
    unsigned short d = 0xF600;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80844001;
    p->fl[0] = p->fl[0] | 0x44000;
    pose_boxes_set(a, b, c, d, p);
    p->flips |= 60;
    p->draw.w144 |= 128;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->l624 |= 16384;
    fighter_let_go(p);
    port = (p->id & 12) >> 2;
    g_teams[port].w46[(p->id & 48) >> 4] = 0;
    p->g.k = 1200;
    script_state_restart(p);
}

/* handler 67 */
void action_class_67(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_flags_clear(p);
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 68 */
void action_class_68(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_flags_clear(p);
    p->l624 = 0;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 71 */
void action_class_71(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_flags_clear(p);
    p->l624 &= 1536;
    p->l624 |= 2048;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* a handler: caught by a grab */
void action_class_80_caught(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    action_end(p);
    action_flags_clear(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl[0] = p->fl[0] | 0x20000;
    p->flips &= 195;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    port = (p->id & 12) >> 2;
    g_teams[port].w44 = 1200;
    g_teams[port].w46[(p->id & 48) >> 4] = 1200;
    p->g.k = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* a handler: caught by a grab while down */
void action_class_81_caught_down(TASK *t)
{
    unsigned char port;
    long unused8;
    long unused4;
    OBJ *p;

    p = t->work;
    action_flags_clear(p);
    p->fl[0] = p->fl[0] | 0x20000;
    p->flips &= 195;
    p->fl2[0] = p->fl2[0] | 0x800000;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    port = (p->id & 12) >> 2;
    g_teams[port].w44 = 1200;
    g_teams[port].w46[(p->id & 48) >> 4] = 1200;
    p->g.k = 0;
    g_teams[port].w24++;
    fighter_let_go(p);
    script_state_restart(p);
}

/* a handler: grabbed */
void action_class_82_grabbed(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    action_end(p);
    action_flags_clear(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl[0] = p->fl[0] | 0x20000;
    p->flips |= 60;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    port = (p->id & 12) >> 2;
    g_teams[port].w44 = 1200;
    fighter_let_go(p);
    script_state_restart(p);
}

/* a handler: grabbed and held */
void action_class_83_grabbed_held(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    action_end(p);
    action_flags_clear(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl[0] = p->fl[0] | 0x20000;
    p->flips &= 195;
    port = (p->id & 12) >> 2;
    g_teams[port].w52 = 600;
    g_teams[port].w44 = 1200;
    g_teams[port].w46[(p->id & 48) >> 4] = 1200;
    p->g.k = 0;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* a handler: grabbed and held while down */
void action_class_84_grabbed_held_down(TASK *t)
{
    unsigned char port;
    long unused8;
    long unused4;
    OBJ *p;

    p = t->work;
    action_flags_clear(p);
    p->fl[0] = p->fl[0] | 0x20000;
    p->flips &= 195;
    p->fl2[0] |= 0x1000000;
    port = (p->id & 12) >> 2;
    g_teams[port].w52 = 600;
    g_teams[port].w44 = 1200;
    g_teams[port].w46[(p->id & 48) >> 4] = 1200;
    p->g.k = 0;
    g_teams[port].w24++;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* a handler: held again */
void action_class_85_held_again(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    action_flags_clear(p);
    p->fl[0] = p->fl[0] | 0x20000;
    p->flips &= 195;
    port = (p->id & 12) >> 2;
    g_teams[port].w52 = 600;
    g_teams[port].w44 = 1200;
    g_teams[port].w46[(p->id & 48) >> 4] = 1200;
    p->g.k = 0;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* a handler that does nothing */
void action_class_86_none(TASK *t)
{
}

/* a handler: let go */
void action_class_87_let_go(TASK *t)
{
    long unused4;
    OBJ *p;

    p = t->work;
    action_end(p);
    action_flags_clear(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl[0] = p->fl[0] | 0x10000;
    p->flips |= 60;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* a handler: grabbed, the fighter stands */
void action_class_88_grabbed_standing(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    action_end(p);
    action_flags_clear(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl[0] = p->fl[0] | 0x20000;
    p->flips &= 195;
    p->y = 672;
    port = (p->id & 12) >> 2;
    g_teams[port].w52 = 600;
    g_teams[port].w44 = 1200;
    g_teams[port].w46[(p->id & 48) >> 4] = 1200;
    p->g.k = 0;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* a handler: thrown far */
void action_class_89_thrown_far(TASK *t)
{
    unsigned char port;
    long unused8;
    long unused4;
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80802001;
    p->fl[0] = p->fl[0] | 0x40000;
    port = (p->id & 12) >> 2;
    g_teams[port].w52 = 600;
    g_teams[port].w46[(p->id & 48) >> 4] = 0;
    p->g.k = 1200;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    p->flips |= 60;
    fighter_let_go(p);
    script_state_restart(p);
}

/* a handler: stunned */
void action_class_90_stunned(TASK *t)
{
    unsigned char port;
    OBJ *p;

    p = t->work;
    action_end(p);
    action_flags_clear(p);
    p->fl[0] = p->fl[0] & 0x80800001;
    p->fl2[0] |= 0x10000000;
    port = (p->id & 12) >> 2;
    g_teams[port].w52 = 600;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* a handler */
void action_class_a(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xA0880000;
    p->fl[0] = p->fl[0] | 0x20880000;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* a handler */
void action_class_b(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xA0900000;
    p->fl[0] = p->fl[0] | 0x20900000;
    p->w1276 = 10;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* a handler */
void action_class_c(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0xA0A00000;
    p->fl[0] = p->fl[0] | 0x20A00000;
    p->l624 &= 1536;
    g_teams[rival_side_of(p->id)].hits = 0;
    fighter_let_go(p);
    script_state_restart(p);
}

/* handler 70 */
void action_class_70(TASK *t)
{
    OBJ *p;

    p = t->work;
    action_end(p);
    p->fl[0] = p->fl[0] & 0x80800000;
    p->w1278 = 0;
    p->w1280 = 0;
    p->l624 &= 1536;
    fighter_let_go(p);
    script_state_restart(p);
}

#ifdef KOFXI_PORT
long dummy_plays(long id);               /* port/src/dummy.c: it stands there, in training */
#endif

/* the fighter's own task: re-reads the pad unless the game is frozen */
void fighter_task(TASK *t)
{
    OBJ *x;
    PADW *pl;
    long unused16;
    long unused12;
    long unused8;
    short *id;
    long obj;

    id = t->work;
    if ((pl = side_work(*id)) != 0 && (x = side_fighter(*id)) != 0 && (x->id & 512)) {
        if (!(g_debug_bits[0] & 0x8000)) {
            switch (pl->st[(x->id & 48) >> 4]) {
            case 0:
            case 2:
            case 3:
            case 4:
            case 10:
            case 11:
            case 12:
            case 13:
                if (!(x->fl2[1] & 0x08000100)) {
#ifdef KOFXI_PORT
                    if (dummy_plays(x->id)) {
                        break;
                    }
#endif
                    cpu_frame(x);
                }
                obj = pad_of(x->id);
                pad_to_game_unless_fed(obj);
                break;
            case 1:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                break;
            }
        }
    }
}

/* moves the pad's one-shot bits on to their held counterparts */
void side_flags_shift(TASK *t)
{
    unsigned short f;
    unsigned char *id;
    long port;

    id = t->work;
    port = (*id & 12) >> 2;
    f = side_flags_of(*id);
    if (f & 16) {
        f &= 0xFFCB;
        side_flags_set(*id, f);
    }
    if (f & 8) {
        f &= 0xFFF7;
        f |= 32;
        side_flags_set(*id, f);
    }
    if (f & 256) {
        f &= 0xFCBF;
        side_flags_set(*id, f);
    }
    if (f & 128) {
        f &= 0xFF7F;
        f |= 512;
        side_flags_set(*id, f);
    }
    if (f & 4096) {
        f &= 0xCBFF;
        side_flags_set(*id, f);
    }
    if (f & 2048) {
        f &= 0xF7FF;
        f |= 8192;
        side_flags_set(*id, f);
    }
    g_teams[port].l12 = 0;
}

/* clears a draw bit on the fighter the player's task holds */
void side_state_draw_bit(TASK *t)
{
    TASK *nt;
    unsigned char *id;
    OBJ *q;

    id = t->work;
    nt = g_teams[*id].floor_task;
    q = nt->work;
    q->draw.w144 = q->draw.w144 & 0xFFDF;
    side_wait_round(t);
}

/* a pass of the pad task: keeps last pass's inputs, then reads anew */
void side_state_play(TASK *t)
{
    long i;
    PADW *w;
    short r;

    w = t->work;
    g_teams[w->id].b16 = 0;
    members_take_asked(w);
    for (i = 0; i < g_teams[w->id].members; i++) {
        w->last[i] = w->cur[i];
        w->cur[i] = 255;
    }
    flags_apply(w->buf);
    side_do_change(t);
    side_do_move_change(t);
    members_set_states(w);
    r = round_entrance_over(t);
}

/* has the round's lead-in finished for this player: everyone on the bench ready,
   or the member on the floor back at rest */
short round_entrance_over(TASK *t)
{
    long i;
    unsigned char st;
    PADW *w;
    TASK *mt;
    OBJ *q;

    w = t->work;
    if (!(g_round_flags & 0x30000)) {
        return 0;
    }
    st = w->st[g_teams[w->id].b3];
    if (g_round_flags & 0x10000) {
        mt = g_teams[w->id].tasks[g_teams[w->id].order[0]];
        q = mt->work;
        if (q->round_flags & 128) {
            for (i = 1; i < g_teams[w->id].members; i++) {
                mt = g_teams[w->id].tasks[g_teams[w->id].order[i]];
                q = mt->work;
                if (!(q->round_flags & 128)) {
                    return 0;
                }
            }
        }
    }
    if (st == 9) {
        mt = g_teams[w->id].tasks[g_teams[w->id].order[0]];
        q = mt->work;
        if (q->round_flags & 128) {
            for (i = 1; i < g_teams[w->id].members; i++) {
                mt = g_teams[w->id].tasks[g_teams[w->id].order[i]];
                q = mt->work;
                if (!(q->round_flags & 128)) {
                    return 0;
                }
            }
        }
        side_wait_round(t);
        return 1;
    }
    if (st == 2) {
        mt = g_teams[w->id].tasks[g_teams[w->id].b3];
        q = mt->work;
        if (q->action == 0 && q->chr == g_teams[w->id].team[g_teams[w->id].b3].chr) {
            side_wait_round(t);
            return 1;
        }
    }
    return 0;
}

/* once every member has been read, hands the result on */
void side_do_change(TASK *t)
{
    long n;
    short r;
    PADW *w;

    w = t->work;
    if ((r = change_asked(w)) < 0) {
        return;
    }
    n = team_members_left(w->id);
    if (n == g_teams[w->id].members) {
        change_member(w, r);
        return;
    }
    return;
}

/* the floor member's pending stance change, or -1 */
short change_asked(PADW *w)
{
    unsigned char a;
    unsigned char b;
    short r;
    unsigned char m;
    TASK *mt;
    OBJ *q;

    m = g_teams[w->id].b3;
    mt = g_teams[w->id].tasks[m];
    q = mt->work;
    r = -1;
    if (mt == 0) {
        return r;
    }
    if (q == 0) {
        return r;
    }
    if (q->fl2[0] & 0x01800000) {
        a = change_direction(q);
        b = change_is_first(q);
        r = a | b;
        q->fl2[0] = q->fl2[0] & 0xFE7FFFFF;
        return r;
    }
    return r;
}

unsigned char change_direction(OBJ *q)
{
    if (q->fl2[0] & 0x800000) {
        return 0;
    }
    return 16;
}

/* is this the first team member with the stance bit set */
unsigned char change_is_first(OBJ *p)
{
    long i;
    long unused12;
    unsigned char m;
    TASK *mt;
    OBJ *q;

    if (p->fl2[0] & 0x800000) {
        for (i = 0; i < g_teams[(p->id & 12) >> 2].members; i++) {
            m = g_teams[(p->id & 12) >> 2].order[i];
            if ((mt = g_teams[(p->id & 12) >> 2].tasks[m]) != 0) {
                q = mt->work;
                if (q->fl2[0] & 0x800000) {
                    switch (i) {
                    case 0:
                        return 1;
                    case 1:
                        return 0;
                    }
                    break;
                }
            }
        }
    }
    return 1;
}

/* swaps the member on the floor for the one the stance change asks for */
void change_member(PADW *w, short r)
{
    long unused52;
    short d;
    short unused48;
    short unused46;
    unsigned char cur;
    unsigned char nxt;
    unsigned char lo;
    unsigned char hi;
    TASK *ct;
    TASK *ct2;
    OBJ *a;
    OBJ *qc;
    TASK *nt;
    TASK *nt2;
    OBJ *b;
    OBJ *qn;
    TASK *ot;
    short *x;

    hi = (r & 240) >> 4;
    lo = r & 15;
    cur = g_teams[w->id].b3;
    nxt = g_teams[w->id].order[lo];
    ct = g_teams[w->id].sub[cur];
    a = ct->work;
    ct2 = g_teams[w->id].tasks[cur];
    qc = ct2->work;
    nt = g_teams[w->id].sub[nxt];
    b = nt->work;
    nt2 = g_teams[w->id].tasks[nxt];
    qn = nt2->work;
    if (nt == 0) {
        return;
    }
    if (nt2 == 0) {
        return;
    }
    w->last[nxt] = 7;
    qn->queued_action = g_8C1296BC[hi];
    qn->draw.w144 = qn->draw.w144 | 32;
    qn->draw.w144 &= 0xFFDF;
    qn->draw.w144 = qn->draw.w144 & 0xFF7F;
    qn->draw.b73 = 0;
    qn->draw.b75 = 0;
    qn->draw.b89 = 0;
    qn->draw.b91 = 0;
    ot = rival_task_of(qn->id);
    x = ot->work;
    w->b19 = qc->flips;
    w->w20 = *x;
    d = -1248;
    if (w->b19 & 2) {
        d = -d;
    }
    qn->x = w->w20 + d;
    qn->y = 672;
    qn->frac_x = 0;
    qn->frac_y = 0;
    w->b19 = w->b19 ^ 2;
    qn->flips = w->b19;
    if (w->b22 & 2) {
        w->last[nxt] = 6;
        qn->queued_action = w->w28;
        if (!(qc->flips & 2)) {
            w->w24 = -w->w24;
        }
        if (!(qc->flips & 1)) {
            w->w26 = -w->w26;
        }
        qn->x = qc->x + w->w24;
        qn->y = qc->y + w->w26;
        qn->frac_x = 0;
        qn->frac_y = 0;
    }
}

/* the same for the floor member's other pending change */
void side_do_move_change(TASK *t)
{
    long n;
    short r;
    PADW *w;

    w = t->work;
    if ((r = move_change_asked(w)) < 0) {
        return;
    }
    if ((n = team_members_left(w->id)) > 0) {
        if (n == g_teams[w->id].members) {
            tag_member(w, r);
            return;
        }
        tag_member_call(w, r);
        return;
    }
    return;
}

/* the floor member's pending move, or -1; notes its kind in the player state */
short move_change_asked(PADW *w)
{
    unsigned char m;
    unsigned char a;
    unsigned char b;
    short r;
    TASK *mt;
    OBJ *q;

    m = g_teams[w->id].b3;
    mt = g_teams[w->id].tasks[m];
    q = mt->work;
    r = -1;
    if (mt == 0) {
        return r;
    }
    if (q == 0) {
        return r;
    }
    if (q->fl2[0] & 0x7F8000) {
        g_teams[w->id].b16 = 1;
        if (q->fl2[0] & 0x150000) {
            g_teams[w->id].b16 = 2;
        }
        if (q->fl2[0] & 0x600000) {
            g_teams[w->id].b16 = 3;
        }
        a = move_change_kind(q);
        b = move_change_direction(q);
        r = a | b;
        q->fl2[0] = q->fl2[0] & 0xFF807FFF;
        return r;
    }
    return r;
}

unsigned char move_change_kind(OBJ *q)
{
    if (q->fl2[0] & 0x18000) {
        return 0;
    }
    if (q->fl2[0] & 0x60000) {
        return 16;
    }
    if (q->fl2[0] & 0x180000) {
        return 32;
    }
    return 48;
}

unsigned char move_change_direction(OBJ *q)
{
    if (q->fl2[0] & 0x2A8000) {
        return 0;
    }
    return 1;
}

void tag_member_call(PADW *w, short r)
{
    tag_member(w, r);
}

/* tags the floor member out and the next one in */
void tag_member(PADW *w, short r)
{
    long unused96;
    short d;
    short unused92;
    unsigned char cur;
    unsigned char nxt;
    unsigned char lo;
    unsigned char hi;
    TASK *tn1;
    TASK *tn2;
    OBJ *bn;
    OBJ *qn;
    TASK *tc1;
    TASK *tc2;
    OBJ *ac;
    OBJ *qc;
    TASK *ot;
    short *x;
    short tA[4] = {64, 83, 72, 76};
    long tB[4] = {3, 10, 12, 3};
    long tC[4] = {4, 11, 13, 9};
    PLAYER *pa;
    PLAYER *pb;

    pa = &g_teams[w->id];
    pb = &g_teams[other_side(w->id)];
    hi = (r & 240) >> 4;
    lo = (r & 15) + 1;
    cur = g_teams[w->id].b3;
    nxt = g_teams[w->id].order[lo];
    tc1 = g_teams[w->id].sub[cur];
    ac = tc1->work;
    tc2 = g_teams[w->id].tasks[cur];
    qc = tc2->work;
    tn1 = g_teams[w->id].sub[nxt];
    bn = tn1->work;
    tn2 = g_teams[w->id].tasks[nxt];
    qn = tn2->work;
    ot = rival_task_of(qn->id);
    x = ot->work;
    if (tc1 == 0) {
        return;
    }
    if (tc2 == 0) {
        return;
    }
    if (tn1 == 0) {
        return;
    }
    if (tn2 == 0) {
        return;
    }
    w->last[cur] = tC[hi];
    qc->draw.w144 = qc->draw.w144 | 32;
    qc->draw.b73 = 0;
    qc->draw.b75 = 0;
    qc->draw.b89 = 0;
    qc->draw.b91 = 0;
    w->last[nxt] = tB[hi];
    qn->queued_action = tA[hi];
    qn->draw.w144 = qn->draw.w144 & 0xFFDF;
    qn->draw.w144 = qn->draw.w144 & 0xFF7F;
    qn->draw.b73 = 0;
    qn->draw.b75 = 0;
    qn->draw.b89 = 0;
    qn->draw.b91 = 0;
    w->b19 = qc->flips;
    tn1 = g_teams[w->id].sub[nxt];
    switch (hi) {
    case 0:
    case 2:
        w->w20 = pa->w496;
        d = 820;
        if (w->b19 & 2) {
            d = -d;
        }
        qn->x = w->w20 + d;
        qn->flips = w->b19;
        break;
    case 1:
        w->w20 = pb->w496;
        d = 820;
        if (w->b19 & 2) {
            d = -d;
        }
        qn->x = w->w20 + d;
        qn->flips = w->b19;
        break;
    case 3:
        d = 820;
        qn->flips = w->b19 & 253;
        if (qc->x < pb->w496) {
            w->w20 = g_screen_limits_x;
            qn->x = w->w20 - d;
            qn->flips |= 2;
        } else {
            w->w20 = g_8C27CA86;
            qn->x = w->w20 + d;
        }
        break;
    default:
        w->w20 = pa->w496;
        d = 820;
        if (w->b19 & 2) {
            d = -d;
        }
        qn->x = w->w20 + d;
        qn->flips = w->b19;
        break;
    }
    qn->y = 672;
    qn->frac_x = 0;
    qn->frac_y = 0;
    g_teams[w->id].floor_task = tn2;
    g_teams[w->id].b3 = nxt;
    g_teams[w->id].w52 = 600;
    if (hi == 3) {
        order_rotate(w->id);
    } else {
        order_swap(w->id, 0, lo);
    }
}

/* swaps two places in the team order */
void order_swap(long id, long a, long b)
{
    long x;
    long y;

    x = g_teams[id].order[a];
    y = g_teams[id].order[b];
    g_teams[id].order[a] = y;
    g_teams[id].order[b] = x;
    g_teams[id].team[x].place = b;
    g_teams[id].team[y].place = a;
}

/* rotates the team order: the first member goes to the back */
void order_rotate(long id)
{
    long unused12;
    long i;
    long unused4;
    long m;

    m = g_teams[id].order[0];
    for (i = 1; i < 3; i++) {
        g_teams[id].order[i - 1] = g_teams[id].order[i];
    }
    g_teams[id].order[2] = m;
    for (i = 0; i < 3; i++) {
        m = g_teams[id].order[i];
        g_teams[id].team[m].place = i;
    }
}

void player_nothing1(TASK *t)
{
    return;
}

void fighter_effects_frame(OBJ *p)
{
    effects_frame(p);
    return;
}

/* notes in the player state which way the fighter came in */
void fighter_note_entrance(OBJ *p)
{
    long unused0;

    switch (p->b1004) {
    case 0:
    case 16:
    case 32:
    case 48:
        g_teams[(p->id & 12) >> 2].won_how = 0;
        break;
    case 64:
        g_teams[(p->id & 12) >> 2].won_how = 1;
        break;
    case 80:
        g_teams[(p->id & 12) >> 2].won_how = 2;
        break;
    case 96:
        g_teams[(p->id & 12) >> 2].won_how = 3;
        break;
    }
}

/* a fighter task pass: takes up a pending character change, then the next action */
void fighter_next_action(TASK *t)
{
    long port;
    short act;
    OBJ *a;
    OBJ *q;
    TASK *nt;
    unsigned short pad;

    a = t->work;
    port = (a->id & 12) >> 2;
    nt = member_task_of(a->id);
    q = nt->work;
    if (q->fl2[0] & 0x08000000) {
        if (q->action == 0) {
            q->l228 = q->l224;
            q->chr = member_character(q->l228);
            q->l156 = character_data(q->chr);
            q->fl2[0] &= 0xF7FFFFFF;
            q->new_action = q->w232;
            action_start(q);
        }
    }
    fighter_frame_begin(q);
    g_teams[port].w496 = q->x;
    if ((act = actions_in_play(q)) != -1) {
        pad = side_flags_of(q->id);
        if (pad & 8224) {
            q->queued_action2 = act;
        } else {
            q->new_action = act;
            action_start(q);
        }
    }
    fighter_effects_frame(q);
    return;
}

/* a fighter task pass while the team is being tagged */
void member_state_tagging(TASK *t)
{
    long port;
    long unused44;
    short act;
    long unused36;
    long unused32;
    PADW *pw;
    OBJ *a;
    OBJ *q;
    OBJ *fl;
    char go;
    long unused8;
    TASK *nt;
    TASK *tt;

    go = 1;
    a = t->work;
    nt = member_task_of(a->id);
    q = nt->work;
    pw = side_work_of(q->id);
    port = (a->id & 12) >> 2;
    tt = g_teams[port].floor_task;
    fl = tt->work;
    fighter_frame_begin(q);
    if (q->action == 81) {
        q->asked_state = 8;
    } else if (q->action == 159 || (q->fl2[0] & 0x10000000)) {
        if (fl == q) {
            q->asked_state = 2;
            q->new_action = 0;
            action_start(q);
            q->fl2[0] &= 0xEFFFFFFF;
            pw->b22 &= 252;
            go = 0;
        } else {
            q->fl2[0] &= 0xEFFFFFFF;
            q->asked_state = 8;
            go = 0;
        }
    } else if (q->action == 0) {
        if (fl == q) {
            q->asked_state = 2;
            pw->b22 &= 252;
        } else {
            q->fl2[0] &= 0xEFFFFFFF;
            q->asked_state = 8;
            go = 0;
        }
    } else if (q->action == 5) {
        if (fl == q) {
            q->asked_state = 2;
            pw->b22 &= 252;
        } else {
            q->fl2[0] &= 0xEFFFFFFF;
            q->asked_state = 8;
            go = 0;
        }
    } else if (q->fl[2] & 1) {
        q->asked_state = 2;
        pw->b22 &= 252;
    } else if (q->fl[2] & 512) {
        q->asked_state = 2;
        pw->b22 &= 252;
    }
    if (go) {
        if ((act = actions_idle(q)) != -1) {
            q->new_action = act;
            action_start(q);
        }
    }
    fighter_effects_frame(q);
    return;
}

/* a fighter task pass in a round: the move asked for, a special, then a queued action */
void member_state_play(TASK *t)
{
    long port;
    long unused36;
    short act;
    long unused28;
    long unused24;
    long unused20;
    OBJ *a;
    OBJ *q;
    long unused8;
    TASK *nt;
    char go;

    go = 1;
    a = t->work;
    nt = member_task_of(a->id);
    q = nt->work;
    port = (a->id & 12) >> 2;
    fighter_frame_begin(q);
    if (q->action == 80 && motion_is_over(q->x616) > 0) {
        q->asked_state = 6;
        q->new_action = 149;
        action_start(q);
        go = 0;
    }
    if (go) {
        if ((act = reactions_frame(q)) != -1) {
            q->new_action = act;
            action_start(q);
            go = 0;
        }
    }
    if (go) {
        if ((act = script_wait_action(q)) != -1) {
            q->new_action = act;
            action_start(q);
            go = 0;
        }
    }
    if (go) {
        if (q->queued_action != 0xFFFF) {
            q->new_action = q->queued_action;
            action_start(q);
            go = 0;
        }
    }
    fighter_effects_frame(q);
    return;
}

/* the same pass for a fighter that falls back on its idle choice */
void member_state_idle_play(TASK *t)
{
    long port;
    long unused36;
    short act;
    long unused28;
    long unused24;
    long unused20;
    OBJ *a;
    OBJ *q;
    long unused8;
    TASK *nt;
    char go;

    go = 1;
    a = t->work;
    nt = member_task_of(a->id);
    q = nt->work;
    port = (a->id & 12) >> 2;
    fighter_frame_begin(q);
    if ((act = reactions_frame(q)) != -1) {
        q->new_action = act;
        action_start(q);
        go = 0;
    }
    if (go) {
        if ((act = script_wait_action(q)) != -1) {
            q->new_action = act;
            action_start(q);
            go = 0;
        }
    }
    if (go) {
        if (q->queued_action != 0xFFFF) {
            q->new_action = q->queued_action;
            action_start(q);
            go = 0;
        }
    }
    if (go) {
        fighter_walk_back_in(q);
    }
    fighter_effects_frame(q);
}

/* a fighter task pass while it gets back up */
void member_state_getting_up(TASK *t)
{
    long unused36;
    short act;
    long unused28;
    long unused24;
    long unused20;
    OBJ *a;
    OBJ *q;
    long unused8;
    TASK *nt;
    char go;

    go = 1;
    a = t->work;
    nt = member_task_of(a->id);
    q = nt->work;
    fighter_frame_begin(q);
    if (q->action == 65) {
        if (motion_is_over(q->x616) > 0) {
            q->asked_state = 2;
        }
    } else if (q->action == 69) {
        if (motion_is_over(q->x616) > 0) {
            q->asked_state = 2;
        }
    } else if (q->action == 77) {
        if (motion_is_over(q->x616) > 0) {
            q->asked_state = 2;
        }
    } else if (q->action == 0) {
        q->asked_state = 2;
    } else if (q->action == 5) {
        q->asked_state = 2;
    } else if (q->fl[2] & 512) {
        q->asked_state = 2;
    }
    if ((act = actions_bench(q)) != -1) {
        q->new_action = act;
        action_start(q);
    }
    fighter_effects_frame(q);
}

/* a pass for a fighter on the bench */
void member_state_bench(TASK *t)
{
    short act;
    OBJ *a;
    OBJ *q;
    char go;

    go = 1;
    a = t->work;
    q = fighter_of(a->id);
    fighter_frame_begin(q);
    if ((act = actions_win_pose(q)) != -1) {
        q->new_action = act;
        action_start(q);
    }
    fighter_walk_back_in(q);
    fighter_effects_frame(q);
}

/* a pass for a fighter coming in on a tag */
void member_state_coming_in(TASK *t)
{
    short act;
    OBJ *a;
    OBJ *q;
    char unused3;

    a = t->work;
    q = fighter_of(a->id);
    fighter_frame_begin(q);
    if (q->action == 84) {
        if (motion_is_over(q->x616)) {
            q->flips &= 195;
            q->asked_state = 2;
        }
    } else if (q->action == 0) {
        q->flips &= 195;
        q->asked_state = 2;
    } else if (q->action == 5) {
        q->flips &= 195;
        q->asked_state = 2;
    } else if (q->fl[2] & 512) {
        q->flips &= 195;
        q->asked_state = 2;
    } else if (q->fl[1] & 2) {
        q->flips &= 195;
        q->asked_state = 2;
    }
    if ((act = actions_coming_in(q)) != -1) {
        q->new_action = act;
        action_start(q);
    }
    fighter_effects_frame(q);
}

/* a pass for a fighter waiting to come in */
void member_state_waiting(TASK *t)
{
    short act;
    OBJ *a;
    OBJ *q;

    a = t->work;
    q = fighter_of(a->id);
    fighter_frame_begin(q);
    if ((act = actions_waiting(q)) != -1) {
        q->new_action = act;
        action_start(q);
    }
    fighter_walk_back_in(q);
    fighter_effects_frame(q);
}

/* a pass for a fighter leaving on a tag */
void member_state_leaving(TASK *t)
{
    short act;
    OBJ *a;
    OBJ *q;
    char unused3;

    a = t->work;
    q = fighter_of(a->id);
    fighter_frame_begin(q);
    if (q->action == 73) {
        if (motion_is_over(q->x616)) {
            q->asked_state = 2;
        }
    } else if (q->action == 0) {
        q->asked_state = 2;
    } else if (q->action == 5) {
        q->asked_state = 2;
    } else if (q->fl[2] & 512) {
        q->asked_state = 2;
    }
    if ((act = actions_leaving(q)) != -1) {
        q->new_action = act;
        action_start(q);
    }
    fighter_effects_frame(q);
}

/* a pass for a fighter out of the round */
void member_state_out(TASK *t)
{
    short act;
    OBJ *a;
    OBJ *q;

    a = t->work;
    q = fighter_of(a->id);
    fighter_frame_begin(q);
    if ((act = actions_out(q)) != -1) {
        q->new_action = act;
        action_start(q);
    }
    fighter_walk_back_in(q);
    fighter_effects_frame(q);
}

/* a fighter that drifts off the screen's edge walks back in */
void fighter_walk_back_in(OBJ *p)
{
    short *pos;
    short lo;
    short hi;

    lo = g_view_left - 128;
    hi = g_view_right + 128;
    pos = &p->x;
    p->flips |= 48;
    if (*pos < lo) {
        p->asked_state = 5;
        p->new_action = 87;
        action_start(p);
        return;
    }
    if (*pos > hi) {
        p->asked_state = 5;
        p->new_action = 87;
        action_start(p);
        return;
    }
}

/* a pass for a fighter in its win pose: kept on the screen */
void member_state_win_pose(TASK *t)
{
    short act;
    OBJ *a;
    OBJ *q;
    char go;

    go = 1;
    a = t->work;
    q = fighter_of(a->id);
    fighter_frame_begin(q);
    q->draw.w144 |= 32;
    commands_clear(q);
    q->l624 |= 4;
    if (q->x < g_view_left) {
        q->x = g_view_left - 320;
    } else if (q->x > g_view_right) {
        q->x = g_view_right + 320;
    }
    if (q->fl2[0] & 0x08000000) {
        q->l228 = q->l224;
        q->chr = member_character(q->l228);
        q->l156 = character_data(q->chr);
        q->fl2[0] &= 0xF7FFFFFF;
        q->new_action = q->w232;
        action_start(q);
        go = 0;
    }
    if (go) {
        if ((act = reactions_frame(q)) != -1) {
            q->new_action = act;
            action_start(q);
            go = 0;
        }
    }
    if (go) {
        if ((act = script_wait_action(q)) != -1) {
            q->new_action = act;
            action_start(q);
            go = 0;
        }
    }
    if (go) {
        if (q->queued_action != 0xFFFF) {
            q->new_action = q->queued_action;
            action_start(q);
            go = 0;
        }
    }
    fighter_effects_frame(q);
}

/* a pass for a fighter in its lose pose */
void member_state_lose_pose(TASK *t)
{
    short unused14;
    OBJ *a;
    OBJ *q;
    char go;

    go = 1;
    a = t->work;
    q = fighter_of(a->id);
    fighter_frame_begin(q);
    q->draw.w144 |= 32;
    commands_clear(q);
    q->l624 |= 4;
    q->flips |= 60;
    if (q->x < g_view_left) {
        q->x = g_view_left - 320;
    } else if (q->x > g_view_right) {
        q->x = g_view_right + 320;
    }
    if (q->queued_action != 0xFFFF) {
        q->new_action = q->queued_action;
        action_start(q);
    }
    fighter_effects_frame(q);
}

/* runs a fighter's per-frame systems */
void fighter_systems_frame(OBJ *p)
{
    if (p->id & 768) {
        gauges_add_frame(p);
    }
    debug_follow_stage(p);
    boxes_timers_frame(p);
    box_timer_frame(p);
    box_state_frame(p);
    box_state2_frame(p);
}

/* the start of a fighter pass: clears last frame's flags, reads its input */
void fighter_frame_begin(OBJ *p)
{
    p->fl2[0] &= 0xBFFFFFFF;
    if (p->fl2[0] & 32) {
        p->fl2[0] |= 0x40000000;
    }
    p->fl2[0] &= 0x7FFFFFFF;
    p->fl2[0] &= ~32;
    p->fl2[0] &= ~64;
    p->fl2[0] &= ~128;
    p->fl2[1] &= 0xFBFFFFFF;
    p->w660 = p->w658;
    p->fl[2] &= 0xFF7BFFFF;
    if (0) {
    }
    if (0) {
    }
    if (0) {
    }
    guard_break_timer(p);
    landing_timer_frame(p);
    landing_timer2_frame(p);
    p->fl2[1] = p->fl2[1] | 256;
    if (!(g_round_flags & 0x10100)) {
        if (g_round_flags & 4) {
            p->fl2[1] = p->fl2[1] & ~256;
        }
    }
    p->fl2[1] &= 0xF7FFFFFF;
    if (p->fl2[0] & 0x08000000) {
        p->fl2[1] |= 0x08000000;
    }
    fighter_check_facing(p);
    flags_apply(&p->x1156[0]);
    motions_seen_clear();
    if (!(p->l624 & 0xDB600)) {
        p->w1282--;
    }
    if (p->w1282 <= 0) {
        p->w1282 = 0;
    }
}

/* holds the fighter's input while a pad timer runs down */
void fighter_input_hold(OBJ *p)
{
    unsigned long port;

    p->fl2[1] = p->fl2[1] | 16384;
    if (p->fl2[1] & 0x08000100) {
        return;
    }
    if (g_debug_bits[1] & 1024) {
        return;
    }
    port = (p->id & 12) >> 2;
    if (g_debug_bits[0] & 16384) {
        g_teams[port].w44 = 0;
    }
    if (g_teams[port].w44) {
        g_teams[port].w44--;
        return;
    }
    p->fl2[1] = p->fl2[1] & ~16384;
}

/* counts down a repeat timer and reloads it */
void fighter_repeat_timer(OBJ *p)
{
    RPT *s;

    if (p->fl2[1] & 16384) {
        return;
    }
    s = &p->g;
    if (s->n) {
        s->n--;
        return;
    }
    s->n = s->reload;
    s->a52[0][2] = 1;
}

/* holds the bench timer for the member that comes in next */
void bench_timer_hold(OBJ *p)
{
    long port;
    long slot;

    p->fl2[1] = p->fl2[1] | 0x8000;
    if (p->fl2[1] & 0x08000100) {
        return;
    }
    port = (p->id & 12) >> 2;
    slot = (p->id & 48) >> 4;
    if (g_teams[port].order[1] == slot) {
        if (g_teams[port].team[slot].life == -1) {
            g_teams[port].w46[slot] = 1200;
        } else if (g_teams[port].members == 1) {
            g_teams[port].w46[slot] = 1200;
        }
    }
    p->fl2[1] = p->fl2[1] & 0xFFFF7FFF;
}

/* the tag-in gauge: runs down on the floor member, builds up on the bench */
void bench_gauge_frame(OBJ *p)
{
    unsigned long port;
    long slot;
    RPT *r;

    if (p->fl2[1] & 0x8000) {
        return;
    }
    port = (p->id & 12) >> 2;
    slot = (p->id & 48) >> 4;
    r = &p->g;
    if (g_teams[port].order[0] == slot) {
        if (r->k != 0) {
            r->k--;
            if (r->k == 0) {
                g_teams[port].w46[slot] = 1200;
            }
            if (r->k < 0) {
                r->k = 0;
            }
        }
    } else if (g_teams[port].team[slot].life == -1) {
        r->k = 0;
        g_teams[port].w46[slot] = 1200;
    } else if (g_teams[port].w46[slot] != 1200) {
        r->k++;
        if (r->k > 2400) {
            r->k = 2400;
        }
    }
}

/* the next member's tag-in: waits on the bench timer */
void bench_next_in(OBJ *p)
{
    long port;
    unsigned char m;
    TASK *t1;
    TASK *t2;
    OBJ *q1;
    OBJ *q2;
    RPT *r;

    p->fl2[1] = p->fl2[1] | 0x10000;
    port = (p->id & 12) >> 2;
    t1 = g_teams[port].tasks[g_teams[port].b3];
    if (t1 == 0) {
        return;
    }
    m = g_teams[port].order[1];
    t2 = g_teams[port].tasks[m];
    if (t2 == 0) {
        return;
    }
    q1 = t1->work;
    if (q1 == p) {
        return;
    }
    q2 = t2->work;
    r = &q2->g;
    if (p->fl2[1] & 0x08000100) {
        return;
    }
    if (g_round_flags & 0x10100) {
        return;
    }
    if (q2->round_flags & 128) {
        return;
    }
    if (!(q2->fl[0] & 0x8000)) {
        return;
    }
    if (g_teams[port].w52) {
        g_teams[port].w52--;
        return;
    }
    p->fl2[1] = p->fl2[1] & 0xFFFEFFFF;
}

void landing_timer_frame(OBJ *p)
{
    if (p->w1278 > 0) {
        p->w1278--;
    }
    if (p->w1278 <= 0) {
        p->w1278 = 0;
    }
}

void landing_timer2_frame(OBJ *p)
{
    if (p->w1280 > 0) {
        p->w1280--;
    }
    if (p->w1280 <= 0) {
        p->w1280 = 0;
    }
}

#ifdef KOFXI_PORT                       /* port/src/training.c. The sides are of who is hit */
int training_no_stun(long side);
int training_no_death(long side);
void training_fighter(long side, long member, long action);
void training_damage(long side, long damage);
void training_stun(long side, long stun);
#endif

/* a fighter's gauges after the frame: health, then the rest */
void gauges_frame(OBJ *p)
{
#ifdef KOFXI_PORT
    training_fighter((p->id & 12) >> 2, (p->id & 48) >> 4, p->queued_action);
#endif
    player_nothing2(p);
    life_take_damage(p);
    life_regain(p);
    red_life_regain(p);
    red_life_follow(p);
    stun_take_damage(p);
    stun_refill(p);
    guard_take_damage(p);
    guard_refill(p);
    player_nothing3(p);
    power_gauge_fill(p);
}

/* takes the frame's damage off the member's health; at zero, the member is out */
void life_take_damage(OBJ *p)
{
    short dmg;
    long port;
    long slot;
    long m;
    PLAYER *pl;
    MEMBER *mb;

    if (p->round_flags & 128) {
        return;
    }
    port = (p->id & 12) >> 2;
    slot = (p->id & 48) >> 4;
    pl = &g_teams[port];
    mb = &pl->team[slot];
    m = pl->b3;
    dmg = p->g.a2;
    p->g.a2 = 0;
    if (g_round_flags & 0x10100) {
        return;
    }
    if (dmg != 0) {
#ifdef KOFXI_PORT
        training_damage(port, -dmg);
#endif
        mb->life += dmg;
        if (dmg > 0 && mb->life >= mb->red_life) {
            mb->life = mb->red_life;
        }
        if (mb->life > 112) {
            mb->life = 112;
        }
        if (mb->life < 0) {
#ifdef KOFXI_PORT
            if (training_no_death(port)) {
                mb->life = 0;
                return;
            }
#endif
            if (p->g.b69) {
                mb->life = 0;
                return;
            }
            mb->life = -1;
            p->round_flags |= 128;
            p->g.a52[0][0] += 112;
            if ((g_sides_playing & 3) != 3) {
                player_count_win_kind(other_side(port));
                player_count_member(port, slot);
            }
        }
        if (p->round_flags & 128) {
            p->g.a70 -= 32;
            p->g.a72 = larger_of(p->g.a72, 4);
        }
    }
}

void player_nothing2(OBJ *p)
{
    return;
}

/* health regenerates on the bench */
void life_regain(OBJ *p)
{
    short rg;
    long port;
    long slot;
    long m;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    if (g_round_flags & 0x10100) {
        return;
    }
    if (p->round_flags & 128) {
        return;
    }
    port = (p->id & 12) >> 2;
    slot = (p->id & 48) >> 4;
    pl = &g_teams[port];
    mb = &pl->team[slot];
    s = &p->g;
    m = pl->b3;
    if (m != slot) {
        if (p->fl2[1] & 0x10000) {
            return;
        }
        if (mb->red_life == mb->life) {
            pl->w52 = 600;
            return;
        }
        rg = s->a8;
        s->a4--;
        if (s->a4 < 0) {
            s->a4 = s->a6;
            mb->life += rg;
            if (mb->life > mb->red_life) {
                mb->life = mb->red_life;
            }
        }
    }
}

/* the recoverable part of the health bar follows the damage */
void red_life_follow(OBJ *p)
{
    short g;
    long port;
    long slot;
    long m;
    PLAYER *pl;
    MEMBER *mb;
    long unused0;

    port = (p->id & 12) >> 2;
    slot = (p->id & 48) >> 4;
    pl = &g_teams[port];
    mb = &pl->team[slot];
    m = pl->b3;
    g = p->g.a10;
    p->g.a10 = 0;
    if (mb->life < 0) {
        mb->red_life = -1;
        return;
    }
    if (p->round_flags & 128) {
        mb->red_life = mb->life;
        return;
    }
    if (g_round_flags & 0x10100) {
        mb->red_life = mb->life;
        return;
    }
    if (m == slot && g) {
        mb->red_life += g;
        if (mb->red_life <= mb->life) {
            mb->red_life = mb->life;
        }
        if (mb->red_life > 112) {
            mb->red_life = 112;
        }
        if (mb->red_life < 0) {
            mb->red_life = -1;
            return;
        }
    }
}

/* the recoverable bar grows back on the bench */
void red_life_regain(OBJ *p)
{
    long port;
    long slot;
    short rg;
    MEMBER *mb;
    RPT *s;

    if (p->round_flags & 128) {
        return;
    }
    if (g_round_flags & 0x10100) {
        return;
    }
    port = (p->id & 12) >> 2;
    slot = (p->id & 48) >> 4;
    mb = &g_teams[port].team[slot];
    s = &p->g;
    rg = s->a16;
    s->a12--;
    if (s->a12 < 0) {
        s->a12 = s->a14;
        mb->red_life += rg;
        if (mb->red_life <= mb->life) {
            mb->red_life = mb->life;
        }
        if (mb->red_life > 112) {
            mb->red_life = 112;
        }
        if (mb->red_life < 0) {
            mb->red_life = -1;
        }
    }
}

/* the guard-break timer */
void guard_break_timer(OBJ *p)
{
    long unused20;
    long port;
    long slot;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    port = (p->id & 12) >> 2;
    slot = (p->id & 48) >> 4;
    pl = &g_teams[port];
    mb = &pl->team[slot];
    s = &p->g;
    if (p->round_flags & 128) {
        return;
    }
    if (g_round_flags & 0x10100) {
        return;
    }
    p->fl2[1] |= 512;
    if (s->a20) {
        s->a20--;
    }
    if (p->round_flags & 192) {
        return;
    }
    if (s->a20 == 0) {
        p->fl2[1] &= ~512;
    }
}

/* takes the frame's stun damage; at zero the fighter is dizzy */
void stun_take_damage(OBJ *p)
{
    short v;
    long port;
    long slot;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    port = (p->id & 12) >> 2;
    slot = (p->id & 48) >> 4;
    pl = &g_teams[port];
    mb = &pl->team[slot];
    s = &p->g;
    v = p->g.a22;
    p->g.a22 = 0;
#ifdef KOFXI_PORT
    if (v && !(p->round_flags & 128) && !(g_round_flags & 0x10100) && !(p->fl2[1] & 512)) {
        training_stun(port, -v);
    }
    if (training_no_stun(port)) {           /* SNK's switch for this, PIYO MUTEKI, is not looked at anywhere */
        mb->stun = 112;
        return;
    }
#endif
    if (p->round_flags & 128) {
        return;
    }
    if (g_round_flags & 0x10100) {
        return;
    }
    if (v != 0) {
        if (p->fl2[1] & 512) {
            return;
        }
        mb->stun += v;
        if (mb->stun < 0) {
            mb->stun = 0;
            p->round_flags |= 64;
            g_teams[(p->id & 12) >> 2].l12 |= 64;
        }
    }
}

/* the stun gauge fills back up */
void stun_refill(OBJ *p)
{
    short v;
    long port;
    long slot;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    port = (p->id & 12) >> 2;
    slot = (p->id & 48) >> 4;
    pl = &g_teams[port];
    mb = &pl->team[slot];
    s = &p->g;
    if (p->round_flags & 128) {
        return;
    }
    if (g_round_flags & 0x10100) {
        return;
    }
    v = s->a28;
    if (mb->stun < 112) {
        s->a24--;
        if (s->a24 < 0) {
            s->a24 = s->a26;
            mb->stun += v;
            if (mb->stun > 112) {
                mb->stun = 112;
            }
        }
    }
}

/* takes the frame's guard damage; at zero the guard breaks */
void guard_take_damage(OBJ *p)
{
    short v;
    long port;
    long slot;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    port = (p->id & 12) >> 2;
    slot = (p->id & 48) >> 4;
    pl = &g_teams[port];
    mb = &pl->team[slot];
    s = &p->g;
    v = s->a30;
    s->a30 = 0;
    if (v) {
        if (g_round_flags & 0x10100) {
            return;
        }
        if (!(p->fl[2] & 512)) {
            return;
        }
        if (p->round_flags & 160) {
            return;
        }
        mb->guard += v;
        if (mb->guard < 0) {
            mb->guard = 0;
            p->round_flags |= 32;
        }
    }
}

/* the guard gauge fills back up */
void guard_refill(OBJ *p)
{
    short v;
    long port;
    long slot;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    port = (p->id & 12) >> 2;
    slot = (p->id & 48) >> 4;
    pl = &g_teams[port];
    mb = &pl->team[slot];
    s = &p->g;
    if (p->round_flags & 128) {
        return;
    }
    if (g_round_flags & 0x10100) {
        return;
    }
    if (mb->guard < 112) {
        v = s->a36;
        s->a32--;
        if (s->a32 < 0) {
            s->a32 = s->a34;
            mb->guard += v;
            if (mb->guard > 112) {
                mb->guard = 112;
            }
        }
    }
}

void player_nothing3(OBJ *p)
{
}

/* the power gauge fills by itself, at half speed past one stock */
void power_gauge_fill(OBJ *p)
{
    short v;
    long port;
    long slot;
    long m;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    port = (p->id & 12) >> 2;
    slot = (p->id & 48) >> 4;
    pl = &g_teams[port];
    mb = &pl->team[slot];
    s = &p->g;
    m = pl->b3;
    if (p->round_flags & 128) {
        return;
    }
    if (!(g_round_flags & 4)) {
        return;
    }
    if (g_round_flags & 0x10100) {
        return;
    }
    if (m != slot) {
        return;
    }
    if (pl->l60 >= 112) {
        v = s->a44 / 2;
    } else {
        v = s->a44;
    }
    if (pl->l60 < 224) {
        s->a40--;
        if (s->a40 < 0) {
            s->a40 = s->a42;
            pl->l60 += v;
            if (pl->l60 > 224) {
                pl->l60 = 224;
            }
        }
    }
}

/* hands over the action queued in queued_action, or -1 */
short take_queued_action(OBJ *p)
{
    short a;

    if (!(p->fl[2] & 0x08000000)) {
        if (p->queued_action != 0xFFFF) {
            a = p->queued_action;
            p->queued_action = 0xFFFF;
            return a;
        }
    }
    return -1;
}

/* hands over the action queued in queued_action2, or -1 */
short take_queued_action2(OBJ *p)
{
    short a;

    if (!(p->fl[2] & 0x08000000)) {
        if (p->queued_action2 != 0xFFFF) {
            a = p->queued_action2;
            p->queued_action2 = 0xFFFF;
            return a;
        }
    }
    return -1;
}

/* the action throw_escape_entered picks, or -1 while the fighter is frozen */
short take_throw_escape(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = throw_escape_entered(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

/* the action hit_command_entered picks, or -1 while the fighter is frozen */
short take_hit_command(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = hit_command_entered(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

/* the action recovery_entered picks, or -1 while the fighter is frozen */
short take_recovery_command(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = recovery_entered(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

/* a throw taken out of a grab, or -1 */
short take_throw_break(OBJ *p)
{
    short r;
    short a;
    PADW *pw;

    pw = side_work_of(p->id);
    if ((r = throw_break_allowed(p)) != 0) {
        return -1;
    }
    if ((pw->b22 & 1) && (pw->b22 & 2)) {
        p->asked_state = 6;
        return -1;
    }
    if (motion_is_over(p->x616) == 0) {
        return -1;
    }
    p->asked_state = 6;
    a = 148;
    return a;
}

/* may the grab be broken now: 0 yes, -1 no */
short throw_break_allowed(OBJ *p)
{
    PADW *pw;

    pw = side_work_of(p->id);
    if (p->action == 78) {
        return 0;
    }
    if ((pw->b22 & 1) && (pw->b22 & 2)) {
        return 0;
    }
    return -1;
}

short take_ground_command(OBJ *p)
{
    long unused4;
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = ground_command_entered(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

short take_throw_move(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = throw_move_entered(p)) == 0xFFFF) {
        return -1;
    }
    p->asked_state = 2;
    p->b1405 = 0;
    return a;
}

short take_throw(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = throw_entered(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

short take_special_move(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if (p->fl[2] & 1) {
        return -1;
    }
    if ((a = special_entered(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

short take_quick_command(OBJ *p)
{
    unsigned short a;

    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if ((a = quick_command_entered(p)) == 0xFFFF) {
        return -1;
    }
    return a;
}

/* a turn-around, or the dash the pad asks for */
short take_dash(OBJ *p)
{
    unsigned short a;
    unsigned short pad;
    unsigned short pad2;
    long face;
    long obj;

    pad = 0;
    face = 0;
    if (!(p->fl2[1] & 0x08000100) && (a = dash_entered(p)) != 0xFFFF) {
        return a;
    }
    if (p->fl2[1] & 0x08000100) {
        pad = 0;
    } else {
        obj = pad_of(p->id);
        pad = pad_read(obj, 1);
    }
    if (dash_allowed(p)) {
        return -1;
    }
    if (p->fl[0] & 0x100000) {
        if (p->w1276 >= 0) {
            p->w1276--;
        }
        if (p->w1276 < 0) {
            obj = pad_of(p->id);
            pad2 = pad_read(obj, 4);
            if (!(pad2 & 1)) {
                face = 2;
            }
            if ((p->flips ^ face) & 2) {
                if (!(pad & 4)) {
                    if (motion_can_link(p, 31, 0)) {
                        return 31;
                    }
                }
            } else {
                if (!(pad & 8)) {
                    if (motion_can_link(p, 31, 0)) {
                        return 31;
                    }
                }
            }
        }
    }
    return -1;
}

/* is the fighter free to move: 0, or -1 */
char dash_allowed(OBJ *p)
{
    if (p->fl[1] & 3) {
        return -1;
    }
    if (p->fl[2] & 0x08000400) {
        return -1;
    }
    return 0;
}

short afterimage_if_asked(OBJ *p)
{
    if (!(p->fl2[0] & 2)) {
        return 0;
    }
    fighter_afterimage(p, 2, 2, 15, 5, 0);
    return 0;
}

/* a normal attack: which one depends on the strength held and the stance */
short take_normal(OBJ *p)
{
    char c;
    short act;
    long lv;
    unsigned short pad;
    long obj;

    pad = 0;
    if (!(p->fl2[1] & 0x08000100)) {
        obj = pad_of(p->id);
        pad = pad_read(obj, 1);
    }
    if (p->fl[2] & 1) {
        return -1;
    }
    if ((c = normal_allowed(p)) != 0) {
        return -1;
    }
    if (motion_is_over(p->x616) == 0) {
        return -1;
    }
    lv = 0;
    if (p->fl[0] & 0x20000000) {
        lv = 1;
    }
    if (p->fl[0] & 0x40000000) {
        lv = 2;
    }
    p->b612++;
    p->fl2[1] |= 0x40000;
    afterimage_command_check(p);
    if (p->fl[0] & 0x380000) {
        act = g_8C1296CC[lv];
        if (pad & 1) {
            act = g_8C1296D2[lv];
        }
        p->fl2[0] |= 2;
        afterimage_if_asked(p);
        p->fl2[0] &= ~2;
        return act;
    }
    act = g_8C1296C0[lv];
    if (pad & 1) {
        if (p->fl2[0] & 2) {
            act = g_8C1296D2[lv];
            afterimage_if_asked(p);
        }
        p->fl2[0] &= ~2;
        return act;
    }
    act = g_8C1296C6[lv];
    if (p->fl2[0] & 2) {
        act = g_8C1296CC[lv];
        afterimage_if_asked(p);
    }
    p->fl2[0] &= ~2;
    return act;
}

/* may a normal attack start now: 0, or -1 */
char normal_allowed(OBJ *p)
{
    if (p->fl[1] & 3) {
        return -1;
    }
    if (p->fl[2] & 0x08000400) {
        return -1;
    }
    if (p->fl[0] & 2112) {
        return -1;
    }
    if (p->fl[0] & 32) {
        return 0;
    }
    return -1;
}

/* a command normal: the strength comes from the direction held, toward or away */
short take_command_normal(OBJ *p)
{
    char c;
    short act;
    long lv;
    unsigned short pad;
    long obj;
    short unused2;
    unsigned char held;
    unsigned char face;

    act = -1;
    pad = 0;
    obj = pad_of(p->id);
    if (!(p->fl2[1] & 0x08000100)) {
        obj = pad_of(p->id);
        pad = pad_read(obj, 1);
    }
    if (p->fl[2] & 1) {
        return -1;
    }
    if ((c = command_normal_allowed(p)) != 0) {
        return -1;
    }
    if (!pad) {
        p->fl2[1] &= 0xFFFBFFFF;
    }
    if (!(p->fl2[1] & 0x40000)) {
        if (p->b612 < 2) {
            if (pad & 1) {
                p->fl[0] &= 0x9FFFFFFF;
                lv = 0;
                face = 0;
                held = 0;
                if (p->flips & 2) {
                    face = 1;
                }
                if (pad_read(obj, 4)) {
                    held = 1;
                }
                if (face ^ held) {
                    if (pad == 5) {
                        p->fl[0] |= 0x40000000;
                        lv = 2;
                    } else if (pad == 9) {
                        p->fl[0] |= 0x20000000;
                        lv = 1;
                    }
                } else {
                    if (pad == 5) {
                        p->fl[0] |= 0x20000000;
                        lv = 1;
                    } else if (pad == 9) {
                        p->fl[0] |= 0x40000000;
                        lv = 2;
                    }
                }
                p->b612++;
                p->fl2[1] |= 0x40000;
                afterimage_command_check(p);
                if (p->fl[0] & 128) {
                    act = g_8C1296C0[lv];
                } else if (p->fl[0] & 256) {
                    act = g_8C1296C6[lv];
                } else if (p->fl[0] & 512) {
                    act = g_8C1296CC[lv];
                    fighter_afterimage(p, 0, 2, 15, 5, 0);
                } else if (p->fl[0] & 1024) {
                    act = g_8C1296D2[lv];
                    fighter_afterimage(p, 0, 2, 15, 5, 0);
                }
            }
        }
    }
    return act;
}

/* may a command normal start now: 0, or -1 */
char command_normal_allowed(OBJ *p)
{
    if (!(p->b1188 & 64)) {
        return -1;
    }
    if (p->fl[1] & 3) {
        return -1;
    }
    if (p->fl[2] & 0x08000400) {
        return -1;
    }
    if (p->fl[0] & 2112) {
        return -1;
    }
    if (p->fl[0] & 1920) {
        return 0;
    }
    return -1;
}

/* a throw: forward or back on the pad, toward the opponent's side */
short take_pad_throw(OBJ *p)
{
    char c;
    short side;
    char c2;
    short *pos;
    short fwd;
    short back;
    short tmp;
    long obj;
    short unused2;
    short pad;

    fwd = 5;
    back = 9;
    pad = 0;
    if (!(p->fl2[1] & 0x08000100)) {
        obj = pad_of(p->id);
        pad = pad_read(obj, 1);
    }
    if (p->fl2[1] & 0x08000100) {
        return -1;
    }
    if (p->fl[2] & 1) {
        return -1;
    }
    if ((c = pad_throw_allowed(p)) != 0) {
        return -1;
    }
    if ((side = screen_edge_of(p)) == 0) {
        return -1;
    }
    pos = &p->x;
    if (pos[1] > 608) {
        return -1;
    }
    if (!(p->flips & 2)) {
        tmp = fwd;
        fwd = back;
        back = tmp;
    }
    if (side == -1) {
        tmp = fwd;
        fwd = back;
        back = tmp;
    }
    if (fighter_faces_away(p)) {
        tmp = fwd;
        fwd = back;
        back = tmp;
    }
    if (pad != fwd) {
        return -1;
    }
    if ((c2 = throw_side_ok(p, side)) != 0) {
        p->flips = p->flips ^ 2;
    }
    return 36;
}

/* is the throw toward the opponent: 0, or -1 */
char throw_side_ok(OBJ *p, short side)
{
    if (side == -1) {
        if (p->flips & 2) {
            return 0;
        }
        return -1;
    }
    if (p->flips & 2) {
        return -1;
    }
    return 0;
}

/* may a throw start now: 0, or -1 */
char pad_throw_allowed(OBJ *p)
{
    long unused0;

    if (p->fl[0] & 2112) {
        return -1;
    }
    if (p->fl[1] & 3) {
        return -1;
    }
    if (p->fl[2] & 0x08000400) {
        return -1;
    }
    if (p->b1188 & 128) {
        return 0;
    }
    return -1;
}

/* a roll, forward or back */
short take_roll(OBJ *p)
{
    long unused0;

    if (roll_allowed(p) < 0) {
        return -1;
    }
    if (!fighter_faces_away(p)) {
        return -1;
    }
    if (p->fl[0] & 8) {
        if (motion_can_link(p, 38, 0)) {
            return 38;
        }
        return -1;
    }
    if (motion_can_link(p, 37, 0)) {
        return 37;
    }
    return -1;
}

/* may a roll start now: 0, or -1 */
char roll_allowed(OBJ *p)
{
    if (p->fl[0] & 0x1F787FE1) {
        return -1;
    }
    if (p->fl[1] & 3) {
        return -1;
    }
    if (p->fl[2] & 0x08000400) {
        return -1;
    }
    return 0;
}

/* a move off the direction pressed this frame: walk, jump, crouch... */
short take_direction_move(OBJ *p)
{
    unsigned short dir;
    char c;
    short act;
    short unused16;
    unsigned short held;
    unsigned short pad;
    long obj;
    long face;
    short (**tbl)(OBJ *p);

    held = 0;
    pad = 0;
    face = 0;
    act = p->action;
    if (!(p->fl2[1] & 0x08000100)) {
        obj = pad_of(p->id);
        pad = pad_read(obj, 1);
        held = pad_read(obj, 4);
    }
    if (p->fl[2] & 1) {
        return -1;
    }
    if ((c = direction_move_allowed(p)) == -1) {
        return -1;
    }
    dir = (unsigned char)pad;
    if (p->fl[0] & 0x380000) {
        if (!(held & 1)) {
            face = 2;
        }
        if ((p->flips ^ face) & 2) {
            tbl = g_8C129758;
        } else {
            tbl = g_8C129718;
        }
    } else {
        tbl = g_direction_moves;
    }
    act = tbl[dir](p);
    if ((p->fl[0] & 8) && !(pad & 2)) {
        act = 6;
    }
    if (move_variant(p, act)) {
        return act;
    }
    return -1;
}

/* may the fighter act on the pad now: 0, or -1 */
char direction_move_allowed(OBJ *p)
{
    if (p->fl[1] & 3) {
        return -1;
    }
    if (p->fl[2] & 0x08000400) {
        return -1;
    }
    return 0;
}

/* no direction: stand */
short direction_none(OBJ *p)
{
    if (p->fl[0] & 8160) {
        return -1;
    }
    if (p->fl[0] & 0x380001) {
        return -1;
    }
    if (p->fl[0] & 0x04000000) {
        return -1;
    }
    if (motion_can_link(p, 0, 0)) {
        return 0;
    }
    return -1;
}

/* forward */
short direction_forward(OBJ *p)
{
    if (p->fl[0] & 1) {
        return -1;
    }
    if (p->w1278) {
        return -1;
    }
    if (motion_can_link(p, 4, 0)) {
        return 4;
    }
    return -1;
}

/* forward, not while crouching */
short direction_forward_standing(OBJ *p)
{
    if (p->fl[0] & 0x380000) {
        return -1;
    }
    if (p->fl[2] & 512) {
        return -1;
    }
    if (p->fl[0] & 1) {
        return -1;
    }
    if (p->w1278) {
        return -1;
    }
    if (motion_can_link(p, 4, 0)) {
        return 4;
    }
    return -1;
}

/* forward from a crouch */
short direction_forward_crouching(OBJ *p)
{
    if (p->fl[2] & 512) {
        return -1;
    }
    if (p->fl[0] & 1) {
        return -1;
    }
    if (p->w1278) {
        return -1;
    }
    if (motion_can_link(p, 4, 0)) {
        return 4;
    }
    return -1;
}

/* back */
short direction_back(OBJ *p)
{
    if (p->fl[0] & 0x380000) {
        return -1;
    }
    if (p->w1278) {
        return -1;
    }
    if (motion_can_link(p, 1, 0)) {
        return 1;
    }
    return -1;
}

/* down */
short direction_down(OBJ *p)
{
    if (p->fl[0] & 0x380000) {
        return -1;
    }
    if (p->fl[2] & 512) {
        return -1;
    }
    if (p->w1278) {
        return -1;
    }
    if (motion_can_link(p, 2, 0)) {
        return 2;
    }
    return -1;
}

/* up: a jump straight up */
short direction_up(OBJ *p)
{
    if (p->fl[0] & 4064) {
        return -1;
    }
    if (p->fl[0] & 0x380000) {
        return -1;
    }
    if (p->fl[1] & 8192) {
        return -1;
    }
    if (p->w1280) {
        return -1;
    }
    if (p->w1278) {
        return -1;
    }
    if (motion_can_link(p, 8, 0)) {
        return 8;
    }
    return -1;
}

/* up-forward: a jump forward */
short direction_up_forward(OBJ *p)
{
    if (p->fl[0] & 4064) {
        return -1;
    }
    if (p->fl[1] & 8192) {
        return -1;
    }
    if (p->w1280) {
        return -1;
    }
    if (p->w1278) {
        return -1;
    }
    if (motion_can_link(p, 9, 0)) {
        return 9;
    }
    return -1;
}

/* up-back: a jump back */
short direction_up_back(OBJ *p)
{
    if (p->fl[0] & 4064) {
        return -1;
    }
    if (p->fl[1] & 8192) {
        return -1;
    }
    if (p->w1280) {
        return -1;
    }
    if (p->w1278) {
        return -1;
    }
    if (motion_can_link(p, 10, 0)) {
        return 10;
    }
    return -1;
}

/* a direction that does nothing */
short action_none(OBJ *p)
{
    return -1;
}

/* sets the two hit boxes of a pose */
void pose_boxes_set(short a, short b, short c, short d, OBJ *p)
{
    movement_command(1, 3, a, b, p);
    movement_command(2, 4, c, d, p);
    return;
}

void pose_boxes_default(OBJ *p)
{
    short a;
    short b;
    short c;
    unsigned short d;

    a = 4096;
    b = 0;
    c = 3072;
    d = 0xF092;
    pose_boxes_set(a, b, c, d, p);
    return;
}

/* plays the voice the fighter queued, then counts its timer down */
void fighter_voice_frame(OBJ *p)
{
    long unused4;
    volatile long t;

    switch (p->voice) {
    case 1:
        palette_request(&p->l652, 2, 24);
        break;
    case 2:
        palette_request(&p->l652, 2, 25);
        break;
    case 3:
        palette_request(&p->l652, 2, 26);
        break;
    case 4:
        palette_request(&p->l652, 2, 27);
        break;
    case 5:
        palette_request(&p->l652, 2, 29);
        break;
    case 6:
        palette_request(&p->l652, 2, 28);
        break;
    case 7:
        palette_request(&p->l652, 2, 34);
        break;
    case 8:
        palette_request(&p->l652, 2, 35);
        break;
    case 9:
        palette_request(&p->l652, 2, 36);
        break;
    case 10:
        palette_request(&p->l652, 2, 37);
        break;
    case 11:
        palette_request(&p->l652, 2, 38);
        break;
    case 12:
        palette_request(&p->l652, 2, 39);
        break;
    case 0:
        palette_request(&p->l652, 2, 0);
        break;
    default:
        break;
    }
    t = p->voice_timer;
    if (p->voice_timer) {
        p->voice_timer--;
    } else {
        fighter_voice_clear(p);
    }
}

void fighter_voice_reset(OBJ *p)
{
    p->voice = 0;
    p->w1274 = 0;
    p->voice_timer = 0;
}

void fighter_voice_clear(OBJ *p)
{
    p->voice = 0;
    p->voice_timer = 0;
}

/* queues a voice for a while */
void fighter_voice_queue(OBJ *p, short v, short n)
{
    p->voice = v;
    p->voice_timer = n;
}

/* starts an action's voice script */
void voice_script_start(OBJ *p, unsigned short act)
{
    long n;
    unsigned short *tb;
    unsigned short off;

    tb = character_voice_script(p->id, p->chr, (unsigned char)p->form);
    p->voice_script = 0;
    p->doing = 0;
    if (tb) {
        n = tb[0];
        if (act < n) {
            off = tb[act + 1];
            p->voice_script = (unsigned char *)tb + off;
            p->doing = *p->voice_script;
        }
    } else {
        p->voice_script = 0;
        p->doing = 0;
    }
    p->fl2[0] |= 128;
}

/* steps the voice script on a frame that asks for it */
void voice_script_frame(OBJ *p)
{
    long unused8;
    long unused4;
    long unused0;

    if ((p->b641 & 8) && (p->l624 & 32)) {
        if (p->voice_script) {
            p->voice_script++;
            p->doing = *p->voice_script;
        } else {
            p->doing = 0;
        }
        p->fl2[0] |= 128;
    }
}

/* loads a member's gauge rates from the character's table */
void gauge_rates_load(long player, unsigned short chr, OBJ *p, char c)
{
    long unused12;
    long unused8;
    long unused4;
    RPT *r;

    r = &p->g;
    r->a0 = 300;
    r->a2 = 0;
    r->a10 = 0;
    r->a22 = 0;
    r->a30 = 0;
    r->a52[0][0] = 0;
    r->a52[0][1] = 0;
    r->a52[0][2] = 0;
    r->a52[1][0] = 0;
    r->a52[1][1] = 0;
    r->a52[1][2] = 0;
    r->a18 = 5;
    r->a6 = motion_attribute(player, chr, 10);
    r->a8 = motion_attribute(player, chr, 11);
    r->a26 = motion_attribute(player, chr, 6);
    r->a28 = motion_attribute(player, chr, 7);
    r->a34 = motion_attribute(player, chr, 3);
    r->a36 = motion_attribute(player, chr, 4);
    r->a42 = motion_attribute(player, chr, 8);
    r->a44 = motion_attribute(player, chr, 9);
    r->b64 = motion_attribute(player, chr, 0);
    r->b65 = motion_attribute(player, chr, 1);
    r->b66 = motion_attribute(player, chr, 5);
    r->b67 = motion_attribute(player, chr, 2);
    r->k = 0;
    r->reload = 60;
    r->b69 = 0;
    r->a14 = 1;
    r->a16 = -1;
}

/* clears a fighter's gauge timers */
void gauge_timers_clear(OBJ *p)
{
    long i;
    long j;

    p->g.a0 = 0;
    p->g.a2 = 0;
    p->g.a4 = 0;
    p->g.a6 = 0;
    p->g.a8 = 0;
    p->g.a10 = 0;
    p->g.a12 = 0;
    p->g.a14 = 0;
    p->g.a16 = 0;
    p->g.a18 = 0;
    p->g.a20 = 0;
    p->g.a22 = 0;
    p->g.a24 = 0;
    p->g.a26 = 0;
    p->g.a28 = 0;
    p->g.a30 = 0;
    p->g.a32 = 0;
    p->g.a34 = 0;
    p->g.a36 = 0;
    p->g.a38 = 0;
    p->g.a40 = 0;
    p->g.a42 = 0;
    p->g.a44 = 0;
    p->g.k = 0;
    p->g.n = 0;
    p->g.reload = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            p->g.a52[i][j] = 0;
        }
    }
    p->g.b64 = 0;
    p->g.b65 = 0;
    p->g.b66 = 0;
    p->g.b67 = 0;
    p->g.b68 = 0;
    p->g.b69 = 0;
    p->g.a70 = 0;
    p->g.a72 = 0;
}

/* sets a fighter up for a player and character */
void fighter_init(unsigned long player, unsigned short chr, OBJ *p)
{
    long i;

    p->id = player;
    p->chr = chr;
    p->action = 0;
    p->new_action = 0xFFFF;
    p->queued_action = 0xFFFF;
    p->queued_action2 = 0xFFFF;
    p->asked_state = 255;
    p->form = 0;
    p->w1506 = 0;
    for (i = 0; i < 3; i++) {
        p->fl[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        p->fl2[i] = 0;
    }
    p->round_flags = 0;
    commands_clear(p);
    palette_request_clear(&p->l652, member_palette_no(p->id));
    parts_clear(p->x668, 3);
    anim_clear(p->x616);
    movement_clear(p);
    fighter_new_round(p);
    fighter_codes_clear(p);
    script_state_clear(p);
    effects_clear(p);
    cpu_clear(p);
    fighter_voice_reset(p);
    fighter_boxes_clear(p);
    gauge_timers_clear(p);
    shake_clear(&p->x1528[0]);
}

/* turns the fighter's afterimage on, unless it may not have one */
void fighter_afterimage(OBJ *p, long a, long b, long c, long d, long e)
{
    if (!(p->fl2[0] & 0x20000000)) {
        afterimage_on(p->id, a, b, c, d, e);
        p->fl2[0] |= 512;
    }
}

TASK *task_parent(TASK *t)
{
    return t->t28;
}

/* the work of the task a task belongs to */
void *task_parent_work(TASK *t)
{
    TASK *o;

    o = task_parent(t);
    return o->work;
}

/* the data */

void script_fighter_frame(TASK *t);
void reaction_script_start(TASK *t);
void fighter_pass_reaction(TASK *t);
void fighter_pass_nothing(TASK *t);

/* what the fighter task does on a pass, by the pass kind */
void (*g_fighter_passes[6])(TASK *t) = {
    script_fighter_frame, script_fighter_frame, fighter_pass_reaction,
    fighter_pass_nothing, fighter_pass_systems, 0,
};

/* the handlers for the action asked for, by its class */
void (*g_action_classes[96])(TASK *t) = {
    action_class_00_stand, action_class_01, action_class_02,
    action_class_03, action_class_04, action_class_05,
    action_class_06, action_class_07, action_class_08,
    action_class_09, action_class_10, action_class_11,
    action_class_12, action_class_13, action_class_14,
    action_class_15, action_class_16, action_class_17,
    action_class_18, action_class_19, action_class_20,
    action_class_21, action_class_22, action_class_23,
    action_class_24, action_class_25, action_class_26,
    action_class_27, action_class_28, action_class_29,
    action_class_30, action_class_31, action_class_32,
    action_class_33, action_class_34, action_class_35,
    action_class_36, action_class_37, action_class_38,
    action_class_39, action_class_40, action_class_41,
    action_class_42, action_class_43, action_class_44,
    action_class_45, action_class_46, action_class_47,
    action_class_48, action_class_49, action_class_50,
    action_class_51, action_class_52_out, action_class_53_out_last,
    action_class_54, action_class_55_knocked_out, action_class_52_out,
    action_class_53_out_last, action_class_54, action_class_55_knocked_out,
    action_class_60_out, action_class_61_out_last, action_class_62_knocked_down,
    action_class_63_knocked_out, action_class_64_out, action_class_65_out_last,
    action_class_66_knocked_down_there, action_class_67, action_class_68,
    reaction_script_start, action_class_70, action_class_71,
    action_class_72_blown_away_out, action_class_73_blown_away_out_last, action_class_74_thrown,
    action_class_75_thrown_out, action_class_76_blown_away, action_class_77,
    action_class_78, action_class_79_thrown_down, action_class_80_caught,
    action_class_81_caught_down, action_class_82_grabbed, action_class_83_grabbed_held,
    action_class_84_grabbed_held_down, action_class_85_held_again, action_class_86_none,
    action_class_87_let_go, action_class_88_grabbed_standing, action_class_89_thrown_far,
    action_class_90_stunned, action_class_91_out, action_class_92_out_last,
    action_class_93_knocked_down, action_class_94_knocked_out, action_class_95,
};

/* used by the stage code: positions for the members coming in */
long g_round_places[2][6] = {
    0x260, 0x2b0, 0x210, 0x3a0, 0x350, 0x3f0,
    0x260, 0x2b0, 0x210, 0x3a0, 0x350, 0x3f0,
};

/* hit reactions by strength (change_member) and the normals, by strength */
short g_8C1296BC[2] = {79, 79};
short g_8C1296C0[3] = {11, 12, 13};
short g_8C1296C6[3] = {14, 15, 16};
short g_8C1296CC[3] = {17, 18, 19};
short g_8C1296D2[3] = {20, 21, 22};

/* the move for the direction pressed (take_direction_move), standing, crouching toward and away */
short (*g_direction_moves[16])(OBJ *p) = {
    direction_none, direction_up, direction_forward, action_none,
    direction_down, direction_up_back, direction_forward_crouching, action_none,
    direction_back, direction_up_forward, direction_forward_standing, action_none,
    action_none, action_none, action_none, action_none,
};
short (*g_8C129718[16])(OBJ *p) = {
    action_none, action_none, action_none, action_none,
    action_none, action_none, action_none, action_none,
    action_none, direction_up_forward, action_none, action_none,
    action_none, action_none, action_none, action_none,
};
short (*g_8C129758[16])(OBJ *p) = {
    action_none, action_none, action_none, action_none,
    action_none, direction_up_back, action_none, action_none,
    action_none, action_none, action_none, action_none,
    action_none, action_none, action_none, action_none,
};
