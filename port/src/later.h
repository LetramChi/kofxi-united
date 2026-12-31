/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* later.h - what is written to the disk, without the game waiting: Windows (its antivirus) may take half a second with a file that has just been made. */
#ifndef PORT_LATER_H
#define PORT_LATER_H

void later_do(void (*job)(void *), void *with);     /* in another thread, one after the other, in the order they came */
void later_write(const char *path, void *bytes, int n, volatile int *failed);      /* all of a file. The bytes are its from here on: it frees them. failed: 1 if it could not be written, or 0 */
void later_wait(void);                              /* until there is nothing left: before what was written is read, and before going to the other version. The program does it as it ends */
#endif
