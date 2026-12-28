/* bullet.c - the fighters' bullets and effects: copies of a fighter with tasks of their own,
 * the slots each side keeps for them, and what a bullet does when it is thrown or hit
 * @base 8C0B08A0 */
#include "kofxi.h"

typedef struct TASK {
    long unk[2];
    void (*func)(struct TASK *t);   /* 8 */
    long unk12;
    void *work;                     /* 16 */
} TASK;

/* a hit, as a fighter keeps it (16 bytes) */
typedef struct {
    unsigned char b0;           /* 0 */
    unsigned char lvl;          /* 1: the attack's level */
    char unk2;
    unsigned char b3;           /* 3 */
    unsigned long id;           /* 4: the attacker's id */
    struct ftr *att;            /* 8: the attacker */
    unsigned char kind;         /* 12: the kind of hit */
    char unk13[3];
} HIT;

/* a fighter, as far as this file reads it */
typedef struct ftr {
    short x;                    /* 0 */
    short y;                    /* 2 */
    float z;                    /* 4 */
    char b8;                    /* 8 */
    char unk9;
    short last_x;               /* 10 */
    short last_y;               /* 12 */
    short motion_x;             /* 14 */
    char motion_y[2];
    short cam_x;                /* 18 */
    short w20;                  /* 20 */
    char unk22[2];
    long vx;                    /* 24 */
    long vy;                    /* 28 */
    long l32;                   /* 32 */
    char unk36[4];
    long l40;                   /* 40: where it holds who it carries */
    long l44;                   /* 44 */
    unsigned char b48;          /* 48 */
    unsigned char b49;          /* 49 */
    char unk50[10];
    short base_x;               /* 60 */
    short base_y;               /* 62 */
    long push_x;                /* 64 */
    long push_y;                /* 68 */
    long frac_x;                /* 72 */
    long frac_y;                /* 76 */
    union {
        long l;
        short w;
    } push;                     /* 80: how far it pushes */
    char unk84[56];
    unsigned char flips;        /* 140 */
    char unk141[3];
    float scale_x;              /* 144 */
    float scale_y;              /* 148 */
    char unk152[4];
    long l156;                  /* 156 */
    long l160;                  /* 160 */
    long l164;                  /* 164 */
    long l168;                  /* 168 */
    long l172;                  /* 172 */
    char unk176[4];
    long l180[4];               /* 180 */
    long l196[4];               /* 196 */
    short w212;                 /* 212 */
    short w214;                 /* 214 */
    char b216;                  /* 216 */
    char b217;                  /* 217 */
    char unk218[2];
    unsigned long id;           /* 220: its id */
    char unk224[4];
    unsigned long l228;         /* 228 */
    char unk232[2];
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
    unsigned long l624;         /* 624 */
    char unk628[10];
    unsigned char b638;         /* 638 */
    unsigned char b639;         /* 639 */
    unsigned char b640;         /* 640 */
    char unk641[6];
    unsigned char b647;         /* 647 */
    char unk648[2];
    unsigned char b650;         /* 650 */
    char unk651;
    char x652[6];               /* 652 */
    unsigned short w658;        /* 658 */
    char unk660[4];
    char b664;                  /* 664 */
    char unk665[3];
    struct {
        char unk0[24];
        char x24[16];
    } x668[3];                  /* 668 */
    char unk788[72];
    unsigned char b860;         /* 860 */
    unsigned char b861;         /* 861 */
    char unk862;
    unsigned char b863;         /* 863 */
    long l864;                  /* 864 */
    struct ftr *throws_who;     /* 868: who it throws */
    unsigned char throw_row;    /* 872: the throw's row */
    char unk873[3];
    unsigned char is_thrown;    /* 876: 2 while it is thrown */
    unsigned char b877;         /* 877 */
    unsigned char b878;         /* 878 */
    unsigned char attack_row;   /* 879 */
    long l880;                  /* 880 */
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
    unsigned long fl[3];        /* 1164 */
    unsigned long fl2[3];       /* 1176 */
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
    unsigned short *pc;         /* 1296: the script's next word */
    char b1300;                 /* 1300 */
    char unk1301[3];
    struct ftr *hit_by;         /* 1304: who hit it */
    struct ftr *opponent;       /* 1308 */
    HIT h;                      /* 1312: the hit it takes */
    unsigned long throw_flags;  /* 1328 */
    unsigned short w1332;       /* 1332 */
    char unk1334[2];
    unsigned long l1336;        /* 1336 */
    short w1340;                /* 1340 */
    char unk1342[2];
    unsigned char b1344;        /* 1344 */
    char unk1345[3];
    long (*t1348[6])(struct ftr *p); /* 1348: the tests that end the step */
    unsigned char b1372;        /* 1372 */
    char unk1373[3];
    long (*t1376[6])(struct ftr *p); /* 1376: the same, for the one it holds */
    char unk1400[4];
    char b1404;                 /* 1404 */
    char b1405;                 /* 1405 */
    char b1406;                 /* 1406 */
    unsigned char b1407;        /* 1407 */
    char unk1408[2];
    short w1410;                /* 1410 */
    char unk1412[2];
    char b1414;                 /* 1414 */
    char unk1415[21];
    unsigned char b1436;        /* 1436 */
    char unk1437[7];
    unsigned long l1444;        /* 1444 */
    char unk1448[52];
    struct {
        char unk0[28];
        TASK *t28;              /* 28 */
    } *own_task;                /* 1500 */
    unsigned short end_flags;   /* 1504 */
    unsigned short w1506;       /* 1506 */
    unsigned char slot;         /* 1508 */
    char unk1509[7];
    short offset_x;             /* 1516 */
    short offset_y;             /* 1518 */
    char b1520;                 /* 1520 */
    char helper_slot;           /* 1521 */
    char unk1522[2];
    struct ftr *p1524;          /* 1524 */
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
    unsigned char members;      /* 5 */
    unsigned char won;          /* 6 */
    unsigned char hits;         /* 7 */
    char unk8[4];
    unsigned long flags;        /* 12 */
    char unk16[2];
    unsigned short script_flags; /* 18 */
    char unk20[20];
    unsigned char order[3];     /* 40 */
    char unk43[41];
    TASK *floor_task;           /* 84 */
    TASK *side_task;            /* 88 */
    TASK *controls[3];          /* 92 */
    TASK *tasks[3];             /* 104 */
    char unk116[36];
    TASK *helpers[6];           /* 152 */
    TASK *bullet_controls[8];   /* 176: the partners' tasks */
    TASK *bullets[8];           /* 208 */
    char afterimages[12];
    MEMBER team[3];             /* 252 */
    char unk348[156];
} PLAYER;
extern PLAYER g_teams[4];

