/* 0x354000-0x354FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[4];
    u16 v;
    s8 b[7];
    u8 c;
} P_3541D0;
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
    s32 x, y;
    s8 p[0x240];
} P_354E20;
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
    u32 st;
    s8 a[20];
    u16 a1;
    u16 b1;
    s8 c[16];
    s32 x;
    s32 y;
    s8 b[0x214];
} P_354F80;

extern M_3543F0 g_challenge;
extern P_354E20 D_009BDB88[];
extern P_354F80 D_009BDB5C[];
extern T_354ED0 teams[];
extern s16 D_01DFBF02;
extern s32 g_round_flags;
extern s32 g_gallery_kind;
extern s32 g_challenge_events;
extern s32 g_challenge_rules;
extern s32 g_challenge_count;
extern s8 D_00405580;
extern s8 g_menu_step;
extern s8 g_menu_which;
extern s8 D_01DFBF00;
extern s8 D_01DFBF18;
extern s8 game_mode;
extern u8 g_player_side;
extern u8 g_challenge_step;
extern u8 D_01DFBED9;
extern u8 D_01DFBF14;
extern u8 D_01DFBF15;
extern u8 D_01DFBF16;

extern s32 round_winner(void);
extern s32 challenge_round_won(void);
extern s32 challenge_check_03(void);
extern s32 challenge_check_04(void);
extern s32 challenge_check_05(void);
extern s32 challenge_check_06(void);
extern s32 challenge_check_07(void);
extern s32 task_set(s32);
extern s8 *task_start(s8 *, s8 *, s32, s32, s8 *);
extern void menu_pages_forget(void);
extern void scene3d_moving_hide(void);
extern void main_menu_start_keep_cursor(void);
extern void menu_background_task();
extern void challenge_menu();
extern void challenge_menu_back(void);
extern void challenge_rival_choose(u8, P_3541D0 *);
extern void challenge_check_01(void);

#ifdef KOFXI_PORT
extern void port_menu_music(int);     /* port/src/mainmenu.c */
#endif

/* 0x3540B0 */
void challenge_menu_back(void) {
    s8 *temp_a1;

#ifdef KOFXI_PORT
    port_menu_music(1);
#endif
    main_menu_start_keep_cursor();
    menu_pages_forget();
    g_menu_step = 0;
    g_menu_which = 0x13;
    temp_a1 = FIELD(task_start((s8 *)menu_background_task, &D_00405580, 0, 0x34, 0), s8 *, 0x10);
    FIELD(temp_a1, s32, 8) = (s32)g_gallery_kind;
    FIELD(temp_a1, s32, 0x10) = 0x5A;
    FIELD(temp_a1, s32, 0xC) = 1;
    FIELD(temp_a1, s32, 0x10) = 0;
    FIELD(temp_a1, s32, 0x14) = 0;
    scene3d_moving_hide();
    game_mode = 7;
    D_01DFBF18 = 1;
    task_set((s32)challenge_menu);
}

/* 0x354160 */
s32 challenge_round_won(void) {
    if (g_round_flags & 0x80) {
        return g_player_side == round_winner() ? 1 : 2;
    }
    if (g_round_flags & 0x40000) {
        return 2;
    }
    return 0;
}

/* 0x3541D0 */
void challenge_rival_choose(u8 i, P_3541D0 *p) {
    if (i != g_player_side) {
        return;
    }
    if (g_challenge_rules & 0x200) {
        p->v = 0x29;
        p->c = p->v;
    } else if (g_challenge_rules & 0x400) {
        p->v = 0x2A;
        p->c = p->v;
    } else if (g_challenge_rules & 0x800) {
        p->v = 0x2C;
        p->c = p->v;
    } else if (g_challenge_rules & 0x1000) {
        p->v = 0x2D;
        p->c = p->v;
    } else if (g_challenge_rules & 0x100000) {
        p->v = 0x2;
        p->c = p->v;
    } else if (g_challenge_rules & 0x800000) {
        p->v = 0x10;
        p->c = p->v;
    }
}

/* 0x354BA0 */
void challenge_check_01(void) {
    switch (g_challenge_step) {
    case 0:
        D_01DFBF00 = 1;
        D_01DFBF14 = 0xF8;
        g_challenge_step += 1;
        break;
    case 1:
        break;
    }
    challenge_round_won();
}

/* 0x354C40 */
s32 challenge_check_03(void) {
    switch (g_challenge_step) {
    case 0:
        g_challenge_rules |= 0x80000;
        g_challenge_count = 0;
        D_01DFBED9 = 10;
        g_challenge_step++;
        break;
    case 1:
        if (g_challenge_events & 0x4000000) {
            g_challenge_events &= ~0x4000000;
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

/* 0x354D30 */
s32 challenge_check_04(void) {
    switch (g_challenge.ED2) {
    case 0:
        g_challenge.EE8 = 3;
        g_challenge.EE4 |= 0x40;
        g_challenge.EE4 |= 0x80000;
        g_challenge.ED9 = 5;
        g_challenge.EF4 = 0;
        g_challenge.ED2++;
        break;
    case 1:
        if (g_challenge.EDC & 1) {
            g_challenge.EDC &= ~1;
            g_challenge.EF4++;
            if (g_challenge.EF4 >= 5) {
                return 1;
            }
        }
        break;
    }
    if (g_round_flags & 0x80 || g_round_flags & 0x40000) {
        return 2;
    }
    return 0;
}

/* 0x354E20 */
s32 challenge_check_05(void) {
    u8 i = g_player_side;
    D_009BDB88[i].y = 0xE0;
    D_009BDB88[i].x = 0x230;
    if (g_round_flags & 0x80) {
        if (i == round_winner()) {
            D_01DFBF02 = 0x20;
            return 1;
        }
        return 2;
    }
    if (g_round_flags & 0x40000) {
        return 2;
    }
    return 0;
}

/* 0x354ED0 */
s32 challenge_check_06(void) {
    u8 i = g_player_side;
    teams[i].y = 0xE0;
    teams[i].x = 0x230;
    if (g_round_flags & 0x80) {
        if (i == round_winner()) {
            D_01DFBF02 = 0x40;
            return 1;
        }
        return 2;
    }
    if (g_round_flags & 0x40000) {
        return 2;
    }
    return 0;
}

/* 0x354F80 */
s32 challenge_check_07(void) {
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
        if (g_challenge_events & 8) {
            g_challenge_events &= ~8;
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
