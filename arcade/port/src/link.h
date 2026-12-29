/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* link.h - what goes between two PCs: one UDP port, for the greeting (net.c) and for GekkoNet. */
#ifndef PORT_LINK_H
#define PORT_LINK_H
#include "line.h"

/* peer: "address:port", or 0 to wait for whoever comes. 0: it cannot be */
int link_open(const char *peer, int port);
void link_take(NETLINE *l);                /* or one that a room has: closed to others, and with the other player already there */
void link_give(NETLINE *l);             /* and back to the room, open */
void link_close(void);
const char *link_error(void);
void link_send(int kind, const void *data, int n);      /* to the other player. kind: a letter */
int link_receive(int kind, void *data, int most);       /* the next one of that kind, or -1. Those of another wait for who asks for them */
void link_only(void);                   /* from now on only from who has answered: the other player is known */
void *link_adapter(void);               /* for GekkoNet, a GekkoNetAdapter: 'G' */
#define LINK_PEER "rival"               /* and the other player's address, for it */
void link_bad(int late, int uneven, int lost);          /* tests: each packet so many ms later, up to so many more, and so many of each hundred lost */

#endif
