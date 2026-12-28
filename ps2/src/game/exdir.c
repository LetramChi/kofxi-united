/* exdir.c - the fight's screen: "gauExDirector", which loads the EX movie (the clips the frames
 * around the gauges are made of) with its textures; the life bars, the power gauge, the other
 * gauge and the stun gauge; the tasks that play the frames' clips; the timer; how a hit takes the
 * gauge at 1260; the clips for the round's start and end ("Time over", "KO"), the announcements
 * and the combo counter with its bonus; and the rounds won in a row and the score.
 */
#include "game/kofxi.h"

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    int unk[4];
    void *work;
} TASK;

/* Ninja's NJS_TEXNAME and NJS_TEXLIST */
typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned int nbTexture;
} NJS_TEXLIST;

extern unsigned char g_scene_ending;
extern int g_loaded_files[];               /* the files read */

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
    unsigned char on_floor;      /* 1: the member on the floor */
    char unk2[3];
    unsigned char members;       /* 5: how many in the team */
    char won[1];
    unsigned char hits;          /* 7: the hits in the combo */
    unsigned char last;          /* 8: the hits the frame before */
    unsigned char shown;         /* 9: the hits shown */
    unsigned char played_by;     /* 10: 1 = a human plays it */
    char unkB[1];
    unsigned int flags;          /* 12 */
    char unk10[2];
    unsigned short script_flags; /* 18 */
    unsigned short wins;         /* 20: the rounds won in a row */
    char unk16[18];
    unsigned char order[3];      /* 40: the members' order */
    unsigned char won_how;       /* 43: how the round was won */
    unsigned char b44;           /* 44 */
    char unk2D[11];
    int gauge[2];                /* 56: the two gauges' totals */
    unsigned char cnt[4];        /* 64: [0] counts the frames the gauges fill by themselves */
    int score;                   /* 68 */
    int bonus;                   /* 72: the combo's bonus */
    char unk4C[256];
    MEMBER team[3];              /* 252 */ /* +0x14C here */
    COMBOHIT moves[11];          /* 348: the combo's moves, by kind */ /* +0x1AC here */
    char unk1EE[90];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */
extern PLAYER teams[4];
extern int g_frame_count;                 /* the frame count */
extern unsigned char D_009BD9D8;        /* the debug switches */
extern unsigned int g_round_flags;        /* the game's flags */

/* where a life bar goes on the screen */
typedef struct {
    float x0, y0, z;            /* 0: its left end, top */
    float x1, y1;               /* 12: its left end, bottom */
    float unk20;
    float x2;                   /* 24: its right end, top */
    float unk28[2];
    float x3;                   /* 36: its right end, bottom */
    float unk40[5];
    unsigned char alpha;        /* 60 */
    char unk61[3];
} BARPOS;

/* where a gauge goes on the screen */
typedef struct {
    float x0, y0, z;            /* 0: its left end, top */
    float unk12;
    float y1;                   /* 16: its bottom */
    float unk20;
    float x2;                   /* 24: its right end */
    float unk28[8];
    unsigned short alpha;       /* 60 */
    char unk62[2];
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
    unsigned char low;                   /* 52: set while it is low */
    char unk53[3];
} STUNPOS;

/* a coloured point */
typedef struct {
    float x;
    float y;
    float z;
    unsigned int col;
} PVTX;
void draw_flat(PVTX *v, int n, int a);

extern NJS_TEXLIST g_8C12B598;
extern short g_8C12B5A0[];
extern short g_8C12BEA0[5][9];          /* the shakes, by how hard; 100 ends one */
extern CLIPDEF g_8C12B5B0[];
extern char *g_8C12BE8C[4];
extern char *g_8C12BE9C[1];
extern unsigned int g_8C12BEFC[];       /* the power gauge's colours, by stock */
extern unsigned int g_8C12BF18[];       /* the other gauge's */

TASK *task_start(void (*func)(TASK *t), const char *name, int a, int b, int c);
void tasks_clear(void);
void object_set_function(void (*func)(TASK *t), TASK *t);
void task_rewind(TASK *t);
void sounds_cut_all(void);
void scene_number_set(int n);
void join_forbid(void);
void mode_reset(void);
void file_list_free(void);
void free_and_clear(void *p);
void file_list_clear(void);
short file_list_load(char **p, int n);
void *unpack_lz(int h);
void file_slots_clear(void);
int textures_are_loaded(void);
void texture_queue_add(NJS_TEXLIST *tl);
void movie_add(int a, int b, NJS_TEXLIST *tl, void *c, void *d, int e, int f);
void movies_free(void);
void clip_stop(int i, int slot);
TASK *clip_play(int i, int mode, int slot);
int clip_is_over(int a, int b);
void njSetBackColor(unsigned int c1, unsigned int c2, unsigned int c3);
void njSetTextureName(NJS_TEXNAME *texname, void *addr, unsigned int globalIndex,
                      unsigned int attr);
