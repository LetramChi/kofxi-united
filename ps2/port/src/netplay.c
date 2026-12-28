/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* netplay.c - see netplay.h. The game goes on drawing what is behind, as in its GAME OPTION; the buttons, that come in from the sides, and the texts are drawn here
 * with the same shapes and colours, at the size of the window. The places are of a picture of 960 x 720. */
#include <stdio.h>
#include <string.h>
#include "port.h"
#include "over.h"
#include "pen.h"
#include "options.h"
#include "window.h"
#include "room.h"
#include "netplay.h"
#include "router.h"
#include "watch.h"

void sound_play(s32 sound, s32 how);
enum { MOVES = 0x125, CHOOSES = 0x126, GOES_BACK = 0x13E };

enum { CLOSED, MAIN, WAITS, CODE, FOUND, NAME, LIST, FILES, SAYS } page;
enum { CREATE, ENTER, NAMED, OUT, ITEMS };
#define ROW(i) (212 + 54 * (i))                 /* the first page's */
static int cursor, t, leaving, goes_to;         /* frames in this page; and since it goes to another */
static int fresh;                               /* something has changed: it is drawn again */
static char name[ROOM_NAME + 1], code[ROOM_CODE + 1], says[120];
static int set, loaded, boxes, picked, choice, came_from;
enum { COPIES, TRAINS, CLOSES, CHOICES };       /* in YOUR ROOM */
static int waits, notes;                        /* the room is open and he is in PRACTICE; frames that what is said there is still to be seen */
static char note[80];
static const char *const sets[4] = { "CASUAL", "FT3", "FT5", "FT10" };
static struct { int key; unsigned long pads; int x, y, click, back; } in;

/* ---- what is kept, in kofxi.ini ---- */
static void load(void)
{
    char s[200];
    int here = 0;
    FILE *f = fopen("kofxi.ini", "r");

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
    FILE *f = fopen("kofxi.new", "w");
    if (!f) return;
    fprintf(f, "[netplay]\nnetplay_name = %s\nnetplay_set = %s\nnetplay_open_port = %s\n", name, sets[set], router_may ? "ON" : "OFF");
    fclose(f);
    ini_save("kofxi.new");
}

/* ---- the pages ---- */
static void go(int to) { page = to, t = leaving = 0, fresh = 1; }
static void leave(int to) { if (!leaving) leaving = 1, goes_to = to; }
static void to_log(const char *line) { port_log("%s\n", line); }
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
    cursor = CREATE;
    memset(&in, 0, sizeof in);
    in.x = -1;
    if (waits) waits = 0, choice = COPIES, go(WAITS);           /* he comes back to his room */
    else go(window_match_there() ? MAIN : FILES);
}

void netplay_back(const char *said)
{
    room_close();
    waits = 0;
    if (page != CLOSED) { if (*said) tell(said); else go(MAIN); }
    else if (*said) snprintf(note, sizeof note, "%s", said), notes = 480;
}

