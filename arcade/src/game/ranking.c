/* ranking.c - "RankingDirector": the ranking screen, its pictures ra_*.lz and its movie
 * Ranking_Movie.Mdp
 * @base 8C0D9520 */
#include "kofxi.h"

typedef struct {
    long unk[4];
    void *work;                 /* 16 */
} TASK;

/* Ninja's NJS_TEXNAME and NJS_TEXLIST */
typedef struct {
    void *filename;
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned long nbTexture;
} NJS_TEXLIST;

extern unsigned short g_8C27CB66;
extern unsigned char g_8C27CAA4;
extern void *g_8C35B158[32];

/* the file's variables, in the order they have in RAM (8C369DE4-8C369E10) */
char g_8C369DE4;                        /* the kinds of ranking to show: the first */
char g_8C369DE5;                        /* and the second */
NJS_TEXNAME g_8C369DE8[2];
void *g_8C369E00[2];                    /* the two pictures */
char g_8C369E08;                        /* the screen is done */
unsigned char g_8C369E09;               /* the director's step */
unsigned char g_8C369E0A[6];            /* nothing refers to it */

/* this file's data: the texture list and the files' names */
NJS_TEXLIST g_8C131A5C = { g_8C369DE8, 2 };
char *g_8C131A64[2] = { "ra_000.lz", "ra_001.lz" };
char *g_8C131A6C[1] = { "Ranking_Movie.Mdp" };

TASK *f_8C079918(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
void f_8C079B32(void (*func)(TASK *t), TASK *t);
void f_8C079B50(TASK *t);
void f_8C079850(void);
void f_8C07A118(void (*func)(TASK *t));
void f_8C07A156(const char *name);
void f_8C0950CC(long n);
void f_8C095750(void);
void f_8C095800(void);
void f_8C095854(void);
void f_8C0A0906(void);
void f_8C0A5EC8(TASK *t);
void f_8C0A9CB8(void);
void f_8C0EAB7C(TASK *t);
void f_8C0DB304(void);
void f_8C0DB380(void);
void *f_8C0BD75E(char *name);
void *f_8C0EBEEC(void *p);
void f_8C0BEB70(void **pp);
void f_8C0BEB96(void);
void f_8C0BEC9C(void);
short f_8C0BEBCA(char **p, long n);
long f_8C091E82(void);
void f_8C091F22(NJS_TEXLIST *tl);
void f_8C060B48(void);
void f_8C060D00(void *a, long b, NJS_TEXLIST *tl, long c, long d);
void f_8C060E54(void);
void f_8C060FF2(void);
void f_8C061084(long first, long last, float z0, float dz);
void f_8C061388(void);
void f_8C06154C(long n, long a, long b);
long f_8C06175A(long n, long a);
void f_8C0D9E30(void);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned long index, unsigned long attr);
void njReleaseTexture(NJS_TEXLIST *tl);

void f_8C0D96A0(TASK *t);
void f_8C0D96C6(TASK *t);
void f_8C0D971C(TASK *t);
void f_8C0D992A(TASK *t);
void f_8C0D9BDC(void);

/* starts the ranking screen from the debug menu */
void f_8C0D9520(TASK *t)
{
    f_8C095854();
    f_8C0DB304();
    f_8C079850();
    f_8C0A0906();
    g_8C369E09 = 0;
    g_8C369E08 = 0;
    f_8C079918(f_8C0D971C, "RankingDirector", 9, 4, 0);
    f_8C07A156("DEBUG RANKING");
    njSetBackColor(0, 0, 0);
    f_8C079B32(f_8C0D96A0, t);
}

/* starts it in the game, and what comes after it */
void f_8C0D95BC(TASK *t)
{
    f_8C0950CC(259);
    f_8C095854();
    f_8C095750();
    f_8C0DB304();
    f_8C079850();
    f_8C0A0906();
    g_8C369E09 = 0;
    g_8C369E08 = 0;
    f_8C079918(f_8C0D971C, "RankingDirector", 9, 4, 0);
    f_8C07A156("DEBUG RANKING");
    njSetBackColor(0, 0, 0);
    if (g_8C27CB66 == 5) {
        f_8C07A118(f_8C0EAB7C);
    } else {
        f_8C07A118(f_8C0A5EC8);
    }
    f_8C079B32(f_8C0D96A0, t);
}

/* waits for the screen to be done */
void f_8C0D96A0(TASK *t)
{
    if (g_8C369E08) {
        f_8C095800();
        f_8C079B32(f_8C0D96C6, t);
    }
}

