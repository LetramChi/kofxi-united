/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* meet.h - a room by internet: the code server (server/kofxi-match) keeps, by its code, how to reach who waits, and tells each of the two how to reach the other one.
 * Nothing of the match goes through it. What waits for others (names, the server) is done in threads; nothing here stops a frame. */
#ifndef PORT_MEET_H
#define PORT_MEET_H
#include "line.h"

enum { MEET_OFF, MEET_ASKS, MEET_OPEN, MEET_FOUND, MEET_NO_NET, MEET_NO_ROOM, MEET_FULL, MEET_VERSION };
/* OPEN: there is a code, and nobody yet. FOUND: meet_places */

void meet_look(const DOORS *d);                 /* how this PC is seen from outside: what both need first */
void meet_host(const char *name, const char *version);
void meet_join(const char *code, const char *name, const char *version);
/* by hand: the addresses go by another way (the hall of a room with turns), and the code server is not asked */
void meet_hand(int host, const char *name, const char *version);
const char *meet_mine(void);                    /* how to reach this PC, once, when it is known; or 0 */
void meet_theirs(const char *lines);
void meet_detach(void);                         /* the room goes on in the server without this */
void meet_again(void);                          /* who came has gone: the room is open again, with its code */
int meet_frame(void);                           /* MEET_*. In each frame */
int meet_packet(const void *p, int n);          /* is it an answer for here? */
const char *meet_code(void);
const char *meet_token(void);                   /* the host's, for the hall (hall.h) */
const char *meet_server(void);
int meet_places(const NETPLACE **to);              /* where the other one may be: how many */
int meet_his(void);                             /* the other one's: 1 strict, 0 ordinary, -1 it is not known */
int meet_strict(void);                          /* this network gives another port to each one it talks to: a direct line is hard */
int meet_fails(void);                   /* there is internet, but the code server has an error */
void meet_told(int how);                 /* hall.c, in each frame of the host's: 1: the server tells when somebody comes, and it is asked only now and then; 2: it has told: ask now; 0: it does not */
void meet_says(char *s, int size);              /* how it goes, for the log. No address is in it */
/* the open rooms: those that anyone may go into, as the code server has them */
typedef struct { char code[8], name[28], from[4], won[8]; int state, set, people; } MEET_ROOM;         /* state: 0 he waits, 1 there are two, 2 they play, won: how the set goes */
void meet_rooms_ask(const char *version);       /* one question */
enum { ROOMS_COME = -1, ROOMS_NOT = -2 };
int meet_rooms(MEET_ROOM *to, int most, int *others);          /* how many, or ROOMS_*: not yet, they cannot be known. others: of other versions of the game */
void meet_rests(int yes, const DOORS *d);       /* they play: nothing is asked; and again, by that port */
void meet_close(void);                          /* the room is taken out of the server */

#endif
