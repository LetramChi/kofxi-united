/* 0x1A2000-0x1A2FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 a;
    u16 b;
    u16 o;
    u16 c;
    s16 d;
    s16 e;
} K_1A2570;
typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    s32 w4;
    s32 w8;
} RP_1A28B0;
typedef struct {
    u8 x;
    s8 r[31];
} E32_1A28B0;
typedef struct {
    u8 p0[3];
    u8 b3;
    s8 p4[6];
    u8 bA;
    s8 pB[0x142];
    E32_1A28B0 e[7];
    s8 p22D[0x1B];
} TM_1A28B0;
typedef struct {
    s32 w0;
    s8 p[156];
} K160_1A28B0;
typedef struct {
    s32 a;
    u8 n;
    u8 b5;
    u8 b6;
    s8 p[4];
    u8 bB;
    u8 bC;
    s8 q[5];
    s16 h12;
    s16 h14;
    s8 r[2];
    s32 w18;
    s16 h1C;
    s8 s[2];
    s32 w20;
    s16 h24;
} P_1A2F50;

extern K160_1A28B0 D_009BE8C0[];
extern K_1A2570 pads[];
extern RP_1A28B0 D_009E8AF0[];
extern TM_1A28B0 D_009BDB50[];
extern s32 D_009BD590;
extern s32 D_009E9478;
extern s32 D_01D4D918;
extern s8 D_009CB290[][0xE612];
extern s8 D_009E8B10[][0x4B4];
extern u16 D_003663D0[];
extern u16 D_003663F0[];
extern u8 D_009BD9D0;
extern u8 D_009BEA00[][4];
extern u8 D_009BEA08[][4];
extern u8 D_009CB240;
extern u8 D_009CB250[][9];
extern u8 D_009CB258[][9];
extern u8 D_009E95C0;
extern u8 D_009E9600[][4][32];
extern u8 D_009E9730;
extern u8 D_009E9780;
extern u8 game_mode;

extern s32 func_0011D378(s32, s32, void *);
extern s32 func_001A2570(u8, u8);
extern u16 func_001A28B0(u8, u16);
extern u16 func_001A3420(s32, s32, u16);
extern void func_0011DA08(s32, s32, void *);
extern void func_001A2F50(P_1A2F50 *);

/* 0x1A2570 */
s32 func_001A2570(u8 p, u8 q) {
    u16 lo = 0;
    s32 ok = 1;
    u16 hi = 0;
    K_1A2570 *k = &pads[p];
    u8 *b = D_009E9600[p][q];
    u16 m;
    if (func_0011D378(p, q, b) == 0) {
        ok = 0;
    } else if (b[0] == 0) {
        if (D_009BEA08[p][q] == 7) {
            if (D_009E9600[p][q][7] < 0x30) {
                m = 0x10;
            } else if (D_009E9600[p][q][7] > 0xC0) {
                m = 0x40;
            } else {
                m = 0;
            }
            if (D_009E9600[p][q][6] < 0x30) {
                m |= 0x80;
            } else if (D_009E9600[p][q][6] > 0xC0) {
                m |= 0x20;
            }
            lo = D_009E9600[p][q][2];
            if (lo == 0xFF) {
                lo = m ^ 0xFF;
            }
        } else {
            lo = D_009E9600[p][q][2];
        }
        hi = D_009E9600[p][q][3] << 8;
    }
    if (D_009BEA08[p][q] != D_009E9600[p][q][1] >> 4) {
        ok = 0;
    }
    k->o = k->a;
    k->a = lo | hi;
    k->a ^= 0xFFFF;
    k->b = (k->o ^ 0xFFFF) & k->a;
    if (game_mode == 8 && D_009E95C0 == 9) {
        if (k->o ^ k->a) {
            k->e = 0;
            k->d = 0;
            k->c = k->a;
        } else {
            k->c = 0;
            if (k->e < 24) {
                k->e++;
            } else if (k->d < 4) {
                k->d++;
            } else {
                k->c = k->a;
                k->d = 0;
            }
        }
    } else {
        if ((k->o ^ k->a) & 0xF0) {
            k->e = 0;
            k->d = 0;
            k->c = k->a;
        } else {
            k->c = 0;
            if (k->e < 24) {
                k->e++;
            } else if (k->d < 4) {
                k->d++;
            } else {
                k->c = k->a;
                k->d = 0;
            }
        }
        k->c &= 0xF0;
    }
    return ok;
}

