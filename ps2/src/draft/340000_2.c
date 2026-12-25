/* 0x340000-0x340FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
    s8 p[3];
} R_330D40;

extern R_330D40 D_003D3830[];
extern s32 D_01DDEA64;
extern u32 D_01DDEA78;

extern s32 func_00341640(u32);
extern void func_00302AE0(R_330D40 *, s32, s32);
extern void func_00340680(s32, s32, s32);

/* 0x340680 */
void func_00340680(s32 x, s32 y, s32 n) {
    s32 xx;
    R_330D40 *r = D_003D3830;
    if (D_01DDEA78 == 0) {
        if (((D_01DDEA64 * 18) + n) < 40) {
            if (func_00341640(n)) {
                func_00302AE0(&r[((D_01DDEA64 * 18) + 0x2E) + n], x, y);
            } else {
                func_00302AE0(&r[12], x, y);
            }
        }
    } else if (D_01DDEA78 == 1) {
        if (((D_01DDEA64 * 18) + n) < 36) {
            func_00302AE0(&r[((D_01DDEA64 * 18) + 0x2E) + n], x, y);
        }
    } else {
        if (((D_01DDEA64 * 9) + n) < 34) {
            if (func_00341640(n)) {
                func_00302AE0(&r[n + 0x5C], x, y);
            } else {
                func_00302AE0(&r[91], x, y);
            }
            xx = x + 0x40;
            xx -= D_003D3830[((D_01DDEA64 * 9) + 0x66) + n].w / 2;
            func_00302AE0(&r[((D_01DDEA64 * 9) + 0x66) + n], xx, y + 0x38);
        }
    }
}
