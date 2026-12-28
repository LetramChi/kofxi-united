/* 0x357000-0x357FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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

extern M_3543F0 g_challenge;
extern T_354ED0 teams[];
extern s32 g_round_flags;
extern s32 D_01DFBEE0;
extern s32 D_01DFBEEC;
extern s32 g_challenge_count;
extern u16 save_hidden_unlocked;
extern u16 scene;
extern u8 g_player_side;
extern u8 g_challenge_step;
extern u8 D_01DFBF15;
extern u8 D_01DFBF16;

extern s32 challenge_check_36(void);
extern s32 challenge_check_37(void);
extern s32 challenge_check_39(void);
extern s32 unlock_ask(s32);
extern s8 *side_fighter(s32);
extern void palette_request(void *, s32, s32);
extern void effects_begin(s8 *, s32);
extern void challenge_round_won(void);
extern void challenge_check_38(void);
extern void unlock_by_hidden_count(void);

/* 0x357690 */
s32 challenge_check_36(void) {
    s32 i;
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.EE4 |= 0x100000;
        g_challenge.EE8 = 9;
        g_challenge.F0A = 2;
        g_challenge.F14 = 15;
        g_challenge.F0C[g_player_side] = 0;
        g_challenge.ED2++;
        break;
    case 1:
        i = g_player_side ^ 1;
        teams[i].x = 0x230;
        teams[i].y = 0xE0;
        if (g_round_flags & 0x40000) {
            return 1;
        }
        if (g_round_flags & 0x80) {
            return 2;
        }
        break;
    }
    return 0;
}

/* 0x3577B0 */
s32 challenge_check_37(void) {
    s8 *o;
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.F00 = 1;
        g_challenge.ED2++;
        break;
    case 1:
        g_challenge.EE4 |= 0x1000000;
        g_challenge.EE8 |= 1;
        g_challenge.EE4 |= 0x40;
        teams[g_player_side].y = 0xE0;
        o = side_fighter(g_player_side);
        *(s32 *)(o + 0x49C) |= 0x60;
        palette_request(o + 0x28C, 0, 0x28);
        *(s32 *)(o + 0x49C) |= 0x200;
        if (teams[g_player_side].k >= 20) {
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

/* 0x3579C0 */
void challenge_check_38(void) {
    s8 *o;
    s32 i;
    switch (g_challenge_step) {
    case 0:
        D_01DFBF15 = 7;
        D_01DFBF16 = 7;
        D_01DFBEEC = 2;
        g_challenge_step++;
        break;
    case 1:
        if (scene != 0x303) {
            return;
        }
        o = side_fighter(g_player_side ^ 1);
        if (*(u8 *)(o + 0xF7) == 0) {
            effects_begin(o, 0x5000000);
        }
        i = g_player_side;
        teams[g_player_side ^ 1].x = 0x230;
        teams[g_player_side ^ 1].y = 0xE0;
        teams[g_player_side].z = -1;
        break;
    }
    challenge_round_won();
}

/* 0x357AE0 */
s32 challenge_check_39(void) {
    s32 i;
    switch (g_challenge_step) {
    case 0:
        g_challenge_count = 0;
        g_challenge_step++;
        break;
    case 1:
        i = g_player_side;
        teams[i].x = 0x230;
        teams[i].y = 0xE0;
        if (D_01DFBEE0 & 0x10000000 && D_01DFBEE0 & 0x20000000 && teams[i].k >= 2) {
            g_challenge_count = teams[i].k;
            g_challenge_step++;
        }
        if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            return 2;
        }
        if (teams[i].a1 + teams[i].b1 > 0) {
            return 2;
        }
        break;
    case 2:
        i = g_player_side;
        teams[i].x = 0x230;
        teams[i].y = 0xE0;
        if (g_challenge_count < teams[i].k) {
            g_challenge_step++;
            if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
                return 1;
            }
        }
        if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            return 2;
        }
        if (teams[i].k == 0) {
            g_challenge_step = 0;
        }
        break;
    case 3:
        i = g_player_side;
        teams[i].x = 0x230;
        teams[i].y = 0xE0;
        if (teams[i].k == 0) {
            return 1;
        }
        if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
            return 1;
        }
        break;
    }
    return 0;
}

/* 0x357F90 */
void unlock_by_hidden_count(void) {
    if ((s32)save_hidden_unlocked >= 5) {
        unlock_ask(4);
    }
    if ((s32)save_hidden_unlocked >= 0xA) {
        unlock_ask(1);
    }
    if ((s32)save_hidden_unlocked >= 0xF) {
        unlock_ask(2);
    }
    if ((s32)save_hidden_unlocked >= 0x14) {
        unlock_ask(8);
    }
    if ((s32)save_hidden_unlocked >= 0x19) {
        unlock_ask(0x10);
    }
}
