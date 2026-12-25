/* 0x303000-0x303FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 w[17];
} E_303170;

extern f32 D_009E9790;
extern f32 D_009E9794;
extern f32 D_009E9798;
extern s32 D_00411DE0;
extern s32 D_01CB0C68;
extern u8 game_mode;

extern s32 func_00303260();
#ifndef KOFXI_PORT
extern s32 func_003036D0(void);
#endif
extern s32 func_0032C8B0(s32, s32);
extern s32 func_00341C70();
extern void func_00303170(E_303170 *, s32);
extern void func_00303440(void);
extern void func_003034B0(f32 *, f32 *, f32 *);
extern void func_00303610(void);
extern void func_003036C0(void);
extern void func_003036E0(void);
extern void njSetCameraExPosition(void *);
extern void njSetPerspective(void);

static int double_seen_3034B0(double x) {
    return x < 0;
}

/* 0x303170 */
void func_00303170(E_303170 *p, s32 n) {
    E_303170 t;
    s32 i;
    s32 j;
    n--;
    for (i = 0; i < n; i++) {
        for (j = n; i < j; j--) {
            if (((u32)p[j - 1].w[14]) > p[j].w[14]) {
                t = p[j];
                p[j] = p[j - 1];
                p[j - 1] = t;
            }
        }
    }
}

/* 0x303440 */
void func_00303440(void) {
    if (game_mode == 0xA) {
        func_00341C70();
    }
    func_00303260();
    D_01CB0C68 = 0;
}

/* 0x303480 */
void njSetCameraExPosition(void *arg0) {
    D_009E9790 = FIELD(arg0, f32, 0);
    D_009E9794 = FIELD(arg0, f32, 4);
    D_009E9798 = FIELD(arg0, f32, 8);
}

/* 0x3034B0 */
void func_003034B0(f32 *a, f32 *b, f32 *c) {
    f32 f;
    *a = D_009E9790 + 7.93951;
    *b = D_009E9794 + 139.915;
    f = D_009E9798 + 1653.922;
    *c = ((f * 0.15) / 182.0) + 1.0;
}

/* 0x303600 */
void njSetPerspective(void) {
}

/* 0x303610 */
void func_00303610(void) {
    D_00411DE0 = func_0032C8B0(5, 0xE);
}

/* 0x3036C0 */
void func_003036C0(void) {
}

/* 0x3036D0 */
#ifdef KOFXI_PORT
s32 func_003036D0(void *list) {        /* a screen's textures are in memory: port/src/signs.c */
    void signs_list(const void *);
    signs_list(list);
    return 0;
}
#else
s32 func_003036D0(void) {
    return 0;
}
#endif

/* 0x3036E0 */
void func_003036E0(void) {
}
