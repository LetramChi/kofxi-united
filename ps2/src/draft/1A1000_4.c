/* 0x1A1000-0x1A1FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_009E95E0[][4];
extern s16 D_009E95F0[][4];
extern s8 D_009BEA40[];
extern s8 D_009BEB40[];
extern s8 D_009E9600[];
extern u8 D_009BEA00[][4];
extern u8 D_009BEA08[][4];
extern u8 D_009BEA10[][4];
extern u8 D_009BEA18[][4];

extern s32 func_00101150(s32, s32);
extern s32 func_0011CF28(s32, s32, void *);
extern s32 func_0011D3F0(s32, s32);
extern s32 func_0011D818(s32, s32, s32, s32);
extern s32 func_0011D950(s32, s32, s32, s32);
extern void *memset(void *, s32, u32);
extern void func_0011CAD0(s32);
extern void func_001A1F40(void);
extern void func_001A2E20(u8);
extern void func_001A2E80(void);

/* 0x1A1F40 */
void func_001A1F40(void) {
    s32 i, n, busy;
    func_0011CAD0(0);
    while (func_0011CF28(0, 0, D_009BEB40) != 1) {
    }
    while (func_0011CF28(1, 0, D_009BEA40) != 1) {
    }
    do {
        busy = 0;
        switch (func_0011D3F0(0, 0)) {
        case 1:
        case 5:
        case 7:
            busy = 1;
            break;
        }
        switch (func_0011D3F0(1, 0)) {
        case 1:
        case 5:
        case 7:
            busy = 1;
            break;
        }
    } while (busy);
    if (func_0011D818(0, 0, 4, -1)) {
        while (func_0011D950(0, 0, 1, 3) != 1) {
        }
    }
    if (func_0011D818(1, 0, 4, -1)) {
        while (func_0011D950(1, 0, 1, 3) != 1) {
        }
    }
    memset(D_009E9600, 0, 0x100);
    for (i = 0; i < 2; i++) {
        for (n = 0; n < 4; n++) {
            D_009E95F0[i][n] = 0;
            D_009E95E0[i][n] = 0;
            D_009BEA18[i][n] = 0;
            D_009BEA10[i][n] = 0;
            D_009BEA08[i][n] = 0;
            D_009BEA00[i][n] = 0;
        }
        func_001A2E20(i);
    }
    func_001A2E80();
    func_00101150(0, 0);
}