void f_8C0D96C6(TASK *t)
{
    g_8C27CAA4 = 255;
    f_8C0DB380();
    f_8C0D9BDC();
    f_8C0D9E30();
    f_8C079B50(t);
    return;
}

/* the director: loads the pictures and the movie, then plays it */
void f_8C0D971C(TASK *t)
{
    char u24[64];
    long k = 5;
    long i;
    long u4[3];
    void *p;

    switch (g_8C369E09) {
    case 0:
        f_8C061084(1, 100, 0.0f, 0.5f);
        g_8C369E09++;
    case 1:
        for (i = 0; i < 2; i++) {
            p = f_8C0BD75E(g_8C131A64[i]);
            g_8C369E00[i] = f_8C0EBEEC(p);
            PORT_ONLY(if (i == 0) port_rank_picture(g_8C369E00[0]);)
            f_8C0BEB70(&p);
        }
    case 2:
        for (i = 0; i < 2; i++) {
            njSetTextureName(&g_8C369DE8[i], g_8C369E00[i], i + 16, 0x40800000);
        }
        g_8C369E09++;
        break;
    case 3:
        f_8C091F22(&g_8C131A5C);
        g_8C369E09++;
        break;
    case 4:
        if (f_8C091E82()) {
            for (i = 0; i < 2; i++) {
                f_8C0BEB70(&g_8C369E00[i]);
            }
            g_8C369E09++;
            f_8C0A9CB8();
            f_8C0BEB96();
            f_8C060B48();
        }
        break;
    case 5:
        if (f_8C0BEBCA(g_8C131A6C, 1)) {
            for (i = 0; i < sizeof g_8C131A6C / sizeof g_8C131A6C[0]; i++) {
                f_8C060D00(g_8C35B158[i], 0, &g_8C131A5C, 0, 0);
            }
            f_8C0BEB96();
            g_8C369E09 = 0;
            f_8C079B32(f_8C0D992A, t);
        }
        break;
    }
}

/* after loading: the movie's parts for the two rankings, one after the other */
void f_8C0D992A(TASK *t)
{
    long first[11] = { 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 };
    long second[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

    switch (g_8C369E09) {
    case 0:
        f_8C095750();
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        f_8C060FF2();
        f_8C06154C(24, 1, 0);
        g_8C369E09 = 1;
        break;
    case 1:
        if (f_8C06175A(24, 0)) {
            f_8C061388();
            g_8C369E09 = 2;
        } else {
            break;
        }
    case 2:
        f_8C06154C(first[g_8C369DE4], 1, 0);
        g_8C369E09 = 3;
        break;
    case 3:
        if (f_8C06175A(first[g_8C369DE4], 0)) {
            f_8C061388();
            g_8C369E09 = 4;
        } else {
            break;
        }
    case 4:
        f_8C06154C(25, 1, 0);
        g_8C369E09 = 5;
        break;
    case 5:
        if (f_8C06175A(25, 0)) {
            f_8C061388();
            njSetBackColor(0, 0, 0);
            g_8C369E09 = 16;
        } else {
            break;
        }
    case 16:
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        f_8C060FF2();
        f_8C06154C(11, 1, 0);
        g_8C369E09 = 17;
        break;
    case 17:
        if (f_8C06175A(11, 0)) {
            f_8C061388();
            g_8C369E09 = 18;
        } else {
            break;
        }
    case 18:
        f_8C06154C(second[g_8C369DE5], 1, 0);
        g_8C369E09 = 19;
        break;
    case 19:
        if (f_8C06175A(second[g_8C369DE5], 0)) {
            f_8C061388();
            g_8C369E09 = 20;
        } else {
            break;
        }
    case 20:
        f_8C06154C(12, 1, 0);
        g_8C369E09 = 21;
        break;
    case 21:
        if (f_8C06175A(12, 0)) {
            njSetBackColor(0, 0, 0);
            f_8C061388();
            g_8C369E09 = 32;
        } else {
            break;
        }
    case 32:
        g_8C369E08 = 1;
        break;
    }
    return;
}

/* frees the pictures and the movie */
void f_8C0D9BDC(void)
{
    long i;

    for (i = 0; i < 2; i++) {
        f_8C0BEB70(&g_8C369E00[i]);
    }
    njReleaseTexture(&g_8C131A5C);
    f_8C060E54();
    f_8C0BEC9C();
}

/* sets which rankings to show */
void f_8C0D9C38(long a, long b)
{
    g_8C369DE4 = a;
    g_8C369DE5 = b;
}
