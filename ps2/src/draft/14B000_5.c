/* 0x14B000-0x14BFFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 *D_00392220[];
extern s8 D_003DCE38[];
extern s8 D_003DCEB0[];
extern s8 D_005072C0[];
extern s8 D_00886CC0[];
extern u16 D_0035E1F0[];
extern u8 D_0035E078;
extern u8 g_music_arranged;

extern s32 printf(s8 *, ...);
extern void afs_read_now(s32, s8 *);
extern void common_sounds_load(u8);

/* 0x14BC30 */
void common_sounds_load(u8 n) {
    if (D_0035E078 == n) {
        return;
    }
    afs_read_now(D_0035E1F0[n], D_00886CC0);
    D_0035E078 = n;
    printf(D_003DCEB0, n, D_00392220[n]);
    printf(D_003DCE38);
    if (n == 0) {
        if (g_music_arranged) {
            afs_read_now(1, D_005072C0);
        } else {
            afs_read_now(2, D_005072C0);
        }
    }
}
