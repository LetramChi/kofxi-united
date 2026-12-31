/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* net.h - two PCs play the same match: the greeting, how it begins the same in both, and GekkoNet. */
#ifndef PORT_NET_H
#define PORT_NET_H
#include "line.h"
#include "hall.h"

typedef struct {
    int port;
    const char *peer;                   /* 0: this one waits, and is 1P */
    int delay, window;                  /* frames; delay -1: by the ping */
} NET;
extern NET net;

int net_greets(void);                   /* the other one has answered: do not make it wait */
const char *net_name(int player);       /* 0: there is none */
long net_at(void);                      /* the frame of the match */
unsigned long net_seed(void);
int net_side(void);                     /* whose place is this PC's: 0, 1 */
int net_gone(void);                     /* it has ended: net_says why */
void net_leaves(void);                  /* the players have chosen to: out of the fights there are no guesses, so the two of them know */
int net_on(void);                       /* from the greeting to the end: the player's options and records are not looked at nor written */
int net_ping(void);                     /* ms, there and back; -1: it does not play */
int net_plays(void);                    /* the buttons come from here */
int net_meet(void);                     /* once a frame, or so, while there is nobody. 1: the board can start; -1: it cannot be (net_says) */
const char *net_says(void);             /* why, or what is going on */
int net_begins(void *task);             /* the board's first task: straight to the character select, with the two of them */
void net_input(void);                   /* the buttons of this frame */
void net_frame(void);                   /* after it: which one is next, that may be one of before */
double net_pace(void);                  /* how much longer a frame has to be, not to go ahead of the other: 1 to 1.03 */
void net_keeps_buttons(void);           /* the player has changed them in the middle of the match: they are his from here on, and go to kofxi.ini when it ends */
void net_end(void);

/* tests */
extern NETLINE *net_line;                  /* of a room; or 0: peer and port */
extern const char *net_my_name;
extern const HALL *net_hall;            /* who watches: only who waits has it; or 0 */
extern int net_set;                     /* of who waits: options.set, or -1: as it is */
extern unsigned long net_fault, net_random;        /* the buttons are pressed by chance, from this number */
extern unsigned long net_frames;        /* it ends after so many */
extern const char *net_file;            /* the sum of each frame goes there */
extern int net_fast;                    /* so many times faster, without a window */

#endif
