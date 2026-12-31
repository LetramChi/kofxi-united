/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* netplay.c - see netplay.h. The game goes on drawing what is behind, as in its GAME OPTION; the buttons, that come in from the sides, and the texts are drawn here
 * with the same shapes and colours, at the size of the window. The places are of a picture of 960 x 720. */
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "port.h"
#include "over.h"
#include "pen.h"
#include "options.h"
#include "window.h"
#include "room.h"
#include "netplay.h"
#include "router.h"
#include "watch.h"
#include "meet.h"
#include "hall.h"
#include "chat.h"
#include "check.h"

void sound_play(s32 sound, s32 how);
enum { MOVES = 0x125, CHOOSES = 0x126, GOES_BACK = 0x13E };

enum { CLOSED, MAIN, WAITS, CODE, FOUND, NAME, LIST, FILES, SAYS, LOOKS } page;       /* FOUND: the room, with the two; LOOKS: who watches it */
enum { CREATE, ENTER, NAMED, OUT, ITEMS };
#define ROW(i) (212 + 54 * (i))                 /* the first page's */
static int cursor, t, leaving, goes_to;         /* frames in this page; and since it goes to another */
static int fresh;                               /* something has changed: it is drawn again */
static char name[ROOM_NAME + 1], code[ROOM_CODE + 1], says[120];
static int set, loaded, boxes, picked, choice;
enum { COPIES, SEES, TRAINS, CLOSES, CHOICES };       /* in YOUR ROOM */
enum { THE_SET, THE_PEOPLE, SAYS_READY, TESTS, WRITES, PLAYS_ALONE, GOES };        /* where he is in the room */
enum { THE_LINES, THE_PHRASES, THE_NAMES };     /* what its box has */
static int stands = SAYS_READY, box, phrase, person, full, full_watch, lets = 1, comes;   /* full: the code is whole, and it is JOIN or WATCH; comes: from PRACTICE to the room */
static int ends;                                /* it is going out of it */
static int checks;                              /* BUTTON CHECK is over the room, or over the one that waits */
static HALL_IS told;                            /* who watches: how the room is */
static int waits, notes;                        /* the room is open and he is in PRACTICE; frames that what is said there is still to be seen */
static char note[80];
static const char *const sets[4] = { "CASUAL", "FT3", "FT5", "FT10" };
static struct { int key; unsigned long pads; int x, y, click, back; } in;

/* ---- what is kept, in kofxi.ini ---- */
static void load(void)
{
    char s[200];
    int here = 0;
    FILE *f = (ini_wait(), fopen("kofxi.ini", "r"));

    loaded = 1;
    if (!f) return;
    while (fgets(s, sizeof s, f)) {
        if (*s == '[') here = !strncmp(s, "[netplay]", 9);
        if (!here) continue;
        if (!strncmp(s, "netplay_name = ", 15)) s[15 + strcspn(s + 15, "\r\n")] = 0, snprintf(name, sizeof name, "%s", s + 15);
        if (!strncmp(s, "netplay_open_port = OFF", 23)) router_may = 0;
        if (!strncmp(s, "netplay_set = ", 14)) for (int i = 0; i < 4; i++) if (!strncmp(s + 14, sets[i], strlen(sets[i]))) set = i;
    }
    fclose(f);
}

static void keep(void)
{
    INI *f = ini_new();
    ini_put(f, "[netplay]\nnetplay_name = %s\nnetplay_set = %s\nnetplay_open_port = %s\n", name, sets[set], router_may ? "ON" : "OFF");
    ini_keep(f);
}

/* ---- the pages ---- */
static void go(int to) { if (to != FOUND && to != WAITS) checks = 0; page = to, t = leaving = 0, fresh = 1; }
int netplay_checks(void) { return checks; }
static void checks_it(void) { checks = 1, ends = 0, check_open(), room_checks(), go(page), sound_play(CHOOSES, 0); }
static void leave(int to) { if (!leaving) leaving = 1, goes_to = to; }
static void the_room(void);
static void ends_room(void);
static int has_left;                    /* frames that YOUR ROOM still says it */
static void to_log(const char *line)
{
    time_t now = time(0);
    struct tm *t = localtime(&now);
    port_log("%02d:%02d:%02d  %s\n", t->tm_hour, t->tm_min, t->tm_sec, line);
}
static void tell(const char *what) { snprintf(says, sizeof says, "%s", what); go(SAYS); }

int netplay_on(void) { return page != CLOSED; }
int netplay_dim(void) { return (leaving > 8 ? goes_to : page) > MAIN; }           /* the game draws it one frame later */
int netplay_cursor(void) { return cursor; }

static int copied, reaches;             /* the code, once there is one; the room called is there */
static int watches;                     /* it is REPLAYS, and not NETPLAY */
void netplay_replays(void)
{
    netplay_forget();
    memset(&in, 0, sizeof in);
    in.x = -1;
    watches = 1;
    watch_open();
    go(window_match_there() ? LIST : FILES);
}
void netplay_open(void)
{
    watches = 0;
    if (!loaded) load();
    arcade_ahead();
    cursor = CREATE;
    memset(&in, 0, sizeof in);
    in.x = -1;
    comes = 0;
    if (waits) waits = 0, choice = COPIES, the_room(), go(room_frame() == ROOM_FOUND ? FOUND : WAITS);         /* he comes back to his room */
    else go(window_match_there() ? MAIN : FILES);
}

static void the_room(void) { stands = SAYS_READY, box = THE_LINES, checks = 0, fresh = 1, room_is(0, 0), chat_written(); }

/* l: the line that the match leaves, if it does: the two are in their room again */
void netplay_back(const char *said, const NETLINE *l)
{
    int gone = said && !strcmp(said, "THE OTHER PLAYER HAS GONE");

    hall_plays(0);
    if (l && !l->taken && room_back(l, gone)) {
        the_room();
        if (gone) chat_empty(), has_left = 300, choice = COPIES;
        else if (*said) chat_add(CHAT_SAYS, "", said);
        go(gone ? WAITS : FOUND);
        return;
    }
    if (l && !l->taken) { NETLINE k = *l; line_close(&k.doors); }
    room_leave(), ends_room();
    if (page != CLOSED) { if (*said) tell(said); else go(MAIN); }
    else if (*said) snprintf(note, sizeof note, "%s", said), notes = 480;
}
/* a fight has been seen, or it was left: said */
void netplay_watched(const char *said)
{
    if (page != LOOKS) return;
    fresh = 1;
    if (*said) hall_close(), chat_empty(), tell(said);
}

/* ---- the room and who watches it ---- the host is in the middle: what one says he passes on to the others */
static void heard(int who, const char *whose, const char *text)
{
    HALL_SAYS k = { 'T', who };

    chat_add(who, whose, text);
    fresh = 1;
    sound_play(MOVES, 0);
    if (!room_hosts() || !hall_people()) return;
    snprintf(k.name, sizeof k.name, "%s", whose), snprintf(k.text, sizeof k.text, "%s", text);
    hall_send(0, &k, sizeof k);
}
static void says_it(const char *text)
{
    if (page == LOOKS) {                /* it is seen when it comes back from the host: in the same place for all */
        char s[ROOM_SAID + 2] = "T";
        room_clean(s + 1, text, ROOM_SAID);
        hall_send(0, s, strlen(s));
    } else if (room_say(room_hosts() ? CHAT_1P : CHAT_2P, 0, text)) heard(room_hosts() ? CHAT_1P : CHAT_2P, name, text);
}

