/* hitreact.c - how a fighter reacts to a hit: the reaction's row in the table of reactions
 * (by the attack's level, the kind of hit and the fighter's state), the throws that may be
 * escaped, ...
 * From kofxi-atomiswave's src/game/hitreact.c, the same game on another board. */
#include "game/kofxi.h"
#include "game/lib.h"

typedef struct TASK {
    int unk[2];
    void (*func)(struct TASK *t);   /* 8 */
    int unk12;
    void *work;                     /* 16 */
} TASK;

/* a hit, as a fighter keeps it (16 bytes) */
typedef struct {
    unsigned char b0;           /* 0 */
    unsigned char lvl;          /* 1: the attack's level */
    char unk2;
    unsigned char b3;           /* 3 */
    unsigned int id;           /* 4: the attacker's id */
    struct ftr *att;            /* 8: the attacker */
    unsigned char kind;         /* 12: the kind of hit */
    char unk13[3];
} HIT;

/* a fighter, as far as this file reads it */
typedef struct ftr {
    short x;                    /* 0 */
    short y;                    /* 2 */
    char unk4[6];
    short last_x;               /* 10 */
    short last_y;               /* 12 */
    short motion_x;             /* 14 */
    char motion_y[2];
    short cam_x;                /* 18 */
    short w20;                  /* 20 */
    char unk22[2];
    int vx;                    /* 24 */
    char vy[4];
    int l32;                   /* 32 */
    char unk36[4];
    int l40;                   /* 40: where it holds who it carries */
    int l44;                   /* 44 */
    unsigned char b48;          /* 48 */
    unsigned char b49;          /* 49 */
    char unk50[10];
    short base_x;               /* 60 */
    short base_y;               /* 62 */
    int push_x;                /* 64 */
    int push_y;                /* 68 */
    char unk72[8];
    union {
        int l;
        short w;
    } push;                     /* 80: how far it pushes */
    char unk84[56];
    unsigned char flips;        /* 140 */
    char unk141[79];
    unsigned int id;           /* 220: its id */
    char unk224[10];
    unsigned short chr;         /* 234: its character */
    unsigned short action;      /* 236 */
    char last_action[2];
    short new_action;           /* 240: its action */
    unsigned short queued_action; /* 242: the action asked for */
    char queued_action2[2];
    unsigned char asked_state;  /* 246: a state asked for, 255 none */
    unsigned char form;         /* 247 */
    char unk248[268];
    unsigned char doing;        /* 516 */
    char unk517[99];
    char mot[8];                /* 616 */
    unsigned int l624;         /* 624 */
    char unk628[10];
    unsigned char b638;         /* 638 */
    unsigned char b639;         /* 639 */
    unsigned char b640;         /* 640 */
    char unk641[6];
    unsigned char b647;         /* 647 */
    char unk648[2];
    unsigned char b650;         /* 650 */
    char unk651;
    char x652[208];             /* 652 */
    unsigned char b860;         /* 860 */
    unsigned char b861;         /* 861 */
    char unk862;
    unsigned char b863;         /* 863 */
    int l864;                  /* 864 */
    struct ftr *throws_who;     /* 868: who it throws */
    unsigned char throw_row;    /* 872: the throw's row */
    char unk873[3];
    unsigned char is_thrown;    /* 876: 2 while it is thrown */
    unsigned char b877;         /* 877 */
    unsigned char b878;         /* 878 */
    unsigned char attack_row;   /* 879 */
    int l880;                  /* 880 */
    struct ftr *thrown_by;      /* 884: who throws it */
    unsigned char b888;         /* 888: its kind */
    char unk889[3];
    short w892;                 /* 892 */
    short w894;                 /* 894 */
    char unk896;
    unsigned char b897;         /* 897 */
    char unk898[24];
    short w922;                 /* 922 */
    short w924;                 /* 924 */
    char unk926[6];
    unsigned short w932;        /* 932 */
    char unk934[230];
    unsigned int fl[3];        /* 1164 */
    unsigned int fl2[3];       /* 1176 */
    char unk1188[22];
    short w1210;                /* 1210 */
    short w1212;                /* 1212 */
    char unk1214[6];
    short w1220;                /* 1220 */
    char unk1222[37];
    unsigned char b1259;        /* 1259 */
    char unk1260[4];
    unsigned char round_flags;  /* 1264: 128 out of the round */
    char unk1265[27];
    short w1292;                /* 1292 */
    char unk1294[2];
    int l1296;                 /* 1296 */
    char unk1300[4];
    struct ftr *hit_by;         /* 1304: who hit it */
    struct ftr *opponent;       /* 1308 */
    HIT h;                      /* 1312: the hit it takes */
    unsigned int throw_flags;  /* 1328 */
    unsigned short w1332;       /* 1332 */
    char unk1334[2];
    unsigned int l1336;        /* 1336 */
    short w1340;                /* 1340 */
    char unk1342[2];
    unsigned char b1344;        /* 1344 */
    char unk1345[3];
    int l1348[6];              /* 1348 */
    unsigned char b1372;        /* 1372 */
    char unk1373[3];
    int l1376[6];              /* 1376 */
    char unk1400[4];
    char b1404;                 /* 1404 */
    char b1405;                 /* 1405 */
    char b1406;                 /* 1406 */
    unsigned char b1407;                 /* 1407 */
    char unk1408[2];
    short w1410;                /* 1410 */
    char unk1412[88];
    struct {
        char unk0[28];
        TASK *t28;              /* 28 */
    } *own_task;                /* 1500 */
    char unk1504[12];
    short offset_x;             /* 1516 */
    short offset_y;             /* 1518 */
    char unk1520[8];
    char x1528[4];              /* 1528 */
} FTR;

