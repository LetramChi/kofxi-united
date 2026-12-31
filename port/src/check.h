/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* check.h - BUTTON CHECK, in the room of NETPLAY and, in the arcade version, in the page between fights: what each button of 1P does in the fight, and to change it there. It is a page over the room, that goes on behind (netplay.c, and the arcade's buttons.c: they have what is called page_). */
#ifndef PORT_CHECK_H
#define PORT_CHECK_H

void check_open(void);
/* key: as it is on the keyboard, not what it does in the menus; pads: what was pressed, as the menus have it. All that is pressed is to be tried, the lever and START too, until START is held: then he is
 * among the options, that are a menu like the others, and going back is out of here; TEST is to try again.
 * 0 it goes on, 1 back to the room; 2 something has changed: it is drawn again */
int check_frame(int key, unsigned long pads, int click, int out);
void check_draw(void);
int check_moves(void);                  /* what is held is not what check_panel has drawn */
void check_panel(void);                 /* the lever and the buttons, on a layer of their own */
#define CHECK_PART 110, 190, 850, 446   /* where it is */
void check_shuts(void);                 /* it goes without being asked: what is changed is kept */
const char *check_device(void);         /* what 1P plays with, and the type of its buttons: for the room */

/* of who opens it */
extern const char page_back[];          /* "BACK TO..." */
void page_head(const char *s);
void page_foot(const char *s);
int page_mouse(float x, float y, float w, float h);     /* the mouse has moved and is there */
void page_sound(int sound);             /* the menus' */
void page_keeps(void);                  /* the buttons are others: to kofxi.ini */
#endif
