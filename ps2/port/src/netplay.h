/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* netplay.h - NETPLAY, in the game's main menu. The match is played in the arcade version. */
#ifndef PORT_NETPLAY_H
#define PORT_NETPLAY_H
#include "line.h"

int netplay_first(void);                /* he is in its first page, with no room */
void netplay_shut(void);                /* and back to the menu from it */
void netplay_open(void);                /* the menu goes to it */
void netplay_replays(void);             /* or to REPLAYS (watch.c) */
int netplay_on(void);                   /* it is seen: the keys and the gamepads are for it */
void netplay_input(int key, unsigned long pads);     /* what was pressed in this frame */
int netplay_frame(void);                /* each frame of the game's: 0 it goes on; 1 back to the main menu; 2 to PRACTICE, and the room stays open */
int netplay_wakes(void);                /* while the game stands still, in the menu or the pause: the room goes on. 1: a match begins */
void netplay_behind(void);              /* each frame, everywhere: the room that waits */
void netplay_forget(void);
int netplay_dim(void);                  /* a page over the menu: what is behind goes dark */
int netplay_cursor(void);               /* for the wheel of the menu, that points at something else each time */
void netplay_over(int gx, int gy, int gw, int gh);      /* over the game's picture */
void netplay_back(const char *said, const NETLINE *l);  /* the match has ended, or could not begin: why, or ""; and the line it leaves, or 0 */
void netplay_watched(const char *said); /* the fight that was seen has ended */
int netplay_comes(void);                /* for the main menu: 1, it goes to NETPLAY by itself */
void window_watch(const void *begins, int n, const void *room);      /* to the arcade version, to see that fight */

/* the window's (window_win32.c) */
void window_match(const NETLINE *line, const char *name, int set);     /* to the arcade version, by the line of the room */
int window_match_begins(void);          /* window_match was called, and it has not gone yet */
void window_match_ready(void);          /* the arcade version's files, from the player's */
int window_match_there(void);           /* they are there already */
void window_copy(const char *text);     /* the clipboard */
int window_paste(char *text, int size);
#define KEY_PASTE 0x156
#define KEY_TYPED 0x200                 /* and the letter: only while netplay_types() */
int netplay_checks(void);               /* BUTTON CHECK is seen */
int netplay_types(void);
int netplay_letters(void);              /* a name or a room's code: each key is its letter, and not what it does in the menus */

#endif