/* a team member (team.c) */
typedef struct {
    char unk0[12];
    short stun;                 /* 12: its stun gauge */
    short guard;                /* 14: its guard gauge */
    char unk16[8];
    unsigned char b24;          /* 24 */
    unsigned char b25;          /* 25 */
    char unk26[6];
} MEMBER;

/* a player's slot (team.c) */
typedef struct {
    char unk0[5];
    unsigned char members;       /* 5 */
    char won[1];
    unsigned char hits;          /* 7 */
    char unk8[4];
    unsigned int flags;          /* 12 */
    char unk10[24];
    unsigned char order[3];      /* 40 */
    char unk2B[61];
    TASK *side_task;             /* 88 */ /* +0x68 here */
    TASK *controls[3];           /* 92 */ /* +0x6C here */
    TASK *tasks[3];              /* 104 */ /* +0x78 here */
    char unk84[36];
    TASK *helpers[6];            /* 152 */ /* +0xA8 here */
    char bullet_controls[64];
    TASK *t208[8];               /* 208 */ /* +0x100 here */
    char unk120[44];
    MEMBER team[3];              /* 252 */ /* +0x14C here */
    char unk1AC[156];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */
extern PLAYER teams[4];

unsigned char rival_side_of(unsigned int id);
FTR *rival_of(unsigned int id);
extern short *g_reaction_table;               /* the table of reactions */

void practice_life_after_hit(void);

extern unsigned char g_game_settings;

unsigned char practice_counter_reaction(FTR *p, HIT *h, unsigned char k);

void throw_reaction_flags(FTR *p)
{
    p->fl[2] &= ~0x7E0000;
    p->fl[2] |= 0x60000;
}

void hitreact_nothing(FTR *p)
{
    p;
}

/* the flags of a throw that was escaped */
void throw_escape_flags(FTR *p)
{
    FTR *q;

    q = p->hit_by;
    if (p->throw_flags & 1024) {
        p->fl[2] |= 5632;
    } else if (p->throw_flags & 2048) {
        p->fl[2] |= 6656;
    }
}

void hit_marks_clear(FTR *p)
{
    p->b860 = 0;
    p->b861 = 0;
    p->b863 = 0;
    p->is_thrown = 0;
    p->b877 = 0;
    p->attack_row = 0;
}

/* a throw of the commands 28 to 30: escaped (it marks the fighter) or not (kind 2) */
short reaction_to_throw(FTR *p, HIT *h)
{
    unsigned char c;
    short r;
    FTR *q;

    r = -1;
    q = p->hit_by;
    c = h->kind;
    switch (c -= 28) {
    case 0:
        if (q->b640 & 128) {
            h->kind = 2;
        } else {
            p->throw_flags |= 1024;
        }
        break;
    case 1:
        if (q->b640 & 64) {
            h->kind = 2;
        } else {
            p->throw_flags |= 1024;
        }
        break;
    case 2:
        p->throw_flags |= 2048;
        break;
    }
    practice_life_after_hit();
    return r;
}

/* 1 if a fighter may escape the throw of the commands 28 to 30 */
short throw_can_escape(FTR *p, FTR *q, unsigned char c)
{
    short r;

    r = 0;
    switch (c -= 28) {
    case 0:
        if (!(q->b640 & 128)) {
            r = 1;
        }
        break;
    case 1:
        if (!(q->b640 & 64)) {
            r = 1;
        }
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}

#ifdef KOFXI_PORT
int training_counter(int side, const void *who);                /* port/src/training.c */
#endif

/* the reaction to a hit: its row in the table, by level (32 to 111), kind and state */
short reaction_from_table(FTR *p, HIT *h)
{
    unsigned short c;
    unsigned char k;
    unsigned char n;
    short u;
    unsigned short v;
    FTR *q;
    

    u = 0;
    v = 0;
    c = h->lvl;
    p->throw_flags &= ~0x10000;
    if (c < 32) {
        return -1;
    }
    if (c >= 112) {
        goto out;           /* a jump to the next line: SHC keeps the bra */
out:
        return -1;
    }
    v = c * 60;
    c = h->kind;
    if (c >= 7 && c <= 14) {
        if (c == 10 || c == 14) {
            switch ((p->l1336 & 0xF0000) >> 16) {
            case 2:
            case 6:
                v += 9;
                break;
            case 3:
            case 7:
                v += 12;
                break;
            default:
                v += 9;
                break;
            }
            if (p->round_flags & 128) {
                v += 2;
            } else if (p->round_flags & 64) {
                v += 1;
            }
            return g_reaction_table[(unsigned short)v];
        }
        if (c >= 11) {
            c = 5;
        } else {
            c = 2;
        }
    }
    k = c;
    if (k < 5) {
        practice_life_after_hit();
        n = practice_counter_reaction(p, h, k);
        PORT_ONLY(if ((n == 1 || n == 2) && training_counter((p->id & 12) >> 2, p)) n += 2;)
        if (n == 3 || n == 4) {
            p->throw_flags |= 0x10000;
            teams[rival_side_of(p->id)].flags |= 4;
            q = p->hit_by;
            q->fl[2] |= 0x400000;
        }
        v += (n - 1) * 15;
        if (p->round_flags & 128) {
            v += 5;
            return g_reaction_table[(unsigned short)v];
        }
        if (p->round_flags & 64) {
            v += 4;
            return g_reaction_table[(unsigned short)v];
        }
        if (p->hit_by->fl[1] & 4096) {
            v += 2;
        }
        if (p->fl[0] & 8) {
            v += 1;
        }
        return g_reaction_table[(unsigned short)v];
    } else {
        n = practice_counter_reaction(p, h, k);
        PORT_ONLY(if (n == 5 && training_counter((p->id & 12) >> 2, p)) n = 6;)
        if (n == 6) {
            v += 30;
            p->throw_flags |= 0x10000;
            teams[rival_side_of(p->id)].flags |= 4;
            q = p->hit_by;
            q->fl[2] |= 0x400000;
        }
        v += 6;
        if (p->round_flags & 128) {
            v += 2;
        } else if (p->round_flags & 64) {
            v += 1;
        }
        return g_reaction_table[(unsigned short)v];
    }
    return -1;
}

/* the reaction to a hit: the throws of the commands 27 to 31 first, then the table */
short reaction_to_hit(FTR *p, HIT *h)
{
    unsigned char c;
    short r;

    r = -1;
    c = h->kind;
    if (c >= 27 && c <= 31) {
        r = reaction_to_throw(p, h);
    }
    if (!(p->throw_flags & 3072)) {
        r = reaction_from_table(p, h);
    }
    return r;
}

/* the hit of a fighter that is let go: its member hits it, kind 5 */
void hit_by_own_member(FTR *p)
{
    FTR *m;
    HIT *h;

    h = &p->h;
    m = rival_of(p->id);
    h->b0 = 1;
    h->lvl = 53;
    h->b3 = 0;
    h->att = m;
    h->id = m->id;
    h->kind = 5;
    if (!p->hit_by) {
        p->hit_by = m;
    }
    if (!p->opponent) {
        p->opponent = m;
    }
}

short team_life(unsigned char side);
TASK *member_task_of(unsigned int id);
TASK *rival_task_of_as2(unsigned int id);
void effect_code_start(int code, int a, ...);   /* send a message to the game */
void sound_play(int n, FTR *p);
int pad_of(int id);
short pad_read(int port, int which);
int motion_set_end_flag(void *mot, int on);

/* a slow-down, per side (memstate.c) */
typedef struct {
    char on;                    /* 0 */
    char unk1[15];
    int l16;                   /* 16 */
    char unk20[16];
} SLOWDOWN;
extern SLOWDOWN g_dark_sides[4];
extern unsigned char D_0092F35A_2;        /* the board's setting: 1 = the round ends with the last member */
extern unsigned int g_round_flags;

/* the reaction that ends a member (out of the round), a stun, a guard crush or a dizzy */
short reaction_ending(FTR *p)
{
    int u12;
    short r;
    char c;
    unsigned short w;
    int k;

    r = -1;
    if ((p->round_flags & 128)) {
        if (!(p->fl[2] & 0x10000)) {
            if (D_0092F35A_2 == 0) {
                if (!(team_life((p->id & 12) >> 2) + teams[(p->id & 12) >> 2].members)) {
                    g_round_flags |= 128;
                }
            } else {
                g_round_flags |= 128;
            }
            if (!p->h.att) {
                hit_by_own_member(p);
            }
            k = 271;
            g_dark_sides[rival_side_of(p->id)].l16 = k;
            effect_code_start(262, (int)rival_task_of_as2(p->id), (unsigned short)k >> 16, (unsigned short)k);
            sound_play(767, p);
            p->fl[2] |= 0x10000;
            if ((p->fl[2] & 3072) && p->y >= 672) {
                if (p->fl[0] & 28) {
                    r = 302;
                    p->w1292 = r;
                } else {
                    r = 301;
                    p->w1292 = r;
                }
                return r;
            } else if (p->h.lvl >= 111) {
                if (p->w1292 < 304) {
                    r = 322;
                    p->w1292 = r;
                }
                return r;
            }
            r = reaction_to_hit(p, &p->h);
            p->w1292 = r;
            return r;
        }
    }
    if ((p->round_flags & 64)) {
        if (!(p->fl[2] & 256)) {
            if (!p->h.att) {
                hit_by_own_member(p);
            }
            teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].stun = 112;
            p->w1210 = 240;
            p->w1212 = 0;
            p->fl[2] |= 256;
            r = reaction_from_table(p, &p->h);
            p->w1292 = r;
            p->w1410 = 300;
            p->w922 = 600;
            return r;
        }
    }
    if ((p->fl[2] & 384) == 384) {
#ifdef KOFXI_PORT                       /* PRACTICE, STUN RECOVERY: port/src/practice.c */
        int port_practice_stun(int side, int left);
        if ((k = port_practice_stun((p->id & 12) >> 2, p->w1410))) {
            motion_set_end_flag(&p->mot[0], 1);
            p->w1410 -= k;
        }
#endif
        if (w = pad_read(pad_of(p->id), 2)) {
            motion_set_end_flag(&p->mot[0], 1);
            p->w1410 -= 4;
        }
        if (g_round_flags & 0x10100) {
            p->w1410 = 0;
        }
        if (p->w1410-- < 0) {
            p->w1410 = -1;
            p->round_flags &= 191;
            p->fl[2] &= ~256;
            p->fl[2] &= ~128;
            return 0;
        }
    }
    if ((p->round_flags & 32)) {
        if (!(p->fl[2] & 32)) {
            teams[(p->id & 12) >> 2].flags |= 1;
            teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].guard = 112;
            p->w1220 = 0;
            if (p->y >= 672) {
                p->fl[2] |= 32;
                r = 292;
            } else {
                r = 322;
            }
            p->w1292 = r;
            p->round_flags &= 223;
            effect_code_start(257, (int)member_task_of(p->id), p->w892, p->w894, p->b897, 1);
            return r;
        }
    }
    return -1;
}

