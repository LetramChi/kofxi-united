/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* united.h - both versions of the game in one program (`ps2/port`'s Makefile). The PS2 version's main menu starts this one
 * in the same place of the screen, and this one's menu goes back to it. `make -C port united` leaves the whole port in one object,
 * with these two names to be seen from outside and nothing else. Alone, the program is as it always was. */
#ifndef PORT_UNITED_H
#define PORT_UNITED_H
#include "line.h"

typedef struct {
    void *place;                        /* Windows' WINDOWPLACEMENT, of the window to be in the place of; 0: there is none. It has the last one after */
    int full;                           /* it is in full screen. And after */
    void (*shown)(void);                /* this one's window has its picture: the other can go */
    int (*find)(const char *name, unsigned long *sector, unsigned long *size);          /* the PS2 disc's files, as "DATA/PLA/0000.UNI". 0: not there */
    int (*read)(unsigned long sector, unsigned long n, void *to);                       /* its sectors */
    int (*save)(const char *file);      /* the options, written in that file, go to kofxi.ini, which is of both */
    NETLINE *net;                          /* a match online: the line of the room, with the other player at the other end; 0: there is none */
    const char *name;                   /* the player's */
    int set;                            /* options.set */
    char said[160];                     /* why it ended, or did not begin; "": the players chose to */
    const char *replay;                 /* a fight that is kept, to be seen: then the player goes back. 0: there is none */
    int only_ready;                     /* it only gets its files, if they are not there */
    int people;                         /* the PS2 version's files are there */
    void *window;                       /* its window, while it goes: all in black, until window_gone */
    int circle;                         /* its CONFIRM BUTTON: circle says yes, and cross goes back */
} UNITED;

/* 0: the player goes back to the PS2 version; otherwise why it could not start, and "" is that he did not want to */
const char *atomiswave_run(UNITED *with);
void window_gone(void);                 /* the PS2 version has its picture again: this one's window is not seen any more */

/* the rest is for the port's own files */
#ifdef KOFXI_UNITED
#define FOLDER_DATA "data/atomiswave"
#define FOLDER_GUEST FOLDER_DATA "/guest"
#define FOLDER_SAVES "saves/atomiswave"
extern UNITED *united;
void board_save(void);
void united_leave(void);                /* to the PS2 version. When the player comes back this one starts again */
void window_hide(void);
void window_again(void);
#else
#define FOLDER_DATA "data"
#define FOLDER_GUEST "guest"
#define FOLDER_SAVES "saves"
#endif
#endif
