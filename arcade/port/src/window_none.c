/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* window_none.c - no window: the port only runs with --frames and --shot. */
#define _FILE_OFFSET_BITS 64
#include <stdio.h>
#include "window.h"

int window_paused, window_passes;

int window_open(void) { return 0; }
void window_show(void) {}
void window_input(void) {}
int window_sound(const short *data, int n) { return 0; }
void window_apply(void) {}
int window_can_pick;
#ifdef DISC_TEST                        /* build with it to try the PS2 disc without a window: test.iso */
FILE *window_pick(int what) { static int n; return n++ ? 0 : fopen("test.iso", "rb"); }
int window_ask(const char *text) { return 1; }
#else
FILE *window_pick(int what) { return 0; }
int window_ask(const char *text) { return 0; }
#endif
void window_rest(void) {}
void window_error(const char *text) { fprintf(stderr, "%s\n", text); }
void window_mouse(MOUSE *m) {}
void window_cursor(int menu) {}
int window_png(unsigned long *dots, int w, int h) { return 0; }
int window_key(void) { return 0; }
void window_key_name(int key, char *s, int size) { snprintf(s, size, "KEY %d", key); }
unsigned long window_pressed[2];
unsigned char window_slots[2];
unsigned long window_pad(int n) { return 0; }

void window_system(char *s, int size) { *s = 0; }
