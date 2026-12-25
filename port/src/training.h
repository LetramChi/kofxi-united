/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* training.h - the options of TRAINING and those of GAME that change the match. Most of them are SNK's own
 * debug switches, that the game still has. */
#ifndef PORT_TRAINING_H
#define PORT_TRAINING_H

void training_frame(void);              /* before the game's frame: the switches and the bars */
void training_input(void);              /* after the controls are read */
int training_changes(void);             /* an option makes the fight another one: it is not to be kept */
int training_on(void);                  /* somebody is practising: some option of TRAINING or DUMMY that changes the fight, or shows it closely */
int training_people(void);              /* a bit for each side a person plays */

/* times: hits and throws; left: frames to show it, if the game does not write HIT COMBO; signed_: it has written it;
 * lower: the game has written COUNTER! under HIT COMBO, and this goes under both. hidden: SUPERCANCEL and DREAMCANCEL go across the screen */
typedef struct { int damage, stun, times, left, signed_, lower, hidden; } COMBO;
extern COMBO combo[2];                  /* what each side's last combo took */

/* the boxes of the picture, in its dots (640 x 480) */
enum { BOX_PUSH, BOX_HURT, BOX_GUARD, BOX_THROW, BOX_ATTACK, BOX_KINDS };
#define SHOWN_BOXES 128
#define SHOWN_CROSSES 18
typedef struct { short x0, y0, x1, y1; int kind; } AREA;
typedef struct { int boxes, crosses; AREA box[SHOWN_BOXES]; short cross[SHOWN_CROSSES][2]; } SHOWN;
extern SHOWN shown;
void training_look(void);               /* the game has drawn a frame: takes them */

/* what each version does in its own way: only.c */
typedef struct { int combo[2], counter[2], across; } FIGHT_SIGNS;      /* HIT COMBO and COUNTER! are there, on each side; SUPERCANCEL or DREAMCANCEL */
void game_signs(FIGHT_SIGNS *to);       /* of the frame just drawn. 0: there is no fight */
void game_input(void);                  /* the last thing over what is pressed */
#endif
