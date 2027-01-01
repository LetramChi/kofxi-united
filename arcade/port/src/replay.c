/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* replay.c - see replay.h.
 *
 * A fight is a function of a few things: the two teams, some of the game's variables, the operator's settings, where
 * the random numbers are, and the buttons of each frame. SNK's round_start makes everything else again, so that is what
 * a file has, and it weighs a few KB. It has no addresses, and the game's code does not change from one version of the
 * port to the next (it is the board's), so the files last.
 *
 * To see it the board starts again and, instead of its logos, goes straight to round_start. Each second has a sum of what
 * is to be seen, so if it is not the same fight it says so. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include "kofxi.h"
#include "system.h"
#include "options.h"
#include "report.h"
#include "training.h"
#include "same.h"
#include "menu.h"
#include "window.h"
#include "over.h"
#include "point.h"
#include "replay.h"
#include "net.h"
#include "back.h"
#include "later.h"



extern unsigned char g_screen_limits[MODE_SIZE], g_sides_playing;
extern unsigned char g_teams[4][504];        /* the sides, in it */
extern unsigned char g_game_settings[16];            /* the operator's settings, as the fight looks at them */
extern unsigned char g_stage[2], g_8C2179D8[17];     /* the stage, and the order of the arcade's */
extern unsigned char g_round_won_by;                /* who has won: 0, 1 */
extern unsigned short g_scene_number;               /* the scene */
void round_start(void *task);
void pads_clear(void);
void tasks_clear(void);
void sounds_cut_all(void);
void join_allow(void);
void task_set(void (*func)(void *task), void *task);

typedef REPLAY_MOVE MOVE;
static REPLAY_HEAD head;
static MOVE *moves;
static unsigned long *sums;
static unsigned long move_room, sum_room, at, move, left, wrong_at;
static enum { NOTHING, WRITES, WAITS, PLAYS, SEEN } state;     /* WAITS: for the board to start */
static int ended;
/* online: which frame the fight began in, and what each frame had, that is written again when it is played again */
typedef struct { unsigned short pad[2]; unsigned char alive; } FRAME_WAS;
static FRAME_WAS *was_here;
static unsigned long was_room, session[2], end_at;
static long began;
static int online, matches;
static unsigned long sent;              /* to who watches: up to this frame */
static NETI info;
static int alive(void);
static int taken, waits_for;            /* TAKE OVER: whose place, 1 or 2; frames before it goes on */
static int shows;                       /* frames that bar.c is still to be seen */
static char why[80];
/* a fight that others are playing now, seen as its buttons come */
static int live, stalls, hurries;
static unsigned long have;              /* up to this frame they have come */
static HALL_IS room;                    /* who plays it */
static void live_out(unsigned long n);
static void live_dropped(void);
static void live_leaves(void);
static int live_waits(void);
static int live_frame(void);
static void controls(void);

const char *replay_wrong(void) { return why; }
int replay_playing(void) { return state >= WAITS; }
int replay_stage(int mine) { return replay_playing() ? head.stage : mine; }
int replay_loads(void) { return head.loads; }
void replay_loads_one(void) { if (state == WRITES) head.loads++; }
int replay_ps2(int mine) { return replay_playing() ? head.ps2 : mine; }

/* ---- the state a fight begins with ---- */
static void facts(int put)
{
    unsigned char *sides = head.mode + (g_teams[0] - g_screen_limits);
    int i;

#define FACT(there, here) (put ? memcpy(there, here, sizeof here) : memcpy(here, there, sizeof here))
    FACT(g_screen_limits, head.mode);
    FACT(g_game_settings, head.settings);
    FACT(g_stage, head.stages);
    FACT(g_8C2179D8, head.order);
    if (put) sys_random(head.seed, head.clock);
    else {
        for (i = 0; i < 4; i++) memset(sides + 504 * i + 84, 0, 168);  /* its tasks: addresses, and the fight makes them again */
        head.seed = sys_seed();
        head.clock = sys_clock();
    }
}

void replay_fight(void)
{
    if (state == WAITS) {
        facts(1);
        state = PLAYS;
        shows = 360;
        at = move = 0;
        left = live ? 0 : moves[0].frames;
        return;
    }
    replay_drop();
    online = net_on();
    if ((!online && !options.replays) || replay_playing() || (!online && training_changes())) return;
    memset(&head, 0, sizeof head);
    facts(0);
    if (!(g_sides_playing & 3)) return;
    memcpy(head.mark, REPLAY_MARK, 8);
    head.format = REPLAY_FORMAT;
    head.people = g_sides_playing & 3;
    head.stage = options.stage;
    head.ps2 = port_ps2();
    head.held[0] = port_pad[0];
    head.held[1] = port_pad[1];
    snprintf(head.version, sizeof head.version, "%s", report_version());
    at = 0;
    state = WRITES;
    began = net_at();
    end_at = 0;
    sent = 0;
}

/* ---- the buttons ---- */
static void *more(void *p, unsigned long *room, unsigned long n, unsigned long size)
{
    if (n < *room) return p;
    if (!(p = realloc(p, (*room += 4096) * size))) exit(1);
    return p;
}

int replay_input(void)
{
    int i;

    if (!replay_playing()) return 0;
    for (i = 0; i < 4; i++) port_pad[i] = 0;
    port_coin[0] = port_coin[1] = 0;
    port_switch = 0;
    for (i = 0; i < 2; i++) port_pad[i] = state == WAITS ? head.held[i] : 0;
    if (state != PLAYS) return 1;
    if (live) {
        for (i = 0; i < 2 && at <= have; i++) port_pad[i] = was_here[at].pad[i];
        return 1;
    }
    if (at < head.frames) {             /* with TAKE OVER it can last longer: then the other side does nothing */
        while (!left && ++move < head.moves) left = moves[move].frames;
        if (left) {
            left--;
            for (i = 0; i < 2; i++) port_pad[i] = moves[move].pad[i];
        }
    }
    if (taken) port_pad[taken - 1] = (window_pressed[0] | window_pressed[1]) & 0x1FF;
    return 1;
}

void replay_input_was(void)
{
    MOVE *m;

    if (state != WRITES || online) return;
    m = head.moves ? &moves[head.moves - 1] : 0;
    if (!m || m->frames == 0xFFFF || m->pad[0] != port_pad[0] || m->pad[1] != port_pad[1]) {
        moves = more(moves, &move_room, head.moves, sizeof *moves);
        m = &moves[head.moves++];
        m->frames = 0;
        m->pad[0] = port_pad[0];
        m->pad[1] = port_pad[1];
    }
    m->frames++;
}

/* ---- the files ---- */
/* These files go from one PC to another: a broken one must not get to the game. The sum is of everything after itself */
static unsigned long check(void)
{
    const unsigned char *from = (const unsigned char *)&head.when;
    return port_crc32(from, sizeof head - (from - (const unsigned char *)&head)) ^ port_crc32((unsigned char *)moves, head.moves * sizeof *moves) * 3 ^
           port_crc32((unsigned char *)sums, head.sums * sizeof *sums) * 5;
}

static void who_won(void)
{
    int i, k;

    for (i = 0; i < 2; i++) for (k = 0; k < 3; k++) head.who[i][k] = g_teams[i][252 + 32 * (g_teams[i][40 + k] % 3) + 1];
    head.winner = g_round_won_by < 2 ? g_round_won_by : -1;
}

/* it is written, and the oldest ones go, in a thread (later.h): to know which they are all of them are opened, up to 400 */
typedef struct { char path[80]; int n; unsigned char bytes[]; } FIGHT;
static void writes(void *with)
{
    static REPLAY list[REPLAY_KEEP * 2];
    FIGHT *k = with;
    FILE *f = fopen(k->path, "wb");
    char path[80];
    int n;

    if (!f) report_note("the replay cannot be written: %s", k->path);
    else {
        n = fwrite(k->bytes, 1, k->n, f) == (size_t)k->n;
        if (fclose(f) || !n) remove(k->path), report_note("the replay could not be written: is the disk full?");
    }
    free(k);
    for (n = replay_list(list, REPLAY_KEEP * 2); n > REPLAY_KEEP; ) {
        snprintf(path, sizeof path, REPLAY_FOLDER "/%s", list[--n].file);
        remove(path);
    }
}

static void to_disk(void)
{
    int all[4] = { sizeof head, head.moves * sizeof *moves, head.sums * sizeof *sums, online || live ? sizeof info : 0 }, n = all[0] + all[1] + all[2] + all[3];
    FIGHT *k = malloc(sizeof *k + n);
    unsigned char *to;
    time_t now = time(0);

    if (!k) return;
    head.when[0] = (unsigned long)now;
    head.when[1] = (unsigned long)((unsigned long long)now >> 32);
#ifdef _WIN32
    mkdir(REPLAY_FOLDER);
#else
    mkdir(REPLAY_FOLDER, 0777);
#endif
    strftime(k->path, sizeof k->path, REPLAY_FOLDER "/%Y%m%d-%H%M%S.kofr", localtime(&now));
    head.check = check();
    k->n = n, to = k->bytes;
    memcpy(to, &head, all[0]), to += all[0];
    memcpy(to, moves, all[1]), to += all[1];
    memcpy(to, sums, all[2]), to += all[2];
    memcpy(to, &info, all[3]);
    report_note(live ? "a replay, of others: %s, %lu frames, %lu changes of buttons" : "a replay: %s, %lu frames, %lu changes of buttons", k->path, head.frames, head.moves);
    later_do(writes, k);
}

int replay_open(const char *path)
{
    FILE *f = fopen(path, "rb");
    int ok;

    replay_drop();
    why[0] = 0;
    if (!f) { strcpy(why, "THE FILE IS NOT THERE"); return 0; }
    ok = fread(&head, sizeof head, 1, f) == 1 && replay_good(&head);
    if (ok) {
        moves = more(moves, &move_room, 0, sizeof *moves);
        while (move_room < head.moves + 1) moves = more(moves, &move_room, move_room, sizeof *moves);
        while (sum_room < head.sums + 1) sums = more(sums, &sum_room, sum_room, sizeof *sums);
        ok = fread(moves, sizeof *moves, head.moves, f) == head.moves && fread(sums, sizeof *sums, head.sums, f) == head.sums &&
             head.check == check();
    }
    fclose(f);
    if (!ok) {
        strcpy(why, !memcmp(head.mark, REPLAY_MARK, 8) && head.format != REPLAY_FORMAT ? "IT IS OF ANOTHER VERSION OF THE GAME" : "THIS IS NOT A REPLAY, OR IT IS BROKEN");
        return 0;
    }
    if (head.ps2 && !port_ps2_there()) { strcpy(why, "IT NEEDS THE PS2 CHARACTERS"); return 0; }
    state = WAITS;
    wrong_at = 0;
    ended = 0;
    return 1;
}

/* ---- online ----
 * What is guessed is written too, and written again when it was not so. The file is made when nothing before it can change any more: the frames
 * out of the fights are never guesses. */
void replay_opens(void)
{
    session[0] = (unsigned long)time(0);
    session[1] = net_seed();
    matches = 0;
}

static void packs(unsigned long end)            /* the buttons of each frame, as the file has them */
{
    unsigned long i;
    FRAME_WAS *w;

    for (head.moves = head.kos = 0, i = 1; i <= end; i++) {
        MOVE *m = head.moves ? &moves[head.moves - 1] : 0;
        w = &was_here[i];
        if (!m || m->frames == 0xFFFF || m->pad[0] != w->pad[0] || m->pad[1] != w->pad[1]) {
            moves = more(moves, &move_room, head.moves, sizeof *moves);
            m = &moves[head.moves++];
            m->frames = 0;
            m->pad[0] = w->pad[0];
            m->pad[1] = w->pad[1];
        }
        m->frames++;
        if (i > 1 && w->alive < w[-1].alive && w[-1].alive < 7 && head.kos < 6) head.ko[head.kos++] = i;
    }
}

void replay_online(int certain)
{
    unsigned long n = net_at() - began, i;
    FRAME_WAS *w;

    if (state != WRITES || !online || net_at() <= began) { ended = 0; return; }
    if (n >= 36000 || memcmp(head.settings, g_game_settings, sizeof head.settings)) { replay_drop(); ended = 0; return; }
    was_here = more(was_here, &was_room, n + 1, sizeof *was_here);
    w = &was_here[n];
    w->pad[0] = port_pad[0];
    w->pad[1] = port_pad[1];
    w->alive = alive();
    if (n % 60 == 0) {
        sums = more(sums, &sum_room, n / 60, sizeof *sums);
        sums[n / 60 - 1] = same_sum();
    }
    if (ended) end_at = n, who_won();
    else if (n <= end_at) end_at = 0;   /* it was a guess: the fight goes on */
    ended = 0;
    if (!certain) { if (!back_quiet) live_out(n); return; }
    if (end_at) {
        head.frames = end_at;
        head.sums = end_at / 60;
        packs(end_at);
        memset(&info, 0, sizeof info);
        memcpy(info.mark, "NET2", 4);
        info.set[0] = session[0];
        info.set[1] = session[1];
        info.match = ++matches;
        {
            int won[2], number;
            info.first_to = event_set(won, &number);
            info.number = number;
            info.won[0] = won[0];
            info.won[1] = won[1];
        }
        info.me = net_side();
        for (i = 0; i < 2; i++) if (net_name(i)) strcpy(info.name[i], net_name(i));
        info.check = replay_check(&info, sizeof info);
        live_out(n);
        if (options.net_replays) to_disk();
        state = NOTHING;
    } else if (g_scene_number != 0x303) replay_drop();
    else if (!back_quiet) live_out(n);
}

/* ---- for who watches ----
 * The host says how the fight begins, then the buttons of the frames that cannot change any more, a second of them each time, and when it ends all that the file has. Who comes
 * in the middle gets it from its beginning, and plays it without a picture until he is where the others are: it takes a second or two. */
#define SURE 24                         /* a frame so far back cannot be a guess: net.window is 7 */
#define PIECE 10000                     /* frames in each message, at most: 4 bytes each one */
typedef struct { char letter, pad[3]; REPLAY_HEAD head; } BEGINS;
typedef struct { char letter, pad[3]; unsigned long from, n; unsigned short pads[][2]; } BUTTONS;
typedef struct { char letter, pad[3]; REPLAY_HEAD head; NETI info; unsigned long sums[]; } ENDS;

static void buttons_to(int who, unsigned long from, unsigned long to)          /* both are sent */
{
    static struct { BUTTONS b; unsigned short room[PIECE][2]; } k;
    unsigned long i;

    while (from <= to) {
        k.b.letter = 'M', k.b.from = from, k.b.n = to - from + 1 < PIECE ? to - from + 1 : PIECE;
        for (i = 0; i < k.b.n; i++) memcpy(k.b.pads[i], was_here[from + i].pad, 4);
        net_hall->send(who, &k, sizeof k.b + k.b.n * 4);
        from += k.b.n;
    }
}
static void begins_to(int who)
{
    BEGINS b = { 'F' };
    b.head = head, b.head.frames = b.head.moves = b.head.sums = b.head.kos = 0;
    net_hall->send(who, &b, sizeof b);
}
static int seen_by_some(void) { return net_hall && net_on() && !net_side() && net_hall->people() > 0; }

static int told_begins;                 /* those who were here know that there is a fight */
static void live_out(unsigned long n)
{
    unsigned long to = end_at ? end_at : n > SURE ? n - SURE : 0;

    if (!seen_by_some()) { told_begins = 0, sent = 0; return; }        /* the next one gets it whole */
    if (!to) return;
    if (!told_begins) begins_to(0), told_begins = 1, sent = 0;
    if (to >= sent + 60 || end_at) if (to > sent) buttons_to(0, sent + 1, to), sent = to;
    if (end_at) {
        ENDS *e = calloc(1, sizeof *e + head.sums * 4);
        if (e) {
            e->letter = 'E', e->head = head, e->info = info;
            memcpy(e->sums, sums, head.sums * 4);
            net_hall->send(0, e, sizeof *e + head.sums * 4);
            free(e);
        }
        told_begins = 0;
    }
}
static void live_dropped(void) { if (told_begins && seen_by_some()) net_hall->send(0, "D.", 2); told_begins = 0; }
void replay_for(int who)                /* he has just come */
{
    if (state != WRITES || !online || !told_begins) return;
    begins_to(who);
    if (sent) buttons_to(who, 1, sent);
}

/* and here, he who watches */
#define KEPT 16
static struct { int n; unsigned char p[sizeof(HALL_SAYS) + 16]; } kept[KEPT];          /* what was not of the fight: for the menu, when this ends */
static int kept_n, ends;
static ENDS *last;

int replay_live(const void *p, int n, const HALL_IS *who)
{
    const BEGINS *b = p;

    replay_drop();
    why[0] = 0;
    if (n != sizeof *b || memcmp(b->head.mark, REPLAY_MARK, 8) || b->head.format != REPLAY_FORMAT || b->head.people != 3) { strcpy(why, "THE OTHER PLAYERS HAVE ANOTHER VERSION"); return 0; }
    if (b->head.ps2 && !port_ps2_there()) { strcpy(why, "THIS FIGHT NEEDS THE PS2 CHARACTERS: ADD YOUR DISC"); return 0; }
    head = b->head;
    head.frames = 0xFFFFFFF;
    if (who) room = *who;
    was_here = more(was_here, &was_room, 0, sizeof *was_here);
    have = 0, live = 1, stalls = hurries = ends = kept_n = 0;
    free(last), last = 0;
    state = WAITS;
    wrong_at = 0;
    ended = 0;
    return 1;
}
int replay_live_is(HALL_IS *who) { if (!live || !replay_playing()) return 0; *who = room; return 1; }
int replay_live_new(void) { return live && state == PLAYS && at < 420 + (hurries ? at : 0); }          /* he has just begun to see it */

static void live_leaves(void)
{
    live = 0;
    if (net_hall) while (kept_n) kept_n--, net_hall->back(kept[kept_n].p, kept[kept_n].n);
    kept_n = 0;
    free(last), last = 0;
}

static void live_hears(void)
{
    static unsigned char p[HALL_LONG];
    int n, line = net_hall->frame();

    if (line > HALL_LOST || line == HALL_OFF) { ends = 1; return; }
    while (!ends && (n = net_hall->next(0, p, sizeof p)) >= 0) {
        BUTTONS *b = (BUTTONS *)p;
        if (*p == 'M' && n >= (int)sizeof *b && b->n <= PIECE && n == (int)(sizeof *b + b->n * 4) && b->from >= 1 && b->from <= have + 1 && b->from + b->n < 40000) {
            unsigned long i;
            while (was_room < b->from + b->n + 1) was_here = more(was_here, &was_room, was_room, sizeof *was_here);
            for (i = 0; i < b->n; i++) memcpy(was_here[b->from + i].pad, b->pads[i], 4);
            if (b->from + b->n - 1 > have) have = b->from + b->n - 1;
        } else if (*p == 'E' && n >= (int)sizeof *last && !last && ((ENDS *)p)->head.sums < 1000 && n == (int)(sizeof *last + ((ENDS *)p)->head.sums * 4)) {
            if (!(last = malloc(n))) { ends = 1; return; }
            memcpy(last, p, n);
            if (last->head.frames > have || last->head.seed != head.seed) ends = 1;
            else head.frames = last->head.frames;
            return;                     /* what comes after it is of the room, or of the next one */
        } else if (*p == 'D') ends = 1;
        else if (*p == 'F') {
            if (n == sizeof(BEGINS) && ((BEGINS *)p)->head.seed == head.seed && ((BEGINS *)p)->head.clock == head.clock) continue;      /* the line had gone: it is told again */
            net_hall->back(p, n);
            ends = 1;
        } else if (*p == 'S' && n == sizeof room) {
            memcpy(&room, p, n);
            if (kept_n < KEPT) memcpy(kept[kept_n].p, p, n), kept[kept_n++].n = n;
        } else if (*p == 'T' && n <= (int)sizeof kept->p && kept_n < KEPT) memcpy(kept[kept_n].p, p, n), kept[kept_n++].n = n;
    }
}

/* between two frames: 1, the game stands still, for there are no more buttons yet */
static int live_waits(void)
{
    if (state != PLAYS) return 0;
    if (!last) live_hears();
    if (last || ends) return stalls = 0;
    if (at + 4 > have) stalls = 1;
    else if (have > at + 100) stalls = 0;
    if (stalls) controls();
    return stalls && state == PLAYS;
}

static int live_frame(void)
{
    unsigned long i, behind = have > at ? have - at : 0;

    if ((at - 1) % 60 == 0) sums = more(sums, &sum_room, (at - 1) / 60, sizeof *sums), sums[(at - 1) / 60 - 1] = same_sum();
    if (at < was_room) was_here[at - 1].alive = alive();
    hurries = !last && behind > (hurries ? 140u : 300u);        /* too far from the others: without a picture until it is near */
    if (ended || at > head.frames || (ends && !last)) {
        if (last) {
            for (i = 0; i < last->head.sums && !wrong_at; i++) if (sums[i] != last->sums[i]) wrong_at = 60 * (i + 1);
            if (at - 1 != last->head.frames) wrong_at = at - 1;
            report_note("watched: %lu frames of %lu, %s", at - 1, last->head.frames, wrong_at ? "NOT THE SAME FIGHT" : "the same fight");
            head = last->head, info = last->info;
            packs(head.frames);
            if (options.net_replays && !wrong_at) to_disk();
        } else report_note("watched: %lu frames, and it was left", at - 1);
        state = SEEN;
        ended = 0;
        return 1;
    }
    controls();
    return state == SEEN;
}

/* ---- the fight ---- */
void replay_drop(void)
{
    if (state == WRITES) state = NOTHING, live_dropped();
}

static void forget(void);
void replay_stop(void) { forget(); state = NOTHING; if (live) live_leaves(); }

int replay_begins(void *task)
{
    if (net_begins(task)) return 1;
    if (state != WAITS) return 0;
    pads_clear();
    tasks_clear();
    sounds_cut_all();
    join_allow();
    task_set(round_start, task);
    return 1;
}

void replay_over(void) { ended = 1; }

/* how many of the six go on; 7: it has not begun */
static int alive(void)
{
    int i, n = 0;

    if (g_scene_number != 0x303) return 7;
    for (i = 0; i < 6; i++) n += *(short *)(g_teams[i / 3] + 252 + 32 * (i % 3) + 8) >= 0;
    return n;
}

/* ---- going back ----
 * Every few seconds there is a point (point.c) with everything as it was; from it the game goes on by itself, without
 * drawing, to the frame that is wanted. */
#define MARKS 64
static struct { MOMENT *p; unsigned long at, move, left; } marks[MARKS], took;
static int mark_count;
static unsigned long goal;              /* the frame it goes to, 0: none */
static int were;                        /* who went on in the last frame */

static void forget(void)
{
    unsigned long n = 0;
    int i;

    for (i = 0; i < mark_count; i++) n += point_bytes(marks[i].p);
    if (n) report_note("the replay had %d points to go back to, %lu MB", mark_count, n >> 20);
    point_free(took.p);
    took.p = 0;
    while (mark_count) point_free(marks[--mark_count].p);       /* the first one is the base of the others */
    goal = taken = waits_for = 0;
}

static void put_mark(void)
{
    unsigned long each = head.frames / (MARKS - 2) + 1;

    if (each < 240) each = 240;
    if (mark_count == MARKS || (mark_count && at < marks[mark_count - 1].at + each)) return;
    if (!(marks[mark_count].p = point_new(mark_count ? marks[0].p : 0))) return;
    marks[mark_count].at = at;
    marks[mark_count].move = move;
    marks[mark_count++].left = left;
}

static void go_to(unsigned long frame)
{
    int i;

    if (!mark_count) return;
    if (frame < marks[0].at) frame = marks[0].at;
    if (frame >= head.frames) return;
    for (i = mark_count - 1; i && marks[i].at > frame; i--) {}
    if (frame < at || marks[i].at > at) {               /* else it is on the way */
        if (!point_go(marks[i].p)) return;
        at = marks[i].at;
        move = marks[i].move;
        left = marks[i].left;
        over_restart();
    }
    goal = frame > at ? frame : 0;
}

static void to_ko(void)
{
    unsigned long i, frame;

    for (i = 0; i < head.kos; i++) {
        frame = head.ko[i] > 180 ? head.ko[i] - 180 : 1;                /* three seconds before */
        if (frame > at + 30) { go_to(frame); return; }
    }
    menu_notice("THERE ARE NO MORE KOS", 0);
}

/* ---- TAKE OVER: the player instead of what was recorded, from this moment; the other side goes on as it did ---- */
static void take(int side)
{
    if (!(head.people >> side & 1)) { menu_notice("TAKE OVER", "THE COMPUTER PLAYS THAT SIDE"); return; }
    if (!(took.p = point_new(marks[0].p))) { menu_notice("TAKE OVER", "ONLY IN THE FIGHT"); return; }
    took.at = at;
    took.move = move;
    took.left = left;
    taken = side + 1;
    waits_for = 60;
}

static void take_again(void)
{
    if (!point_go(took.p)) return;
    at = took.at;
    move = took.move;
    left = took.left;
    waits_for = 60;
    ended = 0;
    over_restart();
}

static void take_ends(void)
{
    if (!point_go(took.p)) return;
    at = took.at;
    move = took.move;
    left = took.left;
    point_free(took.p);
    took.p = 0;
    taken = waits_for = ended = 0;
    over_restart();
}

/* --jumps: back and forward at random, and it has to end the same */
int replay_jumps;
#define jumps replay_jumps
static void jump(void)
{
    static unsigned long x = 2463534242UL, most;

    if (goal || !mark_count) return;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    if (at > most) most = at;
    if (x % 90) return;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    if (jumps++ < 60) go_to(1 + (x >> 8) % (most + 200 < head.frames ? most + 200 : head.frames - 1));
}

/* after each frame that is seen */
static void controls(void)
{
    if (live) {
        static unsigned long was;
        unsigned long is = window_pressed[0] | window_pressed[1];
        if (is & ~was & 0x8080) state = SEEN;
        was = is;
        return;
    }
    if (shows) shows--;
    if ((window_pressed[0] | window_pressed[1]) && shows < 180) shows = 180;
    static unsigned long before;
    static int again, start;
    unsigned long b = window_pressed[0] | window_pressed[1], now = b & ~before;

    before = b;
    if (taken) {
        if (b & 0x8000) { if (++start == 40) take_ends(); }
        else { if (start && start < 40) take_again(); start = 0; }
        return;
    }
    if (start) { if (!(b & 0x8000)) start = 0; return; }        /* the one that ended it */
    if (goal) { if (now & 0x8000) goal = 0; return; }           /* here will do */
    again = b & 4 ? again + 1 : 0;
    if (now & 0x8000) state = SEEN;
    else if (now & 4 || (again > 30 && again % 15 == 0)) go_to(at > 301 ? at - 300 : 1);
    else if (now & 1) to_ko();
    else if (now & 2) go_to(1);
    else if (now & 0x10) take(0);
    else if (now & 0x80) take(1);
}

int replay_waits(void) { return live ? live_waits() : waits_for > 0 && waits_for--; }

int replay_frame(void)
{
    unsigned long sum;
    int i;

    if (online && state == WRITES) return 0;
    if (state != WRITES && state != PLAYS) { ended = 0; return state == SEEN; }        /* somebody has stopped it */
    if (!at++) { ended = 0; were = 7; return 0; }                 /* the one it began in: its buttons were from before */
    if (state == WRITES) {
        if (memcmp(head.settings, g_game_settings, sizeof head.settings) || training_changes()) { replay_drop(); return 0; }
        head.frames++;
        if ((i = alive()) < were && head.kos < 6 && were < 7) head.ko[head.kos++] = head.frames;
        were = i;
        if (head.frames % 60 == 0) {
            sums = more(sums, &sum_room, head.sums, sizeof *sums);
            sums[head.sums++] = same_sum();
        }
        if (ended) {
            who_won();
            to_disk();
            state = NOTHING;
        } else if (g_scene_number != 0x303) replay_drop();          /* it was left */
        ended = 0;
        return 0;
    }
    if (taken) {                        /* it is another fight now */
        if (ended) take_again();
        controls();
        return 0;
    }
    if (live) return live_frame();
    if ((at - 1) % 60 == 0 && (at - 1) / 60 <= head.sums && !wrong_at && (sum = same_sum()) != sums[(at - 1) / 60 - 1]) {
        wrong_at = at - 1;
        report_note("the replay is not the same fight from second %lu", wrong_at / 60);
    }
    if (ended || at > head.frames) {
        if (!wrong_at && at - 1 != head.frames) wrong_at = at - 1;
        if (jumps) report_note("%d jumps", jumps - 1);
        report_note("replay seen: %lu frames of %lu, %s", at - 1, head.frames, wrong_at ? "NOT THE SAME FIGHT" : "the same fight");
        state = SEEN;
        ended = 0;
        forget();
        return 1;
    }
    if (goal && at >= goal) goal = 0;
    put_mark();
    if (jumps) jump();
    else controls();
    return state == SEEN;
}

int replay_was_wrong(void) { return wrong_at != 0; }

/* who looks at it: right, held, goes fast; START leaves it */
int replay_skips(void)
{
    if (!replay_playing()) return 0;
    if (state != PLAYS) return state == WAITS;
    if (live) return hurries && at % 60 != 0;
    if (goal) return at % 40 != 0;
    return !taken && (window_pressed[0] | window_pressed[1]) & 8 ? at % 5 != 0 : 0;
}

/* while it has just begun, and for three seconds after something is pressed */
int replay_is(REPLAY_IS *is)
{
    int i;

    if (state != PLAYS || live) return 0;
    if (taken ? !waits_for && at >= took.at + 300 : !goal && !wrong_at && !shows) return 0;
    is->says = waits_for ? IS_READY : taken ? IS_SEEN : wrong_at ? IS_WRONG : goal ? IS_GOING : IS_SEEN;
    is->taken = taken;
    is->people = head.people;
    if (taken || wrong_at) return 1;
    is->second = at / 60, is->length = head.frames / 60, is->going = goal / 60;
    for (i = 0; i < (int)head.kos && i < 6; i++) is->ko[i] = head.ko[i] / 60;
    return 1;
}

void replay_restart(void) { forget(); if (state != WAITS) state = NOTHING; }
