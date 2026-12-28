/* 0x1A1000-0x1A1FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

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
    u64 r : 63;
} B1_1A0F90;
typedef struct {
    u64 fbp : 9;
    u64 r : 55;
} F_1A1380;

extern B1_1A0F90 D_009BE530;
extern FR_1A0F90 D_009BE4C0;
extern FR_1A0F90 D_009BE4D0;
extern F_1A1380 D_009BE6C8;
extern F_1A1380 D_009BE6F0;
extern F_1A1380 D_009BE700;
extern F_1A1380 D_009BE7F0;
extern GT_1A0F90 D_009BE4B0;
extern s32 D_009BD590;
extern s32 D_009BE498;
extern s32 D_009BE4A0;
extern s32 g_network_state;
extern s32 g_soft_reset_off;
extern s8 g_name_entry_wanted;
extern s8 D_009BDA59;
extern s8 D_009BE690[];
extern s8 g_command_play_mode;
extern s8 D_009E95C8;
extern s8 g_paused;
extern s8 g_practice_side;
extern s8 D_009E9750;
extern s8 D_009E9758;
extern s8 D_009E9760;
extern s8 D_009E9768;
extern s8 D_009E9770;
extern s8 game_mode;
extern u8 g_progressive;
extern u8 D_009E9778;

extern /* the interrupt handler that starts the sound again */ s32 vblank_handler_main(void);
extern s32 soft_reset_check(void);
extern s32 soft_reset_buttons(void);
extern s32 menu_pages_forget();
extern s32 command_play_clear();
extern s32 gallery_state_clear();
extern void sceGsResetGraph(s16, s16, s16, s16);
extern void sceGsSetDefDrawEnv(void *, s32, s32, s32, s32, s32);
extern void sceGsPutDrawEnv(void *);
extern void sceGsSetDefDBuffDc(void *, s32, s32, s32, s32, s32, s32);
extern void sceGsSyncPath(s32, s32);
extern void ps2_FlushCache(s32);
extern void vblank_handler_set_sound(void);
extern void gs_environment_effects_make(u8);
extern void gs_screen_buffers_make(void);
extern void soft_reset(void);
extern void game_variables_reset(void);
extern void blend_mode_mix(void);
extern void func_001B3F90(s32);
extern void gs_set_mode(void);

/* 0x1A10A0 */
void gs_environment_effects_make(u8 k) {
    sceGsSetDefDrawEnv(&D_009BE4C0, 0, 0x280, 0x1C0, 0, 0x30);
    D_009BE530.b0 = 0;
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

/* 0x1A1380 */
void gs_set_mode(void) {
    sceGsResetGraph(0, 0, 0x50, 1);
    sceGsSetDefDBuffDc(D_009BE690, 0, 0x280, 0x1C0, 2, 0x30, 1);
    D_009BE6C8.fbp = 0x8C;
    D_009BE6F0.fbp = 0x8C;
    D_009BE700.fbp = 0x118;
    D_009BE7F0.fbp = 0x118;
    blend_mode_mix();
    g_progressive = 1;
    vblank_handler_set_sound();
}

/* 0x1A1450 */
void gs_screen_buffers_make(void) {
    sceGsResetGraph(0, 1, 2, 0);
    sceGsSetDefDBuffDc(D_009BE690, 0, 0x280, 0x1C0, 1, 0x30, 1);
    D_009BE6C8.fbp = 0x8C;
    D_009BE6F0.fbp = 0x8C;
    D_009BE700.fbp = 0x118;
    D_009BE7F0.fbp = 0x118;
    blend_mode_mix();
    g_progressive = 0;
    vblank_handler_set_sound();
}

/* 0x1A1520 */
/* the interrupt handler that starts the sound again */
s32 vblank_handler_main(void) {
    func_001B3F90(0);
    asm { sync.l
 ei
    }
    return 0;
}

/* 0x1A1AB0 */
s32 soft_reset_check(void) {
    s32 k = (g_network_state) ? (0) : (soft_reset_buttons());
    if (g_soft_reset_off) {
        if (g_soft_reset_off < 0) {
            g_soft_reset_off++;
        }
        return 0;
    }
    if (k == 1) {
        if ((D_009E9778 == 0) && (D_009E9768 & 1)) {
            D_009E9768 &= ~1;
            D_009E9778 = 1;
        }
    } else if (k == 2) {
        D_009E9768 |= 1;
        if ((D_009E9778 == 0) && (D_009E9768 & 2)) {
            D_009E9768 &= ~2;
            D_009E9778 = 1;
        }
    } else {
        D_009E9768 |= 3;
    }
    if (D_009E9778) {
        soft_reset();
    }
    return 0;
}

/* 0x1A1C70 */
void game_variables_reset(void) {
    game_mode = 0;
    g_paused = 0;
    D_009E9770 = 0;
    D_009E9758 = 0;
    D_009E9750 = 0;
    D_009E9760 = 0;
    D_009BE4A0 = 0;
    D_009BE498 = 0;
    g_practice_side = 0;
    D_009BD590 = 0;
    g_command_play_mode = 0;
    D_009E95C8 = 0;
    menu_pages_forget();
    gallery_state_clear();
    command_play_clear();
    g_name_entry_wanted = 0;
    D_009BDA59 = 0;
}
