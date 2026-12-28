/* 0x13B000-0x13BFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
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

extern T_13B460 teams[];
extern u16 D_0035C530[];
extern u16 save_unlock_mask;
#ifdef KOFXI_PORT
extern u16 port_unlocked(void);           /* with what the player's options open; the save keeps its own */
#else
#define port_unlocked() save_unlock_mask
#endif
extern u8 D_0035C4F0[];
extern u8 D_0035C518[];
extern u8 D_0035C528[];
extern u8 D_00415BC0[];
extern u8 D_00415BE1[];
extern u8 D_00415BF0;

extern f32 njRandom(void);
extern s16 character_not_allowed(u8, u8, s16);
extern s32 member_files_load_now(M_13B460 *, s32);
extern s32 rand(void);
extern u8 cpu_character_deck_next(void);
extern u8 sides_by_cpu(void);
extern void *memcpy(void *, void *, u32);
extern void bytes_shuffle(u8 *, s32);
extern void cpu_character_deck_shuffle(void);
extern void cpu_team_repeats_replace(void);
extern void team_voices_reload(void);
extern void member_files_free(M_13B460 *, s32);

/* 0x13B1F0 */
void bytes_shuffle(u8 *p, s32 n) {
    s32 i, k;
    u8 t;
    for (i = 0; i < 10000; i++) {
        k = rand() % n;
        if (k == n - 1) {
            t = p[0];
            p[0] = p[k];
            p[k] = t;
        } else {
            t = p[k + 1];
            p[k + 1] = p[k];
            p[k] = t;
        }
    }
}

/* 0x13B290 */
void cpu_character_deck_shuffle(void) {
    u32 i;
    memcpy((u8 *)((s32)D_00415BC0), D_0035C4F0, 0x21);
    bytes_shuffle(D_00415BC0, 0x21);
    memcpy(D_00415BE1, D_0035C518, 12);
    {
        u8 *q = D_00415BE1;
        q += 5;
        for (i = 5; i < 12; q++, i++) {
            if ((port_unlocked() & D_0035C530[i]) == 0) {
                *q = 0xFF;
            }
        }
    }
    bytes_shuffle(((u8 *)((s32)D_00415BC0)) + 0x21, 12);
    memcpy(((u8 *)((s32)D_00415BC0)) + 0x2D, D_0035C528, 2);
}

/* 0x13B360 */
u8 cpu_character_deck_next(void) {
    u8 *p;
    if (D_00415BF0 >= 0x2Fu) {
        D_00415BF0 = 0;
        cpu_character_deck_shuffle();
    }
    {
        u8 *q = (u8 *)(s32)D_00415BC0;
        p = q + D_00415BF0;
    }
    while (*p == 0xFF) {
        D_00415BF0++;
        p++;
        if (D_00415BF0 >= 0x2Fu) {
            D_00415BF0 = 0;
            cpu_character_deck_shuffle();
            p = D_00415BC0;
        }
    }
    D_00415BF0++;
    return *p;
}

/* 0x13B460 */
void cpu_team_repeats_replace(void) {
    s8 t1402;
    u8 t400 = sides_by_cpu();
    s8 w1324 = (t400 & 1) != 0;
    T_13B460 *t = (t400 & 1) ? (&teams[1]) : (teams + 0);
    u8 c;
    u8 w1711 = c = (t400 & 1) ? (3) : (0);
    if ((t1402 = (t400 = 0)) == t->m[t400].a) {
        return;
    }
    member_files_free(t->m + t400, w1711);
    member_files_free(t->m + 1, w1711 + 1);
    member_files_free(&t->m[2], w1711 + 2);
    do {
        c = njRandom() * 48.0f;
    } while ((u8)character_not_allowed(w1324, c, 1));
    t->m[t400].d = c;
    t->m[t400].chr = c;
    1 [t->m].d = (c = c);
    t->m[2].d = (t->m[1].chr = c);
    t->m[2].chr = c;
    member_files_load_now(t->m + t400, w1711);
    member_files_load_now(t->m + 1, w1711 + 1);
    member_files_load_now(t->m + 2, w1711 + 2);
    team_voices_reload();
}
