/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* net.c - see net.h.
 *
 * Both boards start with the same options, the ones of here and not the player's, with their battery memory empty, and with the random numbers and
 * the clock of the one who waits: nothing has to be sent but that. The first task of the game goes straight to the character select, and from there on
 * each frame has the buttons GekkoNet says.
 *
 * In a fight what the other one does is guessed, and if it was not so the game goes back (back.c). Out of it, where the game reads files and does
 * its work in pieces, nothing is guessed: the frame waits for the buttons, and for them to be there in time the buttons have a longer delay, that
 * nobody feels in a menu. The fight has its own. How many frames can be guessed follows how many there are to go back to. */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "gekkonet.h"
#include "system.h"
#include "options.h"
#include "replay.h"
#include "portraits.h"
#include "report.h"
#include "window.h"
#include "same.h"
#include "back.h"
#include "link.h"
#include "net.h"
#include "version.h"
#include "release.h"
#include "talk.h"
#include "buttons.h"

#define HELLO 33                        /* ms from one hello to the next: eight pings are measured, so it is what the greeting takes */
#define PROTO 3
#define NAME_LONG 24                    /* room.h: ROOM_NAME */
#define PADS 0x81FF                     /* START, the lever and the five buttons */
#define ALONE 12000                     /* ms without the other one: it has gone */

extern unsigned char g_screen_limits[2336], g_teams[4][504];
void board_alone(int on);               /* board.c: the battery memory, empty; and the player's again */
void event_opens(void *task);           /* event.c */
int port_ps2_there(void);

NET net = { 7845, 0, -1, 7 };
unsigned long net_random, net_frames, net_fault;
const char *net_file, *net_my_name;
NETLINE *net_line;
int net_set = -1;
const HALL *net_hall;
int net_fast = 1;

static enum { OFF, MEETS, STARTS, PLAYS, GONE } state;
static int me;                          /* 0 the one who waits */
static char says[160];
static OPTIONS mine;                    /* the player's */
static GekkoSession *session;
static GekkoGameEvent **events;
static int events_n, event;
static long at;                         /* the last frame that has been played */
static unsigned short pads[2];
static int leaves, sure = 1;            /* sure: no frame up to this one has been guessed */

void net_leaves(void) { leaves = state == PLAYS; }
static int delay, steady, fights;               /* frames that could be kept, without a break */
static unsigned long *sums, sums_room;
static struct { unsigned long backs, frames, most, waits, changes; double waited, longest, ahead; unsigned long n; } told;

/* what the one who waits says */
typedef struct { unsigned long proto, build, seed; int ps2, delay, calm, stage, language, event_time, set; char name[2][28]; double stamp __attribute__((aligned(8))); } TERMS;       /* names: ROOM_NAME letters, and a 0 */
static TERMS terms;

static void closes(void);
int net_on(void) { return state >= STARTS; }
static double heard;                    /* the last time, in the greeting */
int net_greets(void) { return state == MEETS && heard && report_clock() - heard < 500; }
const char *net_name(int i) { return net_on() && terms.name[i][0] ? terms.name[i] : 0; }
long net_at(void) { return at; }
unsigned long net_seed(void) { return terms.seed; }
int net_side(void) { return me; }
int net_gone(void) { return state == GONE; }
int net_plays(void) { return state == PLAYS; }
const char *net_says(void) { return says; }

static unsigned long build(void)        /* the same program: made of the same source, in Windows or in Linux */
{
    const char *p = SOURCE RELEASE;
    unsigned long sum = 2166136261UL;
    for (; *p; p++) sum = (sum ^ (unsigned char)*p) * 16777619UL;
    return sum;
}

static int is_letter(char c) { return (c >= ' ' && c <= '~') || (unsigned char)c > 0xA0; }       /* what a name may have: those of Spanish too */

/* ---- the greeting ----
 * H hello, from who comes, again and again; W the terms, that come back in R: so the ping is known. With it, S: these are the last ones; A: agreed */