/* the members' states, one work per side */
typedef struct {
    unsigned char side;         /* 0 */
    unsigned char cnt[3];       /* 1: counts the states */
    unsigned char cur[3];       /* 4: the state */
    unsigned char prev[3];      /* 7: the state before */
    unsigned char next[3];      /* 10: the state asked for, 255 none */
    unsigned char ask1[3];      /* 13 */
    unsigned char ask2[3];      /* 16 */
    unsigned char b19;          /* 19 */
    short w20;                  /* 20 */
    unsigned char b22;          /* 22 */
    char unk23;
    short w24;                  /* 24 */
    short w26;                  /* 26 */
    short w28;                  /* 28 */
} MEMSTATE;

/* the state a fighter goes to after a hit (from the member's state, or the one it asked for) */
unsigned char state_after_hit(FTR *p)
{
    MEMSTATE *q;
    unsigned char side;
    unsigned char mem;
    unsigned char c;

    side = (p->id & 12) >> 2;
    mem = (p->id & 48) >> 4;
    q = teams[side].side_task->work;
    if (p->asked_state == 255) {
        c = q->cur[mem];
    } else {
        c = p->asked_state;
        p->asked_state = 255;
    }
    switch (c) {
    case 0:
    case 2:
    case 3:
    case 10:
    case 12:
        c = 2;
        break;
    case 1:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
    case 13:
    default:
        break;
    }
    return c;
}