extern unsigned long g_round_flags;
FTR *rival_of(unsigned long id);


extern unsigned long g_round_flags;
TASK *member_task_of(unsigned long id);
void action_start(FTR *p);
void depth_set_row(unsigned long id, long b);

void fighter_note_entrance(FTR *p);
void throw_state_clear(FTR *p);
void throw_escape_flags(FTR *p);
void hit_marks_clear(FTR *p);
void throw_reaction_flags(FTR *p);
long throw_command_kind(FTR *p, long c);
short throw_row(FTR *p, long a, long b, unsigned short *out);
#ifdef KOFXI_PORT             /* what it is; SHC gives the ROM's code with the other */
short throw_can_escape(FTR *p, FTR *q, long c);
#else
long throw_can_escape(FTR *p, FTR *q, long c);
#endif
void action_start_own(FTR *p);
void helper_action_start(FTR *p);
void sound_play(long n, FTR *p);
void partner_hand_over(unsigned long id, unsigned short k, unsigned long id2);
void bullet_control_end(TASK *t);

/* a partner's frame of throws: the one it takes, the one it makes */
void partner_throws_frame(FTR *p)
{
    unsigned short w = 0;
    short r = -1;
    FTR *q;
    FTR *o;
    unsigned short k;

    if (p->b860 == 1) {
        fighter_note_entrance(p);
    }
    if (p->is_thrown == 1) {
        throw_state_clear(p);
        p->hit_by = p->thrown_by;
        k = p->b877 & 127;
        throw_escape_flags(p);
        o = p->hit_by;
        p->b1520--;
        p->fl[2] |= 1;
        p->throw_flags |= 1;
        hit_marks_clear(p);
        p->w1332 = w;
        return;
    }
    if (p->b860 == 1) {
        throw_state_clear(p);
        p->hit_by = p->throws_who;
        depth_set_row(p->id, 0);
        p->b650 = 0;
        o = p->hit_by;
        k = p->b861 & 127;
        if (p->throw_row >= 112) {
            p->opponent = p->throws_who;
            switch (throw_command_kind(p, p->b861)) {
            case 0:
                r = throw_row(p, 0, p->throw_row - 112, &w);
                if (r != -1) {
                    switch ((w & 0xC000) >> 14) {
                    case 0:
                        q = g_teams[(p->id & 12) >> 2].tasks[(p->id & 48) >> 4]->work;
                        q->new_action = r;
                        action_start(q);
                        break;
                    case 1:
                        p->new_action = r;
                        action_start_own(p);
                        break;
                    case 2:
                        p->new_action = r;
                        action_start_own(p);
                        break;
                    case 3:
                        p->new_action = r;
                        helper_action_start(p);
                        break;
                    }
                }
                break;
            default:
                break;
            }
        } else if (k >= 24 && k <= 27) {
            if (p->flips & 2) {
                p->flips &= 253;
            } else {
                p->flips |= 2;
            }
            if (!p->w1506) {
                p->w1506 = p->id & 63;
                p->w1506 |= 0x8000;
            }
            if (o->b1436 & 2) {
                sound_play(o->l1444, o);
                o->b1436 &= 231;
            }
            partner_hand_over(p->id, p->slot, o->id);
            throw_reaction_flags(p);
            p->fl[2] |= 0x200000;
            hit_marks_clear(p);
            return;
        }
        p->b1520--;
        throw_reaction_flags(p);
        if ((o->id & 0x8300) && (p->b861 < 15 || p->b861 >= 28)) {
            if (!throw_can_escape(p->throws_who, p, p->b861)) {
                p->fl[2] |= 0x80000;
            }
        } else {
            p->fl[2] |= 0x100000;
        }
        hit_marks_clear(p);
        return;
    }
}

