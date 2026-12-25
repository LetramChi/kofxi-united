/* 0x33B000-0x33BFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    char k0[3];
    unsigned char b3;
    char k4[0x148];
    struct {
        char k0;
        unsigned char b1;
        char k2[30];
    } m[3];
    char k1AC[0x9C];
} P_33B1A0;
typedef struct {
    unsigned char a;
    unsigned char b;
    unsigned short n;
    unsigned char k[1200];
} W_33B1A0;
typedef struct {
    unsigned short n;
    unsigned char k[1200];
} R_33B1A0;
typedef struct {
    unsigned char a;
    unsigned short b;
    R_33B1A0 *p;
    int c;
} V_33B1A0;

extern P_33B1A0 teams[];
extern R_33B1A0 D_009CB290[][49];
extern V_33B1A0 D_009E8AF0[];
extern W_33B1A0 D_009E8B10[];
extern char D_00404B90[];
extern int D_009BD590;
extern int D_009BDA48;
extern int D_01DDE7E8;
extern int D_01DDE8B0;
extern int D_01DDE8B8;
extern int D_01DDE8C8;
extern int D_01DDE8F0;
extern unsigned char D_009CB24A;
extern unsigned char D_009E95C0;
extern unsigned char D_009E9738;
extern unsigned char D_01DDE810;
extern unsigned char D_01DDE818;
extern unsigned char D_01DDE868[];
extern unsigned char D_01DDE878;
extern unsigned char D_01DDE888;

extern /* opens the command list for the side n */ void func_0033B1A0(int);
extern void *memcpy(void *, void *, unsigned int);
extern void *memset(void *, int, unsigned int);
extern void func_00155B50(void (*)(void *), char *, int, int, int);
extern void func_003054D0(void);
extern void func_0032FE70(void *);
extern void func_0033B4E0(void);
extern void func_0033BA10(void);
extern void func_0033BA40(void);

/* 0x33B1A0 */
/* opens the command list for the side n */
void func_0033B1A0(int n) {
    unsigned char c;
    R_33B1A0 *r;
    int o = !n;
    if (D_009E95C0 == 9) {
        switch (D_01DDE8B8) {
        case 0:
            if (D_009E9738) {
                return;
            }
            if (D_009E8B10[o].a == 0) {
                D_009E8B10[n].a = 1;
                D_009E8B10[n].n = 0;
                o = teams[n].b3;
                D_009E8B10[n].b = teams[n].m[o].b1;
            }
            D_01DDE818 = 0;
            return;
        case 3:
            if (D_009BD590 == 0) {
                func_0033BA10();
                o = teams[n].b3;
                D_009E8B10[n].b = (c = teams[n].m[o].b1);
                r = &D_009CB290[n][c];
                memcpy(D_009E8B10[n].k, r->k, 1200);
                D_009E8B10[n].n = r->n;
                D_009E8B10[n].a = 0;
                D_009E8AF0[n].a = 0;
                D_009E8AF0[n].b = 0;
                D_009E8AF0[n].p = r;
                D_009E95C0 = 9;
                D_01DDE8C8 = 0;
                D_01DDE8B0 = 0;
                D_01DDE878 = c;
                func_003054D0();
            } else {
                D_01DDE818 = 0;
                D_01DDE8F0 = 0;
                D_01DDE888 = 0;
            }
            break;
        }
        return;
    }
    switch (D_009CB24A) {
    case 0:
        return;
    case 1:
        if (!D_009E9738) {
            D_009BDA48 = 0;
            D_01DDE7E8 = 0;
            func_00155B50(func_0032FE70, D_00404B90, 0, 0, 0);
            D_01DDE818 = 8;
            D_01DDE810 = 0;
            D_009E9738 = 1;
            memset(D_01DDE868, 0xFF, 11);
        }
        break;
    case 2:
        D_009E95C0 = (n) ? (2) : (1);
        func_003054D0();
        break;
    }
}

/* 0x33B4E0 */
void func_0033B4E0(void) {
}

/* 0x33BA40 */
void func_0033BA40(void) {
}
