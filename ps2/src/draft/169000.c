/* 0x169000-0x169FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[0xDC];
    u32 f;
} O_1692F0;

extern s32 g_special_list_sizes[];
extern s32 D_00362D34[];
extern s32 g_challenge_rules;
extern s8 *g_special_lists[];
extern s8 *D_00362CF4[];
extern s8 g_special_list_a[];
extern s8 g_special_list_b[];
extern u8 g_player_side;
extern u8 D_01DFBEDB;
extern u8 game_mode;

extern s32 special_move_entered(O_1692F0 *, s8 *, s32, s32);
extern s32 pad_of(s32);
extern u16 pad_pressed(s32);
extern u16 special_entered_state16(O_1692F0 *);
extern u16 special_entered_state8(O_1692F0 *);
extern u16 special_entered_state4(O_1692F0 *);
extern u16 special_entered_other(O_1692F0 *);
extern u8 direction_side(u16);

/* 0x1692F0 */
u16 special_entered_state16(O_1692F0 *o) {
    u16 k = pad_pressed(pad_of(o->f));
    u8 b;
    if (game_mode == 7 && (o->f & 0xC) >> 2 == g_player_side) {
        if (D_01DFBEDB) {
            k = 0;
        }
        if ((g_challenge_rules & 0x40000000) && (k & 1)) {
            k &= 0xFFFE;
        }
    }
    b = direction_side(k);
    if (k & 1) {
        return special_move_entered(o, g_special_lists[b], g_special_list_sizes[b], 0);
    }
    if (k & 2) {
        return special_move_entered(o, g_special_list_b, 5, 0);
    }
    return special_move_entered(o, g_special_list_a, 10, 0);
}

/* 0x169440 */
u16 special_entered_state8(O_1692F0 *o) {
    u16 k = pad_pressed(pad_of(o->f));
    u8 b;
    if (game_mode == 7 && (o->f & 0xC) >> 2 == g_player_side) {
        if (D_01DFBEDB) {
            k = 0;
        }
        if ((g_challenge_rules & 0x40000000) && (k & 1)) {
            k &= 0xFFFE;
        }
    }
    b = direction_side(k);
    if (k & 1) {
        return special_move_entered(o, g_special_lists[b], g_special_list_sizes[b], 0);
    }
    if (k & 2) {
        return special_move_entered(o, g_special_list_b, 5, 0);
    }
    return special_move_entered(o, g_special_list_a, 10, 0);
}

/* 0x169590 */
u16 special_entered_state4(O_1692F0 *o) {
    u16 k = pad_pressed(pad_of(o->f));
    u8 b;
    if (game_mode == 7 && (o->f & 0xC) >> 2 == g_player_side) {
        if (D_01DFBEDB) {
            k = 0;
        }
        if ((g_challenge_rules & 0x40000000) && (k & 1)) {
            k &= 0xFFFE;
        }
    }
    b = direction_side(k);
    if (k & 1) {
        return special_move_entered(o, D_00362CF4[b], D_00362D34[b], 0);
    }
    if (k & 2) {
        return special_move_entered(o, g_special_list_b, 5, 0);
    }
    return special_move_entered(o, g_special_list_a, 10, 0);
}

/* 0x169850 */
u16 special_entered_other(O_1692F0 *o) {
    u16 k = pad_pressed(pad_of(o->f));
    u8 b;
    if (game_mode == 7 && (o->f & 0xC) >> 2 == g_player_side) {
        if (D_01DFBEDB) {
            k = 0;
        }
        if ((g_challenge_rules & 0x40000000) && (k & 1)) {
            k &= 0xFFFE;
        }
    }
    b = direction_side(k);
    if (k & 1) {
        return special_move_entered(o, g_special_lists[b], g_special_list_sizes[b], 0);
    }
    if (k & 2) {
        return special_move_entered(o, g_special_list_b, 5, 0);
    }
    return special_move_entered(o, g_special_list_a, 10, 0);
}
