/* 0x33D000-0x33DFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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

extern u8 color_not_taken(s32, s32);
extern u8 random_character_take(void);
extern void member_files_load_now(M_13B460 *, s32);
extern void random_characters_available(void);
extern void random_member_repeats_mark(s32, s32);
extern void random_team_for_side(s32);

/* 0x33DFC0 */
void random_team_for_side(s32 side) {
    T_13B460 *t = (u8)side & 1 ? &teams[1] : &teams[0];
    u8 at = (u8)side & 1 ? 3 : 0;
    s32 i;
    random_member_repeats_mark(side, 0);
    random_member_repeats_mark(side, 1);
    random_member_repeats_mark(side, 2);
    random_characters_available();
    for (i = 0; i < 3; i++) {
        u8 c = random_character_take();
        u8 k = color_not_taken(c, 0x100);
        t->m[i].d = c;
        t->m[i].chr = c;
        t->m[i].e[0] = k;
        t->m[i].c[0] = k;
        t->m[i].e[1] = k;
        member_files_load_now(&t->m[i], at + i);
    }
}
