/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* watch.c - see watch.h. The fights of a set online are one row, that opens. */
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "port.h"
#include "pen.h"
#include "replays.h"
#include "watch.h"
#include "window.h"

void sound_play(s32 sound, s32 how);
enum { MOVES = 0x125, CHOOSES = 0x126, GOES_BACK = 0x13E };

#define MANY 6                          /* rows at once; SAVE and EXIT are under them */
#define ROW(i) (174 + 50 * (i))
#define SAVE_AT 488
static REPLAY fights[REPLAY_KEEP];
static struct { int at, n; } row[REPLAY_KEEP];         /* that fight; n more than 0: it is a set, of so many. In a set, from the first one */
static struct { unsigned long set[2]; int number; } in;                 /* the set that is open; number 0: none */
static int all, rows, from, at;         /* the files, the rows, the first that is seen, and where he is: rows is SAVE, rows + 1 EXIT */
static int sure, outer;                 /* it has been asked to delete it; the row of the set that is open */
static int offline, online = 1;         /* what is kept */
static int back_now;                    /* he has just come back: all is drawn again */
static char says[100];

static int same_set(const REPLAY *a, const unsigned long *set, int number) { return number && a->number == number && a->set[0] == set[0] && a->set[1] == set[1]; }

/* the list is read in a thread: each file is opened, up to 400, and Windows' antivirus looks at each one. It held the menu 101 ms with a few */
enum { NOTHING, READS, READ };
static int reading, read_n;             /* reading: the last thing the thread sets */
static double read_ms;
static REPLAY found[REPLAY_KEEP];
static void *reads(void *nothing)
{
    double began = window_clock();
    read_n = replay_list(found, REPLAY_KEEP), read_ms = window_clock() - began;
    __atomic_store_n(&reading, READ, __ATOMIC_RELEASE);
    return nothing;
}
static void read_them(void)
{
    pthread_t t;
    if (reading == READS) return;       /* he has gone out and in again */
    reading = READS;
    if (pthread_create(&t, 0, reads, 0)) reads(0); else pthread_detach(t);
}

static void find(void)                  /* the rows, of the fights there are */
{
    int i, k;

    for (;;) {
        rows = 0;
        if (in.number) { for (i = all - 1; i >= 0; i--) if (same_set(&fights[i], in.set, in.number)) row[rows].at = i, row[rows++].n = 0; }
        else for (i = 0; i < all; i++) {
            for (k = 0; k < i && !same_set(&fights[i], fights[k].set, fights[k].number); k++) {}
            if (k < i) continue;                        /* it is in the row of its set */
            for (k = i, row[rows].n = 0; k < all; k++) row[rows].n += same_set(&fights[k], fights[i].set, fights[i].number);
            row[rows++].at = i;
        }
        if (rows || !in.number) break;
        in.number = 0, at = outer;                      /* its last one has been deleted */
    }
}

static void follow(void)                /* the row he is at is one of those that are seen */
{
    if (at > rows + 1) at = rows + 1;
    if (at < rows) { if (at < from) from = at; if (at >= from + MANY) from = at - MANY + 1; }
    if (from > rows - MANY) from = rows - MANY;
    if (from < 0) from = 0;
}

/* ---- what is kept: the arcade version's options, in kofxi.ini ---- */
static void load(void)
{
    char s[200];
    FILE *f = (ini_wait(), fopen("kofxi.ini", "r"));

    offline = 0, online = 1;
    if (!f) return;
    while (fgets(s, sizeof s, f)) {
        if (!strncmp(s, "save_replays = ", 15)) offline = !strncmp(s + 15, "ON", 2);
        if (!strncmp(s, "save_online_replays = ", 22)) online = !strncmp(s + 22, "ON", 2);
    }
    fclose(f);
}
static void keep(void)
{
    INI *f = ini_new();
    ini_put(f, "[atomiswave_replays]\nsave_replays = %s\nsave_online_replays = %s\n", offline ? "ON" : "OFF", online ? "ON" : "OFF");
    ini_keep(f);
}
static void saves(int way)              /* OFF, ONLINE ONLY, ALL FIGHTS */
{
    int now = (offline ? 2 : online) + way;
    now = now < 0 ? 2 : now > 2 ? 0 : now;
    offline = now == 2, online = now > 0;
    keep();
}

void watch_open(void)
{
    in.number = from = at = sure = all = 0, *says = 0;
    load();
    find();
    read_them();
}
int watch_exits(void) { return at == rows + 1; }

