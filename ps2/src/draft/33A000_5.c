/* 0x33A000-0x33AFFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    s8 chr;
    u8 b[30];
} M_33AE30;
typedef struct {
    s8 p[3];
    s8 last;
    s8 q[0x148];
    M_33AE30 m[7];
    u8 r[0x1C];
} T_33AE30;
typedef struct {
    u8 a;
    s16 b;
    s8 *c;
    s32 d;
} X_33AE30;

extern T_33AE30 teams[];
extern X_33AE30 g_command_plays[];
extern s32 D_009BD590;
extern s32 g_round_flags;
extern s8 D_009CB290[][49][1202];
extern u32 g_frame_count;
extern u8 g_scene_ending;
extern u8 g_practice_control;
extern u8 D_009CB242;
extern u8 g_command_play_mode;
extern u8 g_pause_side;
extern u8 g_paused;
extern u8 g_practice_side;
extern u8 D_01DFBEDB;
extern u8 game_mode;
extern u8 sides_in_play;

extern s8 pads_pressed(s32, s32, s16);
extern void pause_menu_open(void);
extern void pause_check(void);
extern void command_record_frame(s32);

/* 0x33AE30 */
void pause_check(void) {
    s8 n;
    switch (game_mode) {
    case 13:
        return;
    }
    if (g_paused) {
        return;
    }
    if (g_scene_ending == 0xFF) {
        return;
    }
    if (g_round_flags & 4) {
        if (g_round_flags & 0x20180) {
            return;
        }
        if (game_mode != 8) {
            if ((game_mode == 7) && D_01DFBEDB) {
                return;
            }
            for (n = 0; n < 2; n++) {
                if ((sides_in_play & (1 << n)) && pads_pressed(n, 0, 1)) {
                    g_command_play_mode = (n) ? (2) : (1);
                    pause_menu_open();
                    break;
                }
            }
            return;
        } else if (game_mode == 8) {
            switch (g_practice_control) {
            case 0:
                if (pads_pressed(g_practice_side, 0, 1)) {
                    command_record_frame(g_practice_side);
                }
                break;
            case 1:
                if (pads_pressed(0, 0, 1)) {
                    if (g_command_play_mode == 9) {
                        if (g_pause_side == 0) {
                            command_record_frame(0);
                        }
                    } else {
                        command_record_frame(0);
                    }
                }
                if (pads_pressed(1, 0, 1)) {
                    if (g_command_play_mode == 9) {
                        if (g_pause_side == 1) {
                            command_record_frame(1);
                        }
                    } else {
                        command_record_frame(1);
                    }
                }
                break;
            case 2:
                break;
            }
            if (g_command_play_mode == 9) {
                return;
            }
            if (g_practice_control) {
                return;
            }
            if (D_009CB242 != 7) {
                return;
            }
            if (g_paused) {
                return;
            }
            switch (D_009BD590) {
            case 0:
                break;
            default:
                return;
            }
            if (g_frame_count & 0x7F) {
                return;
            }
            n = g_practice_side ^ 1;
            if (g_command_plays[n].a) {
                return;
            }
            g_command_plays[n].a = 3;
            g_command_plays[n].b = 0;
            g_command_plays[n].c = D_009CB290[n][teams[n].m[teams[n].last].chr];
        }
    }
}
