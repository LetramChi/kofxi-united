/* 0x14C000-0x14CFFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p0[0xEC];
    u16 hEC;
    s8 pEE[0x198];
    u8 b286;
    s8 p287[0x20D];
    s32 w494;
} OB_14C760;
typedef struct {
    u8 b0;
    s8 p1[3];
    s32 h;
    s8 p8[0x4138];
    OB_14C760 *o;
    s32 f4144;
    u16 h4148;
    s8 p414A[2];
    s32 rate;
    s8 p4150[5];
    u8 cnt;
    u8 b4156;
    s8 p4157;
    s32 f4158;
    s32 src;
    s8 p4160[0x20];
} SN_14C760;

extern SN_14C760 g_sound_players[];
extern s32 g_music_player;
extern s8 D_003DCF40[];
extern s8 D_005072C0[];
extern u8 D_00415D18;
extern u8 D_00419F04;
extern u8 D_0042A504;

extern f32 pan_of(s32);
extern f32 pan_volume(f32);
extern s32 ADXT_GetStat(s32);
extern s32 music_volume_set();
extern s32 func_001B4A30(s32, s32);
extern s32 ADXT_Pause(s32, s32);
extern s32 ADXT_StartMem(s32, s8 *);
extern s32 printf(s8 *, ...);
extern u8 sound_players_frame(void);
extern void sound_player_clear(u8);
extern void music_from_memory_play(void);
extern void sound_pan_set(u8, f32);
extern void ADXT_SetOutVol(s32, s32);
extern void sdShotStop(s32);

/* 0x14C760 */
u8 sound_players_frame(void) {
    u8 i;
    SN_14C760 *p;
    OB_14C760 *o;
    s32 *hp;
    f32 d;
    f32 v;
    s32 *fp;
    s32 m;
    s32 hit;
    s32 j;
    u8 *cp;
    if ((D_00419F04 != 0x2F) && (D_0042A504 != 0x2F)) {
        D_00415D18 = 0;
    }
    for (i = 0; i < 14; i++) {
        p = &g_sound_players[i];
        if (p->b0 == 0xAB) {
            cp = &p->cnt;
            if ((*cp) != 0xFF) {
                (*cp)++;
            }
            hp = &p->h;
            j = ADXT_GetStat(*hp);
            if (j == 6) {
                printf(D_003DCF40);
            }
            if ((j == 5) || (j == 0)) {
                sound_player_clear(i);
            } else {
                o = p->o;
                if (o) {
                    switch (p->b4156) {
                    case 1:
                        if (p->src) {
                            d = pan_of(p->src);
                            fp = &p->f4158;
                            if ((*fp) & 0x40000000) {
                                sound_pan_set(i, d);
                            }
                            if ((*fp) & 0x20000000) {
                                v = pan_volume(d);
                                if (v) {
                                    j = p->rate;
                                    j += ((u16)(v * 128.0f)) - 128;
                                    ADXT_SetOutVol(*hp, j);
                                }
                            }
                        }
                        break;
                    }
                }
            }
            hit = 0;
            fp = &p->f4144;
            m = ((u32)((*fp) & 0xF0000)) >> 16;
            if (m) {
                for (j = 0; j < 4; j++) {
                    if ((m & (1 << j)) && (o->b286 & (1 << j))) {
                        hit = 1;
                    }
                }
                if (hit) {
                    sdShotStop(*hp);
                    sound_player_clear(i);
                }
            }
            if (((*fp) & 0x40000000) && (o->w494 & 1)) {
                sdShotStop(*hp);
                sound_player_clear(i);
            }
            if (((*fp) & 0x20000000) && (o->hEC != p->h4148)) {
                sdShotStop(*hp);
                sound_player_clear(i);
            }
        }
    }
    return i;
}

/* 0x14CB20 */
void music_from_memory_play(void) {
    music_volume_set();
    ADXT_Pause(g_music_player, 1);
    func_001B4A30(g_music_player, 0);
    ADXT_StartMem(g_music_player, D_005072C0);
    ADXT_Pause(g_music_player, 0);
}
