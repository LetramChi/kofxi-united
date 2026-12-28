/* 0x1A0000-0x1A0FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 b[8];
    s16 h8;
    s16 hA;
    s16 hC;
    s16 hE;
    u8 b10;
    u8 b11;
    s8 p12[2];
    s32 w14;
    u8 b18;
    u8 b19;
    s16 h1A;
    s16 h1C;
    s8 p1E[2];
} MEM_1A01E0;
typedef struct {
    u8 b0;
    u8 on_floor;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 members;
    u8 won;
    u8 hits;
    u8 b8;
    u8 b9;
    s8 pA[2];
    s32 wC;
    u8 b10;
    s8 p11;
    s16 script_flags;
    s8 wins[2];
    s16 h16;
    s16 h18;
    s16 h1A;
    s16 h1C;
    s16 h1E;
    s16 h20;
    s16 h22;
    s16 h24;
    s16 h26;
    u8 order[3];
    u8 won_how;
    s8 p2C[0xC];
    s32 gauge;
    s32 w3C;
    u8 b40;
    u8 b41;
    s8 p42[2];
    s32 score;
    s32 combo_bonus;
    s32 score_total;
    u8 b50;
    s8 p51[0x13];
    s32 floor_task;
    s32 side_task;
    s32 controls[3];
    s32 tasks[3];
    s8 p84[0xC];
    s32 helper_controls[6];
    s32 helpers[6];
    s32 bullet_controls[16];
    s32 bullets[16];
    s32 afterimages[3];
    MEM_1A01E0 m[3];
    s8 p1AC[0x96];
    u8 special_finishes;
    s8 p243;
    s32 w244;
} TEAM_1A01E0;
typedef struct {
    u64 NLOOP : 15;
    u64 EOP : 1;
    u64 pad16 : 16;
    u64 id : 14;
    u64 PRE : 1;
    u64 PRIM : 11;
    u64 FLG : 2;
    u64 NREG : 4;
    u64 REGS0 : 4;
    u64 REGS1 : 60;
} GT_1A0F90;
typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef struct {
    u64 FBP : 9;
    u64 r : 55;
} FR_1A0F90;
typedef struct {
    u64 b0 : 1;
    u64 r : 63;
} B1_1A0F90;

extern GT_1A0F90 D_009BE590;
extern TEAM_1A01E0 teams[];
extern s8 D_009BE5A0[];
extern s8 D_009BE620[];
extern u8 D_0092F35A;

extern f32 fixed_8_8_to_float(u16);
extern void sceGsPutDrawEnv(void *);
extern void sceGsSyncPath(s32, s32);
extern void sceGsSetDefDrawEnv2(void *, s32, s32, s32, s32, s32);
extern void sceGsSetDefClear2(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void ps2_FlushCache(s32);
extern void combo_moves_clear(s32);
extern void player_counts_clear(s32);
extern void team_clear(s32);
extern void func_001A0900(void);
extern void gs_environment_make(void);

/* 0x1A01E0 */
void team_clear(s32 n) {
    TEAM_1A01E0 *t = &teams[n];
    s32 i;
    s32 j;
    t->b0 = 0;
    t->on_floor = 0;
    t->b2 = 0;
    t->b3 = 0;
    t->b4 = 0xFF;
    t->won = 0xFF;
    t->hits = 0;
    t->b8 = 0;
    t->b9 = 0;
    t->wC = 0;
    t->b10 = 0;
    t->script_flags = 0;
    t->h16 = 0;
    t->h18 = 0;
    t->h1A = 0;
    t->score = 0;
    t->combo_bonus = 0;
    t->score_total = 0;
    t->b50 = 0;
    t->members = 3;
    t->won_how = 0;
    t->floor_task = 0;
    t->side_task = 0;
    t->h1C = 0;
    t->h1E = 0;
    t->h20 = 0;
    t->h22 = 0;
    t->h24 = 0;
    t->h26 = 0;
    for (i = 0; i < 3; i++) {
        t->m[i].b[0] = 0xFF;
        t->m[i].b[1] = 0xFF;
        t->m[i].b[2] = 0xFF;
        t->m[i].b[3] = 0xFF;
        t->m[i].b[4] = 0xFF;
        t->m[i].b[5] = 0xFF;
        t->m[i].b[6] = 0xFF;
        t->m[i].b[7] = 0xFF;
        t->m[i].h8 = 0;
        t->m[i].hA = 0;
        t->m[i].hC = -1;
        t->m[i].hE = -1;
        t->m[i].b10 = 0xFF;
        t->m[i].b11 = 0xFF;
        t->m[i].w14 = 0;
        t->m[i].b18 = 0;
        t->m[i].b19 = 0;
        t->m[i].h1A = 0;
        t->m[i].h1C = 0;
        t->order[i] = 0xFF;
        t->controls[i] = 0;
        t->tasks[i] = 0;
        t->afterimages[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        t->helper_controls[i] = 0;
        t->helpers[i] = 0;
    }
    for (j = 0; j < 16; j++) {
        t->bullet_controls[j] = 0;
        t->bullets[j] = 0;
    }
    t->gauge = 0;
    t->b40 = 0;
    t->w3C = 0;
    t->b41 = 0;
    combo_moves_clear(n);
    player_counts_clear(n);
    t->special_finishes = 0;
    t->w244 = 0;
    if ((D_0092F35A == 1) || (D_0092F35A == 3)) {
        t->members = 1;
    }
}

/* 0x1A0580 */
f32 fixed_8_8_to_float(u16 c) {
    return ((u32)((c >> 8) & 0xFF)) + (((u32)((u16)(((u16)((s32)c)) & 0xFF))) / 256.0f);
}

/* 0x1A0900 */
void func_001A0900(void) {
}

/* 0x1A0F90 */
void gs_environment_make(void) {
    sceGsSetDefDrawEnv2(D_009BE5A0, 0, 0x280, 0x1C0, 1, 0x30);
    sceGsSetDefClear2(D_009BE620, 1, 0x6C0, 0x720, 0x280, 0x1C0, 0, 0, 0, 0, 0);
    *((s128_1A0F90 *)(&D_009BE590)) = 0;
    D_009BE590.NLOOP = 14;
    D_009BE590.EOP = 1;
    D_009BE590.NREG = 1;
    D_009BE590.REGS0 = 14;
    ps2_FlushCache(0);
    sceGsPutDrawEnv(&D_009BE590);
    sceGsSyncPath(0, 0);
}
