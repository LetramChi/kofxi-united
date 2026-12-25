/* 0x310000-0x310FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s16 hp;
    u8 r[30];
} M_310510;
typedef struct {
    s8 p[0x28];
    u8 who;
    s8 q[0x2B];
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    u8 r[0xF0];
    M_310510 m[6];
} T_310510;
typedef struct {
    u8 a;
    u8 chr;
    u8 b[30];
} M_14CCB0;
typedef struct {
    s8 p[5];
    u8 n;
    s8 q[0x146];
    M_14CCB0 m[7];
    s8 r[0x1C];
} T_310630;

extern T_310630 teams[];
extern s16 D_009BDA60;
extern u16 scene;
extern u8 game_mode;

extern void func_00310510(T_310510 *, s32);
extern void func_00310630(s32);
extern void func_00357F30(s32);

/* 0x310510 */
void func_00310510(T_310510 *t, s32 k) {
    M_310510 *m = ((u8 *)(((s8 *)t) + 0x154)) + (t->who << 5);
    t->a = (((m->hp * 100) / 112) * 300) + t->a;
    if (m->hp == 0x70) {
        t->c += 300000;
    }
    t->b += 100000;
    if (D_009BDA60 >= 90) {
        k = 1000;
    } else if (D_009BDA60 >= 80) {
        k = 600;
    } else if (D_009BDA60 >= 60) {
        k = 400;
    } else if (D_009BDA60 >= 40) {
        k = 300;
    } else if (D_009BDA60 >= 20) {
        k = 2000;
    } else if (D_009BDA60 >= 0) {
        k = 100;
    }
    t->d += D_009BDA60 * k;
}

/* 0x310630 */
void func_00310630(s32 side) {
    s32 i;
    if (scene == 0x102) {
        return;
    }
    if (game_mode == 7) {
        return;
    }
    for (i = 0; i < teams[side].n; i++) {
        func_00357F30(teams[side].m[i].chr);
    }
}
