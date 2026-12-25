/* 0x34F000-0x34FFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 n[0x40];
    u8 a;
    u8 b;
    u8 c;
    u8 d;
    u8 e;
    s32 id;
} Z_34F3D0;
typedef struct {
    s32 id;
    s8 n[0x2C];
    s32 v;
    s8 s[0x5C];
    s32 w;
    s8 t[0x40];
    s32 pad;
} I_34F3D0;
typedef struct {
    s32 pg;
    s32 n;
    I_34F3D0 it[1];
} J_34F3D0;

extern J_34F3D0 D_01DEDDC0;
extern Z_34F3D0 *D_003D4088;
extern s32 D_003D40B0;
extern s32 D_01DE4368;
extern s32 D_01DE4370;

extern u8 func_0034A4E0(void *);
extern void func_0020D6C0(void *, void *);
extern void func_00343080(void);
extern void func_0034F360(void);
extern void func_0034F3D0(void);
extern void func_0034F560(void);
extern void func_0034F5E0(void);
extern void task_set_next(void (*)(void));

/* 0x34F3D0 */
void func_0034F3D0(void) {
    s32 i;
    J_34F3D0 *j = (J_34F3D0 *)(s32)&D_01DEDDC0;
    u32 w;
    s32 v;
    func_00343080();
    D_01DE4368 = j->pg / 20;
    if (j->n) {
        for (i = 0; i < j->n; i++) {
            func_0020D6C0(&D_003D4088[i], j->it[i].n);
            v = j->it[i].v;
            w = j->it[i].w;
            D_003D4088[i].a = v;
            D_003D4088[i].d = w >> 16;
            D_003D4088[i].e = w;
            D_003D4088[i].id = j->it[i].id;
            D_003D4088[i].c = func_0034A4E0(&D_003D4088[i]);
            if (D_003D40B0 == D_003D4088[i].id) {
                task_set_next(func_0034F560);
                return;
            }
        }
    }
    if (D_01DE4370 == D_01DE4368) {
        task_set_next(func_0034F5E0);
    } else {
        D_01DE4370++;
        task_set_next(func_0034F360);
    }
}
