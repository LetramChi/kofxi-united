/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* loads.c - see loads.h. Never in a match online: there the two go frame by frame alike. A replay says how long it was when it was played, for the clock and the random
 * numbers have gone on in the meantime. */
#include "options.h"
#include "loads.h"
#ifdef OF_ARCADE
#include "system.h"
#include "net.h"
#include "replay.h"
#include "trial.h"
#define NOT_NOW (net_on() || trial_on)
#define SKIPS 0x8010UL                  /* the board's bits: START, and A */
#else
#include "port.h"
#include "game.h"
extern u16 port_pad[2];
#define NOT_NOW (game_mode == 8)        /* PRACTICE and CHALLENGE: one goes in and out of them all the time */
#define SKIPS 0x0018UL                  /* the console's: START, and A */
#endif

#define STAYS 330                       /* frames, of all it is seen: 5.5 s */
static unsigned long since, held, waited;

void port_loads_seen(void) { since = port_frames, held = ~0UL, waited = 0; }

int port_loads_wait(void)
{
    unsigned long now = (port_pad[0] | port_pad[1]) & SKIPS, fresh = now & ~held;

    held = now;
#ifdef OF_ARCADE
    if (replay_playing()) return waited < (unsigned long)replay_loads() && ++waited;
#endif
    if (!options.loads || NOT_NOW || fresh || port_frames - since >= STAYS) return 0;
#ifdef OF_ARCADE
    replay_loads_one();
#endif
    waited++;
    return 1;
}
