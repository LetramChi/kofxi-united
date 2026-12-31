/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* menu.h - the menu (F1), the keys that change something at once, and the notices: the same in the two versions. */
#ifndef PORT_MENU_H
#define PORT_MENU_H

int menu_frame(void);                   /* after each picture: 1, the game waits (the menu is open, or the pause) */
int menu_is_open(void);
void menu_shut(void);
void menu_open(void);                  /* as F1 does: the game asks for it, in GAME OPTION */
void menu_notice(const char *what, const char *value);  /* over the game, for a moment */
void menu_draw(int sw, int sh);         /* in over[OVER_MENU] */

#ifndef OF_ARCADE
const char *menu_news(char *value, int size, const char **help);    /* UPDATES, for the arcade version's menu too: united.h */
int menu_news_go(void);
#endif
#endif
