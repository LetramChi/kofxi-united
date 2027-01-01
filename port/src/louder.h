/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* louder.h - the seven characters that the PS2 version added are lower than everybody else, in the console too. Measured as the loudest half of each sound with
 * its level in the character's table, the middle one of each character's against the middle one of the other forty: in the PS2 version their effects are 1.5 to
 * 6.4 decibels lower; in the cartridge's their voices 3 to 6 and their effects 6 to 11, as their tables say 200 where the others' say 235, and its chip makes of
 * that whole steps of 3 decibels. So:
 *  - what their tables hold back is given back first, as it costs nothing: louder_level, LOUDER_ROOM;
 *  - what is still missing is added to the sound itself, and where it would go over the top it is turned down for a moment, and not cut or rounded: a raise of
 *    0.6.1 that rounded made their sounds dirty. */
#ifndef PORT_LOUDER_H
#define PORT_LOUDER_H
#include <math.h>

enum { LOUDER_PS2, LOUDER_ARCADE, LOUDER_ARCADE_FILES };               /* the last: the voices that the arcade version reads as they are heard */
#define LOUDER_ROOM 1.27f               /* the PS2 version: 200 in the table, of 255 */
typedef struct { float times, top, falls; } LOUDER;                    /* how much; the last peak, and how fast it is forgotten: in 40 ms */

static inline int louder_who(int character) { return character >= 41 && character <= 47; }
static inline int louder_level(int level) { return level + 40 > 255 ? 255 : level + 40; }        /* the arcade version's tables */
static inline LOUDER louder_of(int character, int version, float rate)      /* 41 Mai, Robert, Mr. Big, Geese, Hotaru, Tung, 47 EX Kyo. times 1: as it is */
{
    static const float db[7][3] = { { 1.6f, 2.4f, 1.3f }, { 2.2f, 2.9f }, { 4.3f, 4.3f }, { 0, 0.3f, 3.1f }, { 3.4f, 3.9f }, { 1.5f, 2.1f }, { 2.3f, 3.1f, 4.6f } };
    LOUDER k = { 1, 0, 0 };
    if (!louder_who(character) || rate <= 0) return k;
    k.times = powf(10, db[character - 41][version] / 20);
    k.falls = expf(-25 / rate);
    return k;
}
static inline float louder(float sample, LOUDER *k)
{
    float v = fabsf(sample) * k->times;
    if (k->times == 1) return sample;
    k->top *= k->falls;
    if (v > k->top) k->top = v;
    return sample * k->times * (k->top > 31800 ? 31800 / k->top : 1);
}
#endif
