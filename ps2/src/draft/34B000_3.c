/* 0x34B000-0x34BFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[12];
    s8 n[0x40];
    s32 v;
} J_34B300;
typedef struct {
    s8 a[0x20];
    s8 n[0x20];
    s32 id;
    s32 v;
    s32 g;
    s32 h;
    s32 me;
    s32 sum;
    s8 t1[0x20];
    s8 t2[0x20];
    s8 t3[0x20];
    s8 t4[0x20];
    s8 t5[0x20];
    s8 t6[0x20];
} Z_34BDE0;
typedef struct {
    s32 id;
    s8 a[0x20];
    s8 n[0x20];
    s8 r[1];
} Y_34BC30;

extern J_34B300 D_01DEDDC0;
extern Z_34BDE0 *D_003D4070;
extern s16 D_01DFBE90;
extern s32 D_003D4520;
extern s32 D_01DE4378;
extern s8 D_003D4420[];
extern s8 D_009E9550[];

extern s32 func_0034BAA0(s8 **);
extern s32 strcmp(s8 *, s8 *);
extern s8 *strcpy(s8 *, s8 *);
extern u16 func_001A3420(s32, s32, s32);
extern u8 func_00342AF0(u8, u8, u16);
extern void *memcpy(void *, void *, u32);
extern void func_0014E3F0(s32, s32);
extern void func_0020D6C0(s8 *, s8 *);
extern void func_0020D790(s32, s8 *, s8 *);
extern void func_0020D850(s8 *, s32);
extern void func_00343580(void (*)(void));
extern void func_003487C0(void);
extern void func_0034B300(void);
extern void func_0034B420(void);
extern void func_0034BB50(s8 *, s8 **);
extern void func_0034BDE0(s32, Y_34BC30 *);
extern void func_0034C240(void);
extern void func_0034C870(void);
extern void func_0034CB30(void);
extern void func_0034E010(void);
extern void task_set_next(void (*)(void));

/* 0x34B300 */
void func_0034B300(void) {
    J_34B300 *j = (J_34B300 *)(s32)&D_01DEDDC0;
    strcpy(D_003D4420, j->n);
    D_003D4520 = j->v;
    task_set_next(func_0034E010);
}

/* 0x34B420 */
void func_0034B420(void) {
    u16 k = func_001A3420(3, 2, 0);
    D_01DFBE90 = D_01DE4378 = func_00342AF0(4, D_01DE4378, k);
    if (k & 0x2000) {
        func_0014E3F0(0x126, 0);
        switch (D_01DE4378) {
        case 0:
        case 1:
            func_00343580(func_0034C240);
            break;
        case 2:
            func_00343580(func_0034C870);
            break;
        case 3:
            func_00343580(func_0034CB30);
            break;
        }
    }
    if (k & 0x4000) {
        func_0014E3F0(0x13E, 0);
        func_00343580(func_003487C0);
    }
}

/* 0x34BDE0 */
void func_0034BDE0(s32 k, Y_34BC30 *y) {
    s8 *p;
    memcpy(D_003D4070[k].a, y->a, 0x20);
    memcpy(D_003D4070[k].n, y->n, 0x20);
    if (strcmp(D_003D4070[k].n, D_009E9550) == 0) {
        D_003D4070[k].me = 1;
    } else {
        D_003D4070[k].me = 0;
    }
    D_003D4070[k].id = y->id;
    p = y->r;
    func_0034BB50(D_003D4070[k].t6, &p);
    p++;
    D_003D4070[k].g = func_0034BAA0(&p);
    p++;
    D_003D4070[k].h = func_0034BAA0(&p);
    func_0020D850(D_003D4070[k].t2, D_003D4070[k].id);
    func_0020D6C0(D_003D4070[k].t1, D_003D4070[k].n);
    func_0020D850(D_003D4070[k].t4, D_003D4070[k].g);
    func_0020D850(D_003D4070[k].t5, D_003D4070[k].h);
    func_0020D790(3, D_003D4070[k].t3, D_003D4070[k].t6);
}
