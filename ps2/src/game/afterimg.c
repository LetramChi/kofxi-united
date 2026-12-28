/* afterimg.c - the fighters' afterimages: a task per member keeps the last 37 places of the
 * fighter ("AFT CTRL") and makes copies of it that follow behind ("AFTER")
 */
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
/* a box of a fighter (10 bytes, from its byte 788 on) */
typedef struct {
    short x;                    /* 0 */
    short y;                    /* 2 */
    unsigned char lvl;          /* 4 */
    unsigned char b5;           /* 5 */
    unsigned char b6;           /* 6 */
    unsigned char w;            /* 7 */
    unsigned char h;            /* 8 */
    char unk9;
} BOX;

/* the motion a fighter plays (from its byte 616 on) */
typedef struct {
    char unk0[8];
    unsigned int l8;           /* 8: 624 */
    unsigned short w12;         /* 12: 628 */
    char unk14[8];
    unsigned char x22[10];      /* 22: 638 */
} MOT;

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
    int vx;                    /* 24 */
    int vy;                    /* 28 */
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
    int frac_x;                /* 72 */
    int frac_y;                /* 76 */
    union {
        int l;
        short w;
    } push;                     /* 80: how far it pushes */
    char unk84[56];
    unsigned char flips;        /* 140 */
    char unk141[3];
    float scale_x;              /* 144 */
    float scale_y;              /* 148 */
    char unk152[4];
    int l156;                  /* 156 */
    int l160;                  /* 160 */
    int l164;                  /* 164 */
    int l168;                  /* 168 */
    int l172;                  /* 172 */
    char unk176[4];
    int l180[4];               /* 180 */
    int l196[4];               /* 196 */
    short w212;                 /* 212 */
    short w214;                 /* 214 */
    char b216;                  /* 216 */
    char b217;                  /* 217 */
    char unk218[2];
    unsigned int id;           /* 220: its id */
    char unk224[4];
    unsigned int l228;         /* 228 */
    char unk232[2];
    unsigned short chr;         /* 234: its character */
    unsigned short action;      /* 236 */
    char last_action[2];
    short new_action;           /* 240: its action */
    unsigned short queued_action; /* 242: the action asked for */
    char queued_action2[2];
    unsigned char asked_state;  /* 246: a state asked for, 255 none */
    char form;         /* 247 */
    char unk248[268];
    unsigned char doing;        /* 516 */
    char unk517[97];
    unsigned short w614;                 /* 614 */
    MOT m;                      /* 616: the motion being played */
    char unk648[2];
    unsigned char b650;         /* 650 */
    char unk651;
    char x652[6];               /* 652 */
    unsigned short w658;        /* 658 */
    char unk660[4];
    unsigned char b664;                  /* 664 */
    char unk665[3];
    struct {
        char unk0[18];
        char b18;               /* 18 */
        char unk19[5];
        char x24[4];            /* 24 */
        unsigned char b28;               /* 28: how much it shows */
        char unk29[11];
    } x668[3];                  /* 668 */
    BOX x788[6];                /* 788: its boxes */
    char unk848[12];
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
    unsigned char b926;         /* 926 */
    unsigned char b927;         /* 927 */
    unsigned char b928;         /* 928 */
    unsigned char b929;         /* 929 */
    unsigned char b930;         /* 930 */
    char unk931;
    unsigned short w932;        /* 932 */
    char unk934[230];
    unsigned int fl[3];        /* 1164 */
    unsigned int fl2[3];       /* 1176 */
    char unk1188[22];
    short w1210;                /* 1210 */
    short w1212;                /* 1212 */
    char unk1214[6];
    short w1220;                /* 1220 */
    char unk1222[36];
    unsigned char b1258;        /* 1258 */
    unsigned char b1259;        /* 1259 */
    char unk1260[4];
    unsigned char round_flags;  /* 1264: 128 out of the round */
    char b1265;                 /* 1265 */
    char b1266;                 /* 1266 */
    char b1267;                 /* 1267 */
    char b1268;                 /* 1268 */
    char b1269;                 /* 1269 */                 /* 1269 */
    char unk1270[22];
    short w1292;                /* 1292 */
    char unk1294[2];
    unsigned short *pc;         /* 1296: the script's next word */
    char b1300;                 /* 1300 */
    char unk1301[3];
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
    int (*t1348[6])(struct ftr *p); /* 1348: the tests that end the step */
    unsigned char b1372;        /* 1372 */
    char unk1373[3];
    int (*t1376[6])(struct ftr *p); /* 1376: the same, for the one it holds */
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
    unsigned int l1444;        /* 1444 */
    char unk1448[52];
    TASK *own_task;             /* 1500: its own task */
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
    char unk1532[12];
    short w1544;                /* 1544 */
    char unk1546[2];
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
    unsigned char won;           /* 6 */
    unsigned char hits;          /* 7 */
    char unk8[4];
    unsigned int flags;          /* 12 */
    char unk10[2];
    unsigned short script_flags; /* 18 */
    char unk14[20];
    unsigned char order[3];      /* 40 */
    char unk2B[57];
    TASK *floor_task;            /* 84 */ /* +0x64 here */
    TASK *side_task;             /* 88 */ /* +0x68 here */
    TASK *controls[3];           /* 92 */ /* +0x6C here */
    TASK *tasks[3];              /* 104 */ /* +0x78 here */
    char unk84[36];
    TASK *helpers[6];            /* 152 */ /* +0xA8 here */
    TASK *t176[8];               /* 176: the partners' tasks */ /* +0xC0 here */
    char unkE0[32];
    TASK *t208[8];               /* 208 */ /* +0x100 here */
    char unk120[32];
    TASK *afterimages[3];        /* 240: the members' afterimage tasks */ /* +0x140 here */
    MEMBER team[3];              /* 252 */ /* +0x14C here */
    char unk1AC[156];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */
