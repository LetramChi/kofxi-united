/* 0x348000-0x348FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 n;
    s8 name[0x20];
    s8 pad[8];
} B_348250;
typedef struct {
    s32 on;
    s32 b;
    s8 name[32];
} R_348830;
typedef struct {
    s32 p[2];
    s32 b;
    s8 name[0x34];
    s32 v40;
    s8 r[0x100];
    s32 v;
    s8 q[0x3C];
} Y_348830;

extern R_348830 *D_003D4068;
extern s32 D_01DDEAB8;
extern s32 D_01DE42C0[];
extern s32 D_01DE4378;
extern s8 *D_003D4060;
extern s8 D_01DEDDC0[];

extern s8 *strcpy(s8 *, s8 *);
extern void *memset(void *, s32, u32);
extern void func_002099E0(void (*)(void), s32);
extern void func_0020D910(s8 *, s8 *);
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_00343080(void);
extern void func_003433F0(void);
extern void func_00343460(void (*)(void));
extern void func_00347260(void (*)(void));
extern void func_003473D0(void);
extern void func_00348340(void);
extern void func_00348830(void);
extern void func_00348960(void);
extern void func_0034B230(void);

/* 0x348340 */
void func_00348340(void) {
    B_348250 b;
    memset(&b, 0, 0x24);
    b.n = D_01DE4378 + 1;
    func_0020D910(b.name, D_003D4060 + 0x220);
    func_0020FE58(D_01DDEAB8, 0x4220, &b, 0x24);
    func_00347260(func_003473D0);
}

/* 0x348830 */
void func_00348830(void) {
    s32 i, n;
    Y_348830 *y = (Y_348830 *)D_01DEDDC0;
    func_002099E0(func_003433F0, 0);
    func_002099E0(func_0034B230, 1);
    func_00343080();
    for (i = 0; i < 6; i++) {
        D_01DE42C0[i] = -1;
    }
    n = y->p[1];
    for (i = 0; i < n; i++, y++) {
        s32 k = y->name[0] - '1';
        D_003D4068[k].on = 1;
        D_01DE42C0[k] = y->v40;
        D_003D4068[k].b = y->b;
        strcpy(D_003D4068[k].name, y->name);
    }
    func_00343460(func_00348960);
}