/* puts a fighter in the state 0 for a few frames after a hit (or takes it out of it) */
void hit_stop_set(FTR *p, unsigned char a, unsigned char b)
{
    switch (a) {
    case 0:
        if (p->fl[2] & 0x08000000) {
            p->asked_state = p->b1407;
        }
        p->l624 &= ~0x600;
        p->fl[2] &= ~0x08000000;
        break;
    default:
        if (b) {
            p->l624 &= ~0x600;
            if (b & 64) {
                p->b1406 = 0;
                p->l624 |= 1024;
            } else if (b & 12) {
                p->b1406 = 1;
            } else if (b & 3) {
                p->b1406 = 1;
            } else if (b & 48) {
                p->b1406 = 1;
            } else {
                p->b1406 = 1;
                p->l624 |= 1024;
            }
            p->fl[2] |= 0x08000000;
            p->b1407 = state_after_hit(p);
            if (p->b1407 == 0) {
                p->b1407 = 2;
            }
            p->asked_state = 0;
            if (!p->b1406) {
                p->l624 |= 512;
                p->b1406 = -1;
            }
        } else {
            p->l624 &= ~0x600;
            p->fl[2] |= 0x08000000;
            p->l624 |= 1024;
            p->b1407 = state_after_hit(p);
            if (p->b1407 == 0) {
                p->b1407 = 2;
            }
            p->asked_state = 0;
            if (!p->b1406) {
                p->l624 |= 512;
                p->b1406 = -1;
            }
        }
        break;
    }
}

