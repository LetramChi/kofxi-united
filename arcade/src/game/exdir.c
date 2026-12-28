/* exdir.c - the fight's screen: "gauExDirector", which loads the EX movie (the clips the frames
 * around the gauges are made of) with its textures; the life bars, the power gauge, the other
 * gauge and the stun gauge; the tasks that play the frames' clips; the timer; how a hit takes the
 * gauge at 1260; the clips for the round's start and end ("Time over", "KO"), the announcements
 * and the combo counter with its bonus; and the rounds won in a row and the score.
 * @base 8C0A5FD4
 */
#include "kofxi.h"

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    long unk[4];
    void *work;
} TASK;

/* Ninja's NJS_TEXNAME and NJS_TEXLIST */
typedef struct {
    void *filename;
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned long nbTexture;
} NJS_TEXLIST;

extern unsigned char g_scene_ending;
extern long g_loaded_files[];               /* the files read */

/* a team member (team.c) */
typedef struct {
    unsigned char b0;
    unsigned char chr;          /* 1: its character */
    char unk2[6];
    short life;                 /* 8: its life */
    short red;                  /* 10: the life it can win back (the red part of the bar) */
    short stun;                 /* 12: its stun gauge */
    short guard;                /* 14: the life shown */
    char unk16[16];
} MEMBER;

/* how often a kind of move came in a combo */
typedef struct {
    short n;                    /* 0 */
    short w2;                   /* 2 */
    short w4;                   /* 4 */
} COMBOHIT;

/* a player's slot (team.c) */
typedef struct {
    unsigned char b0;
    unsigned char on_floor;     /* 1: the member on the floor */
    char unk2b[3];
    unsigned char members;      /* 5: how many in the team */
    char won;
    unsigned char hits;         /* 7: the hits in the combo */
    unsigned char last;         /* 8: the hits the frame before */
    unsigned char shown;        /* 9: the hits shown */
    unsigned char played_by;    /* 10: 1 = a human plays it */
    char unk11;
    unsigned long flags;        /* 12 */
    char unk16[2];
    unsigned short script_flags; /* 18 */
    unsigned short wins;        /* 20: the rounds won in a row */
    char unk22[18];
    unsigned char order[3];     /* 40: the members' order */
    unsigned char won_how;      /* 43: how the round was won */
    char unk44[12];
    long gauge[2];              /* 56: the two gauges' totals */
    unsigned char cnt[4];       /* 64: [0] counts the frames the gauges fill by themselves */
    long score;                 /* 68 */
    long bonus;                 /* 72: the combo's bonus */
    char unk76[176];
    MEMBER team[3];             /* 252 */
    COMBOHIT moves[11];         /* 348: the combo's moves, by kind */
    char unk414[90];
} PLAYER;
extern PLAYER g_teams[4];
extern long g_frame_count;                 /* the frame count */
extern unsigned char g_8C27CAA2;        /* the debug switches */
extern unsigned long g_round_flags;        /* the game's flags */

/* where a life bar goes on the screen */
typedef struct {
    float x0, y0, z;            /* 0: its left end, top */
    float x1, y1;               /* 12: its left end, bottom */
    float unk20;
    float x2;                   /* 24: its right end, top */
    float unk28[2];
    float x3;                   /* 36: its right end, bottom */
    float unk40[2];
    unsigned char alpha;        /* 48 */
    char unk49[3];
} BARPOS;

/* where a gauge goes on the screen */
typedef struct {
    float x0, y0, z;            /* 0: its left end, top */
    float unk12;
    float y1;                   /* 16: its bottom */
    float unk20;
    float x2;                   /* 24: its right end */
    float unk28[5];
    unsigned short alpha;       /* 48 */
    char unk50[2];
} GAUGEPOS;

/* where the stun gauge goes on the screen */
typedef struct {
    float x0, y0, z;            /* 0: its left end, top */
    float unk12;
    float y1;                   /* 16: its bottom */
    float unk20;
    float x2;                   /* 24: its right end */
    float unk28[5];
    char unk48[2];
    short blink;                /* 50: counts while it blinks */
    char low;                   /* 52: set while it is low */
    char unk53[3];
} STUNPOS;

/* a coloured point */
typedef struct {
    float x;
    float y;
    float z;
    unsigned long col;
} PVTX;
void draw_flat(PVTX *v, long n, long a);

extern NJS_TEXLIST g_8C12B598;
extern short g_8C12B5A0[];
extern short g_8C12BEA0[5][9];          /* the shakes, by how hard; 100 ends one */
extern CLIPDEF g_8C12B5B0[];
extern char *g_8C12BE8C[4];
extern char *g_8C12BE9C[1];
extern unsigned long g_8C12BEFC[];       /* the power gauge's colours, by stock */
extern unsigned long g_8C12BF18[];       /* the other gauge's */

TASK *task_start(void (*func)(TASK *t), const char *name, long a, long b, long c);
void tasks_clear(void);
void task_set(void (*func)(TASK *t), TASK *t);
void task_rewind(TASK *t);
void sounds_cut_all(void);
void scene_number_set(long n);
void join_forbid(void);
void mode_reset(void);
void file_list_free(void);
void free_and_clear(void *p);
void file_list_clear(void);
short file_list_load(char **p, long n);
void *unpack_lz(long h);
void file_slots_clear(void);
long textures_are_loaded(void);
void texture_queue_add(NJS_TEXLIST *tl);
void movie_add(long a, long b, NJS_TEXLIST *tl, void *c, void *d, long e, long f);
void movies_free(void);
void clip_stop(long i, long slot);
TASK *clip_play(long i, long mode, long slot);
long clip_is_over(long a, long b);
void njSetBackColor(unsigned long c1, unsigned long c2, unsigned long c3);
void njSetTextureName(NJS_TEXNAME *texname, void *addr, unsigned long globalIndex,
                      unsigned long attr);
void njReleaseTexture(NJS_TEXLIST *texlist);

void gauge_demo_wait(TASK *t);
void gauge_demo_end(TASK *t);
void gauge_demo_director(TASK *t);
long hud_load(void);
void hud_free(void);

/* a point */
typedef struct {
    float x, y, z;
} POS3;

/* the file's variables, in the order they have in RAM (8C3599DC-8C359FD8) */
unsigned char g_hud_load_step;               /* the load's step */
unsigned char g_8C3599DD;               /* the shake: how hard */
BARPOS g_life_bar_places[4][3];
GAUGEPOS g_gauge_places[4][2];              /* the power gauge, the other */
STUNPOS g_stun_places[4];
POS3 g_timer_places[3];                     /* where the timer goes: its top left corner, its bottom
                                         * left, its top right */
unsigned char g_8C359EF4[12];           /* nothing refers to it */
short g_8C359F00;
NJS_TEXNAME g_8C359F04[4];
unsigned char g_8C359F34[144];          /* nothing refers to it */
void *g_8C359FC4[4];                    /* the textures read */
char g_8C359FD4;                        /* set when the movie is loaded */
unsigned char g_8C359FD5;               /* the director's step */
signed char g_timer_shake;                 /* the shake's step, -1 when none */

/* starts the EX movie: the director loads it, this task waits for it */
void gauge_demo_start(TASK *t)
{
    tasks_clear();
    sounds_cut_all();
    njSetBackColor(0, 0, 0);
    scene_number_set(772);
    join_forbid();
    g_8C359FD4 = 0;
    g_8C359FD5 = 0;
    task_start(gauge_demo_director, "gauExDirector", 9, 0, 0);
    task_set(gauge_demo_wait, t);
}

void gauge_demo_wait(TASK *t)
{
    if (g_8C359FD4) {
        task_set(gauge_demo_end, t);
    }
}

void gauge_demo_end(TASK *t)
{
    long unused;

    g_scene_ending = 255;
    mode_reset();
    file_list_free();
    hud_free();
    task_rewind(t);
}

/* "gauExDirector" */
void gauge_demo_director(TASK *t)
{
    switch (g_8C359FD5) {
    case 0:
        g_hud_load_step = 0;
        g_8C359FD5 = 1;
    case 1:
        if (hud_load()) {
            g_8C359FD5++;
        }
        break;
    case 2:
        break;
    }
}

