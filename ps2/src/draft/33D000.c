/* 0x33D000-0x33DFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 b0;
    u8 b1;
    u16 len;
    u16 text[600];
} PAGE_33D070;
typedef struct {
    s8 p0[3];
    u8 b3;
    s8 p4[0x74];
    void *t104[3];
    s8 p84[0x1C4];
} TT_33D070;

extern PAGE_33D070 D_009E8B10[];
extern TT_33D070 teams[];
extern s32 D_003D3700[][8];
extern s32 D_01DDE8B0;
extern s32 D_01DDE8C0;
extern s32 D_01DDE8C8;
extern struct {
    s32 x;
    s32 y;
} D_01DDE860;
extern u16 D_003D3760[][8];
extern u16 D_01DDE898;
extern u16 D_01DDE8A0;
extern u16 save_unlock_mask;
#ifdef KOFXI_PORT
extern u16 port_unlocked(void);           /* with what the player's options open; the save keeps its own */
#else
#define port_unlocked() save_unlock_mask
#endif
extern u8 D_009CB270;
extern u8 D_009E9730;
extern u8 D_01DDE818;
extern u8 D_01DDE830[];
extern u8 D_01DDE888;

extern s32 func_001A3420(u8, s32, s32);
extern s32 func_00336A10(s32, s8);
extern s32 func_0033DE90(void);
extern s32 rand(void);
extern s8 func_003365E0(s8, s32, s8);
extern s8 func_003366D0(s8, s32, s8);
extern void func_001271D0(void *, void *, s32);
extern void func_0014E3F0(s32, s32);
extern void func_0033C460(u16);
extern void func_0033D070(void);
extern void func_0033DDA0(void);