extern PLAYER teams[4];

/* one place in the afterimage's history (12 bytes) */
typedef struct {
    unsigned int l0;           /* 0: the motion's flags */
    short x;                    /* 4 */
    short y;                    /* 6 */
    unsigned short w8;          /* 8 */
    unsigned char b10;          /* 10 */
    char unk11;
} AFTPOS;

/* the afterimage task's work (468 bytes) */
typedef struct {
    unsigned int id;           /* 0: the fighter's id */
    unsigned short kind;        /* 4 */
    unsigned short w6;          /* 6 */
    unsigned short timer;       /* 8 */
    unsigned short period;      /* 10 */
    unsigned short w12;         /* 12 */
    unsigned short w14;         /* 14 */
    unsigned char fl;           /* 16: 1 off, 2 with its boxes */
    char unk17;
    short head;                 /* 18 */
    unsigned short n;           /* 20: the copies made */
    char unk22[2];
    AFTPOS pos[74];             /* 24 */
} AFT;

/* the file's variables, in the order they have in RAM (8C35AB34-8C35AB44) */
unsigned char D_009B4538;
extern unsigned char game_mode;       /* the mode; 7 is PRACTICE */
extern unsigned char g_game_settings;
extern unsigned char g_player_side;       /* PRACTICE: the side of the dummy */
extern unsigned char D_01DFBF14;
extern int g_challenge_events;

/* a member's afterimage, if it has one */
AFT *afterimage_of(unsigned int id)
{
    int s;
    int m;
    TASK *t;

    s = (id & 12) >> 2;
    m = (id & 48) >> 4;
    t = teams[s].afterimages[m];
    if (t) {
        return t->work;
    }
    return 0;
}

TASK *task_start(int func, const char *name, int prio, int size, TASK *parent);
void afterimage_task(TASK *t);

/* starts the afterimage task of a member */
TASK *afterimage_task_start(TASK *parent, unsigned int id)
{
    TASK *t;
    AFT *w;

    t = task_start((int)afterimage_task, "AFT CTRL", 53, 912, parent);
    w = t->work;
    w->id = id;
    w->kind = 0;
    w->w6 = 0;
    w->timer = 0;
    w->period = 0;
    w->w12 = 0;
    w->w14 = 1;
    w->fl = 0;
    return t;
}

/* turns a member's afterimage on */
int afterimage_on(unsigned int id, int w14, int kind, int w6, int period, int boxes)
{
    AFT *w;
    int i;

    if ((w = afterimage_of(id)) != 0) {
        w->kind = kind;
        w->w6 = w6;
        w->timer = 1;
        w->w12 = 0;
        w->period = period;
        w->w14 = w14;
        w->fl = 0;
        w->head = 0;
        w->n = 0;
        for (i = 0; i < 74; i++) {
            w->pos[i].w8 = 0xFFFF;
        }
        if (boxes) {
            w->fl |= 2;
        }
    }
    return 0;
}

