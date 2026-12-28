/* actcmd.c - commands of the fighters' action scripts: what each one does to a fighter, and
 * the tables that send a command to its handler for each character
 * @base 8C0BF2B8
 */
#include "kofxi.h"
#include <mathf.h>
#include <math.h>
#include <stdlib.h>
#include <stdarg.h>
#define njAbs(n) ((float)fabsf((float)(n)))

/* reading a script's arguments: they keep to 4-byte words, so a value is skipped over and then
 * read back from where it ended up */
#define SKIP(p, n) ((p) = ((long)((p) + (n)) & 3) ? (p) + 4 : (p) + (n))
#define BACK(p, n) (((long)((p) - (n)) & 3) ? (p) - 4 : (p) - (n))
#define GET16(p) (SKIP(p, 2), *(short *)BACK(p, 2))
#define GET8(p) (SKIP(p, 1), *BACK(p, 1))
#define GET8W(p) (SKIP(p, 2), *BACK(p, 2))     /* a byte kept in a 2-byte slot */

/* where a fighter is in its motion */
typedef struct {
    long l0;
    long l4;
    long l8;                    /* 8: flags */
    short w12;                  /* 12 */
    char unk14[8];
    unsigned char b22;          /* 22 */
    char unk23[2];
    unsigned char b25;          /* 25 */
    char unk26[2];
} MOTST;

/* a command a fighter keeps to send later */
typedef struct {
    short code;
    char unk2[2];
    long a;
    short b;
    short c;
} CMDQ;

/* a hit box of a fighter */
typedef struct {
    char unk0[5];
    unsigned char b5;           /* 5: flags */
    char unk6[4];
} HB10;

/* FTR begin */
typedef struct FTR {
    short x;                 /* 0 */
    short y;                 /* 2 */
    float z;                 /* 4 */
    unsigned char b8;        /* 8 */
    char unk9[1];
    short last_x;            /* 10 */
    char unk12[60];
    long frac_x;             /* 72 */
    long frac_y;             /* 76 */
    char unk80[60];
    unsigned char flips;     /* 140 */
    char unk141[15];
    char x156[4];            /* 156 */
    char unk160[60];
    unsigned long id;        /* 220 */
    char unk224[10];
    unsigned short chr;      /* 234 */
    unsigned short action;   /* 236 */
    char unk238[4];
    unsigned short queued_action; /* 242 */
    char unk244[3];
    unsigned char form;      /* 247 */
    char unk248[366];
    short w614;              /* 614 */
    MOTST mot;               /* 616 */
    char unk644[8];
    char x652[4];            /* 652 */
    char unk656[2];
    unsigned short w658;     /* 658 */
    char unk660[4];
    char b664;               /* 664 */
    char unk665[123];
    HB10 hb[4];              /* 788 */
    char unk828[340];
    unsigned long flags1;    /* 1168 */
    unsigned long flags2;    /* 1172 */
    unsigned long fl2[3];    /* 1176 */
    char unk1188[76];
    unsigned char round_flags; /* 1264 */
    char unk1265[5];
    short voice_timer;       /* 1270 */
    short voice;             /* 1272 */
    char unk1274[30];
    struct FTR * hit_by;     /* 1304 */
    char unk1308[128];
    unsigned char b1436;     /* 1436 */
    char unk1437[3];
    long l1440;              /* 1440 */
    long l1444;              /* 1444 */
    unsigned char b1448;     /* 1448 */
    char unk1449[3];
    CMDQ q1452[4];           /* 1452 */
    struct HOLD * hold;      /* 1500 */
    unsigned short end_flags; /* 1504 */
    char unk1506[6];
    unsigned char * script;  /* 1512 */
    short offset_x;          /* 1516 */
    short offset_y;          /* 1518 */
    char unk1520[8];
    char x1528[4];           /* 1528 */
    char unk1532[14];
    unsigned short w1546;    /* 1546 */
} FTR;
/* FTR end */

/* a task of the game's scheduler: its work area at 16 */
typedef struct TASK {
    char unk0[16];
    void *work;                 /* 16 */
} TASK;

/* who holds a fighter */
struct HOLD {
    char unk0[16];
    void *work;                 /* 16 */
    char unk20[8];
    TASK *task;                 /* 28 */
};

/* the flashes of the screen, one for each player */
typedef struct {
    unsigned char b0;
    char unk1[3];
    float f4;
    unsigned char b8;
    char unk9[3];
    long l12;                   /* 12 */
    long l16;                   /* 16 */
    struct TASK *task;          /* 20 */
    long l24;                   /* 24 */
    struct TASK *t28;           /* 28 */
    struct HOLD *hold;          /* 32 */
} FLASH;

extern TASK *g_team_member_tasks[][126];     /* in the player slots: each member's task */
extern unsigned char g_fade_flags;
extern float g_fade_level;
typedef unsigned char (*SCRFN)(unsigned char *p, FTR *o);
extern SCRFN g_effect_commands[];
typedef TASK *(*ACTFN)(unsigned char k, TASK *t, unsigned char *p);
extern ACTFN g_action_codes[];
extern ACTFN g_effect_codes[];
extern ACTFN *g_8C12EC94[];

void motion_hold_flags(FTR *o, TASK *t);
void motion_frame(FTR *o, TASK *t);
void movement_frame(FTR *o, MOTST *st, char fl);
void shake_frame(char *x);
void queued_effects_start(FTR *o);
void queued_sounds_play(FTR *o);
void draw_list_add(FTR *o);
void fighter_systems_frame(FTR *o);
void box_list_add(FTR *o);
void fighter_voice_frame(FTR *o);
void motion_set(long n, MOTST *st);
short motion_is_over(MOTST *st);
short motion_has_stepped(MOTST *st);
void njSetBackColor(unsigned long a, unsigned long b, unsigned long c);
void stage_hold(long on);
unsigned short rival_flags_of(unsigned long id);
void rival_flags_set(unsigned long id, unsigned short v);
unsigned short side_flags_of(unsigned long id);
void side_flags_set(unsigned long id, unsigned short v);
void task_end(TASK *t);
TASK *task_start(long func, const char *name, long prio, long size, TASK *parent);
void njPushMatrixEx(void);
void njPopMatrixEx(void);
void njTranslate(float *m, float x, float y, float z);
void njDrawPolygon3DExStart(long trans);
void njDrawPolygon3DExSetData(void *p, long n);
void njDrawPolygon3DExEnd(void);
TASK *effect_start(TASK *parent, unsigned long fl, void (*fn)(TASK *t), short a, short b, FTR *o);
void effect_script_frame(TASK *t);
int rand(void);
extern unsigned char g_8C12CA18[];
unsigned char other_side(long pl);
void pad_unlock(long a, long b);
struct FTR *side_fighter(long pl);
void partner_follow(struct FTR *o, struct FTR *h);
void pad_lock(long pl, long b);
extern short g_round_timer[5];
extern unsigned char g_8C27CBCC[][504];
/* the player slots, from the byte this file reads */
typedef struct {
    unsigned char b0;
    char unk1[503];
} PS504;
extern PS504 g_8C27CBAB[4];
TASK *effect_code_start(unsigned short code, TASK *t, ...);
long member_task_of(unsigned long id);
struct FTR *rival_of(unsigned long id);
extern unsigned char g_8C12CA64[];
extern unsigned char g_8C12CA66[];
extern unsigned char g_8C12CA68[];
extern unsigned char g_8C12CA6C[];
extern unsigned char g_setting_switches;
void effect_script_frame_plain(TASK *t);
struct FTR *fighter_of(unsigned long id);
void effect_end(TASK *t);
void bullet_end(TASK *t);
void effect_attach(TASK *n, short x, short y);
extern unsigned char g_8C12CA90[];
extern unsigned char g_8C12CA92[];
extern unsigned char g_8C12CA94[];
extern unsigned char g_8C12CA96[];
extern unsigned char g_8C12CA9A[];
extern unsigned char g_8C12CA9C[];
extern unsigned char g_8C12CA9E[];
extern unsigned char g_8C12CAA0[];
extern unsigned char g_8C12CAA2[];
extern unsigned char g_8C12CAA4[];
extern unsigned char g_8C12CAA6[];
extern unsigned char g_8C12CAA8[];
extern unsigned char g_8C12CAAF[];
extern unsigned char g_8C12CAB6[];
extern unsigned char g_8C12CAB9[];
extern unsigned char g_8C12CAC0[];
extern unsigned char g_8C12CAC3[];
extern unsigned char g_8C12CAC5[];
extern unsigned char g_8C12CACF[];
extern unsigned char g_8C12CAD1[];
extern unsigned char g_8C12CAD4[];
extern unsigned char g_8C12CAD9[];
extern unsigned char g_8C12CAE1[];
extern unsigned char g_8C12CC68[];
extern unsigned char g_8C12CC6A[];
extern unsigned char g_8C12CC6C[];
extern unsigned char g_8C12CC74[];
extern unsigned char g_8C12CC76[];
extern unsigned char g_8C12CC78[];
extern unsigned char g_8C12CC7A[];
extern unsigned char g_8C12CC7C[];
extern unsigned char g_8C12CC81[];
extern unsigned char g_8C12CC85[];
extern unsigned char g_8C12CC91[];
void palette_request(void *a, long b, long c);
extern unsigned char g_debug_stage_flags;
extern char g_8C27CAD6;
extern short g_shake_x;
extern short g_shake_y;
/* the members of the player slots */
typedef struct {
    char unk0[24];
    char b24;                   /* 24 */
    char unk25[7];
} MEMB;
typedef struct {
    MEMB m[3];
    char unk96[408];
} PSLOT;
extern PSLOT g_team_camera[4];
long rival_task_of(unsigned long id);
void stage_shake_start(long n);
void sound_play(long n, struct FTR *o);
typedef struct {
    short x0;
    short y0;
} CAMERA;
extern CAMERA g_camera;
extern char g_common_textures[];
extern unsigned char g_8C12CC6E[];
extern unsigned char g_8C12CC72[];
void *character_data(unsigned short ch);
void sprite_source_set(void *a, void *b, void *c);
float depth_next(unsigned long fl, unsigned char row);
extern short g_view_left;
extern short g_view_right;
extern short g_8C27CAC8;

/* the work of a task that changes a player's input flags */
typedef struct {
    unsigned long id;           /* 0: the player */
    char b4;                    /* 4: what to do */
} PADW;

/* the file's variables, in the order they have in RAM (8C35BD60-8C35BE7C) */
unsigned char g_followers_count;
FTR *g_followers[32];
char g_dark_counts[4];
unsigned char g_dark_screen_on;
FLASH g_dark_sides[4];

long to_fighter_place(FTR *o, short *x, short *y)
{
    if (!o) {
        return 0;
    }
    if (o->flips & 2) {
        *x = o->x + *x;
    } else {
        *x = o->x - *x;
    }
    if (o->flips & 1) {
        *y = o->y + *y;
    } else {
        *y = o->y - *y;
    }
    return 1;
}

void fighters_unfreeze(unsigned char mode)
{
    short u20;
    long i;
    long j;
    TASK *t;
    FTR *f;
    long u0;

    switch (mode) {
    case 1:
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                t = g_team_member_tasks[i][j];
                if (t) {
                    f = t->work;
                    f->fl2[0] &= ~256;
                }
            }
        }
        break;
    default:
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                t = g_team_member_tasks[i][j];
                if (t) {
                    f = t->work;
                    f->fl2[0] |= 256;
                }
            }
        }
        break;
    }
}