int net_meet(void)
{
    static double sent, began, pings[16];
    static int n, middle;
    double now = report_clock();
    TERMS t;
    int i, k;

    if (state == OFF) {
        if (net_line) link_take(net_line);
        else if (!link_open(net.peer, net.port)) { snprintf(says, sizeof says, "%s", link_error()); return -1; }
        me = net_line ? !net_line->host : net.peer != 0;
        memset(&terms, 0, sizeof terms);
        terms.proto = PROTO;
        terms.build = build();
        terms.ps2 = port_ps2_there() && options.ps2;
        terms.stage = options.stage;
        terms.language = options.language;
        terms.event_time = options.event_time;
        terms.set = net_set >= 0 ? net_set : options.set;
        for (i = k = 0; net_my_name && net_my_name[i] && k < NAME_LONG; i++) if (is_letter(net_my_name[i])) terms.name[me][k++] = net_my_name[i];
        terms.seed = net_random ? net_random * 2654435761UL : (unsigned long)time(0) * 2654435761UL ^ (unsigned long)(now * 1000);
        state = MEETS;
        sent = n = middle = 0;
        began = now;
        heard = 0;
        leaves = 0;
        snprintf(says, sizeof says, me ? "CONNECTING" : "WAITING");
    }
    if (me) {
        if (now - sent > HELLO) link_send('H', &terms, sizeof terms), sent = now;
        while (link_receive('W', &t, sizeof t) == sizeof t) {
            if (t.proto != PROTO || t.build != terms.build) { snprintf(says, sizeof says, "THE OTHER PLAYER HAS ANOTHER VERSION"); return -1; }
            link_send('R', &t, sizeof t);
            heard = now;
        }
        if (link_receive('S', &t, sizeof t) != sizeof t) return 0;
        t.ps2 = t.ps2 && terms.ps2;     /* it says so already */
        t.name[0][NAME_LONG] = t.name[1][NAME_LONG] = 0;
        terms = t;
        for (i = 0; i < 3; i++) link_send('A', &terms, sizeof terms);
    } else {
        if (link_receive('A', &t, sizeof t) != sizeof t) {
            while (link_receive('H', &t, sizeof t) == sizeof t) {
                heard = now;
                terms.ps2 = terms.ps2 && t.ps2;
                memcpy(terms.name[1], t.name[1], sizeof terms.name[1]);
                link_only();
                terms.stamp = now;
                if (n < 16) link_send('W', &terms, sizeof terms);
                if (t.proto != PROTO || t.build != terms.build) { snprintf(says, sizeof says, "THE OTHER PLAYER HAS ANOTHER VERSION"); return -1; }
            }
            while (link_receive('R', &t, sizeof t) == sizeof t) if (n < 16) {
                double ping = now - t.stamp;
                for (i = n++; i > 0 && pings[i - 1] > ping; i--) pings[i] = pings[i - 1];
                pings[i] = ping;
            }
            if (n < 8 || now - sent < 50) return 0;
            sent = now;
            middle = k = (int)pings[n / 2];
            terms.delay = net.delay >= 0 ? net.delay : k <= 45 ? 0 : k <= 100 ? 1 : k <= 160 ? 2 : 3;
            terms.calm = (int)((k / 2 + (pings[n - 1] - pings[0]) / 2 + 8) / 16.7) + 2;
            if (terms.calm > 12) terms.calm = 12;
            if (terms.calm < terms.delay) terms.calm = terms.delay;
            snprintf(says, sizeof says, "PING %d, DELAY %d", k, terms.delay);
            link_send('S', &terms, sizeof terms);
            return 0;
        }
        n = 0;
    }
    link_only();
    for (i = 0; i < 2; i++) for (k = 0; k < (int)sizeof terms.name[i]; k++) if (k >= NAME_LONG || !is_letter(terms.name[i][k])) terms.name[i][k] = 0;
    {
        static int told_so;
        if (!told_so) told_so = 1, atexit(closes);
    }

    /* the options of both */
    mine = options;
    options_defaults(DUMMY);
    options_defaults(PRACTICE);
    options_defaults(GAME);
    options_defaults(BOARD);
    options.speed = options.how_to_play = 0;
    options.event = 1;
    options.ps2 = terms.ps2;
    options.stage = terms.stage;
    options.language = terms.language;
    options.event_time = terms.event_time;
    options.set = terms.set & 3;
    options.meter = options.boxes = 0;      /* they are for training, and there is no menu to take them off. net_end gives the player his own back, and a replay has them */
    if (net_random) options.event_time = 1, options.play_time = 4;          /* a test: many fights */
    state = STARTS;
    board_alone(1);
    port_same_seed = 1;
    sys_random(terms.seed, 0);
    {
        char ping[20] = "";
        if (!me) snprintf(ping, sizeof ping, ", ping %d ms", middle);          /* only the host measures it */
        report_note("online: %s, delay %d and %d, the PS2 version's characters %s; agreed in %.0f ms%s", me ? "2P" : "1P", terms.delay, terms.calm, terms.ps2 ? "in" : "out", now - began, ping);
    }
    return 1;
}

