/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* loads.h - NEXT STAGE, the screen before each fight. It was there for as long as the files took: now that is so little that it goes before it is all drawn. With
 * LOADING SCREENS in NORMAL it stays some seconds, or until somebody presses light punch or START. rndload.c, of the two versions, asks. */
#ifndef PORT_LOADS_H
#define PORT_LOADS_H
void port_loads_seen(void);             /* its picture is there from now on */
int port_loads_wait(void);              /* all the files are in. 1: it is not time to go on yet */
#endif