static void tends(int state)            /* in each frame, whatever is seen */
{
    static HALL_IS was;
    static char asked_for[ROOM_CODE + 1];
    HALL_IS now;
    char b[200], s[ROOM_SAID + 1];
    int n, from, id, i;

    room_talk = heard;
    if (!room_hosts() || state == ROOM_NONE || state == ROOM_FAILED) return;
    if (*meet_token() && strcmp(asked_for, meet_code())) strcpy(asked_for, meet_code()), hall_host(meet_code(), meet_token(), room_version()), hall_lets(lets), memset(&was, 0, sizeof was);
    if (hall_frame() == HALL_OFF) return;
    while ((n = hall_next(&from, b, sizeof b - 1)) >= 0) {
        const char *who = 0;
        b[n] = 0;
        for (i = 0; i < hall_people(); i++) { const char *p = hall_person(i, &id); if (id == from) who = p; }
        if (*b != 'T' || !who) continue;
        room_clean(s, b + 1, ROOM_SAID);
        if (!*s) continue;
        snprintf(b, sizeof b, "%s", who);
        room_say(CHAT_WATCHES, b, s);
        heard(CHAT_WATCHES, b, s);
    }
    if (room_watching() != hall_people()) room_watched(hall_people()), fresh = 1;
    memset(&now, 0, sizeof now);
    now.letter = 'S';
    snprintf(now.name[0], sizeof now.name[0], "%s", name), snprintf(now.name[1], sizeof now.name[1], "%s", state == ROOM_WAITS ? "" : room_rival());
    now.set = room_mine()->set, now.state = state == ROOM_WAITS ? HALL_WAITS : HALL_ROOM_IS, now.people = hall_people();
    now.ready[0] = state == ROOM_FOUND && room_ready(), now.ready[1] = room_he_is() == ROOM_READY;
    if (now.people && memcmp(&was, &now, sizeof now)) was = now, hall_send(0, &now, sizeof now);
    while ((id = hall_came())) {
        hall_send(id, &now, sizeof now);
        for (i = chat_count(); i-- > 0; ) {                    /* and what was said before he came */
            const CHAT_LINE *l = chat_line(i);
            HALL_SAYS k = { 'T', l->who };
            snprintf(k.name, sizeof k.name, "%s", l->name), snprintf(k.text, sizeof k.text, "%s", l->text);
            hall_send(id, &k, sizeof k);
        }
    }
}
static void ends_room(void) { room_close(), hall_close(), chat_empty(), waits = 0, room_watched(0); }

/* the game's frames while the room is open and he plays PRACTICE. What has just happened is said large, and then small; START, held, goes to the room */
#define LOUD 420
static int loud, held_for;
static char under[80];
extern int port_to_menu;
void netplay_behind(void)
{
    static int was, before;
    static unsigned line_was;
    char s[80], b[80] = "";
    int state, he;
    extern u16 port_pad[];

    if (notes && !waits) notes--;
    if (!waits || page != CLOSED) { was = 0; return; }
    state = room_frame();
    tends(state);
    if (state == ROOM_FAILED) { snprintf(note, sizeof note, "%s", room_wrong()), *under = 0, loud = notes = 480, ends_room(), sound_play(GOES_BACK, 0); return; }
    if (comes) return;
    held_for = port_pad[0] & 8 && state == ROOM_FOUND ? held_for + 1 : 0;
    if (held_for > 55) { held_for = 0, comes = 1, room_is(0, 0), options_save(), port_to_menu = 1, port_restart(); }
    he = room_he_is();
    if (he == ROOM_CHECKS) he = ROOM_THINKS;
    if (state == ROOM_FOUND) {
        const char *who = *room_rival() ? room_rival() : "2P";
        const CHAT_LINE *l = chat_line(0);
        room_is(0, 1);
        if (was != ROOM_FOUND) before = 0, line_was = l ? l->number : 0;
        if (room_turned()) before = 0;
        if (l && l->number != line_was) line_was = l->number, before = -1, snprintf(note, sizeof note, "%s : %s", l->name, l->text), loud = LOUD, chat_seen();
        else if (before != he && (before != -1 || he == ROOM_READY)) {
            if (he == ROOM_READY || before == 0) loud = LOUD, sound_play(CHOOSES, 0);
            snprintf(note, sizeof note, he == ROOM_READY ? "%s IS READY" : "RIVAL FOUND : %s", who), before = he;
        }
        if (loud) loud--;
        if (!loud && before == -1) before = 0, snprintf(note, sizeof note, "%s", who);
        if (room_ping() >= 0) snprintf(b, sizeof b, "%d MS    %s    ", room_ping() / 5 * 5, sets[room_mine()->set & 3]);
        strcat(b, "HOLD START : YOUR ROOM");
        strcpy(under, b);
    } else {
        *under = 0;
        if (was == ROOM_FOUND) loud = 300, sound_play(GOES_BACK, 0), snprintf(note, sizeof note, "YOUR RIVAL HAS LEFT. THE ROOM IS STILL OPEN");
        else if (loud) loud--;
        else if (*room_mine()->code) {
            snprintf(s, sizeof s, "ROOM %.3s-%.3s : WAITING", room_mine()->code, room_mine()->code + 3);
            if (strcmp(note, s)) strcpy(note, s);
        }
    }
    was = state;
    notes = *note ? 1 : 0;
}
int netplay_wakes(void)
{
    if (page == CLOSED) { netplay_behind(); return 0; }
    if (leaving || (page != WAITS && page != CODE && page != FOUND)) return 0;
    tends(room_frame());
    return room_frame() == ROOM_STARTS;
}
void netplay_forget(void) { if (waits) ends_room(), notes = 0; }       /* he goes to the arcade version by himself */
int netplay_comes(void)                 /* the main menu goes to NETPLAY by itself: he has asked for his room */
{
    if (!comes || port_to_menu) return 0;
    comes = 0;
    return 1;
}

void netplay_input(int key, unsigned long pads, int x, int y, int click, int back)
{
    if (key) in.key = key;
    in.pads |= pads;
    if (x >= 0) in.x = x, in.y = y;
    in.click |= click;
    in.back |= back;
}

/* where the mouse is, in 960 x 720 */
static int gx, gy, gw = 640, gh = 480;
static int on(float x, float y, float w, float h)
{
    float mx = (in.x - gx) * 960.0f / gw, my = (in.y - gy) * 720.0f / gh;
    return in.x >= 0 && mx >= x && mx < x + w && my >= y && my < y + h;
}
int page_mouse(float x, float y, float w, float h) { return on(x, y, w, h); }
void page_sound(int sound) { sound_play(sound, 0); }
void page_keeps(void) { options_save(); }
const char page_back[] = "BACK TO THE ROOM";
static int on_exit(void) { return on(722, 600, 168, 41); }

static char typed(int key)
{
    if (key >= 0x60 && key <= 0x69) return '0' + key - 0x60;
    return (key >= '0' && key <= '9') || (key >= 'A' && key <= 'Z') ? key : 0;
}

