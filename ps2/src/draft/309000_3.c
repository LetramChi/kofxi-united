/* 0x309000-0x309FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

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
    s32 k110;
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
} M_309EC0;
typedef struct N_309EC0 {
    struct N_309EC0 *prev;
    struct N_309EC0 *next;
    struct N_309EC0 *child;
    struct N_309EC0 *up;
    M_309EC0 *m;
    s8 q[0xC];
    s8 mx[0x40];
    s8 m60[0x50];
    s32 kB0;
    s32 kB4;
    s32 kB8;
    s32 kBC;
} N_309EC0;

extern s32 D_009BE688;
extern s32 D_01D21E10;
extern s32 D_01D21E18;
extern s32 D_01D21E30;
extern s8 D_01D21E50[];
extern s8 D_01D31EC0[];
extern s8 D_01D31F00[];
extern void *D_01D320C0;

extern s32 func_00309A20(void *);
extern void func_00102810(s32, s32);
extern void func_00103418(void *, void *, void *);
extern void func_0010CEE0(s32);
extern void func_00309770(s32);
extern void func_00309CA0(void *, void *, s32, s32);
extern void func_00309DC0(s32, void *, s32, s32);
extern void func_00309E80(s32, s32);
extern void func_00309EC0(N_309EC0 *);

/* 0x309EC0 */
void func_00309EC0(N_309EC0 *o) {
    M_309EC0 *m = o->m;
    s32 k;
    s32 mx;
    s32 b8;
    u32 n;
    u32 i, s1, r;
    if (m->n == 0) {
        return;
    }
    func_00103418(D_01D31F00, D_01D320C0, o->mx);
    if (o->m->f & 0x4000000) {
        func_00103418(D_01D31F00, D_01D31F00, D_01D31EC0);
    }
    if (m->k118 == 0 && func_00309A20(m->m30)) {
        return;
    }
    D_01D21E18 = D_01D21E18 + m->n;
    k = m->k118;
    if (k == 0) {
        k = m->k114;
    }
    s1 = m->k120;
    func_00309CA0(D_01D21E50, D_01D31F00, k, m->k110);
    func_00309770(m->k17C);
    mx = m->k180;
    if (mx) {
        b8 = o->kB8;
        n = m->n / 50;
        if (m->n % 50) {
            n++;
        }
        for (i = 0; i < n - 1; i++) {
            if (m->k118 || !func_00309A20((void *)mx)) {
                func_00309DC0(b8, D_01D21E50, s1, 50);
                D_01D21E30 += 50;
            } else {
                func_00309E80(b8, 50);
            }
            mx += 0x80;
            s1 += 0x12C;
            b8 += 0x1C20;
        }
        if (m->k118 || !func_00309A20((void *)mx)) {
            r = m->n % 50;
            if (r == 0) {
                r = 50;
            }
            func_00309DC0(b8, D_01D21E50, s1, r);
            D_01D21E30 += r;
        } else {
            r = m->n % 50;
            if (r == 0) {
                r = 50;
            }
            func_00309E80(b8, r);
        }
    } else {
        func_00309DC0(o->kB8, D_01D21E50, m->k120, m->n);
        D_01D21E30 = D_01D21E30 + m->n;
    }
    func_0010CEE0(0);
    func_00102810(D_009BE688, o->kB4);
    D_01D21E10++;
}
