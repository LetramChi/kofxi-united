/* 0x198000-0x198FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 st;
    s8 name[32];
    s32 a;
    s32 *r;
    u8 x;
} W_1982C0;
typedef struct {
    s8 p[16];
    W_1982C0 *w;
} K_1982C0;

extern s8 D_003DE920[];

extern K_1982C0 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern s8 *strcpy(s8 *, s8 *);
extern void func_001982C0(s8 *, s32 *, s32);
extern void func_0032CDD0(void);
extern void syMemSet(void *, s32, s32);

/* 0x1982C0 */
void func_001982C0(s8 *name, s32 *r, s32 a) {
    K_1982C0 *k = func_00155B50(func_0032CDD0, D_003DE920, 0x3F, 0x4C, 0);
    W_1982C0 *w;
    if (k == 0) {
        *r = -3;
        return;
    }
    w = k->w;
    w->st = 0;
    w->x = 0;
    syMemSet(w->name, 0, 32);
    strcpy(w->name, name);
    w->a = a;
    if (r) {
        w->r = r;
        *r = -2;
    } else {
        w->r = 0;
    }
}
