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

extern unsigned int g_draw_list_count;    /* fighters in the list */
extern SOBJ2 *player_table[128];      /* the fighters to draw this frame */
void fighter_check_facing(SOBJ2 *o);
void fighter_turn_to_rival(SOBJ2 *o);

int flags_apply(SFLAGS *f)
{
    f->now |= f->set;
    f->set = 0;
    f->now &= ~f->clear;
    f->clear = 0;
    return 0;
}

void fighters_turn_marked(void *unused)
{
    unsigned int i;
    SOBJ2 *o;

    for (i = 0; i < g_draw_list_count; i++) {
        o = player_table[i];
        if (o->b1080 & 64) {
            fighter_check_facing(o);
            fighter_turn_to_rival(o);
        }
    }
    return;
}
