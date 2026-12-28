/* team.c - the players' slots seen from a fighter's id: whose side it is on, its tasks and
 * work areas and the state of its team; the tests for changing members and actions; and what a
 * hit takes (life, stun, guard) and gives (the two gauges).
 */
#include "game/kofxi.h"
#include "game/lib.h"

float njRandom(void);         /* 0 to 1 */

typedef struct {
    int unk[4];
    void *work;
} TASK;

/* a member of a team, as far as this file reads it (32 bytes) */
typedef struct {
    char b0;
    char chr;                   /* 1: the character */
    char unk2[6];
    short life;                 /* 8: its life, negative once it is out */
    char unk10[22];
} MEMBER;

/* a player's slot (504 bytes; player.c has the rest) */
typedef struct {
    char b0;
    unsigned char on_floor;      /* 1: the member on the floor (low four bits) */
    char unk2[2];
    char b4;                     /* 4 */
    unsigned char members;       /* 5: members in the team */
    unsigned char won;           /* 6 */
    unsigned char hits;          /* 7: hits in the combo */
    char unk8[2];
    unsigned char played_by;     /* 10 */
    char unkB[7];
    short script_flags;          /* 18 */
    unsigned short wins;         /* 20: a count, up to 99 */
    unsigned short w22;          /* 22: another */
    char unk18[16];
    unsigned char order[3];      /* 40: the team order */
    char won_how;
    char unk2C[2];
    short w44;                   /* 44 */ /* +0x2E here */
    char unk30[8];
    int gauge[2];                /* 56: the two gauges' totals */
    char unk40[4];
    int score;                   /* 68 */
    char unk48[28];
    TASK *floor_task;            /* 84 */ /* +0x64 here */
    TASK *side_task;             /* 88 */ /* +0x68 here */
    char controls[12];
    TASK *tasks[3];              /* 104: the members' tasks */ /* +0x78 here */
    char unk84[200];
    MEMBER team[3];              /* 252 */ /* +0x14C here */
    char unk1AC[156];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */
extern PLAYER teams[4];
extern unsigned char g_sides_count;            /* players */

/* what the hits of a frame add up to (a fighter's 1190-1263) */
typedef struct {
    short w0;                   /* 1190 */
    short w1192;                /* 1192: life taken */
    char unk4[18];
    short w1212;                /* 1212: stun taken */
    char unk24[6];
    short w1220;                /* 1220: guard taken */
    char unk32[20];
    short gauge[2][3];          /* 1242: for the two gauges, by kind (command.c) */
    char unk64[6];
    short w1260;                /* 1260 */
    short w1262;                /* 1262 */
} HITS;

/* a fighter, as far as this file reads it */
typedef struct ftr {
    short x;                    /* 0: its position */
    short y;                    /* 2: its height */
    char unk4[24];
    int vy;                    /* 28: its vertical speed */
    char unk32[108];
    unsigned char flips;        /* 140: 2 = facing left */
    char unk141[79];
    unsigned int id;           /* 220: its id */
    char unk224[10];
    unsigned short chr;                  /* 234: its character */
    char unk236[6];
    short queued_action;        /* 242: the action asked for */
    char unk244[4];
    unsigned int effects;      /* 248: the flags of the attack */
    char unk252[395];
    unsigned char b647;         /* 647: 8 = may change */
    char unk648[231];
    unsigned char attack_row;   /* 879: the attack's row in the table */
    char unk880[284];
    int fl[6];                 /* 1164: the state flags (fl[2] & 1: in the air) */
    char unk1188[2];
    HITS h;                     /* 1190: what the hits of this frame add up to */
    unsigned char round_flags;  /* 1264: 128 = out of the round */
    char unk1265[27];
    short w1292;                /* 1292 */
    char unk1294[10];
    struct ftr *hit_by;         /* 1304: who hit it */
} FTR;

extern int g_round_flags;                     /* the game's flags */

/* the file's variables, in the order they have in RAM (8C3599C0-8C3599DC) */
unsigned char g_action_test_at;               /* the test being run */

extern unsigned char game_mode;       /* the mode */
extern unsigned char D_0092F35A;       /* 1 and 3: one against one, no teams */
extern unsigned char g_command_play_mode;

int network_level_difference(int side);

void vibration_of_hit(short dmg, char side);
short damage_in_challenge(short dmg, unsigned int id);

extern unsigned char g_player_side;
extern unsigned int g_challenge_rules;
extern unsigned int g_challenge_events;
int damage_flags_owner(FTR *p);

/* the other side */
unsigned char other_side(int side)
{
    switch (side) {
    case 0:
        return 1;
    case 1:
        return 0;
    default:
        return 0;
    }
}

/* the side against an id's (the side is in bits 2-3 of an id, the member in bits 4-5) */
unsigned char rival_side_of(unsigned int id)
{
    int side = (id & 12) >> 2;

    return other_side(side);
}

/* the task at 88 of an id's side, */
TASK *side_task_of(unsigned int id)
{
    int side = (id & 12) >> 2;
    int m = (id & 48) >> 4;

    return teams[side].side_task;
}

/* of the other side, */
TASK *rival_task_of(unsigned int id)
{
    int side = rival_side_of(id);
    return teams[side].floor_task;
}

/* and of a side */
TASK *side_task(int side)
{
    return teams[side].side_task;
}

void *side_work_of(unsigned int id)
{
    TASK *t;

    if ((t = side_task_of(id)) == 0) {
        return 0;
    }
    return t->work;
}

void *side_work(int side)
{
    TASK *t;

    if ((t = side_task(side)) == 0) {
        return 0;
    }
    return t->work;
}

/* the task of an id's member, */
TASK *member_task_of(unsigned int id)
{
    int side = (id & 12) >> 2;
    int m = (id & 48) >> 4;

    return teams[side].tasks[m];
}

/* and their work areas: the fighter of an id, */
void *fighter_of(unsigned int id)
{
    TASK *t;

    if ((t = member_task_of(id)) == 0) {
        return 0;
    }
    return t->work;
}

TASK *rival_task_of_as2(unsigned int id);

/* the one facing it, */
void *rival_of(unsigned int id)
{
    TASK *t;

    if ((t = rival_task_of_as2(id)) == 0) {
        return 0;
    }
    return t->work;
}

TASK *floor_task_as2(int side);

/* a side's, */
void *side_fighter(int side)
{
    TASK *t;

    if ((t = floor_task_as2(side)) != 0) {
        return t->work;
    }
    return 0;
}

/* the other side's, */
void *rival_side_fighter(int side)
{
    TASK *t;

    if ((t = floor_task_as2(other_side(side))) == 0) {
        return 0;
    }
    return t->work;
}

/* and a member's */
void *member_fighter(int side, int m)
{
    TASK *t = teams[side].tasks[m];

    if (t) {
        return t->work;
    }
    return 0;
}

/* of the other side, */
unsigned char rival_team_kind_of(unsigned int id)
{
    int side = rival_side_of(id);

    return teams[side].b4;
}

/* of a side, */
unsigned char team_kind(int side)
{
    return teams[side].b4;
}

unsigned char sides_that_won(void);

/* and of the side whose bit 1 is set, else the first */
unsigned char winner_team_kind(void)
{
    int side = 0;
    unsigned char f;

    f = sides_that_won();
    if (f & 2) {
        side = 1;
    }
    return teams[side].b4;
}

/* the sides whose byte at 10 is 2, a bit each */
unsigned char sides_by_cpu(void)
{
    int i;
    int unused;
    unsigned char r = 0;

    for (i = 0; i < 4; i++) {
        if (teams[i].played_by == 2) {
            r |= 1 << i;
        }
    }
    return r;
}

/* the life of an id's member */
short member_life(unsigned int id)
{
    int side;
    int m;
    int unused;
    short r = 0;

    side = (id & 12) >> 2;
    m = (id & 48) >> 4;
    r = teams[side].team[m].life;
    return r;
}

/* the life left in a team: each member's, less one for each that is out */
short team_life(unsigned char side)
{
    int i;
    short r = 0;

    for (i = 0; i < teams[side].members; i++) {
        if (teams[side].team[i].life > -1) {
            r += teams[side].team[i].life;
        } else {
            r--;
        }
    }
    return r;
}

/* bit 0 of each player's byte at 6, a bit each */
unsigned char sides_that_won(void)
{
    int i;
    int v;
    unsigned char r = 0;

    for (i = 0; i < g_sides_count; i++) {
        v = teams[i].won;
        v = v & 1;
        r |= v << i;
    }
    return r;
}

/* who is ahead: 2 when neither side's bit is set in the second set, 1 when a side is set in
 * both, else 0 */
unsigned char round_result(void)
{
    unsigned char a;
    unsigned char b;

    a = sides_by_cpu();
    a = a & 3;
    b = sides_that_won();
    b = b & 3;
    if (!b) {
        return 2;
    }
    if ((a & 1) && (b & 1)) {
        return 1;
    }
    if ((a & 2) && (b & 2)) {
        return 1;
    }
    return 0;
}

/* the members of a team still in the round */
int team_members_left(unsigned char side)
{
    int i;
    int n;
    TASK *t;
    FTR *f;

    n = 0;
    if (!D_0092F35A) {
    for (i = 0; i < teams[side].members; i++) {
        t = teams[side].tasks[i];
        if (t) {
            f = t->work;
            if (!(f->round_flags & 128)) {
                n++;
            }
        }
    }
    } else {
        for (i = 0; i < teams[side].members; i++) {
            if (teams[side].team[i].life >= 0) {
                n++;
            }
        }
    }
    return n;
}

/* the member a team would change to, forward (1) or back (0) in its order: 255 if none */
unsigned char team_next_member(unsigned char side, unsigned char dir)
{
    unsigned char m;
    TASK *t;
    FTR *f;
    int n;

    if (D_0092F35A) {
        return 255;
    }
    if (game_mode == 8 && g_command_play_mode == 9) {
        return 255;
    }
    n = team_members_left(side);
    if (n <= 1) {
        return 255;
    }
    switch (dir) {
    case 1:
        m = teams[side].order[2];
        t = teams[side].tasks[m];
        f = t->work;
        if (!(f->round_flags & 128)) {
            return 1;
        }
    case 0:
        m = teams[side].order[1];
        t = teams[side].tasks[m];
        f = t->work;
        if (!(f->round_flags & 128)) {
            return 0;
        }
        break;
    default:
        break;
    }
    return 255;
}

/* can a fighter change places with a member now: the member's place, else 255 */
unsigned char change_allowed(FTR *p, unsigned char dir)
{
    unsigned char side;
    char unused[10];

    if (D_0092F35A) {
        return 255;
    }
    if (game_mode == 8 && g_command_play_mode == 9) {
        return 255;
    }
    side = (p->id & 12) >> 2;
    if (p->fl[4] & 0x400000) {
        return 255;
    }
    if (g_round_flags & 0x10100) {
        return 255;
    }
    if (teams[side].members == 1) {
        return 255;
    }
    if (p->fl[1] & 0x2000) {
        return 255;
    }
    if (p->fl[0] & 0x76000) {
        return 255;
    }
    return team_next_member(side, dir);
}

/* the same for a change during a combo, */
unsigned char change_in_combo_allowed(FTR *p, unsigned char dir)
{
    unsigned char side;
    char unused[26];

    if (D_0092F35A) {
        return 255;
    }
    if (game_mode == 8 && g_command_play_mode == 9) {
        return 255;
    }
    side = (p->id & 12) >> 2;
    if (p->fl[4] & 0x1000000) {
        return 255;
    }
    if (p->fl[4] & 0x10000000) {
        return 255;
    }
    if (g_round_flags & 0x10100) {
        return 255;
    }
    if (teams[side].members == 1) {
        return 255;
    }
    if (p->fl[1] & 0x2000) {
        return 255;
    }
    if (p->fl[0] & 0x76000) {
        return 255;
    }
    return team_next_member(side, dir);
}

/* for one on a hit, */
unsigned char change_when_hit_allowed(FTR *p, unsigned char dir)
{
    unsigned char side;
    char unused[26];

    if (D_0092F35A) {
        return 255;
    }
    if (game_mode == 8 && g_command_play_mode == 9) {
        return 255;
    }
    side = (p->id & 12) >> 2;
    if (p->fl[4] & 0x2000000) {
        return 255;
    }
    if (p->fl[4] & 0x20000000) {
        return 255;
    }
    if (g_round_flags & 0x10100) {
        return 255;
    }
    if (p->round_flags & 192) {
        return 255;
    }
    if (teams[side].members == 1) {
        return 255;
    }
    if (p->fl[1] & 0x2000) {
        return 255;
    }
    if (p->fl[0] & 0x76000) {
        return 255;
    }
    if (!(p->b647 & 8)) {
        return 255;
    }
    return team_next_member(side, dir);
}

/* and for one in a pose */
unsigned char change_in_pose_allowed(FTR *p, unsigned char dir)
{
    unsigned char side;
    char unused[26];

    if (D_0092F35A) {
        return 255;
    }
    if (game_mode == 8 && g_command_play_mode == 9) {
        return 255;
    }
    side = (p->id & 12) >> 2;
    if (p->fl[4] & 0x800000) {
        return 255;
    }
    if (g_round_flags & 0x10100) {
        return 255;
    }
    if (teams[side].members == 1) {
        return 255;
    }
    if (p->fl[1] & 0x2000) {
        return 255;
    }
    if (p->fl[0] & 0x76000) {
        return 255;
    }
    if (p->fl[5] & 31) {
        return 255;
    }
    return team_next_member(side, dir);
}

/* is a fighter falling from high up in the air */
int falls_from_high(FTR *p)
{
    if ((p->fl[3] & 0x2000) && (p->fl[1] & 0x2000) && p->vy < 0 && p->y >= 544) {
        return 1;
    }
    return 0;
}

/* may a fighter's team change members in a pose */
unsigned char pose_change_possible(FTR *p, unsigned char dir)
{
    unsigned char side;
    char unused[26];

    side = (p->id & 12) >> 2;
    if (g_round_flags & 0x10100) {
        return 0;
    }
    if (p->fl[1] & 0x2000) {
        return 0;
    }
    if (p->fl[0] & 0x76000) {
        return 0;
    }
    if (p->fl[5] & 31) {
        return 0;
    }
    return 1;
}

/* how far apart an id's fighter and the one facing it stand */
unsigned short distance_to_rival(unsigned int id)
{
    TASK *t1;
    TASK *t2;
    FTR *f1;
    FTR *f2;
    unsigned short d;

    t1 = member_task_of(id);
    t2 = rival_task_of_as2(id);
    f1 = t1->work;
    f2 = t2->work;
    d = game_fabsf((float)(f1->x - f2->x));
    return d;
}

/* the word at 18 of an id's side: read and set, */
unsigned short side_flags_of(unsigned int id)
{
    int side = (id & 12) >> 2;

    return teams[side].script_flags;
}

int side_flags_set(unsigned int id, short v)
{
    int side = (id & 12) >> 2;

    teams[side].script_flags = v;
    return 0;
}

/* and of the other side */
unsigned short rival_flags_of(unsigned int id)
{
    int side = rival_side_of(id);

    return teams[side].script_flags;
}

int rival_flags_set(unsigned int id, short v)
{
    int side = rival_side_of(id);

    teams[side].script_flags = v;
    return 0;
}

/* the action a fighter asks for: the first of a list of tests that gives one (the lists are
 * below, by the fighter's state), else -1 */
typedef short (*ACTTEST)(FTR *p);

/* the action tests (the fighter's files) */
short take_queued_action(FTR *p);
short take_queued_action2(FTR *p);
short take_throw_escape(FTR *p);
short take_hit_command(FTR *p);
short take_recovery_command(FTR *p);
short take_throw_break(FTR *p);
short take_ground_command(FTR *p);
short take_throw_move(FTR *p);
short take_throw(FTR *p);
short take_special_move(FTR *p);
short take_quick_command(FTR *p);
short take_dash(FTR *p);
short take_normal(FTR *p);
short take_command_normal(FTR *p);
short take_pad_throw(FTR *p);
short take_roll(FTR *p);
short take_direction_move(FTR *p);
short command_move(FTR *p);
short script_wait_action(FTR *p);
short reactions_frame(FTR *p);
short throw_escape_begin(FTR *p);

/* on the ground, */
ACTTEST D_00363FA0[8] = {
    reactions_frame, take_recovery_command, command_move,
    script_wait_action, take_throw_move, take_throw,
    take_queued_action, take_queued_action2,
};
/* in the air */
ACTTEST D_00363FC0[5] = {
    reactions_frame, take_hit_command, script_wait_action,
    take_queued_action, take_queued_action2,
};

short actions_after_hit(FTR *p)
{
    short r;
    int i;
    int n;
    ACTTEST *tbl;

    if (p->fl[2] & 1) {
        n = 5;
        tbl = D_00363FC0;
    } else {
        n = 8;
        tbl = D_00363FA0;
    }
    for (i = 0; i < n; i++) {
        g_action_test_at = i;
        if ((r = tbl[i](p)) != -1) {
            return r;
        }
    }
    return -1;
}

/* the same in a combo: on the ground, */
ACTTEST D_00363FE0[21] = {
    reactions_frame, throw_escape_begin, take_hit_command,
    take_recovery_command, command_move, script_wait_action,
    take_throw_escape, take_throw_break, take_ground_command,
    take_throw_move, take_throw, take_quick_command,
    take_special_move, take_dash, take_roll,
    take_command_normal, take_normal, take_pad_throw,
    take_direction_move, take_queued_action, take_queued_action2,
};
/* while guarding, */
ACTTEST D_00364040[8] = {
    reactions_frame, take_hit_command, take_recovery_command,
    script_wait_action, take_throw_escape, take_throw_break,
    take_queued_action, take_queued_action2,
};
/* in the air */
ACTTEST D_00364060[6] = {
    reactions_frame, script_wait_action, take_throw_escape,
    take_hit_command, take_queued_action, take_queued_action2,
};

short actions_in_play(FTR *p)
{
    short r;
    int i;
    int n;
    ACTTEST *tbl;

    if (p->fl[2] & 1) {
        n = 6;
        tbl = D_00364060;
    } else if (p->fl[0] & 0x20000) {
        n = 8;
        tbl = D_00364040;
    } else {
        n = 21;
        tbl = D_00363FE0;
    }
    for (i = 0; i < n; i++) {
        g_action_test_at = i;
        if ((r = tbl[i](p)) != -1) {
            return r;
        }
    }
    return -1;
}

ACTTEST D_00364080[4] = {
    reactions_frame, script_wait_action, take_queued_action,
    take_queued_action2,
};
ACTTEST D_00364090[4] = {
    reactions_frame, script_wait_action, take_queued_action,
    take_queued_action2,
};
ACTTEST D_003640A0[6] = {
    reactions_frame, command_move, script_wait_action,
    take_special_move, take_queued_action, take_queued_action2,
};
ACTTEST D_003640C0[6] = {
    reactions_frame, command_move, script_wait_action,
    take_special_move, take_queued_action, take_queued_action2,
};
ACTTEST D_003640E0[4] = {
    reactions_frame, script_wait_action, take_queued_action,
    take_queued_action2,
};
ACTTEST D_003640F0[4] = {
    reactions_frame, script_wait_action, take_queued_action,
    take_queued_action2,
};
ACTTEST D_00364100[4] = {
    reactions_frame, script_wait_action, take_queued_action,
    take_queued_action2,
};
ACTTEST D_00364110[4] = {
    reactions_frame, script_wait_action, take_queued_action,
    take_queued_action2,
};
unsigned short screen_edges_passed(FTR *p);         /* is a fighter on an object (stage.c) */

/* the other lists of tests */
short actions_idle(FTR *p)
{
    short r;
    int i;
    int n;
    ACTTEST *tbl;

    n = 4;
    tbl = D_00364080;
    for (i = 0; i < n; i++) {
        g_action_test_at = i;
        if ((r = tbl[i](p)) != -1) {
            return r;
        }
    }
    return -1;
}

short actions_bench(FTR *p)
{
    short r;
    int i;
    int n;
    ACTTEST *tbl;

    n = 4;
    tbl = D_00364090;
    for (i = 0; i < n; i++) {
        g_action_test_at = i;
        if ((r = tbl[i](p)) != -1) {
            return r;
        }
    }
    return -1;
}

short actions_win_pose(FTR *p)
{
    short r;
    int i;
    int n;
    ACTTEST *tbl;

    n = 6;
    tbl = D_003640A0;
    for (i = 0; i < n; i++) {
        g_action_test_at = i;
        if ((r = tbl[i](p)) != -1) {
            return r;
        }
    }
    return -1;
}

short actions_coming_in(FTR *p)
{
    short r;
    int i;
    int n;
    ACTTEST *tbl;

    if (screen_edges_passed(p)) {
        n = 4;
        tbl = D_003640E0;
    } else {
        n = 6;
        tbl = D_003640C0;
    }
    for (i = 0; i < n; i++) {
        g_action_test_at = i;
        if ((r = tbl[i](p)) != -1) {
            return r;
        }
    }
    return -1;
}

short actions_waiting(FTR *p)
{
    short r;
    int i;
    int n;
    ACTTEST *tbl;

    n = 4;
    tbl = D_003640F0;
    for (i = 0; i < n; i++) {
        g_action_test_at = i;
        if ((r = tbl[i](p)) != -1) {
            return r;
        }
    }
    return -1;
}

short actions_leaving(FTR *p)
{
    short r;
    int i;
    int n;
    ACTTEST *tbl;

    n = 4;
    tbl = D_00364100;
    for (i = 0; i < n; i++) {
        g_action_test_at = i;
        if ((r = tbl[i](p)) != -1) {
            return r;
        }
    }
    return -1;
}

short actions_out(FTR *p)
{
    short r;
    int i;
    int n;
    ACTTEST *tbl;

    n = 4;
    tbl = D_00364110;
    for (i = 0; i < n; i++) {
        g_action_test_at = i;
        if ((r = tbl[i](p)) != -1) {
            return r;
        }
    }
    return -1;
}

/* is an id's side's word at 44 not positive */
int change_wait_over(unsigned int id)
{
    int side = (id & 12) >> 2;

    if (teams[side].w44 <= 0) {
        return 1;
    }
    return 0;
}

extern char g_stage_number_as2;

/* one more of the count at 22, up to 99, */
void wins_add(unsigned char side)
{
    teams[side].wins++;
    if (teams[side].wins >= 99) {
        teams[side].wins = 99;
    }
}

/* the character of an id's member */
unsigned char member_character(unsigned int id)
{
    int side = (id & 12) >> 2;
    int m = (id & 48) >> 4;

    return teams[side].team[m].chr;
}

void *rival_of(unsigned int id);

/* is the fighter facing away from the one it faces: bit 0 at 1176 */
void fighter_check_facing(FTR *p)
{
    FTR *o;
    FTR *a;
    FTR *b;

    o = rival_of(p->id);
    a = p;
    b = o;
    p->fl[3] &= ~1;
    if (a->x == b->x) {
        return;
    }
    if (p->flips & 2) {
        if (a->x < b->x) {
            return;
        }
    } else if (a->x > b->x) {
        return;
    }
    p->fl[3] |= 1;
    return;
}

int fighter_faces_away(FTR *p)
{
    if (p->fl[3] & 1) {
        return 1;
    }
    return 0;
}

/* turn a fighter round */
void fighter_turn(FTR *p)
{
    p->flips ^= 2;
    p->fl[0] &= ~1;
    return;
}

/* turn it round if it faces away */
char fighter_turn_to_rival(FTR *p)
{
    char r;

    r = fighter_faces_away(p);
    if (r) {
        fighter_turn(p);
    }
    return r;
}

/* the characters' kinds, a bit each (data below) */
unsigned int D_00364120[40] = {
    0x40000001, 0x40000001, 0x40000001, 0x80000002,
    0x40000002, 0x40000002, 0x40000004, 0x40000004,
    0x40000004, 0x40000008, 0x80000008, 0x80000008,
    0x80000010, 0x40000010, 0x40000010, 0x40000020,
    0x40000020, 0x80000020, 0x80000040, 0x40000040,
    0x80000040, 0x80000080, 0x80000080, 0x40000080,
    0x80000100, 0x80000100, 0x40000100, 0x40000200,
    0x80000200, 0x40000200, 0x40000400, 0x40000400,
    0x40000400, 0x40000800, 0x40001000, 0x40002000,
    0x40004000, 0x40008000, 0x40010000, 0x40020000,
};

/* the kind of the character a side has on the floor, as a number (10 twice in SNK's list) */
unsigned char character_theme(int side)
{
    unsigned char c;
    unsigned char r;
    int mask;
    if (!D_0092F35A) {
        c = teams[side].team[teams[side].on_floor & 15].chr;
    } else {
        c = teams[side].team[0].chr;
    }
    mask = D_00364120[c];
    mask &= 0xFFFFFF;
    if (mask == 1) {
        r = 0;
    } else if (mask == 2) {
        r = 1;
    } else if (mask == 4) {
        r = 2;
    } else if (mask == 8) {
        r = 3;
    } else if (mask == 16) {
        r = 4;
    } else if (mask == 32) {
        r = 5;
    } else if (mask == 64) {
        r = 6;
    } else if (mask == 128) {
        r = 7;
    } else if (mask == 256) {
        r = 8;
    } else if (mask == 512) {
        r = 9;
    } else if (mask == 1024) {
        r = 10;
    } else if (mask == 1024) {
        r = 10;
    } else if (mask == 2048) {
        r = 11;
    } else if (mask == 4096) {
        r = 12;
    } else if (mask == 8192) {
        r = 13;
    } else if (mask == 0x4000) {
        r = 14;
    } else if (mask == 0x8000) {
        r = 15;
    } else if (mask == 0x10000) {
        r = 16;
    } else if (mask == 0x20000) {
        r = 17;
    }
    return r;
}

/* the kind of a team: the character on the floor if it is one of seven, else the kinds of
 * the three members together; kept at 4 of the side */
unsigned char team_kind_find(int side)
{
    int i;
    unsigned char c;
    unsigned char r;
    unsigned int mask;
    unsigned char cc;

    if (D_0092F35A == 0) {
        c = teams[side].team[teams[side].on_floor & 15].chr;
    } else {
        c = teams[side].team[0].chr;
    }
    mask = 0;
    for (i = 0; i < 3; i++) {
        cc = teams[side].team[i].chr;
        mask |= D_00364120[cc];
    }
    if (c == 33) {
        r = 11;
    } else if (c == 34) {
        r = 12;
    } else if (c == 35) {
        r = 13;
    } else if (c == 36) {
        r = 14;
    } else if (c == 37) {
        r = 15;
    } else if (c == 38) {
        r = 16;
    } else if (c == 39) {
        r = 17;
    } else if ((mask & 0xFFFFFF) == 1) {
        r = 0;
    } else if ((mask & 0xFFFFFF) == 2) {
        r = 1;
    } else if ((mask & 0xFFFFFF) == 4) {
        r = 2;
    } else if ((mask & 0xFFFFFF) == 8) {
        r = 3;
    } else if ((mask & 0xFFFFFF) == 16) {
        r = 4;
    } else if ((mask & 0xFFFFFF) == 32) {
        r = 5;
    } else if ((mask & 0xFFFFFF) == 64) {
        r = 6;
    } else if ((mask & 0xFFFFFF) == 128) {
        r = 7;
    } else if ((mask & 0xFFFFFF) == 256) {
        r = 8;
    } else if ((mask & 0xFFFFFF) == 512) {
        r = 9;
    } else if ((mask & 0xFFFFFF) == 1024) {
        r = 10;
    } else if ((mask & 0xFF000000) == 0xC0000000) {
        r = 18;
    } else if ((mask & 0xFF000000) == 0x40000000) {
        r = 19;
    } else if ((mask & 0xFF000000) == 0x80000000) {
        r = 20;
    }
    teams[side].b4 = r;
    return teams[side].b4;
}

#ifdef NON_MATCHING
/* probably 0x161CE0, not matching yet */
int team_zero(FTR *p, unsigned char n)
{
    return 0;
}
#endif

extern short g_view_left_as2;                    /* the screen's left edge */
extern short g_view_right;                    /* and its right edge */

/* is a fighter at an edge of the screen: -1 near the left, -2 near the right, else 0 */
int screen_edge_of(FTR *p)
{
    FTR *q;
    short left;
    short right;

    left = g_view_left_as2 + 32;
    right = g_view_right - 32;
    if ((q = p)->x <= left) {
        return -1;
    }
    if (q->x >= right) {
        return -2;
    }
    return 0;
}

short attack_value(unsigned short chr, unsigned short r, int n);  /* a character's value from its table (player.c) */

/* damage of a kind, raised for the bits set in flags */
short damage_base(unsigned short chr, unsigned int flags, unsigned short r, int kind, unsigned char side)
{
    short v;
    int i;

    switch (kind) {
    case 0:
        v = attack_value(chr, r, 2);
        if (game_mode == 7) {
            if ((g_challenge_rules & 0x80000000) && chr == 16 && !(g_challenge_events & 0x80000000)) {
                v = 0;
            }
            if ((g_challenge_rules & 0x2000000) && side == g_player_side && teams[g_player_side].hits < 2) {
                v = 0;
            }
            if ((g_challenge_rules & 0x8000000) && chr == 44 && !(g_challenge_events & 0x8000000)) {
                v = 0;
            }
        }
        break;
    case 1:
        v = attack_value(chr, r, 3);
        if (game_mode == 7) {
            if ((g_challenge_rules & 0x80000000) && chr == 16 && !(g_challenge_events & 0x80000000)) {
                v = 0;
            }
            if ((g_challenge_rules & 0x2000000) && side == g_player_side && teams[g_player_side].hits < 2) {
                v = 0;
            }
            if ((g_challenge_rules & 0x8000000) && chr == 44 && !(g_challenge_events & 0x8000000)) {
                v = 0;
            }
        }
        break;
    case 2:
    case 3:
        v = attack_value(chr, r, 8);
        if (game_mode == 7) {
            if (v) {
                g_challenge_rules |= 0x40000;
            }
            if (g_challenge_rules & 0x20000) {
                v = 0;
            }
        }
        break;
    default:
        v = attack_value(chr, r, 2);
        break;
    }
    for (i = 0; i < 32; i++) {
        if (flags & (1 << i)) {
            switch (i) {
            case 0:
                v *= 1.25f;
                break;
            case 2:
                v *= 1.125f;
                break;
            case 11:
                v *= 1.125f;
                break;
            case 26:
                v *= 1.5f;
                break;
            default:
                break;
            }
        }
    }
    return v;
}

/* the value at 9 of a character's table */
short guard_damage_base(unsigned short chr, unsigned short r, int n)
{
    short v;

    v = attack_value(chr, r, 9);
    v *= 1.0f;
    return v;
}

/* the values at 6 and 7 of a character's table, by kind */
short stun_base(unsigned short chr, unsigned short r, int kind)
{
    short v;

    switch (kind) {
    case 0:
        v = attack_value(chr, r, 6);
        break;
    case 1:
        v = attack_value(chr, r, 7);
        break;
    case 2:
    case 3:
        v = 0;
        break;
    default:
        v = attack_value(chr, r, 6);
        break;
    }
    v *= 1.0f;
    return v;
}

/* the damage left after the hits of a combo: 5 % less for each two hits past two */
float combo_factor(unsigned int id, unsigned short chr, unsigned short r)
{
    int side;
    unsigned char n;
    float f;
    unsigned char c;

    side = (id & 12) >> 2;
    if ((n = teams[side].hits) <= 2) {
        f = 1.0f;
    } else {
        c = attack_value(chr, r, 1);
        if (c) {
            f = (float)(100 - ((int)((unsigned int)n >> 1) * 5 + 25)) / 100.0f;
        } else {
            f = 1.0f;
        }
    }
    return f;
}

/* the damage factor for the life an id's member has left */
float life_factor(unsigned int id)
{
    int side1;
    int side2;
    int i;
    float life;
    struct {
        float pct;
        float f;
    } t[3] = {{40.0f, 1.0f}, {15.0f, 0.75f}, {0.0f, 0.5f}};
    unsigned char n;

    n = 3;
    side1 = (id & 12) >> 2;
    side2 = (id & 12) >> 2;
    life = (float)member_life(id) / 112.0f * 100.0f;
    for (i = 0; i < n; i++) {
        if (life >= t[i].pct) {
            return t[i].f;
        }
    }
    return 1.0f;
}

short motion_attribute(int player, int chr, int idx);  /* a player's value from its table (player.c) */
unsigned int rand(void);

/* the damage of a hit, negative: the attack's damage times the attacker's strength (with a
 * random part), the combo factor and the factor for the life left; at least 1 */
short damage_of_hit(unsigned int id, unsigned short chr, unsigned int unused, unsigned int id2, unsigned short chr2,
                 unsigned int flags, unsigned short r, int kind, void *out)
{
    short a;
    short b;
    float f1;
    float f2;
    short dmg;
    short res;
    float fac;

    res = 0;
    fac = 0.0f;
    if (dmg = damage_base(chr2, flags, r, kind, (id2 & 12) >> 2)) {
        vibration_of_hit(dmg, (id & 12) >> 2);
        dmg = dmg * motion_attribute(id2, (unsigned short)chr2, 1) / 100;
        dmg = damage_in_challenge(dmg, id);
        a = motion_attribute(id, (unsigned short)chr, 0);
        b = (int)(njRandom() * 9.0f) - 4;
        f1 = combo_factor(id2, chr2, r);
        f2 = life_factor(id);
        fac = (float)(a + b) / 100.0f * f1 * f2;
        res = dmg * fac;
        if (res <= 0) {
            res = 1;
        }
        res = -res;
        if (id2 & 0x100000) {
            res = -1;
        }
    }
    return res;
}

/* the guard damage of a hit, negative and at least 1 */
short guard_damage_of_hit(unsigned int id, unsigned short chr, unsigned int u2, unsigned int u3, unsigned short chr2, unsigned int flags,
                 unsigned short r, int u7, void *out)
{
    short a;
    short v;
    short res;

    res = 0;
    a = motion_attribute(id, (unsigned short)chr, 2);
    if (v = guard_damage_base(chr2, r, 0)) {
        v = v * motion_attribute(u3, (unsigned short)chr2, 1) / 100;
        res = (float)a / 100.0f * v;
        if (res <= 0) {
            res = 1;
        }
        res = -res;
    }
    return res;
}

/* the stun of a hit, negative and at least 1; none for flag 16 */
short stun_of_hit(unsigned int id, unsigned short chr, unsigned int u2, unsigned int u3, unsigned short chr2, unsigned int flags,
                 unsigned short r, int kind, void *out)
{
    short a;
    short v;
    short res;

    res = 0;
    a = motion_attribute(id, (unsigned short)chr, 5);
    if (v = stun_base(chr2, r, kind)) {
        v = v * motion_attribute(u3, (unsigned short)chr2, 1) / 100;
        res = (float)a / 100.0f * v;
        if (res <= 0) {
            res = 1;
        }
        res = -res;
    }
    if (flags & 16) {
        res = 0;
    }
    return res;
}

/* the larger of two */
short larger_of(short a, short b)
{
    if (a < b) {
        return b;
    }
    return a;
}

void syMemSet(void *p, int c, int n);
int hit_hardness(int dmg);
short hit_gauge_loss(unsigned int id, unsigned int n);
void score_add(unsigned int port, unsigned int n);
void hit_log_add(int port, void *hit);

/* what a hit does to a fighter, by kind (0: hit, 1: guarded, 2: guarded in the air):
 * life, stun and guard taken, and the gauges */
/* what a hit does to a fighter, by kind (0: hit, 1: guarded, 2: guarded in the air):
 * life, stun and guard taken, and the gauges */
#ifdef KOFXI_PORT
void training_guarded(int side);        /* port/src/training.c */
#endif
void hit_damage(FTR *p, unsigned char kind)
{
    FTR *att;
    FTR *q;
    short dmg;
    short stun;
    short guard;
    int l32;
    short s30;
    int r;
    int l24;
    int l16;
    struct {
        char unk0[8];
        char b8;
        char unk9;
        short w10;
        short w12;
    } hit;

    dmg = 0;
    stun = 0;
    guard = 0;
    l32 = 0;
    s30 = 0;
    r = 0;
    syMemSet(&hit, 0, 14);
    att = p->hit_by;
    q = fighter_of(att->id);
    r = p->attack_row;
    if (att) {
        switch (kind) {
        case 0:
            q->h.gauge[0][1] += attack_value(att->chr, r, 11);
            p->h.gauge[0][1] += attack_value(att->chr, r, 13) + 1;
            if (att->fl[2] & 0x400000) {
                l24 = 1;
            } else {
                l24 = 0;
            }
            dmg = damage_of_hit(damage_flags_owner(p), p->chr, p->effects, damage_flags_owner(att), att->chr, q->effects, p->attack_row,
                                l24, &hit);
            stun = stun_of_hit(damage_flags_owner(p), p->chr, p->effects, damage_flags_owner(att), att->chr, q->effects, p->attack_row,
                                 l24, &hit);
            l32 = attack_value(att->chr, r, 15) * 100;
            l16 = hit_hardness(dmg);
            p->h.w1260 = p->h.w1260 - hit_gauge_loss(att->id, l16);
            p->h.w1262 = larger_of(p->h.w1262, l16);
            break;
        case 1:
            s30 = attack_value(att->chr, r, 11);
            if (s30) {
                s30 /= 4;
                if (s30) {
                    q->h.gauge[0][1] += s30;
                } else {
                    q->h.gauge[0][1]++;
                }
            }
            p->h.gauge[0][1]++;
            l24 = 2;
            dmg = damage_of_hit(damage_flags_owner(p), p->chr, p->effects, damage_flags_owner(att), att->chr, q->effects, p->attack_row,
                                l24, &hit);
            guard = guard_damage_of_hit(damage_flags_owner(p), p->chr, p->effects, damage_flags_owner(att), att->chr, q->effects, p->attack_row,
                                  l24, &hit);
            break;
        case 2:
            s30 = attack_value(att->chr, r, 11);
            if (s30) {
                s30 /= 4;
                if (s30) {
                    q->h.gauge[0][1] += s30;
                } else {
                    q->h.gauge[0][1]++;
                }
            }
            p->h.gauge[0][1]++;
            l24 = 3;
            dmg = damage_of_hit(damage_flags_owner(p), p->chr, p->effects, damage_flags_owner(att), att->chr, q->effects, p->attack_row,
                                l24, &hit);
            guard = 0;
            break;
        }
        PORT_ONLY(if (kind) training_guarded((p->id & 12) >> 2);)
        if (att->id & 0x100000) {
            stun = 0;
            guard = 0;
            l32 = 0;
        }
        if (att->effects & 0x800008) {
            stun = 0;
        }
        p->h.w1192 += dmg;
        p->h.w1212 += stun;
        p->h.w1220 += guard;
        score_add((att->id & 12) >> 2, l32);
        hit.w10 = -stun;
        hit.w12 = -guard;
        hit.b8 = l24;
        hit_log_add((att->id & 12) >> 2, &hit);
    }
}

#ifdef NON_MATCHING
/* 0x18CC20, not matching yet */
/* a member's value at 56 (nothing is done with it) */
void                            /* SNK forgot the return: v happens to stay in r0 */
power_gauge_of(int side, int m)
{
    short v;

    v = teams[side].l56[m];
    return;
}
#endif

typedef struct obj OBJ;
unsigned short *character_misc_block(int ch, int n);
void movement_command(int a, int b, unsigned short c, unsigned short d, OBJ *p);

/* places an effect from a character's table: the offset turned by side (0: x 0, 1: as is,
 * 2: mirrored) and scaled by size */
void effect_place(unsigned short chr, unsigned char side, unsigned char size, OBJ *o)
{
    short v[3];
    short *p;
    char unused[2];
    short def[3] = {789, 2626, -2528};

    if (!(p = (short *)character_misc_block(chr, 2))) {
        p = def;
    }
    switch (side) {
    case 0:
        v[0] = 0;
        v[1] = p[1];
        v[2] = p[2];
        break;
    case 1:
        v[0] = p[0];
        v[1] = p[1];
        v[2] = p[2];
        break;
    case 2:
        v[0] = -p[0];
        v[1] = p[1];
        v[2] = p[2];
        break;
    }
    switch (size) {
    case 0:
        break;
    case 1:
        v[1] *= 0.670000017f;   /* SHC cuts decimal constants down: 0.67 would be one bit low */
        break;
    case 2:
        v[0] *= 1.5f;
        v[1] *= 0.670000017f;   /* SHC cuts decimal constants down: 0.67 would be one bit low */
        break;
    case 3:
        v[0] *= 1.6000000239f;
        break;
    case 4:
        break;
    }
    movement_command(1, 3, v[0], 0, o);
    movement_command(2, 4, v[1], v[2], o);
    return;
}

void gauge_clamp(int i, int j, unsigned char side);

/* adds what the hits of the frame put into the gauges to the side's totals */
void gauges_add_frame(FTR *p)
{
    int i;
    int j;
    int unused;
    unsigned char side;
    HITS *q;

    side = (p->id & 12) >> 2;
    q = &p->h;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            if (i == 0) {
                if (game_mode == 13 && network_level_difference(side) >= 5) {
                    q->gauge[i][j] = 0;
                }
                if (!(p->fl[4] & 0x4000000)) {
                    teams[side].gauge[i] += q->gauge[i][j];
                } else if (q->gauge[i][j] <= 0) {
                    teams[side].gauge[i] += q->gauge[i][j];
                }
                q->gauge[i][j] = 0;
            } else {
                if (game_mode == 13 && network_level_difference(side) >= 3) {
                    q->gauge[i][j] = 0;
                }
                teams[side].gauge[i] += q->gauge[i][j];
                q->gauge[i][j] = 0;
            }
            gauge_clamp(i, j, side);
        }
    }
}