void watch_back(const char *said)
{
    snprintf(says, sizeof says, "%s", said);
    all = replay_list(fights, REPLAY_KEEP), find();             /* in black: nobody sees it wait */
    if (!*says && in.number && at < rows - 1) at++;             /* the next one of the set */
    sure = 0, back_now = 1;
    follow();
}

static void go_in(void)
{
    const REPLAY *p = &fights[row[at].at];
    outer = at, in.number = p->number, in.set[0] = p->set[0], in.set[1] = p->set[1];
    from = at = 0;
    find();
}
static int go_out(void)                 /* of the set. 0: he was not in one */
{
    if (!in.number) return 0;
    in.number = 0, at = outer;
    find();
    follow();
    return 1;
}

static void clear(void)                 /* that fight, or all those of the set */
{
    const REPLAY it = fights[row[at].at];
    char path[60];
    int i, n = 0;

    for (i = 0; i < all; i++) {
        if (row[at].n ? !same_set(&fights[i], it.set, it.number) : i != row[at].at) { fights[n++] = fights[i]; continue; }
        snprintf(path, sizeof path, REPLAY_FOLDER "/%.40s", fights[i].file);
        remove(path);
    }
    all = n, find();
    if (at && at >= rows) at = rows - 1;
    follow();
}

int watch_frame(const PRESSED *now)
{
    int was = at, first = from, ok = now->ok, i, moved;

    if (back_now) { back_now = 0; return 2; }
    if (__atomic_load_n(&reading, __ATOMIC_ACQUIRE) == READ) {
        reading = NOTHING;
        memcpy(fights, found, read_n * sizeof *fights), all = read_n;
        at = 0, find(), follow();
        port_log("replays: %d, read in %.0f ms\n", all, read_ms);
        return 2;
    }
    if (reading) return now->back || now->out ? sound_play(GOES_BACK, 0), 1 : 0;
    if (*says && (now->ok || now->back || now->click || now->up || now->down)) { *says = 0; sound_play(GOES_BACK, 0); return 2; }
    if (now->up) at = at ? at - 1 : rows + 1;
    if (now->down) at = at > rows ? 0 : at + 1;
    if (at < rows && now->less) at = at > MANY ? at - MANY : 0;                /* a page of them */
    if (at < rows && now->more) at = at + MANY < rows ? at + MANY : rows - 1;
    for (i = 0; i < MANY && from + i < rows; i++) if (page_mouse(76, ROW(i), 808, 44)) { at = from + i; if (now->click) ok = 1; }
    if (page_mouse(76, SAVE_AT, 808, 44)) { at = rows; if (now->click) ok = 1; }
    if (page_mouse(722, 600, 168, 41)) at = rows + 1;
    follow();
    moved = at != was || from != first;
    if (moved) sound_play(MOVES, 0);
    if (sure && (moved || now->back)) { sure = 0; if (!moved) sound_play(GOES_BACK, 0); return 2; }
    if (now->back || now->out || (ok && at == rows + 1)) { sound_play(GOES_BACK, 0); return go_out() ? 2 : 1; }
    if (at == rows && (now->less || now->more || ok)) { saves(now->less ? -1 : 1); sound_play(MOVES, 0); return 2; }
    if (at < rows && (now->clears || (sure && ok))) {
        sound_play(CHOOSES, 0);
        if (sure) sure = 0, clear(); else sure = 1;
        return 2;
    }
    if (at < rows && ok) {
        sound_play(CHOOSES, 0);
        if (row[at].n) go_in(); else window_replay(fights[row[at].at].file);
        return 2;
    }
    return moved ? 2 : 0;
}

/* ---- the drawing ---- */
static void fit(float x, float middle, const char *s, float size, float room, unsigned c, unsigned around)
{
    float w = wide_of(s, size);
    text(x, middle, s, w > room ? size * room / w : size, c, around);
}
static const char *who(const REPLAY *p, int i) { return p->name[i][0] ? p->name[i] : i ? "2P" : "1P"; }
static void score(const REPLAY *p, char *s, int size)
{
    int won[2] = { 0, 0 }, i;
    for (i = 0; i < all; i++) if (same_set(&fights[i], p->set, p->number) && fights[i].winner >= 0) won[fights[i].winner & 1]++;
    if (p->first_to) snprintf(s, size, "FT%d  %d-%d", p->first_to, won[0], won[1]); else snprintf(s, size, "CASUAL  %d-%d", won[0], won[1]);
}
static void date(const REPLAY *p, char *s, int size)
{
    static const char *const months[] = { "JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC" };
    time_t when = (time_t)p->when;
    struct tm *t = localtime(&when);
    if (t) snprintf(s, size, "%d %s %02d:%02d", t->tm_mday, months[t->tm_mon % 12], t->tm_hour, t->tm_min); else *s = 0;
}
static void team(const REPLAY *p, int i, char *s, int size)
{
    snprintf(s, size, "%s, %s, %s", over_name(p->who[i][0]), over_name(p->who[i][1]), over_name(p->who[i][2]));
}

