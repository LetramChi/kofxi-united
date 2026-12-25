/* 0x341000-0x341FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern f32 D_01DDEA94;
extern f32 D_01DDEA98;
extern f32 D_01DDEA9C;
extern s32 D_01DDE900;
extern s8 *D_01DDEA58;
extern s8 D_01DDE9D0[];
extern u32 D_01DDEAA0;
extern u32 D_01DDEAA4;
extern u32 D_01DDEAA8;
extern u32 D_01DDEAAC;

extern void func_00101150(s32, s32);
extern void func_001014C8(void *, s16, s16, s16, s16, s16, s16, s16);
extern void func_001017F0(void *, void *);
extern void func_0010CEE0(s32);
extern void func_00341170(void);
extern void func_003414A0(s32, s32);
extern void func_00341860(void);
extern void func_00341910(void);

/* 0x341910 */
void func_00341910(void) {
    s32 x1;
    s32 x;
    s32 y0 = 0;
    s32 y1;
    s32 t;
    func_00341170();
    y1 = D_01DDEA94 * 128.0f;
    x1 = ((s32)((((D_01DDEAA8 / 2.0f) * D_01DDEA94) + 320.0f) - D_01DDEA98)) / y1;
    if (x1 == 0) {
        x1 = 1;
    }
    if (D_01DDEA9C >= 0.0f) {
        t = (((D_01DDEAAC / 2.0f) * D_01DDEA94) + 224.0f) - D_01DDEA9C;
        if (t > 0) {
            y1 = t / y1;
        } else {
            y1 = 1;
        }
        if (y1 == 0) {
            y1 = 1;
        }
    } else {
        t = ((s32)(D_01DDEA9C + (((D_01DDEAAC / 2.0f) * D_01DDEA94) + 224.0f))) / y1;
        y1 = D_01DDEAA4;
        y0 = y1 - (t + 3);
        if (y0 < 0) {
            y0 = 0;
        }
    }
    x1++;
    y1++;
    if (x1 > D_01DDEAA0) {
        x1 = D_01DDEAA0;
    }
    if (y1 > D_01DDEAA4) {
        y1 = D_01DDEAA4;
    }
    for (; y0 < y1; y0++) {
        for (x = 0; x < x1; x++) {
            func_001014C8(D_01DDE9D0, (D_01DDE900 * 512) + 0x3480, 4, 0, 0, 0, 0x80, 0x80);
            func_0010CEE0(0);
            func_001017F0(D_01DDE9D0, ((s32 *)D_01DDEA58) + (((x + (y0 * D_01DDEAA0)) * 0x4000) + 4));
            func_00101150(0, 0);
            func_003414A0(x, y0);
            if ((++D_01DDE900) == 2) {
                func_00341860();
                D_01DDE900 = 0;
            }
        }
    }
    func_00341860();
}
