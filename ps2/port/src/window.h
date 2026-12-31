/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* window.h - what the window gives the menu: keys, gamepads, and the mouse, that is only for the menu of F1 and the notice of a new version. */
#ifndef PORT_WINDOW_H
#define PORT_WINDOW_H

enum { KEY_BACKSPACE = 0x08, KEY_ENTER = 0x0D, KEY_ESC = 0x1B, KEY_LEFT = 0x25, KEY_UP, KEY_RIGHT, KEY_DOWN, KEY_DELETE = 0x2E, KEY_F1 = 0x70, KEY_F4 = 0x73, KEY_F5, KEY_F6, KEY_F7, KEY_F8, KEY_F9 = 0x78, KEY_F10 = 0x79, KEY_F12 = 0x7B };
typedef struct { int x, y, left, right, wheel; } MOUSE;  /* in the window's dots; what was pressed since the last time */
void window_mouse(MOUSE *m);
void window_cursor(int menu);               /* the menu needs the pointer */
int window_key(void);                       /* the next key pressed, as Windows numbers them, or 0 */
void window_key_name(int key, char *s, int size);
#define STICK_GOES (6400 + 3200 * options.dead_zone)            /* of 32767 */
extern unsigned char window_slots[2];       /* and which of the eight buttons of shots.h, a bit each */
extern unsigned window_pressed[2];          /* what each player presses, the console's bits, also while the menu is open */
unsigned long window_pad(int n);            /* what is held on gamepad n: PAD_* */
void window_apply(void);                    /* the options about the window have changed */
void window_again(void);                    /* the game starts from the beginning, in the same window */
void window_other(void);                    /* the program that is now in this one's place (update.c) starts, and this one ends with it. It only comes back if it could not */
void window_arcade(void);                   /* the arcade version: this program ends */
int window_png(unsigned long *dots, int w, int h);  /* the picture in overlays, over all of it; 0: there is none */
const char *window_card(void);              /* which one draws; 0: the processor */
int window_renderer(void);                  /* options.renderer when it started */
double window_clock(void);                  /* milliseconds */

#endif
