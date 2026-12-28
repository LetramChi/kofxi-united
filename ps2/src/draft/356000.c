/* 0x356000-0x356FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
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
    s16 v;
    s8 r[0x246];
} P_3568C0;

extern M_3543F0 g_challenge;
extern P_3568C0 D_009BDCA4[];
extern T_354ED0 teams[];
extern s32 g_frame_count;
extern s32 g_round_flags;
extern s32 g_challenge_events;
extern s32 D_01DFBEE0;
extern u16 scene;
extern u8 D_003D986B;
extern u8 g_player_side;
extern u8 g_paused;
extern u8 g_challenge_step;

extern s32 round_winner(void);
extern s32 challenge_check_20(void);
extern s32 challenge_check_21(void);
extern s32 challenge_check_22(void);
extern s32 challenge_check_23(void);
extern s32 challenge_check_24(void);
extern s32 challenge_check_25(void);
extern s32 challenge_check_26(void);
extern s32 challenge_check_27(void);
extern s32 challenge_check_28(void);
extern s8 *side_fighter(s32);
extern void palette_request(void *, s32, s32);

/* 0x356000 */
s32 challenge_check_20(void) {
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.EE4 |= 0x100;
        g_challenge.EE4 |= 0x200;
        g_challenge.EFC = D_003D986B;
        g_challenge.F0A = -1;
        g_challenge.ED2++;
        break;
    case 1:
        g_challenge.ED8 = 1;
        g_challenge.ED4 = 600.0f;
        g_challenge.EDA = 12;
        g_challenge.EE4 |= 0x100;
        g_challenge.ED2++;
        break;
    case 2:
        if (g_paused == 0) {
            if (scene == 0x303) {
                g_challenge.ED4 -= 1.0f / 60.0f;
                if (g_challenge.ED4 < 0.0f) {
                    g_challenge.ED4 = 0.0f;
                    return 2;
                }
            }
            if (g_round_flags & 0x80) {
                if (g_player_side == round_winner()) {
                    if (--g_challenge.EDA == 0) {
                        g_challenge.F02 = 0x80;
                        return 1;
                    }
                    return 0;
                }
                return 2;
            }
        }
        break;
    }
    return 0;
}

/* 0x3561A0 */
s32 challenge_check_21(void) {
    s32 i;
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.ED2++;
        break;
    case 1:
        i = g_player_side;
        teams[i].x = 0x230;
        teams[i].y = 0xE0;
        if (g_challenge.EE0 & 0x10000000 || g_challenge.EE0 & 0x20000000) {
            g_challenge.EF4 = teams[i].k;
            g_challenge.EE0 |= 0x10;
            g_challenge.ED2++;
        }
        if (teams[i].a1 + teams[i].b1 >= 2) {
            return 2;
        }
        if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            return 2;
        }
        break;
    case 2:
        i = g_player_side;
        teams[i].x = 0x230;
        teams[i].y = 0xE0;
        if (g_challenge.EF4 < teams[i].k) {
            g_challenge.ED2++;
            if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
                return 1;
            }
        }
        if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            return 2;
        }
        if (teams[i].k == 0) {
            g_challenge.ED2 = 0;
        }
        break;
    case 3:
        if (teams[g_player_side].k == 0) {
            return 1;
        }
        if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            return 1;
        }
        break;
    }
    return 0;
}

/* 0x356460 */
s32 challenge_check_22(void) {
    s32 i;
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.EE4 |= 0x800000;
        g_challenge.EE4 |= 0x80000000;
        g_challenge.EE8 = 13;
        g_challenge.F0A = 5;
        g_challenge.F14 = 15;
        g_challenge.F0C[g_player_side ^ 1] = 0x25;
        g_challenge.F0C[g_player_side] = 0x38;
        g_challenge.ED2++;
        break;
    case 1:
        i = g_player_side;
        teams[i].x = 0x230;
        teams[i].y = 0xE0;
        teams[i ^ 1].x = 0x230;
        teams[i ^ 1].y = 0xE0;
        if (g_round_flags & 0x80) {
            return i == round_winner() ? 1 : 2;
        }
        if (g_round_flags & 0x40000) {
            return 2;
        }
        break;
    }
    return 0;
}

