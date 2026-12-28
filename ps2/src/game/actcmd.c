/* actcmd.c - commands of the fighters' action scripts: what each one does to a fighter, and
 * the tables that send a command to its handler for each character
 */
#include "game/kofxi.h"
#include "game/lib.h"

float njRandom(void);         /* 0 to 1 */
#define njAbs(n) ((float)game_fabsf((float)(n)))

/* reading a script's arguments: they keep to 4-byte words, so a value is skipped over and then
 * read back from where it ended up */
#define GET16(p) (*(short *)(((p) += 8) - 8))      /* an argument takes 8 bytes on the PS2, 4 on the arcade */
#define GET8(p) (*(((p) += 8) - 8))
#define GET8W(p) (*(((p) += 8) - 8))
#define GET8S(p) ((char)*(short *)(((p) += 8) - 8))  /* a byte passed as a short */

/* where a fighter is in its motion */
typedef struct {
    int l0;
    int l4;
    int l8;                    /* 8: flags */
    unsigned short w12;                  /* 12 */
    char unk14[8];
    unsigned char b22;          /* 22 */
    char unk23[2];
    unsigned char b25;          /* 25 */
    char unk26[2];
} MOTST;

/* a command a fighter keeps to send later */
typedef struct {
    unsigned short code;
    char unk2[2];
    int a;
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
    int frac_x;             /* 72 */
    int frac_y;             /* 76 */
    char unk80[60];
    unsigned char flips;     /* 140 */
    char unk141[15];
    char x156[4];            /* 156 */
    char unk160[60];
    unsigned int id;        /* 220 */
    char unk224[10];
    unsigned short chr;      /* 234 */
    unsigned short action;   /* 236 */
    char unk238[4];
    unsigned short queued_action; /* 242 */
    char unk244[3];
    unsigned char form;      /* 247 */
    char unk248[366];
    unsigned short w614;              /* 614 */
    MOTST mot;               /* 616 */
    char unk644[8];
    char x652[4];            /* 652 */
    char unk656[2];
    unsigned short w658;     /* 658 */
    char unk660[4];
    unsigned char b664;               /* 664 */
    char unk665[123];
    HB10 hb[4];              /* 788 */
    char unk828[340];
    unsigned int flags1;    /* 1168 */
    unsigned int flags2;    /* 1172 */
    unsigned int fl2[3];    /* 1176 */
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
    int l1440;              /* 1440 */
    int l1444;              /* 1444 */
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
    int l12;                   /* 12 */
    int l16;                   /* 16 */
    struct TASK *task;          /* 20 */
    int l24;                   /* 24 */
    struct TASK *t28;           /* 28 */
    struct HOLD *hold;          /* 32 */
} FLASH;

typedef struct {
    char p0[0x78];
    TASK *t[3];                  /* each member's task */
    char p1[0x248 - 0x84];
} PTASK;
typedef struct {
    char p0[0x28];
    unsigned char b40[4];        /* the members, in order */
    char p1[0x248 - 0x2C];
} PMEMB;
/* a side's members in the player state, by the place of the PS2 */
typedef struct {
    char unk0[332];
    struct {
        char unk0[24];
        char b24;               /* 24 */
        char unk25[7];
    } m[3];                     /* 332 */
    char unk428[156];
} PMEM32;
extern PTASK teams[];
extern unsigned char g_fade_flags;
extern float g_fade_level;
typedef unsigned char (*SCRFN)(unsigned char *p, FTR *o);
extern SCRFN g_effect_commands[];
typedef TASK *(*ACTFN)(unsigned char k, TASK *t, unsigned char *p);
extern ACTFN g_action_codes[];
extern ACTFN g_effect_codes[];
extern ACTFN *D_00360C50[];

