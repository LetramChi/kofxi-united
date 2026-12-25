/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* pads.h - gamepads and sticks of any kind: PlayStation, Switch, Xbox, and those with no known name. */
#ifndef PORT_PADS_H
#define PORT_PADS_H

#define PADS 4
enum { NAMED_XBOX, NAMED_PS4, NAMED_PS5, NAMED_PS3, NAMED_SWITCH };     /* what is written on its buttons */

int pads_open(void);                    /* 0: this build does not have it, or it does not start */
void pads_close(void);
int pads_read(void);                    /* once a frame, and it never waits for Windows; 0: it did not start */
int pads_slot(int n);                   /* what it knows is old, but XInput has it here; -1: no */
unsigned long pads_held(int n);         /* PAD_* */
const char *pads_name(int n);           /* 0: there is none */
int pads_named(int n);
const char *pads_button(int n, int bit, const char *name);      /* its name on that gamepad; name: on an Xbox one */

#endif