int net_begins(void *task)
{
    GekkoConfig how = { 0 };
    GekkoNetAddress who = { LINK_PEER, sizeof LINK_PEER - 1 };
    int i;

    if (state != STARTS) return 0;
    event_opens(task);
    replay_opens();
    portraits_rest = 1;
    sys_random(terms.seed, 0);
    back_start(net.window + 2);
    gekko_create(&session, GekkoGameSession);
    how.num_players = 2;
    how.max_input_prediction_window = net.window;
    how.input_size = sizeof *pads;
    how.state_size = 4;
    how.desync_detection = true;
    gekko_start(session, &how);
    gekko_net_adapter_set(session, link_adapter());
    for (i = 0; i < 2; i++) gekko_add_actor(session, i == me ? GekkoLocalPlayer : GekkoRemotePlayer, i == me ? 0 : &who);
    gekko_set_local_delay(session, me, delay = terms.calm);
    gekko_set_disconnect_timeout(session, ALONE);
    events_n = event = fights = steady = leaves = 0;
    at = -1;
    memset(&told, 0, sizeof told);
    state = PLAYS;
    talk_opens();
    return 1;
}

static void finish(const char *why)
{
    int i;

    for (i = 0; i < 5 && state == PLAYS; i++) link_send('B', why, strlen(why) + 1);           /* so that the other one does not wait; some may be lost */
    report_note("online: %s, after %ld frames; %lu rollbacks of %.1f frames, %lu the longest; %lu waits, %.0f ms, %.0f the longest; ahead %.2f; %lu changes of delay, %d fights", why, at,
                told.backs, told.backs ? (double)told.frames / told.backs : 0, told.most, told.waits, told.waited, told.longest, told.n ? told.ahead / told.n : 0, told.changes, fights);
    if (session) {
        GekkoNetworkStats net_is;
        gekko_network_stats(session, !me, &net_is);
        report_note("online: ping %.0f ms, uneven %.0f; a frame kept in %.2f ms, %.1f the worst, %d pages; gone back in %.2f ms, %.1f the worst", net_is.avg_ping, net_is.jitter,
                    back_kept.frames ? back_kept.ms / back_kept.frames : 0, back_kept.worst, back_kept.frames ? (int)(back_kept.pages / back_kept.frames) : 0,
                    back_gone.frames ? back_gone.ms / back_gone.frames : 0, back_gone.worst);
    }
    snprintf(says, sizeof says, "%s", why);
}

int net_ping(void)
{
    GekkoNetworkStats net_is = { 0 };

    if (state != PLAYS || !session) return -1;
    gekko_network_stats(session, !me, &net_is);
    return (int)(net_is.avg_ping + 0.5f);
}

/* the window is closed: the other one is told */
static void closes(void) { if (state == PLAYS) finish("THE OTHER PLAYER HAS GONE"); }

