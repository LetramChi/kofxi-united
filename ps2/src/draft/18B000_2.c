/* 0x18B000-0x18BFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 id;
    s8 a[9];
} X_18BAC0;
typedef struct {
    s8 a;
    u8 cur;
    s8 b[2];
    u8 first;
    u8 n;
    s8 c[0x147];
    u8 chr;
    s8 d[0x1F];
    s8 e[0xDB];
} T_18BAC0;

extern T_18BAC0 teams[];
extern X_18BAC0 D_003641E0[];
extern u8 D_0092F35A;

extern s32 func_0018A2F0(void);
extern u8 func_0018BA10(s32, X_18BAC0 *);
extern u8 func_0018BAC0(void);

/* 0x18BAC0 */
u8 func_0018BAC0(void) {
    s32 side = 0;
    s32 i;
    u8 me;
    u8 r;
    if ((u8)func_0018A2F0() & 2) {
        side = 1;
    }
    if (teams[side].n == 1) {
        return teams[side].first;
    }
    me = D_0092F35A == 0 ? *(&teams[side].chr + (teams[side].cur & 15) * 32) : teams[side].chr;
    for (i = 0; i < 14; i++) {
        r = func_0018BA10(side, &D_003641E0[i]);
        if (r == 0x1C && me != 7) {
            r = 0xFF;
        }
        if (r != 0xFF) {
            return r;
        }
    }
    return teams[side].first;
}