/* character 38's message when it is hit in the state 1 */
void character38_message(FTR *p, unsigned char c)
{
    if (p->chr == 38 && c == 1) {
        effect_code_start(224, (int)member_task_of(p->id), 0, 120);
    }
    p->form = 0;
}

void fighter_voice_clear(FTR *p);
void fighter_leave(FTR *p);
void player_count_round(FTR *p, int win);
void depth_set_row(unsigned int id, int b);
void fighter_note_entrance(FTR *p);
void command_becomes(FTR *p, unsigned short m);
short throw_row(FTR *p, char a, unsigned char b, unsigned short *out);
short throw_row_of_thrown(FTR *p, char a, unsigned char b, unsigned short *out);
void throw_state_clear(FTR *p);
void fighter_mark_flags(FTR *p);
void fighter_link(FTR *p, unsigned short fl);

/* a throw: the one thrown takes its action from the thrower's table and is linked to it; the
 * thrower takes its own action */
short throw_begin(FTR *p)
{
    unsigned short f;
    short r;
    FTR *q;
    unsigned char c;

    f = 0;
    r = -1;
    if (p->is_thrown == 2) {
        q = p->thrown_by;
        p->fl2[0] &= ~3072;
        fighter_voice_clear(p);
        c = p->form;
        fighter_leave(p);
        p->queued_action = 0xFFFF;
        p->l624 &= ~0x124800;
        p->hit_by = q;
        p->opponent = q;
        if (p->w932 & 512) {
            p->w932 |= 256;
        }
        r = throw_row_of_thrown(p->opponent, 1, p->b877, &f);
        if (!(f & 512)) {
            if (p->b878 & 64) {
                p->flips &= 253;
            } else {
                p->flips |= 2;
            }
        }
        p->throw_flags &= ~0x100000;
        if (p->b877 == 1) {
            p->throw_flags |= 0x100000;
        }
        p->w1292 = r;
        if (r != -1) {
            hitreact_nothing(p);
            character38_message(p, c);
        }
        p->throw_flags |= 1;
        p->b1406 = 0;
        p->b1405 = 0;
        hit_stop_set(p, p->b1405, 0);
        hit_marks_clear(p);
        p->w1332 = f & ~0x40;
        fighter_link(p, p->w1332);
        player_count_round(q, 1);
        depth_set_row(p->id, 1);
        p->b650 = 0;
        return r;
    } else if (p->b860 == 2) {
        q = p->throws_who;
        if (!(q->id & 768)) {
            hit_marks_clear(p);
            return -1;
        }
        fighter_note_entrance(p);
        throw_state_clear(p);
        p->hit_by = q;
        p->opponent = q;
        depth_set_row(p->id, 0);
        p->b650 = 0;
        if ((r = throw_row(p, 1, p->throw_row, &f)) != -1) {
            fighter_mark_flags(p);
            command_becomes(p, r);
        }
        p->b1406 = 0;
        p->b1405 = 0;
        hit_stop_set(p, p->b1405, 0);
        hit_marks_clear(p);
        return r;
    }
    return -1;
}

