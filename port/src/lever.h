/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* lever.h - a half circle with separate buttons (a keyboard, a leverless controller). The game asks for each step of it, down among them, and looks once in
 * each frame: who holds down and goes from one side to the other in less than that had no down in between, and the move did not come out. A lever goes
 * through it. So the game gets down in that frame, and what is pressed goes one frame behind, buttons too, until the same is held for two frames: nothing
 * is lost, nor in another order. Only this PC's own controls, before NETPLAY sends them. */
#ifndef PORT_LEVER_H
#define PORT_LEVER_H
typedef struct { unsigned long got, owed; int behind; } LEVER;

static inline unsigned long lever_passes(LEVER *l, unsigned long b, unsigned long down, unsigned long left, unsigned long right)
{
    unsigned long side = b & (left | right), was = l->got & (left | right), give = b;

    if (l->behind) {
        give = l->owed;
        l->behind = b != l->owed;
        l->owed = b;
    } else if (b & l->got & down && side && was && side != was) {
        give = l->got & ~(left | right);        /* as it was, but for the side */
        l->owed = b, l->behind = 1;
    }
    return l->got = give;
}
#endif
