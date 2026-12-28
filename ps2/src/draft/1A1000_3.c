/* 0x1A1000-0x1A1FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u64 FBP : 9;
    u64 r : 55;
} FR_1A0F90;

extern FR_1A0F90 D_009BE6C8;
extern FR_1A0F90 D_009BE6F0;
extern FR_1A0F90 D_009BE700;
extern FR_1A0F90 D_009BE7F0;
extern s32 g_frame_start;
extern s32 g_frame_count;
extern s32 D_009BE470;
extern s32 D_009BE490;
extern s32 D_009BE498;
extern s32 D_009BE680;
extern s32 g_dma_gif;
extern s8 D_003DF380[];
extern s8 D_003DF3B8[];
extern s8 D_003DF3C8[];
extern s8 D_003DF3D8[];
extern s8 D_003DF3E0[];
extern s8 D_003DF3E8[];
extern s8 D_003DF3F0[];
extern s8 D_009BE690[];
extern u64 D_009BE790;
extern u64 D_009BE880;

extern s32 sceGsResetPath();
extern s32 sceGsSwapDBuffDc(void *, s32);
extern s32 sceGsSyncV(s32);
extern s32 sceDmaGetChan(s32);
extern s32 sceDmaReset(s32);
extern s32 sceDevVu0Reset();
extern s32 sceDevGifReset();
extern s32 soft_reset_check(void);
extern s32 game_variables_reset();
extern s32 progressive_buttons(void);
extern s32 printf(s8 *, ...);
extern s32 strcmp(s8 *, s8 *);
extern s32 syTmrGetCount(void);
extern void sceGsResetGraph(s32, s32, s32, s32);
extern void sceGsSetDefDBuffDc(void *, s32, s32, s32, s32, s32, s32);
extern void sceGsSyncPath(s32, s32);
extern void ps2_FlushCache(s32);
extern void sceCdReadClock(s32 *);
extern void game_srand(s32);
extern void sound_drivers_start(void);
extern void gs_environment_make(void);
extern void gs_environment_effects_make(s16);
extern void gs_environment_effects_make_2(s16);
extern void sound_threads_start(void);
extern void game_main(s32, s8 **);
extern void hardware_reset(void);
extern void screen_position_apply(void);
extern void pads_ports_open(void);
extern void pads_poll(void);
extern void heap_reset(void);
extern void func_001A5908(s32);
extern void blend_mode_mix(void);
extern void screen_picture_packet_make(void);
extern void character_palettes_load(void);
extern void menu_layers_frame(void);
extern void card_screen_draw(void);
extern void menu_quads_frame(void);
extern void scene3d_frame(void);
extern void command_list_file_load(void);
extern void command_list_draw(void);
extern void draw_list_sort_and_draw(void);
extern void back_color_draw(void);
extern void fixed_font_draw(void);
extern void game_frame(void);
extern void file_slots_clear_all(void);
extern void network_state_clear(void);
extern void lobby_packets_receive(void);
extern void gs_set_mode(void);
extern void iop_load_modules(void);
extern void main_loop_tail(s32);
extern void mc_init(void);
extern void progressive_check(void);

/* 0x1A1600 */
void game_main(s32 argc, s8 **argv) {
    s32 t[2];
    s32 i;
    printf(D_003DF3B8);
    gs_environment_make();
    sceCdReadClock(t);
    game_srand(t[0] / 256);
    func_001A5908(2);
    *((volatile s32 *)0x10000010) = 0x83;
    *((volatile s32 *)0x10000000) = 0;
    printf(D_003DF3C8);
    for (i = 0; i < argc; i++) {
        printf(D_003DF3D8, i, argv[i]);
    }
    D_009BE470 = 0;
    if (argc > 1) {
        if (strcmp(argv[1], D_003DF3E0) == 0) {
            D_009BE470 = 1;
        }
        if (!strcmp(argv[1], D_003DF3E8)) {
            D_009BE470 = 2;
        }
    }
    hardware_reset();
    iop_load_modules();
    g_dma_gif = sceDmaGetChan(2);
    sceGsResetGraph(0, 1, 2, 0);
    sceGsSetDefDBuffDc(D_009BE690, 0, 640, 448, 1, 0x30, 1);
    D_009BE6C8.FBP = 0x8C;
    D_009BE6F0.FBP = 0x8C;
    D_009BE700.FBP = 0x118;
    D_009BE7F0.FBP = 0x118;
    D_009BE880 = (D_009BE790 = ((((0 << 8) | 0) | (0 << 16)) | (((u64)0x80) << 24)) | (((u64)0x3F800000) << 32));
    heap_reset();
    blend_mode_mix();
    pads_ports_open();
    D_009BE680 = 0;
    sound_threads_start();
    sound_drivers_start();
    while (sceGsSyncV(0) == 0)
        ;
    if (D_009BE470) {
        if (strcmp(argv[2], D_003DF3F0) == 0) {
            gs_set_mode();
        }
    } else {
        while (progressive_buttons()) {
            sceGsSyncV(0);
            ps2_FlushCache(0);
            sceGsSyncPath(0, 0);
        }
    }
    screen_picture_packet_make();
    progressive_check();
    g_frame_start = syTmrGetCount();
    D_009BE680 = 0;
    network_state_clear();
    character_palettes_load();
    mc_init();
    command_list_file_load();
    file_slots_clear_all();
    while (sceGsSyncV(0) == 0)
        ;
    for (;; *((volatile s32 *)0x10000000)) {
        do {
            pads_poll();
            lobby_packets_receive();
        } while (soft_reset_check());
        g_frame_count++;
        g_frame_start = syTmrGetCount();
        game_frame();
        while (D_009BE498) {
            sceGsSyncV(0);
            pads_poll();
            D_009BE498--;
        }
        sceGsSyncV(0);
        screen_position_apply();
        ps2_FlushCache(0);
        ps2_FlushCache(0);
        sceGsSyncPath(0, 0);
        if (sceGsSwapDBuffDc(D_009BE690, D_009BE680)) {
            printf(D_003DF380);
        }
        sceGsSyncPath(0, 0);
        back_color_draw();
        gs_environment_effects_make_2(D_009BE680 & 1);
        scene3d_frame();
        gs_environment_effects_make(D_009BE680 & 1);
        draw_list_sort_and_draw();
        fixed_font_draw();
        menu_layers_frame();
        menu_quads_frame();
        card_screen_draw();
        command_list_draw();
        main_loop_tail(D_009BE680 & 1);
        D_009BE680++;
        D_009BE490 ^= 1;
    }
}

/* 0x1A1D10 */
void hardware_reset(void) {
    sceDevGifReset();
    sceDevVu0Reset();
    sceGsResetPath();
    sceDmaReset(1);
    game_variables_reset();
}
