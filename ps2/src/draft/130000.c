/* 0x130000-0x130FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 k;
    u8 z;
} BB_130B80;

extern BB_130B80 g_setting_switches;
extern s32 D_009BDA10;
extern u8 g_stage_chosen;
extern u8 D_0092F35A;
extern u8 g_game_settings;
extern u8 D_0092F35C;
extern u8 D_0092F35D;
extern u8 g_stage_number;
extern u8 g_story_step;
extern u8 D_009BDA98;
extern u8 g_sides_count;
extern u8 g_options_game;
extern u8 D_009CB273;
extern u8 D_009CB274;
extern u8 game_mode;

extern s32 network_rule_setting(void);
extern void hidden_characters_by_play_time(s32);
extern void rival_teams_pick(s32);
extern void select_begin_mode(s32);
extern void new_game_start(void);
extern void stage_order_pick(void);
extern void object_set_function(void (*)(void), s32);
extern void scene_number_set(s32);
extern void join_forbid(void);
extern void players_give_records(void);
extern void njSetBackColor(s32, s32, s32);

/* 0x130B80 */
void select_begin_mode(s32 k) {
    players_give_records();
    join_forbid();
    D_009BDA98 = 0;
    g_sides_count = 2;
    g_stage_chosen = 0;
    g_story_step = 0;
    g_stage_number = 0;
    D_009BDA10 = 0;
    g_setting_switches.k |= 4;
    switch (game_mode) {
    case 0:
    case 1:
        D_0092F35A = 0;
        g_game_settings = g_options_game;
        D_0092F35C = D_009CB273;
        break;
    case 8:
        D_0092F35A = 0;
        g_game_settings = g_options_game;
        D_0092F35C = D_009CB273;
        break;
    case 2:
    case 3:
        D_0092F35A = 1;
        g_game_settings = g_options_game;
        D_0092F35D = D_009CB274;
        D_0092F35C = D_009CB273;
        break;
    case 4:
    case 5:
        D_0092F35A = 2;
        g_game_settings = g_options_game;
        D_0092F35C = D_009CB273;
        break;
    case 6:
    case 14:
        g_setting_switches.k &= ~4;
        D_0092F35A = 3;
        g_game_settings = g_options_game;
        D_0092F35C = 0;
        break;
    case 13:
        switch (network_rule_setting()) {
        case 0:
        case 1:
            D_0092F35A = 0;
            g_game_settings = 1;
            D_0092F35C = 1;
            break;
        case 2:
            D_0092F35A = 0;
            g_game_settings = 0;
            D_0092F35C = 1;
            break;
        case 3:
            D_0092F35A = 2;
            g_game_settings = 0;
            D_0092F35C = 1;
            break;
        case 4:
            D_0092F35A = 1;
            g_game_settings = 0;
            D_0092F35D = 1;
            D_0092F35C = 1;
            break;
        }
        break;
    }
    stage_order_pick();
    rival_teams_pick(0);
    hidden_characters_by_play_time(1);
    njSetBackColor(0, 0, 0);
    scene_number_set(0x300);
    object_set_function(new_game_start, k);
}
