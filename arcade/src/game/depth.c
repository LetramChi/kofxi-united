/* depth.c - depth on the screen: which of six rows each fighter's slot draws in, and the depth
 * each thing gets within its row and kind, a little nearer each time one is handed out.
 * @base 8C08CF0C */
#include "kofxi.h"

typedef struct {
    long unk[4];
    void *work;
} TASK;

/* what this file reads of a player's slot (504 bytes; motion.c sees its tasks) */
typedef struct {
    char unk0[16];
    unsigned char b16;          /* 16: the member's place in the team */
    char unk17[15];
} MEMBER;
typedef struct {
    char unk0[148];
    MEMBER m[3];                /* 148 */
    char unk244[260];
} PSLOT;
extern PSLOT g_8C27CC0C[2];

void f_8C0950EE();
void f_8C08D528(unsigned long a, long b);

/* the depth of each kind of thing, by row */
float g_8C12AAE4[6][11] = {
    { 10.6000004f, 10.8000002f, 10.4f, 11.2f, 9.6000004f, 11.4f, 5.2f, 4.8000002f, 4.2f, 11.9f, 5.0f },
    { 10.0f, 10.2f, 9.8000002f, 11.0f, 9.4f, 11.4f, 5.2f, 4.7f, 4.1f, 11.9f, 5.0f },
    { 8.6000004f, 8.8000002f, 8.4f, 9.2f, 7.6f, 11.4f, 5.2f, 4.6f, 4.0f, 11.9f, 5.0f },
    { 8.0f, 8.2f, 7.8000002f, 9.0f, 7.4000001f, 11.4f, 5.2f, 4.5f, 3.9000001f, 11.9f, 5.0f },
    { 6.6f, 6.8000002f, 6.4000001f, 7.2f, 5.6f, 11.4f, 5.2f, 4.4000001f, 3.8f, 11.9f, 5.0f },
    { 6.0f, 6.2f, 5.8000002f, 7.0f, 5.4000001f, 11.4f, 5.2f, 4.3000002f, 3.70000005f, 11.9f, 5.0f },
};

/* the file's variables, in the order they have in RAM (8C217F2C-8C217FCC) */
unsigned char g_8C217F2C[4][3];         /* each slot's row */
unsigned char g_8C217F38[4][3];         /* each slot's row before it was raised */
unsigned char g_8C217F44;               /* rows changed */
unsigned char g_8C217F45[6][11][2];     /* how many depths handed out, by row, kind, side */
unsigned char g_8C217FC9;

/* clear the counts and put the six members in rows 0-5 */
void f_8C08CF0C(void)
{
    long i;
    long j;
    long k;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 11; j++) {
            for (k = 0; k < 2; k++) {
                g_8C217F45[i][j][k] = 0;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            g_8C217F2C[i][j] = 128;
            g_8C217F38[i][j] = 128;
        }
    }
    k = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            k = g_8C27CC0C[i].m[j].b16 * 2 + i;
            g_8C217F2C[i][j] = k;
            g_8C217F38[i][j] = k;
        }
    }
    k = 6;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (g_8C217F2C[i][j] == 128) {
                g_8C217F2C[i][j] = k;
                g_8C217F38[i][j] = k++;
            }
        }
    }
    g_8C217F44 = 0;
    g_8C217FC9 = 0;
}

/* clear the counts for a new frame */
void f_8C08D0F4(void)
{
    long i;
    long j;
    long k;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 11; j++) {
            for (k = 0; k < 2; k++) {
                g_8C217F45[i][j][k] = 0;
            }
        }
    }
    g_8C217F44 = 0;
    g_8C217FC9 = 0;
}

/* the next depth for kind b (bit 7: the far side) of slot a */
float f_8C08D170(unsigned long a, unsigned char b)
{
    unsigned char row;
    unsigned char kind;
    unsigned char n;
    unsigned char side;
    float z;

    kind = b & 127;
    side = (b >> 7) & 1;
    if (kind == 10) {
        row = 0;
    } else if (kind == 9) {
        row = 0;
    } else {
        row = g_8C217F2C[(a & 12) >> 2][(a & 48) >> 4];
    }
    n = g_8C217F45[row][kind][side]++;
    if (side) {
        z = n * 0.00100000005f;
        z = g_8C12AAE4[row][kind] - z;
    } else {
        z = n * 0.00100000005f;
        z = g_8C12AAE4[row][kind] + z;
    }
    return z;
}

/* the same, for things that belong to a slot; anything else keeps its depth */
float f_8C08D276(unsigned long a, unsigned char b, float z0)
{
    unsigned char row;
    unsigned char kind;
    unsigned char n;
    unsigned char side;
    float z;

    kind = b & 127;
    side = (b >> 7) & 1;
    switch (a & ~255) {
    case 0x100:
    case 0x200:
    case 0x400:
    case 0x800:
    case 0x1000:
    case 0x2000:
    case 0x8000:
    case 0x200000:
    case 0x400000:
    case 0x800000:
    case 0x1000000:
    case 0x80000:
    case 0x100000:
    case 0x10000:
    case 0x20000:
    case 0x40000:
        if (kind == 10) {
            row = 0;
        } else if (kind == 9) {
            row = 0;
        } else {
            row = g_8C217F2C[(a & 12) >> 2][(a & 48) >> 4];
        }
        n = g_8C217F45[row][kind][side]++;
        if (side) {
            z = g_8C12AAE4[row][kind] - n * 0.00100000005f;
            return z;
        } else {
            z = g_8C12AAE4[row][kind] + n * 0.00100000005f;
            return z;
        }
        break;
    case 0x4000:
        return z0;
        break;
    default:
        f_8C0950EE();
        break;
    }
    PORT_ONLY(return z0;)
}

/* a depth in front of everything */
float f_8C08D452(void)
{
    float z;

    return z = 13.5f + g_8C217FC9++ * 0.00100000005f;
}

/* raise slot a to the front row, or put it back */
void f_8C08D490(unsigned long a, long b)
{
    unsigned char n;

    if (b) {
        n = g_8C217F2C[(a & 12) >> 2][(a & 48) >> 4];
        g_8C217F38[(a & 12) >> 2][(a & 48) >> 4] = n;
        f_8C08D528(a, n - 2);
    } else {
        f_8C08D528(a, n = g_8C217F38[(a & 12) >> 2][(a & 48) >> 4]);
    }
    return;
}

/* move slot a to row b, shifting the rows between */
void f_8C08D528(unsigned long a, long b)
{
    long i;
    long j;
    long k;
    unsigned char cur;
    unsigned char to;

    cur = g_8C217F2C[(a & 12) >> 2][(a & 48) >> 4];
    to = b;
    if (b < 0) {
        to = 0;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (cur > to) {
                if (g_8C217F2C[i][j] >= to && g_8C217F2C[i][j] < cur) {
                    g_8C217F2C[i][j]++;
                } else if (g_8C217F2C[i][j] == cur) {
                    g_8C217F2C[i][j] = to;
                }
            } else if (cur < to) {
                if (g_8C217F2C[i][j] <= to && g_8C217F2C[i][j] > cur) {
                    g_8C217F2C[i][j]--;
                } else if (g_8C217F2C[i][j] == cur) {
                    g_8C217F2C[i][j] = to;
                }
            }
        }
    }
    g_8C217F44 = 1;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 9; j++) {
            for (k = 0; k < 2; k++) {
                g_8C217F45[i][j][k] = 0;
            }
        }
    }
}

void f_8C08D71C(void)
{
    g_8C217F44 = 0;
}

unsigned char f_8C08D726(void)
{
    return g_8C217F44;
}
