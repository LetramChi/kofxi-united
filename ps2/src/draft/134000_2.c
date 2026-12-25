/* 0x134000-0x134FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
    s8 b7;
    s8 p8[8];
    u8 b10;
    s8 p11[15];
} MEMB_134970;
typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    s8 p6[4];
    u8 bA;
    s8 pB[0x1D];
    u8 b28[3];
    s8 p2B[0x19];
    s32 l44;
    s32 l48;
    s32 l4C;
    u8 b50;
    s8 p51[0xFB];
    MEMB_134970 m[3];
    s8 p1AC[0x9C];
} TT_134970;
typedef struct {
    u8 a;
    u8 b;
} PRE_134970;
typedef struct {
    u8 n[6][3];
} ORD_134970;
typedef struct {
    s8 p0[0x2C];
    u8 b2C;
    u8 b2D[3];
    u8 b30;
} LNK_134970;

extern LNK_134970 D_01DFBED0;
extern PRE_134970 D_00415AE0[][4][3];
extern TT_134970 teams[];
extern s8 D_0035C4A0[][3];
extern s8 D_009BD9F8;
extern s8 D_009BDA08;
extern u8 D_0092F35A;
extern u8 D_009BDAA0;
extern u8 D_009E9780;

extern f32 njRandom(void);
extern s32 func_00131E40(s32, u16, s32);
extern s32 func_0013B150(s32);
extern u8 func_0013B010(s32, u8);
extern void func_00134970(void);
extern void func_00137130(s32, s16);
extern void func_0013B420(s32);
extern void func_0014AF50(void);
extern void func_0019FE60(s32);

/* 0x134970 */
void func_00134970(void) {
    u8 order[6][3] = {{0, 1, 2}, {0, 2, 1}, {1, 0, 2}, {1, 2, 0}, {2, 0, 1}, {2, 1, 0}};
    s32 j2;
    s32 i;
    s32 j;
    s8 p;
    MEMB_134970 *m;
    u16 c;
    u8 r;
    s32 ch;
    s32 k;
    u8 c2;
    for (i = 0; i < D_009BDAA0; i++) {
        if ((1 == teams[i].bA) && (!(teams[i].b50 & 8))) {
            p = 11.0f * njRandom();
            for (j = 0; j < 3; j++) {
                m = &teams[i].m[j];
                switch (m->b0) {
                case 0:
                    break;
                case 1:
                    do {
                        c = 48.0f * njRandom();
                    } while (func_00131E40(i, c, 1));
                    m->b4 = c;
                    break;
                case 2:
                    m->b4 = D_0035C4A0[p][j];
                    break;
                }
            }
        }
    }
    for (i = 0; i < D_009BDAA0; i++) {
        switch (teams[i].bA) {
        case 1:
            if (teams[i].b5 == 1) {
                teams[i].m[1].b4 = teams[i].m[0].b4;
                teams[i].m[2].b4 = teams[i].m[0].b4;
            }
            if (((teams[i].b50 & 2) && (D_0092F35A == 0)) && (teams[i].b2 & 1)) {
                teams[i].b1 = teams[i].b5 * njRandom();
            }
            break;
        case 2:
        default:
            switch (D_009BDA08) {
            case 1:
                teams[i].b5 = 1;
                func_00137130(i, 0x21);
                break;
            case 2:
                teams[i].b5 = 1;
                func_00137130(i, 0x22);
                break;
            case 3:
                teams[i].b5 = 1;
                func_00137130(i, 0x23);
                break;
            case 4:
                teams[i].b5 = 1;
                func_00137130(i, 0x24);
                break;
            case 5:
                teams[i].b5 = 1;
                func_00137130(i, 0x25);
                break;
            case 6:
                teams[i].b5 = 1;
                func_00137130(i, 0x26);
                break;
            case 7:
                teams[i].b5 = 1;
                func_00137130(i, 0x27);
                break;
            case 0:
            default:
                if (D_009E9780 == 13) {
                    break;
                }
                if (D_0092F35A == 1) {
                    if ((D_009E9780 == 7) && (D_01DFBED0.b2C != 0xFF)) {
                        if (D_01DFBED0.b2C == 0xF0) {
                            teams[i].b5 = 3;
                            D_0092F35A = 0;
                        } else {
                            teams[i].b5 = 1;
                            r = D_01DFBED0.b2C;
                            func_00137130(i, r);
                            break;
                        }
                    } else {
                        teams[i].b5 = 1;
                        func_00137130(i, D_00415AE0[D_009BD9F8][i][(u8)(3.0f * njRandom())].a);
                        break;
                    }
                } else if (D_0092F35A == 3) {
                    if ((D_009E9780 == 7) && (D_01DFBED0.b2C != 0xFF)) {
                        teams[i].b5 = 1;
                        func_00137130(i, D_01DFBED0.b2C);
                    } else {
                        teams[i].b5 = 1;
                        func_0013B420(i);
                    }
                    break;
                } else {
                    teams[i].b5 = 3;
                    if (D_0092F35A == 0) {
                        if ((D_009E9780 == 7) && (D_01DFBED0.b2C != 0xFF)) {
                            if (D_01DFBED0.b30 == 1) {
                                teams[i].b5 = 1;
                                if (D_01DFBED0.b2C == 0xFE) {
                                    func_00137130(i, D_00415AE0[D_009BD9F8][i][(u8)(3.0f * njRandom())].a);
                                } else {
                                    func_00137130(i, D_01DFBED0.b2C);
                                }
                            } else {
                                teams[i].b1 = 0;
                                for (j = 0; j < 3; j++) {
                                    teams[i].m[j].b4 = (teams[i].m[j].b5 = 0xFF);
                                }
                                for (j2 = 0; j2 < 3; j2++) {
                                    m = &teams[i].m[j2];
                                    m->b0 = 0;
                                    m->b5 = 0xFF;
                                    ch = D_01DFBED0.b2D[j2];
                                    r = func_0013B010(ch, func_0013B150(0x100));
                                    m->b4 = ch;
                                    m->b5 = r;
                                    m->b6 = r;
                                }
                                teams[i].bA = 2;
                                teams[i].l44 = 0;
                                teams[i].l48 = 0;
                                teams[i].l4C = 0;
                                func_0019FE60(i);
                            }
                            break;
                        }
                        teams[i].b1 = teams[i].b5 * njRandom();
                    } else {
                        teams[i].b1 = 0xFF;
                    }
                }
                for (j = 0; j < 3; j++) {
                    teams[i].m[j].b4 = (teams[i].m[j].b5 = 0xFF);
                }
                for (j = 0; j < 3; j++) {
                    m = &teams[i].m[j];
                    m->b0 = 0;
                    m->b5 = 0xFF;
                    ch = D_00415AE0[D_009BD9F8][i][j].a;
                    r = func_0013B010(ch, func_0013B150(0x100));
                    m->b4 = ch;
                    m->b5 = r;
                    m->b6 = r;
                }
                break;
            }
            teams[i].bA = 2;
            teams[i].l44 = 0;
            teams[i].l48 = 0;
            teams[i].l4C = 0;
            func_0019FE60(i);
            break;
        }
    }
    for (i = 0; i < D_009BDAA0; i++) {
        switch (teams[i].bA) {
        case 1:
            if (!D_0092F35A) {
                teams[i].b1 = 0;
            } else {
                teams[i].b1 = 0xFF;
            }
            break;
        case 2:
            if (D_0092F35A == 0) {
                teams[i].b1 = teams[i].b5 * njRandom();
            } else {
                teams[i].b1 = 0xFF;
            }
            break;
        }
    }
    for (i = 0; i < D_009BDAA0; i++) {
        switch (teams[i].bA) {
        case 1:
            teams[i].b28[0] = 0;
            teams[i].b28[1] = 1;
            teams[i].b28[2] = 2;
            teams[i].m[0].b10 = 0;
            teams[i].m[1].b10 = 1;
            teams[i].m[2].b10 = 2;
            break;
        case 2:
            if (teams[i].b5 != 1) {
                k = ((s32)(6.0f * (6.0f * njRandom()))) % 6;
            } else {
                k = 0;
            }
            teams[i].b28[0] = order[k][0];
            teams[i].m[order[k][0]].b10 = 0;
            teams[i].b28[1] = order[k][1];
            teams[i].m[order[k][1]].b10 = 1;
            c2 = order[k][2];
            teams[i].b28[2] = c2;
            teams[i].m[c2].b10 = 2;
            break;
        }
    }
    for (i = 0; i < D_009BDAA0; i++) {
        for (j = 0; j < 3; j++) {
            teams[i].m[j].b1 = teams[i].m[j].b4;
            teams[i].m[j].b2 = teams[i].m[j].b5;
            teams[i].m[j].b3 = teams[i].m[j].b6;
        }
    }
    func_0014AF50();
}
