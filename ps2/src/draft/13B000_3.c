/* 0x13B000-0x13BFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 chr;
    u8 c[2];
    u8 d;
    u8 e[3];
    u8 f[24];
} M_13B460;
typedef struct {
    s8 q[0x14C];
    M_13B460 m[7];
    s8 r[0x1C];
} T_13B460;

extern T_13B460 teams[];
extern s32 g_challenge_rules;
extern u8 D_003D985F[];
extern u8 D_01DFBEDA;

extern s32 sides_by_cpu(void);
extern s32 member_files_load_now(M_13B460 *, s32);
extern u8 color_not_taken(s32, s32);
extern u8 cpu_character_deck_next(void);
extern void practice_rival_team_pick(void);
extern void challenge_rival_team_pick(void);
extern void team_voices_reload(void);
extern void member_files_free(M_13B460 *, s32);

/* 0x13B5E0 */
void practice_rival_team_pick(void) {
    u8 k = sides_by_cpu();
    T_13B460 *me = k & 1 ? &teams[0] : &teams[1];
    T_13B460 *he = k & 1 ? &teams[1] : &teams[0];
    u8 at = k & 1 ? 0 : 3;
    s32 c = cpu_character_deck_next();
    if (he->m[0].chr != me->m[0].chr) {
        member_files_free(&me->m[0], at);
        member_files_free(&me->m[1], at + 1);
        member_files_free(&me->m[2], at + 2);
    }
    k = color_not_taken(c, 0);
    me->m[0].d = c;
    me->m[0].chr = c;
    me->m[1].d = c;
    me->m[1].chr = c;
    me->m[2].d = c;
    me->m[2].chr = c;
    me->m[0].e[0] = k;
    me->m[0].c[0] = k;
    me->m[1].e[0] = k;
    me->m[1].c[0] = k;
    me->m[2].e[0] = k;
    me->m[2].c[0] = k;
    member_files_load_now(&me->m[0], at);
    member_files_load_now(&me->m[1], at + 1);
    member_files_load_now(&me->m[2], at + 2);
    team_voices_reload();
}

/* 0x13B720 */
void challenge_rival_team_pick(void) {
    u8 k = sides_by_cpu();
    s32 c0;
    T_13B460 *me = k & 1 ? &teams[0] : &teams[1];
    T_13B460 *he = k & 1 ? &teams[1] : &teams[0];
    u8 at = k & 1 ? 0 : 3;
    s32 c = (u8)(g_challenge_rules & 0x100 ? D_003D985F[D_01DFBEDA] : cpu_character_deck_next());
    if (he->m[0].chr != me->m[0].chr) {
        member_files_free(&me->m[0], at);
        member_files_free(&me->m[1], at + 1);
        member_files_free(&me->m[2], at + 2);
    }
    k = color_not_taken(c, 0);
    me->m[0].d = c;
    me->m[0].chr = c;
    me->m[1].d = c;
    me->m[1].chr = c;
    me->m[2].d = c;
    me->m[2].chr = c;
    me->m[0].e[0] = k;
    me->m[0].c[0] = k;
    me->m[1].e[0] = k;
    me->m[1].c[0] = k;
    me->m[2].e[0] = k;
    me->m[2].c[0] = k;
    member_files_load_now(&me->m[0], at);
    member_files_load_now(&me->m[1], at + 1);
    member_files_load_now(&me->m[2], at + 2);
    team_voices_reload();
}
