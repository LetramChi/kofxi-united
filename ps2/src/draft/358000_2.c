/* 0x358000-0x358FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x10];
    s32 *w;
} K_358140;

extern s8 D_00405640[];
extern s8 D_00405658[];
extern u8 D_009BA220;
extern void *D_01D11DB8;

extern K_358140 *func_00155B50(void (*)(K_358140 *), s8 *, s32, s32, s32);
extern s32 sprintf(s8 *, s8 *, ...);
extern void *syMalloc(s32);
extern void func_00155A10(void);
extern void func_00155DA0(void (*)(K_358140 *), void *);
extern void func_001A3DB0(s8 *, void *);
extern void func_00358140(void *);
extern void func_003582D0(K_358140 *);
extern void func_00358350(K_358140 *);

/* 0x358140 */
void func_00358140(void *a) {
    s8 b[0x40];
    K_358140 *t;
    func_00155A10();
    D_01D11DB8 = syMalloc(0x140000);
    sprintf(b, D_00405640, 0x10);
    func_001A3DB0(b, D_01D11DB8);
    t = func_00155B50(func_00358350, D_00405658, 2, 4, 0);
    *t->w = 0;
    D_009BA220 = 0;
    func_00155DA0(func_003582D0, a);
}
