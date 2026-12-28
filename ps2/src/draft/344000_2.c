/* 0x344000-0x344FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} PG_33F2C0;

extern PG_33F2C0 D_01DE42F8;
extern s32 g_network_state;
extern s32 g_task_shared;
extern s32 next_task;
extern s8 *D_003D3F80;
extern s8 D_004050A0[];
extern u16 D_01DDEAE0;
extern u16 g_texture_reads_count;
extern u16 g_task_count;
extern u8 g_network_rival_side;
extern u8 g_network_side;

extern s32 sound_play(s32, s32);
extern s32 pads_pressed(s32, s32, s32);
extern s32 glyphs_length(u16 *);
extern s32 func_002ED5E0(s32, u8, u16 *, s32);
extern s32 func_002ED718(s32, u16 *, s32, s32);
extern s32 network_pad_set(u16, u16);
extern s32 network_pads_exchange(u16 *);
extern s32 network_failure(s32);
extern s32 task_set_next(s32);
extern void task_set_with_next(void (*)(void), void (*)(void));
extern void func_001A8250(s8 *, s32, s8 *, s32);
extern void glyphs_large_draw(s32, s32, u16 *);
extern void glyphs_small_draw(s32, s32, u16 *);
extern void glyphs_small_draw_part(s32, s32, u16 *, s32);
extern void network_top_menu_open_slide(void);
extern void network_button_then_next(void);
extern void network_title_draw(u16, u16, u16 *);
extern void network_settings_list_done(void);
extern void network_settings_interfaces_get(void);
extern void network_card_error_find(void);
extern void network_settings_library_wait(void);

/* 0x3440D0 */
s32 network_pads_exchange(u16 *arg0) {
    if (g_network_state & 0xFE000000) {
        D_01DDEAE0 = *arg0;
        func_002ED718(0, &D_01DDEAE0, 2, 0);
        if (func_002ED5E0(0, g_network_side, &D_01DDEAE0, 2) != 0) {
            network_pad_set(D_01DDEAE0, g_network_side);
        }
        if (func_002ED5E0(0, g_network_rival_side, &D_01DDEAE0, 2) != 0) {
            network_pad_set(D_01DDEAE0, g_network_rival_side);
            g_texture_reads_count = 0;
        } else {
            g_texture_reads_count += 1;
            if ((s32)g_texture_reads_count >= 0x258) {
                network_failure(9);
            }
        }
        return 1;
    }
    return 0;
}

/* 0x3445C0 */
void network_button_then_next(void) {
    if (pads_pressed(3, 0, 0x2000) != 0) {
        sound_play(0x126, 0);
        task_set_next(next_task);
    }
}

/* 0x344720 */
void network_title_draw(u16 x, u16 y, u16 *s) {
    s32 n = glyphs_length(s);
    if (n <= 16) {
        glyphs_large_draw(x, y, s);
    } else if (n <= 32) {
        glyphs_small_draw(x, y, s);
    } else {
        glyphs_small_draw_part(x, y, s, 32);
        glyphs_small_draw(x, y + 16, s + 32);
    }
}

/* 0x344AD0 */
void network_settings_list_done(void) {
    D_01DE42F8.c = g_task_shared;
    if ((g_task_shared + (D_01DE42F8.a + D_01DE42F8.b)) == 0) {
        g_task_count = 0x24;
        task_set_with_next(network_card_error_find, network_top_menu_open_slide);
        return;
    }
    if (D_01DE42F8.a > 6) {
        D_01DE42F8.a = 6;
    }
    if (D_01DE42F8.b > 4) {
        D_01DE42F8.b = 4;
    }
    if (D_01DE42F8.c > 4) {
        D_01DE42F8.c = 4;
    }
    func_001A8250(D_004050A0, 0, D_003D3F80, D_01DE42F8.a);
    task_set_with_next(network_settings_library_wait, network_settings_interfaces_get);
}
