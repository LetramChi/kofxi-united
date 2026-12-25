/* 0x131000-0x131FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    char k0;
    unsigned char b1;
    char k2[2];
    unsigned char b4;
    char k5[27];
} M_131170;
typedef struct {
    char k0[5];
    unsigned char b5;
    char k6[4];
    unsigned char bA;
    char kB[0x45];
    unsigned char b50;
    char k51[0xFB];
    M_131170 m[3];
    char k1AC[0x9C];
} P_131170;
typedef struct {
    int a;
    int b;
    int l8;
} E_131170;

extern E_131170 D_00415610[];
extern P_131170 teams[];
extern char D_0035C8A0[];
extern char D_0035C960[];
extern char D_0035D840[];
extern char D_003DC4F0[];
extern int D_00415608;
extern int D_00415958;
extern int D_004159C0[];
extern unsigned char D_004159A0[4];
extern unsigned char D_004159A8;
extern unsigned char D_004159A9;
extern unsigned char D_004159AA;
extern unsigned char D_004159B0;
extern unsigned char D_004159B1;
extern unsigned char D_004159B8;
extern unsigned char D_00415BF8;
extern unsigned char D_0092F35A;

extern /* loads the player select's pictures */ void func_00131170(void *);
extern int func_0014BD50(int);
extern int func_003036A0(void);
extern int func_0032C8B0(int, int);
extern int func_0032CF10(char *, int);
extern void func_00131480(void *);
extern void func_0014BD10(void);
extern void func_00155DA0(void (*)(void *), void *);
extern void func_0018F460(void);
extern void func_00197FF0(void);
extern void func_003036D0(void *);
extern void func_00322030(void);
extern void func_003221B0(int, int, void *, void *, void *, int, int);
extern void func_0032C890(int, int);

/* 0x131170 */
/* loads the player select's pictures */
void func_00131170(void *t) {
    int i;
    P_131170 *p;
    switch (D_00415958) {
    case 0:
        D_004159B8 = 0;
        D_004159B0 = 0;
        D_004159B1 = 1;
        D_004159A8 = 0;
        D_004159A9 = 1;
        D_004159AA = 0xFF;
        D_00415958 = 0x10;
        D_004159A0[0] = 0xFF;
        D_004159A0[1] = 0xFF;
        D_004159A0[2] = 0xFF;
        D_004159A0[3] = 0xFF;
        for (i = 0; i < 4; i++) {
            p = &teams[i];
            if ((!(p->b50 & 1)) || (p->bA != 1)) {
                p->m[0].b1 = 0xFF;
                p->m[0].b4 = 0xFF;
                p->m[1].b1 = 0xFF;
                p->m[1].b4 = 0xFF;
                p->m[2].b1 = 0xFF;
                p->m[2].b4 = 0xFF;
                p->b5 = 3;
                if ((D_0092F35A == 1) || (D_0092F35A == 3)) {
                    p->b5 = 1;
                }
                p->b50 &= ~1;
            }
            p->b50 &= ~2;
        }
        D_00415BF8 = 0;
    case 0x10:
        func_0032C890(1, func_0032CF10(D_003DC4F0, 0x600000));
        for (i = 0; ((unsigned int)i) < 54; i++) {
            D_004159C0[i] = func_0032C8B0(1, i + 1);
        }
        D_00415958 = 0x20;
        break;
    case 0x20:
        for (i = 0; ((unsigned int)i) < 54; i++) {
            D_00415610[i].l8 = D_004159C0[i];
        }
        D_00415958 = 0x21;
    case 0x21:
        func_003036D0(D_0035D840);
        D_00415958 = 0x22;
        break;
    case 0x22:
        if (func_003036A0()) {
            func_00197FF0();
            func_0018F460();
            D_00415958 = 0x23;
        }
        break;
    case 0x23:
        D_00415608 = func_0032C8B0(1, 0x37);
        func_00322030();
        D_00415958 = 0x30;
        break;
    case 0x30:
        func_003221B0(func_0032C8B0(1, 0), 0, D_0035D840, D_0035C8A0, D_0035C960, 0, 0);
        func_0018F460();
        D_00415958 = 0x40;
        func_0014BD10();
        break;
    case 0x40:
        if (func_0014BD50(1)) {
            D_00415958 = 0;
            func_00155DA0(func_00131480, t);
        }
        break;
    }
}
