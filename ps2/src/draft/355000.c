/* 0x355000-0x355FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u32 st;
    s8 a[20];
    u16 a1;
    u16 b1;
    s8 c[16];
    s32 x;
    s32 y;
    s8 b[0x214];
} P_354F80;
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

extern M_3543F0 g_challenge;
extern P_354F80 D_009BDB5C[];
extern T_354ED0 teams[];
extern s16 g_round_timer;
extern s16 D_009BDA62;
extern s16 D_009BDA64;
extern s32 g_round_flags;
extern s32 g_challenge_events;
extern s32 g_challenge_rules;
extern s32 g_challenge_count;
extern u16 scene;
extern u8 g_player_side;
extern u8 g_challenge_step;
extern u8 D_01DFBED9;
extern u8 D_01DFBF15;
extern u8 D_01DFBF16;

extern s32 side_fighter(s32);
extern s32 round_winner(void);
extern s32 challenge_check_08(void);
extern s32 challenge_check_09(void);
extern s32 challenge_check_10(void);
extern s32 challenge_check_11(void);
extern s32 challenge_check_12(void);
extern s32 challenge_check_13(void);
extern s32 challenge_check_14(void);
extern s32 challenge_check_15(void);
extern s32 challenge_check_16(void);

/* 0x3550B0 */
s32 challenge_check_08(void) {
    s32 i;
    switch (g_challenge_step) {
    case 0:
        D_01DFBF15 = 7;
        D_01DFBF16 = 4;
        D_01DFBED9 = 10;
        g_challenge_count = 0;
        g_challenge_step++;
        break;
    case 1:
        i = g_player_side;
        D_009BDB5C[i].y = 0xE0;
        D_009BDB5C[i].x = 0x230;
        if (g_challenge_events & 4) {
            g_challenge_events &= ~4;
            g_challenge_count++;
            if (g_challenge_count >= 10) {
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

/* 0x3551E0 */
s32 challenge_check_09(void) {
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.EE4 |= 0x200000;
        g_challenge.EF4 = 0;
        g_challenge.EDA = 3;
        g_challenge.ED2++;
        break;
    case 1:
        if (g_round_flags & 0x80) {
            if (g_player_side == round_winner()) {
                return --g_challenge.EDA == 0 ? 1 : 0;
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

/* 0x3552C0 */
s32 challenge_check_10(void) {
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.F15 = 7;
        g_challenge.F16 = 4;
        g_challenge.EE4 |= 0x400;
        g_challenge.EE4 |= 0x40;
        g_challenge.EE8 = 8;
        g_challenge.F0A = 30;
        g_challenge.F14 = 0x8F;
        g_challenge.F0C[g_player_side] = 22;
        g_challenge.ED2++;
        break;
    case 1:
        if (scene == 0x303) {
            g_challenge.ED2++;
        }
        break;
    case 2:
        if (g_round_flags & 0x40000) {
            g_challenge.F02 = 0x100;
            return 1;
        }
        if (g_round_flags & 0x80) {
            return 2;
        }
        break;
    }
    return 0;
}

/* 0x3553F0 */
s32 challenge_check_11(void) {
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.ED9 = 5;
        g_challenge.EF4 = 0;
        g_challenge.ED2++;
        break;
    case 1:
        teams[g_player_side].y = 0xE0;
        teams[g_player_side].x = 0x230;
        if (side_fighter(g_player_side) == 0) {
            return 0;
        }
        if (teams[g_player_side].st & 0x80) {
            g_challenge.EDC |= 0x10;
            g_challenge.EF4++;
            if (g_challenge.EF4 >= 5) {
                g_challenge.ED2++;
                return 1;
            }
        }
        if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            g_challenge.ED2++;
            return 2;
        }
        if (teams[g_player_side].a1 + teams[g_player_side].b1 >= 2) {
            g_challenge.ED2++;
            return 2;
        }
        break;
    }
    return 0;
}

/* 0x3555C0 */
s32 challenge_check_12(void) {
    s32 i;
    switch (g_challenge_step) {
    case 0:
        D_01DFBED9 = 5;
        g_challenge_count = 0;
        g_challenge_step++;
        break;
    case 1:
        i = g_player_side;
        D_009BDB5C[i].y = 0xE0;
        D_009BDB5C[i].x = 0x230;
        if (D_009BDB5C[i].st & 0x100) {
            g_challenge_events |= 0x20;
            g_challenge_count++;
            if (g_challenge_count >= 5) {
                g_challenge_step++;
                return 1;
            }
        }
        if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            g_challenge_step++;
            return 2;
        }
        if (D_009BDB5C[i].a1 + D_009BDB5C[i].b1 >= 2) {
            g_challenge_step++;
            return 2;
        }
        break;
    }
    return 0;
}

/* 0x355740 */
s32 challenge_check_13(void) {
    s32 i;
    switch (g_challenge_step) {
    case 0:
        g_challenge_step++;
        break;
    case 1:
        i = g_player_side;
        teams[i].y = 0xE0;
        teams[i].x = 0x230;
        if (teams[i].st & 8) {
            g_challenge_events |= 0x2000;
            g_challenge_step++;
            if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
                return 1;
            }
        }
        if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            return 2;
        }
        break;
    case 2:
        if (g_challenge_events == 0) {
            return 1;
        }
        if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            return 1;
        }
        break;
    }
    return 0;
}

/* 0x3558B0 */
s32 challenge_check_14(void) {
    s32 i;
    switch (g_challenge_step) {
    case 0:
        g_challenge_step++;
        break;
    case 1:
        i = g_player_side;
        teams[i].y = 0xE0;
        teams[i].x = 0x230;
        if (teams[i].st & 16) {
            g_challenge_events |= 0x4000;
            g_challenge_step++;
            if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
                return 1;
            }
        }
        if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            return 2;
        }
        break;
    case 2:
        if (g_challenge_events == 0) {
            return 1;
        }
        if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            return 1;
        }
        break;
    }
    return 0;
}

/* 0x355A20 */
s32 challenge_check_15(void) {
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.EE4 |= 0x1000;
        g_challenge.EE4 |= 0x40;
        g_challenge.EE8 = 8;
        g_challenge.F14 = 0x8F;
        g_challenge.ED9 = 10;
        g_challenge.ED2++;
        break;
    case 1:
        if (g_challenge.EDC & 0x10000) {
            g_challenge.EDC &= ~0x10000;
            g_challenge.EF4++;
            if (g_challenge.EF4 >= 10) {
                g_challenge.F02 = 0x800;
                g_challenge.ED2 = 0xFF;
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

/* 0x355B40 */
s32 challenge_check_16(void) {
    switch (g_challenge_step) {
    case 0:
        D_01DFBF15 = 6;
        D_01DFBF16 = 5;
        g_challenge_step++;
        break;
    case 1:
        g_round_timer = 99;
        D_009BDA64 = 90;
        D_009BDA62 = 90;
        g_challenge_step++;
        break;
    case 2:
        g_challenge_rules |= 0x8000;
        if (g_round_flags & 0x40000) {
            return g_player_side == round_winner() ? 1 : 2;
        }
        if (g_round_flags & 0x80) {
            return 2;
        }
        break;
    }
    return 0;
}
