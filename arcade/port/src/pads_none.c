/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* pads_none.c - a build without SDL: only what each system's window reads by itself. */
#include "pads.h"

int pads_open(void) { return 0; }
void pads_close(void) {}
int pads_read(void) { return 0; }
int pads_slot(int n) { return -1; }
unsigned long pads_held(int n) { return 0; }
const char *pads_name(int n) { return 0; }
int pads_named(int n) { return NAMED_XBOX; }
const char *pads_button(int n, int bit, const char *name) { return name; }