void motion_hold_flags(FTR *o, TASK *t);
void motion_frame(FTR *o, TASK *t);
void movement_frame(FTR *o, MOTST *st, unsigned char fl);
void shake_frame(char *x);
void queued_effects_start(FTR *o);
void queued_sounds_play(FTR *o);
void draw_list_add(FTR *o);
void fighter_systems_frame(FTR *o);
void box_list_add(FTR *o);
void fighter_voice_frame(FTR *o);
void motion_set(unsigned short n, MOTST *st);
short motion_is_over(MOTST *st);
short motion_has_stepped(MOTST *st);
void njSetBackColor(unsigned int a, unsigned int b, unsigned int c);
void stage_hold(int on);
unsigned short rival_flags_of(unsigned int id);
void rival_flags_set(unsigned int id, unsigned short v);
unsigned short side_flags_of(unsigned int id);
void side_flags_set(unsigned int id, unsigned short v);
void task_end(TASK *t);
TASK *task_start(int func, const char *name, int prio, int size, TASK *parent);
void njPushMatrixEx(void);
void njPopMatrixEx(void);
void njTranslate(float *m, int x, int y, int z);
void njDrawPolygon3DExStart(int trans);
void njDrawPolygon3DExSetData(void *p, int n);
void njDrawPolygon3DExEnd(void);
TASK *effect_start(TASK *parent, unsigned int fl, void (*fn)(TASK *t), short a, short b, FTR *o);
void effect_script_frame(TASK *t);
int rand(void);
extern unsigned char D_0035E8C0[];
unsigned char other_side(int pl);
void pad_unlock(int a, int b);
struct FTR *side_fighter(int pl);
void partner_follow(struct FTR *o, struct FTR *h);
void pad_lock(int pl, unsigned short b);
extern short g_round_timer[5];
extern unsigned char g_8C27CBCC[][504];
/* the player slots, from the byte this file reads */
typedef struct {
    unsigned char b0;
    char unk1[583];
} PS504;                       /* 0x248 bytes; a field's name carries its place on the arcade */
extern PS504 D_009BDB57[4];
TASK *effect_code_start(unsigned short code, TASK *t, ...);
int member_task_of(unsigned int id);
struct FTR *rival_of(unsigned int id);
extern unsigned char D_0035E918[];
extern unsigned char D_0035E920[];
extern unsigned char D_0035E928[];
extern unsigned char D_0035E930[];
extern unsigned char g_setting_switches;
void effect_script_frame_plain(TASK *t);
struct FTR *fighter_of(unsigned int id);
void effect_end(TASK *t);
void bullet_end(TASK *t);
void effect_attach(TASK *n, short x, short y);
extern unsigned char D_0035E960[];
extern unsigned char D_0035E968[];
extern unsigned char D_0035E970[];
extern unsigned char D_0035E978[];
extern unsigned char D_0035E980[];
extern unsigned char D_0035E988[];
extern unsigned char D_0035E990[];
extern unsigned char D_0035E998[];
extern unsigned char D_0035E9A0[];
extern unsigned char D_0035E9A8[];
extern unsigned char D_0035E9B0[];
extern unsigned char D_0035E9B8[];
extern unsigned char D_0035E9C0[];
extern unsigned char D_0035E9C8[];
extern unsigned char D_0035E9D0[];
extern unsigned char D_0035E9D8[];
extern unsigned char D_0035E9E0[];
extern unsigned char D_0035E9E8[];
extern unsigned char D_0035E9F8[];
extern unsigned char D_0035EA00[];
extern unsigned char D_0035EA08[];
extern unsigned char D_0035EA10[];
extern unsigned char D_0035EA18[];
extern unsigned char D_0035EBA0[];
extern unsigned char D_0035EBA8[];
extern unsigned char D_0035EBB0[];
extern unsigned char D_0035EBC8[];
extern unsigned char D_0035EBD0[];
extern unsigned char D_0035EBD8[];
extern unsigned char D_0035EBE0[];
extern unsigned char D_0035EBE8[];
extern unsigned char D_0035EBF0[];
extern unsigned char D_0035EBF8[];
extern unsigned char D_0035EC08[];
void palette_request(void *a, int b, int c);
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
    char unk96[488];
} PSLOT;
extern PSLOT g_team_camera[4];
int rival_task_of_as2(unsigned int id);
void stage_shake_start(int n);
void sound_play(int n, struct FTR *o);
typedef struct {
    short x0;
    short y0;
} CAMERA;
extern CAMERA camera_ptr;
extern char g_common_textures[];
extern unsigned char D_0035EBB8[];
extern unsigned char D_0035EBC0[];
void *character_data(unsigned short ch);
void sprite_source_set(void *a, void *b, void *c);
float depth_next(unsigned int fl, unsigned char row);
extern short g_view_left_as2;
extern short g_view_right;
extern short D_009BDB40;

/* the work of a task that changes a player's input flags */
typedef struct {
    unsigned int id;           /* 0: the player */
    char b4;                    /* 4: what to do */
} PADW;

/* the file's variables, in the order they have in RAM (8C35BD60-8C35BE7C) */
unsigned char g_followers_count;
FTR *g_followers[32];
char D_009B4070[4];
char g_dark_screen_on;
FLASH g_dark_sides[4];
/* the counts and the flashes, next to each other */
typedef struct {
    char n[4];
    char pad4[4];
    FLASH e[4];
} FLASHES;

int to_fighter_place(FTR *o, short *x, short *y)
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
    int i;
    int j;
    TASK *t;
    FTR *f;
    int u0;

    switch (mode) {
    case 1:
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                t = ((PTASK *)teams)[i].t[j];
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
                t = ((PTASK *)teams)[i].t[j];
                if (t) {
                    f = t->work;
                    f->fl2[0] |= 256;
                }
            }
        }
        break;
    }
}

