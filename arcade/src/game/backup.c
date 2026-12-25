/* backup.c - KOF XI's four blocks in the board's backup memory (sx_SramUtl): 1 the game
 * settings, 2 five more settings, 3 and 4 the two score tables, with their defaults.
 * @base 8C05B4D8 */
#include "kofxi.h"

extern SCORE16 g_8C126CD0[10];      /* the defaults, in D */
extern SCORE12 g_8C126D70[10];

void f_8C05B7E8(void);

/* the file's variables, in the order they have in RAM (8C189128-8C18925C) */
BACKUP g_8C189128;
unsigned char g_8C189258[4];            /* nothing refers to it */

long f_8C05B4D8(long n)
{
    long unused[2];
    long ret;
    long i;

    switch (n) {
    case 0:
        ret = 0;
        break;
    case 1:
        ret = sxSramUtlLoad(1, &g_8C189128.set, 12);
        break;
    case 2:
        ret = sxSramUtlLoad(2, g_8C189128.btn, 10);
        for (i = 0; i < 5; i++) {
            if (g_8C189128.btn[i] >= 5) {
                f_8C05B7E8();
            }
        }
        break;
    case 3:
        ret = sxSramUtlLoad(3, g_8C189128.score16, 160);
        break;
    case 4:
        ret = sxSramUtlLoad(4, g_8C189128.score12, 120);
        break;
    }
    return ret;
}

long f_8C05B5A4(long n)
{
    long ret;
    long i;

    switch (n) {
    case 0:
        break;
    case 1:
        ret = sxSramUtlSave(1, &g_8C189128.set, 12);
        break;
    case 2:
        for (i = 0; i < 5; i++) {
            if (g_8C189128.btn[i] >= 5) {
                f_8C05B7E8();
            }
        }
        ret = sxSramUtlSave(2, g_8C189128.btn, 10);
        break;
    case 3:
        ret = sxSramUtlSave(3, g_8C189128.score16, 160);
        break;
    case 4:
        ret = sxSramUtlSave(4, g_8C189128.score12, 120);
        break;
    }
    return ret;
}

void f_8C05B6A8(void);
void f_8C05B6E6(void);

/* the operator menu's "clear high scores" */
void f_8C05B668(void)
{
    long ret;

    f_8C05B6A8();
    f_8C05B6E6();
    ret = f_8C05B5A4(3);
    ret = f_8C05B5A4(4);
}

void f_8C05B68C(void)
{
    long ret;

    ret = f_8C05B5A4(3);
    ret = f_8C05B5A4(4);
}

void f_8C05B6A8(void)
{
    long i;

    for (i = 0; i < 10; i++) {
        g_8C189128.score16[i] = g_8C126CD0[i];
    }
}

void f_8C05B6E6(void)
{
    long i;

    for (i = 0; i < 10; i++) {
        g_8C189128.score12[i] = g_8C126D70[i];
    }
}

void f_8C05B748(void)
{
    SX_SYSTEM_CONFIG config;

    sxConfigGet(&config);
    g_8C189128.set.s0 = 0;
    g_8C189128.set.s1 = 2;
    g_8C189128.set.s2 = 1;
    g_8C189128.set.s3 = 3;
    g_8C189128.set.s4 = 0;
    g_8C189128.set.s5 = 1;
    g_8C189128.set.s6 = 1;
    g_8C189128.set.s7 = 1;
    if (config.area == 1) {
        g_8C189128.set.s7 = 0;
    }
    g_8C189128.set.s8 = 1;
    g_8C189128.set.s9 = 0;
    g_8C189128.set.s10 = 3;
    g_8C189128.set.s11 = 3;
}

void f_8C05B7E8(void)
{
    g_8C189128.btn[0] = 0;
    g_8C189128.btn[1] = 3;
    g_8C189128.btn[2] = 1;
    g_8C189128.btn[3] = 4;
    g_8C189128.btn[4] = 2;
}

/* the data */
SCORE16 g_8C126CD0[10] = {
    { { 0, 1, 2 }, "SNK", 1000000 },
    { { 3, 4, 5 }, "SNK", 900000 },
    { { 6, 7, 8 }, "SNK", 800000 },
    { { 9, 10, 11 }, "SNK", 700000 },
    { { 12, 13, 14 }, "SNK", 600000 },
    { { 15, 16, 17 }, "SNK", 500000 },
    { { 18, 19, 20 }, "SNK", 400000 },
    { { 21, 22, 23 }, "SNK", 300000 },
    { { 24, 25, 26 }, "SNK", 200000 },
    { { 27, 28, 29 }, "SNK", 100000 }
};
SCORE12 g_8C126D70[10] = {
    { { 30, 31, 32 }, "KOF", 10 },
    { { 27, 28, 29 }, "KOF", 9 },
    { { 24, 25, 26 }, "KOF", 8 },
    { { 21, 22, 23 }, "KOF", 7 },
    { { 18, 19, 20 }, "KOF", 6 },
    { { 0, 1, 2 }, "KOF", 5 },
    { { 3, 4, 5 }, "KOF", 4 },
    { { 6, 7, 8 }, "KOF", 3 },
    { { 9, 10, 11 }, "KOF", 2 },
    { { 12, 13, 14 }, "KOF", 1 }
};
