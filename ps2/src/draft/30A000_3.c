/* 0x30A000-0x30AFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[0x20];
    u32 mask;
    union {
        u32 w;
        struct {
            u32 n : 24;
            u32 h : 8;
        } b;
    } u;
} O_30A510;
typedef struct N_30A620 {
    s32 a;
    struct N_30A620 *sib;
    struct N_30A620 *kid;
    s32 c;
    O_30A510 *o;
} N_30A620;
typedef struct {
    u8 b0;
    s8 p0[0xF];
    s8 p[0x14];
    s32 f;
    s8 q0[8];
    s8 m30[0x90];
    f32 rx[3];
    s8 q1[0x14];
    s8 vE0[0x10];
    f32 r[3];
    s8 q2[4];
    s8 v100[0x10];
    u32 k110;
    s32 k114;
    s32 k118;
    u32 n;
    s32 k120;
    s32 k124;
    s32 k128;
    s8 q3[0x14];
    s32 k140[3];
    s8 q4[4];
    s32 k150;
    s8 q5[4];
    s32 k158;
    s8 q6[0x20];
    s32 k17C;
    s32 k180;
    s32 k184;
} M_307C60;
typedef struct N_30ADB0 {
    struct N_30ADB0 *prev;
    struct N_30ADB0 *next;
    struct N_30ADB0 *child;
    struct N_30ADB0 *up;
    M_307C60 *m;
    s8 q[0xC];
    s8 mx[0x40];
    s8 m60[0x50];
    s32 kB0;
    s32 kB4;
    s32 kB8;
    s32 kBC;
} N_30ADB0;

extern N_30A620 *D_01D33DC0[];
extern N_30A620 *D_01D34520[];
extern s32 D_01D320C0;
extern s32 D_01D33BA8;
extern s32 D_01D33BB0;
extern s32 D_01D33BC0[];
extern s8 D_01D31F40[];

extern void func_00103418(void *, void *, void *);
extern void func_00103A48(void *, void *, void *);
extern void func_00103B18(void *, void *);
extern void func_00103CC0(void *);
extern void func_00103D90(void *, void *, f32);
extern void func_00103E80(void *, void *, f32);
extern void func_00103F78(void *, void *, f32);
extern void func_00309740(void *, void *);
extern void func_0030A510(s32, N_30A620 *, u32);
extern void func_0030A620(s32, N_30A620 *, u32);
extern void func_0030ADB0(s32, N_30ADB0 *);

/* 0x30A620 */
void func_0030A620(s32 a, N_30A620 *n, u32 mask) {
    O_30A510 *o = n->o;
    s32 f;
    s32 k;
    if (mask & o->mask) {
        f = o->u.w;
        if (f & 0x3000000) {
            k = f & 0xFFFFFF;
            D_01D34520[k] = n;
            D_01D33BC0[k] = D_01D320C0;
            D_01D33BB0++;
        } else {
            k = f & 0xFFFFFF;
            D_01D33DC0[k] = n;
            D_01D33BA8++;
        }
    }
    if (n->kid) {
        func_0030A510(a, n->kid, mask);
    }
    if (n->sib) {
        func_0030A620(a, n->sib, mask);
    }
}

/* 0x30ADB0 */
void func_0030ADB0(s32 a, N_30ADB0 *o) {
    s8 rr[0x40];
    s8 mm[0x40];
    M_307C60 *m = o->m;
    s32 i;
    func_00103CC0(D_01D31F40);
    func_00103CC0(mm);
    func_00103A48(mm, mm, m->v100);
    func_00309740(mm, m->vE0);
    func_00103CC0(rr);
    for (i = 0; i < 3; i++) {
        if (m->rx[i] > 3.141421318054199f) {
            m->r[i] = m->r[i] - 6.282842636108398f * (f32)(s32)((3.141421318054199f + m->rx[i]) / 6.282842636108398f);
        } else if (m->rx[i] < -3.141421318054199f) {
            m->r[i] += 6.282842636108398f * -(s32)((m->rx[i] - 3.141421318054199f) / 6.282842636108398f);
        }
    }
    func_00103E80(rr, rr, m->r[0]);
    func_00103F78(rr, rr, m->r[1]);
    func_00103D90(rr, rr, m->r[2]);
    func_00103418(mm, mm, rr);
    func_00103418(D_01D31F40, D_01D31F40, mm);
    func_00103B18(o->m60, D_01D31F40);
    if (o->child) {
        func_0030ADB0(a, o->child);
    }
    if (o->next) {
        func_0030ADB0(a, o->next);
    }
}
