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

extern unsigned long g_draw_list_count;    /* fighters in the list */
extern SOBJ2 *g_draw_list[128];      /* the fighters to draw this frame */
void fighter_check_facing(SOBJ2 *o);
void fighter_turn_to_rival(SOBJ2 *o);

long flags_apply(SFLAGS *f)
{
    f->now |= f->set;
    f->set = 0;
    f->now &= ~f->clear;
    f->clear = 0;
    return 0;
}

void fighters_turn_marked(void *unused)
{
    unsigned long i;
    SOBJ2 *o;

    for (i = 0; i < g_draw_list_count; i++) {
        o = g_draw_list[i];
        if (o->b1080 & 64) {
            fighter_check_facing(o);
            fighter_turn_to_rival(o);
        }
    }
    return;
}

long fighter_is_marked128(SOBJ2 *o)
{
    if (o->b1080 & 128) {
        return 1;
    }
    return 0;
}