static int other_buttons;
void net_keeps_buttons(void)
{
    if (!net_on()) { options_save(); return; }
    memcpy(mine.key, options.key, sizeof mine.key), memcpy(mine.pad, options.pad, sizeof mine.pad), memcpy(mine.does, options.does, sizeof mine.does);
    memcpy(mine.layout, options.layout, sizeof mine.layout), memcpy(mine.device, options.device, sizeof mine.device);
    other_buttons = 1;
}

void net_end(void)
{
    portraits_rest = 0;
    if (state == MEETS) { if (net_line) link_give(net_line); link_close(), state = OFF; }
    if (state < STARTS) return;
    while (window_key()) {}             /* what was pressed is not for the menu */
    if (session) gekko_destroy(&session);
    if (net_line) link_give(net_line);  /* they are in their room again */
    link_close();
    talk_ends();
    back_stop();
    board_alone(0);
    options = mine;
    port_same_seed = 0;
    *says = 0;
    state = OFF;
    if (other_buttons) other_buttons = 0, options_save();
}

/* what there is to be the same: what is seen of the fight (same.c), and the game's own state; its tasks have addresses */
static unsigned long sum(void)
{
    unsigned long s = same_sum(), i, sides = g_teams[0] - g_screen_limits;

    for (i = 0; i < sizeof g_screen_limits; i++) {
        unsigned long in = i - sides;
        if (i >= sides && in < 4 * 504 && in % 504 >= 84 && in % 504 < 252) continue;
        s = (s ^ g_screen_limits[i]) * 16777619UL;
    }
    return (s ^ sys_seed()) * 16777619UL ^ sys_clock();
}

static void keep_sum(unsigned long s)
{
    if (!net_file || at < 0) return;
    if ((unsigned long)at >= sums_room && !(sums = realloc(sums, (sums_room = at + 65536) * sizeof *sums))) exit(1);
    sums[at] = s;
}

static void write_sums(void)
{
    FILE *f = net_file ? fopen(net_file, "w") : 0;
    long i;

    if (!f) return;
    for (i = 0; i < at - 20; i++) fprintf(f, "%ld %08lx\n", i, sums[i]);
    fclose(f);
}

static unsigned short my_buttons(void)
{
    static unsigned long dice, held;
    unsigned long thrown[3];
    int i;

    if (!net_random) {
        for (i = 0; i < 4; i++) port_pad[i] = 0;
        window_input();
        return talk_holds() ? 0 : buttons_of(port_pad[0] & PADS);
    }
    if (!dice) dice = net_random * 7919 + me * 104729 + 1;
    for (i = 0; i < 3; i++) {
        dice ^= dice << 13; dice ^= dice >> 17; dice ^= dice << 5;
        thrown[i] = dice >> 8;
    }
    if (thrown[0] % 6 == 0) held = thrown[1] % 10 | (thrown[1] >> 4 & thrown[2] & 0x1F0);
    if ((held & 3) == 3) held &= ~3UL;
    if ((i = event_random(me, at)) >= 0) return i;
    return held & PADS;
}

double net_pace(void)
{
    float ahead = session ? gekko_frames_ahead(session) : 0;
    return ahead < 0.15f ? 1 : ahead > 3 ? 1.03 : 1 + ahead * 0.01;
}

/* without a window nobody waits for the frame's time */
static void clock_wait(void)
{
    static double next;
    double now = report_clock();

    if (now > next + 100) next = now;
    while (next > now) window_rest(), now = report_clock();
    next += 1000 / 59.94 / net_fast * net_pace();
}