/* a letter with the gamepad: the next one, or the one before */
static char turn(char c, const char *from, int way)
{
    int n = strlen(from), at = c ? strchr(from, c) ? strchr(from, c) - from : 0 : way > 0 ? -1 : 0;
    return from[(at + way + n) % n];
}

/* ---- YOUR NAME: one line, as it is said, and a keyboard for who has only a gamepad ---- */
#define KEYS_WIDE 13
#define KEY_X(i) (130 + 54.25f * (i))
#define KEY_Y(i) (281 + 50 * (i))
static int line, column, small, moves;          /* moves: only what is over the keys is drawn again */
static char name_was[ROOM_NAME + 1];
static const char keys[4][KEYS_WIDE + 1] = { "ABCDEFGHIJKLM", "NOPQRSTUVWXYZ", "0123456789-._", "\xD1|()[]!?+*&#/" };
static char key_letter(int i, int j) { char c = keys[i][j]; return small && ((c >= 'A' && c <= 'Z') || c == '\xD1') ? c + 32 : c; }
int netplay_types(void) { return !checks && (page == NAME || ((page == FOUND || page == LOOKS) && box == THE_LINES)) && !leaving; }
int netplay_letters(void) { return page == NAME || page == CODE || checks; }
static void aim(int i, int j) { if (line != i || column != j) line = i, column = j, moves = 1, sound_play(MOVES, 0); }
static void adds(char c)
{
    int n = strlen(name);
    if (!((c >= ' ' && c <= '~') || (unsigned char)c > 0xA0) || n >= ROOM_NAME || (c == ' ' && !n)) return;
    name[n] = c, name[n + 1] = 0, moves = 1, sound_play(MOVES, 0);
}

static const char *said_set(int set)
{
    static char s[60];
    snprintf(s, sizeof s, "THE SET IS NOW %s. READY AGAIN ?", sets[set & 3]);
    return s;
}
static void call(void)
{
    if (!room_call(code, name)) return;
    boxes = 1;
    fresh = 1;
}
static void look_at(void)               /* WATCH */
{
    room_close();
    chat_empty(), memset(&told, 0, sizeof told);
    box = THE_LINES, stands = WRITES;
    hall_watch(code, name, room_version());
    go(LOOKS);
}

/* writing, in the room or watching it: with a keyboard at once; CHAT has the phrases of who plays with a gamepad. 1: the key was for it */
static int writes(int key, int up, int down, int less, int more, int ok, int back)
{
    int was = phrase;

    if (box == THE_PHRASES) {
        if (up || down) phrase = (phrase + (up ? CHAT_PHRASES - 2 : 2)) % CHAT_PHRASES;
        if (less || more) phrase ^= 1;
        if (phrase != was) sound_play(MOVES, 0), fresh = 1;
        if (ok) says_it(chat_phrases[phrase]);
        if (ok || back) box = THE_LINES, fresh = 1;
        return 1;
    }
    if (key & CHAT_TYPED && key < 0x300) { if (chat_key(key) == CHAT_CHANGED) fresh = 1; return 1; }
    if ((key == KEY_BACKSPACE || key == KEY_ENTER || key == KEY_ESC) && *chat_writing()) {
        if (chat_key(key) == CHAT_SENDS) says_it(chat_writing()), chat_written();
        fresh = 1;
        return 1;
    }
    return 0;
}
static void phrases(void) { box = THE_PHRASES, phrase = 0, fresh = 1, sound_play(CHOOSES, 0); }

