/* 0x354000-0x354FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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
    s8 a[0x1C];
    s32 vy;
    s8 b[0xBC];
    s32 id;
    s8 c[0x128];
    s32 cpu_script;
    s8 d[8];
    s32 cpu_new;
    s8 e[0x10];
    s16 cpu_since;
    s8 f[0x12];
    s32 cpu_reacted;
    s8 g[12];
    s16 cpu_move;
    s8 h[0x246];
    s32 flags2;
} O_3543F0;

extern M_3543F0 g_challenge;
extern T_3543F0 teams[];
extern s16 g_round_timer;
extern s32 g_frame_count;
extern u16 D_003D9910[][2];
extern u16 D_003D9930[][2];
extern u16 D_003D9950[][2];
extern u8 g_player_side;
extern u8 game_mode;

extern s32 cpu_change_possible(O_3543F0 *, s32);
extern s32 cpu_fighters_would_cross(O_3543F0 *, s32);
extern s32 pad_of(s32);
extern s32 challenge_rival_frame(O_3543F0 *);
extern s32 rand(void);
extern u8 change_when_hit_allowed(O_3543F0 *, s32);
extern void cpu_guard_always(O_3543F0 *);
extern void cpu_step_normal(s32, O_3543F0 *);
extern void motion_feed(s32, s32, s32, s32);
extern void practice_dummy_repeat_attack(s32, O_3543F0 *);

/* 0x3543F0 */
s32 challenge_rival_frame(O_3543F0 *o) {
    s32 p;
    s32 k;
    if (game_mode != 7) {
        return 1;
    }
    p = pad_of(o->id);
    switch (g_challenge.EE8) {
    case 1:
        return 0;
    case 2:
        if (!(o->cpu_reacted & 1)) {
            if (o->vy < 0) {
                o->cpu_reacted |= 1;
                motion_feed(p, 0, 0x300, 1);
            }
        }
        o->cpu_script = 0;
        if ((g_frame_count & 3) == 0) {
            o->cpu_reacted &= ~1;
        }
        return 0;
    case 3:
        if (cpu_fighters_would_cross(o, 0x28)) {
            if ((g_frame_count & 0x7F) && rand() % 16 == 0) {
                o->cpu_reacted |= 0x20000;
                o->cpu_move = 0;
                o->cpu_since = 0;
                motion_feed(p, 0, 0, 1);
                if ((s32)(2.0 * rand() / 2147483648.0)) {
                    motion_feed(p, 4, 0x400, 1);
                } else {
                    motion_feed(p, 4, 0x800, 1);
                }
            }
        }
        return 0;
    case 4:
        if ((g_frame_count & 0x1F) && rand() % 16 == 0) {
            motion_feed(p, 0, 0x100, 1);
            o->cpu_new = 1;
            practice_dummy_repeat_attack(10, o);
            switch ((s32)(4.0 * rand() / 2147483648.0)) {
            case 0:
                motion_feed(p, 0, 0x100, 1);
                break;
            case 1:
                motion_feed(p, 0, 0x400, 1);
                break;
            case 2:
                motion_feed(p, 0, 0x200, 1);
                break;
            case 3:
                motion_feed(p, 0, 0x800, 1);
                break;
            }
            return 0;
        }
        break;
    case 5:
        cpu_guard_always(o);
        o->cpu_script = 0;
        return 0;
    case 6:
        cpu_guard_always(o);
        if (!(g_challenge.EE4 & 0x40000)) {
            if (o->flags2 & 0x400) {
                o->cpu_new = 1;
                cpu_step_normal(8, o);
            }
            o->cpu_script = 0;
        } else if (!(o->flags2 & 0x400)) {
            g_challenge.EE4 &= ~0x40000;
        }
        return 0;
    case 8:
        if (g_frame_count & 0x1F) {
            motion_feed(p, 8, 0, 1);
            return 0;
        }
        if (teams[g_player_side ^ 1].p == 0 && teams[g_player_side ^ 1].q == 0) {
            k = (s32)(6.0 * rand() / 2147483648.0);
            motion_feed(p, D_003D9910[k][0], D_003D9910[k][1], 1);
        }
        return 0;
    case 9:
        if (g_frame_count & 0x3F) {
            if (teams[g_player_side ^ 1].p == 0 && teams[g_player_side ^ 1].q == 0 && g_round_timer > 1) {
                motion_feed(p, 0x36, 0x1000, 1);
            }
        }
        return 0;
    case 13:
        if (g_frame_count & 0x7F) {
            motion_feed(p, 0x26, 0x1000, 1);
        }
        return 0;
    case 11:
        return 0;
    case 12:
        if (g_frame_count & 0x1F) {
            return 0;
        }
        if ((s32)(2.0 * rand() / 2147483648.0)) {
            k = (s32)(8.0 * rand() / 2147483648.0);
            motion_feed(p, D_003D9930[k][0], D_003D9930[k][1], 1);
        } else {
            k = (s32)(2.0 * rand() / 2147483648.0);
            motion_feed(p, D_003D9950[k][0], D_003D9950[k][1], 1);
        }
        return 0;
    case 7:
        if (o->flags2 & 1) {
            if (g_frame_count & 1) {
                if (change_when_hit_allowed(o, 0) == 0xFF) {
                    return 0;
                }
                if (cpu_change_possible(o, 0)) {
                    o->cpu_new = 1;
                    cpu_step_normal(9, o);
                }
            } else {
                if (change_when_hit_allowed(o, 1) == 0xFF) {
                    return 0;
                }
                if (cpu_change_possible(o, 1)) {
                    o->cpu_new = 1;
                    cpu_step_normal(10, o);
                }
            }
        }
        return 0;
    case 10:
        if (g_challenge.EF4 > 0) {
            motion_feed(p, 8, 0, 1);
            g_challenge.EF4--;
            return 0;
        }
        g_challenge.EE8 = 0;
        break;
    }
    return 1;
}
