/* 0x174000-0x174FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 b0;
    u8 b1;
    s8 p2[0x16];
    s8 k[2][3];
} ST_1745F0;

extern s32 g_network_state;
extern u16 scene;
extern u8 g_name_entry_wanted[];
extern u8 g_player_states[];
extern u8 g_join_forbidden;
extern u8 g_active_pad;
extern u8 game_mode;

extern s32 side_credit_check(u8);
extern s32 pads_pressed(s32, s32, u16);
extern void func_0019F6F0(void *);
extern void func_0019F700(void *);
extern void sxCreditGetInfo(s32, void *);

/* 0x1745F0 */
s32 side_credit_check(u8 id) {
    ST_1745F0 st;
    s8 b[0x30];
    func_0019F6F0(&st);
    func_0019F700(b);
    if (st.b1 == 0) {
        sxCreditGetInfo(0, st.k[id]);
    } else {
        sxCreditGetInfo(id, st.k[id]);
    }
    if (((!(g_join_forbidden & (1 << id))) && (!(g_name_entry_wanted[id] & 3))) &&
        (((g_player_states[id] == 0) || (g_player_states[id] == 2)) || (scene == 0x303))) {
        if (game_mode == 14) {
            return pads_pressed(g_active_pad, 0, 8) != 0;
        }
        if (g_network_state) {
            return 0;
        }
        if (pads_pressed(id, 0, 8)) {
            return 5;
        }
    }
    return 0;
}