int netplay_frame(void)
{
    static ROOM list[4];
    static int rooms, was = -1, ping_was;
    int key = in.key, up, down, less, more, ok, back, out, i, n, state = ROOM_NONE;
    unsigned long p = in.pads;
    char c;

    if (page == CLOSED) return 1;
    t++;
    if (leaving) {
        memset(&in, 0, sizeof in), in.x = -1;
        if (++leaving < 10) return 0;
        if (goes_to == CLOSED) { ends_room(); page = CLOSED; return 1; }
        if (ends) ends = checks = 0, stands = SAYS_READY;
        go(goes_to);
        return 0;
    }
    up = key == KEY_UP || p & PAD_UP;
    down = key == KEY_DOWN || p & PAD_DOWN;
    less = key == KEY_LEFT || p & PAD_LEFT;
    more = key == KEY_RIGHT || p & PAD_RIGHT;
    ok = key == KEY_ENTER || p & PAD_A;         /* not START: in the game's own menus it does nothing */
    back = key == KEY_ESC || p & PAD_B || in.back;
    out = in.click && on_exit();
    if (page == WAITS || page == FOUND) {
        static char mine[120];
        if (strcmp(mine, check_device())) snprintf(mine, sizeof mine, "%s", check_device()), fresh = 1;         /* a gamepad comes or goes */
    }
    if (page == WAITS || page == CODE || page == FOUND) {
        state = room_frame();
        tends(state);
        if (page == WAITS && !copied && *room_mine()->code) copied = 1, window_copy(room_mine()->code), fresh = 1;       /* it has come, from the code server */
        if ((page == CODE ? room_meets() : page == WAITS ? room_reach() : 0) != reaches) reaches = page == CODE ? room_meets() : page == WAITS ? room_reach() : 0, fresh = 1;
        if (state != was || (page == FOUND && room_seconds() * 100000 + room_he_is() * 10000 + room_ping() / 5 != ping_was)) fresh = 1;
        was = state, ping_was = room_seconds() * 100000 + room_he_is() * 10000 + room_ping() / 5;
        if (state == ROOM_FOUND && page != FOUND) { sound_play(CHOOSES, 0); if (page == CODE) chat_empty(); n = checks, the_room(); if (n) checks = 1, room_checks(); room_turned(); go(FOUND); return 0; }
        if (page == FOUND && room_turned()) { chat_add(CHAT_SAYS, "", said_set(room_mine()->set)); fresh = 1; if (!room_hosts()) sound_play(CHOOSES, 0); }
        if (state == ROOM_WAITS && page == FOUND) { sound_play(GOES_BACK, 0); chat_empty(); go(WAITS); has_left = 300; return 0; }
        if (page == WAITS && has_left && !--has_left) fresh = 1;
        if (state == ROOM_FAILED) { char why[120]; snprintf(why, sizeof why, "%s", room_wrong()); ends_room(); tell(why); return 0; }
        if (state == ROOM_STARTS) {
            NETLINE l;
            hall_plays(1);
            if (room_line(&l)) window_match(&l, name, set);
            return 0;                   /* it comes back in netplay_back */
        }
    }
    if (checks) {
        if (page == FOUND && chat_unseen()) chat_seen();
        if ((i = check_frame(key, p, in.click, out || in.back))) fresh = 1;
        if (i == 1) ends = 1, room_is(0, 0), leave(page);
        memset(&in, 0, sizeof in), in.x = -1;
        return 0;
    }
    switch (page) {
    case MAIN:
        n = cursor;
        if (up || down) cursor = (cursor + (up ? ITEMS - 1 : 1)) % ITEMS;
        for (i = 0; i < 3; i++) if (on(70, ROW(i), 660, 41)) { cursor = i; if (in.click) ok = 1; }
        if (on_exit()) cursor = OUT;
        if (n != cursor) sound_play(MOVES, 0), fresh = 1;
        if (cursor == CREATE && (less || more)) set = (set + (less ? 3 : 1)) & 3, sound_play(MOVES, 0), fresh = 1;
        if (back || out || (ok && cursor == OUT)) { sound_play(GOES_BACK, 0); keep(); leave(CLOSED); break; }
        if (!ok) break;
        sound_play(CHOOSES, 0);
        if (cursor == NAMED) { strcpy(name_was, name); small = 0; if (*name) line = 4, column = 3; else line = column = 0; leave(NAME); break; }
        keep();
        if (cursor == CREATE) {
            room_note = hall_note = to_log;
            if (!room_create(name, set)) { tell(room_wrong()); break; }
            copied = has_left = 0;
            chat_empty();
            choice = COPIES;
            leave(WAITS);
        } else {
            room_note = hall_note = to_log;
            if (!room_look()) { tell(room_wrong()); break; }
            memset(code, 0, sizeof code), boxes = picked = rooms = full = full_watch = 0;
            leave(CODE);
        }
        break;
    case WAITS:
        n = choice;
        if (up || less) choice = (choice + CHOICES - 1) % CHOICES;
        if (down || more) choice = (choice + 1) % CHOICES;
        for (i = 0; i < 3; i++) if (on(110 + 252 * i, 520, 236, 41)) { choice = i; if (in.click) ok = 1; }
        if (on_exit()) choice = CLOSES;
        if (n != choice) sound_play(MOVES, 0), fresh = 1;
        if (back || out || (ok && choice == CLOSES)) { sound_play(GOES_BACK, 0); ends_room(); leave(MAIN); }
        else if (ok && choice == COPIES) sound_play(CHOOSES, 0), window_copy(room_mine()->code);
        else if (ok && choice == SEES) checks_it();
        else if (ok) { sound_play(CHOOSES, 0); waits = 1, notes = 1, *note = loud = 0, page = CLOSED; return 2; }
        break;
    case CODE:
        n = room_list(list, 4);
        if (n != rooms) rooms = n, fresh = 1;
        if (picked >= rooms) picked = rooms ? rooms - 1 : 0;
        if (back || out) {
            if (boxes && !out && key != KEY_ESC && *code && state != ROOM_CALLS) { full = 0; code[strlen(code) - 1] = 0; fresh = 1; break; }
            sound_play(GOES_BACK, 0); ends_room(); leave(MAIN);
            break;
        }
        if (state == ROOM_CALLS) break;
        if (full) {                     /* the code is there: to play, or to see */
            i = full_watch;
            if (less || more || up || down) full_watch = !full_watch;
            if (key == KEY_BACKSPACE) { full = 0, code[ROOM_CODE - 1] = 0, boxes = fresh = 1; break; }
            for (i = 0; i < 2; i++) if (on(196 + 292 * i, 520, 276, 41)) { if (full_watch != i) full_watch = i, fresh = 1; if (in.click) ok = 1; }
            if (less || more || up || down) sound_play(MOVES, 0), fresh = 1;
            if (ok) { sound_play(CHOOSES, 0); if (full_watch) look_at(); else call(); }
            break;
        }
        for (i = 0; i < rooms; i++) if (on(150, 384 + 46 * i, 660, 44)) { if (picked != i || boxes) picked = i, boxes = 0, fresh = 1; if (in.click) ok = 1; }
        n = strlen(code);
        if (key == KEY_PASTE) {
            char s[64];
            if (window_paste(s, sizeof s)) {
                memset(code, 0, sizeof code);
                for (i = n = 0; s[i] && n < ROOM_CODE; i++) if ((c = room_letter(s[i]))) code[n++] = c;
                boxes = 1, fresh = 1;
                if (n == ROOM_CODE) sound_play(CHOOSES, 0), full = 1;
            }
        } else if ((c = typed(key)) && (c = room_letter(c)) && n < ROOM_CODE) {
            code[n] = c, boxes = 1, fresh = 1, sound_play(MOVES, 0);
            if (n + 1 == ROOM_CODE) full = 1;
        } else if (key == KEY_BACKSPACE && n) code[n - 1] = 0, fresh = 1;
        else if (rooms && !boxes) {
            if (up || down) picked = (picked + (up ? rooms - 1 : 1)) % rooms, sound_play(MOVES, 0), fresh = 1;
            if (less || more) boxes = 1, fresh = 1;
            if (ok) sound_play(CHOOSES, 0), strcpy(code, list[picked].code), full = boxes = fresh = 1, full_watch = list[picked].busy;
        } else {                        /* with the gamepad: up and down, the letter; right, the next one */
            if (up || down) {
                if (!n) n = 1;
                code[n - 1] = turn(code[n - 1], room_letters, up ? 1 : -1);
                boxes = 1, fresh = 1, sound_play(MOVES, 0);
            }
            if ((more || ok) && n && n < ROOM_CODE) code[n] = code[n - 1], fresh = 1, sound_play(MOVES, 0);
            else if (ok && n == ROOM_CODE) sound_play(CHOOSES, 0), full = fresh = 1;
            else if (less && n) { code[n - 1] = 0; fresh = 1; sound_play(MOVES, 0); }
            else if (less && rooms) boxes = 0, fresh = 1;
        }
        break;
    case FOUND: {
        static const struct { float x, y, w; } places[GOES] = { { 130, 252, 216 }, { 614, 252, 216 }, { 110, 528, 176 }, { 298, 528, 176 }, { 486, 528, 176 }, { 674, 528, 176 } };
        int host = room_hosts();

        if (chat_unseen()) chat_seen();
        if (box == THE_NAMES) {         /* who watches: the host may take him out */
            n = hall_people();
            if (person >= n) person = n - 1;
            if (n && (up || down)) person = (person + (up ? n - 1 : 1)) % n, sound_play(MOVES, 0), fresh = 1;
            if (n && ok) {
                const char *who = hall_person(person, &i);
                char s[60];
                snprintf(s, sizeof s, "%s IS OUT", who);
                chat_take_out(who), hall_remove(i), chat_add(CHAT_SAYS, "", s), sound_play(GOES_BACK, 0);
            }
            if (!n || ok || back || out) box = THE_LINES, fresh = 1;
            break;
        }
        if (writes(key, up, down, less, more, ok, back)) break;
        n = stands;
        for (i = 0; i < GOES; i++) if ((host || i > THE_PEOPLE) && on(places[i].x, places[i].y, places[i].w, 41)) { stands = i; if (in.click) ok = 1; }
        if (on_exit()) stands = GOES;
        if (up) stands = stands == GOES ? SAYS_READY : stands > THE_PEOPLE ? host ? THE_PEOPLE : stands : !stands ? GOES : stands - 1;
        if (down) stands = stands == GOES ? host ? THE_SET : SAYS_READY : stands > THE_PEOPLE ? GOES : stands + 1;
        if (less || more) {
            if (stands == THE_SET) room_set((room_mine()->set + (less ? 3 : 1)) & 3), sound_play(MOVES, 0), fresh = 1;
            else if (stands == THE_PEOPLE) lets = !lets, hall_lets(lets), sound_play(MOVES, 0), fresh = 1;
            else if (stands == GOES) stands = PLAYS_ALONE;
            else stands = less ? stands == SAYS_READY ? GOES : stands - 1 : stands + 1;
        }
        if (n != stands) sound_play(MOVES, 0), fresh = 1;
        if (back || out || (ok && stands == GOES)) { sound_play(GOES_BACK, 0); ends_room(); leave(MAIN); break; }
        if (!ok) break;
        fresh = 1;
        if (stands == SAYS_READY) room_is(!room_ready(), 0), sound_play(room_ready() ? CHOOSES : GOES_BACK, 0);
        else if (stands == TESTS) checks_it();
        else if (stands == WRITES) phrases();
        else if (stands == THE_SET) room_set((room_mine()->set + 1) & 3), sound_play(MOVES, 0);
        else if (stands == THE_PEOPLE) {
            if (hall_people()) box = THE_NAMES, person = 0, sound_play(CHOOSES, 0);
            else lets = !lets, hall_lets(lets), sound_play(MOVES, 0);
        } else { sound_play(CHOOSES, 0); room_is(0, 1); waits = 1, notes = 1, *note = loud = 0, page = CLOSED; return 2; }
        break;
    }
    case LOOKS: {
        static unsigned char b[HALL_LONG];
        static int is_was;
        static const char *const over[] = { "WATCHING NEEDS INTERNET", "NOBODY HAS THAT ROOM. IS THE CODE RIGHT ?", "THE OTHER PLAYERS HAVE ANOTHER VERSION", "THERE IS NO PLACE FOR ONE MORE",
                                            "THIS ROOM IS NOT TO BE WATCHED", "THE HOST HAS TAKEN YOU OUT OF THE ROOM", "THE ROOM IS CLOSED" };
        i = hall_frame();
        if (i != is_was) is_was = i, fresh = 1;
        if (i > HALL_LOST) { hall_close(), chat_empty(), sound_play(GOES_BACK, 0), tell(over[i - HALL_NO_NET]); break; }
        while ((n = hall_next(0, b, sizeof b)) >= 0) {
            if (*b == 'S' && n == sizeof told) memcpy(&told, b, n), told.name[0][24] = told.name[1][24] = 0, fresh = 1;
            else if (*b == 'T' && n == sizeof(HALL_SAYS)) {
                HALL_SAYS *k = (HALL_SAYS *)b;
                char s[ROOM_SAID + 1];
                k->name[24] = k->text[63] = 0;
                room_clean(s, k->text, ROOM_SAID);
                chat_add(k->who < CHAT_SAYS ? k->who : CHAT_SAYS, k->name, s), fresh = 1, sound_play(MOVES, 0);
            } else if (*b == 'F' && window_match_there()) { window_watch(b, n, &told); break; }        /* a fight: the arcade version shows it, and asks for the rest */
        }
        chat_seen();
        if (writes(key, up, down, less, more, ok, back)) break;
        n = stands;
        if (on(362, 528, 236, 41)) { stands = WRITES; if (in.click) ok = 1; }
        if (on_exit()) stands = GOES;
        if (up || down || less || more) stands = stands == WRITES ? GOES : WRITES;
        if (n != stands) sound_play(MOVES, 0), fresh = 1;
        if (back || out || (ok && stands == GOES)) { sound_play(GOES_BACK, 0); hall_close(), chat_empty(); leave(MAIN); }
        else if (ok) phrases();
        break;
    }
    case NAME:
        n = strlen(name);
        i = KEYS_WIDE * line + column;
        if (key & KEY_TYPED && key < 0x300) { adds(key & 0xFF); line = 4, column = 3; break; }      /* and ENTER is DONE */
        if (key == KEY_PASTE) {
            char s[64];
            if (window_paste(s, sizeof s)) { for (i = 0; s[i]; i++) adds(s[i]); line = 4, column = 3; }
            break;
        }
        if (in.click || in.x >= 0) {
            for (i = 0; i < 4 * KEYS_WIDE; i++) if (on(KEY_X(i % KEYS_WIDE), KEY_Y(i / KEYS_WIDE), 49, 42)) { aim(i / KEYS_WIDE, i % KEYS_WIDE); if (in.click) ok = 1; }
            for (i = 0; i < 4; i++) if (on(130 + 176.7f * i, 489, 170, 39)) { aim(4, i); if (in.click) ok = 1; }
        }
        if (up || down) i = (line + (up ? 4 : 1)) % 5, aim(i, i == 4 && line != 4 ? column * 4 / KEYS_WIDE : line == 4 && i != 4 ? column * 13 / 4 + 1 : column);
        if (less || more) { int all = line == 4 ? 4 : KEYS_WIDE; aim(line, (column + (less ? all - 1 : 1)) % all); }
        if (p & PAD_START) line = 4, column = 3;
        if (out || key == KEY_ESC || (in.back && !in.click)) { sound_play(GOES_BACK, 0); strcpy(name, name_was); leave(MAIN); break; }
        if (key == KEY_BACKSPACE || p & PAD_B) { if (n) name[n - 1] = 0, moves = 1, sound_play(MOVES, 0); break; }
        if (!ok) break;
        if (line < 4) { c = key_letter(line, column); adds(c); break; }
        if (column == 0) small = !small, fresh = 1, sound_play(MOVES, 0);
        else if (column == 1) adds(' ');
        else if (column == 2) { if (n) name[n - 1] = 0, moves = 1, sound_play(MOVES, 0); }
        else {
            for (i = 0; name[i] == ' '; ) i++;
            memmove(name, name + i, strlen(name + i) + 1);
            for (n = strlen(name); n && name[n - 1] == ' '; ) name[--n] = 0;
            sound_play(CHOOSES, 0);
            keep();
            leave(MAIN);
        }
        break;
    case LIST: {
        PRESSED now = { up, down, less, more, ok, back, out, key == KEY_DELETE || p & PAD_BACK, in.click };
        if ((i = watch_frame(&now)) == 1) leave(CLOSED);
        else if (i) fresh = 1;
        break;
    }
    case FILES:
        if (back || out) { sound_play(GOES_BACK, 0); leave(CLOSED); break; }
        if (in.click && on(150, 398, 660, 44)) ok = 1;
        if (ok) {
            sound_play(CHOOSES, 0);
            window_match_ready();
        } else if (t % 30 == 0 && window_match_there()) go(watches ? LIST : MAIN);
        break;
    case SAYS:
        if (back || out || ok || in.click) { sound_play(GOES_BACK, 0); ends_room(); leave(MAIN); }
        break;
    default: break;
    }
    memset(&in, 0, sizeof in), in.x = -1;
    return 0;
}