/* keeps a gauge's total in range: the power gauge to 112 a stock, with a stock more for each
 * member out (and 560 at most), the other to 224 */
extern unsigned char g_practice_gauges;
extern unsigned char D_009CB277[];
extern unsigned char D_009CB279[];
extern unsigned short scene;
extern int g_network_state;
void gauge_clamp(int i, int j, unsigned char side)
{
    int n;
    short out;

    n = team_members_left(side);
    out = 3 - n;
    if (out <= 0) {
        out = 0;
    }
    switch (i) {
    case 0:
        if (game_mode == 8 && g_practice_gauges >= 2) {
            teams[side].gauge[0] = 560;
        } else if (game_mode == 13 && network_level_difference(side) <= -6) {
            teams[side].gauge[0] = 560;
        } else if (!(g_network_state & 0xFF000000) && game_mode != 8 && game_mode != 6 && game_mode != 7
                && (scene & 0xFF00) != 0x100 && D_009CB277[side] == 1) {
            teams[side].gauge[0] = 560;
        }
        if (teams[side].gauge[0] >= out * 112 + 336) {
            teams[side].gauge[0] = out * 112 + 336;
        }
        if (teams[side].gauge[0] >= 560) {
            teams[side].gauge[0] = 560;
        }
        if (teams[side].gauge[0] <= 0) {
            teams[side].gauge[0] = 0;
        }
        break;
    case 1:
        if (game_mode == 8 && g_practice_gauges > 0) {
            teams[side].gauge[1] = 224;
        } else if (game_mode == 13 && network_level_difference(side) <= -6) {
            teams[side].gauge[1] = 224;
        } else if (!(g_network_state & 0xFF000000) && game_mode != 8 && game_mode != 6 && game_mode != 7
                && (scene & 0xFF00) != 0x100 && D_009CB279[side] == 1) {
            teams[side].gauge[1] = 224;
        }
        if (teams[side].gauge[1] >= 224) {
            teams[side].gauge[1] = 224;
        }
        if (teams[side].gauge[1] <= 0) {
            teams[side].gauge[1] = 0;
        }
        break;
    }
}

extern unsigned char sides_in_play;

/* adds to a side's value at 68, unless both players are machine-driven */
void score_add(unsigned int port, unsigned int n)
{
    if ((sides_in_play & 3) != 3) {
        teams[port].score += n;
    }
}
