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
    unsigned char b140;         /* 0x08C: turned (2) and others */
    char unk8D[0x4F];
    unsigned int l220;          /* 0x0DC: side, member and kind */
    char unkE0[0x12];
    unsigned short w242;        /* 0x0F2 */
    char unkF4[0x172];
    short life;                 /* 0x266: frames it stays */
    MOTST mot;                  /* 0x268 */
    char unk274[0x36C];
    unsigned short w1504;       /* 0x5E0 */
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

extern short D_009BDB2C;            /* the camera's edges: top, bottom, left, right */
extern short D_009BDB2E;
extern short D_009BDB30;
extern short D_009BDB32;
extern FLASH D_009B4078[4];
extern unsigned char D_009BD9C8;    /* a flash is on */
extern unsigned char D_0035EC10[];
extern unsigned char D_0035EC20[];
extern unsigned char D_0035EC30[];
extern unsigned char D_0035EC38[];
extern unsigned char D_0035EC40[];

TASK *func_00164AA0(TASK *parent, unsigned int fl, void (*fn)(TASK *t), short a, short b, FTR *o);
void func_0015C600(TASK *t);
void func_0015C6F0(TASK *t);
void func_0015EF60(unsigned short n, MOTST *st);
float func_0012F9C0(unsigned int fl, unsigned char row);
void func_00160F80(unsigned char n, unsigned char kind, unsigned short v, int a, FTR *o);
void func_00156910(unsigned char mode);
void func_001527B0(int on);
void func_0019F2A0(int col);

/* Geese's command 0: an effect that comes in from the left, half a screen outside, and the screen darkens */
TASK *func_0015BD10(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *m;
    TASK *n;
    short mx;
    FTR *f;
    short y;
    FTR *w;
    short x;

    f = t->work;
    y = (D_009BDB2C + D_009BDB2E) / 2;
    mx = (D_009BDB30 + D_009BDB32) / 2;
    x = mx - 480;
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, f);
    if (n) {
        w = n->work;
        func_0015EF60(173, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x1000;
        w->script = D_0035EC20;
        w->x = x;
        w->y = y;
        w->life = 15;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->row = 10;
        w->z = func_0012F9C0(w->l220, w->row);
        w->b140 &= ~2;
        func_00160F80(1, 3, 0xF000, 0, w);
        func_00160F80(2, 1, 0, 0, w);
        w->mot.l8 |= 0x4000;
    }
    m = func_00164AA0(t, 0, func_0015C6F0, 0, 0, f);
    if (m) {
        w = m->work;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x1000;
        w->script = D_0035EC10;
        func_00156910(1);
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->life = 80;
    }
    return n;
}

/* EX Kyo's command 0: a black flash */
TASK *func_0015BF10(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;

    f = t->work;
    n = func_00164AA0(t, 0, func_0015C6F0, 0, 0, 0);
    if (n) {
        w = n->work;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x1000;
        w->script = D_0035EC30;
        D_009B4078[(w->l220 & 12) >> 2].on = 2;
        D_009BD9C8 |= D_009B4078[(w->l220 & 12) >> 2].on;
        func_0019F2A0(0xFF000000);
        D_009B4078[(w->l220 & 12) >> 2].level = 0.0f;
        w->life = 0;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    return n;
}

/* EX Kyo's command 1: a white flash, for as long as the script says */
TASK *func_0015C030(unsigned char k, TASK *t, unsigned char *p)
{
    FTR *f;
    FTR *w;
    TASK *n;
    short life;

    f = t->work;
    life = *(short *)p;
    n = func_00164AA0(t, 0, func_0015C6F0, 0, 0, 0);
    if (n) {
        w = n->work;
        w->l220 = f->l220 & 63;
        w->l220 |= 0x1000;
        w->script = D_0035EC38;
        D_009B4078[(w->l220 & 12) >> 2].on = 2;
        D_009BD9C8 |= D_009B4078[(w->l220 & 12) >> 2].on;
        func_001527B0(1);
        func_0019F2A0(-1);
        D_009B4078[(w->l220 & 12) >> 2].level = 1.0f;
        w->life = life;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
    }
    return n;
}

/* Geese's command 1: the same effect from the right */
TASK *func_0015C170(unsigned char k, TASK *t, unsigned char *p)
{
    TASK *n;
    short y;
    short x;
    FTR *f;
    short mx;
    FTR *w;

    f = t->work;
    y = (D_009BDB2C + D_009BDB2E) / 2;
    mx = (D_009BDB30 + D_009BDB32) / 2;
    x = mx + 480;
    n = func_00164AA0(t, 0, func_0015C600, 0, 0, f);
    if (n) {
        w = n->work;
        func_0015EF60(174, &w->mot);
        w->l220 = f->l220 & 63;
        w->l220 |= 0x1000;
        w->script = D_0035EC40;
        w->x = x;
        w->y = y;
        w->life = 15;
        w->w242 = 0xFFFF;
        w->w1504 = 0;
        w->row = 10;
        w->z = func_0012F9C0(w->l220, w->row);
        w->b140 &= ~2;
        func_00160F80(1, 3, 0x1000, 0, w);
        func_00160F80(2, 1, 0, 0, w);
        w->mot.l8 |= 0x4000;
    }
    return n;
}