/* loads the four textures and the movie; 1 when done */
long hud_load(void)
{
    long i;
    long h;

    switch (g_hud_load_step) {
    case 0:
        file_slots_clear();
        file_list_clear();
        g_hud_load_step = 16;
    case 16:
        if (file_list_load(g_8C12BE8C, 4)) {
            for (i = 0; i < 4; i++) {
                h = g_loaded_files[i];
                g_8C359FC4[i] = unpack_lz(h);
            }
            file_list_free();
            g_hud_load_step = 32;
        }
        break;
    case 32:
        for (i = 0; i < 4; i++) {
            njSetTextureName(&g_8C359F04[i], g_8C359FC4[i], i + 11, 0x40800000);
        }
        g_hud_load_step = 33;
    case 33:
        texture_queue_add(&g_8C12B598);
        g_hud_load_step = 34;
        break;
    case 34:
        if (!textures_are_loaded()) {
            break;
        }
        file_list_clear();
        for (i = 0; i < 4; i++) {
            free_and_clear(&g_8C359FC4[i]);
        }
        file_slots_clear();
        g_hud_load_step = 48;
        break;
    case 48:
        if (file_list_load(g_8C12BE9C, 1)) {
            for (i = 0; i < sizeof g_8C12BE9C / sizeof g_8C12BE9C[0]; i++) {
                movie_add(g_loaded_files[i], 0, &g_8C12B598, g_8C12B5A0, g_8C12B5B0, 2, 0);
            }
            file_list_clear();
            g_hud_load_step = 64;
        }
        break;
    case 64:
        return 1;
    }
    return 0;
}

/* frees the textures and the movie */
void hud_free(void)
{
    long i;

    for (i = 0; i < 4; i++) {
        free_and_clear(&g_8C359FC4[i]);
    }
    njReleaseTexture(&g_8C12B598);
    movies_free();
}

/* draws the life bar of a side's k-th member: green (yellow when it is not on the floor) up to
 * its life, red up to the life it can win back, black to the end; it blinks white when low */
void draw_life_bar(long side, long k)
{
    PVTX pv[12];
    long i;
    float life;
    float red;
    long m;
    float w;
    unsigned char a;
    unsigned long col;

    m = g_teams[side].order[k];
    life = g_teams[side].team[m].life;
    red = g_teams[side].team[m].red;
    if (life < 0.0f) {
        life = 0.0f;
    }
    if (red < 0.0f) {
        red = 0.0f;
    }
    w = g_life_bar_places[side][k].x2 - g_life_bar_places[side][k].x0;
    pv[0].x = g_life_bar_places[side][k].x0;
    pv[1].x = g_life_bar_places[side][k].x1;
    pv[2].x = life / 112.0f * w + pv[0].x;
    pv[3].x = pv[2].x;
    pv[4].x = pv[2].x;
    pv[5].x = pv[2].x;
    pv[6].x = red / 112.0f * w + pv[0].x;
    pv[7].x = pv[6].x;
    pv[8].x = pv[6].x;
    pv[9].x = pv[6].x;
    pv[10].x = g_life_bar_places[side][k].x2;
    pv[11].x = g_life_bar_places[side][k].x3;
    pv[0].y = g_life_bar_places[side][k].y0;
    pv[1].y = g_life_bar_places[side][k].y1;
    for (i = 1; i <= 5; i++) {
        pv[i * 2].y = pv[0].y;
        (pv + 1)[i * 2].y = pv[1].y;
    }
    pv[0].y = g_life_bar_places[side][k].y0;
    pv[1].y = g_life_bar_places[side][k].y1;
    for (i = 0; i < 12; i++) {
        pv[i].z = g_life_bar_places[side][k].z;
    }
    a = g_life_bar_places[side][k].alpha;
    if (k == 0) {
        if (g_teams[side].team[m].guard <= 11 && (g_frame_count & 1)) {
            col = 0xFFFFFF;
        } else if (g_teams[side].team[m].guard <= 33.6000023f && (g_frame_count & 4)) {
            col = 0xFFFFFF;
        } else if (g_teams[side].on_floor == m) {
            col = 0x11FD43;
        } else {
            col = 0xFCB212;
        }
    } else {
        if (g_teams[side].on_floor == m) {
            col = 0x11FD43;
        } else {
            col = 0xFCB212;
        }
    }
    pv[0].col = pv[1].col = pv[2].col = pv[3].col = a << 24 | col;
    pv[4].col = a << 24 | 0xFF0000;
    pv[5].col = pv[4].col;
    pv[6].col = pv[4].col;
    pv[7].col = pv[4].col;
    pv[8].col = 0;
    pv[9].col = pv[8].col;
    pv[10].col = pv[8].col;
    pv[11].col = pv[8].col;
    draw_flat(pv, 12, 1);
}

/* draws a side's power gauge: the part filled in the colour of its stock, the rest in the colour
 * of the stock below */
void draw_power_gauge(long side)
{
    PVTX pv[8];
    long i;
    float frac;
    float w;
    long n;

    w = g_gauge_places[side][0].x2 - g_gauge_places[side][0].x0;
    n = g_teams[side].gauge[0] / 112;
    frac = (float)(g_teams[side].gauge[0] % 112) / 112.0f;
    pv[0].x = g_gauge_places[side][0].x0;
    pv[1].x = pv[0].x;
    pv[2].x = pv[0].x + w * frac;
    pv[3].x = pv[2].x;
    pv[4].x = pv[2].x;
    pv[5].x = pv[2].x;
    pv[6].x = g_gauge_places[side][0].x2;
    pv[7].x = pv[6].x;
    pv[0].y = g_gauge_places[side][0].y0;
    pv[1].y = g_gauge_places[side][0].y1;
    for (i = 1; i <= 3; i++) {
        pv[i * 2].y = pv[0].y;
        (pv + 1)[i * 2].y = pv[1].y;
    }
    for (i = 0; i < 8; i++) {
        pv[i].z = g_gauge_places[side][0].z;
    }
    pv[0].col = (g_8C12BEFC + 1)[n];
    pv[0].col |= g_gauge_places[side][0].alpha << 24;
    pv[1].col = pv[0].col;
    pv[2].col = pv[0].col;
    pv[3].col = pv[0].col;
    pv[4].col = g_8C12BEFC[n];
    if (n) {
        pv[4].col |= g_gauge_places[side][0].alpha << 24;
    }
    pv[5].col = pv[4].col;
    pv[6].col = pv[5].col;
    pv[7].col = pv[6].col;
    draw_flat(pv, 8, 1);
}

/* draws a side's other gauge the same way; from two stocks up it blinks */
void draw_skill_gauge(long side)
{
    PVTX pv[8];
    long i;
    float frac;
    float w;
    long n;

    w = g_gauge_places[side][1].x2 - g_gauge_places[side][1].x0;
    n = g_teams[side].gauge[1] / 112;
    frac = (float)(g_teams[side].gauge[1] % 112) / 112.0f;
    pv[0].x = g_gauge_places[side][1].x0;
    pv[1].x = pv[0].x;
    pv[2].x = pv[0].x + w * frac;
    pv[3].x = pv[2].x;
    pv[4].x = pv[2].x;
    pv[5].x = pv[2].x;
    pv[6].x = g_gauge_places[side][1].x2;
    pv[7].x = pv[6].x;
    pv[0].y = g_gauge_places[side][1].y0;
    pv[1].y = g_gauge_places[side][1].y1;
    for (i = 1; i <= 3; i++) {
        pv[i * 2].y = pv[0].y;
        (pv + 1)[i * 2].y = pv[1].y;
    }
    for (i = 0; i < 8; i++) {
        pv[i].z = g_gauge_places[side][1].z;
    }
    if (n >= 2) {
        if (g_frame_count & 1) {
            n = 4;
        }
    }
    pv[0].col = (g_8C12BF18 + 1)[n];
    pv[0].col |= g_gauge_places[side][1].alpha << 24;
    pv[1].col = pv[0].col;
    pv[2].col = pv[0].col;
    pv[3].col = pv[0].col;
    pv[4].col = g_8C12BF18[n];
    if (n) {
        pv[4].col |= g_gauge_places[side][1].alpha << 24;
    }
    pv[5].col = pv[4].col;
    pv[6].col = pv[5].col;
    pv[7].col = pv[6].col;
    draw_flat(pv, 8, 1);
}

