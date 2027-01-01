/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* window_none.c - no window: the tests */
#if !defined _WIN32 && !defined WITH_SDL
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "port.h"
#include "window.h"
#include "netplay.h"
#include "watch.h"
#include "options.h"
#include "shots.h"
#include "pads.h"
double window_clock(void) { return clock() * 1000.0 / CLOCKS_PER_SEC; }
int window_png(unsigned long *dots, int w, int h) { return 0; }
void menu_notice(const char *what, const char *value) { port_log("%s: %s\n", what, value ? value : ""); }
int window_open(void) { return 0; }
void window_took(const char *what) { }
void window_frame(void) { }
int window_sound(const short *data, int n) { return 0; }
void window_error(const char *text) { }
void window_text(const char *text) { puts(text); }
int window_ask(const char *text) { return 0; }
int window_arcade_first(void) { return 0; }
int window_progress(int percent) { return 1; }
int window_restart(void) { return 0; }
void menu_open(void) { port_log("F1\n"); }
void window_quit(void) { port_log("EXIT GAME\n"); exit(0); }
void window_other(void) { }
void window_arcade(void) { port_log("to the arcade version\n"); }
int window_alone;
int window_pick(char *path, int size) { return 0; }
void window_match(const NETLINE *line, const char *name, int set) { NETLINE l = *line; line_close(&l.doors); port_log("a match: %s, %s, %d\n", l.host ? "host" : "joins", name, set); netplay_back(getenv("SAID") ? getenv("SAID") : "", 0); }
void window_replay(const char *file) { port_log("the fight %s\n", file); watch_back(getenv("SAID") ? getenv("SAID") : ""); }
void window_watch(const void *p, int n, const void *room) { port_log("a fight to be seen, %d bytes\n", n); }
int window_match_begins(void) { return 0; }
void window_match_ready(void) { port_log("the arcade version's files are asked for\n"); }
int window_match_there(void) { return !getenv("NO_ARCADE"); }
void window_copy(const char *text) { port_log("copied: %s\n", text); }
int window_paste(char *text, int size) { snprintf(text, size, "%s", getenv("PASTE") ? getenv("PASTE") : ""); return *text; }
/* a gamepad for the tests: FAKE_PAD="FRAME:HEX,FRAME:HEX", PAD_* from each frame on, for 6 frames; FAKE_AT: which one, 0 to 3 */
unsigned window_pressed[2];
unsigned char window_slots[2];
const char *pads_name(int n) { return getenv("FAKE_PAD") && n == (getenv("FAKE_AT") ? atoi(getenv("FAKE_AT")) : 0) ? "Xbox Controller" : 0; }
const char *pads_button(int n, int bit, const char *name) { return name; }
unsigned long window_pad(int n)
{
    static const unsigned bits[DO_COUNT] = { 0x10, 0x40, 0x80, 0x20, 0x8000, 0x4000, 0x1000, 0x2000, 0x800, 8, 1, 0x400, 0x100, 0x200 };
    const char *p = pads_name(n) ? getenv("FAKE_PAD") : 0;
    unsigned long now = 0;
    int k;
    while (p && *p) {
        unsigned from = strtoul(p, (char **)&p, 10);
        unsigned long is = *p == ':' ? strtoul(p + 1, (char **)&p, 16) : 0;
        if (port_frames >= from && port_frames < from + 6) now = is;
        if (*p++ != ',') break;
    }
    if (pads_name(n)) for (window_pressed[0] = k = 0; k < DO_COUNT; k++) if (now & (k < 4 ? 1ul << k : options.pad[0][k])) window_pressed[0] |= bits[k];
    if (pads_name(n)) for (window_slots[0] = k = 0; k < SLOTS; k++) if (now & options.pad[0][shot_slots[k]]) window_slots[0] |= 1 << k;
    return now;
}
void window_key_name(int key, char *s, int size) { snprintf(s, size, "KEY %d", key); }
void update_netplay(void) {}              /* update.c is only for those with a window */
#endif