long effect_move_frame(unsigned char *p, FTR *o, TASK *t)
{
    motion_hold_flags(o, t);
    motion_frame(o, t);
    movement_frame(o, &o->mot, o->flips);
    shake_frame(&o->x1528[0]);
    queued_effects_start(o);
    queued_sounds_play(o);
    return 128;
}

long effect_draw_frame(unsigned char *p, FTR *o)
{
    draw_list_add(o);
    fighter_systems_frame(o);
    box_list_add(o);
    fighter_voice_frame(o);
    return 128;
}

long effect_cmd_frozen(unsigned char *p, FTR *o)
{
    if (o->mot.l8 & 0x49200) {
        return 128;
    }
    return 129;
}

long effect_cmd_motion(unsigned char *p, FTR *o)
{
    MOTST *m;

    m = &o->mot;
    motion_set(*p, m);
    return 2;
}

long effect_cmd_wait_motion(unsigned char *p, FTR *o)
{
    MOTST *m;
    long u0[2];

    if (o->mot.l8 & 0x49200) {
        return 128;
    }
    m = &o->mot;
    if (motion_is_over(m)) {
        return 1;
    }
    return 128;
}

long effect_cmd_wait_owner_hit(unsigned char *p, FTR *o)
{
    TASK *t;
    FTR *f;

    t = o->hold->task;
    f = t->work;
    if (f->fl2[0] & 32) {
        return 1;
    }
    return 128;
}

long effect_cmd_wait_owner_step(unsigned char *p, FTR *o)
{
    TASK *t;
    FTR *f;

    t = o->hold->task;
    f = t->work;
    if (motion_has_stepped(&f->mot)) {
        return 1;
    }
    return 128;
}

long effect_cmd_dark_off(unsigned char *p, FTR *o)
{
    long i;
    char ok;
    unsigned char c;

    ok = 1;
    c = *p;
    switch (c) {
    case 1:
        g_dark_counts[(o->id & 12) >> 2]--;
        break;
    default:
        g_dark_counts[(o->id & 12) >> 2] = 0;
        break;
    }
    if (g_dark_sides[(o->id & 12) >> 2].b8 != 0) {
        njSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
        g_dark_sides[(o->id & 12) >> 2].b8 = 0;
    }
    for (i = 0; i < 4; i++) {
        if (g_dark_counts[i] > 0) {
            ok = 0;
            break;
        }
    }
    if (ok) {
        njSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
        stage_hold(1);
        fighters_unfreeze(1);
        for (i = 0; i < 4; i++) {
            g_dark_counts[i] = 0;
            g_dark_sides[i].b0 = 0;
            g_dark_sides[i].f4 = 0.0f;
            g_dark_sides[i].b8 = 0;
        }
    }
    g_fade_flags = 0;
    for (i = 0; i < 4; i++) {
        if ((g_fade_flags |= g_dark_sides[i].b0) == 0) {
            g_fade_level = 0.0f;
        }
    }
    return 2;
}

void screen_flash(unsigned char mode)
{
    switch (mode) {
    case 2:
        njSetBackColor(0xFFFF0000, 0xFFFF0000, 0xFFFF0000);
        break;
    case 1:
        njSetBackColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
        break;
    default:
        njSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
        break;
    }
    stage_hold(0);
}

long effect_cmd_dark_on(unsigned char *p, FTR *o)
{
    unsigned char v;

    v = *p;
    g_dark_sides[(o->id & 12) >> 2].b8 = v;
    switch (v) {
    case 2:
        njSetBackColor(0xFFFF0000, 0xFFFF0000, 0xFFFF0000);
        break;
    case 1:
        njSetBackColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
        o->w614 = 4;
        break;
    default:
        g_dark_sides[(o->id & 12) >> 2].b8 = 0;
        njSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
        break;
    }
    stage_hold(0);
    fighters_unfreeze(0);
    g_dark_counts[(o->id & 12) >> 2]++;
    return 2;
}

void pause_sides_task(TASK *t)
{
    short v;
    PADW *w;

    w = t->work;
    switch (w->b4) {
    case 0:
        v = rival_flags_of(w->id);
        v |= 8;
        rival_flags_set(w->id, v);
        v = side_flags_of(w->id);
        v |= 4;
        side_flags_set(w->id, v);
        w->b4 = 4;
        break;
    case 1:
        v = rival_flags_of(w->id);
        v |= 16;
        rival_flags_set(w->id, v);
        v = side_flags_of(w->id);
        v &= 0xFFFB;
        side_flags_set(w->id, v);
        w->b4 = 4;
        break;
    case 2:
        v = rival_flags_of(w->id);
        v |= 128;
        rival_flags_set(w->id, v);
        v = side_flags_of(w->id);
        v |= 128;
        side_flags_set(w->id, v);
        w->b4 = 5;
        break;
    case 3:
        v = rival_flags_of(w->id);
        v |= 256;
        rival_flags_set(w->id, v);
        v = side_flags_of(w->id);
        v |= 256;
        side_flags_set(w->id, v);
        w->b4 = 5;
        break;
    case 4:
        v = rival_flags_of(w->id);
        v &= 0xFFE7;
        rival_flags_set(w->id, v);
        task_end(t);
        break;
    case 5:
        v = rival_flags_of(w->id);
        v &= 0xFE7F;
        rival_flags_set(w->id, v);
        task_end(t);
        break;
    default:
        task_end(t);
        break;
    }
}

void pause_sides(unsigned long id, char mode)
{
    short v;

    switch (mode) {
    case 0:
        v = rival_flags_of(id);
        v |= 8;
        rival_flags_set(id, v);
        v = side_flags_of(id);
        v |= 4;
        side_flags_set(id, v);
        break;
    case 1:
        v = rival_flags_of(id);
        v |= 16;
        rival_flags_set(id, v);
        v = side_flags_of(id);
        v &= 0xFFFB;
        side_flags_set(id, v);
        break;
    case 2:
        v = rival_flags_of(id);
        v |= 128;
        rival_flags_set(id, v);
        v = side_flags_of(id);
        v |= 128;
        side_flags_set(id, v);
        break;
    case 3:
        v = rival_flags_of(id);
        v |= 256;
        rival_flags_set(id, v);
        v = side_flags_of(id);
        v |= 256;
        side_flags_set(id, v);
        break;
    default:
        break;
    }
}

long effect_cmd_pause(unsigned char *p, FTR *o)
{
    long u8;
    char pl;
    char tm;
    long u0;

    pl = (o->id & 12) >> 2;
    tm = (o->id & 48) >> 4;
    pause_sides(o->id, *p);
    return 2;
}

long effect_cmd_resume(unsigned char *p, FTR *o)
{
    long u8;
    char pl;
    char tm;
    long u0;

    pl = (o->id & 12) >> 2;
    tm = (o->id & 48) >> 4;
    pause_sides(o->id, *p);
    return 2;
}

long effect_cmd_count_set(unsigned char *p, FTR *o)
{
    o->w614 = *p;
    return 2;
}

long effect_cmd_wait_dark(unsigned char *p, FTR *o)
{
    unsigned char c;

    c = *p;
    switch (c) {
    case 0:
        break;
    case 1:
        if (o->mot.l8 & 0x49200) {
            return 128;
        }
        if (g_dark_counts[(o->id & 12) >> 2] == 0) {
            return 2;
        }
        break;
    case 2:
        if (o->mot.l8 & 0x49200) {
            return 128;
        }
        break;
    default:
        break;
    }
    if (o->w614) {
        o->w614--;
        if (o->w614 <= 0) {
            return 2;
        }
    } else {
        o->w614 = 180;
    }
    return 128;
}

long effect_cmd_count_down(unsigned char *p, FTR *o)
{
    long u0[3];

    o->w614--;
    if (o->w614 < 0) {
        return 1;
    }
    return 128;
}

long effect_cmd_owner_changed(unsigned char *p, FTR *o)
{
    unsigned char c;
    TASK *t;
    TASK *n;
    FTR *w;
    FTR *h;

    t = o->hold->task;
    h = t->work;
    if (o->hold != g_dark_sides[(h->id & 12) >> 2].hold) {
        o->end_flags |= 0x8000;
        return 1;
    } else if (o->form != h->w658 - 1) {
        g_dark_sides[(h->id & 12) >> 2].hold = 0;
        return 1;
    } else if (o->mot.l8 & 0x49200) {
        return 128;
    }
    o->w614--;
    if (o->w614 == 0) {
        n = effect_start(0, 0, effect_script_frame, 0, 0, 0);
        if (n) {
            w = n->work;
            c = o->mot.w12;
            motion_set(c, &w->mot);
            w->id = h->id & 63;
            w->id |= 0x10000;
            w->script = g_8C12CA18;
            w->b664 = o->b664;
            w->x = h->x + (unsigned char)(rand() * 0.00244140625f) - 40;
            w->y = h->y - (unsigned char)(rand() * 0.0018310546875f) - 40;
            w->queued_action = 0xFFFF;
            w->end_flags = 0;
            o->w614 = (short)(rand() * 0.00048828125f) + 1;
        }
    }
    return 128;
}

long effect_cmd_count_or(unsigned char *p, FTR *o)
{
    float *f;
    unsigned char v;
    unsigned char c;
    TASK *t;
    FTR *h;

    c = p[1];
    switch (c) {
    case 1:
        t = o->hold->task;
        h = t->work;
        if (h->fl2[0] & 32) {
            return 3;
        }
        break;
    default:
        break;
    }
    if (o->w614) {
        if (o->mot.l8 & 0x49200) {
            return 128;
        }
        o->w614--;
        if ((unsigned short)o->w614 <= 0) {
            return 3;
        }
    }
    v = *p;
    f = &g_dark_sides[(o->id & 12) >> 2].f4;
    if (v) {
        *f += v / 100.0f;
        if (!(*f < 1.0f)) {
            *f = 1.0f;
            if (g_fade_level < *f) {
                g_fade_level = *f;
            }
            return 3;
        }
    }
    if (g_fade_level < *f) {
        g_fade_level = *f;
    }
    return 128;
}

