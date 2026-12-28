/* 0x354000-0x354FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_challenge_rules;
extern s8 g_join_forbidden;
extern s8 g_challenge;
extern s8 D_01DFBEDA;
extern s8 D_01DFBF00;
extern s8 D_01DFBF14;
extern u8 g_player_side;
extern u8 g_challenge_step;
extern u8 game_mode;

extern s32 challenge_rival_team_pick();
extern s32 leader_voices_load();
extern s32 stage_effects_clear();
extern s32 pause_end();
extern s32 command_play_clear();
extern s32 challenge_state_retry();
extern s32 challenge_state_retry_all();
extern s32 challenge_round_won(void);
extern s32 challenge_life_hidden(void);
extern s32 task_set(s8 *);
extern void round_setup();
extern void challenge_retry(void);
extern void challenge_retry_all(void);
extern void challenge_check_02(void);

/* 0x3542B0 */
s32 challenge_life_hidden(void) {
    if ((game_mode == 7) && (g_challenge_rules & 0x8000)) {
        return 1;
    }
    return 0;
}

/* 0x3542F0 */
void challenge_retry(void) {
    stage_effects_clear();
    task_set((s8 *)round_setup);
    leader_voices_load();
    command_play_clear();
    challenge_state_retry();
    if (g_challenge == 0x13) {
        D_01DFBEDA = 0xC;
        challenge_rival_team_pick();
    }
    pause_end();
}

/* 0x354360 */
void challenge_retry_all(void) {
    stage_effects_clear();
    task_set((s8 *)round_setup);
    leader_voices_load();
    command_play_clear();
    challenge_state_retry_all();
    if (g_challenge == 0x13) {
        D_01DFBEDA = 0xC;
        challenge_rival_team_pick();
    }
    pause_end();
    g_join_forbidden = 1 << (g_player_side ^ 1);
}

/* 0x354BF0 */
void challenge_check_02(void) {
    switch (g_challenge_step) {
    case 0:
        D_01DFBF00 = 1;
        D_01DFBF14 = 0xC;
        g_challenge_step += 1;
        break;
    case 1:
        break;
    }
    challenge_round_won();
}
