/* 0x358000-0x358FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x10];
    s32 *w;
} K_358140;

extern s32 D_01D11DB8;
extern s8 D_009BA220;
extern u16 D_009E9718;
extern u16 save_unlock_mask;
extern u8 game_mode;

extern s32 func_00342940(void);
extern void func_00155CA0(void *);
extern void func_00155DA0(void (*)(void), s32);
extern void func_00156340(void (*)(void));
extern void func_0017B6B0(void);
extern void func_002FF690(void);
extern void func_00307800(s32);
extern void func_0031E4E0(void);
extern void func_003540B0(void);
extern void func_00358030(void);
extern void func_00358140(void);
extern void func_003581E0(s32);
extern void func_003582D0(s32);
extern void func_00358350(K_358140 *);
extern void syFree(s32);

/* 0x3581E0 */
void func_003581E0(s32 arg0) {
    if (D_009BA220) {
        syFree(D_01D11DB8);
        if (D_009E9718) {
            func_00155DA0(func_00358030, arg0);
            return;
        }
        if (((save_unlock_mask & 0x3FFF) == 0x3FFF) && func_00342940()) {
            func_00155DA0(func_00358140, arg0);
            return;
        }
        if (game_mode == 7) {
            func_00156340(func_003540B0);
        } else {
            func_00156340(func_0017B6B0);
        }
        func_00155DA0(func_002FF690, arg0);
    }
}

/* 0x3582D0 */
void func_003582D0(s32 arg0) {
    if (D_009BA220) {
        syFree(D_01D11DB8);
        if (game_mode == 7) {
            func_00156340(func_003540B0);
        } else {
            func_00156340(func_0017B6B0);
        }
        func_00155DA0(func_002FF690, arg0);
    }
}

/* 0x358350 */
void func_00358350(K_358140 *arg0) {
    s32 *temp_s0 = arg0->w;
    func_00307800(*temp_s0);
    *temp_s0 += 1;
    func_0031E4E0();
    if ((*temp_s0) >= 0xC2U) {
        D_009BA220 = 1;
        func_00155CA0(arg0);
    }
}
