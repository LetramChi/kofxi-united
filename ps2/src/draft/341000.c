/* 0x341000-0x341FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern f32 D_01DDEA94;
extern s32 D_01DDE8F8;
extern s32 D_01DDE900;
extern s32 D_01DDEA30;
extern s32 D_01DDEA38;
extern s32 D_01DDEA40;
extern s32 D_01DDEA48;
extern s32 D_01DDEA60;
extern s32 D_01DDEA64;
extern s32 D_01DDEA68;
extern s32 D_01DDEA74;
extern s32 D_01DDEA78;
extern s32 D_01DDEA7C;
extern s32 D_01DDEA98;
extern s32 D_01DDEA9C;
extern s8 *D_01DDEA58;
extern s8 D_00405000[];
extern s8 D_00405020[];
extern s8 D_00405040[];
extern s8 D_00405060[];
extern s8 D_00405080[];
extern u32 D_01DDEAA8;
extern u32 D_01DDEAAC;
extern u8 D_01DDE818;
extern u8 D_009BECB8[];
extern u8 save_gallery[];
#ifdef KOFXI_PORT
extern u8 *port_gallery(void);           /* with what the player's options open; the save keeps its own */
#define save_gallery port_gallery()
#define D_009BECB8 (port_gallery() + 40)
#endif

extern s32 func_00341640(s32);
extern s32 func_003416C0(s32);
extern s32 func_00341910(s32);
extern s32 sprintf(s8 *, s8 *, ...);
extern void func_001A3F30(s8 *, void *, s32);
extern void func_00341080(void);
extern void func_003410B0(void);
extern void func_00341170(void);
extern void func_00341190(void);
extern void func_00341720(s32);
extern void func_00341C70(void);

/* 0x341080 */
void func_00341080(void) {
    D_01DDEA60 = 1;
    D_01DDEA64 = 0;
    D_01DDEA68 = 0;
    D_01DDEA7C = 0;
    D_01DDEA74 = 1;
}

/* 0x3410B0 */
void func_003410B0(void) {
    f32 a, b;
    D_01DDEA98 = 0;
    D_01DDEA9C = 0;
    a = 640.0f / D_01DDEAA8;
    b = 448.0f / D_01DDEAAC;
    D_01DDEA94 = a > b ? b : a;
}

/* 0x341170 */
void func_00341170(void) {
    D_01DDEA38 = D_01DDEA48 + 0x10;
    D_01DDE900 = 0;
}

/* 0x341190 */
void func_00341190(void) {
    D_01DDEA30 = D_01DDEA40 + 0x10;
    D_01DDE8F8 = 0;
}

/* 0x341640 */
s32 func_00341640(s32 i) {
    if (D_01DDEA78 == 0) {
        return *(D_01DDEA64 * 18 + (save_gallery + i));
    }
    if (D_01DDEA78 == 1) {
        return 1;
    }
    if (D_01DDEA78 == 2) {
        return *(D_01DDEA64 * 9 + (D_009BECB8 + i));
    }
}

/* 0x3416C0 */
s32 func_003416C0(s32 i) {
    if (D_01DDEA78 == 0) {
        return save_gallery[i];
    }
    if (D_01DDEA78 == 1) {
        return 1;
    }
    if (D_01DDEA78 == 2) {
        return D_009BECB8[i];
    }
}

/* 0x341720 */
void func_00341720(s32 n) {
    s8 b[32];
    if (D_01DDEA78 == 0) {
        if (n < 32) {
            sprintf(b, D_00405000, n + 1);
        } else {
            sprintf(b, D_00405020, n + 1);
        }
    } else if (D_01DDEA78 == 1) {
        if (n < 32) {
            sprintf(b, D_00405040, n + 1);
        } else {
            sprintf(b, D_00405060, n + 1);
        }
    } else {
        sprintf(b, D_00405080, n + 1);
    }
    func_001A3F30(b, D_01DDEA58, 0x500000);
}

/* 0x341C70 */
void func_00341C70(void) {
    if ((D_01DDEA60 != 0) && (D_01DDEA60 == 2) && ((s32)D_01DDE818 >= 2)) {
        func_00341910(D_01DDEA60);
    }
}