long effect_cmd_owner_bits(unsigned char *p, FTR *o)
{
    long i;
    unsigned short w;
    long u12;
    TASK *t;
    FTR *h;
    FTR *x;

    t = o->hold->task;
    h = t->work;
    w = p[1] << 8;
    w |= p[0];
    if (w & 4096) {
        pad_unlock(other_side((h->id & 12) >> 2), 6);
    }
    for (i = 0; i < 16; i++) {
        if (w & (1 << i)) {
            switch (i) {
            case 0:
                if (motion_is_over(&o->mot)) {
                    return 3;
                }
                break;
            case 1:
                if (motion_is_over(&o->mot)) {
                    g_dark_sides[(h->id & 12) >> 2].l24 = 0;
                    return 3;
                }
                break;
            case 2:
                if (h->mot.l8 & 16) {
                    return 3;
                }
                break;
            case 3:
                if (!(o->mot.l8 & 16) && (h->mot.l8 & 32)) {
                    return 3;
                }
                break;
            case 4:
                if (h->fl2[0] & 32) {
                    return 3;
                }
                break;
            case 5:
                x = side_fighter((h->id & 12) >> 2);
                if (x->flags2 & 1) {
                    return 3;
                }
                break;
            case 6:
                if (h->mot.b25 & 128) {
                    return 3;
                }
                break;
            case 7:
                if (!g_round_timer[0]) {
                    return 3;
                }
                if (h->round_flags & 128) {
                    return 3;
                }
                break;
            case 8:
                if (!(o->mot.l8 & 0x49200)) {
                    o->w614--;
                    if ((unsigned short)o->w614 <= 0) {
                        o->mot.l8 &= ~0x4000;
                        return 3;
                    }
                }
                break;
            case 9:
                partner_follow(o, h);
                break;
            case 10:
                x = o->hit_by;
                partner_follow(o, x);
                if (x->action == 87) {
                    o->mot.l8 |= 4;
                } else {
                    o->mot.l8 &= ~4;
                }
                if ((x->round_flags & 128) && (w & 128)) {
                    return 3;
                }
                break;
            case 11:
                o->x = g_camera.x0 + o->offset_x;
                o->y = g_camera.y0 + o->offset_y;
                break;
            case 12:
                x = o->hit_by;
                if (g_8C27CBCC[(x->id & 12) >> 2][0] == (x->id & 48) >> 4) {
                    pad_lock((x->id & 12) >> 2, 6);
                }
                break;
            }
        }
    }
    return 128;
}

long effect_cmd_center(unsigned char *p, FTR *o)
{
    TASK *t;
    FTR *f;
    short d;
    long i;
    long j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            t = g_team_member_tasks[i][j];
            if (t) {
                f = t->work;
                f->x -= g_8C27CAC8;
                f->last_x = f->x;
            }
        }
    }
    if (njAbs(o->offset_x) >= 8.0f) {
        d = o->offset_x / njAbs(o->offset_x) * 8.0f;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                t = g_team_member_tasks[i][j];
                if (t) {
                    f = t->work;
                    f->x -= d;
                    f->last_x = f->x;
                }
            }
        }
        g_view_left = -400;
        g_view_right = 400;
        o->offset_x -= d;
    } else {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                t = g_team_member_tasks[i][j];
                if (t) {
                    f = t->work;
                    f->x -= o->offset_x;
                    f->last_x = f->x;
                }
            }
        }
        g_8C27CAC8 = 0;
        g_view_left = -400;
        g_view_right = 400;
        o->offset_x = 0;
        return 1;
    }
    return 128;
}

long effect_cmd_fall_top(unsigned char *p, FTR *o)
{
    TASK *t;
    FTR *h;
    TASK *n;
    FTR *w;

    t = o->hold->task;
    h = t->work;
    o->mot.l8 &= ~1024;
    if ((h->fl2[0] & 32) || (unsigned short)o->w614-- == 0) {
        return 1;
    }
    if (o->y < g_camera.y0 - 256) {
        n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
        if (n) {
            w = n->work;
            w->chr = 49;
            sprite_source_set(w->x156, g_common_textures, character_data(49));
            motion_set(o->mot.w12, &w->mot);
            w->id = h->id & 63;
            w->id |= 0x10000;
            w->script = g_8C12CC6E;
            w->flips = h->flips;
            if (w->flips & 2) {
                w->x = o->x - 336;
            } else {
                w->x = o->x + 336;
            }
            w->y = o->y + 1024;
            w->frac_x = o->frac_x;
            w->frac_y = o->frac_y;
            w->queued_action = 0xFFFF;
            w->end_flags = 0;
            w->b8 = 10;
            w->z = depth_next(w->id, w->b8);
            w->mot.l8 |= 1024;
            w->w614 = o->w614 + 1;
        }
        return 1;
    }
    return 128;
}

long effect_cmd_fall_bottom(unsigned char *p, FTR *o)
{
    TASK *t;
    FTR *h;
    TASK *n;
    FTR *w;

    t = o->hold->task;
    h = t->work;
    o->mot.l8 &= ~1024;
    if (!(h->flags1 & 8192) || (unsigned short)o->w614-- == 0) {
        stage_hold(1);
        return 1;
    }
    if (o->y > g_camera.y0 + 736) {
        n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
        if (n) {
            w = n->work;
            w->chr = 49;
            sprite_source_set(w->x156, g_common_textures, character_data(49));
            motion_set(o->mot.w12, &w->mot);
            w->id = h->id & 63;
            w->id |= 0x10000;
            w->script = g_8C12CC72;
            w->flips = h->flips;
            w->x = o->x;
            w->y = o->y - 1024;
            w->frac_x = o->frac_x;
            w->frac_y = o->frac_y;
            w->queued_action = 0xFFFF;
            w->end_flags = 0;
            w->b8 = 10;
            w->z = depth_next(w->id, w->b8);
            w->mot.l8 |= 1024;
            w->w614 = o->w614 + 1;
        }
        return 1;
    }
    return 128;
}

long effect_code_none(char a, long b, long c)
{
    return 0;
}

TASK *action_code_0(char mode, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *o2;
    FTR *w;
    short x0;
    short y0;
    unsigned char b15;
    unsigned char b14;
    unsigned char b13;
    long i;
    char pl;
    long x;

    f = 0;
    o2 = 0;
    if (t) {
        f = t->work;
        o2 = rival_of(f->id);
        pl = (f->id & 12) >> 2;
        f->l1440 = -1;
        if (f->b1436 & 1) {
            for (i = 0; i < f->b1448; i++) {
                effect_code_start(f->q1452[i].code, (void *)f->q1452[i].a, f->q1452[i].b, f->q1452[i].c);
            }
        }
        effect_code_start(261, (void *)member_task_of(f->id), 0);
    }
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        x0 = GET16(p);
        y0 = GET16(p);
        b15 = GET8(p);
        b13 = GET8(p);
        b14 = GET8(p);
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        switch (g_8C27CBAB[(f->id & 12) >> 2].b0 % 4) {
        case 1:
            break;
        case 2:
            w->flips ^= 2;
            w->flips ^= 1;
            break;
        case 3:
            w->flips ^= 1;
            break;
        case 0:
            w->flips ^= 2;
            break;
        default:
            break;
        }
        switch (b14) {
        case 1:
        case 2:
        case 3:
            if ((b15 & 3) == 3) {
                motion_set(2, &w->mot);
            } else {
                motion_set((b15 & 3), &w->mot);
            }
            x = 269;
            g_dark_sides[(f->id & 12) >> 2].l16 = 274;
            effect_code_start(262, t, (unsigned short)x >> 16, (unsigned short)x);
            break;
        case 4:
            motion_set(8, &w->mot);
            x = 270;
            g_dark_sides[(f->id & 12) >> 2].l16 = 271;
            effect_code_start(262, t, (unsigned short)x >> 16, (unsigned short)x);
            break;
        default:
            switch (b13) {
            case 1:
            if ((b15 & 3) == 3) {
                motion_set(6, &w->mot);
            } else {
                motion_set((b15 & 3) + 4, &w->mot);
            }
            effect_code_start(259, t, x0, y0, b15);
            switch (b15 % 4) {
            case 0:
                x = 266;
                break;
            case 1:
                x = 267;
                break;
            case 2:
                x = 267;
                break;
            case 3:
                x = 267;
                break;
            }
            g_dark_sides[(f->id & 12) >> 2].l16 = 271;
            effect_code_start(262, t, (unsigned short)x >> 16, (unsigned short)x);
            break;
            case 3:
            if ((b15 & 3) == 3) {
                motion_set(2, &w->mot);
            } else {
                motion_set((b15 & 3), &w->mot);
            }
            switch (b15 % 4) {
            case 0:
                x = 300;
                break;
            case 1:
                x = 301;
                break;
            case 2:
                x = 301;
                break;
            case 3:
                x = 301;
                break;
            }
            g_dark_sides[(f->id & 12) >> 2].l16 = 271;
            effect_code_start(262, t, (unsigned short)x >> 16, (unsigned short)x);
            break;
            case 0:
            case 2:
            case 4:
            if ((b15 & 3) == 3) {
                motion_set(2, &w->mot);
            } else {
                motion_set((b15 & 3), &w->mot);
            }
            switch (b15) {
            case 0:
                x = 257;
                break;
            case 1:
                x = 259;
                break;
            case 2:
                x = 259;
                break;
            case 3:
                x = 265;
                break;
            case 4:
                x = 261;
                break;
            case 5:
                x = 263;
                break;
            case 6:
                x = 263;
                break;
            case 7:
                x = 265;
                break;
            default:
                x = 257;
                break;
            }
            g_dark_sides[(f->id & 12) >> 2].l16 = 271;
            effect_code_start(262, t, (unsigned short)x >> 16, (unsigned short)x);
            break;
            }
            break;
        }
        w->x = x0;
        w->y = y0;
        w->id = f->id & 63;
        w->id |= 0x40000;
        w->script = g_8C12CA64;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    return n;
}

TASK *action_code_1(char mode, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    FTR *h;
    short x0;
    short y0;
    unsigned char b3;
    unsigned char b2;

    f = t->work;
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        x0 = GET16(p);
        y0 = GET16(p);
        b3 = GET8(p);
        b2 = GET8(p);
        switch (b2) {
        case 1:
            motion_set(72, &w->mot);
            sound_play(309, 0);
            if (g_dark_sides[(f->id & 12) >> 2].task) {
                h = g_dark_sides[(f->id & 12) >> 2].task->work;
                if (h->w1546 & 256) {
                    if ((h->w1546 & 255) == 1) {
                        h->end_flags |= 0x8000;
                    }
                }
                g_dark_sides[(f->id & 12) >> 2].task = 0;
            }
            break;
        default:
            if ((b3 & 3) == 3) {
                motion_set(17, &w->mot);
            } else {
                motion_set((b3 & 3) + 15, &w->mot);
            }
            if (f->chr == 28) {
                sound_play(769, f);
            } else {
                switch (b3) {
                case 0:
                    sound_play(286, 0);
                    break;
                case 1:
                    sound_play(286, 0);
                    break;
                case 2:
                    sound_play(287, 0);
                    break;
                case 3:
                    sound_play(287, 0);
                    break;
                case 4:
                    sound_play(286, 0);
                    break;
                case 5:
                    sound_play(286, 0);
                    break;
                case 6:
                    sound_play(287, 0);
                    break;
                case 7:
                    sound_play(287, 0);
                    break;
                }
            }
        }
        w->x = x0;
        w->y = y0;
        w->id = f->id & 63;
        w->id |= 0x40000;
        w->script = g_8C12CA66;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    g_dark_sides[(f->id & 12) >> 2].task = n;
    return n;
}