static void hear(void)
{
    int n, i;
    GekkoSessionEvent **e = gekko_session_events(session, &n);
    TERMS t;
    char bye[96];

    while (!me ? 0 : link_receive('S', &t, sizeof t) == sizeof t) link_send('A', &t, sizeof t);        /* the answer was lost */
    if (link_receive('B', bye, sizeof bye - 1) > 0) {
        bye[sizeof bye - 1] = 0;
        if (net_file) write_sums();     /* a test: the other one has got to the end before */
        finish(!strcmp(bye, "the end") ? bye : !strncmp(bye, "THE TWO", 7) ? "THE TWO GAMES ARE NOT THE SAME" : "THE OTHER PLAYER HAS GONE");
        state = GONE;
        return;
    }
    for (i = 0; i < n && state == PLAYS; i++) {
        if (e[i]->type == GekkoDesyncDetected) {
            char s[80];
            snprintf(s, sizeof s, "THE TWO GAMES ARE NOT THE SAME, FRAME %d", e[i]->data.desynced.frame);
            finish(s);
            state = GONE;
        } else if (e[i]->type == GekkoPlayerDisconnected) {
            finish("THE OTHER PLAYER HAS GONE");
            state = GONE;
        }
    }
}

void net_input(void)
{
    int i;
    for (i = 0; i < 2; i++) port_pad[i] = pads[i];
    port_pad[2] = port_pad[3] = port_switch = port_coin[0] = port_coin[1] = 0;
}

void net_frame(void)
{
    static double waits;                /* since when */
    static int guessed;
    int can;

    if (state == GONE) back_quiet = 0;
    if (state != PLAYS) return;
    replay_online(sure);
    if (leaves) { finish("the end"); state = GONE; return; }
    back_number = at;
    can = back_keep();
    if (!back_quiet && at >= 0) {
        if (net_frames && at >= (long)net_frames) { finish("the end"); write_sums(); state = GONE; return; }
        if (!window_can_pick) clock_wait();
    }
    for (;;) {
        while (event < events_n) {
            GekkoGameEvent *e = events[event++];

            if (e->type == GekkoSaveEvent) {
                unsigned long s = sum();
                keep_sum(s);
                *e->data.save.checksum = s;
                *e->data.save.state_len = 4;
                memcpy(e->data.save.state, &at, 4);
            } else if (e->type == GekkoLoadEvent) {
                long to = e->data.load.frame;
                told.backs++;
                told.frames += at - to;
                if (at - to > (long)told.most) told.most = at - to;
                if (!back_to_number(to)) {
                    char s[80];
                    snprintf(s, sizeof s, "IT CANNOT GO BACK FROM FRAME %ld TO %ld", at, to);
                    finish(s);
                    state = GONE;
                    return;
                }
                at = to;
            } else if (e->type == GekkoAdvanceEvent) {
                memcpy(pads, e->data.adv.inputs, sizeof pads);
                back_quiet = e->data.adv.rolling_back;
                at = e->data.adv.frame;
                sure = !back_quiet && !guessed;
                if (net_fault && at == (long)net_fault) sys_random(1, sys_clock());        /* a test: they are not the same any more */
                if (waits) {
                    double t = report_clock() - waits;
                    report_spent(SPENT_OTHER, waits);
                    told.waits++, told.waited += t;
                    if (t > told.longest) told.longest = t;
                    waits = 0;
                }
                return;
            }
        }
        /* a new frame. It can be guessed if there is where to go back to */
        {
            unsigned short b = my_buttons() | (!me && net_hall && event_asks() > 240 && net_hall->waiting() ? EVENT_TURN : 0);
            int guess = can && !back_beyond() ? back_held() + 1 : 0;

            steady = can ? steady + 1 : 0;
            if (delay != (steady > 10 ? terms.delay : terms.calm)) gekko_set_local_delay(session, me, delay = steady > 10 ? terms.delay : terms.calm), told.changes++, fights += steady > 10;
            gekko_set_input_prediction_window(session, guess > net.window ? net.window : guess);
            guessed = guess;
            gekko_add_local_input(session, me, &b);
            events = gekko_update_session(session, &events_n);
            event = 0;
            hear();
            if (state != PLAYS) { back_quiet = 0; return; }
            if (events_n && at >= 0) told.ahead += gekko_frames_ahead(session), told.n++;
            if (!events_n) {
                if (!waits) waits = report_clock();
                window_rest();
                gekko_network_poll(session);
                hear();                 /* each poll forgets what the one before had to say */
                if (state != PLAYS) { back_quiet = 0; return; }
            }
        }
    }
}