void partner_control_task(TASK *t)
{
    FTR *p;

    p = t->work;
    partner_throws_frame(p);
    if (p->end_flags & 0x8000) {
        bullet_control_end(t);
    }
}

extern char g_effect_textures[];               /* the common texture list */
void fighter_init(long id, short ch, FTR *o);
float depth_next(unsigned long id, unsigned char row);
long member_palette_no(unsigned long id);
void palette_request_clear(void *v, long n);
void part_copy(void *d, void *s);
void part_command(long a, long b, long c, long d, void *e);
long part_clear(void *p);
FTR *fighter_of(unsigned long id);

/* sets a shadow fighter up as a copy of another, or as an empty one */
void shadow_fighter_init(TASK *t, FTR *s, long fl)
{
    long i;
    FTR *o;
    FTR *x;
    long id;
    short ch;

    o = t->work;
    if (s) {
        id = (s->id & 63) | fl;
        ch = s->chr;
        fighter_init(id, ch, o);
        o->l228 = s->l228 & 63;
        o->l228 |= fl;
        o->helper_slot = s->helper_slot;
        o->scale_x = s->scale_x;
        o->scale_y = s->scale_y;
        o->flips = s->flips;
        o->flips |= 60;
        o->x = s->x;
        o->y = s->y;
        o->frac_x = 0;
        o->frac_y = 0;
        o->z = s->z + 0.0010000001f;
        o->b8 = 1;
        o->z = depth_next(o->id, o->b8);
        o->w1506 = s->w1506;
        o->l156 = s->l156;
        o->l160 = s->l160;
        o->l164 = 0;
        o->l168 = s->l168;
        for (i = 0; i < 4; i++) {
            o->l180[i] = s->l180[i];
            o->l196[i] = s->l196[i];
        }
        o->l172 = s->l172;
        o->w212 = s->w212;
        o->w214 = s->w214;
        o->b216 = s->b216;
        o->b217 = s->b217;
        palette_request_clear(&o->x652[0], member_palette_no(s->id));
        for (i = 0; i < 3; i++) {
            part_copy(&o->x668[i], &s->x668[i]);
            part_command(1, 0, 0, 0, &o->x668[i].x24[0]);
        }
        o->p1524 = s;
        if ((o->id & 0x1E03C00) && (o->w1506 & 0x8000)) {
            id = o->w1506 & 63;
        } else if (o->id & 0x1E08000) {
            x = fighter_of(o->id);
            id = x->id;
        } else {
            id = o->id;
        }
        palette_request_clear(&o->x652[0], member_palette_no(id));
    } else {
        id = 0x10000;
        ch = 48;
        fighter_init(id, ch, o);
        o->helper_slot = 0;
        o->scale_x = 2.0f;
        o->scale_y = 2.0f;
        o->flips = 0;
        o->x = 320;
        o->y = 240;
        o->frac_x = 0;
        o->frac_y = 0;
        o->b8 = 9;
        o->z = depth_next(o->id, o->b8);
        o->b664 = 38;
        o->l164 = 0;
        o->l160 = (long)g_effect_textures;
        o->l156 = 0;
        for (i = 0; i < 4; i++) {
            o->l180[i] = 0xFFFFFF;
            o->l196[i] = 0;
        }
        o->l172 = 0;
        o->b217 = 0;
        o->l168 = 1;
        part_clear(&o->x668[0]);
        part_clear(&o->x668[1]);
        part_clear(&o->x668[2]);
        o->p1524 = 0;
    }
}

