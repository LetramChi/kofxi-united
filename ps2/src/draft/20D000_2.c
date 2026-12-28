/* 0x20D000-0x20DFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
    u16 e;
    u16 f;
} Q_20D320;

extern Q_20D320 D_0039A880[];
extern s32 D_01C0A080;
extern s8 D_0039A390[];

extern s32 glyph_of_ascii(s32);
extern void please_wait_tile_draw(s32, s32, u16, u16, u16, u16, u16);
extern void please_wait_letter_draw(s32, s32, s32);
extern void glyphs_from_ascii(s16 *, u8 *);
extern void glyphs_to_sjis(u16 *, u16 *);

/* 0x20D320 */
void please_wait_letter_draw(s32 x, s32 y, s32 i) {
    Q_20D320 *q = &D_0039A880[i];
    please_wait_tile_draw(x, y, q->a, q->b, q->c, q->d, q->e);
    D_01C0A080++;
}

/* 0x20D730 */
void glyphs_from_ascii(s16 *arg0, u8 *arg1) {
    u16 *var_s1;
    u8 *var_s0;
    u8 var_a0;

    var_s1 = arg0;
    var_a0 = *arg1;
    var_s0 = arg1;
    if (var_a0 != 0) {
        do {
            *var_s1 = glyph_of_ascii((s32)var_a0);
            var_s0 += 1;
            var_a0 = *var_s0;
            var_s1 += 1;
        } while (var_a0 != 0);
    }
    *var_s1 = 0xFFFF;
}

/* 0x20D910 */
void glyphs_to_sjis(u16 *arg0, u16 *arg1) {
    u16 *var_a0;
    u16 *var_a1;
    u16 var_v1;

    var_a0 = arg0;
    var_a1 = arg1;
    var_v1 = *var_a1;
    if (var_v1 != 0xFFFF) {
        do {
            var_a1 += 1;
            *var_a0 = *(u16 *)(D_0039A390 + (var_v1 * 2));
            var_v1 = *var_a1;
            var_a0 += 1;
        } while (var_v1 != 0xFFFF);
    }
    *var_a0 = 0;
}