/* ---- the drawing ---- */
static float slide(int i)               /* how far it is still from its place: they come in one after the other, and leave together */
{
    float from = (t - 1 - 3 * i) * 60.0f;
    if (leaving) return leaving * 60.0f;
    return from >= 420 ? 0 : from < 0 ? 420 : 420 - from;
}

static void left_button(int i, const char *s, const char *value, int chosen)
{
    float x = 70 - slide(i), y = ROW(i);

    if (value) {
        float w = wide_of(value, 25) + 60, size = 25;
        if (w < 136) w = 136;
        if (w > 440) size = 25 * 380 / (w - 60), w = 440;
        shape(x + 372, y, x + 372 + w, y + 41, 20, GREY, DARK, 3, 70, 889);
        if (x > -300) text_mid(x + 372 + w / 2, y + 20.5f, value, size, WHITE, 0);
    }
    shape(x - 60, y, x + 360, y + 41, 20, chosen ? CHOSEN : GREY, DARK, 3, 70, 889);
    if (x > 40) text(x + 32, y + 20.5f, s, 30, WHITE, 0);
}

static void exit_button(int chosen)
{
    float x = 722 + slide(1) / 2;
    shape(x, 600, x + 230, 641, 20, chosen ? CHOSEN : EXITS, DARK, 3, 70, 889);
    if (x < 740) text_mid(x + 84, 620.5f, "EXIT", 30, WHITE, 0);
}
static void button(float x, float y, float w, const char *s, int chosen)
{
    shape(x, y, x + w, y + 41, 20, chosen ? CHOSEN : EXITS, DARK, 3, 0, 960);
    text_mid(x + w / 2, y + 20.5f, s, 26, WHITE, 0);
}

