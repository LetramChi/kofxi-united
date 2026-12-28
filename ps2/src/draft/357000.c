/* 0x357000-0x357FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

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
    s8 a[8];
    s16 h;
    s8 b[22];
} MM_3543F0;
typedef struct {
    s8 a[3];
    u8 cur;
    s8 b[3];
    u8 k;
    s8 c[0x30];
    s32 x;
    s32 y;
    s8 d[0xC0];
    s32 p;
    s32 q;
    s8 e[0x44];
    MM_3543F0 m[7];
    s8 r[0x1C];
} T_3543F0;
typedef struct {
    s8 a[0x28C];
    s8 v[0x210];
    s32 f;
    s8 c[0x50];
    u8 g;
} O_356E10;

extern M_3543F0 g_challenge;
extern T_3543F0 teams[];
extern s16 D_01DFBF02;
extern s16 D_01DFBF0A;
extern s32 g_round_flags;
extern s32 D_01DFBEEC;
extern s32 D_01DFBEF0;
extern u16 g_unlocks_new;
extern u16 save_unlock_mask;
extern u8 g_player_side;
extern u8 g_challenge_step;
extern u8 D_01DFBF00;
extern u8 D_01DFBF15;
extern u8 D_01DFBF16;

extern O_356E10 *side_fighter(s32);
extern s32 round_winner(void);
extern s32 challenge_check_31(void);
extern s32 challenge_check_33(void);
extern s32 challenge_check_34(void);
extern s32 challenge_check_35(void);
extern s32 challenge_check_40(void);
extern void unlock_ask(u16);
extern void unlock_ask_all(void);

/* 0x357030 */
s32 challenge_check_31(void) {
    s32 k;
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.F00 = 1;
        g_challenge.F14 = 0x40;
        g_challenge.EE4 |= 0x1000000;
        g_challenge.EE8 |= 1;
        k = g_player_side;
        g_challenge.F0C[k ^ 1] = 0x38;
        g_challenge.F0C[k] = 0x21;
        g_challenge.ED2++;
        break;
    case 1:
        if (side_fighter(g_player_side ^ 1)->g & 0x80) {
            return 1;
        }
        k = teams[g_player_side ^ 1].cur;
        if (teams[g_player_side].k == 0) {
            teams[g_player_side ^ 1].m[k].h = 0x38;
        }
        teams[g_player_side].x = 0x230;
        teams[g_player_side].y = 0xE0;
        if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            return 2;
        }
        break;
    }
    return 0;
}

/* 0x357390 */
s32 challenge_check_33(void) {
    switch (g_challenge_step) {
    case 0:
        D_01DFBF0A = -1;
        g_challenge_step++;
        break;
    }
    if (g_round_flags & 0x80) {
        return g_player_side == round_winner() ? 1 : 2;
    }
    if (g_round_flags & 0x40000) {
        return 2;
    }
    return 0;
}

/* 0x357420 */
s32 challenge_check_34(void) {
    s32 k;
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.F00 = 1;
        g_challenge.EE8 |= 2;
        g_challenge.EE4 |= 0x1000000;
        k = g_player_side;
        g_challenge.F0C[k ^ 1] = 0x59;
        g_challenge.F0C[k] = 0x21;
        g_challenge.ED2++;
        break;
    case 1:
        if (side_fighter(g_player_side ^ 1)->g & 0x80) {
            return 1;
        }
        k = teams[g_player_side ^ 1].cur;
        if (teams[g_player_side].k == 0) {
            teams[g_player_side ^ 1].m[k].h = 0x59;
        }
        teams[g_player_side].x = 0x230;
        teams[g_player_side].y = 0xE0;
        if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            return 2;
        }
        break;
    }
    return 0;
}

/* 0x3575D0 */
s32 challenge_check_35(void) {
    switch (g_challenge_step) {
    case 0:
        D_01DFBF15 = 7;
        D_01DFBF16 = 7;
        D_01DFBF00 = 1;
        D_01DFBEEC = 3;
        D_01DFBEF0 = 3;
        g_challenge_step++;
        break;
    }
    if (g_round_flags & 0x80) {
        if (g_player_side == round_winner()) {
            D_01DFBF02 = 0x200;
            return 1;
        }
        return 2;
    }
    if (g_round_flags & 0x40000) {
        return 2;
    }
    return 0;
}

/* 0x357DC0 */
s32 challenge_check_40(void) {
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.EE4 |= 0x800;
        g_challenge.EE4 |= 0x8000000;
        g_challenge.EE8 = 12;
        g_challenge.F0C[g_player_side] = 0x38;
        g_challenge.ED2++;
        break;
    case 1:
        if (g_round_flags & 0x80) {
            if (g_player_side == round_winner()) {
                g_challenge.F02 = 0x400;
                return 1;
            }
            return 2;
        }
        if (g_round_flags & 0x40000) {
            return 2;
        }
        break;
    }
    return 0;
}

/* 0x357EC0 */
void unlock_ask(u16 arg0) {
    if (!(save_unlock_mask & arg0)) {
        g_unlocks_new |= arg0;
    }
}

/* 0x357F00 */
void unlock_ask_all(void) {
    u16 m = 0x3FFF;
    m ^= save_unlock_mask;
    g_unlocks_new |= m & 0x3FFF;
}
