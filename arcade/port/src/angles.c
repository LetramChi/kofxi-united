/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* angles.c - sine, cosine and arc tangent, the same to the last bit in every PC.
 *
 * The C library leaves them to the processor (fsin, fpatan), and Intel's and AMD's do not round alike. Where a
 * projectile goes comes from them, and two PCs that play the same fight have to see it in the same place. Here there
 * are only additions, products and divisions in SSE2, which are the same in all of them. */
#include "angles.h"

float port_atanf(float x) { return (float)port_atan(x); }

#define QUARTER 1.57079632679489661923

/* of up to an eighth of a turn, to each side */
static double small_sin(double x)
{
    double z = x * x;
    return x * (1 + z * (-1.0 / 6 + z * (1.0 / 120 + z * (-1.0 / 5040 + z * (1.0 / 362880 + z * (-1.0 / 39916800 + z * (1.0 / 6227020800.0)))))));
}

static double small_cos(double x)
{
    double z = x * x;
    return 1 + z * (-1.0 / 2 + z * (1.0 / 24 + z * (-1.0 / 720 + z * (1.0 / 40320 + z * (-1.0 / 3628800 + z * (1.0 / 479001600.0 + z * (-1.0 / 87178291200.0)))))));
}

static double turn(double x, int more)
{
    double k = x / QUARTER;
    long n = (long)(k < 0 ? k - 0.5 : k + 0.5);

    x -= n * QUARTER;
    n += more;
    return n & 1 ? (n & 2 ? -small_cos(x) : small_cos(x)) : n & 2 ? -small_sin(x) : small_sin(x);
}

float port_sin(float x) { return (float)turn(x, 0); }
float port_cos(float x) { return (float)turn(x, 1); }

double port_atan(double x)
{
    double add = 0, z, s = 0;
    int i, minus = x < 0, over;

    if (x != x) return x;
    if (minus) x = -x;
    if ((over = x > 1)) x = 1 / x;
    if (x > 0.41421356237309504880) {
        x = (x - 1) / (x + 1);
        add = QUARTER / 2;
    }
    z = x * x;
    for (i = 45; i > 0; i -= 2) s = 1.0 / i - z * s;
    s = add + x * s;
    if (over) s = QUARTER - s;
    return minus ? -s : s;
}
