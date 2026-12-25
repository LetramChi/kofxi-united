/* 0x207000-0x207FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
    u64 d[2];
    s64 s[2];
} QW_207F10;
typedef struct {
    s16 a[4];
} R4_207F10;
typedef struct {
    s8 q[0x502];
    u8 k502;
} G_207F10;

extern G_207F10 *D_01C09BF8;
extern s16 D_0039A368[];
extern s16 D_0039A370[];
extern s16 D_0039A378[];
extern s32 *D_01C0A488;
extern s32 D_009BE688;
extern s32 D_009EB7E8;
extern s32 D_01C0A060;
extern s32 D_01C0A068;
extern s8 *D_01C0A480;
extern u8 D_0039A360[][3];
extern u8 D_01DDE818;

extern void func_00102810(s32, void *);
extern void func_0010CEE0(s32);
extern void func_002076C0(void);
extern void func_00207CF0(s16 *, s16 *, u8, u8, u8, u8);
extern void func_00207F10(void);
extern void func_0020C180(s32);
extern void func_0020C440(s32, s32);
extern void func_00303440(void);

/* 0x207F10 */
void func_00207F10(void) {
    s32 i;
    s16 ys[4] = {40, 40, 0, 0};
    ys[3] = (ys[2] = (D_01C09BF8->k502 * 16) + 0x3C);
    func_00207CF0(D_0039A368, D_0039A370, 0, 0, 0, 0x40);
    func_00303440();
    if (D_01C0A060 & 1) {
        func_0020C180(D_009EB7E8);
    }
    if (D_01DDE818) {
        func_00207CF0(D_0039A378, ys, 0x22, 0x22, 0x22, 0x80);
        func_002076C0();
    }
    if (D_01C0A068) {
        for (i = 0; i < 3; i++) {
            func_0020C440(i, (*(D_0039A360 + D_01DDE818))[i]);
        }
        *((s128_1A0F90 *)D_01C0A488) = 0;
        i = (D_01C0A480 - D_01C0A488) / 16;
        *D_01C0A488 = i + 0x0FFFFFFF;
        *((s128_1A0F90 *)(((s8 *)D_01C0A488) + (i * 16))) = 0;
        *((s32 *)((i * 16) + ((s8 *)D_01C0A488))) = 0x70000000;
        func_0010CEE0(0);
        func_00102810(D_009BE688, D_01C0A488);
    }
    D_01C0A060 = 0;
    D_01C0A068 = 0;
    D_01C0A480 = ((s8 *)D_01C0A488) + 0x10;
    while ((*((volatile s32 *)0x1000A000)) & 0x100) {
    }
}
