/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* back.h - the last frames, each to be gone back to: what playing online with rollback needs. */
#ifndef PORT_BACK_H
#define PORT_BACK_H

int back_start(int frames);             /* how many frames back it can go. 0: there is no memory */
void back_stop(void);
int back_keep(void);                    /* the moment after a frame. 0: not now, and those there were are forgotten */
int back_held(void);                    /* how many frames back it can go, from the last one kept */
int back_beyond(void);                  /* so many frames could not be kept, the last ones, but it can go back from them. After 12 they are all forgotten */
extern long back_number;                /* what the frame that is kept is called, and */
int back_to_number(long number);        /* the same, to that one */
int back_to(int frames);                /* so many before the last one kept, that is then the last. 0: it does not go so far */
void back_input(void);                  /* before the controls of a frame are read (main.c) */

/* the frame that is being played was played before, or is going to be again: it is neither seen nor heard */
extern int back_quiet;

/* for the textures (ninja.c): this one is about to be written */
extern int back_on;
struct TEX;
void back_texture(struct TEX *t, unsigned long at, unsigned long n);

void back_parts(void (*part)(void *p, unsigned long n));         /* all that is kept, but the game's memory (sys_heap) */

typedef struct { unsigned long frames, pages, most; double bytes, textures, ms, worst; } BACK_COST;
extern BACK_COST back_kept, back_gone;  /* for the tests: what it has taken */

#endif
