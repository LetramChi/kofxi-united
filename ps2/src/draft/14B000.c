/* 0x14B000-0x14BFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_00415D00;
extern s32 g_afs_file;
extern s32 D_00415D48;
extern s8 *D_00392090[];
extern s8 D_003921F0[];
extern s8 D_003DCE00[];
extern s8 D_003DCE20[];
extern s8 D_003DCE50[];
extern s8 D_0044F2C0[];
extern s8 D_009BDC9D[];
extern s8 D_009BDEE5[];
extern u16 D_0035E110[];
extern u64 g_voices_at[];
extern u8 D_003DCE38[];
extern u8 g_side_voices;
extern u8 D_00415D41;
extern u8 g_voices_loaded[];
extern u8 D_009BDB53;
extern u8 D_009BDD9B;

extern s32 ADXF_Close(s32);
extern s32 afs_read_poll(u32, void *);
extern s32 afs_read_now(u16, s8 *);
extern s32 side_voice_load(u8, s32);
extern s32 voice_ready_always(void);
extern s32 member_voice_read_poll(u16, u8, u8);
extern s32 voice_free_nothing(void);
extern u32 printf(s8 *, ...);
extern void afs_read_start(s32, void *);
extern void voice_banks_forget(void);
extern void leader_voices_load(void);
extern void stage_voice_load(s8);
extern void afs_read_stop(void);

/* 0x14B010 */
void voice_banks_forget(void) {
    D_00415D41 = 0xFF;
    g_side_voices = 0xFF;
}

/* 0x14B030 */
void leader_voices_load(void) {
    side_voice_load(*(u8 *)(D_009BDC9D + (D_009BDB53 << 5)), 0);
    side_voice_load(*(u8 *)(D_009BDEE5 + (D_009BDD9B << 5)), 1);
}

/* 0x14B510 */
void stage_voice_load(s8 arg0) {
    afs_read_now(*(u16 *)(D_003921F0 + (arg0 * 2)), D_0044F2C0);
}

/* 0x14B540 */
s32 voice_ready_always(void) {
    return 1;
}

/* 0x14B550 */
s32 member_voice_read_poll(u16 a, u8 b, u8 c) {
    u64 w2835;
    u16 i;
    a = (a & 0x3F) & 0xFFFF;
    if (a >= 48) {
        printf(D_003DCE00, a);
        a = 0x30;
    }
    for (i = 0; i < 6; i++) {
        if (g_voices_loaded[i] == a) {
            g_voices_loaded[b] = a;
            g_voices_at[b] = g_voices_at[i];
            printf(D_003DCE50, a);
            return 1;
        }
    }

    if (!g_afs_file) {
        afs_read_start(D_0035E110[a], (void *)D_00415D48);
        printf(D_003DCE20, c, a, D_00392090[a]);
        return 0;
    }
    if (afs_read_poll(D_0035E110[a], (void *)D_00415D48) == 0) {
        return 0;
    }
    w2835 = D_00415D00 << 11;
    printf(D_003DCE38);
    g_voices_loaded[b] = a;
    g_voices_at[b] = (u32)D_00415D48;
    D_00415D48 += w2835;
    return 1;
}

/* 0x14BA70 */
s32 voice_free_nothing(void) {
    return 1;
}

/* 0x14BD10 */
void afs_read_stop(void) {
    if (g_afs_file != 0) {
        ADXF_Close(g_afs_file);
        g_afs_file = 0;
    }
}
