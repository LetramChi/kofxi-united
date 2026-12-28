/* 0x355000-0x355FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[2];
    u8 ED2;
    u8 b;
    f32 ED4;
    u8 ED8;
    u8 ED9;
    u8 EDA;
    u8 EDB;
    s32 EDC;
    s32 EE0;
    s32 EE4;
    s32 EE8;
    s32 EEC;
    s32 EF0;
    s32 EF4;
    s32 EF8;
    u8 EFC;
    s8 c[3];
    u8 F00;
    s8 d;
    s16 F02;
    s8 e[6];
    s16 F0A;
    s16 F0C[2];
    s8 f[4];
    u8 F14;
    u8 F15;
    u8 F16;
} M_3543F0;
typedef struct {
    s8 p[7];
    u8 k;
    s8 q[4];
    u32 st;
    s8 a[20];
    u16 a1;
    u16 b1;
    s8 c[16];
    s32 x;
    s32 y;
    s8 d[0x11A];
    s16 z;
    s8 e[0xEC];
} T_354ED0;
typedef struct {
    u16 a;
    u16 b;
    s8 c[16];
    s32 x;
    s32 y;
    s8 r[0x22C];
} P_355D50;

extern M_3543F0 g_challenge;
extern P_355D50 D_009BDB74[];
extern T_354ED0 teams[];
extern s32 g_round_flags;
extern s32 g_challenge_events;
extern s32 g_challenge_count;
extern u8 g_player_side;
extern u8 g_challenge_step;
extern u8 D_01DFBED9;

extern s32 challenge_check_17(void);
extern s32 challenge_check_18(void);
extern void side_fighter(s32);

/* 0x355C40 */
s32 challenge_check_17(void) {
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.ED9 = 5;
        g_challenge.EF4 = 0;
        g_challenge.ED2++;
        break;
    case 1:
        g_challenge.EE8 = 8;
        side_fighter(g_player_side ^ 1);
        if (teams[g_player_side].st & 4) {
            g_challenge.EF4++;
            if (g_challenge.EF4 >= 5) {
                return 1;
            }
        }
        if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            return 2;
        }
        break;
    }
    return 0;
}

/* 0x355D50 */
s32 challenge_check_18(void) {
    switch (g_challenge_step) {
    case 0:
        D_01DFBED9 = 5;
        g_challenge_count = 0;
        g_challenge_step++;
        break;
    case 1:
        D_009BDB74[g_player_side].x = 0x230;
        D_009BDB74[g_player_side].y = 0xE0;
        side_fighter(g_player_side);
        if (g_challenge_events & 2) {
            g_challenge_events &= ~2;
            g_challenge_count++;
            if (g_challenge_count >= 5) {
                return 1;
            }
        }
        if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            return 2;
        }
        if (D_009BDB74[g_player_side].a + D_009BDB74[g_player_side].b >= 2) {
            return 2;
        }
        break;
    }
    return 0;
}
