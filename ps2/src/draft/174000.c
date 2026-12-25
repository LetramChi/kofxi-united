/* 0x174000-0x174FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 b0;
    u8 b1;
    s8 p2[0x16];
    s8 k[2][3];
} ST_1745F0;

extern s32 D_009E9478;
extern u16 D_009BDAB0;
extern u8 D_009BDA58[];
extern u8 D_009BDAB8[];
extern u8 D_009BDAD8;
extern u8 D_009E9480;
extern u8 D_009E9780;

extern s32 func_001745F0(u8);
extern s32 func_001A3420(s32, s32, u16);
extern void func_0019F6F0(void *);
extern void func_0019F700(void *);
extern void sxCreditGetInfo(s32, void *);

/* 0x1745F0 */
s32 func_001745F0(u8 id) {
    ST_1745F0 st;
    s8 b[0x30];
    func_0019F6F0(&st);
    func_0019F700(b);
    if (st.b1 == 0) {
        sxCreditGetInfo(0, st.k[id]);
    } else {
        sxCreditGetInfo(id, st.k[id]);
    }
    if (((!(D_009BDAD8 & (1 << id))) && (!(D_009BDA58[id] & 3))) &&
        (((D_009BDAB8[id] == 0) || (D_009BDAB8[id] == 2)) || (D_009BDAB0 == 0x303))) {
        if (D_009E9780 == 14) {
            return func_001A3420(D_009E9480, 0, 8) != 0;
        }
        if (D_009E9478) {
            return 0;
        }
        if (func_001A3420(id, 0, 8)) {
            return 5;
        }
    }
    return 0;
}
