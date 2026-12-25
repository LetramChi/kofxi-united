/* 0x205000-0x205FFF, part 8: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 cur;
    s32 p;
    s32 st;
    s32 all;
    s32 p2;
    s32 x;
    s32 y;
    s32 two;
    s32 h20;
    s8 q[0x4D5];
    u8 f9;
    u8 fa;
    u8 fb;
    u8 fc;
    u8 fd;
    u8 fe;
    u8 ff;
    u8 g[2];
    u8 n2;
    u8 g3[0x21];
    u8 t[1];
} S_205EA0;

extern S_205EA0 *D_01C09BF8;
extern u16 *D_01C09BF0;
extern u16 D_009BF240[][512];
extern u8 D_003998A0[];

extern void func_00205210(void);
extern void func_00205390(s32, s32);
extern void func_00205EA0(u8, u8);

static inline s32 other_205EA0(void) {
    return D_01C09BF8->h20 != D_01C09BF8->fa || D_003998A0[D_01C09BF8->cur] != D_01C09BF8->f9;
}

/* 0x205EA0 */
void func_00205EA0(u8 col, u8 row) {
    s32 r;
    s32 c;
    s32 st;
    s8 flag;
    if (D_01C09BF8->all) {
        col = 0;
    }
    if (D_01C09BF8->st && (D_01C09BF8->two == 0)) {
        st = row;
        flag = (other_205EA0() || D_01C09BF8->ff) != 0;
        for (r = D_01C09BF8->fb; (r < (D_01C09BF8->fd + 1)) && (col < 15); col++, r++) {
            for (row = st, c = D_01C09BF8->fc; (c < (D_01C09BF8->fe + 1)) && (row < D_01C09BF8->n2); row++, c++) {
                if ((((flag || (col < D_01C09BF8->fb)) || (col > D_01C09BF8->fd)) || (row < D_01C09BF8->fc)) ||
                    (row > D_01C09BF8->fe)) {
                    D_009BF240[D_003998A0[D_01C09BF8->cur]][(((D_01C09BF8->h20 * 256) +
                                                              (D_01C09BF8->t[row + (D_003998A0[D_01C09BF8->cur] * 16)] *
                                                               16)) +
                                                             col) +
                                                            1] =
                        (D_01C09BF8->ff)
                            ? (D_01C09BF0[((((D_01C09BF8->f9 * 0xC00) + (c * 256)) +
                                            (D_01C09BF8->t[D_01C09BF8->fa + (D_01C09BF8->f9 * 16)] * 16)) +
                                           r) +
                                          1])
                            : (D_009BF240[D_01C09BF8->f9][(r + ((D_01C09BF8->fa * 256) +
                                                                (D_01C09BF8->t[c + (D_01C09BF8->f9 * 16)] * 16))) +
                                                          1]);
                    func_00205390(c, r);
                }
            }
        }
    }
    func_00205210();
}
