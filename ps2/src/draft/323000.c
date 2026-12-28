/* 0x323000-0x323FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 z;
    f32 e;
} V_3231A0;

extern V_3231A0 g_clip_sprites[];

extern void clip_sprites_depths_set(u16, u16, f32, f32);

/* 0x3231A0 */
void clip_sprites_depths_set(u16 a, u16 b, f32 x, f32 d) {
    s32 i;
    s32 n = 0;
    for (i = a; i <= b; i++) {
        g_clip_sprites[i].z = x + (d * n);
        n++;
    }
    g_clip_sprites[31].z = g_clip_sprites[19].z;
    g_clip_sprites[32].z = g_clip_sprites[20].z;
    g_clip_sprites[51].z = g_clip_sprites[41].z;
    g_clip_sprites[52].z = g_clip_sprites[42].z;
    g_clip_sprites[53].z = g_clip_sprites[43].z;
    g_clip_sprites[54].z = g_clip_sprites[44].z;
    g_clip_sprites[55].z = g_clip_sprites[45].z;
    g_clip_sprites[56].z = g_clip_sprites[46].z;
    g_clip_sprites[57].z = g_clip_sprites[47].z;
    g_clip_sprites[58].z = g_clip_sprites[48].z;
    g_clip_sprites[21].z = g_clip_sprites[59].z;
    g_clip_sprites[22].z = g_clip_sprites[60].z;
    g_clip_sprites[23].z = g_clip_sprites[61].z;
    g_clip_sprites[33].z = g_clip_sprites[59].z;
    g_clip_sprites[34].z = g_clip_sprites[60].z;
    g_clip_sprites[35].z = g_clip_sprites[61].z;
}
