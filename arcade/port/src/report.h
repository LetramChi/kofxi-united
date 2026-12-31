/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* report.h - kofxi.log: the PC, the options, each fight and each slow moment, with what it took so long. */
#ifndef PORT_REPORT_H
#define PORT_REPORT_H

enum { SPENT_GAME, SPENT_SOUND, SPENT_CARD, SPENT_FILES, SPENT_OTHER, SPENT };       /* what the time of a frame goes to */

double report_clock(void);              /* milliseconds */
void report_start(void);                /* the options and the PC */
const char *report_version(void);
void report_note(const char *format, ...);      /* a line with the time of day */
void report_file(const char *name, double from);        /* reading it has taken since then; 0: the last one goes on */
void report_missing(const char *name);  /* the game has asked for a file that is not there */
void report_spent(int what, double from);
void report_drawn(double from);          /* the same, for a picture drawn in the middle of the game's work */
void report_frame(void);                /* a frame has been shown, and waited for */
void report_comes(double from);         /* the player has chosen to come from the PS2 version, at that time: the log says how long each part takes until something is seen */
void report_step(const char *what);     /* that part has ended */
void report_rest(void);                 /* the game was waiting (the menu): that time does not count */
void report_end(void);

#endif
