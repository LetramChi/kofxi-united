/* 0x18B000-0x18BFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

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
typedef struct {
    u8 v;
    u8 l[9];
} S9_18BA10;

extern T_13B460 teams[];

extern u8 team_has_three_of(s32, S9_18BA10 *);

/* 0x18BA10 */
u8 team_has_three_of(s32 n, S9_18BA10 *s) {
    M_13B460 *m;
    u8 *l;
    u8 i;
    u8 v = s->v;
    u8 j;
    u8 c = 0;
    u8 *q;
    u8 k;
    for (i = 0; i < 3; i++) {
        k = teams[n].m[i].chr;
        q = s->l;
        for (j = 0; j < 9; j++) {
            if (k == (*(q++))) {
                c++;
                break;
            }
        }
    }
    if (c < 3) {
        return 0xFF;
    }
    return v;
}
