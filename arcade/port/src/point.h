/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* point.h - the training point: a moment of the game that is kept, to go back to it. */
#ifndef PORT_POINT_H
#define PORT_POINT_H

int point_keep(void);                   /* 0: not now */
int point_back(void);                   /* 0: there is none, or not now */
void point_forget(void);                /* the board starts again */
void point_frame(void);                 /* each frame, when the game has finished with it: the keys and the button */
extern int point_held;                  /* somebody holds the gamepad's button for it */

/* and any other one, as the replays have them. base: another point, of the same fight, that will be there as long as this
 * one: only what is not as it was there takes memory */
typedef struct MOMENT MOMENT;
MOMENT *point_new(const MOMENT *base);    /* 0: not now */
int point_go(const MOMENT *p);
void point_free(MOMENT *p);
unsigned long point_bytes(const MOMENT *p);

/* a piece of memory, kept in pages */
typedef struct { unsigned long n, bytes; unsigned char **page, *whole; } PIECE;
int piece_keep(PIECE *k, const void *p, unsigned long n, const PIECE *base);
void piece_back(const PIECE *k, void *p);
int piece_same(const PIECE *k, const void *p);
void piece_free(PIECE *k, const PIECE *base);

/* What there is to keep. Each file tells its own variables, always in the same order: `part` copies them, one way or
 * the other. What is more than variables has its own three calls. */
typedef void PART(void *p, unsigned long n);
void sys_state(PART *part, int keep);   /* sys.c: the game's memory, the random numbers and the clock */
void sys_rest(PART *part);              /* all of that but the game's memory, */
unsigned char *sys_heap(unsigned long *n);      /* that is here, up to the furthest it has ever been given */
long sys_written(const unsigned long **at);     /* the pages of it written since the last time this was asked; -1: it is not known */
extern int sys_watched;                 /* Windows does say it */
void sys_unknown(void);                 /* the next time, all of them */
void point_parts(PART *part);           /* point.c: the variables of the game and the port, without the game's memory */
int point_can(void);                    /* there is a fight, and no work half done */
void ninja_state(PART *part);           /* ninja.c */
void *ninja_keep(const void *base, unsigned long *bytes);       /* the textures. bytes 0: which they are, and not what is in them */
void ninja_back(const void *kept);
void ninja_let_go(void *kept, const void *base);
void *sound_keep(int exact);            /* sound.c. exact: it goes on as it was; if not, going back is in silence, and the music goes on */
int sound_loading(void);
void sound_back(const void *kept);
void sound_let_go(void *kept);
void training_state(PART *part);
void board_state(PART *part);
void text_state(PART *part);
int files_open(void);                   /* files.c: the game is reading one */
void files_restart(void);               /* and all of them are closed */

#endif