void page_head(const char *s) { text_mid(700, 122, s, 30, WHITE, ORANGE); }
void page_foot(const char *s)         /* on a plate: the drawing of the floor goes behind */
{
    shape(84, 603, 706, 638, 17, EXITS, 0, 0, 0, 960);
    text_mid(395, 620.5f, s, wide_of(s, 20) > 590 ? 18 : 20, WHITE, 0);
}
static void middle(float y, const char *s, float size) { text_mid(480, y, s, size, WHITE, DARK); }

static void row(float y, const char *a, const char *b, int chosen, float split)
{
    unsigned e = 0, ink = chosen ? ORANGE : WHITE;
    if (!chosen) shape(150, y - 1, 810, y + 41, 21, EXITS, 0, 0, 0, 960), e = 0;
    else shape(150, y - 2, 810, y + 42, 22, CHOSEN, 0, 0, 0, 960), shape(164, y + 1, 796, y + 39, 19, WHITE, 0, 0, 0, 960);
    text_end(split, y + 20, a, 27, ink, e);
    text(split + 18, y + 20, ":", 27, ink, e);
    text(split + 56, y + 20, b, wide_of(b, 27) > 734 - split ? 27 * (734 - split) / wide_of(b, 27) : 27, TEAL, e);
}

static void letters(float y, const char *s, int room, int at, float w)          /* a letter in each box; and a dash in the middle of a code */
{
    int i, dash = room == ROOM_CODE;
    float x = 480 - (room * (w + 12) - 12 + (dash ? 32 : 0)) / 2;
    char one[2] = { 0, 0 };

    for (i = 0; i < room; i++, x += w + 12) {
        if (dash && i == 3) shape(x, y + 40, x + 20, y + 48, 0, WHITE, 0, 0, 0, 960), x += 32;
        shape(x, y, x + w, y + 88, 14, WHITE, i == at ? CHOSEN : DARK, i == at ? 6 : 3, 0, 960);
        if (i < (int)strlen(s)) one[0] = s[i], text_mid(x + w / 2, y + 44, one, w * 0.69f, ORANGE, 0);
    }
}

static void player(float x, const char *place, const char *who, const char *sub, unsigned c)
{
    text_mid(x, 268, place, 30, c, WHITE);
    text_mid(x, 320, who, wide_of(who, 42) > 324 ? 42 * 324 / wide_of(who, 42) : 42, WHITE, c);
    if (sub) text_mid(x, 366, sub, 22, ORANGE, WHITE);
}

/* ---- the room ---- */
static void the_two(const char *a, const char *b, const char *between)
{
    text_mid(260, 176, a, wide_of(a, 36) > 330 ? 36 * 330 / wide_of(a, 36) : 36, WHITE, PINK);
    text_mid(700, 176, b, wide_of(b, 36) > 330 ? 36 * 330 / wide_of(b, 36) : 36, WHITE, BLUE);
    text_mid(480, 176, between, *between == 'V' ? 40 : 46, WHITE, ORANGE);
}
static void plate(float x, int how)
{
    const char *s = how == ROOM_READY ? "READY" : how == ROOM_TRAINS ? "IN TRAINING" : how == ROOM_CHECKS ? "CHECKING BUTTONS" : "NOT READY";
    float w = wide_of(s, 21) + 44;
    shape(x - w / 2, 204, x + w / 2, 238, 17, how == ROOM_READY ? 0xFF2FA84Fu : EXITS, DARK, 3, 0, 960);
    text_mid(x, 221, s, 21, WHITE, 0);
}
static void cell(float x, const char *a, const char *b, int chosen, int turns)
{
    float w;
    char s[24];
    float size = 21;
    snprintf(s, sizeof s, turns && chosen ? "< %s >" : "%s", b);
    if ((w = wide_of(a, size) + 12 + wide_of(s, size)) > 188) size *= 188 / w, w = 188;
    shape(x, 252, x + 216, 290, 19, chosen ? CHOSEN : EXITS, DARK, chosen ? 3 : 0, 0, 960);
    text(x + 108 - w / 2, 271, a, size, WHITE, 0);
    text(x + 108 + w / 2 - wide_of(s, size), 271, s, size, chosen ? WHITE : 0xFF7BE8D8u, 0);
}
static void the_box(void)
{
    int i;

    shape(110, 302, 850, 516, 16, 0xD0202020u, DARK, 2, 0, 960);
    if (box == THE_PHRASES) {
        for (i = 0; i < CHAT_PHRASES; i++) {
            float x = 128 + (i & 1) * 358, y = 318 + (i >> 1) * 63;
            shape(x, y, x + 346, y + 52, 18, i == phrase ? CHOSEN : EXITS, DARK, 2, 0, 960), text_mid(x + 173, y + 26, chat_phrases[i], 23, WHITE, 0);
        }
        return;
    }
    if (box == THE_NAMES) {
        for (i = 0; i < hall_people(); i++) {
            float x = 128 + (i & 1) * 358, y = 312 + (i >> 1) * 50;
            const char *who = hall_person(i, 0);
            shape(x, y, x + 346, y + 42, 16, i == person ? CHOSEN : EXITS, DARK, 2, 0, 960), text_mid(x + 173, y + 21, who, wide_of(who, 21) > 320 ? 21 * 320 / wide_of(who, 21) : 21, WHITE, 0);
        }
        return;
    }
    chat_draw(130, 310, 830, 464, 20, CHAT_LINES, 1);
    shape(124, 472, 836, 508, 12, WHITE, DARK, 2, 0, 960);
    if (*chat_writing()) {
        char s[ROOM_SAID + 2];
        float size;
        snprintf(s, sizeof s, "%s_", chat_writing());
        size = wide_of(s, 20) > 690 ? 20 * 690 / wide_of(s, 20) : 20;
        text(138, 490, s, size, ORANGE, 0);
    } else text(138, 490, "WRITE HERE", 18, 0xFFB4B4B4u, 0);
}

static void the_buttons(float y) { const char *s = check_device(); text_mid(480, y, s, wide_of(s, 18) > 740 ? 18 * 740 / wide_of(s, 18) : 18, WHITE, DARK); }