/* draws the stun gauge of the member on the floor: red, blinking with white while it is low */
void draw_stun_gauge(long side)
{
    PVTX pv[8];
    long i;
    float frac;
    long u16;
    long u12;
    long m;
    float w;
    long u0;

    m = g_teams[side].order[0];
    w = g_stun_places[side].x2 - g_stun_places[side].x0;
    frac = g_teams[side].team[m].stun / 112.0f;
    pv[0].x = g_stun_places[side].x0;
    pv[1].x = pv[0].x;
    pv[2].x = pv[0].x + w * frac;
    pv[3].x = pv[2].x;
    pv[4].x = pv[2].x;
    pv[5].x = pv[2].x;
    pv[6].x = g_stun_places[side].x2;
    pv[7].x = pv[6].x;
    pv[0].y = g_stun_places[side].y0;
    pv[1].y = g_stun_places[side].y1;
    for (i = 1; i <= 3; i++) {
        pv[i * 2].y = pv[0].y;
        (pv + 1)[i * 2].y = pv[1].y;
    }
    for (i = 0; i < 8; i++) {
        pv[i].z = g_stun_places[side].z;
    }
    if (g_teams[side].team[m].stun >= 37) {
        g_stun_places[side].low = 0;
    }
    if (g_teams[side].team[m].stun <= 28) {
        g_stun_places[side].low = 1;
    }
    if (g_stun_places[side].low) {
        g_stun_places[side].blink++;
        if (g_stun_places[side].blink & 4) {
            pv[0].col = 0xFFFF0000;
        } else {
            pv[0].col = 0xFFFFFFFF;
        }
    } else {
        pv[0].col = 0xFFFF0000;
    }
    pv[1].col = pv[0].col;
    pv[2].col = pv[0].col;
    pv[3].col = pv[0].col;
    pv[4].col = 0;
    pv[5].col = pv[4].col;
    pv[6].col = pv[5].col;
    pv[7].col = pv[6].col;
    draw_flat(pv, 8, 1);
}

/* the work of a side's EX movie task */
typedef struct {
    char unk0[8];
    long side;                  /* 8 */
    char unk12[172];
    unsigned char step;         /* 184 */
    unsigned char clip;         /* 185: the clip playing */
} EXWORK;

/* a side's EX movie: the clip for the side and the team (one member or three), then its end;
 * when the side's flag 32 is set it cuts to the last clips */
void hud_ex_movie_task(TASK *t)
{
    EXWORK *w;
    long unused[3];

    w = t->work;
    if (g_teams[w->side].flags & 32) {
        w->step = 32;
    }
    switch (w->step) {
    case 0:
        if (w->side) {
            if (g_teams[w->side].members == 1) {
                w->clip = 56;
            } else {
                w->clip = 48;
            }
            clip_play(w->clip, 1, 2);
        } else {
            if (g_teams[w->side].members == 1) {
                w->clip = 54;
            } else {
                w->clip = 43;
            }
            clip_play(w->clip, 1, 2);
        }
        w->step = 1;
    case 1:
        if (clip_is_over(w->clip, 2)) {
            w->step = 1;
            break;
        } else {
            break;
        }
    case 16:
        if (w->side) {
            if (g_teams[w->side].members == 1) {
                clip_play(57, 1, 2);
            } else {
                clip_play(49, 1, 2);
            }
        } else {
            if (g_teams[w->side].members == 1) {
                clip_play(55, 1, 2);
            } else {
                clip_play(44, 1, 2);
            }
        }
        w->step = 17;
    case 17:
        break;
    case 32:
        if (w->side) {
            clip_play(49, 1, 2);
            clip_play(50, 1, 2);
            clip_play(51, 1, 2);
            clip_play(52, 1, 2);
        } else {
            clip_play(44, 1, 2);
            clip_play(45, 1, 2);
            clip_play(46, 1, 2);
            clip_play(47, 1, 2);
        }
        w->step = 33;
    case 33:
        break;
    }
}

/* the work of a side's gauge frame task */
typedef struct {
    unsigned char side;         /* 0 */
    unsigned char frame;        /* 1: the frame's step */
    unsigned char power;        /* 2: the power gauge's step */
    unsigned char other;        /* 3: the other gauge's step */
    char unk4;
    unsigned char clip[4];      /* 5: the clips playing, one per step */
    char unk9[3];
    long stocks;                /* 12: the power gauge's stocks */
    long ostocks;               /* 16: the other gauge's */
} HUDWORK;

void gauge_clamp(long i, long j, unsigned char side);
void hud_gauge_clips_stop(long side);

/* the frames around a side's gauges: the frame comes in, the power gauge flashes when a stock
 * is won, and the other gauge's frame changes with its stocks; with debug switch 2 the gauges
 * fill by themselves, with 4 the other is kept full */
void hud_frames_task(TASK *t)
{
    long t1[2][2] = {{58, 59}, {66, 67}};
    long t2[2][2] = {{60, 63}, {68, 71}};
    long t3[2][2] = {{61, 64}, {69, 72}};
    long t4[2][5] = {{62, 65}, {70, 73}};
    long side;
    HUDWORK *w;
    long flags;
    long u36;
    long u32;
    long u28;
    long u24;
    long n1;
    long n0;
    long o1;
    long o0;
    long u4;
    long u0;

    side = 0;
    flags = 0;
    u36 = 0;
    w = t->work;
    side = w->side;
    if (g_teams[side].played_by == 1) {
        if (g_8C27CAA2 & 2) {
            if ((g_teams[side].cnt[0] & 3) == 3) {
                g_teams[side].gauge[0]++;
            }
            g_teams[side].cnt[0]++;
        }
        if (g_8C27CAA2 & 4) {
            g_teams[side].gauge[1] = 224;
        }
    }
    gauge_clamp(0, 0, side);
    gauge_clamp(1, 0, side);
    o0 = w->stocks;
    o1 = w->ostocks;
    n0 = g_teams[side].gauge[0] / 112;
    n1 = g_teams[side].gauge[1] / 112;
    if (w->stocks != n0) {
        w->stocks = n0;
        flags |= 1;
    }
    w->ostocks = n1;
    if (w->frame != 0 && w->frame != 1) {
        if (flags & 1) {
            w->power = 16;
        }
        if (g_round_flags & 4) {
            switch (w->ostocks) {
            case 0:
                if (w->other == 0 || w->other == 1) {
                    break;
                }
                w->other = 0;
                break;
            case 1:
                if (w->other == 16 || w->other == 17 || w->other == 32 || w->other == 33) {
                    break;
                }
                w->other = 32;
                break;
            case 2:
                if (w->other == 48 || w->other == 49 || w->other == 64 || w->other == 65) {
                    break;
                }
                w->other = 64;
                break;
            }
        } else {
            hud_gauge_clips_stop(side);
        }
    }
    switch (w->frame) {
    case 0:
        w->clip[0] = t1[side][0];
        clip_play(w->clip[0], 1, 2);
        w->frame = 1;
        break;
    case 1:
        if (clip_is_over(w->clip[0], 2)) {
            w->frame = 16;
        }
        break;
    case 16:
        w->clip[0] = t1[side][1];
        clip_play(w->clip[0], 1, 2);
        w->frame = 17;
        break;
    case 17:
        break;
    }
    switch (w->power) {
    case 0:
        w->clip[1] = t2[side][0];
        clip_play(w->clip[1], 1, 2);
        w->power = 1;
        break;
    case 1:
        break;
    case 16:
        w->clip[1] = t2[side][1];
        clip_play(w->clip[1], 1, 2);
        w->power = 17;
        break;
    case 17:
        if (clip_is_over(w->clip[1], 2)) {
            w->power = 0;
        }
        break;
    }
    switch (w->other) {
    case 0:
        hud_gauge_clips_stop(side);
        w->other = 1;
        break;
    case 1:
        break;
    case 16:
        hud_gauge_clips_stop(side);
        w->clip[2] = t3[side][0];
        clip_play(w->clip[2], 1, 2);
        w->other = 17;
        break;
    case 17:
        break;
    case 32:
        hud_gauge_clips_stop(side);
        w->clip[2] = t3[side][1];
        clip_play(w->clip[2], 1, 2);
        w->other = 33;
        break;
    case 33:
        if (clip_is_over(w->clip[2], 2)) {
            w->other = 16;
        }
        break;
    case 48:
        hud_gauge_clips_stop(side);
        w->clip[3] = t4[side][0];
        clip_play(w->clip[3], 1, 2);
        w->other = 49;
        break;
    case 49:
        break;
    case 64:
        hud_gauge_clips_stop(side);
        w->clip[3] = t4[side][1];
        clip_play(w->clip[3], 1, 2);
        w->other = 65;
        break;
    case 65:
        if (clip_is_over(w->clip[3], 2)) {
            w->other = 48;
        }
        break;
    }
}