/* turns it off */
int afterimage_off(unsigned int id)
{
    AFT *w;

    if ((w = afterimage_of(id)) != 0) {
        w->fl |= 1;
    }
    return 0;
}

extern short g_shake_x;
extern short g_shake_y;
FTR *fighter_of(unsigned int id);
void fighter_init(int id, unsigned short ch, FTR *o);
void anim_clear(MOT *m);
float depth_next(int id, unsigned char row);
int sprite_source_copy(unsigned int kind, int n, void *x, void *src);
void sprite_source_color();
void palette_request(void *a, int b, int c);
void fighter_boxes_clear(FTR *p);
void part_copy(void *d, void *s);
void part_command(int a, int b, int c, int d, void *e);
void afterimage_copy_fading(TASK *t);
void afterimage_copy_flicker(TASK *t);
void afterimage_copy_still(TASK *t);
void afterimage_copy_steps(TASK *t);
void afterimage_copy_replay(TASK *t);

/* the afterimage task: keeps the fighter's places and, every so many frames, makes a copy */
void afterimage_task(TASK *task)
{
    TASK *t = 0;
    AFT *w;
    FTR *p;
    FTR *c;
    int i;
    MOT *m;
    short k;

    w = task->work;
    p = fighter_of(w->id);
    if (p) {
        if (p->fl2[0] & 0x20000000) {
            w->fl &= 254;
        }
        for (i = 0; i < 74; i++) {
            w->pos[i].x += g_shake_x;
            w->pos[i].y += g_shake_y;
        }
        if (!(p->m.l8 & 12288)) {
            k = w->head;
            w->pos[k].x = p->x;
            w->pos[k].y = p->y;
            w->pos[k].w8 = p->m.w12;
            w->pos[k].b10 = p->flips;
            w->pos[k].l0 = p->m.l8;
            k++;
            if (k == 37) {
                for (i = 37; i < 74; i++) {
                    w->pos[i].w8 = 0xFFFF;
                }
            } else if (k >= 74) {
                k = 0;
                for (i = 0; i < 37; i++) {
                    w->pos[i].w8 = 0xFFFF;
                }
            }
            w->head = k;
            w->w12++;
        }
        if ((p->fl2[0] & 512) || (p->fl2[0] & 0x20000000)) {
            if (!(p->m.l8 & 12288)) {
                if (!w->timer) {
                    switch (w->kind) {
                    case 0:
                        t = task_start((int)afterimage_copy_fading, "AFTER", 54, 1548, task);
                        break;
                    case 1:
                        t = task_start((int)afterimage_copy_flicker, "AFTER", 54, 1548, task);
                        break;
                    case 2:
                        t = task_start((int)afterimage_copy_still, "AFTER", 54, 1548, task);
                        break;
                    case 3:
                        t = task_start((int)afterimage_copy_steps, "AFTER", 54, 1548, task);
                        break;
                    case 4:
                        if (w->n < 2) {
                            t = task_start((int)afterimage_copy_replay, "AFTER", 54, 1548, task);
                        }
                        break;
                    }
                    if (t) {
                        w->n++;
                        c = t->work;
                        c->own_task = t;
                        fighter_init(0x100000 | (p->id & 63), p->chr, c);
                        m = &c->m;
                        anim_clear(m);
                        for (i = 0; i < 10; i++) {
                            m->x22[i] = p->m.x22[i];
                        }
                        c->scale_x = p->scale_x;
                        c->scale_y = p->scale_y;
                        c->flips = p->flips;
                        c->l228 = p->l228 & 63;
                        c->l228 |= 0x100000;
                        c->x = p->x;
                        c->y = p->y;
                        c->frac_x = 0;
                        c->frac_y = 0;
                        switch (w->kind) {
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                            c->b8 = 7;
                            break;
                        case 4:
                            c->b8 = 1;
                            break;
                        }
                        c->z = depth_next(c->id, c->b8);
                        c->push_x = p->push_x;
                        c->push_y = p->push_y;
                        sprite_source_copy(c->id, c->chr, &c->l156, &p->l156);
                        sprite_source_color(&c->l156, -1, 0);
                        c->b664 = p->b664;
                        if (w->kind == 1) {
                            c->b664 += 4;
                        }
                        switch (w->w14) {
                        case 0:
                            palette_request(&c->x652[0], 1, 0);
                            break;
                        case 1:
                            palette_request(&c->x652[0], 1, 1);
                            break;
                        case 2:
                            palette_request(&c->x652[0], 1, 30);
                            break;
                        }
                        fighter_boxes_clear(c);
                        if (w->fl & 2) {
                            for (i = 0; i < 4; i++) {
                                c->x788[i].lvl = p->x788[i].lvl;
                                c->x788[i].b5 = p->x788[i].b5;
                                c->x788[i].b6 = p->x788[i].b6;
                                c->x788[i].b5 = p->x788[i].b5;
                                c->x788[i].x = p->x788[i].x;
                                c->x788[i].y = p->x788[i].y;
                                c->x788[i].w = p->x788[i].w;
                                c->x788[i].h = p->x788[i].h;
                            }
                            c->b926 = m->x22[7] & 63;
                            c->b926 |= m->x22[5] & 192;
                            c->b929 = (m->x22[5] >> 6) & 3;
                            c->b929 |= (m->x22[8] >> 4) & 12;
                            c->b928 = m->x22[2];
                            c->b930 = m->x22[5] & 15;
                            c->w932 |= 8;
                            c->b927 |= 63;
                        }
                        c->w614 = w->w6;
                        for (i = 0; i < 3; i++) {
                            part_copy(&c->x668[i], &p->x668[i]);
                            switch (w->kind) {
                            case 0:
                                part_command(1, 0, 0, 0, &c->x668[i].x24[0]);
                                break;
                            case 1:
                                part_command(2, 0, 0, 0, &c->x668[i].x24[0]);
                                break;
                            case 2:
                                part_command(3, 0, 0, 0, &c->x668[i].x24[0]);
                                break;
                            case 3:
                                part_command(9, 0xFFFF, 4096, 0, &c->x668[i].x24[0]);
                                break;
                            case 4:
                                part_command(3, 0, 0, 0, &c->x668[i].x24[0]);
                                break;
                            }
                        }
                        c->w1544 = 0;
                    }
                }
                w->timer++;
                if (w->timer >= w->period) {
                    w->timer = 0;
                }
            }
        }
    }
}

