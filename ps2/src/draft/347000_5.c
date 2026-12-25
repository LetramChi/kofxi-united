/* 0x347000-0x347FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 q[0x220];
    u16 a220[16];
} P_347AA0;

extern P_347AA0 *D_003D4060;
extern s32 D_01DE4378;
extern s32 D_01DFBE80;
extern s8 D_003D4AD0[];
extern u16 D_003D4C58[];
extern u16 D_01DFBE90;
extern u16 D_01DFBE92;
extern u16 D_01DFBE94;
extern void *D_01DFBE9C;
extern void *D_01DFBEA0;

extern s32 func_001A48C0(s32, s32, s32);
extern s32 func_002099E0(s8 *, s32);
extern s32 task_set_next(s8 *);
extern u16 func_001A3420(s32, s32, s32);
extern u8 func_00342A40(void *, u8, u16);
extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void func_0014E3F0(s32, s32);
extern void func_003433F0();
extern void func_00343580(void *);
extern void func_00344000();
extern void func_00347AA0(void);
extern void func_00347E30(void);
extern void func_00347EA0();
extern void func_00347FB0(void);
extern void func_00348020();

/* 0x347AA0 */
void func_00347AA0(void) {
    u16 col = D_01DFBE90;
    u16 cur = D_01DFBE92;
    u16 pos = D_01DFBE94;
    u16 k = func_001A3420(3, 2, 0);
    u16 r = func_00342A40(D_003D4AD0, cur, k);
    if (k & 0x2000) {
        if (r != 0x60) {
            func_0014E3F0(0x126, 0);
        } else {
            func_0014E3F0(0x13E, 0);
        }
        if (r <= 89) {
            D_003D4060->a220[pos] = r + D_003D4C58[col];
            if (pos < 7) {
                pos++;
            }
        } else {
            switch (r) {
            case 0x5A:
            case 0x5B:
            case 0x5C:
                col = r - 0x5A;
                break;
            case 0x5D:
                memset(D_003D4060->a220, 0xFF, 0x20);
                pos = 0;
                break;
            case 0x5E:
                if (pos) {
                    pos--;
                }
                break;
            case 0x5F:
                if ((pos < 7) && (D_003D4060->a220[pos] != 0xFFFF)) {
                    pos++;
                }
                break;
            case 0x60:
                func_00343580(D_01DFBEA0);
                break;
            case 0x61:
                if (D_003D4060->a220[0] == 0xFFFF) {
                    func_00343580(D_01DFBEA0);
                } else {
                    func_00343580(D_01DFBE9C);
                }
                break;
            }
        }
    } else if (k & 0x400) {
        func_0014E3F0(0x126, 0);
        col = (col == 0) ? (2) : (col - 1);
    } else if (k & 0x800) {
        func_0014E3F0(0x126, 0);
        col = (col == 2) ? (0) : (col + 1);
    } else if (k & 8) {
        if (D_003D4060->a220[0] != 0xFFFF) {
            func_0014E3F0(0x126, 0);
            func_00343580(D_01DFBE9C);
            return;
        }
        func_0014E3F0(0x13E, 0);
    } else if (k & 0x4000) {
        func_0014E3F0(0x13E, 0);
        {
            P_347AA0 *p = D_003D4060;
            if (p->a220[pos] != 0xFFFF) {
                memcpy(&p->a220[pos], &p->a220[pos + 1], 0x10);
            } else if (pos) {
                pos--;
            }
        }
    }
    D_01DFBE90 = col;
    D_01DFBE92 = r;
    D_01DFBE94 = pos;
}

/* 0x347E30 */
void func_00347E30(void) {
    s32 temp_a2;

    temp_a2 = D_01DE4378;
    D_01DFBE80 = temp_a2;
    D_01DE4378 = 1;
    func_001A48C0(0x18, 1, temp_a2);
    func_002099E0((s8 *)func_003433F0, 0);
    func_002099E0((s8 *)func_00344000, 1);
    task_set_next((s8 *)func_00347EA0);
}

/* 0x347FB0 */
void func_00347FB0(void) {
    s32 temp_a2;

    temp_a2 = D_01DE4378;
    D_01DFBE80 = temp_a2;
    D_01DE4378 = 1;
    func_001A48C0(0x19, 1, temp_a2);
    func_002099E0((s8 *)func_003433F0, 0);
    func_002099E0((s8 *)func_00344000, 1);
    task_set_next((s8 *)func_00348020);
}
