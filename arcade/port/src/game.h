/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* game.h - what port/src, that is the same in the two versions, takes from this one. ps2/port/src/game.h is the other's. */
#ifndef PORT_GAME_H
#define PORT_GAME_H
#include "kofxi.h"
#include "system.h"
#include "options.h"
#include "replay.h"
#include "teams.h"
#ifdef _WIN32
#include <direct.h>
#define game_folder(name) _mkdir(name)
#else
#include <sys/stat.h>
#define game_folder(name) mkdir(name, 0777)
#endif

extern unsigned short g_8C27CB64;       /* the scene; 0x303: the fight */
extern unsigned long g_8C35AB38[2];     /* SNK's switches (src/game/dbgflags.cpp has their names), */
extern unsigned long g_8C35AB40[1];     /* and the third word */
extern char *g_8C217FD0[128];           /* what is drawn this frame with a fighter's drawing */
extern unsigned char g_8C12C114[256];   /* what each kind of box is */
extern short g_8C27CAB8, g_8C27CAB4;    /* the corner of the stage that is on the screen */
extern short g_8C27CAA8[10];            /* the camera: where it is, */
extern const short g_8C2179A0[11];      /* and the stage: 1 its width, 2 its height, 3 its middle */
extern short g_8C18EF28[2], g_8C18EF2C[2];       /* the time to choose the characters, and the leader and the order: seconds, frames */
extern short g_8C21636C[8][279];        /* pad.c: what the board says of each port: 1 held before, 2 held, 3 pressed, 4 let go */
#define PORT_SAYS(port) g_8C21636C[port]

/* a side, and in it: the lists of tasks (its fighters, its shots, and more shots), those of its projectiles, and its team */
extern char g_8C27CBA4[4][504];
#define SIDE_AT(side) (g_8C27CBA4[side])
#define SIDE_SIZE 504
#define SIDE_TASKS { { 104, 3 }, { 152, 6 }, { 208, 8 } }
#define SIDE_THROWN 176
#define THROWN 8
#define SIDE_TEAM 252

char *f_8C0A3866(long side);            /* who fights for a side */
long f_8C0B7EC8(void *it, void *me);    /* it can reach me: then BACK guards */
long f_8C0B81E4(void *me, long side);   /* something of that side can */
unsigned char *f_8C0BC7B8(short character);     /* the script of its moves; 616 of a fighter is the next step (motion.c) */
extern const unsigned char g_8C11305E[256];     /* cpu.c: how to guard from what another is doing. 4: low */
long f_8C07A3E2(long id);
short f_8C07A47E(long port, long which);        /* 4: how it is; bit 0, it looks to the left */
long f_8C0A4158(void *me);              /* it falls and is near the ground: A + B would be an ukemi */
void f_8C07B0F2(long port);             /* and what the game makes of it, as for a person */
void f_8C0DB580(void);                  /* camera.c: its edges */

#define board_pad port_pad
#define EVENT_MODE options.event
#define game_replays() replay_playing()
#define game_trains() (!options.event && !replay_playing())     /* the options of the training count */
#define game_changed() replay_drop()                            /* it is not a fight to be kept any more */
#define game_chooses() teams_choosing()                         /* somebody chooses from the port's own menu: the time waits */
int training_join(void);                /* only.c: the player that is not there comes in; 0: both are */

#endif