/* the game's frames while the room is open and he plays PRACTICE */
void netplay_behind(void)
{
    static int found;
    char s[80];
    int state;

    if (notes && !waits) notes--;
    if (!waits || page != CLOSED) { found = 0; return; }
    state = room_frame();
    if (state == ROOM_FAILED) { waits = found = 0, notes = 480, snprintf(note, sizeof note, "%s", room_wrong()); room_close(); return; }
    if (state == ROOM_STARTS) { NETLINE l; waits = notes = found = 0; if (room_line(&l)) window_match(&l, name, set); return; }
    if (state == ROOM_FOUND) {
        if (!found) found = 1, sound_play(CHOOSES, 0);
        snprintf(s, sizeof s, "RIVAL FOUND : %s  %d", *room_rival() ? room_rival() : "2P", room_seconds());
    } else if (!*room_mine()->code) return;
    else found = 0, snprintf(s, sizeof s, "ROOM %.3s-%.3s : WAITING", room_mine()->code, room_mine()->code + 3);
    if (strcmp(note, s)) strcpy(note, s);
    notes = 1;
}
void netplay_forget(void) { if (waits) room_close(), waits = notes = 0; }       /* he goes to the arcade version by himself */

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
int netplay_mouse(float x, float y, float w, float h) { return on(x, y, w, h); }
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
static const char keys[4][KEYS_WIDE + 1] = { "ABCDEFGHIJKLM", "NOPQRSTUVWXYZ", "0123456789-._", "|()[]!?+*&#'/" };
static char key_letter(int i, int j) { char c = keys[i][j]; return small && c >= 'A' && c <= 'Z' ? c + 32 : c; }
int netplay_types(void) { return page == NAME && !leaving; }
static void aim(int i, int j) { if (line != i || column != j) line = i, column = j, moves = 1, sound_play(MOVES, 0); }
static void adds(char c)
{
    int n = strlen(name);
    if (c < ' ' || c > '~' || n >= ROOM_NAME || (c == ' ' && !n)) return;
    name[n] = c, name[n + 1] = 0, moves = 1, sound_play(MOVES, 0);
}