/* stops the other gauge's frame clips of a side */
void hud_gauge_clips_stop(long side)
{
    if (side == 0) {
        clip_stop(61, 2);
        clip_stop(64, 2);
        clip_stop(62, 2);
        clip_stop(65, 2);
    } else {
        clip_stop(69, 2);
        clip_stop(72, 2);
        clip_stop(70, 2);
        clip_stop(73, 2);
    }
}

/* draws a side's life bars, one for each member, and its stun gauge */
void hud_life_task(TASK *t)
{
    long *w;
    long side;

    w = t->work;
    side = *w & 1;
    draw_life_bar(side, 0);
    if (g_teams[side].members >= 2) {
        draw_life_bar(side, 1);
    }
    if (g_teams[side].members >= 3) {
        draw_life_bar(side, 2);
    }
    draw_stun_gauge(side);
}

/* draws a side's power gauge, and the other when it is in play */
void hud_gauges_task(TASK *t)
{
    long side;
    long *w;

    side = 0;
    w = t->work;
    side = *w & 1;
    draw_power_gauge(side);
    if (g_round_flags & 4) {
        draw_skill_gauge(side);
    }
}

/* how hard a hit was, from its damage (negative): 0 to 3 */
long hit_hardness(short dmg)
{
    long r;

    r = 0;
    if (dmg <= -1 && dmg >= -10) {
        r = 1;
    } else if (dmg <= -11 && dmg >= -30) {
        r = 2;
    } else if (dmg <= -31) {
        r = 3;
    }
    return r;
}

/* how much a hit takes off the gauge at 1260, by how hard it was (lessened in a long combo, not
 * for 4), larger for the member on the floor */
long hit_gauge_loss(unsigned long id, char lvl)
{
    char t1[2][5] = {{0, 2, 8, 16, 32}, {0, 3, 12, 24, 32}};
    char t2[3][2] = {{0, 0}, {-1, 1}, {-2, 0}};
    char k;
    long side;
    long mem;
    long n;
    long i;
    long r;

    k = lvl;
    side = (id & 12) >> 2;
    mem = (id & 48) >> 4;
    r = 0;
    if (lvl != 4) {
        n = g_teams[side].hits;
        if (n <= 3) {
            i = 0;
        } else if (n <= 8) {
            i = 1;
        } else if (n >= 9) {
            i = 2;
        }
        k += t2[i][0];
        if (k < t2[i][1]) {
            k = t2[i][1];
        }
    }
    if (g_teams[side].on_floor == mem) {
        r = t1[1][k];
    } else {
        r = t1[0][k];
    }
    return r;
}

void *member_fighter(long side, long m);
#ifdef KOFXI_PORT                       /* without it the floats would go as doubles there */
void batch_add_turned_quad(void *batch, short n, short x, short y, float z, float sx, float sy,
                unsigned short u, unsigned short v, short w, short h, char a4, unsigned short a5,
                char a6, short tw, short th, long c0, long c1, long c2, long c3, short cx, short cy,
                short a76, short a80, short a84, short a88, long a92);
#else
void batch_add_turned_quad();                       /* no prototype: see docs/matching.md */
#endif
void draw_pieces(void *data, long count, short x, short y, float z);
void njSetTexture(void *tl);

/* the sprites a task collects in a frame, drawn at once by draw_pieces */
typedef struct {
    long count;
    void *ptr;
    char data[576];
} BATCH;

/* what a fighter's hits of this frame took off the gauge at 1260 (team.c) */
typedef struct {
    char unk0[1260];
    short w1260;
    short w1262;                /* 1262: how hard the hardest was */
} HITGAUGE;

/* the work of the timer task */
typedef struct {
    char unk0[16];
    unsigned short angle;       /* 16 */
    char unk18[4];
    short w22;                  /* 22 */
    char unk24[160];
    unsigned char step;         /* 184 */
    char unk185;
    char blink;                 /* 186 */
} TIMEWORK;
extern short g_round_balance;                /* the balance between the sides, -90 to 90 */
extern unsigned char g_round_won_by;        /* where it goes when no one hits (2: by the players) */
extern unsigned char g_sides_playing;        /* the players a human plays */
extern short g_round_timer[5];             /* the time: left, frames to the next second, frames a
                                         * second, the time before, frames gone */
extern unsigned short g_cpu_time;       /* the time shown */
extern unsigned long g_debug_bits[];

/* the timer: counts down the time (unless the board says it is infinite), plays its clips when
 * it changes, leans toward the side that hits, shakes with the hits, and blinks at ten seconds */
void hud_timer_task(TASK *t)
{
    TIMEWORK *w;
    BATCH batch;
    long col;
    short u54;
    long u48;
    long i;
    long j;
    long u36;
    long u32;
    short s;
    char lvl;
    short x;
    short y;
    short ww;
    short hh;
    unsigned short d;
    long u12;
    long draw;
    HITGAUGE *f;
    short tgt;

    col = 0x80FCB212;
    u54 = 0;
    lvl = 0;
    w = t->work;
    batch.count = 0;
    batch.ptr = batch.data;
    if (!(g_round_flags & 0x10000)) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                f = member_fighter(i, j);
                if (f) {
                    d = f->w1260;
                    if (d != 0) {
                        if (i) {
                            g_round_balance -= d;
                        } else {
                            g_round_balance += d;
                        }
                    }
                    if (g_round_balance <= -90) {
                        g_round_balance = -90;
                    }
                    if (g_round_balance >= 90) {
                        g_round_balance = 90;
                    }
                    if (lvl < f->w1262) {
                        lvl = f->w1262;
                    }
                    f->w1260 = 0;
                    f->w1262 = 0;
                    if (lvl) {
                        g_timer_shake = 0;
                        g_8C3599DD = lvl;
                    }
                }
            }
        }
    }
    if (g_timer_shake >= 0) {
        s = g_8C12BEA0[g_8C3599DD][g_timer_shake];
        g_timer_shake++;
    } else {
        s = 0;
    }
    if (s == 100) {
        g_timer_shake = -1;
        g_8C3599DD = 0;
        s = 0;
    }
    if (g_timer_shake == -1 && (g_round_flags & 256)) {
        switch (g_round_won_by) {
        case 0:
            tgt = 90;
            break;
        case 1:
            tgt = -90;
            break;
        case 2:
            if ((g_sides_playing & 3) == 3) {
                tgt = 0;
            } else if ((g_sides_playing & 3) == 1) {
                tgt = -90;
            } else {
                tgt = 90;
            }
            break;
        case 3:
        default:
            break;
        }
        s = tgt - g_round_balance;
        if (s >= 4) {
            s = 4;
        } else if (s <= -4) {
            s = -4;
        }
        g_round_balance += s;
        s = 0;
    } else if (g_timer_shake == -1 && (g_round_flags & 0x10000)) {
        switch (g_round_won_by) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            if ((g_sides_playing & 3) == 1) {
                tgt = -90;
            } else if ((g_sides_playing & 3) == 2) {
                tgt = 90;
            }
            break;
        case 3:
        default:
            break;
        }
    }
    w->angle = g_round_balance + s;
    g_round_timer[3] = g_round_timer[0];
    if (g_round_flags & 4) {
        if (!(g_round_flags & ~7)) {
            g_round_timer[4]++;
            if (!(g_debug_bits[0] & 16)) {
                g_round_timer[1]--;
                if (g_round_timer[1] < 0) {
                    g_round_timer[1] = g_round_timer[2];
                    g_round_timer[0]--;
                    if (g_cpu_time > 99) {
                        g_cpu_time = 99;
                    }
                }
                if (g_round_timer[0] < 0) {
                    g_round_flags |= 0x40000;
                    g_round_timer[0] = 0;
                }
            }
        }
    }
    g_cpu_time = g_round_timer[0];
    if (g_round_timer[3] != g_round_timer[0]) {
        if (g_round_timer[0] <= 10) {
            w->step = 32;
        } else {
            w->step = 16;
        }
    }
    switch (w->step) {
    case 0:
        clip_play(37, 1, 2);
        w->step = 1;
    case 1:
        if (clip_is_over(37, 2)) {
            if (g_round_timer[0] <= 10) {
                w->step = 32;
            } else {
                w->step = 16;
            }
        }
        break;
    case 16:
        if (g_round_timer[0] % 10 == 9) {
            clip_play(39, 1, 2);
        } else {
            clip_play(41, 1, 2);
        }
        w->step = 17;
    case 17:
        break;
    case 32:
        if (g_round_timer[0] % 10 == 9) {
            clip_play(40, 1, 2);
        } else {
            clip_play(42, 1, 2);
        }
        w->step = 33;
    case 33:
        break;
    }
    if (g_round_balance > 0) {
        col = 0x80FF0000;
    }
    if (g_round_balance < 0) {
        col = 0x800000FF;
    }
    x = g_timer_places[0].x;
    y = g_timer_places[0].y;
    ww = g_timer_places[2].x - g_timer_places[0].x;
    hh = (g_timer_places[1].y - g_timer_places[0].y) / 2.0f;
    draw = 1;
    if (g_round_timer[0] <= 10) {
        if (!(g_round_flags & 0x10100)) {
            if (w->blink & 4) {
                draw = 1;
            } else {
                draw = 0;
            }
            w->blink++;
        }
    }
    if (draw) {
        batch_add_turned_quad(&batch, 1, x, y, 0.0f, 1.0f, 1.0f, 0, 0, 128, 64, 0, 0, 0, 128, 128, -1, -1, -1,
                   -1, 64, 64, 0, 0, 0, w->angle, 8192);
        batch_add_turned_quad(&batch, 1, x, y + hh, 0.01f, 1.0f, 1.0f, 0, 64, 128, 64, 0, 0, 0, 128, 128, col,
                   col, col, col, 64, 0, 0, 0, 0, w->angle, 8192);
        batch_add_turned_quad(&batch, 3, x, y + hh, 0.01f, 1.0f, 1.0f, 0, 64, 128, 64, 0, 0, 0, 128, 128, -1,
                   -1, -1, -1, 64, 0, 0, 0, 0, w->angle, 0);
    }
    w->w22 += 4;
    if (w->w22 >= 0) {
        w->w22 = 0;
    }
    njSetTexture(&g_8C12B598);
    draw_pieces(batch.data, batch.count, 0, 0, g_timer_places[0].z);
}

