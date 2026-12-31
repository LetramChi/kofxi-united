/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* hall.h - a room for those who watch: a line to the code server (a WebSocket), that passes on what the host says to all of them, and to the host what they say.
 * The two who play do not need it, and nothing of their match waits for it. */
#ifndef PORT_HALL_H
#define PORT_HALL_H

enum { HALL_OFF, HALL_ASKS, HALL_OPEN, HALL_LOST, HALL_NO_NET, HALL_NO_ROOM, HALL_VERSION, HALL_FULL, HALL_SHUT, HALL_REMOVED, HALL_ENDED };
/* LOST: it was open, and it is being tried again. SHUT: the host does not want to be watched */
#define HALL_MOST 8                     /* who watch */
#define HALL_LONG 60000                 /* bytes of what goes at once */

void hall_host(const char *code, const char *token, const char *version);
void hall_watch(const char *code, const char *name, const char *version);
int hall_frame(void);                   /* HALL_* */
void hall_close(void);
/* the host's */
int hall_people(void);
const char *hall_person(int i, int *id);        /* his name */
int hall_came(void);                    /* one that has just come, once each: his number; 0 none */
void hall_remove(int id);               /* and he cannot come back to this room */
void hall_lets(int yes);                /* whether they may come */
void hall_plays(int yes);               /* the two play: nobody else can come to play */
void hall_send(int to, const void *p, int n);   /* to: one of them, or 0: all. Who watches writes to the host, and to does not matter */
int hall_next(int *from, void *p, int most);    /* the next that has come, how long; -1 none */
void hall_back(const void *p, int n);           /* who watches: it was not for whoever took it. It is the next one again */

/* what goes: the first letter says which. S how the room is, T what somebody says; and of the fight, F how it begins, M its buttons, E its end, D it was left (the arcade's replay.c).
 * All of them are of the same version of the program */
enum { HALL_WAITS, HALL_ROOM_IS, HALL_FIGHTS, HALL_BETWEEN };        /* the host is alone; the two are in the room; in a fight; between two */
typedef struct { char letter, name[2][25]; unsigned char set, won[2], ready[2], state, people, number; } HALL_IS;
typedef struct { char letter; unsigned char who; char name[25], text[64]; } HALL_SAYS;       /* who: chat.h */

/* for the arcade version, that is another program inside this one */
typedef struct { int (*people)(void), (*came)(void); void (*send)(int to, const void *p, int n); int (*next)(int *from, void *p, int most); int (*frame)(void); const char *(*person)(int i, int *id); void (*back)(const void *p, int n); } HALL;
extern const HALL hall_here;
extern void (*hall_note)(const char *line);     /* for the log, if there is one: how the line goes */

#endif
