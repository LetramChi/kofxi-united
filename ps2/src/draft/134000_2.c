/* 0x134000-0x134FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
    s8 b7;
    s8 p8[8];
    u8 b10;
    s8 p11[15];
} MEMB_134970;
typedef struct {
    u8 b0;
    u8 on_floor;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 members;
    s8 p6[4];
    u8 played_by;
    s8 pB[0x1D];
    u8 order[3];
    s8 p2B[0x19];
    s32 score;
    s32 combo_bonus;
    s32 score_total;
    u8 b50;
    s8 p51[0xFB];
    MEMB_134970 m[3];
    s8 p1AC[0x9C];
} TT_134970;
typedef struct {
    u8 a;
    u8 b;
} PRE_134970;
typedef struct {
    u8 n[6][3];
} ORD_134970;
typedef struct {
    s8 p0[0x2C];
    u8 b2C;
    u8 b2D[3];
    u8 b30;
} LNK_134970;

extern LNK_134970 g_challenge;
extern PRE_134970 D_00415AE0[][4][3];
extern TT_134970 teams[];
extern s8 g_team_lists[][3];
extern s8 g_stage_number;
extern s8 g_story_step;
extern u8 D_0092F35A;
extern u8 g_sides_count;
extern u8 game_mode;

extern f32 njRandom(void);
extern s32 character_not_allowed(s32, u16, s32);
extern s32 color_from_buttons(s32);
extern u8 color_not_taken(s32, u8);
extern void cpu_leaders_and_order_pick(void);
extern void team_debug_set(s32, s16);
extern void cpu_character_deck_start(s32);
extern void voice_reads_reset(void);
extern void combo_moves_clear(s32);

/* 0x134970 */
void cpu_leaders_and_order_pick(void) {
    u8 order[6][3] = {{0, 1, 2}, {0, 2, 1}, {1, 0, 2}, {1, 2, 0}, {2, 0, 1}, {2, 1, 0}};
    s32 j2;
    s32 i;
    s32 j;
    s8 p;
    MEMB_134970 *m;
    u16 c;
    u8 r;
    s32 ch;
    s32 k;
    u8 c2;
    for (i = 0; i < g_sides_count; i++) {
        if ((1 == teams[i].played_by) && (!(teams[i].b50 & 8))) {
            p = 11.0f * njRandom();
            for (j = 0; j < 3; j++) {
                m = &teams[i].m[j];
                switch (m->b0) {
                case 0:
                    break;
                case 1:
                    do {
                        c = 48.0f * njRandom();
                    } while (character_not_allowed(i, c, 1));
                    m->b4 = c;
                    break;
                case 2:
                    m->b4 = g_team_lists[p][j];
                    break;
                }
            }
        }
    }
    for (i = 0; i < g_sides_count; i++) {
        switch (teams[i].played_by) {
        case 1:
            if (teams[i].members == 1) {
                teams[i].m[1].b4 = teams[i].m[0].b4;
                teams[i].m[2].b4 = teams[i].m[0].b4;
            }
            if (((teams[i].b50 & 2) && (D_0092F35A == 0)) && (teams[i].b2 & 1)) {
                teams[i].on_floor = teams[i].members * njRandom();
            }
            break;
        case 2:
        default:
            switch (g_story_step) {
            case 1:
                teams[i].members = 1;
                team_debug_set(i, 0x21);
                break;
            case 2:
                teams[i].members = 1;
                team_debug_set(i, 0x22);
                break;
            case 3:
                teams[i].members = 1;
                team_debug_set(i, 0x23);
                break;
            case 4:
                teams[i].members = 1;
                team_debug_set(i, 0x24);
                break;
            case 5:
                teams[i].members = 1;
                team_debug_set(i, 0x25);
                break;
            case 6:
                teams[i].members = 1;
                team_debug_set(i, 0x26);
                break;
            case 7:
                teams[i].members = 1;
                team_debug_set(i, 0x27);
                break;
            case 0:
            default:
                if (game_mode == 13) {
                    break;
                }
                if (D_0092F35A == 1) {
                    if ((game_mode == 7) && (g_challenge.b2C != 0xFF)) {
                        if (g_challenge.b2C == 0xF0) {
                            teams[i].members = 3;
                            D_0092F35A = 0;
                        } else {
                            teams[i].members = 1;
                            r = g_challenge.b2C;
                            team_debug_set(i, r);
                            break;
                        }
                    } else {
                        teams[i].members = 1;
                        team_debug_set(i, D_00415AE0[g_stage_number][i][(u8)(3.0f * njRandom())].a);
                        break;
                    }
                } else if (D_0092F35A == 3) {
                    if ((game_mode == 7) && (g_challenge.b2C != 0xFF)) {
                        teams[i].members = 1;
                        team_debug_set(i, g_challenge.b2C);
                    } else {
                        teams[i].members = 1;
                        cpu_character_deck_start(i);
                    }
                    break;
                } else {
                    teams[i].members = 3;
                    if (D_0092F35A == 0) {
                        if ((game_mode == 7) && (g_challenge.b2C != 0xFF)) {
                            if (g_challenge.b30 == 1) {
                                teams[i].members = 1;
                                if (g_challenge.b2C == 0xFE) {
                                    team_debug_set(i, D_00415AE0[g_stage_number][i][(u8)(3.0f * njRandom())].a);
                                } else {
                                    team_debug_set(i, g_challenge.b2C);
                                }
                            } else {
                                teams[i].on_floor = 0;
                                for (j = 0; j < 3; j++) {
                                    teams[i].m[j].b4 = (teams[i].m[j].b5 = 0xFF);
                                }
                                for (j2 = 0; j2 < 3; j2++) {
                                    m = &teams[i].m[j2];
                                    m->b0 = 0;
                                    m->b5 = 0xFF;
                                    ch = g_challenge.b2D[j2];
                                    r = color_not_taken(ch, color_from_buttons(0x100));
                                    m->b4 = ch;
                                    m->b5 = r;
                                    m->b6 = r;
                                }
                                teams[i].played_by = 2;
                                teams[i].score = 0;
                                teams[i].combo_bonus = 0;
                                teams[i].score_total = 0;
                                combo_moves_clear(i);
                            }
                            break;
                        }
                        teams[i].on_floor = teams[i].members * njRandom();
                    } else {
                        teams[i].on_floor = 0xFF;
                    }
                }
                for (j = 0; j < 3; j++) {
                    teams[i].m[j].b4 = (teams[i].m[j].b5 = 0xFF);
                }
                for (j = 0; j < 3; j++) {
                    m = &teams[i].m[j];
                    m->b0 = 0;
                    m->b5 = 0xFF;
                    ch = D_00415AE0[g_stage_number][i][j].a;
                    r = color_not_taken(ch, color_from_buttons(0x100));
                    m->b4 = ch;
                    m->b5 = r;
                    m->b6 = r;
                }
                break;
            }
            teams[i].played_by = 2;
            teams[i].score = 0;
            teams[i].combo_bonus = 0;
            teams[i].score_total = 0;
            combo_moves_clear(i);
            break;
        }
    }
    for (i = 0; i < g_sides_count; i++) {
        switch (teams[i].played_by) {
        case 1:
            if (!D_0092F35A) {
                teams[i].on_floor = 0;
            } else {
                teams[i].on_floor = 0xFF;
            }
            break;
        case 2:
            if (D_0092F35A == 0) {
                teams[i].on_floor = teams[i].members * njRandom();
            } else {
                teams[i].on_floor = 0xFF;
            }
            break;
        }
    }
    for (i = 0; i < g_sides_count; i++) {
        switch (teams[i].played_by) {
        case 1:
            teams[i].order[0] = 0;
            teams[i].order[1] = 1;
            teams[i].order[2] = 2;
            teams[i].m[0].b10 = 0;
            teams[i].m[1].b10 = 1;
            teams[i].m[2].b10 = 2;
            break;
        case 2:
            if (teams[i].members != 1) {
                k = ((s32)(6.0f * (6.0f * njRandom()))) % 6;
            } else {
                k = 0;
            }
            teams[i].order[0] = order[k][0];
            teams[i].m[order[k][0]].b10 = 0;
            teams[i].order[1] = order[k][1];
            teams[i].m[order[k][1]].b10 = 1;
            c2 = order[k][2];
            teams[i].order[2] = c2;
            teams[i].m[c2].b10 = 2;
            break;
        }
    }
    for (i = 0; i < g_sides_count; i++) {
        for (j = 0; j < 3; j++) {
            teams[i].m[j].b1 = teams[i].m[j].b4;
            teams[i].m[j].b2 = teams[i].m[j].b5;
            teams[i].m[j].b3 = teams[i].m[j].b6;
        }
    }
    voice_reads_reset();
}
