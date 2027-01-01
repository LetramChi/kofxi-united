/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* turns.h - a room where several take turns. The code server says who is in, who plays and in which order the rest wait (hall.h, HALL_LINE); who creates the room is one more of them.
 * The two whose turn it is meet by room.c, as any other two: this opens that line and shuts it as the turns change. */
#ifndef PORT_TURNS_H
#define PORT_TURNS_H
#include "line.h"

int turns_on(void);                     /* the room he is in has a line */
void turns_begin(const char *name);     /* hall_line_host or hall_line_join has been called */
int turns_frame(int is);                /* each frame, whatever is seen. is: 0 not ready, 1 in PRACTICE, 2 ready, 3 at BUTTON CHECK. ROOM_*: how he is with the other one of his turn */
int turns_mine(void);                   /* 0, 1: his side, if it is his turn and there is somebody to play with; or -1 */
int turns_left(void);                   /* his rival is ready and others wait: seconds before his turn goes to the next one; 0: nobody counts */
void turns_back(const NETLINE *l, int gone);        /* after the match, with its line; or 0 */
int turns_paired(void);                 /* room.c has the line of the two */
void turns_end(void);                   /* he goes out of the room */
#endif
