/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* skills.h - the game's skill list, in the language of LANGUAGE and with the letters of the size of the window. */
#ifndef PORT_SKILLS_H
#define PORT_SKILLS_H

int port_skills(const unsigned short *page);    /* the game (command_list_page_draw) is going to draw that page: 1, it is not to */
void skills_frame(void);
void skills_over(int gx, int gy, int gw, int gh);

#endif