/* 0x1A28B0 */
u16 func_001A28B0(u8 pl, u16 pad) {
    u16 bits;
    u16 trg;
    u16 i;
    u16 n;
    u8 f;
    bits = 0;
    if (pl >= 2) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        if (pad & D_003663F0[i]) {
            switch (D_009CB250[pl][i]) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
                bits |= D_003663D0[D_009CB250[pl][i]];
                break;
            case 0:
            case 12:
                break;
            }
        }
    }
    for (trg = func_001A3420(pl, 0, 0), i = 0; i < 8; i++) {
        if (trg & D_003663F0[i]) {
            switch (D_009CB250[pl][i]) {
            case 12:
                if (D_009E9478 & 0xFF000000) {
                    break;
                }
                if (D_009BD590) {
                    break;
                }
                if (D_009E9780 == 14) {
                    break;
                }
                if (D_009BD9D0 == 0xFF) {
                    break;
                }
                if (!(D_01D4D918 & 4)) {
                    break;
                }
                if (D_01D4D918 & 0x20100) {
                    break;
                }
                n = D_009BDB50[pl].e[D_009BDB50[pl].b3].x;
                f = 0;
                if (D_009BDB50[pl].bA == 1) {
                    f = 1;
                } else if ((D_009E9780 == 8) && (D_009CB240 == 1)) {
                    f = 1;
                }
                if ((D_009E9780 == 8) && (D_009E95C0 == 9)) {
                    if (pl == D_009E9730) {
                        D_009E8AF0[pl].b0 = 3;
                        D_009E8AF0[pl].h2 = 0;
                        D_009E8AF0[D_009E9730].w8 = (s32)D_009E8B10[pl];
                    }
                } else {
                    if (f) {
                        D_009E8AF0[pl].b0 = 3;
                        D_009E8AF0[pl].h2 = 0;
                        D_009E8AF0[pl].w4 = (s32)(D_009CB290[pl] + (n * 0x4B2));
                    }
                    pad = 0;
                }
                break;
            }
        }
    }
    if (pad & 0x10) {
        bits |= 1;
    }
    if (pad & 0x40) {
        bits |= 2;
    }
    if (pad & 0x80) {
        bits |= 4;
    }
    if (pad & 0x20) {
        bits |= 8;
    }
    D_009BE8C0[pl].w0 = 1;
    return bits;
}

/* 0x1A2F50 */
void func_001A2F50(P_1A2F50 *p) {
    s32 a;
    if (D_009BEA00[p->n][0] == 0) {
        return;
    }
    if (D_009CB258[p->n][0] && p->a) {
        if (p->h24-- > 0) {
            p->b5 = 0;
            p->bB = 1;
        } else {
            p->h24 = 0;
            p->b5 = 0;
            p->bB = 0;
        }
        if (p->h1C-- > 0) {
            a = (u16)p->h12;
            p->h12 -= p->h14;
            if (p->h12 < 0) {
                p->h12 = 0;
            }
            p->b6 = 1;
            p->bC = (u16)a;
        } else {
            p->h1C = 0;
            p->b6 = 1;
            p->bC = 0;
        }
    } else {
        if (p->w20 && p->h24-- > 0) {
            p->b5 = 0;
            p->bB = 1;
        } else {
            p->w20 = 0;
            p->h24 = 0;
            p->b5 = 0;
            p->bB = 0;
        }
        if (p->w18 && p->h1C-- > 0) {
            a = (u16)p->h12;
            p->h12 -= p->h14;
            if (p->h12 < 0) {
                p->h12 = 0;
            }
            p->b6 = 1;
            p->bC = (u16)a;
        } else {
            p->w18 = 0;
            p->h1C = 0;
            p->b6 = 1;
            p->bC = 0;
        }
    }
    func_0011DA08(p->n, 0, &p->bB);
}
