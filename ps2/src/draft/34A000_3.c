/* 0x34A000-0x34AFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x20];
    u8 on;
    u8 q;
} E_34A590;
typedef struct {
    u8 on;
    u8 f;
    u16 name[16];
} R_34A2A0;
typedef struct {
    s8 name[0x94];
} IT_34AA00;
typedef struct {
    s32 n;
    s8 p[0x28];
    IT_34AA00 it[5];
    s8 q[0x20];
} H_34AA00;
typedef struct {
    s32 k;
    s32 n;
    s8 p[0xDC];
    H_34AA00 h[4];
} LS_34AA00;

extern E_34A590 D_009BECE0[];
extern E_34A590 D_009BEF90[];
extern LS_34AA00 D_01DEDDC0;
extern R_34A2A0 *D_003D4098;
extern s32 D_01DEDD90;
extern u16 D_01DFBE90;
extern u32 D_01DFBE80;
extern u8 D_01DFBEA9;
extern u8 D_01DFBEAA;
extern u8 D_01DFBEAB;

extern s32 func_003429B0(void *, E_34A590 *);
extern s32 func_0034A7D0(u64);
extern u8 func_0034A4E0(u16 *);
extern u8 func_0034A590(void *);
extern void func_0020D6C0(u16 *, s8 *);
extern void func_0034A990(void);
extern void func_0034AA00(void);
extern void func_0034ABE0(void);
extern void task_set_next(void (*)(void));

/* 0x34A590 */
u8 func_0034A590(void *a) {
    u8 r = 0;
    s32 i;
    if (D_01DFBEA9 == 0) {
        return 0;
    }
    if (D_01DEDD90 == 0) {
        return 0;
    }
    for (i = 0; i < 20; i++) {
        if (func_003429B0(a, &D_009BEF90[i]) == 0) {
            switch (D_01DFBEAA) {
            case 1:
                r |= 1;
                break;
            case 2:
                if (D_009BEF90[i].on) {
                    r |= 1;
                }
                break;
            }
        }
    }
    for (i = 0; i < 20; i++) {
        if (func_003429B0(a, &D_009BECE0[i]) == 0) {
            switch (D_01DFBEAB) {
            case 1:
                r |= 2;
                break;
            case 2:
            case 3:
                if (D_009BECE0[i].on) {
                    r |= 2;
                }
                break;
            }
        }
    }
    return r;
}

/* 0x34AA00 */
void func_0034AA00(void) {
    LS_34AA00 *p = (LS_34AA00 *)(&D_01DEDDC0);
    s32 i;
    s32 j;
    for (i = 0; i < p->n; i++) {
        for (j = 0; j < p->h[i].n; j++) {
            func_0020D6C0((*(D_003D4098 + D_01DFBE80)).name, p->h[i].it[j].name);
            if (func_0034A7D0(D_01DFBE80) && ((*(D_003D4098 + D_01DFBE80)).name[0] != 0xFFFF)) {
                (*(D_01DFBE80 + D_003D4098)).on = 1;
                (*(D_003D4098 + D_01DFBE80)).f = func_0034A4E0((*(D_01DFBE80 + D_003D4098)).name);
                ++D_01DFBE80;
            }
        }
    }
    if (D_01DFBE90 < 4) {
        ++D_01DFBE90;
        task_set_next(func_0034A990);
    } else {
        task_set_next(func_0034ABE0);
    }
}
