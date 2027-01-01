/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* desk.h - Linux: what SDL gives to the windows of the two versions (window_sdl.c of each one): the keys, the sound, the picture put together by the
 * processor, and what has to be said or asked for before there is a game. A gamepad is enough for all of it: a Steam Deck may have nothing else. */
#ifndef PORT_DESK_H
#define PORT_DESK_H
#ifdef WITH_SDL

/* the keys have Windows' numbers in the options and in the menu */
int desk_key(int scancode);                     /* SDL's, as Windows numbers it, or 0 */
int desk_held(int key);
void desk_key_name(int key, char *s, int size);

/* a queue of sound. waiting: how many frames of n samples there still were */
int desk_sound_open(int rate);
int desk_sound_waiting(int n);
void desk_sound_put(const short *data, int n);  /* 0: silence */

/* the game's picture and what goes over it (over.h), into `to`, of w x h dots. red_first: the picture's bytes are R, G, B */
void desk_mix(unsigned long *to, int w, int h, const void *picture, int wide, int high, const int part[4], int red_first, int smooth, int x, int y, int gw, int gh);
int desk_png(unsigned long *dots, int w, int h);        /* the player's picture, in overlays, filling that */

/* in the window, alone in it: they come back when the player has said */
int desk_ask(const char *text, const char *yes, const char *no);        /* no 0: there is only one thing to say */
int desk_pick(const char *text, const char *end, char *path, int size); /* a file, whose name ends so */
void desk_says(const char *text, const char *small, int percent);       /* only shows it */

int desk_console(void);                         /* Steam Deck, or something like it: a gamepad, one window, and no more */
void desk_icon(void *window);
void desk_libraries(void);                      /* those of 32 bits that SDL opens and this system does not have: the ones that come with the program */

/* what the PS2 version's window says to the arcade version (united.h, message) */
enum { DESK_KEY, DESK_LETTER, DESK_TYPES, DESK_SIZE, DESK_MOVES, DESK_CLICK, DESK_WHEEL };       /* TYPES: is it writing? */

/* each version's */
void desk_size(int *w, int *h);
void desk_show(const unsigned long *dots, int w, int h);
int desk_look(void);                            /* what is pressed, anew. 0: the window is being closed */

#endif
#endif
