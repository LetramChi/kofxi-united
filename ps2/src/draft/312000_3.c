/* 0x312000-0x312FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} N_312490;

extern N_312490 D_01DA29C0;
extern N_312490 D_01DA29D0;
extern s32 D_01D4D938;
extern s32 D_01D4D940;
extern s8 D_00403780[];

extern s32 func_0010F948(s8 *, ...);
extern s32 func_00127088(N_312490 *, N_312490 *, u32);
extern s32 func_00273E90(N_312490 *);
extern s32 func_00343100(void);
extern void *memcpy(void *, void *, u32);
extern void func_00312250(u8, u32);
extern void func_00312490(void);
extern void func_003125A0(void);
extern void func_003125D0(s32, s32);
extern void task_set_next(void (*)(void));

/* 0x312250 */
void func_00312250(u8 arg0, u32 arg1) {
    s32 var_a1;

    var_a1 = arg1;
    if (0xFF == ((u16)var_a1 & 0xFF)) {
        if ((s32)D_01D4D940 == (s16)arg0) {
            var_a1 = (u8)D_01D4D938;
        } else {
            var_a1 = 0;
        }
    }
    D_01D4D940 = 0xFF & (u16)arg0;
    D_01D4D938 = ((u16)var_a1 & 0xFF);
}

/* 0x312490 */
void func_00312490(void) {
    D_01DA29D0.d = 0;
    if (func_00273E90(&D_01DA29D0)) {
        *(s32 *)1 = 1;
    }
    if (func_00127088(&D_01DA29C0, &D_01DA29D0, 16)) {
        func_0010F948(D_00403780, D_01DA29D0.a, D_01DA29D0.b, D_01DA29D0.c);
        memcpy(&D_01DA29C0, &D_01DA29D0, 16);
    }
    switch (D_01DA29D0.a) {
    case 5:
        task_set_next(func_003125A0);
        break;
    case 6:
    case 7:
        func_003125D0(10, D_01DA29D0.b);
        break;
    }
    if (func_00343100() < 0) {
        func_003125D0(16, 0);
    }
}
