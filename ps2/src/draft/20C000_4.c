/* 0x20C000-0x20CFFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
} QW_20C040;

extern QW_20C040 *D_01C0A480;
extern QW_20C040 *D_01C0A488;
extern QW_20C040 D_700000C0[];
extern s32 D_009BE688;

extern void func_00102810(s32, void *);
extern void func_0010CEE0(s32);
extern void func_0020C760(s32, s32, s32);
extern void func_0020CB50(s32, s32, u16 *);

/* 0x20CB50 */
void func_0020CB50(s32 x, s32 y, u16 *s) {
    s32 n;
    D_01C0A488 = &D_700000C0[0];
    for (D_01C0A480 = D_01C0A488 + 1; (*s) != 0xFFFF; x += 0x10) {
        func_0020C760(x, y, *s);
        s++;
    }
    D_01C0A488->q = 0;
    n = D_01C0A480 - D_01C0A488;
    D_01C0A488->w[0] = n + 0x0FFFFFFF;
    D_01C0A488[n].q = 0;
    D_01C0A488[n].w[0] = 0x70000000;
    func_0010CEE0(0);
    func_00102810(D_009BE688, D_01C0A488);
}
