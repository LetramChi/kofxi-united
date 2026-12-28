/* 0x155000-0x155FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[10];
    u8 on;
    s8 b[9];
    s16 h;
    s8 c[0x2E];
    s32 x;
    s32 y;
    s32 z;
    s8 r[0x1F8];
} T_155780;

extern T_155780 teams[];
extern u8 g_wins_places[];
extern u8 D_009BB828[];
extern u8 D_009BD9D8;
extern u8 g_player_states[];
extern u8 g_join_notices;
extern u8 g_sides_new;
extern u8 sides_in_play;

extern void ranking_which(s32, s32);
extern void sound_cursor(void);
extern void side_join(u8);
extern void func_0019F740(s32);

/* 0x155780 */
void side_join(u8 n) {
    u8 b;
    func_0019F740(n);
    b = 1 << n;
    sides_in_play |= b;
    g_sides_new |= b;
    g_player_states[n] = 1;
    g_join_notices &= ~((1 << n) | (1 << n) << 2);
    teams[n].on = 1;
    teams[n].x = 0;
    teams[n].y = 0;
    teams[n].z = 0;
    teams[n].h = 0;
    D_009BB828[n] = 0xFF;
    g_wins_places[n] = 0xFF;
    ranking_which(0, 0);
    D_009BD9D8 = 0;
    sound_cursor();
}