static void plate(float y, int chosen)
{
    if (!chosen) shape(76, y + 1, 884, y + 43, 21, EXITS, 0, 0, 0, 960);
    else shape(76, y, 884, y + 44, 22, CHOSEN, 0, 0, 0, 960), shape(90, y + 3, 870, y + 41, 19, WHITE, 0, 0, 0, 960);
}

void watch_draw(void)
{
    char s[200], one[90], two[90];
    const REPLAY *p;
    int i, k;

    title("REPLAYS");
    if (*says) {
        text_mid(480, 320, says, wide_of(says, 26) > 780 ? 26 * 780 / wide_of(says, 26) : 26, WHITE, DARK);
        page_foot("ANY BUTTON : BACK");
        return;
    }
    if (in.number) score(&fights[row[0].at], s, sizeof s);
    else if (rows > MANY) snprintf(s, sizeof s, "%d - %d OF %d", from + 1, from + MANY, rows);
    else *s = 0;
    page_head(s);
    if (!rows) text_mid(480, 320, reading ? "READING THEM..." : "THERE ARE NO FIGHTS YET", 28, WHITE, DARK);
    for (i = 0; i < MANY && from + i < rows; i++) {
        float y = ROW(i), middle = y + 22;
        unsigned ink;
        k = from + i, p = &fights[row[k].at];
        plate(y, k == at);
        ink = k == at ? ORANGE : WHITE;
        if (in.number) {
            snprintf(one, sizeof one, "FIGHT %d", i + from + 1);
            if (p->winner < 0) strcpy(two, "NOBODY WINS"); else snprintf(two, sizeof two, "%s WINS", who(p, p->winner & 1));
            snprintf(s, sizeof s, "%lu:%02lu", p->frames / 3600, p->frames / 60 % 60);
        } else {
            if (p->number) {
                snprintf(one, sizeof one, "%s VS %s", who(p, 0), who(p, 1));
                score(p, two, sizeof two);
            } else {
                snprintf(one, sizeof one, "%s VS %s", over_name(p->who[0][0]), over_name(p->who[1][0]));
                strcpy(two, p->winner < 0 ? "NOBODY WINS" : p->people != 3 && !(p->people >> p->winner & 1) ? "THE CPU WINS" : p->winner ? "2P WINS" : "1P WINS");
            }
            date(p, s, sizeof s);
        }
        if (k == at && sure) strcpy(two, row[k].n ? "DELETE ALL ?" : "DELETE ?");
        fit(110, middle, one, 24, in.number ? 180 : 400, ink, 0);
        fit(in.number ? 310 : 526, middle, two, 24, in.number ? 440 : 164, k == at && sure ? PINK : TEAL, 0);
        text_end(852, middle, s, 20, ink, 0);
    }
    plate(SAVE_AT, at == rows);
    text(110, SAVE_AT + 22, "SAVE", 24, at == rows ? ORANGE : WHITE, 0);
    text(526, SAVE_AT + 22, offline ? online ? "ALL FIGHTS" : "OFFLINE ONLY" : online ? "ONLINE ONLY" : "OFF", 24, TEAL, 0);
    if (at < rows) {
        p = &fights[row[at].at];
        if (row[at].n) snprintf(s, sizeof s, "ITS FIGHTS : %d", row[at].n);
        else team(p, 0, one, sizeof one), team(p, 1, two, sizeof two), snprintf(s, sizeof s, "%s  VS  %s", one, two);
        shape(84, 551, 876, 586, 17, EXITS, 0, 0, 0, 960);
        text_mid(480, 568.5f, s, wide_of(s, 20) > 760 ? 20 * 760 / wide_of(s, 20) : 20, WHITE, 0);
        page_foot(sure ? "SELECT, OR DELETE, AGAIN : IT IS GONE" : row[at].n ? "ACCEPT : ITS FIGHTS.  SELECT : DELETE" : "ACCEPT : SEE IT.  SELECT : DELETE");
    } else page_foot(at > rows ? in.number ? "TO THE LIST" : "TO THE MAIN MENU" : online ? offline ? "OF THE ATOMISWAVE VERSION. THE LAST 400" : "THE FIGHTS OF NETPLAY. THE LAST 400" : "NONE IS KEPT");
}
