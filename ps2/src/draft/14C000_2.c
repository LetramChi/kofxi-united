/* 0x14C000-0x14CFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern int D_0035E080[];
extern int D_0035E0B0[];
extern int D_00415D90;
extern int D_008FE4C0;
extern s8 D_00415DC0[];
extern unsigned char D_0035E058;
extern unsigned char D_00415D88;
extern unsigned char D_00415D98;
extern unsigned char D_009CB268;
extern unsigned char D_009CB269;
extern unsigned char D_009CB26A;

extern /* the sound's settings: stereo or not, and the music's volume */ void func_0014C130(void);
extern s32 func_0014CEF0(u32);
extern void func_001BA088(int, long);
extern void func_001BBB70(int);

/* 0x14C130 */
/* the sound's settings: stereo or not, and the music's volume */
void func_0014C130(void) {
    int k;
    if (D_009CB268 != D_00415D98) {
        if (!D_009CB268) {
            func_001BBB70(0);
        } else {
            func_001BBB70(1);
        }
        D_00415D98 = D_009CB268;
    }
    if (D_009CB269) {
        if (D_0035E058 < 37) {
            k = D_009CB26A & 7;
            D_00415D90 = D_0035E080[k];
        } else {
            k = D_009CB26A & 7;
            D_00415D90 = D_0035E0B0[k];
        }
    } else {
        k = D_009CB26A & 7;
        D_00415D90 = D_0035E0B0[k];
    }
    if (D_00415D88 != k) {
        D_00415D88 = k;
        if (D_009CB269) {
            if (D_0035E058 < 37) {
                D_00415D90 = *(D_00415D88 + D_0035E080);
            } else {
                D_00415D90 = *(D_00415D88 + D_0035E0B0);
            }
        } else {
            D_00415D90 = *(D_0035E0B0 + D_00415D88);
        }
        func_001BA088(D_008FE4C0, D_00415D90);
    }
}

/* 0x14CEF0 */
s32 func_0014CEF0(u32 arg0) {
    if ((*((u8 *)(D_00415DC0 + ((arg0 & 0xFF) * 0x4180)))) == 0) {
        arg0 = arg0;
        return arg0;
    }
    return 0xFF;
}
