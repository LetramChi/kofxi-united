/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* system.h - what the port's own files share. */
#ifndef PORT_SYSTEM_H
#define PORT_SYSTEM_H

extern unsigned long port_frames;       /* frames shown so far */
extern int port_nested;                 /* this one is of a wait in the middle of the game's work, and not of its main loop */
extern int port_clock_step, port_same_seed;
unsigned long sys_seed(void);           /* sys.c: where the random numbers are, */
unsigned long sys_clock(void);          /* and the game's clock, in frames */
void sys_random(unsigned long seed, unsigned long clock);
extern const char *port_data;           /* the folder with the cartridge's files */
void files_keep(void);                  /* files.c: the voices, in memory */
unsigned long port_crc32(const unsigned char *p, unsigned long n);
extern int cart_new;                    /* cart.c: the data folder has just been made */
#include <stdio.h>
const char *cart_prepare(void);         /* makes it from kofxi.zip if it is not there; 0, or what is wrong */

void restart_run(void (*game)(void));   /* restart.c: runs it, and again after each restart() */
void restart(void);

long port_missing(const char *name, int *seen);
int port_ps2(void);                     /* guest.c: whether the PS2 version's characters are in the game, */
int port_ps2_there(void);               /* and whether they could be */
void guest_mend(void);                  /* disc.c: puts a folder of an earlier version up to date */
int guest_add(void);                    /* the player chooses the disc's image, and they are made from it. 1: they are there */
const char *disc_read(FILE *f);         /* disc.c: the folder "guest" out of the PS2 disc's image; 0, or what is wrong */
void guest_offer(void);                 /* the first time */
void files_again(void);                 /* files.c: there is a new folder */
void port_input(void);                  /* once a frame: fills port_pad and port_system */

/* what is held, with the board's bits: 1 up, 2 down, 4 left, 8 right, 0x10-0x100 the five
 * buttons, 0x8000 start */
extern unsigned long port_pad[4];
extern unsigned long port_coin[2];      /* coins on their way to each chute */
extern unsigned long port_switch;       /* the operator's switches held */
#define SWITCH_TEST    0x4000
#define SWITCH_SERVICE 0x2000

#endif