void syMemCopy(void *d, void *s, unsigned int n);
void links_clear(void);
int throw_command_kind(FTR *p, unsigned char c);
int attack_strength_value(FTR *p, int which, int k);
void fighter_check_facing(FTR *p);
char fighter_faces_away(FTR *p);
void hit_damage(FTR *p, unsigned char kind);
void palette_request(void *a, int b, int c);
void shake_start(void *s, int k);

/* a fighter takes the hit kept for it, or ends the throw it makes */
short hit_take(FTR *p)
{
    unsigned short w = 0;
    short r = -1;
    int n;
    unsigned char s2;
    unsigned char s1;
    int t;
    FTR *q;
    FTR *a;
    unsigned char lvl;
    unsigned char tbl[8] = {0, 1, 2, 0, 0, 1, 2, 0};

    p->b1259 = 0;
    if (p->b860 == 1) {
        fighter_note_entrance(p);
    }
    if (p->is_thrown == 1) {
        q = p->thrown_by;
        p->fl2[0] &= ~0xC00;
        fighter_voice_clear(p);
        lvl = p->form;
        p->b877 &= 127;
        syMemCopy(&p->h, &p->is_thrown, 16);
        p->hit_by = q;
        if (p->b878 & 32) {
            p->b1259 = 1;
        }
        if (p->b877 != 111) {
            fighter_leave(p);
            p->queued_action = 0xFFFF;
            p->l624 &= 0xFFEDB7FF;
        }
        switch (p->b878 & 3) {
        case 0:
            p->throw_flags &= ~192;
            p->flips &= 127;
            break;
        case 1:
            p->throw_flags |= 64;
            break;
        case 2:
            p->throw_flags |= 128;
            break;
        case 3:
            p->flips |= 128;
            break;
        }
        if (p->b877 != 111) {
            if (p->b878 & 4) {
                p->throw_flags |= 256;
            }
            s1 = p->flips & 2;
            s2 = q->flips & 2;
            if (s1 == s2) {
                if (p->flips & 128) {
                    p->flips &= 127;
                } else {
                    p->flips |= 128;
                }
            }
            p->b1406 = 1;
        }
        if (q->b647 & 1) {
            p->fl2[1] |= 0x20000000;
        } else {
            p->fl2[1] &= ~0x20000000;
        }
        if (p->b877 >= 112) {
            a = rival_of(p->id);
            if (p->b860 == 1) {
                if (p->l864 == p->l880) {
                    p->b877 = 48;
                    syMemCopy(&p->h, &p->is_thrown, 16);
                    links_clear();
                }
            }
        }
        if (p->b877 >= 112) {
            p->opponent = q;
            switch ((unsigned char)throw_command_kind(p->opponent, p->b888)) {
            case 0:
                r = throw_row_of_thrown(p->opponent, 0, p->b877 - 112, &w);
                if (!(w & 512)) {
                    if (p->flips & 128) {
                        p->flips &= 127;
                    }
                    if (p->b878 & 64) {
                        p->flips &= 253;
                    } else {
                        p->flips |= 2;
                    }
                }
                p->w1292 = r;
                break;
            case 1:
            case 2:
                p->throw_flags |= 1024;
                break;
            case 3:
                p->throw_flags |= 2048;
                break;
            default:
                break;
            }
            p->b1405 = attack_strength_value(p, 0, 0);
            p->w922 += 2;
        } else if (p->b877 == 111) {
            r = -1;
            p->throw_flags |= 4096;
            p->b1405 = 0;
        } else {
            r = reaction_to_hit(p, (HIT *)&p->is_thrown);
            p->w1292 = r;
            p->b1405 = attack_strength_value(p, 0, 1);
        }
        if (p->throw_flags & 1024) {
            fighter_check_facing(p);
            if (fighter_faces_away(p)) {
                if (p->flips & 128) {
                    p->flips &= 127;
                } else {
                    p->flips |= 128;
                }
            }
            throw_escape_flags(p);
            hit_damage(p, 1);
            p->b1406 = 1;
            p->b1405 = attack_strength_value(p, 0, 2);
            hit_stop_set(p, p->b1405, 0);
            hit_marks_clear(p);
            p->w1332 = 0;
            fighter_link(p, p->w1332);
            if (!(p->b878 & 16)) {
                effect_code_start(257, (int)member_task_of(p->id), p->w892, p->w894, p->b897, 0);
            }
            return r;
        }
        if (p->throw_flags & 2048) {
            p->flips &= 127;
            throw_escape_flags(p);
            hit_damage(p, 2);
            p->b1406 = 0;
            p->b1405 = attack_strength_value(p, 0, 0);
            hit_stop_set(p, p->b1405, 0);
            hit_marks_clear(p);
            if (!(p->b878 & 16)) {
                if (q->own_task) {
                    t = (int)q->own_task;
                } else {
                    t = (int)rival_task_of_as2(p->id);
                }
                effect_code_start(257, t, p->w892, p->w894, p->b897, 0);
            }
        } else {
            if (r != -1) {
                throw_escape_flags(p);
                character38_message(p, lvl);
                teams[(q->id & 12) >> 2].hits++;
            }
            player_count_round(q, 0);
            depth_set_row(p->id, 1);
            p->b650 = 0;
            if (p->throw_flags & 4096) {
                hit_damage(p, 0);
                p->b1405 = 0;
                hit_stop_set(p, p->b1405, 0);
                hit_marks_clear(p);
                if (n = (unsigned char)((q->b639 & 240) >> 4)) {
                    palette_request(&p->x652[0], 1, ((q->b639 & 240) >> 4) + 1);
                    effect_code_start(258, (int)member_task_of(p->id), n);
                } else {
                    palette_request(&p->x652[0], 1, 0);
                }
            } else {
                hit_damage(p, 0);
                hit_stop_set(p, p->b1405, w);
                hit_marks_clear(p);
                n = (unsigned char)((q->b639 & 240) >> 4);
                if (p->b1405) {
                    p->w1332 = w;
                } else {
                    p->w1332 = w & ~0x40;
                }
                fighter_link(p, p->w1332);
                if (!(p->b878 & 8)) {
                    if (q->own_task) {
                        t = (int)q->own_task;
                    } else {
                        t = (int)rival_task_of_as2(p->id);
                    }
                    effect_code_start(256, t, p->w892, p->w894, p->b897, (q->b638 & 112) >> 4, (unsigned char)n);
                }
                if (n = (unsigned char)n) {
                    palette_request(&p->x652[0], 1, ((q->b639 & 240) >> 4) + 1);
                    effect_code_start(258, (int)member_task_of(p->id), n);
                } else {
                    palette_request(&p->x652[0], 1, 0);
                }
                if (p->b1405) {
                    shake_start(p->x1528, tbl[p->b897]);
                }
            }
            return r;
        }
    }
    if (p->b860 == 1) {
        q = p->throws_who;
        if (!(q->id & 768)) {
            hit_marks_clear(p);
            return -1;
        }
        if (p->b647 & 2) {
            p->fl2[1] &= ~0x10000000;
        } else {
            p->fl2[1] |= 0x10000000;
        }
        p->l624 &= ~0x600;
        p->hit_by = q;
        depth_set_row(p->id, 0);
        p->b650 = 0;
        p->b1406 = 0;
        p->throw_row &= 127;
        if (p->throw_row != 111) {
            if (p->throw_row >= 112) {
                p->opponent = p->throws_who;
                switch ((unsigned char)throw_command_kind(p, p->b861)) {
                case 0:
                    r = throw_row(p, 0, p->throw_row - 112, &w);
                    break;
                default:
                    break;
                }
            }
            throw_reaction_flags(p);
            if (!throw_can_escape(p->throws_who, p, p->b861)) {
                p->fl[2] |= 0x80000;
                if (p->throw_row >= 112) {
                    p->w922++;
                }
            }
            p->b1405 = attack_strength_value(p, 1, 0);
            hit_stop_set(p, p->b1405, 0);
        }
        hit_marks_clear(p);
        return r;
    }
    return -1;
}

