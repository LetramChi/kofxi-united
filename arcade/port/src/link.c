/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* link.c - see link.h. Each packet begins with "KX" and its kind; what does not is thrown away. */
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#endif
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gekkonet.h"
#include "report.h"
#include "link.h"

#define MOST 1400                       /* of a packet: what goes in one piece through any network */
#define ROOM 256

typedef struct { double at; int n; unsigned char p[MOST]; } PACKET;

static DOORS doors = { -1, -1 };
static NETPLACE rival;
static SEAL seals;                      /* with a line of a room, what goes and comes is closed to others */
static int known, only;                 /* there is a rival; and nobody else is listened to */
static char wrong[100];
static PACKET in[ROOM], late[ROOM];     /* received and not asked for yet; and, in tests, to be sent later */
static int in_n, late_n, bad_late, bad_uneven, bad_lost;
static unsigned long dice = 2463534242UL;

const char *link_error(void) { return wrong; }

static int number(int below)
{
    dice ^= dice << 13; dice ^= dice >> 17; dice ^= dice << 5;
    return below > 0 ? (int)(dice % (unsigned)below) : 0;
}

void link_bad(int a, int b, int c) { bad_late = a, bad_uneven = b, bad_lost = c; }

int link_open(const char *peer, int port)
{
    int alone = peer && (!strchr(peer, ':') || atoi(strchr(peer, ':') + 1) == port) ? port + 1 : port;          /* the two of them may be in one PC */
    const char *why;

    link_close();
    if ((why = line_open(&doors, alone)) && (!peer || (why = line_open(&doors, 0)))) { snprintf(wrong, sizeof wrong, "%s %d", why, port); return 0; }  /* who joins can go out by any */
    known = only = in_n = late_n = 0;
    if (peer) {
        char name[80], *c;
        struct addrinfo how = { 0 }, *who = 0;

        snprintf(name, sizeof name, "%s", peer);
        if ((c = strchr(name, ':'))) *c++ = 0;
        how.ai_family = AF_INET;
        how.ai_socktype = SOCK_DGRAM;
        if (getaddrinfo(name, 0, &how, &who) || !who) { snprintf(wrong, sizeof wrong, "%s is not an address.", name); link_close(); return 0; }
        memset(&rival, 0, sizeof rival);
        memcpy(rival.ip, &((struct sockaddr_in *)who->ai_addr)->sin_addr, 4);
        rival.port = c ? atoi(c) : port;
        freeaddrinfo(who);
        known = 1;
    }
    return 1;
}

void link_take(NETLINE *l)
{
    link_close();
    doors = l->doors, rival = l->to;
    l->taken = 1;
    in_n = late_n = 0;
    known = only = 1;
    seal_start(&seals, l->key, l->host);
}

void link_give(NETLINE *l)
{
    l->doors = doors, l->to = rival, l->taken = 0;
    doors.four = doors.six = -1;
    link_close();
}

void link_close(void)
{
    line_close(&doors);
    memset(&seals, 0, sizeof seals);
}

void link_only(void) { only = known; }

static void out(const unsigned char *p, int n)
{
    unsigned char shut[MOST + SEAL_MORE];
    if (doors.four == -1 || !known) return;
    if (seals.on) n = seal_close(&seals, p, n, shut), p = shut;
    line_send(&doors, &rival, p, n);
}

static void due(void)
{
    double now = late_n ? report_clock() : 0;
    int i;

    for (i = 0; i < late_n; ) if (late[i].at <= now) { out(late[i].p, late[i].n); late[i] = late[--late_n]; } else i++;
}

void link_send(int kind, const void *data, int n)
{
    PACKET k;

    due();
    if (n < 0 || n > MOST - 3) return;
    k.p[0] = 'K', k.p[1] = 'X', k.p[2] = kind;
    memcpy(k.p + 3, data, n);
    k.n = n + 3;
    if (number(100) < bad_lost) return;
    if ((bad_late || bad_uneven) && late_n < ROOM) {
        k.at = report_clock() + bad_late + number(bad_uneven + 1);
        late[late_n++] = k;
    } else out(k.p, k.n);
}

static void hear(void)
{
    due();
    while (doors.four != -1 && in_n < ROOM) {
        PACKET *k = &in[in_n];
        unsigned char shut[MOST + SEAL_MORE];
        NETPLACE from;
        int n = line_receive(&doors, &from, seals.on ? shut : k->p, seals.on ? sizeof shut : MOST);

        if (n < 0) return;
        if (seals.on) {
            if ((n = seal_open(&seals, shut, n, k->p)) < 3 || k->p[0] != 'K' || k->p[1] != 'X') continue;
            rival = from;               /* it is the other one: its router may have given it another port */
        } else {
            if (n < 3 || k->p[0] != 'K' || k->p[1] != 'X') continue;
            if (known && !place_same(&from, &rival) && (only || k->p[2] != 'H')) continue;
            if (!only && k->p[2] == 'H') rival = from, known = 1;           /* whoever says hello */
            if (!known) continue;
        }
        k->n = n;
        in_n++;
    }
}

int link_receive(int kind, void *data, int most)
{
    int i, n;

    hear();
    for (i = 0; i < in_n; i++) {
        if (in[i].p[2] != kind) continue;
        n = in[i].n - 3 < most ? in[i].n - 3 : most;
        memcpy(data, in[i].p + 3, n);
        memmove(in + i, in + i + 1, (--in_n - i) * sizeof *in);
        return n;
    }
    return -1;
}

/* ---- GekkoNet ---- */
static void gekko_out(GekkoNetAddress *to, const char *data, int n) { (void)to; link_send('G', data, n); }

static GekkoNetResult **gekko_in(int *count)
{
    static GekkoNetResult *all[ROOM];
    unsigned char p[MOST];
    int n;

    for (*count = 0; *count < ROOM && (n = link_receive('G', p, sizeof p)) >= 0; ) {
        GekkoNetResult *r = malloc(sizeof *r);
        void *who = malloc(sizeof LINK_PEER), *what = malloc(n + 1);
        if (!r || !who || !what) { free(r), free(who), free(what); break; }
        r->addr.data = memcpy(who, LINK_PEER, sizeof LINK_PEER);
        r->addr.size = sizeof LINK_PEER - 1;
        r->data = memcpy(what, p, n);
        r->data_len = n;
        all[(*count)++] = r;
    }
    return all;
}

void *link_adapter(void)
{
    static GekkoNetAdapter a = { gekko_out, gekko_in, free };
    return &a;
}
