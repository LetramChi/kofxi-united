/* 0x14A000-0x14AFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 h;
} X_14AF50;

extern s32 D_0035E0E0[];
extern s32 g_afs_file;
extern s8 *D_00415D48;
extern s8 D_003DCDB8[];
extern s8 D_005072C0[];
extern u16 D_00415CF8;
extern u64 g_voices_at[6];
extern u8 g_voices_loaded[6];
extern u8 g_effects_volume;

extern /* the end of an interrupt handler: interrupts on again */ void vblank_handler_sound(void);
extern s32 sceGsSyncVCallback(s8 *);
extern s32 adx_volume_of_sound(u16);
extern s32 adx_volume_full(void);
extern s32 adx_volume_of_level(u32);
extern s32 ADXF_OpenAfs(s32, s32);
extern s32 ADXF_GetFsizeSct(s32);
extern s32 func_001B1EB8();
extern s32 func_001E0B60();
extern s32 printf(s8 *);
extern void ADXF_Close(s32);
extern void sound_error_report(void);
extern void vblank_handler_set_sound(void);
extern void sound_libraries_close(void);
extern void afs_read_start(u16, void *);
extern void voice_reads_reset(void);
extern void voice_banks_forget(void);
extern void ADXF_ReadNw(s32, s32, void *);
extern void func_001B3F90(s32);

/* 0x14A9C0 */
void sound_error_report(void) {
    printf(D_003DCDB8);
    D_00415CF8 += 1;
}

/* 0x14AA00 */
s32 adx_volume_of_sound(u16 k) {
    u8 n;
    if (k == 0x10F || k == 0x110 || k == 0x112 || k == 0x113) {
        n = 0xDC;
    } else {
        n = 0xE6;
    }
    {
        f32 v;
        v = 999.0f;
        v = v / 255.0f;
        v = v * n;
        v = v - D_0035E0E0[g_effects_volume & 7];
        if (v < 0.0f) {
            v = 0.0f;
        }
        return v - 999.0f;
    }
}

/* 0x14AAF0 */
s32 adx_volume_full(void) {
    f32 v;
    v = 999.0f;
    v = v / 255.0f;
    v = v * 250.0f;
    v = v - D_0035E0E0[g_effects_volume & 7];
    if (v < 0.0f) {
        v = 0.0f;
    }
    return v - 999.0f;
}

/* 0x14AB80 */
s32 adx_volume_of_level(u32 n) {
    f32 v;
    v = 999.0f;
    v = v / 255.0f;
    v = v * n;
    v = v - D_0035E0E0[g_effects_volume & 7];
    if (v < 0.0f) {
        v = 0.0f;
    }
    return v - 999.0f;
}

/* 0x14AC40 */
/* the end of an interrupt handler: interrupts on again */
void vblank_handler_sound(void) {
    func_001B3F90(0);
    __asm__ volatile("sync\n ei");
}

/* 0x14AC70 */
void vblank_handler_set_sound(void) {
    sceGsSyncVCallback((s8 *)vblank_handler_sound);
}

/* 0x14AC80 */
void sound_libraries_close(void) {
    func_001E0B60();
    func_001B1EB8();
}

/* 0x14ACB0 */
void afs_read_start(u16 n, void *to) {
    s32 k;
    g_afs_file = ADXF_OpenAfs(0, n);
    k = ADXF_GetFsizeSct(g_afs_file) << 11;
    ADXF_ReadNw(g_afs_file, k / 2048, to);
}

/* 0x14AF50 */
void voice_reads_reset(void) {
    s32 i;
    if (g_afs_file) {
        ADXF_Close(g_afs_file);
        g_afs_file = 0;
    }
    D_00415D48 = D_005072C0;
    for (i = 0; i < 6; i++) {
        g_voices_loaded[i] = 0xFF;
        g_voices_at[i] = (u32)D_00415D48;
    }
    voice_banks_forget();
}