extern unsigned short g_scene_number;       /* the stage being played */
void sign_79(void);
void stage_music(long a);
void task_end(TASK *t);

/* the round's opening clip; when it has played the round starts */
void round_opening_task(TASK *t)
{
    long unused[2];
    HUDWORK *w;

    w = t->work;
    switch (w->frame) {
    case 0:
        clip_play(0, 1, 2);
        w->frame = 1;
    case 1:
        if (clip_is_over(0, 2)) {
            w->frame = 48;
        } else {
            break;
        }
    case 48:
        if (g_scene_number == 258) {
            sign_79();
        }
        g_round_flags |= 4;
        stage_music(0);
        task_end(t);
        return;
    }
}

void sign_counter(long side);
void sign_side_75(long side);
void sign_side_76(long side);
void sign_side_3(long side);
void sign_7(TASK *t);
void sign_8(TASK *t);
void sign_1(TASK *t);
void sign_2(TASK *t);
void sign_74(TASK *t);

/* plays the clips for what the side's flags announce */
void hud_signs_task(TASK *t)
{
    HUDWORK *w;

    w = t->work;
    if (g_teams[w->side].hits >= 2) {
    }
    if (g_teams[w->side].flags & 32) {
        sign_counter(w->side);
    }
    if (g_teams[w->side].flags & 128) {
        sign_side_75(w->side);
    }
    if (g_teams[w->side].flags & 256) {
        sign_side_76(w->side);
    }
    if (g_teams[w->side].flags & 4) {
        sign_side_3(w->side);
    }
    if (g_teams[w->side].flags & 16) {
        sign_8(t);
    }
    if (g_teams[w->side].flags & 8) {
        sign_7(t);
    }
    if (g_teams[w->side].flags & 1) {
        sign_1(t);
    }
    if (g_teams[w->side].flags & 2) {
        sign_2(t);
    }
    if (g_teams[w->side].flags & 64) {
        sign_74(t);
    }
}

void sign_counter(long side)
{
    long unused;

    switch (side) {
    case 0:
        clip_play(5, 1, 2);
        break;
    case 1:
        clip_play(6, 1, 2);
        break;
    }
}

void sign_side_75(long side)
{
    long unused;

    switch (side) {
    case 0:
        clip_play(75, 1, 2);
        break;
    case 1:
        clip_play(77, 1, 2);
        break;
    }
}

void sign_side_76(long side)
{
    long unused;

    switch (side) {
    case 0:
        clip_play(76, 1, 2);
        break;
    case 1:
        clip_play(78, 1, 2);
        break;
    }
}

void sign_side_3(long side)
{
    long unused;

    if (side) {
        clip_play(4, 1, 2);
    } else {
        clip_play(3, 1, 2);
    }
}

void sign_7(TASK *t)
{
    long unused;

    clip_stop(8, 2);
    clip_play(7, 1, 2);
}

void sign_8(TASK *t)
{
    long unused;

    clip_stop(7, 2);
    clip_play(8, 1, 2);
}

void sign_1(TASK *t)
{
    long unused;

    clip_play(1, 1, 2);
}

void sign_2(TASK *t)
{
    long unused;

    if (g_round_flags & 0x10100) {
        return;
    }
    clip_play(2, 1, 2);
}

void sign_74(TASK *t)
{
    long unused;

    clip_play(74, 1, 2);
}

extern unsigned short g_stage_state;
extern unsigned long g_attribute_colors_flags[];
void music_stop(void);
short team_life(unsigned char side);
long clip_is_playing(long i, long slot);
void clip_hide(long i, long on, long slot);
void ko_task(TASK *t);

/* "Time over": its clip, then the "KO" task */
void time_over_task(TASK *t)
{
    HUDWORK *w;
    HUDWORK *nw;
    TASK *nt;

    w = t->work;
    switch (w->frame) {
    case 0:
        clip_play(14, 1, 2);
        w->frame = 1;
    case 1:
        if (clip_is_over(14, 2)) {
            w->frame = 2;
        }
        break;
    case 2:
        nt = task_start(ko_task, "KO", 57, 3, 0);
        nw = nt->work;
        nw->frame = 0;
        g_round_flags |= 8;
        task_end(t);
        return;
    }
}

/* the end of a round: the clip for how it was won, then the "KO" task */
void round_end_task(TASK *t)
{
    HUDWORK *w;
    HUDWORK *nw;
    TASK *nt;

    w = t->work;
    switch (w->frame) {
    case 0:
        switch (g_round_won_by) {
        case 0:
            switch (g_teams[0].won_how) {
            case 0:
                w->frame = 16;
                break;
            case 1:
                w->frame = 32;
                break;
            case 2:
                w->frame = 48;
                break;
            case 3:
                w->frame = 64;
                break;
            }
            break;
        case 1:
            switch (g_teams[1].won_how) {
            case 0:
                w->frame = 16;
                break;
            case 1:
                w->frame = 32;
                break;
            case 2:
                w->frame = 48;
                break;
            case 3:
                w->frame = 64;
                break;
            }
            break;
        case 2:
        case 3:
        default:
            w->frame = 80;
            break;
        }
        g_stage_state |= 32;
        g_teams[0].script_flags |= 2048;
        g_teams[1].script_flags |= 2048;
        g_attribute_colors_flags[0] |= 1;
        music_stop();
        break;
    case 16:
        clip_play(53, 1, 2);
        clip_play(9, 1, 2);
        w->power = 9;
        w->frame = 96;
        break;
    case 32:
        clip_play(53, 1, 2);
        clip_play(11, 1, 2);
        w->power = 11;
        w->frame = 96;
        break;
    case 48:
        clip_play(53, 1, 2);
        clip_play(12, 1, 2);
        w->power = 12;
        w->frame = 96;
        break;
    case 64:
        clip_play(53, 1, 2);
        clip_play(13, 1, 2);
        w->power = 13;
        w->frame = 96;
        break;
    case 80:
        clip_play(53, 1, 2);
        clip_play(10, 1, 2);
        w->power = 10;
        w->frame = 96;
        break;
    case 96:
        if (clip_is_over(w->power, 2)) {
            w->frame = 112;
            g_teams[0].script_flags |= 4096;
            g_teams[1].script_flags |= 4096;
            g_stage_state &= 0xFFDF;
            g_attribute_colors_flags[0] &= ~1;
        }
        break;
    case 112:
        if (g_round_flags & 0x20000) {
            nt = task_start(ko_task, "KO", 57, 3, 0);
            nw = nt->work;
            nw->frame = 0;
            g_round_flags |= 16;
            task_end(t);
            return;
        }
        break;
    }
}

