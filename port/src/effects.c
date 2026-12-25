/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* effects.c - the sound chip's effects processor.
 *
 * Between the channels and the speakers the chip has a small processor of its own. For each sample it goes through
 * the 128 steps of a program, that multiplies, adds and keeps samples in a ring of memory, to read them later: an
 * echo is a sample read late, and a reverberation, many of them. The cartridge brings the program (FX_Program.fpb,
 * "ReverbE") and here it is run as it is, with the chip's integers of 24 bits, so there is nothing to imitate by ear.
 *
 * Each step: result of the last one, shifted, to where it says; then X * Y + B. */
#include <stdlib.h>
#include <string.h>
#include "effects.h"

typedef struct {
    int factor;                             /* 13 bits: 4096 is 1 */
    unsigned char late, keep, keep_at;      /* the 128 kept samples: which it reads, whether it writes and which */
    unsigned char x_input, y, input, take, take_at;
    unsigned char out, out_at, set_address, set_fraction, shift, set_y, minus, no_b, b_last;
    unsigned char write, read, fixed, use_address, next, raw;
    unsigned short delay;
} STEP;

static STEP steps[128];
static short *ring;
static int ring_mask, count;
static int kept[128], taken[32];

static int within24(int v) { return v < -0x800000 ? -0x800000 : v > 0x7FFFFF ? 0x7FFFFF : v; }
static int signed24(int v) { return (int)((unsigned)v << 8) >> 8; }

/* its memory keeps 16 bits: a sign, 4 of exponent and 11 of the number */
static int to_ring(int v)
{
    unsigned sign = v < 0, u = v & 0xFFFFFF, t = (u ^ u << 1) & 0xFFFFFF;
    int e = 0;

    while (e < 12 && !(t & 0x800000)) { t <<= 1; e++; }
    u = e < 12 ? u << e & 0x3FFFFF : u << 11;
    return sign << 15 | e << 11 | (u >> 11 & 0x7FF);
}

static int from_ring(int r)
{
    unsigned sign = r >> 15 & 1, u = (r & 0x7FF) << 11;
    int e = r >> 11 & 15;

    if (e > 11) { e = 11; u |= sign << 22; }
    else u |= (sign ^ 1) << 22;
    return signed24(u | sign << 23) >> e;
}

void effects_none(void)
{
    free(ring);
    ring = 0;
}

int effects_program(const unsigned char *reg, int size)
{
    int i;

    effects_none();
    ring_mask = (0x2000 << (size & 3)) - 1;
    if (!(ring = malloc((ring_mask + 1) * sizeof *ring))) return 0;
    for (i = 0; i <= ring_mask; i++) ring[i] = 0x6000;      /* silence */
    memset(kept, 0, sizeof kept);
    memset(taken, 0, sizeof taken);
    memset(steps, 0, sizeof steps);
    count = 0;
    for (i = 0; i < 128; i++) {
        STEP *s = &steps[i];
        const unsigned char *p = reg + 0x400 + i * 16;
        int a = p[0] | p[1] << 8, b = p[4] | p[5] << 8, c = p[8] | p[9] << 8, d = p[12] | p[13] << 8;

        s->factor = (short)(reg[i * 4] | reg[i * 4 + 1] << 8) >> 3;
        s->late = a >> 9 & 127;
        s->keep = a >> 8 & 1;
        s->keep_at = a >> 1 & 127;
        s->x_input = b >> 15 & 1;
        s->y = b >> 13 & 3;
        s->input = b >> 7 & 63;
        s->take = b >> 6 & 1;
        s->take_at = b >> 1 & 31;
        s->fixed = c >> 15 & 1;
        s->write = i & c >> 14 & 1;                         /* the memory, only in the odd steps */
        s->read = i & c >> 13 & 1;
        s->out = c >> 12 & 1;
        s->out_at = c >> 8 & 15;
        s->set_address = c >> 7 & 1;
        s->set_fraction = c >> 6 & 1;
        s->shift = c >> 4 & 3;
        s->set_y = c >> 3 & 1;
        s->minus = c >> 2 & 1;
        s->no_b = c >> 1 & 1;
        s->b_last = c & 1;
        s->raw = d >> 15 & 1;
        s->use_address = d >> 8 & 1;
        s->next = d >> 7 & 1;
        s->delay = reg[0x200 + (d >> 9 & 63) * 4] | reg[0x201 + (d >> 9 & 63) * 4] << 8;
    }
    return 1;
}

void effects_run(const float in[16], float out[16])
{
    int last = 0, fraction = 0, y_kept = 0, address = 0, read[4] = { 0 }, input = 0, i, mixed[16];

    memset(out, 0, 16 * sizeof *out);
    if (!ring) return;
    for (i = 0; i < 16; i++) {                              /* 20 bits, read as 24 */
        float v = in[i] * 16;
        mixed[i] = (int)(v < -524288 ? -524288 : v > 524287 ? 524287 : v) * 16;
    }
    for (i = 0; i < 128; i++) {
        const STEP *s = &steps[i];
        int x, y, b, r, was = kept[(s->late + count) & 127];

        input = s->input < 32 ? taken[s->input] : s->input < 48 ? mixed[s->input - 32] : 0;
        if (s->take) taken[s->take_at] = read[i & 3];
        b = s->no_b ? 0 : s->b_last ? last : was;
        if (s->minus) b = -b;
        x = s->x_input ? input : was;
        y = s->y == 0 ? fraction : s->y == 1 ? s->factor : s->y == 2 ? y_kept >> 11 : y_kept >> 4 & 0xFFF;
        if (s->set_y) y_kept = input;

        r = s->shift == 1 || s->shift == 2 ? last * 2 : last;
        r = s->shift < 2 ? within24(r) : signed24(r);
        last = (int)((long long)x * y >> 12) + b;

        if (s->keep) kept[(s->keep_at + count) & 127] = r;
        if (s->set_fraction) fraction = s->shift == 3 ? r & 0xFFF : r >> 11;
        if (s->read || s->write) {
            int at = s->delay + (s->use_address ? address & 0xFFF : 0) + s->next;
            at = (s->fixed ? at : at + count) & ring_mask;
            if (s->read) read[(i + 2) & 3] = s->raw ? ring[at] * 256 : from_ring(ring[at]);
            if (s->write) ring[at] = s->raw ? r >> 8 : to_ring(r);
        }
        if (s->set_address) address = s->shift == 3 ? r >> 12 : input >> 16;
        if (s->out) out[s->out_at] = (float)(r >> 8);
    }
    count = (count - 1) & ring_mask;
}
