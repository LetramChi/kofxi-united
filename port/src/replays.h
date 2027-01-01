/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* replays.h - the files of the fights that are kept, and the list of them. The two versions read them: REPLAYS is in the console's main menu, and they are seen in the
 * version they were played in, the arcade's (its replay.c). */
#ifndef PORT_REPLAYS_H
#define PORT_REPLAYS_H

#define REPLAY_FOLDER "replays"
#define REPLAY_KEEP 400
#define REPLAY_MARK "KOFXI RP"
#define REPLAY_FORMAT 2
#define MODE_SIZE 2336                  /* g_screen_limits to g_8C27D3A0: the game's own state, together in the board's RAM */

/* what the file begins with. Everything is of 1, 2 or 4 bytes at multiples of its size, the same in every build */
typedef struct {
    char mark[8];
    unsigned long format, check, when[2], frames, moves, sums, kos;
    char version[16];
    signed char winner;
    unsigned char people, who[2][3], stage, ps2;
    unsigned short loads;               /* frames the screen before the fight stayed after its files were in: LOADING SCREENS. It was 0 always before 0.7 */
    unsigned long seed, clock, held[2], ko[6];          /* ko: the frames in which somebody was beaten */
    unsigned char mode[MODE_SIZE], settings[16], stages[2], order[17], pad;
} REPLAY_HEAD;

typedef struct { unsigned short frames, pad[2]; } REPLAY_MOVE;         /* for how many frames those buttons are held */

/* who played and in which set, for the fights online: at the end of the file, and older versions do not look at it */
typedef struct { char mark[4]; unsigned long set[2]; short match, number, first_to, won[2], me; char name[2][28]; unsigned long check; } NETI;         /* NET2 */
typedef struct { char mark[4]; unsigned long set[2]; short match, number, first_to, won[2], me; char name[2][16]; unsigned long check; } NETI_WAS;     /* NETI: when a name was of 15 letters */

typedef struct {
    char file[40];
    unsigned long long when;            /* seconds since 1970 */
    unsigned long frames;               /* 60 a second */
    signed char winner;                 /* 0, 1, or -1: nobody */
    unsigned char who[2][3], people;    /* in the order they fought; people: 1 the first player, 2 the second, 3 both */
    char version[16];
    unsigned long set[2];               /* 0: not online, or without a set. The same in all those that were played one after the other */
    short match, number, first_to, won[2], me;
    char name[2][28];
} REPLAY;

int replay_good(const REPLAY_HEAD *h);
unsigned long replay_check(const void *info, unsigned long size);          /* of a NETI, for its check */
int replay_list(REPLAY *list, int most);        /* the ones there are, the last one first */
#endif