/* how many partners' slots a side has free */
short bullet_slots_free(unsigned long id)
{
    long i;
    short n;
    unsigned char side;

    side = (id & 12) >> 2;
    n = 0;
    for (i = 0; i < 8; i++) {
        if (!g_teams[side].bullet_controls[i]) {
            n++;
        }
    }
    return n;
}

/* the first free partner's slot of a side, -1 if none */
short bullet_slot_find(unsigned long id)
{
    long i;
    unsigned char side;

    side = (id & 12) >> 2;
    for (i = 0; i < 8; i++) {
        if (!g_teams[side].bullet_controls[i]) {
            return i;
        }
    }
    return -1;
}

/* hands a partner over to the other side, or drops it when that side has no room */
void partner_hand_over(unsigned long id, unsigned short k, unsigned long id2)
{
    unsigned short s;
    FTR *o;

    s = bullet_slot_find(id2);
    if (s != -1) {
        g_teams[(id2 & 12) >> 2].bullet_controls[s] = g_teams[(id & 12) >> 2].bullet_controls[k];
        g_teams[(id & 12) >> 2].bullet_controls[k] = 0;
        g_teams[(id2 & 12) >> 2].bullets[s] = g_teams[(id & 12) >> 2].bullets[k];
        g_teams[(id & 12) >> 2].bullets[k] = 0;
        o = g_teams[(id2 & 12) >> 2].bullets[s]->work;
        o->slot = s;
        o->id &= -64;
        o->id |= id2 & 63;
    } else {
        o = g_teams[(id & 12) >> 2].bullets[k]->work;
        o->slot = 255;
        g_teams[(id & 12) >> 2].bullet_controls[k] = 0;
        g_teams[(id & 12) >> 2].bullets[k] = 0;
    }
}

/* puts a partner beside the fighter it follows */
void partner_follow(FTR *o, FTR *p)
{
    short dx;
    short dy;

    if (o && p) {
        if (p->flips & 2) {
            dx = o->offset_x;
        } else {
            dx = -o->offset_x;
        }
        if (p->flips & 1) {
            dy = o->offset_y;
        } else {
            dy = -o->offset_y;
        }
        o->x = p->x + dx;
        o->y = p->y + dy;
        o->frac_x = 0;
        o->frac_y = 0;
    }
}

