/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* update.h - a new version of this program, from its own page of releases (update.c). All of it goes in a thread: nothing here waits. */
#ifndef PORT_UPDATE_H
#define PORT_UPDATE_H

enum { UPDATE_NOTHING, UPDATE_ASKS, UPDATE_LATEST, UPDATE_THERE, UPDATE_LOADS, UPDATE_READY, UPDATE_FAILED };
enum { UPDATES_OFF, UPDATES_ASK, UPDATES_AUTOMATIC };      /* options.updates */

void update_begin(void);                /* as the program starts */
void update_look(void);                 /* is there a new one? */
void update_load(void);                 /* get it, and put it in the place of this one. It is the one that starts next time */
int update_newer(void);                 /* there is a newer one: NETPLAY is only for who has the last */
void update_netplay(void);              /* he goes to NETPLAY: asked again if it was not, or long ago; with UPDATES in OFF too */
int update_state(void);
int update_done(void);                  /* of 100 */
const char *update_version(void);       /* "0.2.2" */
int update_number(void);                /* the same, in one number: for options.skipped */
#ifdef _WIN32
const unsigned short *update_program(void);     /* its whole name: wchar_t of Windows */
#else
const char *update_file(void);          /* what has to be run to have it */
#endif
const char *update_why(void);           /* it failed */

#endif
