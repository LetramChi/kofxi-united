/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* keys.h - the keyboard in the menus: ENTER and the player's own key accept, ESC and his own go back, in all of them and in the two versions. */
#ifndef PORT_KEYS_H
#define PORT_KEYS_H

/* a key, as our own menus read it: the keys of 1P and 2P as the arrows, ENTER and ESC. circle: CONFIRM BUTTON. Not while a name is typed nor a control asked for */
int key_means(int key, int circle);
/* ENTER is START, but where the game waits for a blow it is one: the characters, the leader, the order, a name. 1: there, and that player is in it */
int enter_picks(int player);
/* what is pressed on the gamepads, for the port's pages that go with the game's own buttons: PAD_A is yes there */
unsigned long pads_mean(unsigned long fresh);
#endif
