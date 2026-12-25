/* 0x169000-0x169FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[0xDC];
    u32 f;
} O_1692F0;

extern s32 D_00362D10[];
extern s32 D_00362D34[];
extern s32 D_01DFBEE4;
extern s8 *D_00362CD0[];
extern s8 *D_00362CF4[];
extern s8 D_00361F50[];
extern s8 D_00362040[];
extern u8 D_009E9720;
extern u8 D_01DFBEDB;
extern u8 game_mode;

extern s32 func_001684E0(O_1692F0 *, s8 *, s32, s32);
extern s32 func_00171AB0(s32);
extern u16 func_00168420(s32);
extern u16 func_001692F0(O_1692F0 *);
extern u16 func_00169440(O_1692F0 *);
extern u16 func_00169590(O_1692F0 *);
extern u16 func_00169850(O_1692F0 *);
extern u8 func_00168D30(u16);

/* 0x1692F0 */
u16 func_001692F0(O_1692F0 *o) {
    u16 k = func_00168420(func_00171AB0(o->f));
    u8 b;
    if (game_mode == 7 && (o->f & 0xC) >> 2 == D_009E9720) {
        if (D_01DFBEDB) {
            k = 0;
        }
        if ((D_01DFBEE4 & 0x40000000) && (k & 1)) {
            k &= 0xFFFE;
        }
    }
    b = func_00168D30(k);
    if (k & 1) {
        return func_001684E0(o, D_00362CD0[b], D_00362D10[b], 0);
    }
    if (k & 2) {
        return func_001684E0(o, D_00362040, 5, 0);
    }
    return func_001684E0(o, D_00361F50, 10, 0);
}

/* 0x169440 */
u16 func_00169440(O_1692F0 *o) {
    u16 k = func_00168420(func_00171AB0(o->f));
    u8 b;
    if (game_mode == 7 && (o->f & 0xC) >> 2 == D_009E9720) {
        if (D_01DFBEDB) {
            k = 0;
        }
        if ((D_01DFBEE4 & 0x40000000) && (k & 1)) {
            k &= 0xFFFE;
        }
    }
    b = func_00168D30(k);
    if (k & 1) {
        return func_001684E0(o, D_00362CD0[b], D_00362D10[b], 0);
    }
    if (k & 2) {
        return func_001684E0(o, D_00362040, 5, 0);
    }
    return func_001684E0(o, D_00361F50, 10, 0);
}

/* 0x169590 */
u16 func_00169590(O_1692F0 *o) {
    u16 k = func_00168420(func_00171AB0(o->f));
    u8 b;
    if (game_mode == 7 && (o->f & 0xC) >> 2 == D_009E9720) {
        if (D_01DFBEDB) {
            k = 0;
        }
        if ((D_01DFBEE4 & 0x40000000) && (k & 1)) {
            k &= 0xFFFE;
        }
    }
    b = func_00168D30(k);
    if (k & 1) {
        return func_001684E0(o, D_00362CF4[b], D_00362D34[b], 0);
    }
    if (k & 2) {
        return func_001684E0(o, D_00362040, 5, 0);
    }
    return func_001684E0(o, D_00361F50, 10, 0);
}

/* 0x169850 */
u16 func_00169850(O_1692F0 *o) {
    u16 k = func_00168420(func_00171AB0(o->f));
    u8 b;
    if (game_mode == 7 && (o->f & 0xC) >> 2 == D_009E9720) {
        if (D_01DFBEDB) {
            k = 0;
        }
        if ((D_01DFBEE4 & 0x40000000) && (k & 1)) {
            k &= 0xFFFE;
        }
    }
    b = func_00168D30(k);
    if (k & 1) {
        return func_001684E0(o, D_00362CD0[b], D_00362D10[b], 0);
    }
    if (k & 2) {
        return func_001684E0(o, D_00362040, 5, 0);
    }
    return func_001684E0(o, D_00361F50, 10, 0);
}