TASK *action_code_2(char mode, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    FTR *h;
    unsigned char c;

    f = t->work;
    c = GET8(p);
    if (c > 4) {
        return 0;
    }
    if (c == 3) {
        return 0;
    }
    n = effect_start(t, 0, effect_script_frame_plain, 0, 0, 0);
    if (n) {
        if (g_dark_sides[(f->id & 12) >> 2].hold) {
            h = g_dark_sides[(f->id & 12) >> 2].hold->work;
            if (h->w1546 & 256) {
                if ((h->w1546 & 255) == 2) {
                    h->end_flags |= 0x8000;
                }
            }
            g_dark_sides[(f->id & 12) >> 2].hold = 0;
        }
        w = n->work;
        w->w614 = (short)(rand() * 0.0001220703125f) + 1;
        w->form = c;
        switch (c) {
        case 1:
            w->mot.w12 = 41;
            break;
        case 2:
            w->b664 += 3;
            w->mot.w12 = 41;
            break;
        case 3:
        case 4:
        default:
            w->mot.w12 = 44;
            break;
        }
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = g_8C12CA68;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    g_dark_sides[(f->id & 12) >> 2].hold = (struct HOLD *)n;
    return n;
}

TASK *action_code_3(char mode, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    unsigned char b3;

    if (g_setting_switches & 1) {
        f = t->work;
        x0 = GET16(p);
        y0 = GET16(p);
        b3 = GET8(p);
        n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
        if (n) {
            w = n->work;
            switch (b3 & 3) {
            case 0:
            case 1:
            case 2:
                v = (b3 & 3) + 26;
                break;
            default:
                v = 26;
                break;
            }
            motion_set(v, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x40000;
        w->script = g_8C12CA6C;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
            w->x = x0;
            w->y = y0;
            w->queued_action = 0xFFFF;
            w->end_flags = 0;
        }
        return n;
    }
    return 0;
}

long action_code_4(char mode, TASK *t, unsigned char *p)
{
    FTR *f;
    short hi;
    short lo;
    long v;

    f = t->work;
    hi = GET16(p);
    lo = GET16(p);
    v = (hi << 16) + lo;
    f->l1440 = v;
    return 0;
}

void action_code_5_task(TASK *t)
{
    FTR *o;
    FTR *f;

    f = t->work;
    o = fighter_of(f->id);
    if (o->mot.l8 & 16) {
        o->b1436 &= ~24;
        effect_end(t);
    }
}

TASK *action_code_5(char mode, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;

    f = t->work;
    if (!(f->b1436 & 16)) {
        n = effect_start(t, 0, action_code_5_task, 0, 0, 0);
        if (n) {
            w = n->work;
            w->id = f->id & 63;
            w->id |= 0x10000;
            f->b1436 |= 24;
        }
        return n;
    }
    return 0;
}

void action_code_6_task(TASK *t)
{
    FTR *o;
    FTR *f;

    f = t->work;
    o = rival_of(f->id);
    if (o->round_flags & 128) {
        sound_play(g_dark_sides[(f->id & 12) >> 2].l16, o);
        switch ((unsigned char)g_dark_sides[(f->id & 12) >> 2].l16) {
        case 15:
            sound_play(272, o);
            break;
        case 18:
            sound_play(275, o);
            break;
        }
    } else if (f->l1440 == -1) {
        sound_play(g_dark_sides[(f->id & 12) >> 2].l12, o);
    } else {
        sound_play(f->l1440, fighter_of(f->id));
    }
    effect_end(t);
}

TASK *action_code_6(char mode, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;
    short hi;
    short lo;
    long v;

    f = t->work;
    hi = GET16(p);
    lo = GET16(p);
    v = (hi << 16) + lo;
    n = effect_start(t, 0, action_code_6_task, 0, 0, 0);
    if (n) {
        w = n->work;
        w->id = f->id & 63;
        w->id |= 0x10000;
        g_dark_sides[(w->id & 12) >> 2].l12 = v;
        w->l1440 = f->l1440;
    }
    return n;
}

long action_code_7_sound(char mode, TASK *t, unsigned char *p)
{
    FTR *f;
    short hi;
    short lo;
    long v;

    f = t->work;
    hi = GET16(p);
    lo = GET16(p);
    v = (hi << 16) + lo;
    sound_play(v, f);
    return 0;
}

TASK *effect_code_00(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *o2;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;
    short sel;
    long x;

    f = t->work;
    o2 = rival_of(f->id);
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        sel = (f->mot.b22 & 112) >> 4;
        switch (sel) {
        case 0:
            motion_set(k % 3, &w->mot);
            if (k == 3) {
                motion_set(2, &w->mot);
            } else {
                motion_set(k % 3, &w->mot);
            }
            break;
        case 1:
            motion_set(k % 3, &w->mot);
            if (k == 3) {
                motion_set(6, &w->mot);
            } else {
                motion_set(k % 3 + 4, &w->mot);
            }
            break;
        case 2:
            motion_set(k % 3, &w->mot);
            if (k == 3) {
                motion_set(2, &w->mot);
            } else {
                motion_set(k % 3, &w->mot);
            }
            break;
        case 3:
            motion_set(k % 3, &w->mot);
            if (k == 3) {
                motion_set(2, &w->mot);
            } else {
                motion_set(k % 3, &w->mot);
            }
            break;
        }
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = g_8C12CA90;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        w->x = x0;
        w->y = y0;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        if (!(f->b1436 & 4)) {
            f->l1440 = -1;
            switch (k) {
            case 3:
            case 9:
                switch (sel) {
                case 0:
                case 2:
                case 3:
                    x = 257;
                    g_dark_sides[(f->id & 12) >> 2].l16 = 271;
                    effect_code_start(262, t, (unsigned short)x >> 16, (unsigned short)x);
                    break;
                case 1:
                    x = 266;
                    g_dark_sides[(f->id & 12) >> 2].l16 = 271;
                    effect_code_start(262, t, (unsigned short)x >> 16, (unsigned short)x);
                    break;
                }
                break;
            case 4:
            case 10:
                switch (sel) {
                case 0:
                case 2:
                case 3:
                    x = 259;
                    g_dark_sides[(f->id & 12) >> 2].l16 = 271;
                    effect_code_start(262, t, (unsigned short)x >> 16, (unsigned short)x);
                    break;
                case 1:
                    x = 267;
                    g_dark_sides[(f->id & 12) >> 2].l16 = 271;
                    effect_code_start(262, t, (unsigned short)x >> 16, (unsigned short)x);
                    break;
                }
                break;
            case 5:
            case 11:
                switch (sel) {
                case 0:
                case 2:
                case 3:
                    x = 265;
                    g_dark_sides[(f->id & 12) >> 2].l16 = 271;
                    effect_code_start(262, t, (unsigned short)x >> 16, (unsigned short)x);
                    break;
                case 1:
                    x = 267;
                    g_dark_sides[(f->id & 12) >> 2].l16 = 271;
                    effect_code_start(262, t, (unsigned short)x >> 16, (unsigned short)x);
                    break;
                }
                break;
            default:
                break;
            }
        }
        if (k > 5) {
            effect_code_start(50, t, 0, 0);
        }
    }
    effect_attach(n, sx, sy);
    return n;
}

TASK *effect_code_12(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        motion_set(10, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = g_8C12CA92;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        w->x = x0;
        w->y = y0;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

long effect_code_13_boxes(unsigned char k, TASK *t, unsigned char *p)
{
    long i;
    FTR *f;

    if (t) {
        f = t->work;
        for (i = 0; i < 4; i++) {
            f->hb[i].b5 |= 8;
        }
    }
    return 0;
}

long effect_code_88_boxes(unsigned char k, TASK *t, unsigned char *p)
{
    long i;
    FTR *f;

    if (t) {
        f = t->work;
        for (i = 0; i < 4; i++) {
            f->hb[i].b5 |= 16;
        }
        g_dark_sides[other_side((f->id & 12) >> 2)].task = 0;
    }
    return 0;
}

TASK *effect_code_14(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        motion_set(k + 0xFFFE, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = g_8C12CA94;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        if (!(f->b1436 & 4)) {
            sound_play((k + 11) | 256, 0);
        }
        w->x = x0;
        w->y = y0;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

TASK *effect_code_16(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        motion_set((k - 16) % 3 + 15, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = g_8C12CA96;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        if (!(f->b1436 & 4)) {
            switch (k) {
            case 19:
                sound_play(286, 0);
                break;
            case 20:
                sound_play(287, 0);
                break;
            case 21:
                sound_play(287, 0);
                break;
            default:
                break;
            }
        }
        w->x = x0;
        w->y = y0;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

long effect_code_22_shake(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;

    f = t->work;
    stage_shake_start(k - 22);
    if (!(f->b1436 & 4)) {
    }
    return 0;
}

TASK *effect_code_25(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        v = k + 250;
        motion_set(v, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = g_8C12CA9A;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        w->x = x0;
        w->y = y0;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

TASK *effect_code_27(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    TASK *n2;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    n2 = 0;
    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = g_8C12CA9C;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        switch (k) {
        case 28:
            if (!(f->b1436 & 4)) {
                sound_play(1288, f);
            }
        case 27:
            v = 22;
            break;
        case 30:
            if (!(f->b1436 & 4)) {
                sound_play(1288, f);
            }
        case 29:
            v = 23;
            break;
        }
    }
    motion_set(v, &w->mot);
    w->x = x0;
    w->y = y0;
    w->b8 = 10;
    w->z = depth_next(w->id, w->b8);
    w->queued_action = 0xFFFF;
    w->end_flags = 0;
    if (k >= 29) {
        n2 = effect_start(t, 0, effect_script_frame, 0, 0, 0);
        if (n2) {
            w = n2->work;
            v = 24;
            motion_set(v, &w->mot);
            w->id = f->id & 63;
            w->id |= 0x10000;
            w->script = g_8C12CA9C;
            w->flips &= ~2;
            w->flips |= f->flips & 2;
            w->x = x0;
            w->y = y0;
            w->b8 = 9;
            w->z = depth_next(w->id, w->b8);
            w->queued_action = 0xFFFF;
            w->end_flags = 0;
        } else {
            effect_end(n);
            n = 0;
        }
    }
    effect_attach(n, sx, sy);
    effect_attach(n2, sx, sy);
    return n;
}

TASK *effect_code_31(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    if (g_setting_switches & 1) {
        f = t->work;
        x0 = GET16(p);
        y0 = GET16(p);
        sx = x0;
        sy = y0;
        if (!to_fighter_place(f, &x0, &y0)) {
            return 0;
        }
        n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
        if (n) {
            w = n->work;
            switch (k) {
            case 31:
            case 32:
            case 33:
                v = k + 251;
                break;
            case 34:
            case 35:
            case 36:
                v = k + 248;
                break;
            case 37:
            case 38:
                v = k + 4;
            }
            motion_set(v, &w->mot);
            w->id = f->id & 63;
            w->id |= 0x10000;
            w->script = g_8C12CA9E;
            w->flips &= ~2;
            w->flips |= f->flips & 2;
            w->x = x0;
            w->y = y0;
            w->queued_action = 0xFFFF;
            w->end_flags = 0;
        }
        effect_attach(n, sx, sy);
        return n;
    }
    return 0;
}

TASK *effect_code_39(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        v = k + 249;
        motion_set(v, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = g_8C12CAA0;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        w->x = x0;
        w->y = y0;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

TASK *effect_code_41(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        switch (k) {
        case 41:
        case 42:
        case 43:
            v = k + 250;
            break;
        case 78:
        case 79:
        case 80:
            w->b664 += 3;
            v = k + 213;
            break;
        case 81:
            w->b664 += 3;
        default:
            v = 39;
            break;
        }
        motion_set(v, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = g_8C12CAA2;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        if (!(f->b1436 & 4)) {
            sound_play(276, 0);
        }
        w->x = x0;
        w->y = y0;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

TASK *effect_code_45(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        if (k < 82) {
            v = k + 252;
        } else {
            w->b664 += 3;
            v = k + 215;
        }
        motion_set(v, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = g_8C12CAA4;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        w->x = x0;
        w->y = y0;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

TASK *effect_code_49(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        v = k + 253;
        motion_set(v, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = g_8C12CAA6;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        w->x = x0;
        w->y = y0;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

TASK *effect_code_50(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;

    if (g_setting_switches & 2) {
        f = t->work;
        n = effect_start(t, 0, effect_script_frame_plain, 0, 0, 0);
        if (n) {
            w = n->work;
            w->id = f->id & 63;
            w->id |= 0x10000;
            w->script = g_8C12CAA8;
            w->queued_action = 0xFFFF;
            w->end_flags = 0;
            screen_flash(1);
            w->w614 = 4;
        }
        return n;
    }
    return 0;
}

TASK *effect_code_51(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short c;

    f = t->work;
    c = GET16(p);
    c /= 2;
    n = effect_start(t, 0, effect_script_frame_plain, 0, 0, 0);
    if (n) {
        w = n->work;
        w->id = f->id & 63;
        w->id |= 0x10000;
        switch (k) {
        case 51:
            w->script = g_8C12CAAF;
            screen_flash(0);
            break;
        case 52:
            w->script = g_8C12CAB6;
            break;
        case 53:
            w->script = g_8C12CAB9;
            break;
        case 54:
            f = t->work;
            w->script = g_8C12CAB9;
            effect_code_start(53, (void *)rival_task_of(f->id), c, 0);
            break;
        case 55:
            w->script = g_8C12CAC0;
            break;
        default:
            w->script = g_8C12CAB6;
            break;
        }
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->w614 = c;
    }
    return n;
}

TASK *effect_code_56(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    long u12;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        motion_set((k + 0xFFC8) * 2 + 63, &w->mot);
        w->script = g_8C12CAC3;
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->x = x0;
        w->y = y0;
        w->b8 = 9;
        w->z = depth_next(w->id, w->b8);
    } else {
        return 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

TASK *effect_code_58(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n1;
    TASK *n2;
    FTR *f;
    long u16;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;
    long u0;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    n1 = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n1) {
        w = n1->work;
        if (k == 74) {
            motion_set(67, &w->mot);
        } else {
            w->chr = 49;
            sprite_source_set(w->x156, g_common_textures, character_data(49));
            motion_set((k + 0xFFC6) * 3, &w->mot);
        }
        w->script = g_8C12CAC5;
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->x = x0;
        w->y = y0;
        w->b8 = 10;
        w->z = depth_next(w->id, w->b8);
    } else {
        return 0;
    }
    n2 = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n2) {
        w = n2->work;
        if (k == 74) {
            motion_set(68, &w->mot);
        } else {
            w->chr = 49;
            sprite_source_set(w->x156, g_common_textures, character_data(49));
            motion_set((k + 0xFFC6) * 3 + 1, &w->mot);
        }
        w->script = g_8C12CAC5;
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->x = x0;
        w->y = y0;
        w->b8 = 9;
        w->z = depth_next(w->id, w->b8);
        screen_flash(0);
    } else {
        effect_end(n1);
        return 0;
    }
    if (!(f->b1436 & 4)) {
        sound_play((k - 23) | 256, 0);
    }
    effect_attach(n1, sx, sy);
    effect_attach(n2, sx, sy);
    return n1;
}

TASK *effect_code_60(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        v = k + 250;
        motion_set(v, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        switch (k) {
        case 60:
            w->script = g_8C12CACF;
            break;
        default:
            w->script = g_8C12CAD1;
            break;
        }
        w->x = x0;
        w->y = 672;
        w->b8 = 10;
        w->z = depth_next(w->id, w->b8);
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    return n;
}

TASK *effect_code_63(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    if (!f) {
        return 0;
    }
    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        v = k + 252;
        if (f->id & 512) {
            v += 2;
        } else if ((f->id & 12) >> 2) {
            v += 1;
        }
        motion_set(v, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = g_8C12CAD4;
        w->x = x0;
        w->y = y0;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

void effect_nothing(unsigned char k, TASK *t, unsigned char *p)
{
}

long effect_code_64_count(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;

    f = t->work;
    g_8C27CBAB[(f->id & 12) >> 2].b0++;
    return 0;
}

TASK *effect_code_65(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;

    f = t->work;
    n = effect_start(t, 0, effect_script_frame_plain, 0, 0, 0);
    if (n) {
        w = n->work;
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = g_8C12CAD9;
        switch (k - 65) {
        case 0:
            w->w614 = GET16(p);
            break;
        default:
            w->w614 = 600;
            break;
        }
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    return n;
}

void effect_code_67_none(unsigned char k, TASK *t, unsigned char *p)
{
}

TASK *effect_code_75(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned char v;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    if (!f) {
        return 0;
    }
    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        v = (k + 181) * 2 + 70;
        motion_set(v, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = g_8C12CAE1;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        w->x = x0;
        w->y = y0;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

long effect_code_85_boxes(unsigned char k, TASK *t, unsigned char *p)
{
    long i;
    FTR *f;

    if (t) {
        f = t->work;
        for (i = 0; i < 4; i++) {
            f->hb[i].b5 |= 128;
        }
    }
    return 0;
}

TASK *effect_code_86_rival_color(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *a;
    FTR *b;
    short u6;
    short x;
    short y;

    a = t->work;
    if (!a) {
        return 0;
    }
    b = t->work;
    a = rival_of(b->id);
    x = GET16(p);
    y = GET16(p);
    palette_request(a->x652, 1, y + 2);
    effect_code_start(258, (void *)member_task_of(a->id), y);
    return n;
}

long effect_code_87_rival_voice(unsigned char k, TASK *t, unsigned char *p)
{
    long u12;
    FTR *a;
    FTR *b;
    short v;

    a = t->work;
    if (!a) {
        return 0;
    }
    b = t->work;
    a = rival_of(b->id);
    v = GET16(p);
    v = v + 1;
    b->voice = v;
    b->voice_timer = 8;
    return 0;
}

long effect_code_68_debug_camera(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;

    f = t->work;
    g_debug_stage_flags = GET8W(p);
    g_debug_stage_flags >>= 1;
    g_debug_stage_flags &= 3;
    if (f->flips & 2) {
        g_debug_stage_flags = 4 - g_debug_stage_flags;
        g_debug_stage_flags &= 3;
    }
    g_8C27CAD6 = GET8W(p);
    g_8C27CAD6 /= 2;
    g_8C27CAD6 &= 3;
    g_team_camera[(f->id & 12) >> 2].m[(f->id & 48) >> 4].b24 = 5;
    effect_code_start(51, t, 60, 0);
    return 0;
}

long effect_code_89_center(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    short v;

    f = t->work;
    v = GET16(p) / 2;
    switch (v) {
    case 0:
        g_shake_x = -f->x + 768;
        break;
    case 1:
        if (f->flips & 2) {
            g_shake_x = -f->x + 1504;
        } else {
            g_shake_x = -f->x + 32;
        }
        break;
    case 2:
        if (f->flips & 2) {
            g_shake_x = -f->x + 32;
        } else {
            g_shake_x = -f->x + 1504;
        }
        break;
    }
    g_shake_y = 0;
    return 0;
}

TASK *effect_code_224_of_1(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if ((n = effect_start(t, 0, effect_script_frame, x0, y0, f)) != 0) {
        w = n->work;
        motion_set(240, &w->mot);
        w->id = f->id & 63;
        w->id |= 4096;
        w->script = g_8C12CC68;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 9;
        w->z = depth_next(w->id, w->b8);
    } else {
        return 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

TASK *effect_code_224_of_12(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if ((n = effect_start(t, 0, effect_script_frame, x0, y0, f)) != 0) {
        w = n->work;
        motion_set(257, &w->mot);
        w->id = f->id & 63;
        w->id |= 4096;
        w->script = g_8C12CC6A;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 9;
        w->z = depth_next(w->id, w->b8);
    } else {
        return 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

TASK *effect_code_225_of_12(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if ((n = effect_start(t, 0, effect_script_frame, x0, y0, f)) != 0) {
        w = n->work;
        motion_set(256, &w->mot);
        w->id = f->id & 63;
        w->id |= 4096;
        w->script = g_8C12CC6C;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 9;
        w->z = depth_next(w->id, w->b8);
    } else {
        return 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

TASK *effect_code_224_of_14(unsigned char k, TASK *t, unsigned char *p)
{
    long i;
    long j;
    TASK *n[4];
    FTR *f;
    FTR *w;
    short x;
    short y;

    f = t->work;
    x = g_camera.x0 + 320;
    y = g_camera.y0 + 230;
    for (i = 0; i < 4; i++) {
        n[i] = effect_start(t, 0, effect_script_frame, 0, 0, 0);
        if (n[i]) {
            w = n[i]->work;
            w->chr = 49;
            sprite_source_set(w->x156, g_common_textures, character_data(49));
            motion_set(k + 6, &w->mot);
            w->id = f->id & 63;
            w->id |= 0x10000;
            w->script = g_8C12CC6E;
            w->flips = f->flips;
            w->x = x;
            w->y = y;
            w->queued_action = 0xFFFF;
            w->end_flags = 0;
            w->b8 = 10;
            w->z = depth_next(w->id, w->b8);
            screen_flash(0);
            w->w614 = 60;
        } else {
            for (j = i; j > 0; j--) {
                effect_end(n[j]);
            }
            return 0;
        }
        if (w->flips & 2) {
            x -= 84;
        } else {
            x += 84;
        }
        y += 256;
    }
    return n[0];
}

TASK *effect_code_226_of_14(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    TASK *n2;
    FTR *f;
    FTR *w;
    short x;
    short y;

    f = t->work;
    x = g_camera.x0 + 320;
    y = g_camera.y0 + 230;
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        w->chr = 49;
        sprite_source_set(w->x156, g_common_textures, character_data(49));
        motion_set(k + 8, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = g_8C12CC72;
        w->flips = f->flips;
        w->x = x;
        w->y = y;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 10;
        w->z = depth_next(w->id, w->b8);
        w->w614 = 300;
    } else {
        return 0;
    }
    n2 = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n2) {
        w = n2->work;
        w->chr = 49;
        sprite_source_set(w->x156, g_common_textures, character_data(49));
        motion_set(k + 8, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = g_8C12CC72;
        w->flips = f->flips;
        w->x = x;
        w->y = y - 512;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 10;
        w->z = depth_next(w->id, w->b8);
        w->w614 = 300;
    } else {
        effect_end(n);
        return 0;
    }
    return n;
}

TASK *effect_code_228_of_14(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    n = effect_start(t, 0, effect_script_frame, x0, y0, 0);
    if (n) {
        w = n->work;
        w->chr = 49;
        sprite_source_set(w->x156, g_common_textures, character_data(49));
        motion_set(k + 4, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = g_8C12CC74;
        w->flips = f->flips;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 10;
        w->z = depth_next(w->id, w->b8);
    } else {
        return 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

TASK *effect_code_230_of_14(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    n = effect_start(t, 0, effect_script_frame, x0, y0, 0);
    if (n) {
        w = n->work;
        w->chr = 49;
        sprite_source_set(w->x156, g_common_textures, character_data(49));
        motion_set(k + 6, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = g_8C12CC76;
        w->flips = f->flips;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 10;
        w->z = depth_next(w->id, w->b8);
    } else {
        return 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

TASK *effect_code_224_of_20(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if ((n = effect_start(t, 0, effect_script_frame, x0, y0, f)) != 0) {
        w = n->work;
        motion_set(k + 146, &w->mot);
        w->id = f->id & 63;
        w->id |= 4096;
        w->script = g_8C12CC78;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 9;
        w->z = depth_next(w->id, w->b8);
    } else {
        return 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

TASK *effect_code_224_of_21(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if ((n = effect_start(t, 0, effect_script_frame, x0, y0, f)) != 0) {
        w = n->work;
        motion_set(208, &w->mot);
        w->id = f->id & 63;
        w->id |= 4096;
        w->script = g_8C12CC7A;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 9;
        w->z = depth_next(w->id, w->b8);
    } else {
        return 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

TASK *effect_code_224_of_24(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    short m;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    if ((n = effect_start(t, 0, effect_script_frame, sx, sy, f)) != 0) {
        w = n->work;
        m = k + 202;
        motion_set(m, &w->mot);
        w->id = f->id & 63;
        w->id |= 4096;
        switch (k) {
        case 1:
            w->script = g_8C12CC81;
            break;
        case 0:
        case 2:
        default:
            w->script = g_8C12CC7C;
            break;
        }
        w->x = x0;
        w->y = y0;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

TASK *effect_code_224_of_28(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x;
    short y;

    f = t->work;
    x = g_camera.x0 + 320;
    y = g_camera.y0 + 424;
    n = effect_start(t, 0, effect_script_frame, 0, 0, f);
    if (n) {
        w = n->work;
        motion_set(170, &w->mot);
        w->id = f->id & 63;
        w->id |= 4096;
        w->script = g_8C12CC85;
        w->x = x;
        w->y = y;
        if (w->flips & 2) {
            w->offset_x = 310;
        } else {
            w->offset_x = 330;
        }
        w->offset_y = 424;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 10;
        w->z = depth_next(w->id, w->b8);
    }
    g_dark_sides[(f->id & 12) >> 2].t28 = n;
    return n;
}

long effect_code_225_of_28(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *h;

    f = t->work;
    if (g_dark_sides[(f->id & 12) >> 2].t28) {
        h = g_dark_sides[(f->id & 12) >> 2].t28->work;
        h->end_flags |= 0x8000;
        stage_hold(1);
        g_dark_counts[(f->id & 12) >> 2] = 0;
        g_dark_sides[(f->id & 12) >> 2].b0 = 0;
        g_dark_sides[(f->id & 12) >> 2].f4 = 0.0f;
        g_dark_sides[(f->id & 12) >> 2].t28 = 0;
    }
    return 0;
}

TASK *effect_code_224_of_38(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    f->form = 0;
    x0 = GET16(p);
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    if ((n = effect_start(t, 0, effect_script_frame, x0, y0, f)) != 0) {
        w = n->work;
        motion_set(205, &w->mot);
        w->id = f->id & 63;
        w->id |= 4096;
        w->script = g_8C12CC91;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 9;
        w->z = depth_next(w->id, w->b8);
    } else {
        return 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

void stage_effects_clear(void)
{
    long i;

    g_fade_flags = 0;
    g_fade_level = 0.0f;
    g_followers_count = 0;
    for (i = 0; i < 32; i++) {
        g_followers[i] = 0;
    }
    g_dark_screen_on = 0;
    for (i = 0; i < 4; i++) {
        g_dark_counts[i] = 0;
        g_dark_sides[i].b0 = 0;
        g_dark_sides[i].f4 = 0.0f;
        g_dark_sides[i].b8 = 0;
        g_dark_sides[i].task = 0;
        g_dark_sides[i].l24 = 0;
        g_dark_sides[i].t28 = 0;
        g_dark_sides[i].hold = 0;
    }
}

void stage_effects_reset(void)
{
    long i;

    g_fade_flags = 0;
    g_fade_level = 0.0f;
    g_followers_count = 0;
    for (i = 0; i < 32; i++) {
        g_followers[i] = 0;
    }
    g_dark_screen_on = 0;
    for (i = 0; i < 4; i++) {
        g_dark_counts[i] = 0;
        g_dark_sides[i].b0 = 0;
        g_dark_sides[i].f4 = 0.0f;
        g_dark_sides[i].b8 = 0;
        g_dark_sides[i].task = 0;
        g_dark_sides[i].l24 = 0;
        g_dark_sides[i].t28 = 0;
        g_dark_sides[i].hold = 0;
    }
}

void fighter_codes_clear(FTR *f);

void fighter_codes_reset(FTR *f)
{
    long u;

    fighter_codes_clear(f);
}

void fighter_codes_clear(FTR *f)
{
    long i;

    f->b1436 &= 24;
    f->b1448 = 0;
    for (i = 0; i < 4; i++) {
        f->q1452[i].code = 255;
    }
    f->l1440 = -1;
    f->b1436 &= ~2;
    f->l1444 = 0;
}

void effect_script_frame(TASK *t)
{
    unsigned char *p;
    FTR *w;
    unsigned char r;
    unsigned short c;

    w = t->work;
    p = w->script;
    effect_move_frame(p, w, t);
    while (1) {
        c = *p;
        if (c == 255 || (w->end_flags & 0x8000)) {
            if (w->id & 0x73000) {
                effect_end(t);
            } else {
                bullet_end(t);
            }
            return;
        }
        r = g_effect_commands[c](p + 1, w);
        p += r & ~128;
        if (r & 128) {
            break;
        }
    }
    effect_draw_frame(p, w);
    w->script = p;
    return;
}

void effect_script_frame_plain(TASK *t)
{
    unsigned char *p;
    FTR *w;
    unsigned char r;
    unsigned short c;

    w = t->work;
    p = w->script;
    motion_hold_flags(w, t);
    while (1) {
        c = *p;
        if (c == 255) {
            if (w->id & 0x73000) {
                effect_end(t);
            } else {
                bullet_end(t);
            }
            return;
        }
        r = g_effect_commands[c](p + 1, w);
        p += r & ~128;
        if (r & 128) {
            break;
        }
    }
    w->script = p;
    return;
}

void effect_code_keep(short code, TASK *t, short b, short c)
{
    unsigned char pl;
    unsigned char i;
    FTR *w;

    if (t) {
        w = t->work;
        if (w->b1448 < 3) {
            pl = (w->id & 12) >> 2;
            i = w->b1448;
            w->b1436 |= 1;
            w->q1452[i].code = code;
            w->q1452[i].a = (long)t;
            w->q1452[i].b = b;
            w->q1452[i].c = c;
            w->b1448++;
        }
    }
}

void effect_attach(TASK *n, short x, short y)
{
    FTR *w;

    if (n) {
        w = n->work;
        if (g_followers_count < 32) {
            g_followers[g_followers_count] = w;
            g_followers_count++;
        }
        w->offset_x = x;
        w->offset_y = y;
    }
}

TASK *effect_code_start(unsigned short code, TASK *t, ...)
{
    long u;                     /* never used; the ROM's frame has it */
    TASK *r;
    FTR *f;
    FTR *w;
    unsigned short k;
    unsigned short hi;
    unsigned short j;
    va_list ap;
    short a;
    short b;

    r = 0;
    j = k = (unsigned char)code;
    hi = code & 0xFF00;
    va_start(ap, t);
    if (hi & 0x1000) {
        a = va_arg(ap, short);
        b = va_arg(ap, short);
        code &= 0xEFFF;
        effect_code_keep(code, t, a, b);
    } else {
        switch (hi & 256) {
        case 256:
            r = g_action_codes[k](k, t, (unsigned char *)ap);
            break;
        default:
            f = t->work;
            if (k < 224) {
                if (hi & 2048) {
                    f->b1436 |= 4;
                }
                if (k < 96) {
                    r = g_effect_codes[k](k, t, (unsigned char *)ap);
                }
                f->b1436 &= ~4;
            } else {
                k -= 224;
                r = g_8C12EC94[f->chr][k](k, t, (unsigned char *)ap);
            }
            break;
        }
    }
    if (r) {
        w = r->work;
        w->w1546 = code;
    }
    return r;
}

/* four floats, the last one also read as a long */
typedef struct {
    float x;
    float y;
    float z;
    long w;
} V4;

V4 vec4(float x, float y, float z, long w)
{
    V4 v;

    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

void polygon_sides(unsigned char k, unsigned char *o, V4 *v)
{
    long i;
    unsigned char flip;

    flip = 0;
    switch (k) {
    case 0:
        flip = 1;
    case 1:
        if (v[0].y < v[3].y) {
            if (v[1].y < v[2].y) {
                o[0] = 1;
                o[1] = 1;
            } else {
                o[0] = 1;
                o[2] = 1;
            }
        } else {
            if (v[1].y < v[2].y) {
                o[3] = 1;
                o[1] = 1;
            } else {
                o[3] = 1;
                o[2] = 1;
            }
        }
        break;
    case 2:
        flip = 1;
    case 3:
        if (v[0].x < v[3].x) {
            if (v[1].x < v[2].x) {
                o[0] = 1;
                o[1] = 1;
            } else {
                o[0] = 1;
                o[2] = 1;
            }
        } else {
            if (v[1].x < v[2].x) {
                o[3] = 1;
                o[1] = 1;
            } else {
                o[3] = 1;
                o[2] = 1;
            }
        }
        break;
    }
    if (flip) {
        for (i = 0; i < 4; i++) {
            if (o[i]) {
                o[i] = 0;
            } else {
                o[i] = 1;
            }
        }
    }
}

unsigned char polygon_fade(V4 *v, char a, unsigned char k, long bits)
{
    long j;
    long i;
    unsigned char b[4];
    unsigned short s[4];
    unsigned char o[4] = {0, 0, 0, 0};
    unsigned char res;

    res = 0;
    for (i = 0; i < 4; i++) {
        b[i] = bits >> (i * 8);
    }
    polygon_sides(k, o, v);
    for (j = 0; j < 4; j++) {
        if (o[j]) {
            for (i = 0; i < 4; i++) {
                s[i] = (unsigned char)((unsigned long)v[j].w >> (i * 8));
            }
            if (a > 0) {
                for (i = 0; i < 4; i++) {
                    s[i] += b[i];
                    if (s[i] & 0xFF00) {
                        s[i] = 255;
                        res = 1;
                    }
                }
            } else {
                for (i = 0; i < 4; i++) {
                    s[i] -= b[i];
                    if (s[i] & 0xFF00) {
                        s[i] = 0;
                        res = 1;
                    }
                }
            }
            v[j].w = 0;
            for (i = 0; i < 4; i++) {
                v[j].w += s[i] << (i * 8);
            }
        }
    }
    return res;
}

void polygon_order(V4 *d, V4 *s, unsigned char k)
{
    long i;
    long n0 = 0;
    long n1 = 0;
    unsigned char o[4] = {0, 0, 0, 0};
    float fa[2];
    float fb[2];
    long u;                     /* never used; the ROM's frame has it */

    switch (k) {
    case 1:
        polygon_sides(1, o, s);
        for (i = 0; i < 4; i++) {
            if (o[i]) {
                fb[n1] = s[i].y;
                n1++;
            } else {
                fa[n0] = s[i].y;
                n0++;
            }
        }
        n0 = 0;
        n1 = 0;
        break;
    case 0:
    default:
        break;
    }
    for (i = 0; i < 4; i++) {
        switch (o[i]) {
        case 1:
            d[i].x = s[i].x;
            d[i].y = fa[n0] + fa[n0] - fb[n0];
            n0++;
            d[i].z = s[i].z;
            d[i].w = s[i].w;
            break;
        case 0:
        default:
            d[i].x = s[i].x;
            d[i].y = s[i].y;
            d[i].z = s[i].z;
            d[i].w = s[i].w;
            break;
        }
    }
}

/* the back of the tool screen: a quad that slides and fades */
typedef struct {
    V4 v[4];
    char c64;
    char unk65[3];
    float f68;
    unsigned char b72;
    char c73;
    char c74;
} TBACK;

void dark_band_start(float f, char dir);

void dark_band_task(TASK *t)
{
    long i;
    TBACK *w;
    unsigned char r;

    if (g_dark_screen_on) {
        w = t->work;
        for (i = 0; i < 4; i++) {
            if (w->b72) {
                w->v[i].x -= w->c64;
            } else {
                w->v[i].x += w->c64;
            }
        }
        if (w->b72) {
            r = polygon_fade(w->v, w->c74, 3, 0x20000000);
        } else {
            r = polygon_fade(w->v, w->c74, 2, 0x20000000);
        }
        if (r) {
            w->c74 *= -1;
        }
        njPushMatrixEx();
        njTranslate(0, (g_view_right + g_view_left) / 2, 0.0f, 0.0f);
        njDrawPolygon3DExStart(1);
        njDrawPolygon3DExSetData(w->v, 4);
        njDrawPolygon3DExEnd();
        njPopMatrixEx();
        if (w->c73-- < 0) {
            task_end(t);
        }
        if (w->c73 == 5) {
            dark_band_start(w->f68, w->b72);
        }
    } else {
        g_dark_screen_on = 0;
        task_end(t);
    }
}

void dark_band_start(float f, char dir)
{
    TASK *n;
    TBACK *w;

    n = task_start((long)dark_band_task, "TOOL_BACK", 57, 76, 0);
    if (n) {
        w = n->work;
        w->f68 = f;
        w->c64 = 40;
        w->c73 = 800 / w->c64;
        w->c74 = -1;
        w->b72 = dir;
        switch (dir) {
        case 0:
            w->v[0] = vec4(-(w->c64 * w->c73 / 2) - 256, f + -544.0f, 2.9000001f, 255);
            w->v[1] = vec4(-(w->c64 * w->c73 / 2), f + -544.0f, 2.9000001f, 0x800000FF);
            w->v[2] = vec4(-(w->c64 * w->c73 / 2) - 384, f + -536.0f, 2.9000001f, 255);
            w->v[3] = vec4(-(w->c64 * w->c73 / 2) - 128, f + -536.0f, 2.9000001f, 0x800000FF);
            break;
        case 1:
            w->v[0] = vec4(w->c64 * w->c73 / 2 + 256, f + -544.0f, 2.9000001f, 255);
            w->v[1] = vec4(w->c64 * w->c73 / 2, f + -544.0f, 2.9000001f, 0x800000FF);
            w->v[2] = vec4(w->c64 * w->c73 / 2 + 384, f + -536.0f, 2.9000001f, 255);
            w->v[3] = vec4(w->c64 * w->c73 / 2 + 128, f + -536.0f, 2.9000001f, 0x800000FF);
            break;
        }
    }
}

void dark_screen_task(TASK *t)
{
    V4 a[4];
    V4 b[4];
    float tab[7] = {69.0f, 133.0f, 197.0f, 260.0f, 325.0f, 389.0f, 453.0f};
    long u2;                    /* never used either */
    TBACK *w;
    unsigned char r;
    long u;                     /* never used; the ROM's frame has it */

    if (g_dark_screen_on) {
        w = t->work;
        r = polygon_fade(w->v, w->c64, 1, 16);
        r = polygon_fade(w->v, -w->c64, 0, 16);
        if (r) {
            w->c64 *= -1;
        }
        polygon_order(a, w->v, 0);
        polygon_order(b, w->v, 1);
        njPushMatrixEx();
        njTranslate(0, (g_view_right + g_view_left) / 2, 0.0f, 0.0f);
        njDrawPolygon3DExStart(0);
        njDrawPolygon3DExSetData(a, 4);
        njDrawPolygon3DExSetData(b, 4);
        njDrawPolygon3DExEnd();
        njPopMatrixEx();
        if (w->c73-- < 0) {
            w->c73 = 4;
            switch (w->c74) {
            case 0:
                w->c74++;
                dark_band_start(tab[3], w->b72);
                break;
            case 1:
                w->c74++;
                dark_band_start(tab[2], w->b72);
                dark_band_start(tab[4], w->b72);
                break;
            case 2:
                w->c74++;
                dark_band_start(tab[1], w->b72);
                dark_band_start(tab[5], w->b72);
                break;
            case 3:
                w->c74++;
                dark_band_start(tab[0], w->b72);
                dark_band_start(tab[6], w->b72);
                break;
            default:
                break;
            }
        }
    } else {
        g_dark_screen_on = 0;
        task_end(t);
    }
}

void dark_screen_start(FTR *f)
{
    TASK *n;
    TBACK *w;

    if (g_dark_screen_on == 0) {
        n = task_start((long)dark_screen_task, "TOOL_BACK", 57, 76, 0);
        if (n) {
            effect_code_start(51, (void *)member_task_of(f->id), 0, 0);
            g_dark_counts[(f->id & 12) >> 2] += 4;
            g_dark_screen_on = 1;
            w = n->work;
            w->v[0] = vec4(-400.0f, -564.0f, 3.0f, 0xFF000000);
            w->v[1] = vec4(400.0f, -564.0f, 3.0f, 0xFF000000);
            w->v[2] = vec4(-400.0f, -264.0f, 3.0f, 0xFF0000FF);
            w->v[3] = vec4(400.0f, -264.0f, 3.0f, 0xFF0000FF);
            w->c64 = 1;
            w->c73 = 4;
            w->c74 = 0;
            if (f->flips & 2) {
                w->b72 = 1;
            } else {
                w->b72 = 0;
            }
        }
    }
}

void dark_screen_end(FTR *f)
{
    g_dark_counts[(f->id & 12) >> 2] = 0;
    g_dark_sides[(f->id & 12) >> 2].b0 = 0;
    g_dark_sides[(f->id & 12) >> 2].f4 = 0.0f;
    g_dark_sides[(f->id & 12) >> 2].b8 = 0;
    effect_code_start(52, (void *)member_task_of(f->id), 0, 0);
    g_dark_screen_on = 0;
}

/* ---- data (D section, 0x8C12CA18-0x8C12ED94) ---- */
/* the small action scripts: a command byte, its arguments, 0xFF ends */
unsigned char g_8C12CA18[4] = {0x02, 0xFF, 0x00, 0x00};

SCRFN g_effect_commands[18] = {
    (SCRFN)effect_cmd_frozen,
    (SCRFN)effect_cmd_motion,
    (SCRFN)effect_cmd_wait_motion,
    (SCRFN)effect_cmd_wait_owner_hit,
    (SCRFN)effect_cmd_wait_owner_step,
    (SCRFN)effect_cmd_dark_off,
    (SCRFN)effect_cmd_dark_on,
    (SCRFN)effect_cmd_pause,
    (SCRFN)effect_cmd_resume,
    (SCRFN)effect_cmd_count_set,
    (SCRFN)effect_cmd_wait_dark,
    (SCRFN)effect_cmd_count_down,
    (SCRFN)effect_cmd_owner_changed,
    (SCRFN)effect_cmd_count_or,
    (SCRFN)effect_cmd_owner_bits,
    (SCRFN)effect_cmd_center,
    (SCRFN)effect_cmd_fall_top,
    (SCRFN)effect_cmd_fall_bottom,
};

unsigned char g_8C12CA64[2] = {0x02, 0xFF};
unsigned char g_8C12CA66[2] = {0x02, 0xFF};
unsigned char g_8C12CA68[4] = {0x00, 0x0C, 0x00, 0xFF};
unsigned char g_8C12CA6C[4] = {0x02, 0xFF, 0x00, 0x00};

ACTFN g_action_codes[8] = {
    (ACTFN)action_code_0,
    (ACTFN)action_code_1,
    (ACTFN)action_code_2,
    (ACTFN)action_code_3,
    (ACTFN)action_code_4,
    (ACTFN)action_code_5,
    (ACTFN)action_code_6,
    (ACTFN)action_code_7_sound,
};

unsigned char g_8C12CA90[2] = {0x02, 0xFF};
unsigned char g_8C12CA92[2] = {0x02, 0xFF};
unsigned char g_8C12CA94[2] = {0x02, 0xFF};
unsigned char g_8C12CA96[4] = {0x02, 0xFF, 0x0B, 0xFF};
unsigned char g_8C12CA9A[2] = {0x02, 0xFF};
unsigned char g_8C12CA9C[2] = {0x02, 0xFF};
unsigned char g_8C12CA9E[2] = {0x02, 0xFF};
unsigned char g_8C12CAA0[2] = {0x02, 0xFF};
unsigned char g_8C12CAA2[2] = {0x02, 0xFF};
unsigned char g_8C12CAA4[2] = {0x02, 0xFF};
unsigned char g_8C12CAA6[2] = {0x02, 0xFF};
unsigned char g_8C12CAA8[7] = {0x06, 0x01, 0x0A, 0x01, 0x05, 0x01, 0xFF};
unsigned char g_8C12CAAF[7] = {0x06, 0x00, 0x0A, 0x01, 0x05, 0x01, 0xFF};
unsigned char g_8C12CAB6[3] = {0x05, 0x00, 0xFF};
unsigned char g_8C12CAB9[7] = {0x07, 0x00, 0x0A, 0x00, 0x08, 0x01, 0xFF};
unsigned char g_8C12CAC0[3] = {0x08, 0x01, 0xFF};
unsigned char g_8C12CAC3[2] = {0x02, 0xFF};
unsigned char g_8C12CAC5[10] = {0x06, 0x00, 0x07, 0x00, 0x02, 0x05, 0x01, 0x08, 0x01, 0xFF};
unsigned char g_8C12CACF[2] = {0x02, 0xFF};
unsigned char g_8C12CAD1[3] = {0x00, 0x04, 0xFF};
unsigned char g_8C12CAD4[5] = {0x0E, 0x01, 0x02, 0xFF, 0xFF};
unsigned char g_8C12CAD9[8] = {0x07, 0x02, 0x0A, 0x00, 0x08, 0x03, 0xFF, 0xFF};
unsigned char g_8C12CAE1[7] = {0x02, 0xFF, 0x02, 0xFF, 0x00, 0x00, 0x00};

ACTFN g_effect_codes[96] = {
    (ACTFN)effect_code_00,
    (ACTFN)effect_code_00,
    (ACTFN)effect_code_00,
    (ACTFN)effect_code_00,
    (ACTFN)effect_code_00,
    (ACTFN)effect_code_00,
    (ACTFN)effect_code_00,
    (ACTFN)effect_code_00,
    (ACTFN)effect_code_00,
    (ACTFN)effect_code_00,
    (ACTFN)effect_code_00,
    (ACTFN)effect_code_00,
    (ACTFN)effect_code_12,
    (ACTFN)effect_code_13_boxes,
    (ACTFN)effect_code_14,
    (ACTFN)effect_code_14,
    (ACTFN)effect_code_16,
    (ACTFN)effect_code_16,
    (ACTFN)effect_code_16,
    (ACTFN)effect_code_16,
    (ACTFN)effect_code_16,
    (ACTFN)effect_code_16,
    (ACTFN)effect_code_22_shake,
    (ACTFN)effect_code_22_shake,
    (ACTFN)effect_code_22_shake,
    (ACTFN)effect_code_25,
    (ACTFN)effect_code_25,
    (ACTFN)effect_code_27,
    (ACTFN)effect_code_27,
    (ACTFN)effect_code_27,
    (ACTFN)effect_code_27,
    (ACTFN)effect_code_31,
    (ACTFN)effect_code_31,
    (ACTFN)effect_code_31,
    (ACTFN)effect_code_31,
    (ACTFN)effect_code_31,
    (ACTFN)effect_code_31,
    (ACTFN)effect_code_31,
    (ACTFN)effect_code_31,
    (ACTFN)effect_code_39,
    (ACTFN)effect_code_39,
    (ACTFN)effect_code_41,
    (ACTFN)effect_code_41,
    (ACTFN)effect_code_41,
    (ACTFN)effect_code_41,
    (ACTFN)effect_code_45,
    (ACTFN)effect_code_45,
    (ACTFN)effect_code_45,
    (ACTFN)effect_code_45,
    (ACTFN)effect_code_49,
    (ACTFN)effect_code_50,
    (ACTFN)effect_code_51,
    (ACTFN)effect_code_51,
    (ACTFN)effect_code_51,
    (ACTFN)effect_code_51,
    (ACTFN)effect_code_51,
    (ACTFN)effect_code_56,
    (ACTFN)effect_code_56,
    (ACTFN)effect_code_58,
    (ACTFN)effect_code_58,
    (ACTFN)effect_code_60,
    (ACTFN)effect_code_60,
    (ACTFN)effect_code_60,
    (ACTFN)effect_code_63,
    (ACTFN)effect_code_64_count,
    (ACTFN)effect_code_65,
    (ACTFN)effect_code_65,
    (ACTFN)effect_code_67_none,
    (ACTFN)effect_code_68_debug_camera,
    (ACTFN)effect_code_none,
    (ACTFN)effect_code_none,
    (ACTFN)effect_code_none,
    (ACTFN)effect_code_none,
    (ACTFN)effect_code_none,
    (ACTFN)effect_code_58,
    (ACTFN)effect_code_75,
    (ACTFN)effect_code_75,
    (ACTFN)effect_code_75,
    (ACTFN)effect_code_41,
    (ACTFN)effect_code_41,
    (ACTFN)effect_code_41,
    (ACTFN)effect_code_41,
    (ACTFN)effect_code_45,
    (ACTFN)effect_code_45,
    (ACTFN)effect_code_45,
    (ACTFN)effect_code_85_boxes,
    (ACTFN)effect_code_86_rival_color,
    (ACTFN)effect_code_87_rival_voice,
    (ACTFN)effect_code_88_boxes,
    (ACTFN)effect_code_89_center,
    (ACTFN)effect_code_none,
    (ACTFN)effect_code_none,
    (ACTFN)effect_code_none,
    (ACTFN)effect_code_none,
    (ACTFN)effect_code_none,
    (ACTFN)effect_code_none,
};

unsigned char g_8C12CC68[2] = {0x02, 0xFF};
unsigned char g_8C12CC6A[2] = {0x02, 0xFF};
unsigned char g_8C12CC6C[2] = {0x02, 0xFF};
unsigned char g_8C12CC6E[4] = {0x06, 0x00, 0x10, 0xFF};
unsigned char g_8C12CC72[2] = {0x11, 0xFF};
unsigned char g_8C12CC74[2] = {0x02, 0xFF};
unsigned char g_8C12CC76[2] = {0x02, 0xFF};
unsigned char g_8C12CC78[2] = {0x02, 0xFF};
unsigned char g_8C12CC7A[2] = {0x02, 0xFF};
unsigned char g_8C12CC7C[5] = {0x0E, 0x01, 0x00, 0x00, 0xFF};
unsigned char g_8C12CC81[4] = {0x0E, 0x08, 0x00, 0xFF};
unsigned char g_8C12CC85[12] = {0x06, 0x00, 0x0E, 0x00, 0x08, 0x00, 0x0E, 0x10, 0x08, 0x05, 0x00, 0xFF};
unsigned char g_8C12CC91[3] = {0x02, 0xFF, 0x00};

#ifdef KOFXI_PORT
/* the PS2 version's Geese and EX Kyo (kofxi-ps2, src/game/newchars.c) */
extern short g_view_top, g_view_bottom;
extern ACTFN g_character_codes[64][32];
static unsigned char port_script40[] = { 0x0E,0x00,0x01,0x01,0xAE,0x09,0x1E,0x0A,0x02,0xFF };
static unsigned char port_script38[] = { 0x0D,0x00,0x00,0x0A,0x01,0x05,0x00,0xFF };
static unsigned char port_script30[] = { 0x0D,0x0A,0x01,0x03,0x05,0x00,0xFF };
static unsigned char port_script20[] = { 0x0E,0x00,0x01,0x01,0xAD,0x09,0x1E,0x0A,0x02,0xFF };
static unsigned char port_script10[] = { 0x06,0x01,0x09,0x2D,0x0A,0x01,0x05,0x00,0xFF };
/* Geese's command 0: an effect that comes in from the left, half a screen outside, and the screen darkens */
TASK *port_geese0(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *m;
    TASK *n;
    short mx;
    FTR *f;
    short y;
    FTR *w;
    short x;

    f = t->work;
    y = (g_view_top + g_view_bottom) / 2;
    mx = (g_view_left + g_view_right) / 2;
    x = mx - 480;
    n = effect_start(t, 0, effect_script_frame, 0, 0, f);
    if (n) {
        w = n->work;
        motion_set(173, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x1000;
        w->script = port_script20;
        w->x = x;
        w->y = y;
        w->w614 = 15;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 10;
        w->z = depth_next(w->id, w->b8);
        w->flips &= ~2;
        movement_command(1, 3, 0xF000, 0, w);
        movement_command(2, 1, 0, 0, w);
        w->mot.l8 |= 0x4000;
    }
    m = effect_start(t, 0, effect_script_frame_plain, 0, 0, f);
    if (m) {
        w = m->work;
        w->id = f->id & 63;
        w->id |= 0x1000;
        w->script = port_script10;
        screen_flash(1);
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->w614 = 80;
    }
    return n;
}

/* EX Kyo's command 0: a black flash */
TASK *port_exkyo0(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;

    f = t->work;
    n = effect_start(t, 0, effect_script_frame_plain, 0, 0, 0);
    if (n) {
        w = n->work;
        w->id = f->id & 63;
        w->id |= 0x1000;
        w->script = port_script30;
        g_dark_sides[(w->id & 12) >> 2].b0 = 2;
        g_fade_flags |= g_dark_sides[(w->id & 12) >> 2].b0;
        g_dark_sides[(w->id & 12) >> 2].f4 = 0.0f;
        w->w614 = 0;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    return n;
}

/* EX Kyo's command 1: a white flash, for as long as the script says */
TASK *port_exkyo1(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;
    short life;

    f = t->work;
    life = *(short *)p;
    n = effect_start(t, 0, effect_script_frame_plain, 0, 0, 0);
    if (n) {
        w = n->work;
        w->id = f->id & 63;
        w->id |= 0x1000;
        w->script = port_script38;
        g_dark_sides[(w->id & 12) >> 2].b0 = 2;
        g_fade_flags |= g_dark_sides[(w->id & 12) >> 2].b0;
        stage_hold(1);
        g_dark_sides[(w->id & 12) >> 2].f4 = 1.0f;
        w->w614 = life;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    return n;
}

/* Geese's command 1: the same effect from the right */
TASK *port_geese1(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    short y;
    short x;
    FTR *f;
    short mx;
    FTR *w;

    f = t->work;
    y = (g_view_top + g_view_bottom) / 2;
    mx = (g_view_left + g_view_right) / 2;
    x = mx + 480;
    n = effect_start(t, 0, effect_script_frame, 0, 0, f);
    if (n) {
        w = n->work;
        motion_set(174, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x1000;
        w->script = port_script40;
        w->x = x;
        w->y = y;
        w->w614 = 15;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 10;
        w->z = depth_next(w->id, w->b8);
        w->flips &= ~2;
        movement_command(1, 3, 0x1000, 0, w);
        movement_command(2, 1, 0, 0, w);
        w->mot.l8 |= 0x4000;
    }
    return n;
}

/* before the first fight: the tables below have an empty place for each */
void port_guest_commands(void)
{
    g_character_codes[44][0] = (ACTFN)port_geese0;
    g_character_codes[44][1] = (ACTFN)port_geese1;
    g_character_codes[47][0] = (ACTFN)port_exkyo0;
    g_character_codes[47][1] = (ACTFN)port_exkyo1;
}
#endif

/* each character's own commands (224 and up), 32 to a character */
ACTFN g_character_codes[64][32] = {
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_224_of_1, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_224_of_12, (ACTFN)effect_code_225_of_12, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_224_of_14, (ACTFN)effect_code_224_of_14, (ACTFN)effect_code_226_of_14, (ACTFN)effect_code_226_of_14,
        (ACTFN)effect_code_228_of_14, (ACTFN)effect_code_228_of_14, (ACTFN)effect_code_230_of_14, (ACTFN)effect_code_230_of_14,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_224_of_20, (ACTFN)effect_code_224_of_20, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_224_of_21, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_224_of_24, (ACTFN)effect_code_224_of_24, (ACTFN)effect_code_224_of_24, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_224_of_28, (ACTFN)effect_code_225_of_28, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_224_of_38, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
    {
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
        (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none, (ACTFN)effect_code_none,
    },
};

ACTFN *g_8C12EC94[64] = {
    g_character_codes[0], g_character_codes[1], g_character_codes[2], g_character_codes[3],
    g_character_codes[4], g_character_codes[5], g_character_codes[6], g_character_codes[7],
    g_character_codes[8], g_character_codes[9], g_character_codes[10], g_character_codes[11],
    g_character_codes[12], g_character_codes[13], g_character_codes[14], g_character_codes[15],
    g_character_codes[16], g_character_codes[17], g_character_codes[18], g_character_codes[19],
    g_character_codes[20], g_character_codes[21], g_character_codes[22], g_character_codes[23],
    g_character_codes[24], g_character_codes[25], g_character_codes[26], g_character_codes[27],
    g_character_codes[28], g_character_codes[29], g_character_codes[30], g_character_codes[31],
    g_character_codes[32], g_character_codes[33], g_character_codes[34], g_character_codes[35],
    g_character_codes[36], g_character_codes[37], g_character_codes[38], g_character_codes[39],
    g_character_codes[40], g_character_codes[41], g_character_codes[42], g_character_codes[43],
    g_character_codes[44], g_character_codes[45], g_character_codes[46], g_character_codes[47],
    g_character_codes[48], g_character_codes[49], g_character_codes[50], g_character_codes[51],
    g_character_codes[52], g_character_codes[53], g_character_codes[54], g_character_codes[55],
    g_character_codes[56], g_character_codes[57], g_character_codes[58], g_character_codes[59],
    g_character_codes[60], g_character_codes[61], g_character_codes[62], g_character_codes[63],
};
