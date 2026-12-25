/* 0x30A000-0x30AFFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x24];
    s32 f;
    s8 q[0x130];
    s32 z;
} M_30A910;
typedef struct {
    s8 p[16];
    M_30A910 *m;
} O_30A910;

extern O_30A910 *D_01D33DC0[];
extern s32 D_01D11DE0;
extern s32 D_01D11DE4;
extern s32 D_01D11DE8;
extern s32 D_01D33BA8;
extern s32 D_01D34738;
extern s32 D_01D34740;
extern s32 D_01D34748;
extern s8 *D_01D320C0;
extern s8 D_01D32000[];
extern s8 D_01D32040[];
extern s8 D_01D32080[];

extern void func_00309EC0(O_30A910 *);
extern void func_0030A190(O_30A910 *);
extern void func_0030A2B0(O_30A910 *);
extern void func_0030A3F0(O_30A910 *);
extern void func_0030A620(s32, s8 *, s32);
extern void func_0030A730(void);
extern void func_0030A780(void);
extern void func_0030A7E0(void);
extern void func_0030A910(void);
extern void func_0030AA00(s8 **);

/* 0x30A910 */
void func_0030A910(void) {
    O_30A910 **p = D_01D33DC0;
    while (D_01D33BA8--) {
        while (!*p) {
            p++;
        }
        if ((*p)->m->f & 0x8000000) {
            if ((*p)->m->z) {
                func_0030A190(*p);
            } else {
                func_0030A3F0(*p);
            }
        } else {
            if ((*p)->m->z) {
                func_00309EC0(*p);
            } else {
                func_0030A2B0(*p);
            }
        }
        p++;
    }
}

/* 0x30AA00 */
void func_0030AA00(s8 **arg0) {
    func_0030A730();
    if ((D_01D34738 != -1) && (D_01D11DE0 == 0)) {
        D_01D320C0 = D_01D32000;
        func_0030A780();
        func_0030A620((s32)arg0, *arg0, 1 << D_01D34738);
        func_0030A910();
    }
    if ((D_01D34740 != -1) && (D_01D11DE4 == 0)) {
        D_01D320C0 = D_01D32040;
        func_0030A780();
        func_0030A620((s32)arg0, *arg0, 1 << D_01D34740);
        func_0030A910();
    }
    if ((D_01D34748 != -1) && (D_01D11DE8 == 0)) {
        D_01D320C0 = D_01D32080;
        func_0030A780();
        func_0030A620((s32)arg0, *arg0, 1 << D_01D34748);
        func_0030A910();
    }
    func_0030A7E0();
}
