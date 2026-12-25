/* 0x347000-0x347FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[32];
    s8 b[32];
    s8 c[32];
} R_347550;
typedef struct {
    s8 p[0x104];
    s8 a[32];
    s8 b[32];
    s8 c[0x60 - 0];
} Z_347550;

extern R_347550 *D_003D4060;
extern s16 D_01DFBE96;
extern s32 D_01DE4378;
extern s32 D_01DFBE80;
extern s8 D_01DEDDC0[];

extern s32 func_0014E3F0(s32, s32);
extern s32 func_00156350(s8 *, s32);
extern s32 func_001A3420(s32, s32, s32);
extern s32 task_set_next(s8 *);
extern void *memcpy(void *, void *, u32);
extern void func_002099E0(void (*)(void), s32);
extern void func_0020D6C0(s8 *, s8 *);
extern void func_00300F30(void);
extern void func_00343080(void);
extern void func_003433F0(void);
extern void func_00343460(void (*)(void));
extern void func_003470C0();
extern void func_00347260(s32);
extern void func_00347390();
extern void func_00347550(void);
extern void func_00347690(void);
extern void func_003480E0(void);
extern void func_003483B0(void);

/* 0x347260 */
void func_00347260(s32 arg0) {
    D_01DFBE96 = 0x4B0;
    func_00156350((s8 *)func_003470C0, arg0);
}

/* 0x347550 */
void func_00347550(void) {
    s32 i;
    s8 *z;
    D_01DE4378 = D_01DFBE80;
    z = (s8 *)(s32)D_01DEDDC0;
    func_00343080();
    for (i = 0; i < 5; i++) {
        memcpy(D_003D4060[i].a, z + 0x104, 32);
        memcpy(D_003D4060[i].b, z + 0x124, 32);
        func_0020D6C0(D_003D4060[i].c, D_003D4060[i].b);
        z += 0xA4;
    }
    func_00300F30();
    func_002099E0(func_003433F0, 0);
    func_002099E0(func_003483B0, 1);
    func_00343460(func_003480E0);
}

/* 0x347690 */
void func_00347690(void) {
    if (func_001A3420(3, 0, 0x2000) != 0) {
        func_0014E3F0(0x126, 0);
        task_set_next((s8 *)func_00347390);
    }
}
