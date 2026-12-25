/* 0x154000-0x154FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    unsigned int n;
    unsigned int e[1];
} HEAD_1543F0;
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 2;
} BT_1549B0;
typedef struct {
    u8 w58;
    u8 w59;
    u8 w5A[4];
    u8 w5E;
    u8 w5F;
    u8 w60;
    u8 w61;
    u8 w62;
    u8 w63;
    u8 w64;
    u8 w65;
} OP_1549B0;
typedef struct {
    u8 w58;
    u8 w59;
    u8 w5A[4];
    u8 w5E;
    u8 w5F;
    u8 w60;
    u8 w61;
    u8 w62;
    u8 w63;
    BT_1549B0 w64;
    u8 w65;
} OB_1549B0;

extern HEAD_1543F0 *D_0092EF70;
extern OP_1549B0 D_0092F358;
extern char *D_0092EF78;
extern char *D_0092EF80;
extern char *D_0092EF88;
extern char D_0035E7B8[];
extern char D_0035E7C0[];
extern char D_003DD118[];
extern char D_003DD150[];
extern int *D_0092EF58;
extern int *D_01D31E50;
extern int D_0092EF60;
extern int D_0092EF68;
extern int D_009BDA20;
extern signed char D_0092F340;
extern u16 D_0092F348;
extern u8 D_0092F358_2;
extern u8 D_0092F359_2;
extern u8 D_0092F35E_2;
extern u8 D_0092F35F_2;
extern u8 D_0092F360_2;
extern u8 D_0092F361_2;
extern u8 D_0092F362_2;
extern u8 D_0092F363_2;
extern u8 D_0092F365_2;
extern u8 D_009CB271;
extern u8 D_009CB272;

extern /* loads the stage n: the picture and its parts, or one of the three-dimensional ones from the ninth on */ void
func_001543F0(signed char);
extern int func_0032C8B0(int, int);
extern int sprintf(char *, const char *, ...);
extern s32 func_0030D4F0();
extern void func_00154190(void);
extern void func_0018F2B0(int);
extern void func_001A3DB0(char *, void *);
extern void func_001A40D0(char *, void *, int);
extern void func_00309710(void);
extern void func_00309730(void);
extern void func_00322180(void);
extern void func_003225E0(void *, int, void *, int, int);
extern void func_00322A70(void);
extern void func_0032C890(int, void *);
extern void func_00336D50(void);
extern void game_options_default(void);
extern void njReleaseTexture(void *);
extern void njSetBackColor(int, int, int);

/* 0x154190 */
void func_00154190(void) {
    if (!(D_0092F348 & 2)) {
        func_0030D4F0();
    }
}

/* 0x1543F0 */
/* loads the stage n: the picture and its parts, or one of the three-dimensional ones from the ninth on */
void func_001543F0(signed char n) {
    char buf[64];
    int *p;
    unsigned int i;
    HEAD_1543F0 *h;
    unsigned int k;
    func_00322A70();
    if (D_009BDA20) {
        p = D_01D31E50;
        D_01D31E50 = 0;
        func_00309730();
    } else {
        if (D_0092EF58) {
            p = D_0092EF58;
            D_0092EF70 = 0;
            D_0092EF88 = 0;
            D_0092EF80 = 0;
            D_0092EF78 = 0;
        }
        func_0018F2B0(2);
        njReleaseTexture(D_0035E7B8);
        njReleaseTexture(D_0035E7C0);
    }
    D_0092F340 = n;
    if (n < 9) {
        sprintf(buf, D_003DD118, n);
        D_0092EF58 = p;
        func_001A40D0(buf, p, 0x380000);
        func_0032C890(4, D_0092EF58);
        D_0092EF70 = (HEAD_1543F0 *)func_0032C8B0(4, 0);
        D_0092EF68 = func_0032C8B0(4, 1);
        if (D_0092F340 == 4) {
            D_0092EF60 = func_0032C8B0(4, 2);
        } else {
            D_0092EF60 = 0;
        }
        h = D_0092EF70;
        k = h->n;
        for (i = 0; i < k; i++) {
            unsigned int off = h->e[i] & 0xFFFFFF;
            switch ((h->e[i] >> 24) & 0xFF) {
            case 0:
                D_0092EF88 = ((char *)h) + off;
                break;
            case 1:
                D_0092EF80 = ((char *)h) + off;
                break;
            case 2:
                D_0092EF78 = ((char *)h) + off;
                break;
            case 3:
                func_00322180();
                func_003225E0(h, 3, D_0035E7B8, 1, 0x100);
                break;
            }
        }
        D_009BDA20 = 0;
    } else {
        njSetBackColor(0, 0, 0);
        sprintf(buf, D_003DD150, D_0092F340 - 8);
        D_01D31E50 = p;
        func_001A3DB0(buf, p);
        func_00309710();
        D_009BDA20 = 1;
    }
}

/* 0x1549B0 */
void game_options_default(void) {
    func_00336D50();
    D_0092F358_2 = D_009CB272;
    D_0092F359_2 = D_009CB271;
    D_0092F35E_2 = 0;
    D_0092F35F_2 = 0;
    D_0092F360_2 = 0;
    D_0092F361_2 = 0x7F;
    D_0092F362_2 = 3;
    D_0092F363_2 = 3;
    D_0092F358.w64 = 0;
    D_0092F358.w64 |= 1;
    D_0092F358.w64 |= 2;
    D_0092F358.w64 |= 4;
    D_0092F358.w64 |= 8;
    D_0092F358.w64 |= 0x20;
    D_0092F358.w64 |= 0x10;
    D_0092F365_2 = 1;
}