/* 0x33D070 */
void func_0033D070(void) {
    PAGE_33D070 *t = &D_009E8B10[D_009E9730];
    u16 key = func_001A3420(D_009E9730, 6, 0);
    u16 n;
    s8 y;
    D_01DDE8A0 = t->text[D_01DDE8C8];
    if (teams[D_009E9730].t104[teams[D_009E9730].b3] == 0) {
        return;
    }
    D_01DDE860.x = func_003366D0(D_01DDE860.x, 8, D_009E9730 + 1);
    y = func_003365E0(D_01DDE860.y, 3, D_009E9730 + 1);
    D_01DDE860.y = y;
    if ((key & 0x20) && D_01DDE860.x == 7 && y != 0) {
        D_01DDE860.x = 0;
    } else if ((key & 0x80) && D_01DDE860.x == 6 && D_01DDE860.y != 0) {
        D_01DDE860.x = 5;
    }
    if (func_00336A10(0x2000, D_009E9730 + 1)) {
        switch (D_003D3700[D_01DDE860.y][D_01DDE860.x]) {
        case 0:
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
        case 12:
        case 13:
        case 14:
            if (D_01DDE8B0 == 0) {
                func_0014E3F0(0x126, 0);
                if (t->len <= 598) {
                    t->len++;
                }
                n = t->len - D_01DDE8C8;
                if (n) {
                    func_001271D0(&D_009E8B10[D_009E9730].text[D_01DDE8C8 + 1],
                                  &D_009E8B10[D_009E9730].text[D_01DDE8C8], n * 2);
                }
                t->text[D_01DDE8C8] = D_003D3760[D_01DDE860.y][D_01DDE860.x];
                if (D_01DDE8C8 <= 598) {
                    D_01DDE8C8++;
                    if (D_01DDE8C8 <= 598 && D_01DDE8C8 == t->len) {
                        t->text[D_01DDE8C8] = 0;
                    }
                }
            } else if (t->len <= 599) {
                func_0014E3F0(0x126, 0);
                t->text[D_01DDE8C8] = D_003D3760[D_01DDE860.y][D_01DDE860.x];
                if (t->len <= 598) {
                    if (D_01DDE8C8 == t->len) {
                        t->len++;
                        t->text[t->len] = 0;
                    }
                    D_01DDE8C8++;
                }
            }
            break;
        case 15:
        case 16:
            break;
        case 17:
            D_01DDE8B0 ^= 1;
            break;
        case 18:
            if (D_01DDE8C8 > 0) {
                D_01DDE8C8--;
                func_0014E3F0(0x125, 0);
            }
            break;
        case 19:
            if (t->len > D_01DDE8C8) {
                D_01DDE8C8++;
                func_0014E3F0(0x125, 0);
            }
            break;
        case 20:
            func_0014E3F0(0x126, 0);
            if (D_01DDE8B0 == 0) {
                D_01DDE898 = 0;
                D_01DDE8A0 = 0;
                func_0033C460(0);
            } else {
                D_01DDE898 = D_01DDE8A0;
                func_0033C460(D_01DDE8A0);
            }
            D_01DDE8C0 = 0;
            D_01DDE888 = 1;
            D_01DDE818 = 4;
            break;
        case 21:
            D_01DDE818 = 1;
            func_0014E3F0(0x126, 0);
            break;
        }
    } else if (key & 0x2000) {
        switch (D_003D3700[D_01DDE860.y][D_01DDE860.x]) {
        case 16:
            if (t->len > 0 && D_01DDE8C8 > 0) {
                func_0014E3F0(0x126, 0);
                if (t->len >= D_01DDE8C8) {
                    n = t->len - D_01DDE8C8 + 1;
                    func_001271D0(&D_009E8B10[D_009E9730].text[D_01DDE8C8 - 1],
                                  &D_009E8B10[D_009E9730].text[D_01DDE8C8], n * 2);
                }
                t->len--;
                D_01DDE8C8--;
            }
            break;
        case 15:
            if (t->len > 0) {
                func_0014E3F0(0x126, 0);
                t->len--;
                if (t->len >= D_01DDE8C8) {
                    n = t->len - D_01DDE8C8 + 1;
                    func_001271D0(&D_009E8B10[D_009E9730].text[D_01DDE8C8],
                                  &D_009E8B10[D_009E9730].text[D_01DDE8C8 + 1], n * 2);
                }
            } else {
                t->text[0] = 0;
            }
            if (D_01DDE8C8 > t->len) {
                D_01DDE8C8--;
            }
            break;
        }
    } else if (key & 0x200) {
        if (t->len > D_01DDE8C8) {
            D_01DDE8C8++;
            func_0014E3F0(0x125, 0);
        }
    } else if (key & 0x100) {
        if (D_01DDE8C8 > 0) {
            D_01DDE8C8--;
            func_0014E3F0(0x125, 0);
        }
    } else if (key & 0x800) {
        if (t->len > D_01DDE8C8) {
            func_0014E3F0(0x125, 0);
            D_01DDE8C8 += 15;
            if (D_01DDE8C8 > t->len) {
                D_01DDE8C8 = t->len;
            }
        }
    } else if (key & 0x400) {
        if (D_01DDE8C8 > 0) {
            func_0014E3F0(0x125, 0);
            D_01DDE8C8 -= 15;
            if (D_01DDE8C8 < 0) {
                D_01DDE8C8 = 0;
            }
        }
    } else if (key & 0x4000) {
        if (t->len > 0) {
            func_0014E3F0(0x126, 0);
            t->len--;
            if (t->len >= D_01DDE8C8) {
                n = t->len - D_01DDE8C8 + 1;
                func_001271D0(&D_009E8B10[D_009E9730].text[D_01DDE8C8], &D_009E8B10[D_009E9730].text[D_01DDE8C8 + 1],
                              n * 2);
            }
        } else {
            t->text[0] = 0;
        }
        if (D_01DDE8C8 > t->len) {
            D_01DDE8C8--;
        }
    } else if (func_00336A10(0x1000, D_009E9730 + 1)) {
        D_01DDE8B0 ^= 1;
    } else if (func_00336A10(0x8000, D_009E9730 + 1)) {
        func_0014E3F0(0x126, 0);
        if (D_01DDE8B0 == 0) {
            D_01DDE898 = 0;
            D_01DDE8A0 = 0;
            func_0033C460(0);
        } else {
            D_01DDE898 = D_01DDE8A0;
            func_0033C460(D_01DDE8A0);
        }
        D_01DDE8C0 = 0;
        D_01DDE888 = 1;
        D_01DDE818 = 4;
    } else if (func_00336A10(8, D_009E9730 + 1)) {
        D_01DDE818 = 1;
    }
}

/* 0x33DDA0 */
void func_0033DDA0(void) {
    s32 i;
    for (i = 0; i < 48; i++) {
        D_01DDE830[i] = 0;
        if (i >= 0x21 && i < 0x28 && !(port_unlocked() & 1 << (i - 0x21))) {
            D_01DDE830[i] = 0xFF;
        }
        if (i >= 0x29 && i < 0x30 && !(port_unlocked() & 1 << (i - 0x22))) {
            D_01DDE830[i] = 0xFF;
        }
    }
    if (D_009CB270 == 1) {
        D_01DDE830[0x29] = 0xFF;
        D_01DDE830[0x2A] = 0xFF;
        D_01DDE830[0x2B] = 0xFF;
        D_01DDE830[0x2C] = 0xFF;
        D_01DDE830[0x2D] = 0xFF;
        D_01DDE830[0x2E] = 0xFF;
        D_01DDE830[0x2F] = 0xFF;
    }
    D_01DDE830[0x28] = 0xFF;
}

/* 0x33DE90 */
s32 func_0033DE90(void) {
    s32 n;
    do {
        n = rand() % 48;
    } while (D_01DDE830[n] == 0xFF);
    D_01DDE830[n] = 0xFF;
    if (n == 0x1E || n == 0x2F) {
        D_01DDE830[0x1E] = 0xFF;
        D_01DDE830[0x2F] = 0xFF;
    }
    return n;
}