/* turns a fighter and the one it holds round, once */
short held_turn_once(FTR *p)
{
    FTR *q;

    if (p->throw_flags & 0x100000) {
        q = p->opponent;
        if (q) {
            if (q->fl2[1] & 0x20000) {
                if (p->flips & 2) {
                    p->flips &= 253;
                } else {
                    p->flips |= 2;
                }
                if (q->flips & 2) {
                    q->flips &= 253;
                } else {
                    q->flips |= 2;
                }
                q->fl2[1] &= ~0x20000;
            }
        }
    }
    return -1;
}

unsigned char fighter_is_gone(FTR *p);
void gauges_frame(FTR *p);
void reaction_script_next(FTR *p, int on);

/* a fighter's frame of reactions: drops who left, turns it round, the throws, the hits */
short reactions_frame(FTR *p)
{
    FTR *o;
    short r = -1;
    short k;

    o = p;
    if (fighter_is_gone(o->hit_by)) {
        o->hit_by = 0;
    }
    if (fighter_is_gone(o->opponent)) {
        o->opponent = 0;
    }
    if (o->throw_flags & 0x40000) {
        if (o->flips & 128) {
            o->flips &= 127;
        } else {
            o->flips |= 128;
        }
        o->throw_flags &= ~0x40000;
    }
    if (o->throw_flags & 0x80000) {
        if (o->flips & 2) {
            o->flips &= 253;
        } else {
            o->flips |= 2;
        }
        o->throw_flags &= ~0x80000;
    }
    if (!(o->fl[2] & 0x08000000)) {
        reaction_script_next(o, 1);
    }
    if ((k = throw_begin(o)) != -1) {
        r = k;
        o->fl2[1] &= ~0x40000000;
        if (!g_game_settings) {
            if (o->fl[0] & 0x1000000) {
                o->fl2[1] |= 0x40000000;
            } else if (o->fl[0] & 0x2000000) {
                o->fl2[1] |= 0x40000000;
            } else if (o->action == 293) {
                o->fl2[1] |= 0x40000000;
            }
        }
    }
    if ((k = hit_take(o)) != -1) {
        r = k;
    }
    gauges_frame(o);
    if ((k = reaction_ending(o)) != -1) {
        r = k;
    }
    return r;
}

short motion_is_over(void *x);

int reaction_zero(FTR *p)
{
    return 0;
}

int step_ends_motion(FTR *p)
{
    return motion_is_over(&p->mot[0]);
}

int step_ends_motion_rival(FTR *p)
{
    FTR *q;

    q = p->opponent;
    if (!q) {
        return 1;
    }
    return motion_is_over(&q->mot[0]);
}

int step_ends_hit(FTR *p)
{
    if (p->fl2[0] & 32) {
        return 1;
    }
    return 0;
}
