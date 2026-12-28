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

#define g_scene_number (*(volatile u16 *)0x9BDAB0)      /* the scene; 0x303: the fight */
#define g_debug_bits ((unsigned long *)0x9BA208)      /* SNK's switches */
#define g_character_switches ((unsigned long *)0x9BA210)
#define g_view_left (*(s16 *)0x9BDB30)               /* the corner of the stage that is on the screen */
#define g_view_top (*(s16 *)0x9BDB2C)
#define g_camera ((s16 *)0x9BDB20)                /* the camera */
#define g_stage ((const s16 *)0x92F0FE)          /* the stage: 1 its width, 2 its height, 3 its middle */
#define g_draw_list player_table                     /* what is drawn this frame with a fighter's drawing */
#define g_box_kinds box_class_table                  /* what each kind of box is */
#define g_8C11305E D_003DC770                       /* how to guard from what another is doing. 4: low */
#define PORT_SAYS(port) ((s16 *)(0x9B5A30 + (port) * 558))        /* what the board says of each port */
enum { SAYS_A = 256, SAYS_B = 512, SAYS_C = 1024, SAYS_D = 2048, SAYS_E = 4096 };     /* its buttons. The arcade has them in another order */
#define SIDE_AT(side) ((char *)0x9BDB50 + (side) * 0x248)
#define SIDE_SIZE 0x248
#define SIDE_TASKS { { 0x78, 3 }, { 0xA8, 6 }, { 0x100, 16 } }     /* its lists of tasks: its fighters, its shots, and more shots */
#define SIDE_THROWN 0xC0                    /* those of its projectiles, */
#define THROWN 16
#define SIDE_TEAM 0x14C                     /* and its team */

extern char *player_table[128];
extern unsigned char box_class_table[256];
extern const unsigned char D_003DC770[256];
extern short g_select_time_full[2], g_order_time_full[2];
extern u16 port_pad[2];

/* the buttons as the arcade's board has them: 1 up, 2 down, 4 left, 8 right, 0x10 A, 0x80 B, 0x20 C, 0x100 D, 0x40 E */
extern unsigned long board_pad[2];

char *side_fighter(long side);
long throw_in_range(void *it, void *me);        /* it can reach me: then BACK guards */
long throw_range_any(void *me, long side);       /* something of that side can */
unsigned char *character_motions(long character);  /* the script of its moves; 616 of a fighter is the next step */
long pad_of(long id);
long pad_read(long port, long which);     /* 4: how it is; bit 0, it looks to the left */
long falls_from_high(void *me);                  /* it falls and is near the ground: A + B would be an ukemi */
void pad_to_game(long port);                 /* and what the game makes of it, as for a person */
void camera_edges(void);                      /* the camera's edges */

/* the arcade version's that there is not here */
#define EVENT_MODE 0
#define LOGO_OF 1                                /* logo.c: whose pieces they are */
#define game_replays() 0
#define game_trains() 1
/* the game's own PRACTICE, with the computer's side doing what its menu says: the dummy only does what that has not */
extern u8 game_mode, g_practice_control, g_practice_dummy_action;
#define game_practice() (game_mode == 8 && !g_practice_control && g_practice_dummy_action != 11)
#define game_crouches() (g_practice_dummy_action == 2)
#define game_changed() ((void)0)
#define game_chooses() 0
#endif
