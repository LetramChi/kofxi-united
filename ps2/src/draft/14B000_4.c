/* 0x14B000-0x14BFFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 *D_00392090[];
extern s8 D_003DCE00[];
extern s8 D_003DCE20[];
extern s8 D_003DCE38[];
extern u16 D_0035E180[];
extern u32 g_afs_file;
extern u8 g_side_voices[];
extern u8 g_voice_banks[][286720];

extern s16 printf(s8 *, ...);
extern s32 afs_read_poll(u16, void *);
extern s32 member_voice_in_play_poll(u16, u8, u8);
extern void afs_read_start(u16, void *);

/* 0x14B730 */
s32 member_voice_in_play_poll(u16 n, u8 ch, u8 k) {
    u8 w3658;
    n = n & 0x3F;
    if (n >= 48) {
        printf(D_003DCE00, n);
        n = 0x30;
    }
    k = k;
    if (k != 0) {
        return 1;
    }
    if (D_0035E180[n] == 0xFFFF) {
        return 1;
    }
    w3658 = ch > 2;
    if (g_afs_file == 0) {
        afs_read_start(D_0035E180[n], g_voice_banks[w3658]);
        printf(D_003DCE20, k, n, D_00392090[n]);
        return 0;
    }
    if (afs_read_poll(D_0035E180[n], g_voice_banks[w3658]) == 0) {
        return 0;
    }
    g_side_voices[w3658] = n;
    printf(D_003DCE38);
    return 1;
}
