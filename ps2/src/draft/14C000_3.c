/* 0x14C000-0x14CFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 on;
    s8 a[3];
    void *h;
    s8 b[0x38];
    s8 buf[0x4140];
} Q_14C2E0;

extern Q_14C2E0 g_sound_players[];
extern s32 D_0035E070;
extern s32 D_0035E080[];
extern s32 D_00415D90;
extern s8 D_003DCEF0[];
extern s8 D_0081C2C0[];
extern s8 D_0087EB00[];
extern s8 D_00886CC0[];
extern s8 D_008FE500[];
extern s8 D_0092E700[];
extern u8 D_00415D18;
extern u8 D_00415D88;
extern u8 D_00415D98;
extern u8 g_music_volume;
extern void *D_0087EAE0;
extern void *g_music_player;

extern s32 ADXF_GetPtStat(s32);
extern void *ADXT_Create(s32, void *, s32);
extern void sceGsSyncV(s32);
extern void sceGsSyncVCallback(void (*)(void));
extern void func_00119130(void);
extern void func_00119288(s32, ...);
extern void sound_error_report(void);
extern void vblank_handler_sound(void);
extern void afs_read_now(s32, void *);
extern void sound_settings_apply(void);
extern void sound_drivers_start(void);
extern void ADXF_LoadPartitionNw(s32, void *, s32, void *);
extern void func_001B3658(void (*)(void), s32);
extern void func_001B3670(s32);
extern void func_001B3FA8(void);
extern void func_001B40F0(void);
extern void func_001B7F40(s32);
extern void func_001B85C8(s32);
extern void ADXT_SetOutPan(void *, s32, s32);
extern void ADXT_SetOutVol(void *, s32);
extern void ADXT_SetReloadSct(void *, s32);

/* 0x14C2E0 */
void sound_drivers_start(void) {
    typedef struct {
        s32 a;
        s32 b;
        s16 c;
        s16 d;
        s32 e;
        s32 f;
    } B;
    B b;
    u16 i;
    Q_14C2E0 *p;
    if (D_0035E070 == 0x19720515) {
        return;
    }
    func_001B85C8(0);
    func_001B3670(0);
    sceGsSyncVCallback(vblank_handler_sound);
    func_00119130();
    func_001B3658(sound_error_report, 0);
    func_00119288(1, 0x8010, 0x980, 0);
    func_00119288(1, 0x8010, 0xA80, 0);
    func_00119288(1, 0x8010, 0x981, 0);
    func_00119288(1, 0x8010, 0xA81, 0);
    b.b = 7;
    b.c = 0;
    b.d = 0;
    b.e = 10;
    b.f = 300;
    func_00119288(1, 0x8070, 3, 1);
    func_00119288(1, 0x8130, 1, &b);
    func_00119288(1, 0x8150, 1, 1, 7);
    func_00119288(1, 0x80F0, 1, 1);
    for (i = 0; i < 30; i++) {
        func_001B3FA8();
        func_001B40F0();
        sceGsSyncV(0);
    }
    func_00119288(1, 0x8010, 0xB81, 0x3FFF);
    func_00119288(1, 0x8010, 0xC81, 0x3FFF);
    func_00119288(1, 0x8030, 0x1901, 0xFFFFFF);
    func_00119288(1, 0x8030, 0x1B01, 0xFFFFFF);
    func_00119288(1, 0x8010, 0x800, 0xCCC);
    func_00119288(1, 0x8010, 0x801, 0xCFC);
    ADXF_LoadPartitionNw(0, D_003DCEF0, 0, D_0092E700);
    while (1) {
        if (ADXF_GetPtStat(0) == 3) {
            break;
        }
        func_001B3FA8();
    }
    D_00415D88 = g_music_volume & 7;
    D_00415D90 = D_0035E080[D_00415D88];
    func_001B7F40(-1);
    g_music_player = ADXT_Create(2, D_008FE500, 0x301E4);
    ADXT_SetOutPan(g_music_player, 0, -0x80);
    ADXT_SetOutPan(g_music_player, 1, -0x80);
    ADXT_SetReloadSct(g_music_player, 0x4B);
    ADXT_SetOutVol(g_music_player, D_00415D90);
    D_0087EAE0 = ADXT_Create(2, D_0087EB00, 0x81C0);
    ADXT_SetOutPan(D_0087EAE0, 0, -0x80);
    ADXT_SetOutPan(D_0087EAE0, 1, -0x80);
    for (i = 0; i < 14; i++) {
        p = &g_sound_players[i];
        p->h = ADXT_Create(1, p->buf, 0x4100);
        p->on = 0;
    }
    afs_read_now(3, D_00886CC0);
    afs_read_now(7, D_0081C2C0);
    D_00415D98 = 0xFF;
    sound_settings_apply();
    func_00119288(1, 0x8010, 0x980, 0x3FFF);
    func_00119288(1, 0x8010, 0xA80, 0x3FFF);
    func_00119288(1, 0x8010, 0x981, 0x3FFF);
    func_00119288(1, 0x8010, 0xA81, 0x3FFF);
    D_0035E070 = 0x19720515;
    D_00415D18 = 0;
}
