/* 0x30B000-0x30BFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    f32 v[4];
} F_30AB40;
typedef struct {
    s8 a[0x158];
    s32 k;
} O_30BF50;
typedef struct {
    s8 a[16];
    O_30BF50 *o;
    s8 b[0xA4];
    s8 *d;
} N_30BF50;
typedef struct {
    s8 a[0x20];
    N_30BF50 *n;
    s32 cnt;
    u32 step;
    F_30AB40 (*f)[6];
} H_30BF50;
typedef struct P_30BF50 {
    s32 a;
    struct P_30BF50 *next;
    H_30BF50 *h;
    u32 cur;
    u32 t;
} P_30BF50;

extern s32 func_0010CEE0(s32);
extern s32 func_0030BB20();
extern s32 func_0030BC40(s32 *, s32);
extern s32 func_0030BDD0(s32 *, s32);
extern void func_00103AC8(void *, F_30AB40 *);
extern void func_0030BF00(s32 *);
extern void func_0030BF50(P_30BF50 *, s32);

/* 0x30BF00 */
void func_0030BF00(s32 *arg0) {
    func_0030BB20();
    func_0030BC40(arg0, *arg0);
    func_0010CEE0(0);
    func_0030BDD0(arg0, *arg0);
}

/* 0x30BF50 */
void func_0030BF50(P_30BF50 *p, s32 i) {
    H_30BF50 *h = p->h;
    N_30BF50 *n = h->n;
    F_30AB40 *s = (F_30AB40 *)(((u32)h->f) + (i * 0x60));
    s8 *d = n->d;
    if (h->n->o->k) {
        func_00103AC8(d, s++);
        func_00103AC8(d + 0x30, s++);
        func_00103AC8(d + 0x60, s++);
        func_00103AC8(d + 0x90, s++);
        func_00103AC8(d + 0xC0, s++);
        func_00103AC8(d + 0xF0, s++);
    } else {
        func_00103AC8(d, s++);
        func_00103AC8(d + 0x20, s++);
        func_00103AC8(d + 0x40, s++);
        func_00103AC8(d + 0x60, s++);
        func_00103AC8(d + 0x80, s++);
        func_00103AC8(d + 0xA0, s++);
    }
}
