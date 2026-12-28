/* 0x355000-0x355FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 st;
    s8 a[0x2C];
    s32 y;
    s8 b[0x214];
} P_355ED0;

extern P_355ED0 D_009BDB5C[];
extern s16 D_009BDA62;
extern s16 D_009BDA64;
extern s16 D_01DFBF0A;
extern s32 D_01DFBEE0;
extern s32 g_challenge_rules;
extern s32 D_01DFBEE8;
extern s32 g_challenge_count;
extern u8 g_player_side;
extern u8 g_challenge_step;

extern s32 challenge_check_19(void);
extern s8 *side_fighter(s32);

/* 0x355ED0 */
s32 challenge_check_19(void) {
    s32 i;
    switch (g_challenge_step) {
    case 0:
        g_challenge_rules |= 0x40;
        D_01DFBEE8 = 7;
        D_01DFBF0A = -1;
        D_009BDA64 = -1;
        D_009BDA62 = -1;
        g_challenge_count = 0;
        g_challenge_step++;
        break;
    case 1:
        i = g_player_side ^ 1;
        D_009BDB5C[i].y = 0xE0;
        if (D_009BDB5C[i].st & 0x100) {
            D_01DFBEE0 |= 0x20;
            return 0;
        } else {
            s8 *p = side_fighter(i);
            if (D_01DFBEE0 & 0x20 && *(s32 *)(p + 0x494) & 1) {
                return 1;
            }
        }
        break;
    }
    return 0;
}