AFT *task_parent_work(TASK *t);               /* the parent task's work */
void task_end(TASK *t);               /* end a task */
void debug_follow_stage(FTR *c);
void draw_list_add(FTR *c);
void box_list_add(FTR *c);

/* a copy that stays where it was made and fades */
void afterimage_copy_fading(TASK *t)
{
    int i;
    FTR *c;
    FTR *p;
    AFT *w;

    w = task_parent_work(t);
    if (w->fl & 1) {
        task_end(t);
        return;
    }
    c = t->work;
    if (!c->w614) {
        task_end(t);
        return;
    }
    p = fighter_of(c->id);
    if (!(p->m.l8 & 12288)) {
        c->w614--;
        c->z = c->z - 0.0010000001f;
    }
    c->x668[0].b18 = 0;
    c->x668[1].b18 = 0;
    c->x668[2].b18 = 0;
    debug_follow_stage(c);
    draw_list_add(c);
    if (w->fl & 2) {
        box_list_add(c);
    }
}

/* the same, drawn every other frame */
void afterimage_copy_flicker(TASK *t)
{
    FTR *c;
    FTR *p;
    AFT *w;

    w = task_parent_work(t);
    if (w->fl & 1) {
        task_end(t);
        return;
    }
    c = t->work;
    if (!c->w614) {
        task_end(t);
        return;
    }
    p = fighter_of(c->id);
    if (!(p->m.l8 & 12288)) {
        c->w614--;
        c->z = c->z - 0.0010000001f;
    }
    c->x668[0].b18 = 0;
    c->x668[1].b18 = 0;
    c->x668[2].b18 = 0;
    debug_follow_stage(c);
    if (w->w12 & 1) {
        draw_list_add(c);
        if (w->fl & 2) {
            box_list_add(c);
        }
    }
}

/* a copy that stays, without a body test */
void afterimage_copy_still(TASK *t)
{
    int i;
    FTR *c;
    FTR *p;
    AFT *w;

    w = task_parent_work(t);
    if (w->fl & 1) {
        task_end(t);
        return;
    }
    c = t->work;
    c->x668[0].b18 = 0;
    c->x668[1].b18 = 0;
    c->x668[2].b18 = 0;
    if (!c->w614) {
        task_end(t);
        return;
    }
    p = fighter_of(c->id);
    if (!(p->m.l8 & 12288)) {
        c->w614--;
        c->z = c->z - 0.0010000001f;
    }
    debug_follow_stage(c);
    draw_list_add(c);
    if (w->fl & 2) {
        box_list_add(c);
    }
}

