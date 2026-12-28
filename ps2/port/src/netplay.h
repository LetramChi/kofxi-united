/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* netplay.h - NETPLAY, in the game's main menu. The match is played in the arcade version. */
#ifndef PORT_NETPLAY_H
#define PORT_NETPLAY_H
#include "line.h"

void netplay_open(void);                /* the menu goes to it */
void netplay_replays(void);             /* or to REPLAYS (watch.c) */
int netplay_on(void);                   /* it is seen: the keys and the gamepads are for it */
void netplay_input(int key, unsigned long pads, int x, int y, int click, int back);     /* what was pressed in this frame; the mouse, in the window's dots, or x -1 */
int netplay_frame(void);                /* each frame of the game's: 0 it goes on; 1 back to the main menu; 2 to PRACTICE, and the room stays open */
void netplay_behind(void);              /* each frame, everywhere: the room that waits */
void netplay_forget(void);
int netplay_dim(void);                  /* a page over the menu: what is behind goes dark */
int netplay_cursor(void);               /* for the wheel of the menu, that points at something else each time */
void netplay_over(int gx, int gy, int gw, int gh);      /* over the game's picture */
void netplay_back(const char *said);    /* the match has ended, or could not begin: why, or "" */

/* the window's (window_win32.c) */
void window_match(const NETLINE *line, const char *name, int set);     /* to the arcade version, by the line of the room */
void window_match_ready(void);          /* the arcade version's files, from the player's */
int window_match_there(void);           /* they are there already */
void window_copy(const char *text);     /* the clipboard */
int window_paste(char *text, int size);
#define KEY_PASTE 0x156
#define KEY_TYPED 0x200                 /* and the letter: only while netplay_types() */
int netplay_types(void);

#endif
