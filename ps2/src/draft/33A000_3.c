/* 0x33A000-0x33AFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
    s32 e;
} Q_33A790;
typedef struct {
    s8 a[0xDC];
    s32 f;
} O_33A790;
typedef struct {
    s8 a[16];
    O_33A790 *o;
} K_33A790;
typedef struct {
    s8 a[10];
    u8 c;
    s8 b[0x6D];
    K_33A790 *k[3];
    s8 r[0x1C4];
} T_33A790;

extern Q_33A790 g_practice_control;
extern T_33A790 teams[];
extern s16 g_cpu_time;
extern s8 D_003D2DB0[];
extern s8 g_stage_loaded;
extern u8 g_cpu_level_setting;
extern u8 g_cpu_stage_setting;
extern u8 g_practice_stage;
extern u8 D_009CB271;
extern u8 D_009E95C8;
extern u8 g_practice_side;
extern u8 D_01DDE871;

extern void stage_voice_load(s8);
extern void stage_load_with_3d(s8);
extern void tasks_clear(void);
extern void practice_cpu_apply(void);
extern void practice_stage_load(void);

/* 0x33A790 */
void practice_cpu_apply(void) {
    s32 i, j;
    O_33A790 *o;
    g_cpu_stage_setting = D_009CB271;
    g_cpu_level_setting = 4;
    g_cpu_time = 3;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (teams[i].k[j]) {
                o = teams[i].k[j]->o;
                o->f &= ~0x300;
                if (g_practice_control.a == 2) {
                    o->f |= 0x200;
                    teams[i].c = 2;
                } else if (g_practice_control.a == 1) {
                    o->f |= 0x100;
                    teams[i].c = 1;
                } else if (i == g_practice_side) {
                    o->f |= 0x100;
                    teams[i].c = 1;
                } else if (g_practice_control.c == 7) {
                    o->f |= 0x100;
                    teams[i].c = 1;
                } else {
                    o->f |= 0x200;
                    teams[i].c = 2;
                }
            }
        }
    }
}

/* 0x33AD30 */
void practice_stage_load(void) {
    if ((D_01DDE871 != g_practice_stage) && (g_practice_stage != 0x11) && (D_009E95C8 == 0)) {
        tasks_clear();
        stage_load_with_3d(*(u8 *)(D_003D2DB0 + g_practice_stage));
        stage_voice_load(g_stage_loaded);
    }
}
