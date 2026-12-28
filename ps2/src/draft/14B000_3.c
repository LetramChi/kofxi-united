/* 0x14B000-0x14BFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_00415D48;
extern s8 *D_00392090[];
extern s8 D_003DCE00[];
extern s8 D_003DCE20[];
extern s8 D_003DCE38[];
extern s8 D_003DCE50[];
extern s8 D_003DCE80[];
extern s8 g_stage_loaded;
extern u16 D_0035E110[];
extern u16 D_0035E180[];
extern u64 g_voices_at[];
extern u8 g_voice_read_step;
extern u8 g_side_voices[];
extern u8 g_voices_loaded[];
extern u8 g_voice_banks[][0x46000];
extern u8 D_009BDCA0;
extern u8 D_009BDCC0;
extern u8 D_009BDCE0;
extern u8 D_009BDEE8;
extern u8 D_009BDF08;
extern u8 D_009BDF28;

extern s32 member_voice_read_poll(s32, s32, s32);
extern s32 voice_free_nothing(s8);
extern s32 team_voices_read_poll(void);
extern s32 printf(s8 *, ...);
extern u64 afs_read_now(u16, void *);
extern void voice_reads_reset(void);
extern void member_voice_load(u16, u8, u8);

/* 0x14B2F0 */
void member_voice_load(u16 a, u8 b, u8 c) {
    u16 i;
    u8 k;
    u64 n;
    a = (a & 0xFFFF) & 0x3F;
    if (a >= 0x30) {
        printf(D_003DCE00, a);
        a = 0x30;
    }
    if (c == 0 && D_0035E180[a] != 0xFFFF) {
        k = b >= 3;
        if (g_side_voices[k] != a) {
            afs_read_now(D_0035E180[a], g_voice_banks[k]);
            printf(D_003DCE20, c, a, D_00392090[a]);
            g_side_voices[k] = a;
            printf(D_003DCE38);
        }
    }
    for (i = 0; i < 6; i++) {
        if (g_voices_loaded[i] == a) {
            {
                u64 o = g_voices_at[i];
                g_voices_loaded[b] = a;
                g_voices_at[b] = o;
            }
            printf(D_003DCE50, a);
            return;
        }
    }
    g_voices_loaded[b] = a;
    g_voices_at[b] = (u32)D_00415D48;
    n = afs_read_now(D_0035E110[a], (void *)D_00415D48);
    printf(D_003DCE80, a, b, n);
    D_00415D48 += (s32)n;
}

/* 0x14BE50 */
s32 team_voices_read_poll(void) {
    switch (g_voice_read_step) {
    case 0:
        break;
    case 1:
        voice_reads_reset();
        g_voice_read_step++;
        break;
    case 2:
        if (member_voice_read_poll(D_009BDCA0, 0, 0)) {
            g_voice_read_step++;
        }
        return 0;
    case 3:
        if (member_voice_read_poll(D_009BDCC0, 1, 1)) {
            g_voice_read_step++;
        }
        return 0;
    case 4:
        if (member_voice_read_poll(D_009BDCE0, 2, 2)) {
            g_voice_read_step++;
        }
        return 0;
    case 5:
        if (member_voice_read_poll(D_009BDEE8, 3, 3)) {
            g_voice_read_step++;
        }
        return 0;
    case 6:
        if (member_voice_read_poll(D_009BDF08, 4, 4)) {
            g_voice_read_step++;
        }
        return 0;
    case 7:
        if (member_voice_read_poll(D_009BDF28, 5, 5)) {
            g_voice_read_step = 0xFF;
        }
        return 0;
    case 8:
    case 0xFE:
        if (voice_free_nothing(g_stage_loaded)) {
            g_voice_read_step++;
        }
        return 0;
    case 0xFF:
        g_voice_read_step = 0;
        return 1;
    }
}