/* a copy that fades out a step each frame */
void afterimage_copy_steps(TASK *t)
{
    int i;
    FTR *c;
    FTR *p;
    AFT *w;

    w = task_parent_work(t);
    if (w->fl & 1) {
        task_end(t);
        return;
    }
    c = t->work;
    if (!c->w614) {
        task_end(t);
        return;
    }
    c->x668[0].b18 = 0;
    c->x668[1].b18 = 0;
    c->x668[2].b18 = 0;
    p = fighter_of(c->id);
    if (!(p->m.l8 & 12288)) {
        c->w614--;
        c->z = c->z - 0.0010000001f;
        for (i = 0; i < 3; i++) {
            c->x668[i].b28 -= 15;
        }
    }
    debug_follow_stage(c);
    draw_list_add(c);
    if (w->fl & 2) {
        box_list_add(c);
    }
}

/* how dark a fighter's shadow is at height y */
unsigned char shadow_alpha(short y)
{
    int d;
    short a;

    d = 672 - y;
    if ((a = D_009B4538 - (672 - y) * 0.30000002f) < 0) {
        a = 0;
    }
    if (a > 255) {
        a = 255;
    }
    return a & 255;
}

void motion_set(unsigned short mot, MOT *m);
void motion_frame(FTR *c, TASK *t);
void box_state_frame(FTR *c);

/* a copy that plays the fighter's last places again, one a frame */
void afterimage_copy_replay(TASK *t)
{
    int i;
    FTR *c;
    FTR *p;
    AFT *w;
    short k;

    w = task_parent_work(t);
    if (w->fl & 1) {
        w->n--;
        task_end(t);
        return;
    }
    c = t->work;
    p = fighter_of(c->id);
    c->m.l8 &= -12289;
    if (!(p->m.l8 & 12288)) {
        k = c->w1544;
        c->x = w->pos[k].x;
        c->y = w->pos[k].y;
        c->flips = w->pos[k].b10;
        c->m.l8 = w->pos[k].l0;
        if (c->m.w12 != w->pos[k].w8) {
            motion_set(w->pos[k].w8, &c->m);
        }
        if (++k >= 74) {
            k = 0;
        }
        c->w1544 = k;
    } else {
        c->m.l8 |= 12288;
    }
    motion_frame(c, t);
    for (i = 0; i < 3; i++) {
        part_command(3, 0, 0, 0, &c->x668[i].x24[0]);
    }
    debug_follow_stage(c);
    draw_list_add(c);
    box_state_frame(c);
    if (w->fl & 2) {
        box_list_add(c);
    }
}

unsigned char attack_guard_kind(unsigned char a);
unsigned char motion_state_flags(int ch, unsigned char a, unsigned short b);

/* is b near enough for a's throw? */
int throw_in_range(FTR *a, FTR *b)
{
    unsigned char st;
    unsigned char kind;
    unsigned short d;

    if (!(a->fl2[1] & 2048)) {
        if (!(a->fl2[1] & 1024) || (b->fl[2] & 512)) {
            if (a->fl[1] & 1) {
                if (!(b->fl[0] & 24576)) {
                    d = game_fabsf(a->x - b->x);
                    kind = attack_guard_kind(a->doing);
                    st = motion_state_flags(a->chr, a->form, a->action) & 240;
                    switch (kind) {
                    case 0:
                        switch (st) {
                        case 112:
                        case 96:
                        case 80:
                        case 64:
                        case 48:
                            if (d < 480) {
                                return 1;
                            }
                            break;
                        case 32:
                            if (d < 394) {
                                return 1;
                            }
                            break;
                        case 16:
                        case 0:
                            return 1;
                            break;
                        }
                        break;
                    case 1:
                        if (d <= 87) {
                            return 1;
                        }
                        break;
                    case 2:
                        if (d <= 190) {
                            return 1;
                        }
                        break;
                    case 3:
                        if (d <= 287) {
                            return 1;
                        }
                        break;
                    case 4:
                        if (d <= 483) {
                            return 1;
                        }
                        break;
                    case 5:
                        return 1;
                    case 6:
                        break;
                    }
                }
            }
        }
    }
    return 0;
}

/* is b near enough for the throw of one of side s's fighters (the members in play)? */
int throw_range_members(FTR *b, int s)
{
    int i;
    TASK *t;
    FTR *a;

    for (i = 0; i < 3; i++) {
        t = teams[s].tasks[i];
        if (t) {
            a = t->work;
            if (throw_in_range(a, b)) {
                return 1;
            }
        }
    }
    return 0;
}