long g_8C12C0F4[4] = {31, 32, 33, 34};  /* the bullets' controllers' priorities, by side */
long g_8C12C104[4] = {41, 42, 43, 44};  /* the bullets' */
TASK *task_start(long func, const char *name, long prio, long size, TASK *parent);
void task_end(TASK *t);                  /* end a task */

/* starts a bullet: its controller and its task, a fighter copied from the one that fires it */
TASK *bullet_start(TASK *a1, long a2, long a3, long a4, short dx, short dy, FTR *p)
{
    TASK *tc;
    TASK *tb;
    FTR *w;
    FTR *o;
    long slot;
    unsigned char side;
    short n;
    long id[2];

    if (p) {
        side = (p->id & 12) >> 2;
        n = bullet_slots_free(p->id);
        if (!n) {
            return 0;
        }
    } else {
        side = 0;
    }
    tc = task_start(a3, "BUL_CTL", g_8C12C0F4[side], 1548, a1);
    tb = task_start(a4, "BULLET", g_8C12C104[side], 0, a1);
    if (!tc || !tb) {
        if (tc) {
            task_end(tc);
        }
        if (tb) {
            task_end(tb);
        }
        return 0;
    }
    if (p) {
        slot = bullet_slot_find(p->id);
        g_teams[side].bullet_controls[slot] = tc;
        g_teams[side].bullets[slot] = tb;
    } else {
        slot = -1;
    }
    tb->work = tc->work;
    o = tb->work;
    o->own_task = (void *)tb;
    o->slot = slot;
    o->end_flags = 0;
    shadow_fighter_init(tb, p, a2);
    if (p) {
        o->offset_x = dx;
        o->offset_y = dy;
        partner_follow(o, p);
        if (a1) {
            w = a1->work;
            id[0] = p->id & 63;
            id[1] = w->id & 63;
            if (id[0] != id[1]) {
                o->w1506 = id[0];
                o->w1506 |= 0x8000;
            }
        }
    }
    return tb;
}

/* a bullet's controller ends: its slot is freed */
void bullet_control_end(TASK *t)
{
    FTR *o;

    o = t->work;
    g_teams[(o->id & 12) >> 2].bullet_controls[o->slot] = 0;
    task_end(t);
}

/* a bullet ends */
void bullet_end(TASK *t)
{
    FTR *o;

    o = t->work;
    if (!o) {
        return;
    }
    o->end_flags |= 0x8000;
    if (o->slot > -1) {
        g_teams[(o->id & 12) >> 2].bullets[o->slot] = 0;
    }
    t->work = 0;
    task_end(t);
}

void bullet_nothing1(void)
{
}

void bullet_nothing2(void)
{
}

void bullet_nothing3(void)
{
}

void bullet_nothing4(void)
{
}

void bullet_nothing5(void)
{
}

void bullet_nothing6(void)
{
}

void bullet_nothing7(void)
{
}

void bullet_nothing8(void)
{
}

void bullet_nothing9(void)
{
}

/* starts an effect: a fighter copied from the one it belongs to */
TASK *effect_start(TASK *a1, long a2, long a3, short dx, short dy, FTR *p)
{
    TASK *t;
    FTR *o;
    unsigned char side;

    if (p) {
        side = (p->id & 12) >> 2;
    } else {
        side = 0;
    }
    t = task_start(a3, "EFFECT", side + 45, 1548, a1);
    if (!t) {
        return 0;
    }
    o = t->work;
    o->own_task = (void *)t;
    shadow_fighter_init(t, p, a2);
    if (p) {
        o->offset_x = dx;
        o->offset_y = dy;
        partner_follow(o, p);
    }
    return t;
}

void effect_end(TASK *t)
{
    FTR *o;

    o = t->work;
    task_end(t);
}

void bullet_nothing10(void)
{
}

void bullet_nothing11(void)
{
}
