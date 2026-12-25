/* 0x308000-0x308FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[32];
    s8 b[32];
    s32 x;
    s32 y;
    s32 z;
} O_3088A0;
typedef struct N_3088A0 {
    s32 a;
    struct N_3088A0 *next;
    O_3088A0 *o;
} N_3088A0;
typedef struct {
    s32 p[4];
    s8 *o;
    s32 r;
    s8 q[0xA8];
} E_3088A0;

extern E_3088A0 D_01D37890[];
extern N_3088A0 *D_01D347A8;
extern s8 D_01D347A0[];

extern s32 func_00307A00(void *, s8 *, s32);
extern s32 func_003087C0(void *, s8 *);
extern s32 func_003087D0(s32);
extern void func_003088A0(void);

/* 0x3088A0 */
void func_003088A0(void) {
    N_3088A0 *n;
    E_3088A0 *e;
    for (n = D_01D347A8; n; n = n->next) {
        n->o->x = func_003087C0(D_01D347A0, n->o->a);
        n->o->y = func_003087C0(D_01D347A0, n->o->b);
        n->o->z = func_003087D0(n->o->x);
    }
    for (e = D_01D37890; e->o; e++) {
        e->r = func_00307A00(D_01D347A0, e->o, 0);
        if (func_00307A00(D_01D347A0, e->o, 1)) {
            *(s32 *)1 = 1;
        }
    }
}