int effect_move_frame(unsigned char *p, FTR *o, TASK *t)
{
    motion_hold_flags(o, t);
    motion_frame(o, t);
    movement_frame(o, &o->mot, o->flips);
    shake_frame(&o->x1528[0]);
    queued_effects_start(o);
    queued_sounds_play(o);
    return 128;
}

int effect_draw_frame(unsigned char *p, FTR *o)
{
    draw_list_add(o);
    fighter_systems_frame(o);
    box_list_add(o);
    fighter_voice_frame(o);
    return 128;
}

int effect_cmd_frozen(unsigned char *p, FTR *o)
{
    if (o->mot.l8 & 0x49200) {
        return 128;
    }
    return 129;
}

int effect_cmd_motion(unsigned char *p, FTR *o)
{
    MOTST *m;

    m = &o->mot;
    motion_set(*p, m);
    return 2;
}

int effect_cmd_wait_motion(unsigned char *p, FTR *o)
{
    MOTST *m;
    int u0[2];

    if (o->mot.l8 & 0x49200) {
        return 128;
    }
    m = &o->mot;
    if (motion_is_over(m)) {
        return 1;
    }
    return 128;
}

int effect_cmd_wait_owner_hit(unsigned char *p, FTR *o)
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

int effect_cmd_wait_owner_step(unsigned char *p, FTR *o)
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

typedef struct { char c[4]; char pad[4]; FLASH f[4]; } FLASH_WORK;
extern FLASH_WORK D_009B4070_2;
int effect_cmd_dark_off(unsigned char *p, FTR *o)
{
    int i;
    char ok;
    unsigned char c;
    ok = 1;
    c = *p;
    switch (c) {
    case 1:
        D_009B4070[(o->id & 12) >> 2]--;
        break;
    default:
        D_009B4070[(o->id & 12) >> 2] = 0;
        break;
    }
    if (g_dark_sides[(o->id & 12) >> 2].b8 != 0) {
        njSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
        g_dark_sides[(o->id & 12) >> 2].b8 = 0;
    }
    for (i = 0; i < 4; i++) {
        if (D_009B4070[i] > 0) {
            ok = 0;
            break;
        }
    }
    if (ok) {
        njSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
        stage_hold(1);
        fighters_unfreeze(1);
        for (i = 0; i < 4; i++) {
            D_009B4070[i] = 0;
            g_dark_sides[i].b0 = 0;
            g_dark_sides[i].f4 = 0.0f;
            g_dark_sides[i].b8 = 0;
        }
    }
    g_fade_flags = 0;
    for (i = 0; i < 4; i++) {
        if ((g_fade_flags |= D_009B4070_2.f[i].b0) == 0) {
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

int effect_cmd_dark_on(unsigned char *p, FTR *o)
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
    D_009B4070[(o->id & 12) >> 2]++;
    return 2;
}

void pause_sides(unsigned int id, char mode)
{
    unsigned short v;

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

int effect_cmd_pause(unsigned char *p, FTR *o)
{
    int u8;
    char pl;
    char tm;
    int u0;

    pl = (o->id & 12) >> 2;
    tm = (o->id & 48) >> 4;
    pause_sides(o->id, *p);
    return 2;
}

int effect_cmd_resume(unsigned char *p, FTR *o)
{
    int u8;
    char pl;
    char tm;
    int u0;

    pl = (o->id & 12) >> 2;
    tm = (o->id & 48) >> 4;
    pause_sides(o->id, *p);
    return 2;
}

int effect_cmd_count_set(unsigned char *p, FTR *o)
{
    o->w614 = *p;
    return 2;
}

int effect_cmd_wait_dark(unsigned char *p, FTR *o)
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
        if (D_009B4070[(o->id & 12) >> 2] == 0) {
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
        if ((short)o->w614 <= 0) {
            return 2;
        }
    } else {
        o->w614 = 180;
    }
    return 128;
}

int effect_cmd_count_down(unsigned char *p, FTR *o)
{
    int u0[3];

    o->w614--;
    if ((short)o->w614 < 0) {
        return 1;
    }
    return 128;
}

int effect_cmd_owner_changed(unsigned char *p, FTR *o)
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
            w->script = D_0035E8C0;
            w->b664 = o->b664;
            w->x = h->x + (unsigned char)(njRandom() * 80.0f) - 40;
            w->y = h->y - (unsigned char)(njRandom() * 60.0f) - 40;
            w->queued_action = 0xFFFF;
            w->end_flags = 0;
            o->w614 = (unsigned short)(njRandom() * 16.0f) + 1;
        }
    }
    return 128;
}

