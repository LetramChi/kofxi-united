/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* restart.c - the board starts again when its test menu ends. Here the program and its window stay (who
 * started it, a frontend, must not think that it is over): the variables of the game and of the
 * board's library go back to what they were, the port's files let go what they had, and main() calls
 * the game once more. */
#include <setjmp.h>
#include <stdlib.h>
#include <string.h>
#include "system.h"
#include "point.h"
#include "replay.h"

extern unsigned char mark_data0[], mark_data1[], mark_bss0[], mark_bss1[];
static unsigned char *first;            /* the variables with a value, before the game runs */
static jmp_buf again;

void sys_restart(void);
void ninja_restart(void);
void sound_restart(void);
void files_restart(void);
void text_begin(void);
void event_restart(void);
void over_restart(void);
void board_restart(void);
void guest_restart(void);

void restart_run(void (*game)(void))
{
    size_t data = mark_data1 - mark_data0, bss = mark_bss1 - mark_bss0;

    if (!(first = malloc(data))) abort();
    memcpy(first, mark_data0, data);
    if (setjmp(again)) {
        point_forget();
        replay_restart();
        ninja_restart();
        sound_restart();
        files_restart();
        text_begin();
        event_restart();
        over_restart();
        memcpy(mark_data0, first, data);
        memset(mark_bss0, 0, bss);
        sys_restart();
        board_restart();
        guest_restart();
    }
    game();
}

void restart(void) { longjmp(again, 1); }