/* is b near enough for the throw of one of side s's fighters (the members' helpers)? */
int throw_range_helpers(FTR *b, int s)
{
    int i;
    TASK *t;
    FTR *a;

    for (i = 0; i < 6; i++) {
        t = teams[s].helpers[i];
        if (t) {
            a = t->work;
            if (throw_in_range(a, b)) {
                return 1;
            }
        }
    }
    return 0;
}

/* is b near enough for the throw of one of side s's fighters (the partners)? */
int throw_range_partners(FTR *b, int s)
{
    int i;
    TASK *t;
    FTR *a;

    for (i = 0; i < (g_game_settings == 1 ? 8 : 16); i++) {
        t = teams[s].t208[i];
        if (t) {
            a = t->work;
            if (throw_in_range(a, b)) {
                return 1;
            }
        }
    }
    return 0;
}

/* is b near enough for any throw of side s? */
int throw_range_any(FTR *b, int s)
{
    int unused[5];

    if (throw_range_members(b, s)) {
        return 1;
    }
    if (throw_range_helpers(b, s)) {
        return 1;
    }
    if (throw_range_partners(b, s)) {
        return 1;
    }
    return 0;
}

/* the highest priority among side s's fighters that may throw b (for all moves) */
int throw_priority(FTR *b, int s)
{
    TASK *t;
    FTR *a;
    FTR *a2;
    int i;
    char r;

    r = -1;
    for (i = 0; i < 3; i++) {
        t = teams[s].tasks[i];
        if (t) {
            a = t->work;
            if (!(a->fl2[1] & 2048)) {
                if (!(a->fl2[1] & 1024) || (b->fl[2] & 512)) {
                    if ((a->fl[1] & 1)) {
                        if (r < a->b1258) {
                            r = a->b1258;
                            b->b1269 = r;
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < (g_game_settings == 1 ? 8 : 16); i++) {
        t = teams[s].t208[i];
        if (t) {
            a2 = t->work;
            if (!(a2->fl2[1] & 2048)) {
                if (!(a2->fl2[1] & 1024) || (b->fl[2] & 512)) {
                    if ((a2->fl[1] & 1)) {
                        if (r < a2->b1258) {
                            r = a2->b1258;
                            b->b1269 = r;
                        }
                    }
                }
            }
        }
    }
    if (r == -1) {
        r = b->b1269;
    }
    return r;
}

/* the highest priority among side s's fighters that may throw b (for the moves that ...) */
extern unsigned char g_game_settings;
char throw_escape_allowed(FTR *b, int s)
{
    TASK *t;
    FTR *a;
    int i;
    int r;

    r = -1;
    for (i = 0; i < 3; i++) {
        t = teams[s].tasks[i];
        if (t) {
            a = t->work;
            if (!(a->fl2[1] & 2048)) {
                if (!(a->fl2[1] & 1024) || (b->fl[2] & 512)) {
                    if (g_game_settings == 1 && (a->fl[2] & 0x40000)) {
                        if ((char)r < a->b1258) {
                            r = (char)a->b1258;
                            b->b1269 = a->b1258;
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < (g_game_settings == 1 ? 8 : 16); i++) {
        t = teams[s].t208[i];
        if (t) {
            a = t->work;
            if (!(a->fl2[1] & 2048)) {
                if (!(a->fl2[1] & 1024) || (b->fl[2] & 512)) {
                    if ((a->fl[2] & 0x40000)) {
                        if ((char)r < a->b1258) {
                            r = (char)a->b1258;
                            b->b1269 = a->b1258;
                        }
                    }
                }
            }
        }
    }
    if ((char)r == -1) {
        r = b->b1269;
    }
    return r;
}

/* which way a fighter's action faces: 0-3, 4 standing, 5 other */
int action_direction(FTR *a)
{
    switch (a->action) {
    case 39:
    case 43:
    case 47:
    case 51:
        return 0;
    case 40:
    case 44:
    case 48:
    case 52:
        return 1;
    case 41:
    case 45:
    case 49:
    case 53:
        return 2;
    case 42:
    case 46:
    case 50:
    case 54:
        return 3;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 37:
    case 38:
        return 4;
    }
    return 5;
}

void *pad_of(unsigned int id);
unsigned short pad_read(int p, int n);
void fighter_link(FTR *a, int v);
short motion_is_over(MOT *m);
unsigned short side_flags_of(unsigned int id);
void action_start(FTR *a);

/* the frame's automatic actions: each fighter standing, crouching or jumping next to the
 * other side picks its guard or its throw escape from the tables */
void automatic_actions_frame(TASK *task)
{
    TASK *t;
    unsigned short act;
    int s;
    int o;
    int i;
    int unused;
    FTR *a;
    unsigned char mode;
    MOT *m;
    unsigned char pri;
    int face;
    void *pv;
    unsigned short st;
    static const short pad = 0;     /* two bytes of constants the ROM has before ta */
    unsigned short ta[4][8] = {
        {0, 8, 4, 0xFFFF, 0xFFFF, 10, 0xFFFF, 0xFFFF},
        {1, 9, 4, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF},
        {6, 8, 5, 0xFFFF, 0xFFFF, 10, 0xFFFF, 0xFFFF},
        {1, 9, 5, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}
    };
    unsigned short tb[2][16] = {
        {0, 8, 4, 0xFFFF, 2, 10, 4, 0xFFFF, 1, 9, 4, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF},
        {6, 8, 5, 0xFFFF, 2, 10, 5, 0xFFFF, 1, 9, 5, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}
    };
    unsigned short tc[8][8] = {
        {39, 40, 41, 42, 43, 44, 45, 46},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {39, 40, 41, 42, 43, 44, 45, 46},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {47, 48, 49, 50, 51, 52, 53, 54}
    };

    for (s = 0; s < 2; s++) {
        for (o = 0; o < 2; o++) {
            if (s != o) {
                for (i = 0; i < 3; i++) {
                    t = teams[s].tasks[i];
                    if (t) {
                        a = t->work;
                        m = &a->m;
                        pv = pad_of(a->id);
                        if (a->fl2[1] & 0x08000100) {
                            act = 0;
                        } else {
                            act = (unsigned char)pad_read((int)pv, 1);
                        }
                        if (act == 6) {
                            mode = 2;
                        } else if (act == 4) {
                            mode = 1;
                        } else {
                            mode = 0;
                        }
                        pri = throw_priority(a, o);
                        if ((face = action_direction(a)) == 4) {
                            if (throw_range_any(a, o)) {
                            if (mode == 1) {
                                a->new_action = tc[pri][0];
                            } else if (mode == 2) {
                                a->new_action = tc[pri][4];
                            }
                            }
                        } else if (face == 2) {
                            a->w1332 = 0;
                            fighter_link(a, a->w1332);
                            a->b1268--;
                            if (a->b1268 < 0) {
                                a->fl[2] &= 0xFFFF7FFF;
                                a->b1268 = -1;
                            }
                            if (!(a->m.l8 & 0x49200)) {
                                if (!(a->fl[2] & 0x08000000)) {
                                    a->b1267--;
                                }
                                a->b1266--;
                                a->b1265--;
                                if (a->b1266 < 0) {
                                    a->fl[2] &= -16385;
                                    a->b1266 = -1;
                                }
                                if (a->b1265 < 0) {
                                    a->fl[2] &= -8193;
                                    a->b1265 = -1;
                                }
                            }
                            if (a->b1267 < 0) {
                            if (mode == 1) {
                                a->new_action = tc[pri][1];
                            } else if (mode == 2) {
                                a->new_action = tc[pri][5];
                            } else {
                                a->new_action = tc[pri][1];
                            }
                            } else {
                            if (mode == 1 && tc[pri][2] != a->action) {
                                a->new_action = tc[pri][2];
                            } else if (mode == 2 && tc[pri][6] != a->action) {
                                a->new_action = tc[pri][6];
                            }
                            }
                        } else if (face == 0) {
                            if (motion_is_over(m)) {
                                if (mode == 1) {
                                    if (!throw_range_any(a, o)) {
                                        a->new_action = tc[pri][3];
                                    } else {
                                        a->new_action = tc[pri][1];
                                    }
                                } else if (mode == 2) {
                                    if (!throw_range_any(a, o)) {
                                        a->new_action = tc[pri][7];
                                    } else {
                                        a->new_action = tc[pri][5];
                                    }
                                } else {
                                    a->new_action = 0;
                                }
                            } else {
                            if (mode == 1 && tc[pri][0] != a->action) {
                                a->new_action = tc[pri][0];
                            } else if (mode == 2 && tc[pri][4] != a->action) {
                                a->new_action = tc[pri][4];
                            } else if (mode == 0) {
                                a->new_action = 0;
                            }
                            }
                        } else if (face == 1) {
                            if (!throw_range_any(a, o)) {
                            if (mode == 1 && tc[pri][3] != a->action) {
                                a->new_action = tc[pri][3];
                            } else if (mode == 2 && tc[pri][7] != a->action) {
                                a->new_action = tc[pri][7];
                            } else if (mode == 0) {
                                a->new_action = 0;
                            }
                            } else {
                            if (mode == 1 && tc[pri][1] != a->action) {
                                a->new_action = tc[pri][1];
                            } else if (mode == 2 && tc[pri][5] != a->action) {
                                a->new_action = tc[pri][5];
                            } else if (mode == 0) {
                                a->new_action = 0;
                            }
                            }
                        } else if (face == 3) {
                            if (motion_is_over(&a->m)) {
                                if (throw_range_any(a, o)) {
                                if (mode == 1) {
                                    a->new_action = tc[pri][0];
                                } else if (mode == 2) {
                                    a->new_action = tc[pri][4];
                                } else {
                                    a->new_action = 0;
                                }
                                } else {
                                    if (mode == 1) {
                                        if (game_mode == 7 && (D_01DFBF14 & 1) && (a->id & 12) >> 2 == g_player_side) {
                                            a->new_action = 0;
                                        } else {
                                            a->new_action = tb[0][act & 15];
                                        }
                                    } else if (mode == 2) {
                                        if (game_mode == 7 && (D_01DFBF14 & 1) && (a->id & 12) >> 2 == g_player_side) {
                                            a->new_action = 0;
                                        } else {
                                            a->new_action = tb[1][act & 15];
                                        }
                                    } else {
                                        a->new_action = 0;
                                    }
                                }
                            } else if (throw_range_any(a, o)) {
                                if (mode == 1 && tc[pri][3] != a->action) {
                                    a->new_action = tc[pri][0];
                                } else if (mode == 2 && tc[pri][7] != a->action) {
                                    a->new_action = tc[pri][4];
                                }
                            }
                        }
                        if ((unsigned short)a->new_action != 0xFFFF) {
                            st = side_flags_of(a->id);
                            if (!(st & 8224)) {
                                action_start(a);
                                if (!g_game_settings) {
                                    a->m.l8 &= ~512;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

unsigned char rival_side_of(unsigned int id);
void shake_start(void *p, int n);
void movement_command(int a, int b, unsigned short c, unsigned short d, FTR *p);

char throw_escape_allowed(FTR *b, int s);

/* a fighter caught by a throw it may escape: sets the escape up, gives the action */
short throw_escape_begin(FTR *a)
{
    short r = -1;
    unsigned char pri;
    int face;
    short ta[8][8] = {
        {39, 40, 41, 42, 43, 44, 45, 46},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {39, 40, 41, 42, 43, 44, 45, 46},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {47, 48, 49, 50, 51, 52, 53, 54},
        {47, 48, 49, 50, 51, 52, 53, 54}
    };
    short tb[8][2] = {
        {-1792, 27136},
        {-3456, 27136},
        {-3456, 27136},
        {-3456, 27136},
        {-1792, 27136},
        {-3456, 27136},
        {-3456, 27136},
        {-3456, 27136}
    };
    unsigned short tc[8] = {
        0, 1, 2, 2, 0, 1, 2, 2
    };

    pri = throw_escape_allowed(a, rival_side_of(a->id));
    face = action_direction(a);
    if ((a->fl[2] & 5632) == 5632) {
        if (face == 0 || face == 1 || face == 2 || face == 3) {
            a->b1265 = 0;
            a->b1266 = 0;
            a->b1267 = 0;
            a->b1268 = 7;
            a->fl[2] &= -4097;
            a->fl[2] &= -24577;
            a->fl[2] |= 0x8000;
            if (!face) {
                a->fl[2] |= 8192;
                a->b1265 = 2;
            }
            if (a->fl[0] & 8) {
                r = ta[pri][6];
            } else {
                r = ta[pri][2];
            }
            a->b1266 = 3;
            a->fl[2] |= 16384;
            if (pri == 0 || pri == 4) {
                a->b1267 = 11;
            } else {
                a->b1267 = 19;
            }
            shake_start(&a->x1528[0], tc[pri]);
            movement_command(1, 6, tb[pri][0], tb[pri][1], a);
            movement_command(2, 1, 0, 0, a);
        }
    }
    return r;
}
