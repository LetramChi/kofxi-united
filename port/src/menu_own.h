/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* menu_own.h - what each version gives the menu (menu.c): it is in its menu_own.c. */
#ifndef PORT_MENU_OWN_H
#define PORT_MENU_OWN_H
#include "options.h"
#include "window.h"
#include "over.h"

/* rows that are only of one version */
typedef struct {
    int page;
    const int *after;                   /* behind that option; 0: at the end of the page, a little apart */
    const char *label, *help;
    void (*go)(void);
} MENU_ROW;
extern const MENU_ROW menu_own_rows[];
extern const int menu_own_count;

const char *menu_own_idle(const OPTION *o, const char **says);          /* why that option does nothing now, and what is seen as its value; 0: it does */
void menu_own_says(const OPTION *o, char *s, int size);                 /* its value, if it is another than the table's */
const char *menu_own_help(const OPTION *o);                             /* its help, if it is another than the table's; 0: that one */
int menu_own_turn(const OPTION *o);                                     /* 1: it has done it, and the menu is closed */
void menu_own_changed(void);                                            /* an option is another: to the game */

const char *menu_own_card(void);                                        /* the one that draws; 0: the processor */
int menu_own_renderer(void);                                            /* options.renderer, as it draws now */
int menu_own_playing(void);                                             /* there is a game to lose */
int menu_own_alone(void);                                               /* there is no other version to go to */
void menu_own_other(void);                                              /* to the other version */
void menu_own_restart(void);
const char *menu_own_news(char *value, int size, const char **help);    /* UPDATES: the row that looks for them */
void menu_own_news_go(void);

int menu_own_waits(void);                                               /* there is something else open */
int menu_own_draw(LAYER *l, int sw, int sh);                            /* 1: it has drawn something of its own, instead of the menu */
int menu_own_frame(int key, unsigned long now, const MOUSE *m, int toggle);     /* the menu is closed: what menu_frame says, or -1: go on */
int menu_own_key(int key, int *step);                                   /* the keys that are only of this version; step: in the pause, one frame to see it. What is left of the key */

void menu_redraw(void);
#endif
