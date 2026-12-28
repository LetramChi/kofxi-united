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

extern unsigned short g_scene_number;       /* the scene; 0x303: the fight */
extern unsigned long g_debug_bits[2];     /* SNK's switches (src/game/dbgflags.cpp has their names), */
extern unsigned long g_character_switches[1];     /* and the third word */
extern char *g_draw_list[128];           /* what is drawn this frame with a fighter's drawing */
extern unsigned char g_box_kinds[256];   /* what each kind of box is */
extern short g_view_left, g_view_top;    /* the corner of the stage that is on the screen */
extern short g_camera[10];            /* the camera: where it is, */
extern const short g_stage[11];      /* and the stage: 1 its width, 2 its height, 3 its middle */
extern short g_select_time_full[2], g_order_time_full[2];       /* the time to choose the characters, and the leader and the order: seconds, frames */
extern short g_pads_board[8][279];        /* pad.c: what the board says of each port: 1 held before, 2 held, 3 pressed, 4 let go */
#define PORT_SAYS(port) g_pads_board[port]
enum { SAYS_A = 256, SAYS_C = 512, SAYS_E = 1024, SAYS_B = 2048, SAYS_D = 4096 };     /* its buttons. The console has them in another order */

/* a side, and in it: the lists of tasks (its fighters, its shots, and more shots), those of its projectiles, and its team */
extern char g_teams[4][504];
#define SIDE_AT(side) (g_teams[side])
#define SIDE_SIZE 504
#define SIDE_TASKS { { 104, 3 }, { 152, 6 }, { 208, 8 } }
#define SIDE_THROWN 176
#define THROWN 8
#define SIDE_TEAM 252

char *side_fighter(long side);            /* who fights for a side */
long throw_in_range(void *it, void *me);    /* it can reach me: then BACK guards */
long throw_range_any(void *me, long side);   /* something of that side can */
unsigned char *character_motions(short character);     /* the script of its moves; 616 of a fighter is the next step (motion.c) */
extern const unsigned char g_8C11305E[256];     /* cpu.c: how to guard from what another is doing. 4: low */
long pad_of(long id);
short pad_read(long port, long which);        /* 4: how it is; bit 0, it looks to the left */
long falls_from_high(void *me);              /* it falls and is near the ground: A + B would be an ukemi */
void pad_to_game(long port);             /* and what the game makes of it, as for a person */
void camera_edges(void);                  /* camera.c: its edges */

#define board_pad port_pad
#define game_practice() 0
#define game_crouches() 0
#define EVENT_MODE options.event
#define LOGO_OF 0                               /* logo.c: whose pieces they are */
#define game_replays() replay_playing()
#define game_trains() (!options.event && !replay_playing())     /* the options of the training count */
#define game_changed() replay_drop()                            /* it is not a fight to be kept any more */
#define game_chooses() teams_choosing()                         /* somebody chooses from the port's own menu: the time waits */
int training_join(void);                /* only.c: the player that is not there comes in; 0: both are */

#endif
