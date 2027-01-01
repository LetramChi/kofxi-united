/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* united.h - both versions of the game in one program (`ps2/port`'s Makefile). The PS2 version's main menu starts this one,
 * and this one's menu goes back to it. There is one window, the PS2 version's, and one graphics card's device: this one draws with them while it
 * is on. `make -C port united` leaves the whole port in one object, with one name to be seen from outside and nothing else. Alone, the program is as it always was. */
#ifndef PORT_UNITED_H
#define PORT_UNITED_H
#include "line.h"
#include "hall.h"

typedef struct {
    /* the window. Its messages come in a thread of its own; all that is called here, from the game's */
    void *window;                       /* Windows' HWND. Another one after `again` */
    volatile int full;                  /* it is in full screen */
    volatile int pointer;               /* this one's menu is open: the pointer is seen in full screen too */
    void (*full_screen)(int yes);
    void (*shape)(int wide);            /* 4:3 or 16:9 */
    void (*title)(const char *text);    /* the text stays there */
    int (*closing)(void);               /* the player closes it */
    int (*message)(unsigned msg, unsigned a, long b);       /* this one's: what Windows says, in the window's thread. 1: it is for nobody else */
    /* who draws in it */
    int drawing;                        /* DRAW_... of gpu.h */
    void *device, *sdl;                 /* SDL's device and window, with Vulkan and Direct3D 12 */
    void (*again)(int stopped, int renderer, int card);     /* the player wants another one, or it has stopped: all of this is new afterwards */
    void (*let_go)(void);               /* this one's: the card goes, and with it all that was made there */
    void (*sized)(int w, int h);        /* the window's size, before each picture of SDL's */
    void (*present)(int how);           /* options.present */
    void (*dots)(const unsigned long *dots, int w, int h);  /* a whole picture made by the processor */
    void (*shown)(void);                /* there has been a picture */
    int (*find)(const char *name, unsigned long *sector, unsigned long *size);          /* the PS2 disc's files, as "DATA/PLA/0000.UNI". 0: not there */
    int (*read)(unsigned long sector, unsigned long n, void *to);                       /* its sectors */
    int (*save)(const char *text);      /* the options, as they are written, go to kofxi.ini, which is of both, without the game waiting */
    void (*saved)(void);                /* before reading it: what is on its way is there */
    NETLINE *net;                          /* a match online: the line of the room, with the other player at the other end; 0: there is none */
    const char *name;                   /* the player's */
    int set;                            /* options.set */
    char said[160];                     /* why it ended, or did not begin; "": the players chose to */
    const char *replay;                 /* a fight that is kept, to be seen: then the player goes back. 0: there is none */
    const HALL *hall;                   /* who watches the match online, and who writes in it. begins: a fight of others, that is seen as it is played: how it begins, */
    const void *begins;                 /* and the rest comes by the hall; 0: there is none. room: who plays, and the set */
    int begins_n;
    const HALL_IS *room;
    double left __attribute__((aligned(8)));        /* when he chose to come, by report_clock. 0: not measured */
    int only_ready;                     /* it only gets its files, if they are not there */
    int people;                         /* the PS2 version's files are there */
    int alone;                          /* the player asked for this one in the command line: it does not offer to go to the other */
    /* UPDATES, of this program. What its row says: its name, and what is beside it and under the menu */
    const char *(*news)(char *value, int size, const char **help);
    int (*news_go)(void);               /* the row is chosen. 1: the new version is there, for start_new */
    void (*start_new)(void);            /* it comes back only if that does not start. This one's options are to be saved before */
} UNITED;

/* 0: the player goes back to the PS2 version; otherwise why it could not start, and "" is that he did not want to */
const char *atomiswave_run(UNITED *with);

/* the rest is for the port's own files */
#ifdef KOFXI_UNITED
#define FOLDER_DATA "data/atomiswave"
#define FOLDER_GUEST FOLDER_DATA "/guest"
#define FOLDER_SAVES "saves/atomiswave"
extern UNITED *united;
void board_save(void);
void united_leave(void);                /* to the PS2 version. When the player comes back this one starts again */
void united_new(void);                  /* the new version of the program starts, and this one ends */
void window_hide(void);
void window_again(void);
#else
#define FOLDER_DATA "data"
#define FOLDER_GUEST "guest"
#define FOLDER_SAVES "saves"
#endif
#endif