static void a_key(int i, int j, int chosen)
{
    static const char *const does[4] = { "a / A", "SPACE", "DELETE", "DONE" };
    char one[2] = { 0, 0 };

    if (i == 4) {
        shape(130 + 176.7f * j, 489, 300 + 176.7f * j, 528, 19, chosen ? CHOSEN : EXITS, DARK, 3, 0, 960);
        text_mid(215 + 176.7f * j, 508.5f, does[j], 24, WHITE, 0);
        return;
    }
    shape(KEY_X(j), KEY_Y(i), KEY_X(j) + 49, KEY_Y(i) + 42, 9, chosen ? CHOSEN : WHITE, DARK, 2, 0, 960);
    *one = key_letter(i, j);
    text_mid(KEY_X(j) + 24.5f, KEY_Y(i) + 21.5f, one, 26, chosen ? WHITE : ORANGE, 0);
}
static void the_name(void)              /* the line, and the key where he is */
{
    char s[20];
    float size = 38, w = wide_of(name, size);

    if (w > 640) size *= 640 / w, w = 640;
    text(158, 208, name, size, ORANGE, 0);
    shape(158 + w + 5, 187, 158 + w + 8, 228, 0, DARK, 0, 0, 0, 960);
    snprintf(s, sizeof s, "%d / %d", (int)strlen(name), ROOM_NAME);
    text_end(830, 257, s, 19, WHITE, DARK);
    a_key(line, column, 1);
}

