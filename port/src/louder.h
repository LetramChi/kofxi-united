/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* louder.h - the blows and effects of the seven characters that the PS2 version added are lower than everybody else's, in the console too: some 1 to 6 decibels there, and 3 to 9
 * against the cartridge's, that are louder. Here they are raised to be level with the rest (the middle one of each character's, by what is loudest in it), and what would go over
 * the top is rounded and not cut. Their voices are level already. */
#ifndef PORT_LOUDER_H
#define PORT_LOUDER_H
#include <math.h>

enum { LOUDER_PS2, LOUDER_ARCADE };
static inline float louder_of(int character, int version)               /* 41 Mai, Robert, Mr. Big, Geese, Hotaru, Tung, 47 EX Kyo. 1: as it is */
{
    static const float db[7][2] = { { 2.9f, 5.5f }, { 3.5f, 6.2f }, { 5.2f, 8.2f }, { 0.7f, 3.2f }, { 6.1f, 8.9f }, { 2.9f, 5.6f }, { 2.4f, 5.0f } };
    return character < 41 || character > 47 ? 1 : powf(10, db[character - 41][version] / 20);
}
static inline float louder(float sample, float times)
{
    float v = fabsf(sample) * times / 32768;
    if (times == 1) return sample;
    if (v > 0.7f) v = 0.7f + 0.3f * tanhf((v - 0.7f) / 0.3f);
    return sample < 0 ? -v * 32768 : v * 32768;
}
#endif
