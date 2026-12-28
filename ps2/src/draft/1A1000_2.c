/* 0x1A1000-0x1A1FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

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
    u64 b1 : 3;
    u64 b4 : 8;
    u64 r : 52;
} B1_1A11F0;
typedef struct {
    s8 *a;
    s32 b;
    s32 c[3];
} A_1A1550;
typedef struct {
    s8 *a;
    s32 n;
    s32 p;
    s32 sz;
} B_1A1550;
typedef struct {
    u64 FBP : 9;
    u64 r : 55;
} FB_1A1D50;
typedef struct {
    u32 DX : 12;
    u32 DY : 11;
    u32 r : 9;
    u32 r2;
} DI_1A1D50;
typedef struct {
    u64 pm;
    u64 sm;
    FB_1A1D50 fb;
    DI_1A1D50 d;
    u64 bg;
} GD_1A1D50;

extern B1_1A11F0 D_009BE530;
extern FB_1A1D50 D_009BE6F0;
extern FB_1A1D50 D_009BE700;
extern FB_1A1D50 D_009BE7F0;
extern FR_1A0F90 D_009BE4C0;
extern FR_1A0F90 D_009BE4D0;
extern GD_1A1D50 D_009BE690[];
extern GT_1A0F90 D_009BE4B0;
extern s8 D_003DF390[];
extern s8 D_003DF3A0[];
extern s8 D_009BE478;
extern s8 D_009BE480;
extern s8 g_screen_x;
extern s8 g_screen_y;
extern s8 D_009E9778;
extern u8 D_0035E078;
extern u8 D_009BE488;
extern u8 g_progressive;

extern s32 game_malloc(s32);
extern void *memset(void *, s32, u32);
extern void sceGsSetDefDrawEnv(void *, s32, s32, s32, s32, s32);
extern void sceGsPutDrawEnv(void *);
extern void sceGsSyncPath(s32, s32);
extern void sceGsSyncVCallback(void (*)(void));
extern void ps2_FlushCache(s32);
extern void music_stop(void);
extern void sounds_cut_all(void);
extern void func_0019F770(void);
extern void gs_environment_effects_make_2(u8);
extern void vblank_handler_main(void);
extern void sound_threads_start(void);
extern void soft_reset(void);
extern void game_variables_reset(void);
extern void screen_position_apply(void);
extern void pad_state_clear(s32);
extern void disc_wait_ready(void);
extern void heap_reset(void);
extern void func_001B1D28(void);
extern void func_001B3670(s32);
extern void func_001B48C8(s32, s32);
extern void func_001B8198(A_1A1550 *);
extern void func_001B8298(B_1A1550 *);
extern void colorset_save_if_open(void);
extern void boot_game_start(void);
extern void files_forget_all(void);
extern void gs_setup_mode(void *, s32, s32, s32, s16, s16);

/* 0x1A11F0 */
void gs_environment_effects_make_2(u8 k) {
    sceGsSetDefDrawEnv(&D_009BE4C0, 0, 0x280, 0x1C0, 2, 0x30);
    D_009BE530.b0 = 1;
    D_009BE530.b1 = 7;
    D_009BE530.b4 = 0;
    *((s128_1A0F90 *)(&D_009BE4B0)) = 0;
    D_009BE4B0.NLOOP = 8;
    D_009BE4B0.EOP = 1;
    D_009BE4B0.NREG = 1;
    D_009BE4B0.REGS0 = 14;
    if (!k) {
        D_009BE4C0.FBP = 0x8C;
    }
    D_009BE4D0.FBP = 0x118;
    ps2_FlushCache(0);
    sceGsPutDrawEnv(&D_009BE4B0);
    sceGsSyncPath(0, 0);
}

/* 0x1A1550 */
void sound_threads_start(void) {
    A_1A1550 a;
    B_1A1550 b;
    memset(&a, 0, 0x14);
    a.a = D_003DF390;
    a.b = 0;
    func_001B8198(&a);
    memset(&b, 0, 0x10);
    b.a = D_003DF3A0;
    b.n = 0x20;
    b.sz = (b.n + 1) * 2 + 0x10;
    b.p = game_malloc(b.sz);
    func_001B8298(&b);
    func_001B3670(0);
    sceGsSyncVCallback(vblank_handler_main);
    func_001B48C8(2, 14);
    func_001B1D28();
}

/* 0x1A1BF0 */
void soft_reset(void) {
    func_0019F770();
    disc_wait_ready();
    colorset_save_if_open();
    game_variables_reset();
    pad_state_clear(0);
    pad_state_clear(1);
    heap_reset();
    files_forget_all();
    boot_game_start();
    music_stop();
    sounds_cut_all();
    D_0035E078 = 0xFF;
    D_009E9778 = 0;
}

/* 0x1A1D50 */
void screen_position_apply(void) {
    if (D_009BE478 != g_screen_x || D_009BE480 != g_screen_y || D_009BE488 != g_progressive) {
        D_009BE478 = g_screen_x;
        D_009BE480 = g_screen_y;
        D_009BE488 = g_progressive;
        if (g_progressive) {
            D_009BE690[0].d.DX = g_screen_x + 0x138;
            D_009BE690[0].d.DY = g_screen_y + 0x33;
            D_009BE690[1].d.DX = D_009BE690[0].d.DX;
            D_009BE690[1].d.DY = D_009BE690[0].d.DY;
        } else {
            gs_setup_mode(&D_009BE690[0], 0, 0x280, 0x1C0, g_screen_x, g_screen_y);
            gs_setup_mode(&D_009BE690[1], 0, 0x280, 0x1C0, g_screen_x, g_screen_y);
            D_009BE690[1].fb.FBP = 0x8C;
            D_009BE6F0.FBP = 0x8C;
            D_009BE700.FBP = 0x118;
            D_009BE7F0.FBP = 0x118;
        }
    }
}
