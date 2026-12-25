/* 0x1A7000-0x1A7FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
    u64 d[2];
} QW_1A7D60;

extern QW_1A7D60 D_01BEFC50[];
extern QW_1A7D60 D_01BEFCC0[];
extern s32 D_009BE688;
extern u8 D_009CB282;

extern void func_00102810(s32, void *);
extern void func_0010CEE0(s32);
extern void main_loop_tail(u8);

/* 0x1A7D60 */
void main_loop_tail(u8 f) {
    if (D_009CB282) {
        D_01BEFC50[0].q = 0;
        D_01BEFC50[0].w[0] = 0x10000005;
        D_01BEFC50[1].d[0] = (((u64)1) << 60) | 4;
        D_01BEFC50[1].d[1] = 14;
        D_01BEFC50[2].d[0] =
            (((0 << 24) | (((u64)((f) ? (0) : (0x1180))) | (10 << 16))) | (((u64)0x2300) << 32)) | (((u64)10) << 48);
        D_01BEFC50[2].d[1] = 0x50;
        D_01BEFC50[3].d[0] = (((u64)448) << 32) | 640;
        D_01BEFC50[3].d[1] = 0x52;
        D_01BEFC50[4].d[0] = 0;
        D_01BEFC50[4].d[1] = 0x51;
        D_01BEFC50[5].d[0] = 2;
        D_01BEFC50[5].d[1] = 0x53;
        D_01BEFC50[6].q = 0;
        D_01BEFC50[6].w[0] = 0x70000000;
        func_0010CEE0(0);
        func_00102810(D_009BE688, D_01BEFC50);
        while ((*((volatile s32 *)0x1000A000)) & 0x100) {
        }
        func_0010CEE0(0);
        func_00102810(D_009BE688, D_01BEFCC0);
    }
}
