/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* window.h - the window, the clock and the controls of each system. */
#ifndef PORT_WINDOW_H
#define PORT_WINDOW_H

#include <stdio.h>

int window_open(void);                  /* 0: this build has none */
void window_show(void);                 /* gfx_screen, then wait for the next frame's time */
int window_sound(const short *data, int n);      /* plays n pairs of samples; how many more (or fewer) next time */
void window_input(void);                /* fills port_pad, port_switch and port_coin; closing it ends the program */
extern int window_passes;               /* what is held now is for the game, although there was a menu */
extern int window_paused;               /* the menu is open: what is pressed is for it */
void window_apply(void);                /* the options about the window have changed */

void window_system(char *s, int size);   /* the PC, for the log */
void window_error(const char *text);     /* before leaving: something is missing */

extern int window_can_pick;             /* there is a window to choose a file with */
enum { PICK_ROM, PICK_ISO };
FILE *window_pick(int what);            /* the player chooses the ROM set, or the PS2 disc's image: open, or 0 */
void window_rest(void);                 /* a moment for the others: who reads files that nobody is waiting for */
int window_ask(const char *text);       /* yes or no */

/* for the menu */
enum { KEY_BACKSPACE = 0x08, KEY_ENTER = 0x0D, KEY_ESC = 0x1B, KEY_LEFT = 0x25, KEY_UP, KEY_RIGHT, KEY_DOWN, KEY_DELETE = 0x2E, KEY_F1 = 0x70, KEY_F4 = 0x73, KEY_F5, KEY_F6, KEY_F7 = 0x76, KEY_F8, KEY_F9, KEY_F10 = 0x79, KEY_F12 = 0x7B };
typedef struct { int x, y, moved, left, right, wheel; } MOUSE;  /* in the window's dots; what was pressed since the last time */
void window_mouse(MOUSE *m);
void window_cursor(int menu);           /* the menu needs the pointer */
int window_png(unsigned long *dots, int w, int h);      /* the player's picture, filling that; 0: there is none */
int window_key(void);                   /* the next key pressed, as Windows numbers them, or 0 */
void window_key_name(int key, char *s, int size);
unsigned long window_lever(int player, unsigned long b);        /* main.c: of two opposite directions, what the game gets */
#define STICK_GOES (6400 + 3200 * options.dead_zone)            /* of 32767 */
extern unsigned char window_slots[2];    /* and which of the eight buttons of shots.h, a bit each */
extern unsigned long window_pressed[2]; /* what each player presses, also while the menu is open */
unsigned long window_pad(int n);        /* what is held on gamepad n: PAD_* */

#endif
