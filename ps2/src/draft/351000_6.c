/* 0x351000-0x351FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 g_task_count;
extern s32 g_network_area;
extern s8 *g_network_socket;
extern s8 *g_lobby_socket;
extern s8 *g_lobby_server;
extern s8 D_003D4420[];
extern s8 D_004054A8[];
extern s8 D_004054B8[];
extern s8 D_004054C0[];
extern s8 g_network_rival_side;
extern s8 D_009E94B0[];
extern s8 D_009E94B4[];
extern s8 D_009E94D0[];
extern s8 D_009E94D4[];
extern s8 D_009E9530[];
extern s8 D_009E9570[];
extern s8 D_01DDFF88[];
extern s8 D_01DE21D0[];
extern u8 g_network_side;
extern u8 g_own_level_free;
extern u8 g_own_level;
extern u8 g_rival_level;

extern s32 scePrintf(s8 *, s32);
extern s32 online_names_font_load();
extern s32 glyphs_from_sjis(s8 *, s8 *);
extern s32 glyphs_from_number(s8 *, u8);
extern s32 func_002EC430();
extern s32 func_002EDB98(s32);
extern s32 func_002EDBD8();
extern s32 func_002EDBE8(s32);
extern s32 network_socket_state();
extern s32 program_change_wait_set();
extern s32 task_set_next(s8 *);
extern void match_result_send();
extern void match_sync_start(void);
extern void match_sync_wait();
extern void match_reopen_socket_wait(void);
extern void network_setup_program_start(void);
extern void network_setup_program_wait();

/* 0x351A40 */
void match_sync_start(void) {
    g_task_count = 0;
    g_network_rival_side = !g_network_side;
    func_002EDBE8(0x1C20);
    scePrintf(D_004054A8, func_002EDBD8());
    func_002EDB98(2);
    online_names_font_load();
    glyphs_from_sjis(D_009E9530, D_009E9570);
    if (g_network_area != 0) {
        glyphs_from_sjis(D_009E94D0, D_004054B8);
        glyphs_from_number(D_009E94D4, g_own_level);
        glyphs_from_sjis(D_009E94B0, D_004054B8);
        glyphs_from_number(D_009E94B4, g_rival_level);
    } else {
        glyphs_from_sjis(D_009E94D0, D_004054C0);
        if (((s32)g_own_level_free > 0) && ((s32)g_own_level_free < 0x64)) {
            glyphs_from_number(D_009E94D4, g_own_level_free);
        }
        glyphs_from_sjis(D_009E94B0, D_004054C0);
        if (((s32)g_rival_level > 0) && ((s32)g_rival_level < 0x64)) {
            glyphs_from_number(D_009E94B4, g_rival_level);
        }
    }
    func_002EC430();
    task_set_next((s8 *)match_sync_wait);
}

/* 0x351F20 */
void match_reopen_socket_wait(void) {
    if (network_socket_state() == 1) {
        g_lobby_socket = D_01DDFF88;
        g_lobby_server = D_003D4420;
        g_network_socket = D_01DE21D0;
        task_set_next((s8 *)match_result_send);
    }
}

/* 0x351FD0 */
void network_setup_program_start(void) {
    program_change_wait_set();
    task_set_next((s8 *)network_setup_program_wait);
}