/* 0x3565F0 */
s32 challenge_check_23(void) {
    s8 *o;
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.F00 = 1;
        g_challenge.ED2++;
        break;
    case 1:
        g_challenge.EE4 |= 0x1000000;
        g_challenge.EE8 |= 1;
        teams[g_player_side].y = 0xE0;
        g_challenge.EE4 |= 0x40;
        o = side_fighter(g_player_side);
        *(s32 *)(o + 0x49C) |= 0x60;
        palette_request(o + 0x28C, 0, 0x28);
        *(s32 *)(o + 0x49C) |= 0x200;
        if (teams[g_player_side].k >= 15) {
            g_challenge.ED2++;
            if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
                return 1;
            }
        } else if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            return 2;
        }
        break;
    case 2:
        if (teams[g_player_side].k == 0) {
            return 1;
        }
        if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            return 1;
        }
        break;
    }
    return 0;
}

/* 0x356800 */
s32 challenge_check_24(void) {
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.F0C[g_player_side] = 0;
        g_challenge.ED2++;
        break;
    case 1:
        if (g_round_flags & 0x80) {
            return g_player_side == round_winner() ? 1 : 2;
        }
        if (g_round_flags & 0x40000) {
            return 2;
        }
        break;
    }
    return 0;
}

/* 0x3568C0 */
s32 challenge_check_25(void) {
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.F00 = 1;
        g_challenge.F0A = 10;
        g_challenge.F0C[g_player_side ^ 1] = 0x25;
        g_challenge.ED2++;
        break;
    case 1:
        if (g_round_flags & 0x80) {
            if (g_player_side == round_winner()) {
                g_challenge.F02 = 0x1000;
                return 1;
            }
            return 2;
        }
        if (g_round_flags & 0x40000) {
            return 2;
        }
        if (g_paused == 0) {
            if ((g_frame_count & 15) == 0) {
                D_009BDCA4[g_player_side ^ 1].v++;
            }
            if (D_009BDCA4[g_player_side ^ 1].v > 0x25) {
                D_009BDCA4[g_player_side ^ 1].v = 0x25;
            }
        }
        break;
    }
    return 0;
}

/* 0x356A50 */
s32 challenge_check_26(void) {
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.F0A = -1;
        g_challenge.ED8 = 1;
        g_challenge.ED4 = 420.0f;
        g_challenge.EDA = 10;
        g_challenge.ED2++;
        break;
    case 1:
        if (g_paused == 0) {
            if (scene == 0x303) {
                g_challenge.ED4 -= 1.0f / 60.0f;
                if (g_challenge.ED4 < 0.0f) {
                    g_challenge.ED4 = 0.0f;
                    return 2;
                }
            }
            if (g_round_flags & 0x80) {
                if (g_player_side == round_winner()) {
                    if (--g_challenge.EDA == 0) {
                        return 1;
                    }
                    return 0;
                }
                return 2;
            }
        }
        break;
    }
    return 0;
}

/* 0x356B80 */
s32 challenge_check_27(void) {
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.F0A = 15;
        g_challenge.F0C[g_player_side] = 0;
        g_challenge.ED2++;
        break;
    case 1:
        if (g_round_flags & 0x80) {
            return 2;
        }
        if (g_round_flags & 0x40000) {
            return 1;
        }
        break;
    }
    return 0;
}

/* 0x356C20 */
s32 challenge_check_28(void) {
    s32 i;
    switch (g_challenge_step) {
    case 0:
        g_challenge_step++;
        break;
    case 1:
        i = g_player_side;
        teams[i].x = 0x230;
        teams[i].y = 0xE0;
        if (teams[i].st & 8) {
            if (!(D_01DFBEE0 & 0x4000)) {
                D_01DFBEE0 |= 0x2000;
            }
        }
        if (teams[i].st & 0x10 && D_01DFBEE0 & 0x2000) {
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
        i = g_player_side;
        teams[i].x = 0x230;
        teams[i].y = 0xE0;
        if (D_01DFBEE0 == 0) {
            return 1;
        }
        if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            return 1;
        }
        break;
    }
    return 0;
}
