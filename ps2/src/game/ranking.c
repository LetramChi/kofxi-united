/* ranking.c - "RankingDirector": the ranking screen, its pictures ra_*.lz and its movie
 * Ranking_Movie.Mdp
 * From kofxi-atomiswave's src/game/ranking.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

/* Ninja's NJS_TEXNAME and NJS_TEXLIST */
typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned int nbTexture;
} NJS_TEXLIST;

extern unsigned short D_009BDAA8;
extern unsigned char D_009BD9D0;
extern void *D_009BBB70[32];

/* the file's variables, in the order they have in RAM (8C369DE4-8C369E10) */
char D_004155D8;                        /* the kinds of ranking to show: the first */
char D_004155D0;                        /* and the second */
NJS_TEXNAME D_004155F8[2];
void *D_004155E0[2];                    /* the two pictures */
unsigned char D_004155C8;                        /* the screen is done */
unsigned char D_004155C0;               /* the director's step */

/* this file's data: the texture list and the files' names */
/* the list begins 8 bytes before what the code fills */
NJS_TEXLIST D_0035C428 = { (NJS_TEXNAME *)((char *)D_004155F8 - 8), 2 };
char *D_0035C430[2] = { "RANKING\\RA_000.LZ", "RANKING\\RA_001.LZ" };
char *D_0035C438[1] = { "RANKING\\RANKING.MDP" };

TASK *func_00155B50(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void func_00155DA0(void (*func)(TASK *t), TASK *t);
void func_00155DC0(TASK *t);
void func_00155A10(void);
void func_00156340(void (*func)(TASK *t));
void func_00156390(const char *name);
void func_001A0530(int n);
void func_001A0C00(void);
void func_001A0CC0(void);
void func_001A0D40(void);
void func_0014D1F0(void);
void scene_next(TASK *t);
void func_00197FF0(void);
void func_00329670(TASK *t);
void func_001558C0(void);
void func_00155940(void);
void *func_0018E750(char *name);
void *func_001983B0(void *p);
void func_0018F420(void **pp);
void func_0018F460(void);
void func_0018F5A0(void);
short func_0018F4B0(char **p, int n);
int func_003036A0(void);
void func_003036D0(NJS_TEXLIST *tl);
void func_00322030(void);
void func_003225E0(void *a, int b, NJS_TEXLIST *tl, int c, int d);
void func_00322A70(void);
void func_00322B60(void);
void func_00322C00(int first, int last, float z0, float dz);
void func_003236D0(void);
void func_00323890(int n, int a, int b);
int func_00323B40(int n, int a);
void func_001548D0(void);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned int index, unsigned int attr);
void njReleaseTexture(NJS_TEXLIST *tl);

void func_001300E0(TASK *t);
void func_00130130_2(TASK *t);
void func_00130180(TASK *t);
void func_00130360(TASK *t);
void func_00130770(void);

/* starts it in the game, and what comes after it */
void func_00130000(TASK *t)
{
    func_001A0530(259);
    func_001A0D40();
    func_001A0C00();
    func_001558C0();
    func_00155A10();
    func_0014D1F0();
    D_004155C0 = 0;
    D_004155C8 = 0;
    func_00155B50(func_00130180, "RankingDirector", 9, 4, 0);
    func_00156390("DEBUG RANKING");
    njSetBackColor(0, 0, 0);
    if (D_009BDAA8 == 5) {
        func_00156340(func_00329670);
    } else {
        func_00156340(scene_next);
    }
    func_00155DA0(func_001300E0, t);
}

/* waits for the screen to be done */
void func_001300E0(TASK *t)
{
    if (D_004155C8) {
        func_001A0CC0();
        func_00155DA0(func_00130130_2, t);
    }
}

/* the director: loads the pictures and the movie, then plays it */
void func_00130180(TASK *t)
{
    char u24[64];
    int k = 5;
    int i;
    int u4[3];
    void *p;

    switch (D_004155C0) {
    case 0:
        func_00322C00(1, 100, 0.0f, 0.5f);
        D_004155C0++;
    case 1:
        for (i = 0; i < 2; i++) {
            p = func_0018E750(D_0035C430[i]);
            D_004155E0[i] = func_001983B0(p);
            func_0018F420(&p);
        }
    case 2:
        for (i = 0; i < 2; i++) {
            D_004155F8[i].filename = D_004155E0[i];
        }
        D_004155C0++;
        break;
    case 3:
        func_003036D0(&D_0035C428);
        D_004155C0++;
        break;
    case 4:
        if (func_003036A0()) {
            D_004155C0++;
            func_00197FF0();
            func_0018F460();
            func_00322030();
        }
        break;
    case 5:
        if (func_0018F4B0(D_0035C438, 1)) {
            for (i = 0; i < sizeof D_0035C438 / sizeof D_0035C438[0]; i++) {
                func_003225E0(D_009BBB70[i], 0, &D_0035C428, 0, 0);
            }
            func_0018F460();
            D_004155C0 = 0;
            func_00155DA0(func_00130360, t);
        }
        break;
    }
}

/* after loading: the movie's parts for the two rankings, one after the other */
void func_00130360(TASK *t)
{
    int first[11] = { 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 };
    int second[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

    switch (D_004155C0) {
    case 0:
        func_001A0C00();
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        func_00322B60();
        func_00323890(24, 1, 0);
        D_004155C0 = 1;
        break;
    case 1:
        if (func_00323B40(24, 0)) {
            func_003236D0();
            D_004155C0 = 2;
        } else {
            break;
        }
    case 2:
        func_00323890(first[D_004155D8], 1, 0);
        D_004155C0 = 3;
        break;
    case 3:
        if (func_00323B40(first[D_004155D8], 0)) {
            func_003236D0();
            D_004155C0 = 4;
        } else {
            break;
        }
    case 4:
        func_00323890(25, 1, 0);
        D_004155C0 = 5;
        break;
    case 5:
        if (func_00323B40(25, 0)) {
            func_003236D0();
            njSetBackColor(0, 0, 0);
            D_004155C0 = 16;
        } else {
            break;
        }
    case 16:
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        func_00322B60();
        func_00323890(11, 1, 0);
        D_004155C0 = 17;
        break;
    case 17:
        if (func_00323B40(11, 0)) {
            func_003236D0();
            D_004155C0 = 18;
        } else {
            break;
        }
    case 18:
        func_00323890(second[D_004155D0], 1, 0);
        D_004155C0 = 19;
        break;
    case 19:
        if (func_00323B40(second[D_004155D0], 0)) {
            func_003236D0();
            D_004155C0 = 20;
        } else {
            break;
        }
    case 20:
        func_00323890(12, 1, 0);
        D_004155C0 = 21;
        break;
    case 21:
        if (func_00323B40(12, 0)) {
            njSetBackColor(0, 0, 0);
            func_003236D0();
            D_004155C0 = 32;
        } else {
            break;
        }
    case 32:
        D_004155C8 = 1;
        break;
    }
    return;
}

/* frees the pictures and the movie */
void func_00130770(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        func_0018F420(&D_004155E0[i]);
    }
    njReleaseTexture(&D_0035C428);
    func_00322A70();
    func_0018F5A0();
}

/* sets which rankings to show */
void func_001307E0(int a, int b)
{
    D_004155D8 = a;
    D_004155D0 = b;
}