int effect_cmd_count_or(unsigned char *p, FTR *o)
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
    f = &((FLASHES *)D_009B4070)->e[(o->id & 12) >> 2].f4;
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

int effect_cmd_owner_bits(unsigned char *p, FTR *o)
{
    int i;
    unsigned short w;
    int u12;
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
                o->x = camera_ptr.x0 + o->offset_x;
                o->y = camera_ptr.y0 + o->offset_y;
                break;
            case 12:
                x = o->hit_by;
                if (((PMEMB *)teams)[(x->id & 12) >> 2].b40[0] == (x->id & 48) >> 4) {
                    pad_lock((x->id & 12) >> 2, 6);
                }
                break;
            }
        }
    }
    return 128;
}

int effect_cmd_center(unsigned char *p, FTR *o)
{
    TASK *t;
    FTR *f;
    short d;
    int i;
    int j;
    PTASK *q;

    for (i = 0, q = (PTASK *)teams; i < 4; i++, q++) {
        for (j = 0; j < 3; j++) {
            t = q->t[j];
            if (t) {
                f = t->work;
                f->x -= D_009BDB40;
                f->last_x = f->x;
            }
        }
    }
    if (njAbs(o->offset_x) >= 8.0f) {
        d = o->offset_x / njAbs(o->offset_x) * 8.0f;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                t = ((PTASK *)teams)[i].t[j];
                if (t) {
                    f = t->work;
                    f->x -= d;
                    f->last_x = f->x;
                }
            }
        }
        g_view_left_as2 = -400;
        g_view_right = 400;
        o->offset_x -= d;
    } else {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                t = ((PTASK *)teams)[i].t[j];
                if (t) {
                    f = t->work;
                    f->x -= o->offset_x;
                    f->last_x = f->x;
                }
            }
        }
        D_009BDB40 = 0;
        g_view_left_as2 = -400;
        g_view_right = 400;
        o->offset_x = 0;
        return 1;
    }
    return 128;
}