void njReleaseTexture(NJS_TEXLIST *texlist);

void leader_select_wait(TASK *t);
void gauge_demo_end(TASK *t);
void gauge_demo_director(TASK *t);
int hud_load(void);
void logos_back_after_screen_as2(void);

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
NJS_TEXNAME g_8C359F04[4];
void *g_8C359FC4[4];                    /* the textures read */
char g_leader_select_over_as3;                        /* set when the movie is loaded */
signed char g_8C359FD6;                 /* the shake's step, -1 when none */
extern unsigned char game_mode;       /* the mode */

extern char D_009E95C8;
extern int D_01D11D40;
void pause_menu_open(void);

extern unsigned char D_0092F35A;       /* 1 and 3: one against one, no teams */

extern unsigned char g_options_display;

void leader_select_done(TASK *t);

void leader_select_wait(TASK *t)
{
    if (g_leader_select_over_as3) {
        object_set_function(leader_select_done, t);
    }
}

void ranking_free(void);

void gauge_demo_end(TASK *t)
{
    int unused;

    g_scene_ending = 255;
    mode_reset();
    ranking_free();
    logos_back_after_screen_as2();
    task_rewind(t);
}

#ifdef NON_MATCHING
/* 0x32D0A0, not matching yet */
/* loads the four textures and the movie; 1 when done */
int hud_load(void)
{
    int i;
    int h;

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
#endif

/* draws the life bar of a side's k-th member: green (yellow when it is not on the floor) up to
 * its life, red up to the life it can win back, black to the end; it blinks white when low */
extern int challenge_life_hidden(void);
void draw_life_bar(int side, int k)
{
    unsigned char a;
    int i;
    float life;
    unsigned int col;
    int m;
    float red;
    PVTX pv[12];
    float w;

    if (challenge_life_hidden()) {
        return;
    }
    m = teams[side].order[k];
    life = teams[side].team[m].life;
    red = teams[side].team[m].red;
    if (life < 0.0f) {
        life = 0.0f;
    }
    if (red < 0.0f) {
        red = 0.0f;
    }
    w = g_life_bar_places[side][k].x2 - g_life_bar_places[side][k].x0;
    pv[0].x = g_life_bar_places[side][k].x0;
    pv[1].x = g_life_bar_places[side][k].x1;
    if (side) {
        pv[0].x -= 1.0f;
        pv[1].x -= 1.0f;
    }
    pv[2].x = w * (life / 112.0f) + pv[0].x;
    pv[3].x = pv[2].x;
    pv[4].x = pv[2].x;
    pv[5].x = pv[2].x;
    pv[6].x = w * (red / 112.0f) + pv[0].x;
    pv[7].x = pv[6].x;
    pv[8].x = pv[6].x;
    pv[9].x = pv[6].x;
    pv[10].x = g_life_bar_places[side][k].x2;
    pv[11].x = g_life_bar_places[side][k].x3;
    pv[0].y = g_life_bar_places[side][k].y0;
    pv[1].y = g_life_bar_places[side][k].y1;
    if (g_options_display == 1) {
        pv[1].y += 1.0f;
    }
    for (i = 1; i <= 5; i++) {
        pv[i * 2].y = pv[0].y;
        (pv + 1)[i * 2].y = pv[1].y;
    }
    for (i = 0; i < 12; i++) {
        pv[i].z = g_life_bar_places[0][0].z;
    }
    a = g_life_bar_places[side][k].alpha;
    if (k == 0) {
        if (teams[side].team[m].guard <= 11 && (g_frame_count & 1)) {
            col = 0xFFFFFF;
        } else if (teams[side].team[m].guard <= 33.6000023f && (g_frame_count & 4)) {
            col = 0xFFFFFF;
        } else if (teams[side].on_floor == m) {
            col = 0x11FD43;
        } else if (D_0092F35A) {
            col = 0x11FD43;
        } else {
            col = 0xFCB212;
        }
    } else {
        if (teams[side].on_floor == m) {
            col = 0x11FD43;
        } else if (D_0092F35A) {
            col = 0x11FD43;
        } else {
            col = 0xFCB212;
        }
    }
    pv[0].col = pv[1].col = pv[2].col = pv[3].col = col | a << 24;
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
extern unsigned int D_00364D00[];
void draw_power_gauge(int side)
{
    PVTX pv[8];
    int i;
    float frac;
    float w;
    int n;

    w = g_gauge_places[side][0].x2 - g_gauge_places[side][0].x0;
    n = teams[side].gauge[0] / 112;
    frac = (float)(teams[side].gauge[0] % 112) / 112.0f;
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
    if (g_options_display == 1) {
        pv[1].y += 1.0f;
    }
    for (i = 1; i <= 3; i++) {
        pv[i * 2].y = pv[0].y;
        (pv + 1)[i * 2].y = pv[1].y;
    }
    for (i = 0; i < 8; i++) {
        pv[i].z = g_gauge_places[side][0].z;
    }
    pv[0].col = (D_00364D00 + 1)[n];
    pv[0].col |= g_gauge_places[side][0].alpha << 24;
    pv[1].col = pv[0].col;
    pv[2].col = pv[0].col;
    pv[3].col = pv[0].col;
    pv[4].col = D_00364D00[n];
    if (n) {
        pv[4].col |= g_gauge_places[side][0].alpha << 24;
    }
    pv[5].col = pv[4].col;
    pv[6].col = pv[5].col;
    pv[7].col = pv[6].col;
    draw_flat(pv, 8, 1);
}

/* draws a side's other gauge the same way; from two stocks up it blinks */
extern unsigned int D_00364D20[];
void draw_skill_gauge(int side)
{
    PVTX pv[8];
    int i;
    float frac;
    float w;
    int n;

    w = g_gauge_places[side][1].x2 - g_gauge_places[side][1].x0;
    n = teams[side].gauge[1] / 112;
    frac = (float)(teams[side].gauge[1] % 112) / 112.0f;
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
    if (g_options_display == 1) {
        pv[1].y += 1.0f;
    }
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
    pv[0].col = (D_00364D20 + 1)[n];
    pv[0].col |= g_gauge_places[side][1].alpha << 24;
    pv[1].col = pv[0].col;
    pv[2].col = pv[0].col;
    pv[3].col = pv[0].col;
    pv[4].col = D_00364D20[n];
    if (n) {
        pv[4].col |= g_gauge_places[side][1].alpha << 24;
    }
    pv[5].col = pv[4].col;
    pv[6].col = pv[5].col;
    pv[7].col = pv[6].col;
    draw_flat(pv, 8, 1);
}

/* draws the stun gauge of the member on the floor: red, blinking with white while it is low */
void draw_stun_gauge(int side)
{
    char i;
    PVTX pv[8];
    float w = g_stun_places[side].x2 - g_stun_places[side].x0;
    unsigned char m = teams[side].order[0];
    pv[1].x = (pv[0].x = g_stun_places[side].x0);
    pv[3].x = (pv[2].x = pv[0].x + (w * (teams[side].team[m].stun / 112.0f)));
    pv[4].x = pv[2].x;
    pv[5].x = pv[2].x;
    pv[6].x = g_stun_places[side].x2;
    pv[7].x = pv[6].x;
    pv[0].y = g_stun_places[side].y0;
    pv[1].y = g_stun_places[side].y1;
    if (g_options_display == 1) {
        pv[1].y += 1.0f;
    }
    for (i = 1; i < 4; i++) {
        pv[i * 2].y = pv[0].y;
        pv[1 + i * 2].y = pv[1].y;
    }

    for (i = 0; i < 8; i++) {
        pv[i].z = g_stun_places[side].z;
    }

    if (teams[side].team[m].stun >= 37) {
        g_stun_places[side].low = 0;
    }
    if (teams[side].team[m].stun < 29) {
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
    int side;                  /* 8 */
    char unk12[172];
    unsigned char step;         /* 184 */
    unsigned char clip;         /* 185: the clip playing */
} EXWORK;

/* a side's EX movie: the clip for the side and the team (one member or three), then its end;
 * when the side's flag 32 is set it cuts to the last clips */
void hud_ex_movie_task(TASK *t)
{
    EXWORK *w;
    int unused[3];

    w = t->work;
    if (teams[w->side].flags & 32) {
        w->step = 32;
    }
    switch (w->step) {
    case 0:
        if (w->side) {
            if (teams[w->side].members == 1) {
                w->clip = 56;
            } else {
                w->clip = 48;
            }
            clip_play(w->clip, 1, 2);
        } else {
            if (teams[w->side].members == 1) {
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
            if (teams[w->side].members == 1) {
                clip_play(57, 1, 2);
            } else {
                clip_play(49, 1, 2);
            }
        } else {
            if (teams[w->side].members == 1) {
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
    int stocks;                /* 12: the power gauge's stocks */
    int ostocks;               /* 16: the other gauge's */
} HUDWORK;

void gauge_clamp(int i, int j, unsigned char side);
void hud_gauge_clips_stop(int side);

/* the frames around a side's gauges: the frame comes in, the power gauge flashes when a stock
 * is won, and the other gauge's frame changes with its stocks; with debug switch 2 the gauges
 * fill by themselves, with 4 the other is kept full */
void hud_frames_task(TASK *t)
{
    int t1[2][2] = {{58, 59}, {66, 67}};
    int t2[2][2] = {{60, 63}, {68, 71}};
    int t3[2][2] = {{61, 64}, {69, 72}};
    int t4[2][5] = {{62, 65}, {70, 73}};
    int side;
    HUDWORK *w;
    int flags;
    int u36;
    int u32;
    int u28;
    int u24;
    int n1;
    int n0;
    int o1;
    int o0;
    int u4;
    int u0;

    side = 0;
    flags = 0;
    u36 = 0;
    w = t->work;
    side = w->side;
    if (teams[side].played_by == 1) {
        if (D_009BD9D8 & 2) {
            if ((teams[side].cnt[0] & 3) == 3) {
                teams[side].gauge[0]++;
            }
            teams[side].cnt[0]++;
        }
        if (D_009BD9D8 & 4) {
            teams[side].gauge[1] = 224;
        }
    }
    gauge_clamp(0, 0, side);
    gauge_clamp(1, 0, side);
    o0 = w->stocks;
    o1 = w->ostocks;
    n0 = teams[side].gauge[0] / 112;
    n1 = teams[side].gauge[1] / 112;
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
void hud_gauge_clips_stop(int side)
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

void draw_life_bar(int side, int k);
void draw_stun_gauge(int side);

/* draws a side's life bars, one for each member, and its stun gauge */
void hud_life_task(TASK *t)
{
    int *w;
    int side;

    w = t->work;
    side = *w & 1;
    draw_life_bar(side, 0);
    if (teams[side].members >= 2) {
        draw_life_bar(side, 1);
    }
    if (teams[side].members >= 3) {
        draw_life_bar(side, 2);
    }
    draw_stun_gauge(side);
}

void draw_power_gauge(int side);
void draw_skill_gauge(int side);

/* draws a side's power gauge, and the other when it is in play */
void hud_gauges_task(TASK *t)
{
    int side;
    int *w;

    side = 0;
    w = t->work;
    side = *w & 1;
    draw_power_gauge(side);
    if (g_round_flags & 4) {
        draw_skill_gauge(side);
    }
}

/* how hard a hit was, from its damage (negative): 0 to 3 */
int hit_hardness(short dmg)
{
    int r;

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
int hit_gauge_loss(unsigned int id, char lvl)
{
    char t1[2][5] = {{0, 2, 8, 16, 32}, {0, 3, 12, 24, 32}};
    char t2[3][2] = {{0, 0}, {-1, 1}, {-2, 0}};
    char k;
    int side;
    int mem;
    int n;
    int i;
    int r;

    k = lvl;
    side = (id & 12) >> 2;
    mem = (id & 48) >> 4;
    r = 0;
    if (lvl != 4) {
        n = teams[side].hits;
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
    if (teams[side].on_floor == mem) {
        r = t1[1][k];
    } else {
        r = t1[0][k];
    }
    return r;
}

void *member_fighter(int side, int m);
void draw_pieces(void *data, int count, short x, short y, float z);
void njSetTexture(void *tl);

/* the sprites a task collects in a frame, drawn at once by draw_pieces */
typedef struct {
    int count;
    void *ptr;
    char data[576];
} BATCH;
void batch_add_turned_quad(BATCH *batch, short n, short x, short y, float z, unsigned short u, unsigned short v, short w,
           short h, float sx, float sy, unsigned short a4, unsigned short a5, unsigned char a6,
           unsigned short tw, unsigned short th, int c0, int c1, int c2, int c3, short cx, short cy,
           short a76, short a80, short a84, short a88, int a92);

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
extern short g_8C27D392;                /* the balance between the sides, -90 to 90 */
extern unsigned char g_round_won_by;        /* where it goes when no one hits (2: by the players) */
extern unsigned char sides_in_play;        /* the players a human plays */
extern short g_round_timer[5];             /* the time: left, frames to the next second, frames a
                                         * second, the time before, frames gone */
extern unsigned short g_cpu_time;       /* the time shown */
extern unsigned int g_debug_bits[];

/* the timer: counts down the time (unless the board says it is infinite), plays its clips when
 * it changes, leans toward the side that hits, shakes with the hits, and blinks at ten seconds */
extern short g_round_balance;
extern signed char g_timer_shake;
extern unsigned char D_009BCEC0;
extern short D_00364CA0[][9];
extern unsigned char D_0092F35C;
extern char D_00364290[];
extern void clip_sprites_add(void *tex, void *v, int n, float x, float y, float z);
typedef struct { int count; void *ptr; } BAT190;
void hud_timer_task(TASK *t) {
 TIMEWORK *w; short x; char data[0x248]; int i; short y; short s; int d; int u36; short ww; int u48; int u12; int col; int u32; int j; BAT190 batch; short hh; HITGAUGE *f; int draw; short u54; char lvl; short tgt;
 u54 = 0;
    lvl = 0;
    col = 0x80FCB212;
    w = t->work;
    batch.count = 0;
    batch.ptr = data;
    if (!(g_round_flags & 0x10000)) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                f = member_fighter(i, j);
                if (f) {
                    d = f->w1260;
                    if (d != 0) {
                        if (i) {
                            g_round_balance = g_round_balance - d;
                        } else {
                            g_round_balance = g_round_balance + d;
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
                        D_009BCEC0 = lvl;
                    }
                }
            }
        }
    }
    if (g_timer_shake >= 0) {
        s = D_00364CA0[D_009BCEC0][g_timer_shake];
        g_timer_shake++;
    } else {
        s = 0;
    }
    if (s == 100) {
        g_timer_shake = -1;
        D_009BCEC0 = 0;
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
            if ((sides_in_play & 3) == 3) {
                tgt = 0;
            } else if ((sides_in_play & 3) == 1) {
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
    }
    w->angle = g_round_balance + s;
    g_round_timer[3] = g_round_timer[0];
    if (g_round_flags & 4) {
        if (!(g_round_flags & ~7)) {
            if (g_round_timer[1] >= 0) {
                g_round_timer[4]++;
                if (!(g_debug_bits[0] & 16)) {
                    g_round_timer[1]--;
                    if (g_round_timer[1] < 0) {
                        g_round_timer[1] = g_round_timer[2];
                        g_round_timer[0]--;
                    }
                    if (g_round_timer[0] < 0) {
                        g_round_flags |= 0x40000;
                        g_round_timer[0] = 0;
                    }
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
    if (g_timer_places[0].z == 0.0f) {
        draw = 0;
    }
    if (draw) {
        if (D_0092F35C == 1) {
            batch_add_turned_quad((BAT190 *)&batch, 1, x, y, 0.0f, 0, 0, 128, 64, 1.0f, 1.0f, 0, 0, 0, 128, 128, -1, -1, -1, -1, 64, 64, 0, 0, 0, (short)w->angle, 8192);
            batch_add_turned_quad((BAT190 *)&batch, 1, x, y + hh, 0.01f, 0, 64, 128, 64, 1.0f, 1.0f, 0, 0, 0, 128, 128, col, col, col, col, 64, 0, 0, 0, 0, (short)w->angle, 8192);
            batch_add_turned_quad((BAT190 *)&batch, 3, x, y + hh, 0.01f, 0, 64, 128, 64, 1.0f, 1.0f, 0, 0, 0, 128, 128, -1, -1, -1, -1, 64, 0, 0, 0, 0, (short)w->angle, 0);
        } else {
            batch_add_turned_quad((BAT190 *)&batch, 1, x, y, 0.0f, 0, 0, 128, 64, 1.0f, 1.0f, 0, 0, 0, 128, 128, -1, -1, -1, -1, 64, 64, 0, 0, 0, 0, 8192);
        }
    }
    w->w22 += 4;
    if (w->w22 >= 0) {
        w->w22 = 0;
    }
    clip_sprites_add(D_00364290, data, batch.count, 0.0f, 0.0f, g_timer_places[0].z);
}

extern unsigned short scene;       /* the stage being played */
void sign_79(void);
void stage_music(int a);
void task_end(TASK *t);

/* the round's opening clip; when it has played the round starts */
void round_opening_task(TASK *t)
{
    int unused[2];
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
        if (scene == 258) {
            sign_79();
        }
        g_round_flags |= 4;
        stage_music(0);
        task_end(t);
        if (game_mode == 8) {
            D_009E95C8 = 0;
            if (!D_01D11D40) {
                pause_menu_open();
            }
        }
        return;
    }
}

void sign_counter(int side);
void sign_side_75(int side);
void sign_side_76(int side);
void sign_side_3(int side);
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
    if (teams[w->side].hits >= 2) {
    }
    if (teams[w->side].flags & 32) {
        sign_counter(w->side);
    }
    if (teams[w->side].flags & 128) {
        sign_side_75(w->side);
    }
    if (teams[w->side].flags & 256) {
        sign_side_76(w->side);
    }
    if (teams[w->side].flags & 4) {
        sign_side_3(w->side);
    }
    if (teams[w->side].flags & 16) {
        sign_8(t);
    }
    if (teams[w->side].flags & 8) {
        sign_7(t);
    }
    if (teams[w->side].flags & 1) {
        sign_1(t);
    }
    if (teams[w->side].flags & 2) {
        sign_2(t);
    }
    if (teams[w->side].flags & 64) {
        sign_74(t);
    }
}

void sign_counter(int side)
{
    int unused;

    switch (side) {
    case 0:
        clip_play(5, 1, 2);
        break;
    case 1:
        clip_play(6, 1, 2);
        break;
    }
}

void sign_side_75(int side)
{
    int unused;

    switch (side) {
    case 0:
        clip_play(75, 1, 2);
        break;
    case 1:
        clip_play(77, 1, 2);
        break;
    }
}

void sign_side_76(int side)
{
    int unused;

    switch (side) {
    case 0:
        clip_play(76, 1, 2);
        break;
    case 1:
        clip_play(78, 1, 2);
        break;
    }
}

void sign_side_3(int side)
{
    int unused;

    if (side) {
        clip_play(4, 1, 2);
    } else {
        clip_play(3, 1, 2);
    }
}

void sign_7(TASK *t)
{
    int unused;

    clip_stop(8, 2);
    clip_play(7, 1, 2);
}

void sign_8(TASK *t)
{
    int unused;

    clip_stop(7, 2);
    clip_play(8, 1, 2);
}

void sign_1(TASK *t)
{
    int unused;

    clip_play(1, 1, 2);
}

void sign_2(TASK *t)
{
    int unused;

    if (g_round_flags & 0x10100) {
        return;
    }
    clip_play(2, 1, 2);
}

void sign_74(TASK *t)
{
    int unused;

    clip_play(74, 1, 2);
}

extern unsigned short g_stage_flags;
extern unsigned int g_attribute_colors_flags[];
void music_stop(void);
short team_life(unsigned char side);
int clip_is_playing(int i, int slot);
void clip_hide(int i, int on, int slot);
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
            switch (teams[0].won_how) {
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
            switch (teams[1].won_how) {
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
        g_stage_flags |= 32;
        teams[0].script_flags |= 2048;
        teams[1].script_flags |= 2048;
        g_attribute_colors_flags[0] |= 1;
        music_stop();
        break;
    case 16:
        clip_play(53, 1, 2);
        if (game_mode != 7) {
            clip_play(9, 1, 2);
        }
        w->power = 9;
        w->frame = 96;
        break;
    case 32:
        clip_play(53, 1, 2);
        if (game_mode != 7) {
            clip_play(11, 1, 2);
        }
        w->power = 11;
        w->frame = 96;
        break;
    case 48:
        clip_play(53, 1, 2);
        if (game_mode != 7) {
            clip_play(12, 1, 2);
        }
        w->power = 12;
        w->frame = 96;
        break;
    case 64:
        clip_play(53, 1, 2);
        if (game_mode != 7) {
            clip_play(13, 1, 2);
        }
        w->power = 13;
        w->frame = 96;
        break;
    case 80:
        clip_play(53, 1, 2);
        if (game_mode != 7) {
            clip_play(10, 1, 2);
        }
        w->power = 10;
        w->frame = 96;
        break;
    case 96:
        if (clip_is_over(w->power, 2)) {
            w->frame = 112;
            teams[0].script_flags |= 4096;
            teams[1].script_flags |= 4096;
            g_stage_flags &= 0xFFDF;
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
        if (game_mode == 7 || game_mode == 8) {
            w->frame = 96;
            break;
        }
        switch (g_round_won_by) {
        case 0:
            if (teams[0].played_by == 2 && game_mode != 13) {
                w->frame = 48;
            } else {
                w->frame = 17;
                if (!D_0092F35A) {
                    if (team_life(0) == 336) {
                        w->frame = 16;
                    }
                } else {
                    if (teams[0].team[teams[0].order[0]].life == 112) {
                        w->frame = 16;
                    }
                }
            }
            break;
        case 1:
            if (teams[1].played_by == 2 && game_mode != 13) {
                w->frame = 48;
            } else {
                w->frame = 33;
                if (!D_0092F35A) {
                    if (team_life(1) == 336) {
                        w->frame = 32;
                    }
                } else {
                    if (teams[1].team[teams[1].order[0]].life == 112) {
                        w->frame = 32;
                    }
                }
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

/* turns the clips 21 to 36 on while clip 7 or 8 plays, off otherwise */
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

void combo_moves_clear(int player);

#ifdef KOFXI_PORT
void training_sign(int side, int on);
#endif
/* the combo counter: the hits as they come, the combo's bonus when it ends, and its clips */
void combo_counter_task(TASK *t)
{
    HUDWORK *w;
    int side;
    int flags = 0;
    int i;
    PLAYER *p;
    int total;
    int per;
    struct {
        int base;              /* the bonus for a move of this kind */
        int more;              /* for each more of it */
        int add;
    } tbl[11] = {
        {300, 200, 0}, {600, 500, 0}, {0, 0, 0}, {1000, 600, 0}, {1000, 600, 0}, {2000, 800, 0},
        {4000, 800, 0}, {5000, 1000, 2}, {6000, 1500, 2}, {8000, 2000, 3}, {9000, 2500, 3},
    };

    w = t->work;
    side = w->side;
    p = &teams[side];
    if (teams[side].hits == 2 && teams[side].last == 1) {
        if (teams[side].hits > 99) {
            teams[side].hits = 99;
        }
        teams[side].shown = teams[side].hits;
        w->frame = 0;
    } else if (teams[side].hits >= 3 && teams[side].hits != teams[side].last) {
        if (teams[side].hits > 99) {
            teams[side].hits = 99;
        }
        teams[side].shown = teams[side].hits;
        if (w->frame != 0 && w->frame != 1) {
            w->frame = 16;
            flags = 1;
            if (teams[side].hits / 10 % 10 != teams[side].last / 10 % 10) {
                flags |= 2;
            }
        }
    } else if (teams[side].hits == 0 && teams[side].last >= 2) {
        teams[side].shown = teams[side].last;
        if (w->frame == 18) {
            w->frame = 32;
        }
    } else if (teams[side].hits == 0 && w->frame == 18) {
        w->frame = 32;
    }
    if (teams[side].hits == 0 && teams[side].last >= 0) {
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
        if (teams[side].shown >= 30) {
            if (side) {
                clip_play(29, 1, 2);
                w->power = 29;
            } else {
                clip_play(22, 1, 2);
                w->power = 22;
            }
        } else if (teams[side].shown >= 20) {
            if (side) {
                clip_play(28, 1, 2);
                w->power = 28;
            } else {
                clip_play(21, 1, 2);
                w->power = 21;
            }
        } else if (teams[side].shown >= 10) {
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
#ifdef KOFXI_PORT
    training_sign(side, w->frame <= 18);        /* HIT COMBO is there, and is not leaving yet */
#endif
    teams[side].last = teams[side].hits;
}

typedef struct {
    short u, v, w, h;
} SPRRECT;
extern SPRRECT g_font_cells[];            /* the font's characters (from 28) and the labels */
extern char g_fixed_font[];               /* the font's texture */
void draw_cell(SPRRECT *s, void *tex, float x, float y, int a, int b, float c, float d,
                int e, int f);
int sprintf(char *s, const char *fmt, ...);

/* a side's rounds won in a row, with two humans; its score and the rounds against the machine */
extern unsigned char g_player_side;
extern int D_009BDA10;
extern unsigned char sides_in_play_as2;
extern SPRRECT D_00364C70[];
extern char D_00364290[];
int challenge_life_hidden(void);
void menu_layer_wins_ask(void);
int mode_counts_wins(void);
/* a side's rounds won in a row, with two humans; its score and the rounds against the machine */
void hud_wins_score_task(TASK *t)
{
    char buf[32];
    PLAYER *p;
    int i;
    int side;
    int *w;
    int n;

    n = challenge_life_hidden();
    if (n) {
        return;
    }
    w = t->work;
    side = *w;
    p = &teams[side];
    if (g_round_flags & 4) {
        if (game_mode == 13) {
            menu_layer_wins_ask();
        } else {
            if (game_mode == 8) {
                return;
            }
            if (game_mode == 7 && side == g_player_side) {
                if (g_player_side == 0) {
                    if (D_0092F35A == 3) {
                        if (p->wins) {
                            draw_cell(&g_font_cells[12], g_fixed_font, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            sprintf(buf, "%02d", p->wins);
                            for (i = 0; i < 2; i++) {
                                draw_cell(&g_font_cells[buf[i] - 28], g_fixed_font, i * 14 + 120, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        } else {
                            draw_cell(&g_font_cells[11], g_fixed_font, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                        }
                    } else {
                        draw_cell(&g_font_cells[11], g_fixed_font, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                    }
                } else {
                    if (D_0092F35A == 3) {
                        if (p->wins) {
                            draw_cell(&g_font_cells[12], g_fixed_font, 496.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            sprintf(buf, "%02d", p->wins);
                            for (i = 0; i < 2; i++) {
                                draw_cell(&g_font_cells[buf[i] - 28], g_fixed_font, i * 14 + 552, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        } else {
                            draw_cell(&g_font_cells[11], g_fixed_font, 488.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                        }
                    } else {
                        draw_cell(&g_font_cells[11], g_fixed_font, 488.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                    }
                }
            } else if (p->played_by == 1) {
                if ((sides_in_play_as2 & 3) == 3) {
                    if (game_mode != 13) {
                        switch (side) {
                        case 0:
                            if (p->wins) {
                                if (mode_counts_wins()) {
                                    n = -1;
                                    draw_cell(&g_font_cells[13], g_fixed_font, 64.0f, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                } else {
                                    n = -1;
                                    draw_cell(&g_font_cells[12], g_fixed_font, 64.0f, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                }
                                sprintf(buf, "%02d", p->wins);
                                for (i = 0; i < 2; i++) {
                                    draw_cell(&g_font_cells[buf[i] - 28], g_fixed_font, i * 14 + 120, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                }
                            } else {
                                draw_cell(&g_font_cells[11], g_fixed_font, 64.0f, 11.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                            break;
                        case 1:
                            if (p->wins) {
                                if (mode_counts_wins()) {
                                    n = -1;
                                    draw_cell(&g_font_cells[13], g_fixed_font, 496.0f, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                } else {
                                    n = -1;
                                    draw_cell(&g_font_cells[12], g_fixed_font, 496.0f, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                }
                                sprintf(buf, "%02d", p->wins);
                                for (i = 0; i < 2; i++) {
                                    draw_cell(&g_font_cells[buf[i] - 28], g_fixed_font, i * 14 + 552, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                }
                            } else {
                                draw_cell(&g_font_cells[11], g_fixed_font, 488.0f, 11.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                            break;
                        }
                    }
                } else {
                    switch (side) {
                    case 0:
                        if (game_mode == 6 || game_mode == 14) {
                            draw_cell(&g_font_cells[12], g_fixed_font, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            sprintf(buf, "%03d", D_009BDA10);
                            for (i = 0; i < 3; i++) {
                                draw_cell(&g_font_cells[buf[i] - 28], g_fixed_font, i * 14 + 120, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        } else {
                            draw_cell(&g_font_cells[14], g_fixed_font, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            sprintf(buf, "%08d", p->score);
                            for (i = 0; i < 8; i++) {
                                draw_cell(&g_font_cells[buf[i] - 28], g_fixed_font, i * 14 + 112, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        }
                        break;
                    case 1:
                        if (game_mode == 6 || game_mode == 14) {
                            draw_cell(&g_font_cells[12], g_fixed_font, 496.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            sprintf(buf, "%03d", D_009BDA10);
                            for (i = 0; i < 3; i++) {
                                draw_cell(&g_font_cells[buf[i] - 28], g_fixed_font, i * 14 + 552, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        } else {
                            draw_cell(&g_font_cells[14], g_fixed_font, 420.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            sprintf(buf, "%08d", p->score);
                            for (i = 0; i < 8; i++) {
                                draw_cell(&g_font_cells[buf[i] - 28], g_fixed_font, i * 14 + 472, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
    if (D_0092F35A == 1 && g_timer_places[0].z > 1.0f) {
        if (side) {
            draw_cell(&D_00364C70[p->b44], D_00364290, 552.0f, 51.0f + g_timer_places[4].y, 0, 1, 15.5f, 512.0f, -1, 0);
        } else {
            draw_cell(&D_00364C70[p->b44], D_00364290, 62.0f, 51.0f + g_timer_places[4].y, 0, 1, 15.5f, 512.0f, -1, 0);
        }
    }
}

/* clip 79 */
void sign_79(void)
{
    clip_play(79, 1, 2);
}

extern NJS_TEXLIST g_8C12B598;
extern short g_8C12B5A0[8];
extern CLIPDEF g_8C12B5B0[162];
extern char *g_8C12BE8C[4];
extern char *g_8C12BE9C[1];
extern short g_8C12BEA0[5][9];
extern unsigned int g_8C12BEFC[7];
extern unsigned int g_8C12BF18[6];
