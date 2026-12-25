/* 0x330000-0x330FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a;
    s8 st;
} W_330220;
typedef struct {
    s8 p[0x10];
    W_330220 *w;
} K_330220;

extern s32 D_01DDE7C0;
extern s32 D_01DDE7C8;
extern s32 D_01DDE7D0;
extern s32 D_01DDE7E0;
extern s32 D_01DDE7E8;
extern s8 D_00404650[];
extern s8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 game_mode;

extern s32 func_00330180(W_330220 *);
extern s8 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern void func_00155CA0(K_330220 *);
extern void func_003300B0(W_330220 *);
extern void func_00330220(K_330220 *);
extern void func_003302F0(void);
extern void func_00330330(void);
extern void func_00330350(void);

/* 0x330220 */
void func_00330220(K_330220 *t) {
    W_330220 *w = t->w;
    switch (w->st) {
    case 0:
        func_003300B0(w);
        break;
    case 1:
        if (game_mode == 7) {
            if (D_01DDE818 >= 9) {
                w->st++;
            }
        } else if (D_01DDE818 >= 3) {
            w->st++;
        }
        break;
    case 2:
        if (func_00330180(w)) {
            func_00155CA0(t);
        }
        break;
    }
}

/* 0x3302F0 */
void func_003302F0(void) {
    D_01DDE810 = 0;
    D_01DDE7D0 = 0;
    D_01DDE7C8 = 0;
    D_01DDE7C0 = 1;
    D_01DDE7E8 = 0;
    D_01DDE7E0 = 0;
}

/* 0x330330 */
void func_00330330(void) {
    func_00155B50(func_00330350, D_00404650, 0, 0, 0);
}
