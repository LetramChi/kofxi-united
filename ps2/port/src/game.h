/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* game.h - what port/src, that is the same in the two versions, takes from this one. It names the game's things as they are in the arcade
 * version (arcade/port/src/game.h is its own). The console's game is the same program on another machine: this is where each thing is here.
 * A fighter has everything at the same place; a side has longer lists, and so its team is further on. */
#ifndef PORT_GAME_H
#define PORT_GAME_H
#include "port.h"
#ifdef _WIN32
#include <direct.h>
#define game_folder(name) _mkdir(name)
#else
#include <sys/stat.h>
#define game_folder(name) mkdir(name, 0777)
#endif

#define g_8C27CB64 (*(volatile u16 *)0x9BDAB0)      /* the scene; 0x303: the fight */
#define g_8C35AB38 ((unsigned long *)0x9BA208)      /* SNK's switches */
#define g_8C35AB40 ((unsigned long *)0x9BA210)
#define g_8C27CAB8 (*(s16 *)0x9BDB30)               /* the corner of the stage that is on the screen */
#define g_8C27CAB4 (*(s16 *)0x9BDB2C)
#define g_8C27CAA8 ((s16 *)0x9BDB20)                /* the camera */
#define g_8C2179A0 ((const s16 *)0x92F0FE)          /* the stage: 1 its width, 2 its height, 3 its middle */
#define g_8C18EF28 D_00415978                       /* the time to choose */
#define g_8C18EF2C D_00415970
#define g_8C217FD0 player_table                     /* what is drawn this frame with a fighter's drawing */
#define g_8C12C114 box_class_table                  /* what each kind of box is */
#define g_8C11305E D_003DC770                       /* how to guard from what another is doing. 4: low */
#define PORT_SAYS(port) ((s16 *)(0x9B5A30 + (port) * 558))        /* what the board says of each port */
#define SIDE_AT(side) ((char *)0x9BDB50 + (side) * 0x248)
#define SIDE_SIZE 0x248
#define SIDE_TASKS { { 0x78, 3 }, { 0xA8, 6 }, { 0x100, 16 } }     /* its lists of tasks: its fighters, its shots, and more shots */
#define SIDE_THROWN 0xC0                    /* those of its projectiles, */
#define THROWN 16
#define SIDE_TEAM 0x14C                     /* and its team */
#define f_8C0A3866 func_0018A040                    /* who fights for a side */
#define f_8C0B7EC8 func_00183340
#define f_8C0B81E4 func_00183740
#define f_8C0BC7B8 func_0018D7C0
#define f_8C07A3E2 func_00171AB0
#define f_8C07A47E func_00171B30
#define f_8C0A4158 func_0018AC80
#define f_8C07B0F2 func_00172A10
#define f_8C0DB580 func_0031F4C0

extern char *player_table[128];
extern unsigned char box_class_table[256];
extern const unsigned char D_003DC770[256];
extern short D_00415978[2], D_00415970[2];
extern u16 port_pad[2];

/* the buttons as the arcade's board has them: 1 up, 2 down, 4 left, 8 right, 0x10 A, 0x80 B, 0x20 C, 0x100 D, 0x40 E */
extern unsigned long board_pad[2];

char *f_8C0A3866(long side);
long f_8C0B7EC8(void *it, void *me);        /* it can reach me: then BACK guards */
long f_8C0B81E4(void *me, long side);       /* something of that side can */
unsigned char *f_8C0BC7B8(long character);  /* the script of its moves; 616 of a fighter is the next step */
long f_8C07A3E2(long id);
long f_8C07A47E(long port, long which);     /* 4: how it is; bit 0, it looks to the left */
long f_8C0A4158(void *me);                  /* it falls and is near the ground: A + B would be an ukemi */
void f_8C07B0F2(long port);                 /* and what the game makes of it, as for a person */
void f_8C0DB580(void);                      /* the camera's edges */

/* the arcade version's that there is not here */
#define EVENT_MODE 0
#define game_replays() 0
#define game_trains() 1
#define game_changed() ((void)0)
#define game_chooses() 0
#endif
