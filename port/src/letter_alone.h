/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* letter_alone.h - a letter is cut from a word of the game's by its box, and a corner of the one beside it may come along: the W of DRAW, over the A. Only the
 * largest piece stays. The same file in both ports */
#ifndef PORT_LETTER_ALONE_H
#define PORT_LETTER_ALONE_H
#include <stdlib.h>

static void letter_alone(unsigned char *white, int w, int h)
{
    int *piece = calloc(w * h, sizeof *piece), *next = malloc(w * h * sizeof *next), n = 0, best = 0, most = 0, i, k;

    for (i = 0; piece && next && i < w * h; i++) if (white[i] > 24 && !piece[i]) {
        int from = 0, to = 0;
        for (piece[i] = ++n, next[to++] = i; from < to; from++) for (k = 0; k < 4; k++) {
            int x = next[from] % w + (k == 0) - (k == 1), y = next[from] / w + (k == 2) - (k == 3), at = y * w + x;
            if (x >= 0 && x < w && y >= 0 && y < h && white[at] > 24 && !piece[at]) piece[at] = n, next[to++] = at;
        }
        if (to > most) most = to, best = n;
    }
    for (i = 0; n > 1 && i < w * h; i++) {          /* what is left of an edge too soft to count goes with its piece: only what is beside the letter stays */
        int x = i % w, y = i / w, near = piece[i] == best;
        if (!piece[i]) near |= (x && piece[i - 1] == best) || (x < w - 1 && piece[i + 1] == best) || (y && piece[i - w] == best) || (y < h - 1 && piece[i + w] == best);
        if (!near) white[i] = 0;
    }
    free(piece), free(next);
}
#endif
