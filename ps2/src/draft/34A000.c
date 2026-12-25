/* 0x34A000-0x34AFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 on;
    u8 f;
    u16 name[16];
} R_34A2A0;
typedef struct {
    s8 n[32];
} N_34A460;

extern N_34A460 D_01DFBDD0[];
extern R_34A2A0 *D_003D4098;
extern s16 D_01DFBE90;
extern s16 D_01DFBE92;
extern s32 D_01DE4378;
extern s32 D_01DFBE80;
extern s32 D_01DFBE88;
extern s8 D_003D6F70[];
extern s8 D_003D7170[];
extern s8 D_003D71E0[];
extern s8 D_003D7270[];
extern s8 D_003D7300[];
extern s8 D_003D7320[];
extern s8 D_003D7340[];
extern s8 D_009BECE0[];
extern s8 D_009BEF90[];
extern s8 D_01DFBEB0[];
extern u16 D_01DFBE96;

extern s32 func_0014E3F0(s32, s32);
extern s32 func_002099E0(s8 *, s32);
extern s32 func_003429B0(void *, N_34A460 *);
extern s32 func_00343080();
extern s32 func_00343460(s8 *);
extern s32 func_0034A460(s32, void *);
extern s8 *memset(s8 *, s32, s32);
extern u16 func_001A3420(u8, s32, s32);
extern void func_00155CA0(s8 *);
extern void func_0020A460(void);
extern void func_0020A660(s32, s32);
extern void func_0020DDA0(s32, s32, u16 *);
extern void func_0020E310(void *, void *);
extern void func_0020E370(s32, s32, s32, void *, void *);
extern void func_0020E910(s32, void *, void *);
extern void func_0020E990(void *, void *, s32, s32, s32);
extern void func_0020EAA0(s32, s32, s32, s32, void *, void *);
extern void func_00349970(void);
extern void func_003499D0();
extern void func_0034A040(s32);
extern void func_0034A090(void);
extern void func_0034A0B0(void);
extern void func_0034A1C0(void);
extern void func_0034A2A0(void);
extern void func_0034A940(void);
extern void func_0034A990();
extern void func_0034ABB0(void);
extern void func_0034ABE0();
extern void func_0034AEC0(void);
extern void func_0034AF70(void);
extern void task_set_next(s8 *);

/* 0x34A040 */
void func_0034A040(s32 arg0) {
    s8 **temp_s0;
    s8 *temp_a0;

    temp_s0 = (s8 **)(D_01DFBEB0 + (arg0 * 4));
    temp_a0 = *temp_s0;
    if (temp_a0 != NULL) {
        func_00155CA0(temp_a0);
        *temp_s0 = NULL;
    }
}

/* 0x34A090 */
void func_0034A090(void) {
    D_01DE4378 = D_01DFBE80;
    func_00349970();
}

/* 0x34A0B0 */
void func_0034A0B0(void) {
    s32 temp_hi;

    temp_hi = (s32)D_01DFBE96 % 20;
    switch (D_01DFBE88) {
    case 1:
        memset(D_009BEF90 + (temp_hi * 0x22), 0xFF, 0x20);
        return;
    case 2:
        memset(D_009BECE0 + (temp_hi * 0x22), 0xFF, 0x20);
        return;
    default:
        D_01DFBE88 = 0;
        return;
    }
}

/* 0x34A1C0 */
void func_0034A1C0(void) {
    s32 temp_s0;

    temp_s0 = func_001A3420(3U, 0, 0) & 0xFFFF;
    if (temp_s0 & 0xA0) {
        func_0014E3F0(0x125, 0);
        D_01DE4378 = !D_01DE4378;
    }
    if (temp_s0 & 0x2000) {
        func_0014E3F0(0x126, 0);
        if (D_01DE4378 == 0) {
            func_0034A0B0();
            D_01DE4378 = (s32)D_01DFBE96 % 20;
            task_set_next((s8 *)func_00349970);
            return;
        }
        D_01DE4378 = (s32)D_01DFBE96;
        task_set_next((s8 *)func_003499D0);
    }
}

/* 0x34A2A0 */
void func_0034A2A0(void) {
    s32 i;
    func_0020A460();
    func_0020E310(D_003D6F70, D_003D7170);
    func_0020E370(20, 0, 16, D_003D6F70, D_003D71E0);
    func_0020EAA0(D_01DE4378 % 20, 20, 0, 16, D_003D6F70, D_003D7270);
    for (i = 0; i < 20; i++) {
        if (D_003D4098[i].on) {
            func_0020E990(D_003D6F70, D_003D7300, D_003D4098[i].f & 1, 0, i * 16);
            func_0020E990(D_003D6F70, D_003D7320, D_003D4098[i].f & 2, 0, i * 16);
            func_0020A660(5, 0);
            func_0020DDA0(0x60, 0x68 + i * 16, D_003D4098[i].name);
        } else {
            func_0020E990(D_003D6F70, D_003D7300, 0, 0, i * 16);
            func_0020E990(D_003D6F70, D_003D7320, 0, 0, i * 16);
        }
    }
    func_0020E910(D_01DE4378, D_003D6F70, D_003D7340);
}

/* 0x34A460 */
s32 func_0034A460(s32 n, void *a) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (func_003429B0(a, &D_01DFBDD0[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

/* 0x34A940 */
void func_0034A940(void) {
    D_01DFBE90 = 0;
    D_01DFBE92 = 0;
    D_01DFBE80 = 0;
    func_00343080();
    func_002099E0((s8 *)func_0034A2A0, 1);
    func_00343460((s8 *)func_0034A990);
}

/* 0x34ABB0 */
void func_0034ABB0(void) {
    func_002099E0((s8 *)func_0034A2A0, 1);
    func_00343460((s8 *)func_0034ABE0);
}

/* 0x34AEC0 */
void func_0034AEC0(void) {
    s32 temp_s0;

    temp_s0 = func_001A3420(3U, 0, 0) & 0xFFFF;
    if (temp_s0 & 0xA0) {
        func_0014E3F0(0x125, 0);
        D_01DE4378 = !D_01DE4378;
    }
    if (temp_s0 & 0x2000) {
        func_0014E3F0(0x126, 0);
        if (D_01DE4378 == 0) {
            func_0034AF70();
        }
        D_01DE4378 = (s32)D_01DFBE96;
        task_set_next((s8 *)func_0034ABB0);
    }
}
