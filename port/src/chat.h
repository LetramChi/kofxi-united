/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* chat.h - what the players, and who watches, write to each other: the last lines, the one being written and the phrases of the gamepad. Nothing of it is kept.
 * The room's page (the PS2 version's netplay.c) and the match (the arcade's talk.c) draw it. */
#ifndef PORT_CHAT_H
#define PORT_CHAT_H

enum { CHAT_1P, CHAT_2P, CHAT_WATCHES, CHAT_SAYS };     /* who: and what the port says */
#define CHAT_LINES 8
#define CHAT_LONG 60                    /* letters */
typedef struct { int who; char name[25], text[CHAT_LONG + 4]; unsigned number; } CHAT_LINE;

void chat_empty(void);
void chat_add(int who, const char *name, const char *text);
void chat_take_out(const char *name);   /* all that he has said */
int chat_count(void);
void chat_seen(void);
int chat_unseen(void);                  /* there is something new */
const CHAT_LINE *chat_line(int i);      /* 0: the last one */
unsigned chat_colour(int who);

/* the line being written: CHAT_TYPED and the letter, or a key of the menus. */
#define CHAT_TYPED 0x200
enum { CHAT_NOTHING, CHAT_CHANGED, CHAT_SENDS, CHAT_LEAVES };
int chat_key(int key);
const char *chat_writing(void);
void chat_written(void);                /* it has gone: empty again */

#define CHAT_PHRASES 6
extern const char *const chat_phrases[CHAT_PHRASES];

/* the last lines, from the bottom up, in a place of the picture; pen_part before. names: 0 only what is said. How high it was */
/* one alone, from the top down: only what it says, in its colour, or with the name of who does */
void chat_draw_one(const CHAT_LINE *l, float x0, float y0, float x1, float size, int most);
void chat_draw_named(const CHAT_LINE *l, float x0, float y0, float x1, float size, int most);
float chat_draw(float x0, float y0, float x1, float y1, float size, int most, int names);
#endif
