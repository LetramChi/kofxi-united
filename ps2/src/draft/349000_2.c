/* 0x349000-0x349FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 n[16];
    u8 on;
    u8 q;
} E_3493B0;

extern E_3493B0 D_009BECE0[];
extern E_3493B0 D_009BEF90[];
extern s16 D_01DFBE96;
extern s32 D_01DE4378;
extern s32 D_01DFBE80;
extern s8 D_003D6750[];
extern s8 D_003D69B0[];
extern s8 D_003D6A50[];
extern s8 D_003D6AF0[];
extern s8 D_003D6BC0[];
extern s8 D_003D6D70[];
extern s8 D_003D6DA0[];
extern s8 D_003D6DC0[];
extern s8 D_003D6DF0[];
extern s8 D_003D6E10[];
extern s8 D_003D6E50[];
extern s8 D_003D6E90[];
extern s8 D_003D6ED0[];

extern s32 func_001A48C0(s32, s32);
extern s32 func_002099E0(s8 *, s32);
extern s32 task_set_next(s8 *);
extern void func_0020A460(void);
extern void func_0020A660(s32, s32);
extern void func_0020DDA0(s32, s32, u16 *);
extern void func_0020E310(void *, void *);
extern void func_0020E370(s32, s32, s32, void *, void *);
extern void func_0020E440(s32, s32, void *, void *);
extern void func_0020E4E0(s32, s32, s32, void *, void *);
extern void func_0020E910(s32, void *, void *);
extern void func_00344000();
extern void func_003493B0(void);
extern void func_00349680(void);
extern void func_00349950(void);
extern void func_00349970();
extern void func_00349D20(void);
extern void func_00349D80();

/* 0x3493B0 */
void func_003493B0(void) {
    s32 i;
    s32 k = D_01DE4378 % 20;
    s32 pg = D_01DE4378 / 20;
    func_0020A460();
    func_0020E310(D_003D6750, D_003D69B0);
    func_0020E910(k, D_003D6750, D_003D6BC0);
    func_0020E370(10, 0, 24, D_003D6750, D_003D6AF0);
    for (i = 0; i < 10; i++) {
        if (D_009BEF90[i].n[0] != 0xFFFF) {
            func_0020A660(3, 0);
            func_0020DDA0(0x40, 0x78 + i * 24, D_009BEF90[i].n);
            func_0020E4E0(D_009BEF90[i].on, 0, i * 24, D_003D6750, D_003D6D70);
            func_0020E440(0, i * 24, D_003D6750, D_003D6DA0);
        }
    }
    for (i = 0; i < 10; i++) {
        if (D_009BEF90[i + 10].n[0] != 0xFFFF) {
            func_0020A660(4, 0);
            func_0020DDA0(0x150, 0x78 + i * 24, D_009BEF90[i + 10].n);
            func_0020E4E0(D_009BEF90[i + 10].on, 0, i * 24, D_003D6750, D_003D6DC0);
            func_0020E440(0, i * 24, D_003D6750, D_003D6DF0);
        }
    }
    if (D_01DE4378 >= 20) {
        if (k < 10) {
            func_0020E440(0, k * 24, D_003D6750, D_003D6E10);
            func_0020E4E0(pg - 1, 0, k * 24, D_003D6750, D_003D6E90);
        } else {
            func_0020E440(0, (k - 10) * 24, D_003D6750, D_003D6E50);
            func_0020E4E0(pg - 1, 0, (k - 10) * 24, D_003D6750, D_003D6ED0);
        }
    }
}

/* 0x349680 */
void func_00349680(void) {
    s32 i;
    s32 k = D_01DE4378 % 20;
    s32 pg = D_01DE4378 / 20;
    func_0020A460();
    func_0020E310(D_003D6750, D_003D6A50);
    func_0020E910(k, D_003D6750, D_003D6BC0);
    func_0020E370(10, 0, 24, D_003D6750, D_003D6AF0);
    for (i = 0; i < 10; i++) {
        if (D_009BECE0[i].n[0] != 0xFFFF) {
            func_0020A660(3, 0);
            func_0020DDA0(0x40, 0x78 + i * 24, D_009BECE0[i].n);
            func_0020E4E0(D_009BECE0[i].on, 0, i * 24, D_003D6750, D_003D6D70);
            func_0020E440(0, i * 24, D_003D6750, D_003D6DA0);
        }
    }
    for (i = 0; i < 10; i++) {
        if (D_009BECE0[i + 10].n[0] != 0xFFFF) {
            func_0020A660(4, 0);
            func_0020DDA0(0x150, 0x78 + i * 24, D_009BECE0[i + 10].n);
            func_0020E4E0(D_009BECE0[i + 10].on, 0, i * 24, D_003D6750, D_003D6DC0);
            func_0020E440(0, i * 24, D_003D6750, D_003D6DF0);
        }
    }
    if (D_01DE4378 >= 20) {
        if (k < 10) {
            func_0020E440(0, k * 24, D_003D6750, D_003D6E10);
            func_0020E4E0(pg - 1, 0, k * 24, D_003D6750, D_003D6E90);
        } else {
            func_0020E440(0, (k - 10) * 24, D_003D6750, D_003D6E50);
            func_0020E4E0(pg - 1, 0, (k - 10) * 24, D_003D6750, D_003D6ED0);
        }
    }
}

/* 0x349950 */
void func_00349950(void) {
    D_01DE4378 = 0;
    task_set_next((s8 *)func_00349970);
}

/* 0x349D20 */
void func_00349D20(void) {
    D_01DE4378 = D_01DFBE80;
    D_01DFBE96 = (s16)D_01DFBE80;
    func_001A48C0(0x1B, D_01DFBE80);
    D_01DE4378 = 1;
    func_002099E0((s8 *)func_00344000, 1);
    task_set_next((s8 *)func_00349D80);
}
