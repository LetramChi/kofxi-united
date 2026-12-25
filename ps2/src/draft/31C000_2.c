/* 0x31C000-0x31CFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    void *k0;
    s32 k4;
    s32 k8;
    s8 q[0x104];
    u32 z;
    void (*fn)(void);
} S_31C880;

extern S_31C880 D_01DA4DF0[];
extern s32 D_01DA29E0;

extern void func_0031C880(void *, s32, s32, f32);
extern void func_0031C9D0(void);
extern void func_0031CFA0(void);

/* 0x31C880 */
void func_0031C880(void *p, s32 n, s32 k8, f32 z) {
    S_31C880 *e;
    u32 q;
    if (n > 0) {
        if (D_01DA29E0 >= 400) {
            *(s32 *)1 = 1;
        }
        e = &D_01DA4DF0[D_01DA29E0++];
        q = (u32)(1000.0f * z);
        e->z = q + 0x80000000;
        e->k0 = p;
        e->k4 = n;
        e->k8 = k8;
        e->fn = func_0031C9D0;
        if (D_01DA29E0 >= 400) {
            *(s32 *)1 = 1;
        }
        e = &D_01DA4DF0[D_01DA29E0++];
        e->z = q + 0x7FFFFFFF;
        e->k0 = p;
        e->k4 = n;
        e->k8 = k8;
        e->fn = func_0031CFA0;
    }
}
