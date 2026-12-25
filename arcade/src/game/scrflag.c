/* scrflag.c - the flags a script sets on a fighter, and the frame of the things that run a
 * script from the list of fighters drawn this frame.
 * @base 8C09EB60 */
#include "kofxi.h"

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

extern unsigned long g_8C217FCC;    /* fighters in the list */
extern SOBJ2 *g_8C217FD0[128];      /* the fighters to draw this frame */
void f_8C0A4A78(SOBJ2 *o);
void f_8C0A4B6C(SOBJ2 *o);

long f_8C09EB60(SFLAGS *f)
{
    f->now |= f->set;
    f->set = 0;
    f->now &= ~f->clear;
    f->clear = 0;
    return 0;
}

void f_8C09EB98(void *unused)
{
    unsigned long i;
    SOBJ2 *o;

    for (i = 0; i < g_8C217FCC; i++) {
        o = g_8C217FD0[i];
        if (o->b1080 & 64) {
            f_8C0A4A78(o);
            f_8C0A4B6C(o);
        }
    }
    return;
}

long f_8C09EBFC(SOBJ2 *o)
{
    if (o->b1080 & 128) {
        return 1;
    }
    return 0;
}
