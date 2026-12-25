/* scrflag.c - the flags a script sets on a fighter, and the frame of the things that run a
 * script from the list of fighters drawn this frame.
 * From kofxi-atomiswave's src/game/scrflag.c, the same game on another board. */
#include "game/kofxi.h"

/* the flags at 1156 of a fighter: what it has, what to set, what to clear */
typedef struct {
    unsigned short now;
    unsigned short set;
    unsigned short clear;
} SFLAGS;

typedef struct {
    char unk0[1080];
    unsigned char b1080;        /* 1080: its script's state; 64 runs this frame, 128 */
} SOBJ2;

extern unsigned int D_009B6DC0;    /* fighters in the list */
extern SOBJ2 *player_table[128];      /* the fighters to draw this frame */
void func_0018B4F0(SOBJ2 *o);
void func_0018B5A0(SOBJ2 *o);

int func_0014A8F0(SFLAGS *f)
{
    f->now |= f->set;
    f->set = 0;
    f->now &= ~f->clear;
    f->clear = 0;
    return 0;
}

void func_0014A930(void *unused)
{
    unsigned int i;
    SOBJ2 *o;

    for (i = 0; i < D_009B6DC0; i++) {
        o = player_table[i];
        if (o->b1080 & 64) {
            func_0018B4F0(o);
            func_0018B5A0(o);
        }
    }
    return;
}
