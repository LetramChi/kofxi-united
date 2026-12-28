/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* curtain.c - see curtain.h */
#include "curtain.h"
#include "over.h"

#define EACH 16                         /* it is one colour: few dots, that are drawn large */
float curtain;

void curtain_over(int sw, int sh)
{
    static int was, was_w, was_h;
    LAYER *l = &over[OVER_CURTAIN];
    int a = curtain <= 0 ? 0 : curtain >= 1 ? 255 : (int)(curtain * 255 + 0.5f), i;

    if (!a) {
        if (was) over_none(l);
        was = 0;
        return;
    }
    if (a == was && sw == was_w && sh == was_h) return;
    l->x = l->y = 0, l->times = EACH;
    if (!over_size(l, (sw + EACH - 1) / EACH, (sh + EACH - 1) / EACH)) { was = 0; return; }
    for (i = 0; i < l->w * l->h; i++) l->dots[i] = (unsigned long)a << 24;
    was = a, was_w = sw, was_h = sh;
}
