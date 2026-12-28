/* 0x205000-0x205FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x5C];
    s32 pg;
    s8 q[4];
    u8 a;
    u8 b;
    s8 r[0x4BE];
    u8 t[1];
} G_205180;

extern G_205180 *g_colorset;
extern s8 *D_009EB7D0;
extern u8 D_003998D0[];

extern s32 colorset_swizzle_color(s32, s32);
extern s32 colorset_next_character(s32, s32);
extern s32 character_unlocked(u8);
extern void colorset_color_original_get(u8 *, u8 *, u8 *, s32, s32);
extern void colorset_color_get_rgba(s32 *, s32, s32);
extern void colorset_preset_get_rgba(s32 *, s32, s32);
extern void colorset_color_put(u8, u8, u8, s32, s32);
extern void colorset_row_to_screen(s32);
extern void colorset_rows_to_screen(void);
extern void colorset_color_to_screen(void);
extern void colorset_column_to_screen(s32, s32);
extern void colorset_presets_to_screen(void);
extern void colorset_row_restore(s32);
extern void colorset_rows_restore(void);
extern void colorset_color_restore(s32, s32);
extern void colorset_character_pair(s32, s32 *, s32 *);

static inline s32 no_205860(u8 c) {
    return character_unlocked(c) == 0;
}

static inline s32 small_205860(s32 b) {
    return b <= 0x20;
}

static inline s32 bef_205860(s32 a, s32 b) {
    return a < b && a != 0;
}

static inline s32 bef2_205860(s32 a, s32 b) {
    if (a < b) {
        return a != 0;
    }
    return 0;
}

static inline s32 bef3_205860(s32 a, s32 b) {
    s32 r = 0;
    if (a < b) {
        r = a != 0;
    }
    return r;
}

/* 0x205130 */
s32 colorset_swizzle_color(s32 a, s32 b) {
    s32 n = b + a * 16;
    if (a % 2) {
        if (b < 8) {
            n -= 8;
        }
    } else {
        if (b > 7) {
            n += 8;
        }
    }
    return n;
}

/* 0x205180 */
void colorset_row_to_screen(s32 a) {
    s32 n, v;
    s32 *p = (s32 *)(D_009EB7D0 + 0x20400);
    for (n = 1; n < 16; n++) {
        colorset_color_get_rgba(&v, a, n);
        p[colorset_swizzle_color(a, n)] = v;
    }
}

/* 0x205210 */
void colorset_rows_to_screen(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        colorset_row_to_screen(var_s0);
        var_s0 += 1;
    } while (var_s0 < 0x10);
}

/* 0x205250 */
void colorset_color_to_screen(void) {
    s32 v;
    s32 *p;
    s32 k;
    u8 c = g_colorset->t[g_colorset->b + g_colorset->pg * 16];
    colorset_color_get_rgba(&v, c, g_colorset->a + 1);
    p = (s32 *)(D_009EB7D0 + 0x20400);
    k = colorset_swizzle_color(c, g_colorset->a + 1);
    p += k;
    *p = v;
}

/* 0x205390 */
void colorset_column_to_screen(s32 i, s32 n) {
    s32 v;
    s32 *p;
    s32 k;
    colorset_color_get_rgba(&v, i, n + 1);
    p = (s32 *)(D_009EB7D0 + 0x20400);
    k = colorset_swizzle_color(g_colorset->t[i], n + 1);
    p += k;
    *p = v;
}

/* 0x205410 */
void colorset_presets_to_screen(void) {
    s32 b, a, v;
    for (a = 0; a < 12; a++) {
        for (b = 1; b < 16; b++) {
            s32 *p;
            s32 k;
            colorset_preset_get_rgba(&v, a, b);
            p = (s32 *)(D_009EB7D0 + 0x40800);
            k = colorset_swizzle_color(a + 1, b);
            p += k;
            *p = v;
        }
    }
}

/* 0x205750 */
void colorset_row_restore(s32 k) {
    s32 i;
    u8 a, b, c;
    for (i = 1; i < 16; i++) {
        colorset_color_original_get(&a, &b, &c, k, i);
        colorset_color_put(a, b, c, k, i);
    }
}

/* 0x2057C0 */
void colorset_rows_restore(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        colorset_row_restore(var_s0);
        var_s0 += 1;
    } while (var_s0 < 0x10);
}

/* 0x205800 */
void colorset_color_restore(s32 k, s32 i) {
    u8 a, b, c;
    colorset_color_original_get(&a, &b, &c, k, i);
    colorset_color_put(a, b, c, k, i);
}

/* 0x205860 */
s32 colorset_next_character(s32 a, s32 b) {
    s32 i;
    s32 z;
    if (a == b) {
        return b;
    }
    z = b < 33;
    if (!z) {
        z = 0;
        if (a < b) {
            z = a != 0;
        }
        if (z) {
            i = b - 0x20;
            for (b = 0; (i < 15) && (z = D_003998D0[i]); i++) {
                if (character_unlocked(z)) {
                    b = i + 0x20;
                    break;
                }
            }
        } else {
            i = b - 0x20;
            for (b = 0x20; i >= 0; i--) {
                z = !character_unlocked(D_003998D0[i]);
                if (!z) {
                    b = i + 0x20;
                    break;
                }
            }
        }
    }
    return b;
}

/* 0x205C30 */
void colorset_character_pair(s32 c, s32 *a, s32 *b) {
    *b = c + 32;
    if (c == 127) {
        *a = 255;
        *b = 255;
    } else if (c > 0) {
        *a = D_003998D0[c];
    } else {
        *a = c + 32;
    }
}
