/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* shots.h - what each button does in the fight, the same in the two versions: the console's KEY SETTING. The gamepad's (and the keyboard's) buttons are square, cross...
 * R1, L1, R2 and L2 (options.pad and options.key), and each of the eight does one thing (options.does). kofxi.ini has both, for the two versions. */
#ifndef PORT_SHOTS_H
#define PORT_SHOTS_H

enum { DOES_NOTHING, DOES_A, DOES_B, DOES_C, DOES_D, DOES_TAUNT, DOES_E, DOES_AB, DOES_AC, DOES_BD, DOES_CDE, DOES_CE, DOES_REPEATS, DOES_COUNT };    /* as KEY SETTING numbers them */
#define SLOTS 8
extern const int shot_slots[SLOTS];             /* DO_A ... : square, cross, triangle, circle, R1, L1, R2, L2 */
extern const unsigned char shot_comes[SLOTS];   /* what they do as they come: TYPE A */

int shot_type(int p);                           /* 0 TYPE A: A C E over B D; 1 TYPE B: A B E over C D; 2 CUSTOM */
void shot_set_type(int p, int type);
int shot_slot(int p, int shot);                 /* which of the eight does that shot, 0 A to 4 E; -1: none */
int shot_extra(int p, int n);                   /* the n-th (0 to 2) of the others: those that do a taunt, two shots at once... */
void slot_pad(int p, int slot, int button);     /* that button of the gamepad does what that one of the eight did, and the other way round. The keyboard's stay */
void slot_key(int p, int slot, int key);
void shot_pad(int p, int shot, int button);     /* that button of the gamepad is for that shot, and what it did, for the one that did it. The keyboard's stay */
void shot_key(int p, int shot, int key);

const char *shot_name(int does);
int shot_device(void);                          /* the gamepad of 1P, 0 to 3, or -1: the keyboard. NETPLAY has one player at this PC: if that one is not plugged in, the one there is */

/* what a player presses now, as the fight gets it, also in the menus: the five shots, A to E, a bit each, and */
enum { GOT_START = 0x20, GOT_SELECT = 0x40, GOT_UP = 0x80, GOT_DOWN = 0x100, GOT_LEFT = 0x200, GOT_RIGHT = 0x400 };
unsigned shots_got(int p);                      /* window_slots has the eight buttons themselves */
void shots_start(void);                         /* a page to try them opens: what is down now does not count until it is let go */
void shots_frame(void);                         /* once in each frame of it */
unsigned shots_new(int p);                      /* what is pressed since: shots_got's, and the eight buttons from the bit 16 on */

/* before 0.4.1 the arcade version had buttons of its own: what kofxi.ini had of them, for the first time */
typedef struct SHOTS_OWN { int pad[5], key[5]; } SHOTS_OWN;       /* -1: it says nothing */
int shots_plain(int p);                         /* nothing of this player's is changed but the type */
void shots_adopt(int p, const SHOTS_OWN *own);
#endif
