/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* vu0.c - Sony's libvu0: vectors of four floats and 4x4 matrices by rows; and the functions SNK wrote for the vector unit */
#include <math.h>
#include <string.h>
#include "port.h"

typedef float V[4];
typedef float M[4][4];

/* sceVu0ApplyMatrix */
void func_00103398(V o, M m, V v)
{
    float r[4];
    int i;

    for (i = 0; i < 4; i++) r[i] = m[0][i] * v[0] + m[1][i] * v[1] + m[2][i] * v[2] + m[3][i] * v[3];
    memcpy(o, r, 16);
}

/* sceVu0MulMatrix */
void func_00103418(M o, M a, M b)
{
    M m, r;
    int i;

    memcpy(m, a, 64);
    for (i = 0; i < 4; i++) {
        float *v = b[i], *p = r[i];
        int k;
        for (k = 0; k < 4; k++) p[k] = m[0][k] * v[0] + m[1][k] * v[1] + m[2][k] * v[2] + m[3][k] * v[3];
    }
    memcpy(o, r, 64);
}

/* sceVu0InverseMatrix: of a turn and a move */
void func_00103690(M o, M a)
{
    M r;
    int i, k;

    for (i = 0; i < 3; i++) {
        for (k = 0; k < 3; k++) r[i][k] = a[k][i];
        r[i][3] = 0;
    }
    for (k = 0; k < 3; k++) r[3][k] = 0 - (r[0][k] * a[3][0] + r[1][k] * a[3][1] + r[2][k] * a[3][2]);
    r[3][3] = a[3][3];
    memcpy(o, r, 64);
}

void func_00103740(V o, V a, float q) { int i; q = 1 / q; for (i = 0; i < 4; i++) o[i] = a[i] * q; }          /* DivVector */
void func_001038A8(V o, V a, V b) { int i; for (i = 0; i < 4; i++) o[i] = a[i] + b[i]; }                       /* AddVector */
void func_001039E0(V o, V a, float q) { int i; for (i = 0; i < 4; i++) o[i] = a[i] * q; }                      /* ScaleVector */
void func_00103AC8(V o, V a) { memmove(o, a, 16); }                                                            /* CopyVector */
void func_00103B18(M o, M a) { memmove(o, a, 64); }                                                            /* CopyMatrix */

/* sceVu0TransMatrix */
void func_00103A48(M o, M a, V v)
{
    float x = a[3][0] + v[0], y = a[3][1] + v[1], z = a[3][2] + v[2];

    memmove(o, a, 64);
    o[3][0] = x, o[3][1] = y, o[3][2] = z;
}

/* sceVu0UnitMatrix */
void func_00103CC0(M o)
{
    int i;

    memset(o, 0, 64);
    for (i = 0; i < 4; i++) o[i][i] = 1;
}

static void turn(M o, M a, int x, int y, float r)
{
    M t;

    func_00103CC0(t);
    t[x][x] = cosf(r), t[x][y] = sinf(r), t[y][x] = -sinf(r), t[y][y] = cosf(r);
    func_00103418(o, t, a);
}

void func_00103D90(M o, M a, float r) { turn(o, a, 0, 1, r); }      /* RotMatrixZ */
void func_00103E80(M o, M a, float r) { turn(o, a, 1, 2, r); }      /* RotMatrixX */
void func_00103F78(M o, M a, float r) { turn(o, a, 2, 0, r); }      /* RotMatrixY */

static void outer(V o, V a, V b)
{
    float x = a[1] * b[2] - a[2] * b[1], y = a[2] * b[0] - a[0] * b[2], z = a[0] * b[1] - a[1] * b[0];

    o[0] = x, o[1] = y, o[2] = z, o[3] = 0;
}
static void unit(V o, V a)
{
    float q = 1 / sqrtf(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);

    o[0] = a[0] * q, o[1] = a[1] * q, o[2] = a[2] * q, o[3] = 0;
}

/* sceVu0CameraMatrix */
void func_00104148(M o, V p, V zd, V yd)
{
    M m;
    V x;

    func_00103CC0(m);
    outer(x, yd, zd);
    unit(m[0], x);
    unit(m[2], zd);
    outer(m[1], m[2], m[0]);
    func_00103A48(m, m, p);
    func_00103690(o, m);
}

/* sceVu0ViewScreenMatrix */
void func_00104320(M o, float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz)
{
    float cz = (-zmax * nearz + zmin * farz) / (-nearz + farz);

    memset(o, 0, 64);
    o[0][0] = scrz * ax;
    o[1][1] = scrz * ay;
    o[2][0] = cx, o[2][1] = cy, o[2][2] = cz, o[2][3] = 1;
    o[3][2] = farz * nearz * (-zmin + zmax) / (-nearz + farz);
}

/* ---- SNK's own ---- */

/* a matrix's rows by a vector's x, y and z */
void func_00309740(M m, V v)
{
    int i, k;

    for (i = 0; i < 3; i++) for (k = 0; k < 4; k++) m[i][k] *= v[i];
}

static int fixed4(float v)
{
    v *= 16;
    return v >= 2147483647.0f ? 0x7FFFFFFF : v <= -2147483648.0f ? (int)0x80000000 : (int)v;
}

/* n points times a matrix, seen in perspective, as the GS takes them; those out of the screen are a mark */
void func_00309CA0(int (*o)[4], M m, V *p, int n)
{
    for (; n; n--, o++, p++) {
        V v;
        float q;

        func_00103398(v, m, *p);
        q = 1 / v[3];
        v[0] *= q, v[1] *= q, v[2] *= q;
        /* what the vector unit keeps a sign of: x and y under 0, or over 4096 */
        if (v[0] < 0 || v[1] < 0 || v[3] < 0 || 4096.0f - v[0] < 0 || 4096.0f - v[1] < 0) memcpy(o, (void *)0x3C0710, 16);
        else (*o)[0] = fixed4(v[0]), (*o)[1] = fixed4(v[1]), (*o)[2] = fixed4(v[2]), (*o)[3] = 0;
    }
}

/* the same, as floats */
void func_00309D70(V *o, M m, V *p, int n)
{
    for (; n; n--, o++, p++) {
        V v;
        float q;

        func_00103398(v, m, *p);
        q = 1 / v[3];
        (*o)[0] = v[0] * q, (*o)[1] = v[1] * q, (*o)[2] = v[2] * q, (*o)[3] = v[3];
    }
}

/* n triangles' points, by number (their place in bytes), to the packet: every 48 bytes, and every 32 */
void func_00309DC0(u8 *o, u8 *from, u16 *at, int n)
{
    for (; n; n--, o += 0x90, at += 3) memcpy(o + 0x20, from + at[0], 16), memcpy(o + 0x50, from + at[1], 16), memcpy(o + 0x80, from + at[2], 16);
}

void func_00309E20(u8 *o, u8 *from, u16 *at, int n)
{
    for (; n; n--, o += 0x60, at += 3) memcpy(o + 0x10, from + at[0], 16), memcpy(o + 0x30, from + at[1], 16), memcpy(o + 0x50, from + at[2], 16);
}

/* n triangles' points that must not be drawn, unless the first says so already */
void func_00309E80(u8 *o, int n)
{
    if (*(int *)(o + 0x2C) < 0) return;
    for (; n; n--, o += 0x90) memcpy(o + 0x20, (void *)0x3C0720, 16), memcpy(o + 0x50, (void *)0x3C0720, 16), memcpy(o + 0x80, (void *)0x3C0720, 16);
}

void func_0030BA50(void *o, void *a) { memmove(o, a, 16); }