/* "KO": the clip for who won (a perfect, or not) or a draw */
void ko_task(TASK *t)
{
    HUDWORK *w;

    w = t->work;
    switch (w->frame) {
    case 0:
        switch (g_round_won_by) {
        case 0:
            if (g_teams[0].played_by == 2) {
                w->frame = 48;
            } else if (team_life(0) == 336) {
                w->frame = 16;
            } else {
                w->frame = 17;
            }
            break;
        case 1:
            if (g_teams[1].played_by == 2) {
                w->frame = 48;
            } else if (team_life(1) == 336) {
                w->frame = 32;
            } else {
                w->frame = 33;
            }
            break;
        case 2:
        case 3:
        default:
            w->frame = 64;
            break;
        }
        g_round_flags |= 512;
        break;
    case 16:
        clip_play(19, 1, 2);
        w->power = 19;
        w->frame = 80;
        break;
    case 17:
        clip_play(16, 1, 2);
        w->power = 16;
        w->frame = 80;
        break;
    case 32:
        clip_play(20, 1, 2);
        w->power = 20;
        w->frame = 80;
        break;
    case 33:
        clip_play(17, 1, 2);
        w->power = 17;
        w->frame = 80;
        break;
    case 48:
        clip_play(18, 1, 2);
        w->power = 18;
        w->frame = 80;
        break;
    case 64:
        clip_play(15, 1, 2);
        w->power = 15;
        w->frame = 80;
        break;
    case 80:
        if (clip_is_over(w->power, 2)) {
            w->frame = 96;
        }
        break;
    case 96:
        g_round_flags |= 32;
        task_end(t);
        return;
    }
}

/* hides the clips 21 to 36 while clip 7 or 8 plays */
void hud_clips_follow(HUDWORK *w)
{
    if (clip_is_playing(7, 2) || clip_is_playing(8, 2)) {
        clip_hide(21, 1, 2);
        clip_hide(22, 1, 2);
        clip_hide(23, 1, 2);
        clip_hide(24, 1, 2);
        clip_hide(25, 1, 2);
        clip_hide(26, 1, 2);
        clip_hide(27, 1, 2);
        clip_hide(28, 1, 2);
        clip_hide(29, 1, 2);
        clip_hide(30, 1, 2);
        clip_hide(31, 1, 2);
        clip_hide(32, 1, 2);
        clip_hide(33, 1, 2);
        clip_hide(34, 1, 2);
        clip_hide(35, 1, 2);
        clip_hide(36, 1, 2);
    } else {
        clip_hide(21, 0, 2);
        clip_hide(22, 0, 2);
        clip_hide(23, 0, 2);
        clip_hide(24, 0, 2);
        clip_hide(25, 0, 2);
        clip_hide(26, 0, 2);
        clip_hide(27, 0, 2);
        clip_hide(28, 0, 2);
        clip_hide(29, 0, 2);
        clip_hide(30, 0, 2);
        clip_hide(31, 0, 2);
        clip_hide(32, 0, 2);
        clip_hide(33, 0, 2);
        clip_hide(34, 0, 2);
        clip_hide(35, 0, 2);
        clip_hide(36, 0, 2);
    }
}

void combo_moves_clear(long player);

/* the combo counter: the hits as they come, the combo's bonus when it ends, and its clips */
void combo_counter_task(TASK *t)
{
    HUDWORK *w;
    long side;
    long flags = 0;
    long i;
    PLAYER *p;
    long total;
    long per;
    struct {
        long base;              /* the bonus for a move of this kind */
        long more;              /* for each more of it */
        long add;
    } tbl[11] = {
        {300, 200, 0}, {600, 500, 0}, {0, 0, 0}, {1000, 600, 0}, {1000, 600, 0}, {2000, 800, 0},
        {4000, 800, 0}, {5000, 1000, 2}, {6000, 1500, 2}, {8000, 2000, 3}, {9000, 2500, 3},
    };

    w = t->work;
    side = w->side;
    p = &g_teams[side];
    if (g_teams[side].hits == 2 && g_teams[side].last == 1) {
        if (g_teams[side].hits > 99) {
            g_teams[side].hits = 99;
        }
        g_teams[side].shown = g_teams[side].hits;
        w->frame = 0;
    } else if (g_teams[side].hits >= 3 && g_teams[side].hits != g_teams[side].last) {
        if (g_teams[side].hits > 99) {
            g_teams[side].hits = 99;
        }
        g_teams[side].shown = g_teams[side].hits;
        if (w->frame != 0 && w->frame != 1) {
            w->frame = 16;
            flags = 1;
            if (g_teams[side].hits / 10 % 10 != g_teams[side].last / 10 % 10) {
                flags |= 2;
            }
        }
    } else if (g_teams[side].hits == 0 && g_teams[side].last >= 2) {
        g_teams[side].shown = g_teams[side].last;
        if (w->frame == 18) {
            w->frame = 32;
        }
    } else if (g_teams[side].hits == 0 && w->frame == 18) {
        w->frame = 32;
    }
    if (g_teams[side].hits == 0 && g_teams[side].last >= 0) {
        total = 0;
        for (i = 0; i < 11; i++) {
            if (p->moves[i].n) {
                total += tbl[i].base;
                if (p->moves[i].n >= 2) {
                    if (p->moves[i].w4) {
                        per = p->moves[i].w2 + tbl[i].add - 1;
                    } else {
                        per = p->moves[i].w2 - 1;
                    }
                    total += tbl[i].more * per;
                }
            }
        }
        if (total) {
            score_add(side, total);
            p->bonus = total;
            combo_moves_clear(side);
        }
    }
    switch (w->frame) {
    case 0:
        if (side) {
            clip_play(32, 1, 2);
            w->power = 32;
        } else {
            clip_play(25, 1, 2);
            w->power = 25;
        }
        w->frame = 1;
    case 1:
        hud_clips_follow(w);
        if (clip_is_over(w->power, 2)) {
            w->frame = 16;
        }
        break;
    case 16:
        if (side) {
            clip_play(36, 1, 2);
            clip_play(31, 1, 2);
            if (flags & 2) {
                clip_play(34, 1, 2);
            }
            w->power = 31;
        } else {
            clip_play(35, 1, 2);
            clip_play(24, 1, 2);
            if (flags & 2) {
                clip_play(27, 1, 2);
            }
            w->power = 24;
        }
        w->frame = 17;
    case 17:
        hud_clips_follow(w);
        if (clip_is_over(w->power, 2)) {
            w->frame = 18;
        }
        break;
    case 18:
        hud_clips_follow(w);
        break;
    case 32:
        if (side) {
            clip_play(33, 1, 2);
            w->power = 33;
        } else {
            clip_play(26, 1, 2);
            w->power = 26;
        }
        w->frame = 33;
    case 33:
        hud_clips_follow(w);
        if (clip_is_over(w->power, 2)) {
            w->frame = 48;
        }
        break;
    case 48:
        if (g_teams[side].shown >= 30) {
            if (side) {
                clip_play(29, 1, 2);
                w->power = 29;
            } else {
                clip_play(22, 1, 2);
                w->power = 22;
            }
        } else if (g_teams[side].shown >= 20) {
            if (side) {
                clip_play(28, 1, 2);
                w->power = 28;
            } else {
                clip_play(21, 1, 2);
                w->power = 21;
            }
        } else if (g_teams[side].shown >= 10) {
            if (side) {
                clip_play(30, 1, 2);
                w->power = 30;
            } else {
                clip_play(23, 1, 2);
                w->power = 23;
            }
        }
        w->frame = 49;
    case 49:
        hud_clips_follow(w);
        if (clip_is_over(w->power, 2)) {
            w->frame = 64;
        }
        break;
    case 64:
        break;
    case 80:
        break;
    }
    g_teams[side].last = g_teams[side].hits;
}

