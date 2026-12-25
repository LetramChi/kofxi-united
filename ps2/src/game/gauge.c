/* gauge.c - the stun gauge of a fighter, that fills back up with the time.
 * Its place is player.c, but the original compiled it in a longer file (docs/matching.md, "The size of the file") */
#include "game/kofxi.h"

/* what a fighter goes by (the rest, in player.c) */
typedef struct {
    char unk0[32];
    short a32;                  /* 32: frames left for the next step */
    short a34;                  /* 34: frames between steps */
    short a36;                  /* 36: what each step gives */
    char unk38[36];
} RPT;

typedef struct {
    char unk0[220];
    unsigned int l220;          /* 220: its id: bits 2-3 the side, bits 4-5 its place in the team */
    char unk224[966];
    RPT g;                      /* 1190 */
    unsigned char b1264;        /* 1264: 128 = out of the round */
    char unk1265[3];
} OBJ;

/* a member of a team */
typedef struct {
    char unk0[14];
    short w14;                  /* 14: the stun gauge, 112 when full */
    char unk16[16];
} MEMBER;

/* a side */
typedef struct {
    char unk0[332];
    MEMBER team[3];
    char unkE[156];
} PLAYER;

extern PLAYER teams[];
extern unsigned int D_01D4D918;
extern unsigned char D_009E9780;
extern unsigned char D_009E9748;
extern unsigned char D_009CB244;
extern unsigned char D_009CB240;
extern unsigned char D_009CB241;

/* the stun gauge fills back up */
void func_00187CE0(OBJ *p)
{
    short v;
    int port;
    int slot;
    PLAYER *pl;
    MEMBER *mb;
    RPT *s;

    port = (p->l220 & 12) >> 2;
    slot = (p->l220 & 48) >> 4;
    pl = &teams[port];
    mb = &pl->team[slot];
    s = &p->g;
    if (p->b1264 & 128) {
        return;
    }
    if (D_01D4D918 & 0x10100) {
        return;
    }
    if (D_009E9780 == 8 && port != D_009E9748 && D_009CB244 == 3 && D_009CB240 == 0 && D_009CB241 != 11) {
        mb->w14 = -1;
        return;
    }
    if (mb->w14 < 112) {
        v = s->a36;
        s->a32--;
        if (s->a32 < 0) {
            s->a32 = s->a34;
            mb->w14 += v;
            if (mb->w14 > 112) {
                mb->w14 = 112;
            }
        }
    }
}
