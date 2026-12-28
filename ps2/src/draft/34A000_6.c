/* 0x34A000-0x34AFFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 fl;
    s8 n[0x20];
} H_34A7D0;

extern H_34A7D0 *g_search_results;
extern s8 g_refused_list[][34];
extern s8 g_friends_list[][34];
extern u16 D_01DFBE94;
extern u16 g_task_wait;

extern s32 glyphs_differ(u16 *, u16 *);
extern s32 name_slot_find(u16 *, u16 *);
extern void *memcpy(void *, void *, u32);
extern void player_search_add_do(void);

/* 0x34A8A0 */
s32 name_slot_find(u16 *a, u16 *b) {
    s32 i;
    for (i = 0; i < 20; i++) {
        if (glyphs_differ(b, a + i * 17) == 0) {
            return i;
        }
    }
    for (i = 0; i < 20; i++) {
        if (a[i * 17] == 0xFFFF) {
            return i;
        }
    }
    return 0xFF;
}

/* 0x34AF70 */
void player_search_add_do(void) {
    s32 k = g_task_wait;
    s32 p = (k + 20) / 20;
    g_search_results[k % 20].fl |= p;
    {
        s8 *d;
        if (p == 2) {
            d = g_refused_list[D_01DFBE94];
        } else {
            d = g_friends_list[D_01DFBE94];
        }
        memcpy(d, g_search_results[k % 20].n, 0x20);
    }
}
