/* 0x206000-0x206FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x61];
    u8 a;
    u8 b;
    u8 c;
    s8 q[0x48C];
    u8 z;
} G_2066A0;

extern G_2066A0 *D_01C09BF8;
extern s8 D_00399E90[];
extern s8 D_00399EA8[];
extern s8 D_00399F14[];
extern s8 D_00399F20[];
extern s8 D_0039A028[];

extern void func_00204440(void);
extern void func_00204480(s32, s32, void *);
extern void func_00204B00(s32, s32, s32, void *);
extern void func_00204B10(s32, s32, s32);
extern void func_00204BE0(s32, s32);
extern void func_002066A0(void);

/* 0x2066A0 */
void func_002066A0(void) {
    if (D_01C09BF8->z) {
        return;
    }
    switch (D_01C09BF8->b) {
    case 4:
        if (D_01C09BF8->a) {
            if (D_01C09BF8->c) {
                func_00204480(0x160, 0x174, D_00399F14);
            } else {
                func_00204480(0x160, 0x174, D_00399F20);
            }
        }
        func_00204480(0x1E0, 0x174, D_00399EA8);
        break;
    default:
        func_00204480(0x140, D_01C09BF8->b * 16 + 0x130, D_0039A028);
        func_00204B00(0x1E0, 0x174, 0x40, D_00399E90);
    }
    func_00204440();
    if (D_01C09BF8->b == 0) {
        func_00204BE0(0x1F0, 0x130);
    } else {
        func_00204B10(0x1F0, 0x130, 0x80);
    }
}
