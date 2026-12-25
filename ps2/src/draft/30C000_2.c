/* 0x30C000-0x30CFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[0x20];
    s32 n;
    s32 cnt;
    u32 step;
    u8 f[1];
} H_30C2A0;
typedef struct P_30C2A0 {
    s32 a;
    struct P_30C2A0 *next;
    H_30C2A0 *h;
    u32 cur;
    u32 t;
} P_30C2A0;
typedef struct {
    s8 a[16];
    P_30C2A0 *p;
} G_30C2A0;
typedef struct {
    s32 kind;
    s32 b;
    s32 src;
    s32 n;
    s8 d[16];
} O_30C5B0;

extern s8 D_01D32DA0[][0x60];
extern void *D_01D339A0[];

extern void func_001014C8(void *, s16, s32, s32, s32, s32, s32, s32);
extern void func_0030C110(s32, s32);
extern void func_0030C2A0(G_30C2A0 *);
extern void func_0030C350(void *, s32);
extern void func_0030C3F0(void *, s32);
extern void func_0030C490(void *, s32);
extern void func_0030C520(void *, s32);
extern void func_0030C5B0(O_30C5B0 *);

/* 0x30C2A0 */
void func_0030C2A0(G_30C2A0 *g) {
    P_30C2A0 *p;
    u32 i;
    for (p = g->p; p; p = p->next) {
        i = p->t / p->h->step;
        if (i != p->cur) {
            func_0030C110(p->h->n, p->h->f[i]);
            p->cur = i;
        }
        p->t++;
        if (p->t >= p->h->cnt * p->h->step) {
            p->t = 0;
        }
    }
}

/* 0x30C5B0 */
void func_0030C5B0(O_30C5B0 *o) {
    u32 n;
    switch (o->kind) {
    case 1:
        func_0030C350(o->d, o->src);
        break;
    case 2:
        func_0030C3F0(o->d, o->src);
        break;
    case 3:
        func_0030C520(o->d, o->src);
        break;
    case 4:
        func_0030C490(o->d, o->src);
        break;
    }
    n = o->n;
    D_01D339A0[n] = o->d;
    if (n < 7) {
        func_001014C8(D_01D32DA0[n], ((n << 16) / 4) / 64 + 0x3480, 4, 0x13, 0, 0, 0x100, 0x100);
    } else {
        func_001014C8(D_01D32DA0[n], 0x3B80, 4, 0x13, 0, 0, 0x100, 0x100);
    }
}
