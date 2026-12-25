/* 0x34A000-0x34AFFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 n[34];
} E_34A710;

extern E_34A710 D_009BECE0[];
extern E_34A710 D_009BEF90[];

extern s32 func_003429B0(void *, E_34A710 *);
extern s32 func_0034A710(s32, void *);

/* 0x34A710 */
s32 func_0034A710(s32 k, void *a) {
    s32 i;
    switch (k) {
    case 0:
        for (i = 0; i < 20; i++) {
            if (func_003429B0(a, &D_009BEF90[i]) == 0) {
                return i;
            }
        }
        break;
    case 1:
        for (i = 0; i < 20; i++) {
            if (func_003429B0(a, &D_009BECE0[i]) == 0) {
                return i;
            }
        }
        break;
    }
    return -1;
}