void netplay_over(int x, int y, int w, int h)
{
    static int bw, bh, bx, by;
    static ROOM list[4];
    char s[80];
    int i, n;

    LAYER *l = &over[OVER_NET], *rows = &over[OVER_NET_ROWS], *way_out = &over[OVER_NET_EXIT];
    static char noted[80];
    static float moved[4];
    int first, exits, calls;

    gx = x, gy = y, gw = w, gh = h;
    if (page == CLOSED) {
        if (rows->dots) over_none(rows);
        if (way_out->dots) over_none(way_out);
        static char under_was[80];
        static int loud_was;
        if (!notes) { if (l->dots) over_none(l); *noted = 0; }
        else if (bw != w || bh != h || bx != x || by != y || strcmp(noted, note) || strcmp(under_was, under) || loud_was != !!loud) {
            float size = wide_of(note, 27) > 560 ? 27 * 560 / wide_of(note, 27) : 27, wide;
            strcpy(noted, note), strcpy(under_was, under), loud_was = !!loud, bw = w, bh = h, bx = x, by = y;
            if (loud) {                         /* under the clock: something has just happened */
                if (!pen_part(l, x, y, h, 160, 150, 800, *under ? 252 : 212)) return;
                size = wide_of(note, 27) > 560 ? 27 * 560 / wide_of(note, 27) : 27;
                shape(180, 156, 780, *under ? 244 : 204, 20, strstr(note, "IS READY") ? CHOSEN : 0xF0545850u, DARK, 3, 0, 960);
                text_mid(480, *under ? 184 : 180, note, size, WHITE, 0);
                if (*under) text_mid(480, 221, under, 20, WHITE, 0);
            } else {
                char one[170];
                snprintf(one, sizeof one, "%s%s%s", note, *under ? "    " : "", *under ? "HOLD START : YOUR ROOM" : "");
                if (!pen_part(l, x, y, h, 210, 676, 750, 716)) return;
                size = wide_of(one, 18) > 500 ? 18 * 500 / wide_of(one, 18) : 18, wide = wide_of(one, size) + 40;
                shape(480 - wide / 2, 680, 480 + wide / 2, 712, 16, EXITS, DARK, 2, 0, 960);
                text_mid(480, 696.5f, one, size, WHITE, 0);
            }
        }
        fresh = 1;
        return;
    }
    *noted = 0;
    first = bw != w || bh != h || bx != x || by != y || fresh;
    /* what comes in and goes out has layers of its own: the rest is drawn only when it changes */
    exits = checks ? 0 : page == MAIN ? cursor == OUT : page == WAITS ? choice == CLOSES : page == LIST ? watch_exits() : page == FOUND || page == LOOKS ? stands == GOES && box == THE_LINES : page == SAYS;
    if (first || moved[3] != slide(1)) {
        moved[3] = slide(1);
        if (pen_part(way_out, x, y, h, 716, 596, 892, 646)) exit_button(exits);
    }
    if (page == NAME) { if ((first || moves) && pen_part(rows, x, y, h, 126, 172, 890, 534)) the_name(); moves = 0; }
    else if (checks) { if ((first || check_moves()) && pen_part(rows, x, y, h, CHECK_PART)) check_panel(); }
    else if (page != MAIN) { if (rows->dots) over_none(rows); }
    else if (first || moved[0] != slide(0) || moved[1] != slide(1) || moved[2] != slide(2)) {
        for (i = 0; i < 3; i++) moved[i] = slide(i);
        if (pen_part(rows, x, y, h, 66, ROW(0) - 4, 892, ROW(2) + 46)) {
            left_button(0, "CREATE ROOM", sets[set], cursor == CREATE);
            left_button(1, "ENTER CODE", 0, cursor == ENTER);
            left_button(2, "YOUR NAME", *name ? name : "- - -", cursor == NAMED);
        }
    }
    if (!first) return;
    bw = w, bh = h, bx = x, by = y, fresh = 0;
    if (!pen_on(l, x, y, w, h)) return;
    if (page != LIST) title(watches ? "REPLAYS" : "NETPLAY");
    if (checks) {
        check_draw();
        if (page == FOUND) snprintf(s, sizeof s, "RIVAL :  %s", *room_rival() ? room_rival() : room_hosts() ? "PLAYER 2" : "PLAYER 1"), text(110, 130, s, 20, WHITE, DARK);
        return;
    }
    switch (page) {
    case MAIN:
        page_foot(cursor == CREATE ? "LEFT / RIGHT : CASUAL  FT3  FT5  FT10" : cursor == ENTER ? "YOUR RIVAL'S CODE" : cursor == NAMED ? "WHAT YOUR RIVAL SEES" : "TO THE MAIN MENU");
        break;
    case WAITS:
        page_head("YOUR ROOM");
        letters(196, room_mine()->code, ROOM_CODE, -1, 78);
        middle(320, has_left ? "YOUR RIVAL HAS LEFT. THE ROOM IS STILL OPEN" : *room_mine()->code ? room_reach() == ROOM_NEAR ? "COPIED ! ONLY PCS IN THIS NETWORK CAN USE IT" : "COPIED ! SEND IT TO YOUR RIVAL" : "GETTING YOUR CODE...", 24);
        row(400, "SET", sets[room_mine()->set & 3], 0, 450);
        row(448, "WHO CAN JOIN", room_reach() == ROOM_ANYWHERE ? "ANYONE WITH THE CODE" : room_reach() == ROOM_NEAR ? "ONLY THIS NETWORK" : "...", 0, 450);
        button(110, 520, 236, "COPY CODE", choice == COPIES);
        button(362, 520, 236, "BUTTONS", choice == SEES);
        button(614, 520, 236, "PRACTICE", choice == TRAINS);
        the_buttons(580);
        page_foot(choice == TRAINS ? "PLAY WHILE YOU WAIT : YOUR ROOM GOES ON" : choice == SEES ? "TRY THEM, AND CHANGE THEM" : choice == CLOSES ? "IT CLOSES YOUR ROOM" : room_server_fails() ? "THE CODE SERVER DOES NOT WORK NOW. TRY LATER"
            : room_reach() == ROOM_NEAR ? "NO INTERNET : THE ROOM IS ONLY FOR THIS NETWORK" : "SEND THE CODE TO YOUR RIVAL, AND TO WHO WATCHES");
        break;
    case CODE:
        page_head("ENTER CODE");
        calls = room_state() == ROOM_CALLS;
        n = strlen(code);
        letters(196, code, ROOM_CODE, boxes || !room_list(list, 4) ? n < ROOM_CODE ? n : -1 : -1, 78);
        middle(320, n == ROOM_CODE && !full ? "" : full && !calls ? "TO PLAY, OR TO SEE THEIR FIGHTS ?" : calls ? room_meets() ? "THE ROOM IS THERE. CONNECTING..." : "LOOKING FOR THE ROOM..." : "TYPE IT OR PASTE IT", 24);
        if (full) {
            if (!calls) button(196, 520, 276, "JOIN", !full_watch), button(488, 520, 276, "WATCH", full_watch);
            page_foot(calls ? "ONE MOMENT" : full_watch ? "WATCH : YOU SEE THEIR FIGHTS, AND MAY WRITE" : "JOIN : YOU PLAY");
            break;
        }
        n = room_list(list, 4);
        for (i = 0; i < n; i++) {
            snprintf(s, sizeof s, "%s  %s%s", *list[i].name ? list[i].name : list[i].code, sets[list[i].set], list[i].busy ? "  PLAYING" : "");
            row(386 + 46 * i, i ? "" : "ON YOUR NETWORK", s, !boxes && i == picked, 486);
        }
        if (!n) row(386, "ON YOUR NETWORK", "NO ROOMS", 0, 486);
        page_foot(n && !boxes ? "ACCEPT : JOIN IT.  LEFT / RIGHT : THE CODE" : "UP / DOWN : THE LETTER.  RIGHT : THE NEXT");
        break;
    case FOUND: {
        int second = !room_hosts(), p = room_ping(), left = room_seconds(), he = room_he_is();
        const char *mine = *name ? name : second ? "PLAYER 2" : "PLAYER 1", *his = *room_rival() ? room_rival() : second ? "PLAYER 1" : "PLAYER 2";

        if (left) snprintf(s, sizeof s, "CHARACTER SELECT IN %d", left), text(110, 122, s, 28, WHITE, DARK);
        else if (!second) snprintf(s, sizeof s, "CODE  %.3s-%.3s", room_mine()->code, room_mine()->code + 3), text(110, 130, s, 22, WHITE, DARK);
        page_head(second ? "THE ROOM" : "YOUR ROOM");
        the_two(second ? his : mine, second ? mine : his, "VS");
        plate(260, second ? he : room_ready() ? ROOM_READY : ROOM_THINKS), plate(700, second ? room_ready() ? ROOM_READY : ROOM_THINKS : he);
        cell(130, "SET", sets[room_mine()->set & 3], !second && stands == THE_SET, !second);
        if (p < 0) strcpy(s, "..."); else snprintf(s, sizeof s, "%d MS", p / 5 * 5);
        cell(372, "PING", s, 0, 0);
        if (room_watching()) snprintf(s, sizeof s, "%d", room_watching()); else strcpy(s, second || lets ? second ? "0" : "ON" : "OFF");
        cell(614, room_watching() || second ? "WATCHING" : "SPECTATORS", s, !second && stands == THE_PEOPLE, 0);
        the_box();
        button(110, 528, 176, room_ready() ? "NOT YET" : "READY", stands == SAYS_READY && box == THE_LINES);
        button(298, 528, 176, "BUTTONS", stands == TESTS && box == THE_LINES);
        button(486, 528, 176, "CHAT", stands == WRITES || box == THE_PHRASES);
        the_buttons(586);
        button(674, 528, 176, "PRACTICE", stands == PLAYS_ALONE && box == THE_LINES);
        page_foot(box == THE_NAMES ? "ACCEPT : TAKE HIM OUT OF THE ROOM" : box == THE_PHRASES ? "CHOOSE WHAT TO SAY" : *chat_writing() ? "ENTER : SEND IT" : stands == THE_SET ? "LEFT / RIGHT : ANOTHER SET" :
                  stands == THE_PEOPLE ? room_watching() ? "ACCEPT : WHO THEY ARE.  LEFT / RIGHT : ON, OFF" : "LEFT / RIGHT : WHETHER YOU CAN BE WATCHED" :
                  stands == TESTS ? "TRY THEM BEFORE THE FIGHT, AND CHANGE THEM" : stands == WRITES ? "TYPE AND PRESS ENTER, OR CHOOSE A PHRASE" : stands == PLAYS_ALONE ? "PLAY WHILE YOU WAIT : YOUR ROOM GOES ON" :
                  stands == GOES ? "IT LEAVES THE ROOM" : left ? "ANY OF THE TWO CAN STOP IT" : room_ready() ? "WAITING FOR THE OTHER PLAYER" : "IT STARTS WHEN BOTH ARE READY");
        break;
    }
    case LOOKS: {
        int open = hall_frame() == HALL_OPEN && told.letter;
        page_head("WATCHING");
        if (!open) { middle(300, hall_frame() == HALL_LOST ? "THE LINE HAS GONE. TRYING AGAIN..." : "GOING INTO THE ROOM...", 26); break; }
        snprintf(s, sizeof s, "%d  -  %d", told.won[0], told.won[1]);
        the_two(*told.name[0] ? told.name[0] : "PLAYER 1", told.state == HALL_WAITS ? "..." : *told.name[1] ? told.name[1] : "PLAYER 2", told.state >= HALL_FIGHTS ? s : "VS");
        if (told.state == HALL_ROOM_IS) plate(260, told.ready[0] ? ROOM_READY : ROOM_THINKS), plate(700, told.ready[1] ? ROOM_READY : ROOM_THINKS);
        cell(130, "SET", sets[told.set & 3], 0, 0);
        snprintf(s, sizeof s, "%d", told.people);
        cell(614, "WATCHING", s, 0, 0);
        the_box();
        button(362, 528, 236, "CHAT", stands == WRITES);
        page_foot(box == THE_PHRASES ? "CHOOSE WHAT TO SAY" : *chat_writing() ? "ENTER : SEND IT" : told.state == HALL_WAITS ? "WAITING FOR THE OTHER PLAYER" : "THEIR FIGHT OPENS BY ITSELF");
        break;
    }
    case NAME:
        page_head("YOUR NAME");
        shape(130, 177, 830, 238, 14, WHITE, CHOSEN, 5, 0, 960);
        for (i = 0; i < 4 * KEYS_WIDE; i++) a_key(i / KEYS_WIDE, i % KEYS_WIDE, 0);
        for (i = 0; i < 4; i++) a_key(4, i, 0);
        page_foot("TYPE IT, PASTE IT OR CHOOSE THE LETTERS");
        break;
    case LIST:
        watch_draw();
        break;
    case FILES:
        page_head("ATOMISWAVE");
        middle(256, watches ? "THE REPLAYS ARE OF THE ATOMISWAVE VERSION" : "NETPLAY IS PLAYED ON THE ATOMISWAVE VERSION", 24);
        middle(306, "ADD YOUR COPY OF THE GAME. ONLY THIS ONCE", 24);
        row(400, "ATOMISWAVE GAME", "ADD...", 1, 500);
        break;
    case SAYS:
        middle(320, says, wide_of(says, 26) > 780 ? 20 : 26);
        break;
    default: break;
    }
}
