/* newchars.c - the script commands only the PS2's added characters have: Geese (44) and EX Kyo (47).
 * The other added ones (Mai 41, Robert 42, Mr. Big 43, Hotaru 45, Tung 46) have none: what they do is all in their data
 * (docs/ps2-extras.md). D_00360C50, by character and then by command, sends the scripts here.
 * Written here from the PS2's code; the arcade has nothing in its place. */
#include "game/kofxi.h"

typedef struct {
    int l0;
    int l4;
    int l8;                     /* flags */
} MOTST;

/* what this file uses of a fighter or of what it throws */
typedef struct {
    short x;                    /* 0x000 */
    short y;                    /* 0x002 */
    float z;                    /* 0x004 */
    unsigned char row;          /* 0x008: the depth it draws in */
    char unk9[0x83];
    unsigned char flips;        /* 0x08C: turned (2) and others */
    char unk8D[0x4F];
    unsigned int id;            /* 0x0DC: side, member and kind */
    char unkE0[0x12];
    unsigned short queued_action; /* 0x0F2 */
    char unkF4[0x172];
    short life;                 /* 0x266: frames it stays */
    MOTST mot;                  /* 0x268 */
    char unk274[0x36C];
    unsigned short end_flags;   /* 0x5E0 */
    char unk5E2[6];
    unsigned char *script;      /* 0x5E8 */
} FTR;

typedef struct TASK {
    int unk[4];
    FTR *work;                  /* 0x10 */
} TASK;

/* the flash of the screen of each side */
typedef struct {
    unsigned char on;           /* 2: a new one */
    char unk1[3];
    float level;                /* 4 */
    char unk8[28];
} FLASH;

extern short g_view_top;            /* the camera's edges: top, bottom, left, right */
extern short g_view_bottom;
extern short g_view_left;
extern short g_view_right;
extern FLASH g_dark_sides[4];
extern unsigned char g_fade_flags;    /* a flash is on */
extern unsigned char D_0035EC10[];
extern unsigned char D_0035EC20[];
extern unsigned char D_0035EC30[];
extern unsigned char D_0035EC38[];
extern unsigned char D_0035EC40[];

TASK *effect_start(TASK *parent, unsigned int fl, void (*fn)(TASK *t), short a, short b, FTR *o);
void effect_script_frame(TASK *t);
void effect_script_frame_plain(TASK *t);
void motion_set(unsigned short n, MOTST *st);
float depth_next(unsigned int fl, unsigned char row);
void movement_command(unsigned char n, unsigned char kind, unsigned short v, int a, FTR *o);
void screen_flash(unsigned char mode);
void stage_hold(int on);
void func_0019F2A0(int col);

/* Geese's command 0: an effect that comes in from the left, half a screen outside, and the screen darkens */
TASK *geese_effect_from_left(unsigned char k, TASK *t, unsigned char *p)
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
        w->script = D_0035EC20;
        w->x = x;
        w->y = y;
        w->life = 15;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->row = 10;
        w->z = depth_next(w->id, w->row);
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
        w->script = D_0035EC10;
        screen_flash(1);
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->life = 80;
    }
    return n;
}

/* EX Kyo's command 0: a black flash */
TASK *kyo_ex_flash_black(unsigned char k, TASK *t, unsigned char *p)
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
        w->script = D_0035EC30;
        g_dark_sides[(w->id & 12) >> 2].on = 2;
        g_fade_flags |= g_dark_sides[(w->id & 12) >> 2].on;
        func_0019F2A0(0xFF000000);
        g_dark_sides[(w->id & 12) >> 2].level = 0.0f;
        w->life = 0;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    return n;
}

/* EX Kyo's command 1: a white flash, for as long as the script says */
TASK *kyo_ex_flash_white(unsigned char k, TASK *t, unsigned char *p)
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
        w->script = D_0035EC38;
        g_dark_sides[(w->id & 12) >> 2].on = 2;
        g_fade_flags |= g_dark_sides[(w->id & 12) >> 2].on;
        stage_hold(1);
        func_0019F2A0(-1);
        g_dark_sides[(w->id & 12) >> 2].level = 1.0f;
        w->life = life;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
    }
    return n;
}

/* Geese's command 1: the same effect from the right */
TASK *geese_effect_from_right(unsigned char k, TASK *t, unsigned char *p)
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
        w->script = D_0035EC40;
        w->x = x;
        w->y = y;
        w->life = 15;
        w->queued_action = 0xFFFF;
        w->end_flags = 0;
        w->row = 10;
        w->z = depth_next(w->id, w->row);
        w->flips &= ~2;
        movement_command(1, 3, 0x1000, 0, w);
        movement_command(2, 1, 0, 0, w);
        w->mot.l8 |= 0x4000;
    }
    return n;
}
