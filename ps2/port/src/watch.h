/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* watch.h - REPLAYS, in the game's main menu: the fights that are kept. They are seen in the version they were played in, the arcade's; then the list comes back.
 * It is a page of netplay.c, which has what is common: how the pages come and go, what is pressed, and the button to leave. */
#ifndef PORT_WATCH_H
#define PORT_WATCH_H

typedef struct { int up, down, less, more, ok, back, out, clears; int click; } PRESSED;       /* clears: to delete. out: EXIT, with the mouse */
void watch_open(void);                  /* what there is now */
int watch_frame(const PRESSED *now);    /* 0 it goes on, 1 out of it; 2 something has changed: it is drawn again */
void watch_draw(void);
int watch_exits(void);                  /* he is at EXIT */
void watch_back(const char *said);      /* the fight has been seen, or could not be: why, or "" */

/* netplay.c's */
int netplay_mouse(float x, float y, float w, float h);  /* it is there, in 960 x 720 */
void page_head(const char *s);
void page_foot(const char *s);

/* the window's */
void window_replay(const char *file);   /* to the arcade version, to see that one; it comes back in watch_back */
#endif