/* a fighter held falls below the screen: another comes in from the top */
int effect_cmd_fall_top(unsigned char *p, FTR *o)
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
    if (o->y < camera_ptr.y0 - 256) {
        n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
        if (n) {
            w = n->work;
            w->chr = 49;
            sprite_source_set(w->x156, g_common_textures, character_data(49));
            motion_set(o->mot.w12, &w->mot);
            w->id = h->id & 63;
            w->id |= 0x10000;
            w->script = D_0035EBB8;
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

int effect_cmd_fall_bottom(unsigned char *p, FTR *o)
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
    if (o->y > camera_ptr.y0 + 736) {
        n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
        if (n) {
            w = n->work;
            w->chr = 49;
            sprite_source_set(w->x156, g_common_textures, character_data(49));
            motion_set(o->mot.w12, &w->mot);
            w->id = h->id & 63;
            w->id |= 0x10000;
            w->script = D_0035EBC0;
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

int effect_code_none(char a, int b, int c)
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
    int i;
    char pl;
    int x;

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
        switch (D_009BDB57[(f->id & 12) >> 2].b0 % 4) {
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
        w->script = D_0035E918;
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
        w->script = D_0035E920;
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
        w->w614 = (unsigned short)(njRandom() * 4.0f) + 1;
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
        w->script = D_0035E928;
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
        w->script = D_0035E930;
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

int action_code_4(char mode, TASK *t, unsigned char *p)
{
    FTR *f;
    short hi;
    short lo;
    int v;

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
    int v;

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

int action_code_7_sound(char mode, TASK *t, unsigned char *p)
{
    FTR *f;
    short hi;
    short lo;
    int v;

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
    int x;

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
        w->script = D_0035E960;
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
        w->script = D_0035E968;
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

int effect_code_13_boxes(unsigned char k, TASK *t, unsigned char *p)
{
    int i;
    FTR *f;

    if (t) {
        f = t->work;
        for (i = 0; i < 4; i++) {
            f->hb[i].b5 |= 8;
        }
    }
    return 0;
}

int effect_code_88_boxes(unsigned char k, TASK *t, unsigned char *p)
{
    int i;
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
        motion_set(k - 2, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = D_0035E970;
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
        w->script = D_0035E978;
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

int effect_code_22_shake(unsigned char k, TASK *t, unsigned char *p)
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
        v = k + -6;
        motion_set(v, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = D_0035E980;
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
        w->script = D_0035E988;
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
            w->script = D_0035E988;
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
                v = k + -5;
                break;
            case 34:
            case 35:
            case 36:
                v = k + -8;
                break;
            case 37:
            case 38:
                v = k + 4;
            }
            motion_set(v, &w->mot);
            w->id = f->id & 63;
            w->id |= 0x10000;
            w->script = D_0035E990;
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
        v = k - 7;
        motion_set(v, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = D_0035E998;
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
            v = k + -6;
            break;
        case 78:
        case 79:
        case 80:
            w->b664 += 3;
            v = k + -43;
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
        w->script = D_0035E9A0;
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
            v = k - 4;
        } else {
            w->b664 += 3;
            v = k - 41;
        }
        motion_set(v, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = D_0035E9A8;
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
        v = k - 3;
        motion_set(v, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = D_0035E9B0;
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
            w->script = D_0035E9B8;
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
            w->script = D_0035E9C0;
            screen_flash(0);
            break;
        case 52:
            w->script = D_0035E9C8;
            break;
        case 53:
            w->script = D_0035E9D0;
            break;
        case 54:
            f = t->work;
            w->script = D_0035E9D0;
            effect_code_start(53, (void *)rival_task_of_as2(f->id), c, 0);
            break;
        case 55:
            w->script = D_0035E9D8;
            break;
        default:
            w->script = D_0035E9C8;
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
    int u12;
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
        motion_set((k - 56) * 2 + 63, &w->mot);
        w->script = D_0035E9E0;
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

/* two pictures one over the other, thrown from a place given in the script */
TASK *effect_code_58(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n1;
    TASK *n2;
    FTR *f;
    int u16;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;
    int u0;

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
            motion_set((k + -58) * 3, &w->mot);
        }
        w->script = D_0035E9E8;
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
            motion_set((k + -58) * 3 + 1, &w->mot);
        }
        w->script = D_0035E9E8;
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
        v = k - 6;
        motion_set(v, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->flips &= ~2;
        w->flips |= f->flips & 2;
        switch (k) {
        case 60:
            w->script = D_0035E9F8;
            break;
        default:
            w->script = D_0035EA00;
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
    sx = x0;
    y0 = GET16(p);
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        v = k - 4;
        if (f->id & 512) {
            v += 2;
        } else if ((f->id & 12) >> 2) {
            v += 1;
        }
        motion_set(v, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = D_0035EA08;
        w->x = x0;
        w->y = y0;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    effect_attach(n, sx, sy);
    return n;
}

int effect_code_64_count(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;

    f = t->work;
    D_009BDB57[(f->id & 12) >> 2].b0++;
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
        w->script = D_0035EA10;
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
    sx = x0;
    y0 = GET16(p);
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        v = (k - 75) * 2 + 70;
        motion_set(v, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = D_0035EA18;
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

int effect_code_85_boxes(unsigned char k, TASK *t, unsigned char *p)
{
    int i;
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

short effect_code_87_rival_voice(unsigned char k, TASK *t, unsigned char *p)
{
    unsigned int v;
    FTR *a;
    FTR *b;
    unsigned short u12;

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

typedef struct { short w0; char turn; char b3; } TURN;
extern TURN D_009BDB4C_2;
int effect_code_68_debug_camera(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    f = t->work;
    g_debug_stage_flags = (*(((p) += 8) - 8));
    g_debug_stage_flags >>= 1;
    g_debug_stage_flags &= 3;
    if (f->flips & 2) {
        g_debug_stage_flags = 4 - g_debug_stage_flags;
        g_debug_stage_flags &= 3;
    }
    D_009BDB4C_2.turn = (*(short *)(((p) += 8) - 8));
    D_009BDB4C_2.turn /= 2;
    D_009BDB4C_2.turn &= 3;
    g_team_camera[(f->id & 12) >> 2].m[(f->id & 48) >> 4].b24 = 5;
    effect_code_start(51, t, 60, 0);
    return 0;
}

int effect_code_89_center(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    short v;

    v = GET16(p) / 2;
    f = t->work;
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
    FTR *f;
    FTR *w;
    TASK *n;
    short x0;
    short y0;
    short sx;
    short sy;

    x0 = GET16(p);
    f = t->work;
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    n = effect_start(t, 0, effect_script_frame, x0, y0, f);
    if (n) {
        w = n->work;
        motion_set(240, &w->mot);
        w->id = f->id & 63;
        w->id |= 4096;
        w->script = D_0035EBA0;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 9;
        w->z = depth_next(w->id, w->b8);
        effect_attach(n, sx, sy);
        return n;
    }
    return 0;
}

TASK *effect_code_224_of_12(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;
    short x0;
    short y0;
    short sx;
    short sy;

    x0 = GET16(p);
    f = t->work;
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    n = effect_start(t, 0, effect_script_frame, x0, y0, f);
    if (n) {
        w = n->work;
        motion_set(257, &w->mot);
        w->id = f->id & 63;
        w->id |= 4096;
        w->script = D_0035EBA8;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 9;
        w->z = depth_next(w->id, w->b8);
        effect_attach(n, sx, sy);
        return n;
    }
    return 0;
}

TASK *effect_code_225_of_12(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;
    short x0;
    short y0;
    short sx;
    short sy;

    x0 = GET16(p);
    f = t->work;
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    n = effect_start(t, 0, effect_script_frame, x0, y0, f);
    if (n) {
        w = n->work;
        motion_set(256, &w->mot);
        w->id = f->id & 63;
        w->id |= 4096;
        w->script = D_0035EBB0;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 9;
        w->z = depth_next(w->id, w->b8);
        effect_attach(n, sx, sy);
        return n;
    }
    return 0;
}

TASK *effect_code_224_of_14(unsigned char k, TASK *t, unsigned char *p)
{
    int i;
    int j;
    TASK *n[4];
    FTR *f;
    FTR *w;
    short x;
    short y;

    f = t->work;
    x = camera_ptr.x0 + 320;
    y = camera_ptr.y0 + 230;
    for (i = 0; i < 4; i++) {
        n[i] = effect_start(t, 0, effect_script_frame, 0, 0, 0);
        if (n[i]) {
            w = n[i]->work;
            w->chr = 49;
            sprite_source_set(w->x156, g_common_textures, character_data(49));
            motion_set(k + 6, &w->mot);
            w->id = f->id & 63;
            w->id |= 0x10000;
            w->script = D_0035EBB8;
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
    x = camera_ptr.x0 + 320;
    y = camera_ptr.y0 + 230;
    n = effect_start(t, 0, effect_script_frame, 0, 0, 0);
    if (n) {
        w = n->work;
        w->chr = 49;
        sprite_source_set(w->x156, g_common_textures, character_data(49));
        motion_set(k + 8, &w->mot);
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->script = D_0035EBC0;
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
        w->script = D_0035EBC0;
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

    x0 = GET16(p);
    f = t->work;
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
        w->script = D_0035EBC8;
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

    x0 = GET16(p);
    f = t->work;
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
        w->script = D_0035EBD0;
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
    unsigned short y0;
    unsigned char sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    y0 = GET16(p);
    sy = y0;
    n = effect_start(t, 0, effect_script_frame, x0, y0, f);
    if (n) {
        w = n->work;
        motion_set(k + 146, &w->mot);
        w->id = f->id & 63;
        w->id |= 4096;
        w->script = D_0035EBD8;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 9;
        w->z = depth_next(w->id, w->b8);
        effect_attach(n, (x0), sy);
        return n;
    }
    return 0;
}

TASK *effect_code_224_of_21(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;
    short x0;
    short y0;
    short sx;
    short sy;

    x0 = GET16(p);
    f = t->work;
    y0 = GET16(p);
    sx = x0;
    sy = y0;
    n = effect_start(t, 0, effect_script_frame, x0, y0, f);
    if (n) {
        w = n->work;
        motion_set(208, &w->mot);
        w->id = f->id & 63;
        w->id |= 4096;
        w->script = D_0035EBE0;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 9;
        w->z = depth_next(w->id, w->b8);
        effect_attach(n, sx, sy);
        return n;
    }
    return 0;
}

TASK *effect_code_224_of_24(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    FTR *f;
    unsigned short m;
    FTR *w;
    short x0;
    short y0;
    short sx;
    short sy;

    f = t->work;
    x0 = GET16(p);
    sx = x0;
    y0 = GET16(p);
    sy = y0;
    if (!to_fighter_place(f, &x0, &y0)) {
        return 0;
    }
    n = effect_start(t, 0, effect_script_frame, sx, sy, f);
    if (n) {
        w = n->work;
        m = k + 202;
        motion_set(m, &w->mot);
        w->id = f->id & 63;
        w->id |= 4096;
        switch (k) {
        case 1:
            w->script = D_0035EBF0;
            break;
        case 0:
        case 2:
        default:
            w->script = D_0035EBE8;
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
    x = camera_ptr.x0 + 320;
    y = camera_ptr.y0 + 424;
    n = effect_start(t, 0, effect_script_frame, 0, 0, f);
    if (n) {
        w = n->work;
        motion_set(170, &w->mot);
        w->id = f->id & 63;
        w->id |= 4096;
        w->script = D_0035EBF8;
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

int effect_code_225_of_28(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *h;

    f = t->work;
    if (g_dark_sides[(f->id & 12) >> 2].t28) {
        h = g_dark_sides[(f->id & 12) >> 2].t28->work;
        h->end_flags |= 0x8000;
        stage_hold(1);
        fighters_unfreeze(1);
        D_009B4070[(f->id & 12) >> 2] = 0;
        g_dark_sides[(f->id & 12) >> 2].b0 = 0;
        g_dark_sides[(f->id & 12) >> 2].f4 = 0.0f;
        g_dark_sides[(f->id & 12) >> 2].t28 = 0;
    }
    return 0;
}

TASK *effect_code_224_of_38(unsigned short k, TASK *t, unsigned char *p)
{
    FTR *w;
    TASK *n;
    short x0;
    FTR *f;
    short sx;
    short y0;
    short sy;

    f = t->work;
    f->form = 0;
    x0 = GET16(p);
    y0 = GET16(p);
    sy = y0;
    sx = x0;
    n = effect_start(t, 0, effect_script_frame, x0, y0, f);
    if (n) {
        w = n->work;
        motion_set(205, &w->mot);
        w->id = f->id & 63;
        w->id |= 4096;
        w->script = D_0035EC08;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->b8 = 9;
        w->z = depth_next(w->id, w->b8);
        effect_attach(n, sx, sy);
        return n;
    }
    return 0;
}

void stage_effects_clear(void)
{
    int i;

    g_fade_flags = 0;
    g_fade_level = 0.0f;
    g_followers_count = 0;
    for (i = 0; i < 32; i++) {
        g_followers[i] = 0;
    }
    g_dark_screen_on = 0;
    for (i = 0; i < 4; i++) {
        D_009B4070[i] = 0;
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
    int i;

    g_fade_flags = 0;
    g_fade_level = 0.0f;
    g_followers_count = 0;
    for (i = 0; i < 32; i++) {
        g_followers[i] = 0;
    }
    g_dark_screen_on = 0;
    for (i = 0; i < 4; i++) {
        D_009B4070[i] = 0;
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
    int u;

    fighter_codes_clear(f);
}

void fighter_codes_clear(FTR *f)
{
    int i;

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

void effect_code_keep(unsigned short code, TASK *t, short b, short c)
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
            w->q1452[i].a = (int)t;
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
    int u;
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
    j = k = code & 0xFF;
    hi = code & 0xFF00;
    (ap = (char *)__builtin_next_arg(t) -
          (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8));
    if (hi & 0x1000) {
        a = (*(short *)((ap += 8) - 8));
        b = (*(short *)((ap += 8) - 8));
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
                r = D_00360C50[f->chr][k](k, t, (unsigned char *)ap);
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
    int w;
} V4;

V4 vec4(float x, float y, float z, int w)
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
    int i;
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

char polygon_fade(V4 *v, char a, unsigned int k, int bits)
{
    int j;
    int i;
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
                s[i] = (unsigned char)((unsigned int)v[j].w >> (i * 8));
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
    int i;
    int n0 = 0;
    int n1 = 0;
    unsigned char o[4] = {0, 0, 0, 0};
    float fa[2];
    float fb[2];
    int u;                     /* never used; the ROM's frame has it */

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
            d[i].y = fa[n0] - fb[n0] + fa[n0];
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
    char b72;
    char c73;
    char c74;
} TBACK;

void dark_band_start(float f, char dir);

void dark_band_task(TASK *t)
{
    int i;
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
        njTranslate(0, (g_view_right + g_view_left_as2) / 2, 0, 0);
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

    n = task_start((int)dark_band_task, "TOOL_BACK", 57, 76, 0);
    if (n) {
        w = n->work;
        w->f68 = f;
        w->c64 = 40;
        w->c73 = 800 / w->c64;
        w->c74 = -1;
        w->b72 = dir;
        switch (dir) {
        case 0:
            w->v[0] = vec4(-(w->c64 * w->c73 / 2) - 256, f - 544.0f, 2.9000001f, 255);
            w->v[1] = vec4(-(w->c64 * w->c73 / 2), f - 544.0f, 2.9000001f, 0x800000FF);
            f = 8.0f + (f - 544.0f);
            w->v[2] = vec4(-(w->c64 * w->c73 / 2) - 384, f, 2.9000001f, 255);
            w->v[3] = vec4(-(w->c64 * w->c73 / 2) - 128, f, 2.9000001f, 0x800000FF);
            break;
        case 1:
            w->v[0] = vec4(w->c64 * w->c73 / 2 + 256, f - 544.0f, 2.9000001f, 255);
            w->v[1] = vec4(w->c64 * w->c73 / 2, f - 544.0f, 2.9000001f, 0x800000FF);
            f = 8.0f + (f - 544.0f);
            w->v[2] = vec4(w->c64 * w->c73 / 2 + 384, f, 2.9000001f, 255);
            w->v[3] = vec4(w->c64 * w->c73 / 2 + 128, f, 2.9000001f, 0x800000FF);
            break;
        }
    }
}

void dark_screen_task(TASK *t)
{
    V4 a[4];
    V4 b[4];
    float tab[7] = {69.0f, 133.0f, 197.0f, 260.0f, 325.0f, 389.0f, 453.0f};
    int u2;                    /* never used either */
    TBACK *w;
    unsigned char r;
    int u;                     /* never used; the ROM's frame has it */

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
        njTranslate(0, (g_view_right + g_view_left_as2) / 2, 0, 0);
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
    if (D_009B4070[4]) {
        return;
    }
    n = task_start((int)dark_screen_task, "TOOL_BACK", 57, 76, 0);
    if (!n) {
        return;
    }
    effect_code_start(51, (void *)member_task_of(f->id), 0, 0);
    D_009B4070[(f->id & 12) >> 2] += 4;
    D_009B4070[4] = 1;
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

void dark_screen_end(FTR *f)
{
    D_009B4070[(f->id & 12) >> 2] = 0;
    g_dark_sides[(f->id & 12) >> 2].b0 = 0;
    g_dark_sides[(f->id & 12) >> 2].f4 = 0.0f;
    g_dark_sides[(f->id & 12) >> 2].b8 = 0;
    effect_code_start(52, (void *)member_task_of(f->id), 0, 0);
    g_dark_screen_on = 0;
}

/* ---- data (D section, 0x8C12CA18-0x8C12ED94) ---- */
/* the small action scripts: a command byte, its arguments, 0xFF ends */
unsigned char D_0035E8C0[4] = {0x02, 0xFF, 0x00, 0x00};

int effect_cmd_dark_off(unsigned char *p, FTR *o);
int effect_cmd_fall_top(unsigned char *p, FTR *o);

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

unsigned char D_0035E918[2] = {0x02, 0xFF};
unsigned char D_0035E920[2] = {0x02, 0xFF};
unsigned char D_0035E928[4] = {0x00, 0x0C, 0x00, 0xFF};
unsigned char D_0035E930[4] = {0x02, 0xFF, 0x00, 0x00};

extern ACTFN g_action_codes[8];

unsigned char D_0035E960[2] = {0x02, 0xFF};
unsigned char D_0035E968[2] = {0x02, 0xFF};
unsigned char D_0035E970[2] = {0x02, 0xFF};
extern unsigned char D_0035E978[4];
unsigned char D_0035E980[2] = {0x02, 0xFF};
unsigned char D_0035E988[2] = {0x02, 0xFF};
unsigned char D_0035E990[2] = {0x02, 0xFF};
unsigned char D_0035E998[2] = {0x02, 0xFF};
unsigned char D_0035E9A0[2] = {0x02, 0xFF};
unsigned char D_0035E9A8[2] = {0x02, 0xFF};
unsigned char D_0035E9B0[2] = {0x02, 0xFF};
unsigned char D_0035E9B8[7] = {0x06, 0x01, 0x0A, 0x01, 0x05, 0x01, 0xFF};
unsigned char D_0035E9C0[7] = {0x06, 0x00, 0x0A, 0x01, 0x05, 0x01, 0xFF};
unsigned char D_0035E9C8[3] = {0x05, 0x00, 0xFF};
unsigned char D_0035E9D0[7] = {0x07, 0x00, 0x0A, 0x00, 0x08, 0x01, 0xFF};
unsigned char D_0035E9D8[3] = {0x08, 0x01, 0xFF};
unsigned char D_0035E9E0[2] = {0x02, 0xFF};
extern unsigned char D_0035E9E8[10];
unsigned char D_0035E9F8[2] = {0x02, 0xFF};
unsigned char D_0035EA00[3] = {0x00, 0x04, 0xFF};
extern unsigned char D_0035EA08[5];
extern unsigned char D_0035EA10[8];
extern unsigned char D_0035EA18[7];

extern ACTFN g_effect_codes[96];

unsigned char D_0035EBA0[2] = {0x02, 0xFF};
unsigned char D_0035EBA8[2] = {0x02, 0xFF};
unsigned char D_0035EBB0[2] = {0x02, 0xFF};
unsigned char D_0035EBB8[4] = {0x06, 0x00, 0x10, 0xFF};
unsigned char D_0035EBC0[2] = {0x11, 0xFF};
unsigned char D_0035EBC8[2] = {0x02, 0xFF};
unsigned char D_0035EBD0[2] = {0x02, 0xFF};
unsigned char D_0035EBD8[2] = {0x02, 0xFF};
unsigned char D_0035EBE0[2] = {0x02, 0xFF};
unsigned char D_0035EBE8[5] = {0x0E, 0x01, 0x00, 0x00, 0xFF};
unsigned char D_0035EBF0[4] = {0x0E, 0x08, 0x00, 0xFF};
unsigned char D_0035EBF8[12] = {0x06, 0x00, 0x0E, 0x00, 0x08, 0x00, 0x0E, 0x10, 0x08, 0x05, 0x00, 0xFF};
unsigned char D_0035EC08[3] = {0x02, 0xFF, 0x00};

extern ACTFN *D_00360C50[64];