typedef struct {
    short u, v, w, h;
} SPRRECT;
extern SPRRECT g_font_cells[];            /* the font's characters (from 28) and the labels */
extern char g_fixed_font[];               /* the font's texture */
void draw_cell(SPRRECT *s, void *tex, float x, float y, long a, long b, float c, float d,
                long e, long f);
int sprintf(char *s, const char *fmt, ...);

/* a side's rounds won in a row, with two humans; its score and the rounds against the machine */
void hud_wins_score_task(TASK *t)
{
    long *w;
    PLAYER *p;
    long side;
    char buf[32];
    long i;

    w = t->work;
    side = *w;
    p = &g_teams[side];
    if (g_round_flags & 4) {
        if (p->played_by == 1) {
            if ((g_sides_playing & 3) == 3) {
                switch (side) {
                case 0:
                    if (p->wins) {
                        draw_cell(&g_font_cells[12], g_fixed_font, 64.0f, -5.0f, 0, 1,
                                   15.5f, 512.0f, -1, 0);
                        sprintf(buf, "%02d", p->wins);
                        for (i = 0; i < 2; i++) {
                            draw_cell(&g_font_cells[buf[i] - 28], g_fixed_font, i * 14 + 120,
                                       -5.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                        }
                    } else {
                        draw_cell(&g_font_cells[11], g_fixed_font, 64.0f, -5.0f, 0, 1,
                                   15.5f, 512.0f, -1, 0);
                    }
                    break;
                case 1:
                    if (p->wins) {
                        draw_cell(&g_font_cells[12], g_fixed_font, 496.0f, -5.0f, 0, 1,
                                   15.5f, 512.0f, -1, 0);
                        sprintf(buf, "%02d", p->wins);
                        for (i = 0; i < 2; i++) {
                            draw_cell(&g_font_cells[buf[i] - 28], g_fixed_font, i * 14 + 552,
                                       -5.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                        }
                    } else {
                        draw_cell(&g_font_cells[11], g_fixed_font, 488.0f, -5.0f, 0, 1,
                                   15.5f, 512.0f, -1, 0);
                    }
                    break;
                }
            } else {
                switch (side) {
                case 0:
                    if (p->wins) {
                        draw_cell(&g_font_cells[12], g_fixed_font, 64.0f, -3.0f, 0, 1,
                                   15.5f, 512.0f, -1, 0);
                        sprintf(buf, "%02d", p->wins);
                        for (i = 0; i < 2; i++) {
                            draw_cell(&g_font_cells[buf[i] - 28], g_fixed_font, i * 14 + 120,
                                       -3.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                        }
                    }
                    draw_cell(&g_font_cells[14], g_fixed_font, 64.0f, 13.0f, 0, 1,
                               15.5f, 512.0f, -1, 0);
                    sprintf(buf, "%08d", p->score);
                    for (i = 0; i < 8; i++) {
                        draw_cell(&g_font_cells[buf[i] - 28], g_fixed_font, i * 14 + 112, 13.0f, 0, 1,
                                   15.5f, 512.0f, -1, 0);
                    }
                    break;
                case 1:
                    if (p->wins) {
                        draw_cell(&g_font_cells[12], g_fixed_font, 496.0f, -3.0f, 0, 1,
                                   15.5f, 512.0f, -1, 0);
                        sprintf(buf, "%02d", p->wins);
                        for (i = 0; i < 2; i++) {
                            draw_cell(&g_font_cells[buf[i] - 28], g_fixed_font, i * 14 + 552,
                                       -3.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                        }
                    }
                    draw_cell(&g_font_cells[14], g_fixed_font, 420.0f, 13.0f, 0, 1,
                               15.5f, 512.0f, -1, 0);
                    sprintf(buf, "%08d", p->score);
                    for (i = 0; i < 8; i++) {
                        draw_cell(&g_font_cells[buf[i] - 28], g_fixed_font, i * 14 + 472, 13.0f, 0, 1,
                                   15.5f, 512.0f, -1, 0);
                    }
                    break;
                }
            }
        }
    }
}

/* clip 79 */
void sign_79(void)
{
    clip_play(79, 1, 2);
}

NJS_TEXLIST g_8C12B598 = { g_8C359F04, 4 };
short g_8C12B5A0[8] = { 1024, 1024, 128, 128, 128, 128, 128, 128 };   /* the movie's sizes */
CLIPDEF g_8C12B5B0[PORT_ONLY(14 +) 162] = {
    {0, 0, 0, 360, 0, 72, 72},
    {0, 0, 0, 264, 224, 32, 32},
    {0, 0, 0, 0, 0, 248, 96},
    {0, 0, 0, 0, 104, 248, 96},
    {0, 0, 0, 304, 0, 48, 96},
    {0, 0, 0, 248, 0, 48, 96},
    {0, 0, 0, 0, 208, 168, 48},
    {0, 0, 0, 216, 208, 40, 48},
    {0, 0, 0, 168, 208, 40, 48},
    {0, 0, 0, 304, 144, 32, 32},
    {0, 0, 0, 304, 104, 32, 32},
    {0, 0, 0, 304, 176, 8, 8},
    {0, 0, 0, 280, 208, 8, 8},
    {0, 0, 0, 264, 208, 8, 8},
    {0, 0, 1, 0, 0, 128, 128},
    {0, 0, 2, 0, 0, 128, 128},
    {0, 0, 0, 280, 208, 8, 8},
    {0, 0, 0, 264, 208, 8, 8},
    {0, 0, 0, 280, 208, 8, 8},
    {0, 0, 0, 264, 208, 8, 8},
    {0, 0, 0, 320, 176, 8, 8},
    {0, 0, 0, 440, 0, 24, 40},
    {0, 0, 0, 464, 0, 24, 40},
    {0, 0, 0, 488, 0, 24, 40},
    {0, 0, 0, 512, 0, 24, 40},
    {0, 0, 0, 536, 0, 24, 40},
    {0, 0, 0, 560, 0, 24, 40},
    {0, 0, 0, 584, 0, 24, 40},
    {0, 0, 0, 608, 0, 24, 40},
    {0, 0, 0, 632, 0, 24, 40},
    {0, 0, 0, 656, 0, 24, 40},
    {0, 0, 0, 440, 48, 24, 24},
    {0, 0, 0, 464, 48, 24, 24},
    {0, 0, 0, 488, 48, 24, 24},
    {0, 0, 0, 512, 48, 24, 24},
    {0, 0, 0, 536, 48, 24, 24},
    {0, 0, 0, 560, 48, 24, 24},
    {0, 0, 0, 0, 264, 56, 64},
    {0, 0, 0, 56, 264, 56, 64},
    {0, 0, 0, 112, 264, 56, 64},
    {0, 0, 0, 168, 264, 56, 64},
    {0, 0, 0, 224, 264, 56, 64},
    {0, 0, 0, 280, 264, 56, 64},
    {0, 0, 0, 336, 264, 56, 64},
    {0, 0, 0, 392, 264, 56, 64},
    {0, 0, 0, 448, 264, 56, 64},
    {0, 0, 0, 504, 264, 56, 64},
    {0, 0, 0, 336, 120, 248, 72},
    {0, 0, 0, 360, 80, 216, 40},
    {0, 0, 0, 296, 584, 216, 152},
    {0, 0, 0, 512, 584, 144, 144},
    {0, 0, 0, 0, 616, 144, 128},
    {0, 0, 0, 144, 616, 152, 128},
    {0, 0, 0, 296, 192, 120, 48},
    {0, 0, 0, 424, 192, 144, 48},
    {0, 0, 0, 304, 240, 120, 24},
    {0, 0, 0, 688, 0, 120, 32},
    {0, 0, 0, 816, 0, 128, 32},
    {0, 0, 0, 560, 304, 144, 32},
    {0, 0, 0, 584, 40, 160, 120},
    {0, 0, 0, 744, 40, 160, 120},
    {0, 0, 0, 904, 40, 120, 32},
    {0, 0, 0, 904, 72, 120, 32},
    {0, 0, 0, 912, 104, 104, 32},
    {0, 0, 0, 584, 160, 232, 48},
    {0, 0, 0, 896, 160, 72, 48},
    {0, 0, 0, 816, 160, 80, 48},
    {0, 0, 0, 576, 208, 144, 48},
    {0, 0, 0, 728, 208, 152, 48},
    {0, 0, 0, 560, 256, 240, 48},
    {0, 0, 0, 888, 208, 120, 32},
    {0, 0, 0, 800, 256, 160, 40},
    {0, 0, 0, 704, 304, 144, 32},
    {0, 0, 0, 656, 584, 280, 64},
    {0, 0, 0, 0, 808, 640, 160},
    {0, 0, 0, 352, 744, 344, 64},
    {0, 0, 0, 656, 648, 200, 48},
    {0, 0, 0, 0, 744, 120, 32},
    {0, 0, 0, 120, 744, 120, 32},
    {0, 0, 0, 696, 696, 328, 136},
    {0, 0, 0, 0, 336, 72, 72},
    {0, 0, 0, 72, 336, 72, 72},
    {0, 0, 0, 144, 336, 72, 72},
    {0, 0, 0, 216, 336, 72, 72},
    {0, 0, 0, 288, 336, 72, 72},
    {0, 0, 0, 360, 336, 72, 72},
    {0, 0, 0, 432, 336, 72, 72},
    {0, 0, 0, 504, 336, 72, 72},
    {0, 0, 0, 576, 336, 72, 72},
    {0, 0, 0, 648, 336, 72, 72},
    {0, 0, 0, 720, 336, 72, 72},
    {0, 0, 0, 792, 336, 72, 72},
    {0, 0, 0, 864, 336, 72, 72},
    {0, 0, 0, 936, 336, 72, 72},
    {0, 0, 0, 0, 408, 72, 72},
    {0, 0, 0, 72, 408, 72, 72},
    {0, 0, 0, 144, 408, 72, 72},
    {0, 0, 0, 216, 408, 72, 72},
    {0, 0, 0, 288, 408, 72, 72},
    {0, 0, 0, 360, 408, 72, 72},
    {0, 0, 0, 432, 408, 72, 72},
    {0, 0, 0, 504, 408, 72, 72},
    {0, 0, 0, 576, 408, 72, 72},
    {0, 0, 0, 648, 408, 72, 72},
    {0, 0, 0, 720, 408, 72, 72},
    {0, 0, 0, 792, 408, 72, 72},
    {0, 0, 0, 864, 408, 72, 72},
    {0, 0, 0, 936, 408, 72, 72},
    {0, 0, 0, 0, 480, 72, 72},
    {0, 0, 0, 72, 480, 72, 72},
    {0, 0, 0, 144, 480, 72, 72},
    {0, 0, 0, 216, 480, 72, 72},
    {0, 0, 0, 288, 480, 72, 72},
    {0, 0, 0, 360, 480, 72, 72},
    {0, 0, 0, 432, 480, 72, 72},
    {0, 0, 0, 504, 480, 72, 72},
    {0, 0, 0, 576, 480, 72, 72},
    {0, 0, 0, 648, 480, 72, 72},
    {0, 0, 0, 720, 480, 72, 72},
    {0, 0, 0, 792, 480, 72, 72},
    {0, 0, 0, 864, 480, 72, 72},
    {0, 0, 0, 0, 552, 32, 32},
    {0, 0, 0, 32, 552, 32, 32},
    {0, 0, 0, 64, 552, 32, 32},
    {0, 0, 0, 96, 552, 32, 32},
    {0, 0, 0, 128, 552, 32, 32},
    {0, 0, 0, 160, 552, 32, 32},
    {0, 0, 0, 192, 552, 32, 32},
    {0, 0, 0, 224, 552, 32, 32},
    {0, 0, 0, 256, 552, 32, 32},
    {0, 0, 0, 288, 552, 32, 32},
    {0, 0, 0, 320, 552, 32, 32},
    {0, 0, 0, 352, 552, 32, 32},
    {0, 0, 0, 384, 552, 32, 32},
    {0, 0, 0, 416, 552, 32, 32},
    {0, 0, 0, 448, 552, 32, 32},
    {0, 0, 0, 480, 552, 32, 32},
    {0, 0, 0, 512, 552, 32, 32},
    {0, 0, 0, 544, 552, 32, 32},
    {0, 0, 0, 576, 552, 32, 32},
    {0, 0, 0, 608, 552, 32, 32},
    {0, 0, 0, 640, 552, 32, 32},
    {0, 0, 0, 672, 552, 32, 32},
    {0, 0, 0, 704, 552, 32, 32},
    {0, 0, 0, 736, 552, 32, 32},
    {0, 0, 0, 768, 552, 32, 32},
    {0, 0, 0, 800, 552, 32, 32},
    {0, 0, 0, 832, 552, 32, 32},
    {0, 0, 0, 864, 552, 32, 32},
    {0, 0, 0, 896, 552, 32, 32},
    {0, 0, 0, 928, 552, 32, 32},
    {0, 0, 0, 960, 552, 32, 32},
    {0, 0, 0, 992, 552, 32, 32},
    {0, 0, 0, 0, 584, 32, 32},
    {0, 0, 0, 32, 584, 32, 32},
    {0, 0, 0, 64, 584, 32, 32},
    {0, 0, 0, 96, 584, 32, 32},
    {0, 0, 0, 128, 584, 32, 32},
    {0, 0, 0, 160, 584, 32, 32},
    {0, 0, 0, 192, 584, 32, 32},
    {0, 0, 0, 224, 584, 32, 32},
    {0, 0, 0, 256, 584, 32, 32},
#ifdef KOFXI_PORT                       /* 162: the PS2 version's seven, large and small */
    {0, 0, 0, 696, 832, 72, 72},
    {0, 0, 0, 768, 832, 72, 72},
    {0, 0, 0, 840, 832, 72, 72},
    {0, 0, 0, 696, 904, 72, 72},
    {0, 0, 0, 768, 904, 72, 72},
    {0, 0, 0, 840, 904, 72, 72},
    {0, 0, 0, 912, 904, 72, 72},
    {0, 0, 0, 696, 991, 32, 32},
    {0, 0, 0, 728, 991, 32, 32},
    {0, 0, 0, 760, 991, 32, 32},
    {0, 0, 0, 792, 991, 32, 32},
    {0, 0, 0, 824, 991, 32, 32},
    {0, 0, 0, 856, 991, 32, 32},
    {0, 0, 0, 888, 991, 32, 32},
#endif
};
char *g_8C12BE8C[4] = { "ex_000.lz", "ex_001.lz", "ex_002.lz", "ex_003.lz" };
char *g_8C12BE9C[1] = { "Ex_Movie.Mdp" };
short g_8C12BEA0[5][9] = {
    {2, -2, 1, -1, 100, 0, 0, 0, 0},
    {2, -2, 1, -1, 100, 0, 0, 0, 0},
    {12, -6, 4, -4, 2, -2, 100, 0, 0},
    {24, -12, 12, -12, 6, -6, 2, -2, 100},
    {48, -24, 24, -24, 12, -12, 4, -4, 100},
};
unsigned long g_8C12BEFC[7] = { 0x00000000, 0x000000FF, 0x0000FF00, 0x00FFFF00,
                                 0x00FF7F00, 0x00FF0000, 0x00FFFFFF };
unsigned long g_8C12BF18[6] = { 0x00000000, 0x00FFFF00, 0x000000FF,
                                 0x00FF0000, 0x00FFFFFF, 0x00FFFFFF };
unsigned long g_8C12BF30[4] = { 0x00000000, 0xFFFF0000, 0xFFFFFFFF, 0x00000000 };   /* not used */