static void call(void)
{
    if (!room_call(code, name)) return;
    boxes = 1;
    fresh = 1;
}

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
        if (goes_to == CLOSED) { room_close(); page = CLOSED; return 1; }
        go(goes_to);
        return 0;
    }
    up = key == KEY_UP || p & PAD_UP;
    down = key == KEY_DOWN || p & PAD_DOWN;
    less = key == KEY_LEFT || p & PAD_LEFT;
    more = key == KEY_RIGHT || p & PAD_RIGHT;
    ok = key == KEY_ENTER || p & (PAD_A | PAD_START);
    back = key == KEY_ESC || p & PAD_B || in.back;
    out = in.click && on_exit();
    if (page == WAITS || page == CODE || page == FOUND) {
        state = room_frame();
        if (page == WAITS && !copied && *room_mine()->code) copied = 1, window_copy(room_mine()->code), fresh = 1;       /* it has come, from the code server */
        if ((page == CODE ? room_meets() : page == WAITS ? room_reach() : 0) != reaches) reaches = page == CODE ? room_meets() : page == WAITS ? room_reach() : 0, fresh = 1;
        if (state != was || (page == FOUND && room_seconds() * 1000 + room_ping() != ping_was)) fresh = 1;
        was = state, ping_was = room_seconds() * 1000 + room_ping();
        if (state == ROOM_FOUND && page != FOUND) { came_from = page; sound_play(CHOOSES, 0); go(FOUND); return 0; }
        if (state == ROOM_FAILED) { tell(room_wrong()); return 0; }
        if (state == ROOM_STARTS) {
            NETLINE l;
            if (room_line(&l)) window_match(&l, name, set);
            return 0;                   /* it comes back in netplay_back */
        }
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
            room_note = to_log;
            if (!room_create(name, set)) { tell(room_wrong()); break; }
            copied = 0;
            choice = COPIES;
            leave(WAITS);
        } else {
            room_note = to_log;
            if (!room_look()) { tell(room_wrong()); break; }
            memset(code, 0, sizeof code), boxes = picked = rooms = 0;
            leave(CODE);
        }
        break;
    case WAITS:
        n = choice;
        if (up || less) choice = (choice + CHOICES - 1) % CHOICES;
        if (down || more) choice = (choice + 1) % CHOICES;
        for (i = 0; i < 2; i++) if (on(196 + 292 * i, 520, 276, 41)) { choice = i; if (in.click) ok = 1; }
        if (on_exit()) choice = CLOSES;
        if (n != choice) sound_play(MOVES, 0), fresh = 1;
        if (back || out || (ok && choice == CLOSES)) { sound_play(GOES_BACK, 0); room_close(); leave(MAIN); }
        else if (ok && choice == COPIES) sound_play(CHOOSES, 0), window_copy(room_mine()->code);
        else if (ok) { sound_play(CHOOSES, 0); waits = 1, notes = 1, *note = 0, page = CLOSED; return 2; }
        break;
    case CODE:
        n = room_list(list, 4);
        if (n != rooms) rooms = n, fresh = 1;
        if (picked >= rooms) picked = rooms ? rooms - 1 : 0;
        if (back || out) {
            if (boxes && !out && key != KEY_ESC && *code && state != ROOM_CALLS) { code[strlen(code) - 1] = 0; fresh = 1; break; }
            sound_play(GOES_BACK, 0); room_close(); leave(MAIN);
            break;
        }
        if (state == ROOM_CALLS) break;
        for (i = 0; i < rooms; i++) if (on(150, 384 + 46 * i, 660, 44)) { if (picked != i || boxes) picked = i, boxes = 0, fresh = 1; if (in.click) ok = 1; }
        n = strlen(code);
        if (key == KEY_PASTE) {
            char s[64];
            if (window_paste(s, sizeof s)) {
                memset(code, 0, sizeof code);
                for (i = n = 0; s[i] && n < ROOM_CODE; i++) if ((c = room_letter(s[i]))) code[n++] = c;
                boxes = 1, fresh = 1;
                if (n == ROOM_CODE) sound_play(CHOOSES, 0), call();
            }
        } else if ((c = typed(key)) && (c = room_letter(c)) && n < ROOM_CODE) {
            code[n] = c, boxes = 1, fresh = 1, sound_play(MOVES, 0);
            if (n + 1 == ROOM_CODE) call();
        } else if (key == KEY_BACKSPACE && n) code[n - 1] = 0, fresh = 1;
        else if (rooms && !boxes) {
            if (up || down) picked = (picked + (up ? rooms - 1 : 1)) % rooms, sound_play(MOVES, 0), fresh = 1;
            if (less || more) boxes = 1, fresh = 1;
            if (ok) sound_play(CHOOSES, 0), strcpy(code, list[picked].code), call();
        } else {                        /* with the gamepad: up and down, the letter; right, the next one */
            if (up || down) {
                if (!n) n = 1;
                code[n - 1] = turn(code[n - 1], room_letters, up ? 1 : -1);
                boxes = 1, fresh = 1, sound_play(MOVES, 0);
            }
            if ((more || ok) && n && n < ROOM_CODE) code[n] = code[n - 1], fresh = 1, sound_play(MOVES, 0);
            else if (ok && n == ROOM_CODE) sound_play(CHOOSES, 0), call();
            else if (less && n) { code[n - 1] = 0; fresh = 1; sound_play(MOVES, 0); }
            else if (less && rooms) boxes = 0, fresh = 1;
        }
        break;
    case FOUND:
        if (back || out) { sound_play(GOES_BACK, 0); room_close(); leave(MAIN); }
        break;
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
        if (back || out || ok || in.click) { sound_play(GOES_BACK, 0); room_close(); leave(MAIN); }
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
    int first, exits;

    gx = x, gy = y, gw = w, gh = h;
    if (page == CLOSED) {
        if (rows->dots) over_none(rows);
        if (way_out->dots) over_none(way_out);
        if (!notes) { if (l->dots) over_none(l); *noted = 0; }
        else if (bw != w || bh != h || bx != x || by != y || strcmp(noted, note)) {
            strcpy(noted, note), bw = w, bh = h, bx = x, by = y;
            if (!pen_part(l, x, y, h, 290, 676, 670, 716)) return;
            shape(294, 680, 666, 712, 18, EXITS, DARK, 2, 0, 960);
            text_mid(480, 696.5f, note, wide_of(note, 19) > 350 ? 19 * 350 / wide_of(note, 19) : 19, WHITE, 0);
        }
        fresh = 1;
        return;
    }
    *noted = 0;
    first = bw != w || bh != h || bx != x || by != y || fresh;
    /* what comes in and goes out has layers of its own: the rest is drawn only when it changes */
    exits = page == MAIN ? cursor == OUT : page == WAITS ? choice == CLOSES : page == LIST ? watch_exits() : page == SAYS;
    if (first || moved[3] != slide(1)) {
        moved[3] = slide(1);
        if (pen_part(way_out, x, y, h, 716, 596, 892, 646)) exit_button(exits);
    }
    if (page == NAME) { if ((first || moves) && pen_part(rows, x, y, h, 126, 172, 890, 534)) the_name(); moves = 0; }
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
    switch (page) {
    case MAIN:
        page_foot(cursor == CREATE ? "LEFT / RIGHT : CASUAL  FT3  FT5  FT10" : cursor == ENTER ? "YOUR RIVAL'S CODE" : cursor == NAMED ? "WHAT YOUR RIVAL SEES" : "TO THE MAIN MENU");
        break;
    case WAITS:
        page_head("YOUR ROOM");
        letters(196, room_mine()->code, ROOM_CODE, -1, 78);
        middle(320, *room_mine()->code ? "COPIED ! SEND IT TO YOUR RIVAL" : "GETTING YOUR CODE...", 24);
        row(400, "SET", sets[room_mine()->set & 3], 0, 450);
        row(448, "WHO CAN JOIN", room_reach() == ROOM_ANYWHERE ? "ANYONE WITH THE CODE" : room_reach() == ROOM_NEAR ? "ONLY THIS NETWORK" : "...", 0, 450);
        button(196, 520, 276, "COPY CODE", choice == COPIES);
        button(488, 520, 276, "PRACTICE", choice == TRAINS);
        page_foot(choice == TRAINS ? "PLAY WHILE YOU WAIT : YOUR ROOM GOES ON" : choice == CLOSES ? "IT CLOSES YOUR ROOM" : "IT STARTS BY ITSELF WHEN YOUR RIVAL COMES");
        break;
    case CODE:
        page_head("ENTER CODE");
        n = strlen(code);
        letters(196, code, ROOM_CODE, boxes || !room_list(list, 4) ? n < ROOM_CODE ? n : -1 : -1, 78);
        middle(320, n == ROOM_CODE ? room_meets() ? "THE ROOM IS THERE. CONNECTING..." : "LOOKING FOR THE ROOM..." : "TYPE IT OR PASTE IT. IT CONNECTS BY ITSELF", 24);
        n = room_list(list, 4);
        for (i = 0; i < n; i++) {
            snprintf(s, sizeof s, "%s  %s%s", *list[i].name ? list[i].name : list[i].code, sets[list[i].set], list[i].busy ? "  PLAYING" : "");
            row(386 + 46 * i, i ? "" : "ON YOUR NETWORK", s, !boxes && i == picked, 486);
        }
        if (!n) row(386, "ON YOUR NETWORK", "NO ROOMS", 0, 486);
        page_foot(n && !boxes ? "ACCEPT : JOIN IT.  LEFT / RIGHT : THE CODE" : "UP / DOWN : THE LETTER.  RIGHT : THE NEXT");
        break;
    case FOUND: {
        int second = !room_hosts(), p = room_ping();
        const char *mine = *name ? name : second ? "2P" : "1P", *his = *room_rival() ? room_rival() : second ? "1P" : "2P";
        page_head("RIVAL FOUND");
        player(260, "1P", second ? his : mine, second ? 0 : "YOU", PINK);
        player(700, "2P", second ? mine : his, second ? "YOU" : 0, BLUE);
        text_mid(480, 320, "VS", 50, WHITE, ORANGE);
        row(446, "SET", sets[room_mine()->set & 3], 0, 430);
        if (p < 0) strcpy(s, "..."); else snprintf(s, sizeof s, "%s  %d MS", p <= 60 ? "GOOD" : p <= 120 ? "FAIR" : "FAR", p);
        row(494, "CONNECTION", s, 0, 430);
        snprintf(s, sizeof s, room_seconds() ? "CHARACTER SELECT IN %d" : "CHARACTER SELECT", room_seconds());
        page_foot(s);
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
