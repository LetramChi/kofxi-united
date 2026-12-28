/* 0x205000-0x205FFF, part 9: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef enum { E0, E1, E2 } EN_205960;
typedef enum { F0 = -1, F1 = 1 } EF_205960;
typedef struct {
    s32 v;
} SV_205960;
typedef union {
    s32 v;
    u32 u;
    s16 h;
    s8 b;
    void *p;
} UV_205960;
typedef struct {
    s32 v : 32;
} BF_205960;
typedef struct {
    u32 v : 32;
} BU_205960;

extern s8 D_0039A200[][4];
extern u8 g_colorset_order[];

extern s32 colorset_cursor_to_character(s32, s32, u32);

static inline s8 *rA_205960(int n) {
    return D_0039A200[n];
}

static inline s8 *rB_205960(EN_205960 n) {
    return D_0039A200[n];
}

static inline s8 *rC_205960(unsigned int n) {
    return D_0039A200[n];
}

static inline s32 iA_205960(s32 n) {
    return n;
}

static inline s32 iB_205960(s32 n) {
    s32 r = n;
    return r;
}

static inline s32 iC_205960(s32 n) {
    return n - 0x18;
}

static inline s32 iD_205960(s32 n) {
    if (n) {
        return n;
    }
    return n;
}

static inline s32 iE_205960(s32 *n) {
    return *n;
}

static inline s32 iF_205960(s32 n) {
    s32 r;
    r = n;
    if (r) {
        r = n;
    }
    return r;
}

static inline s32 iG_205960(s32 n) {
    return n < 0 ? n : n;
}

/* 0x205960 */
s32 colorset_cursor_to_character(s32 cur, s32 old, u32 dir) {
    s32 c;
    s32 n;
    s32 found;
    s32 v;
    s8 side;
    s32 dist;
    s32 x;
    s8 *q;
    s32 y;
    s32 yy;
    s8 *p;
    u32 g;
    s32 r;
    if ((cur == old) || (old <= 0x20)) {
        return old;
    }
    if (cur < 0x20) {
        c = cur - 0x18;
        if (character_unlocked(g_colorset_order[old])) {
            return old;
        }
        p = D_0039A200[iC_205960(cur)];
        colorset_character_pair(c, &x, &y);
    } else {
        p = D_0039A200[cur - 0x20];
        q = p + dir;
        if (cur) {
        }
        colorset_character_pair(*q, &x, &y);
        p = D_0039A200[*q];
    }
    if (dir < 2) {
        v = y;
        r = x;
        n = 0;
        found = 0;
        for (dist = 8; !character_unlocked(r); y = v) {
            side = 3;
            if (y > 0x26) {
                side = 2;
            }
            while ((!n) || (x != r)) {
                colorset_character_pair(p[side], &x, &yy);
                p = D_0039A200[p[side]];
                if (character_unlocked(x)) {
                    g = game_abs(yy - y);
                    if (g < dist) {
                        v = yy;
                        found = 1;
                        dist = g;
                    }
                }
                n++;
            }
            if (found) {
                break;
            }
            colorset_character_pair(p[dir], &x, &yy);
            p = D_0039A200[p[dir]];
            n = 0;
            r = x;
            v = yy;
        }
        return (v == 0x7F) ? (0xFF) : (v);
    }
    while (!character_unlocked(x)) {
        if (p[dir] != 0xFF) {
            colorset_character_pair(p[dir], &x, &y);
            p = D_0039A200[p[dir]];
        } else {
            y = 0xFF;
            break;
        }
    }
    return y;
}
