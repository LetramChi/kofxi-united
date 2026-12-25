/* 0x203000-0x203FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 w0;
    s8 p4[0x58];
    s32 w5C;
    s8 p60[0x2E];
    u8 pal[0x400];
    s8 p48E[0x74];
    u8 n;
    s8 p503;
    u16 k[16];
    u8 ix[0x3EA][1];
    u16 h90E;
    s8 p910[0x188];
    u16 hA98;
} CC_203EA0;

extern CC_203EA0 *D_01C09BF8;
extern s8 *D_009BBDC8;
extern s8 *D_009EB7E0;
extern s8 D_003EF798[];
extern s8 D_003EF7A8[];
extern u16 *D_009EB7C8;
extern u8 D_003998A0[];
extern u8 D_009BBCC0[];
extern u8 D_009BDC9D;
extern u8 D_009BF240[][0x400];

extern s32 func_001A3DB0(s8 *, void *);
extern s32 sprintf(s8 *, s8 *, ...);
extern void *memcpy(void *, void *, u32);
extern void func_0018EC60(s32, s32);
extern void func_00203DA0(void);
extern void func_00203E40(s32);
extern void func_00203EA0(s32);

/* 0x203EA0 */
void func_00203EA0(s32 n) {
    s8 nm[0x100];
    s32 i;
    u16 k;
    if (n > 23) {
        sprintf(nm, D_003EF798, n);
    } else {
        sprintf(nm, D_003EF7A8, n);
    }
    D_009BBDC8 = D_009EB7E0;
    D_009BBCC0[n] = 0;
    func_001A3DB0(nm, D_009EB7E0);
    func_0018EC60(n, 0);
    D_01C09BF8->h90E = n;
    D_01C09BF8->hA98 = 0;
    D_009BDC9D = 0;
    func_00203DA0();
    D_01C09BF8->n = 0;
    D_01C09BF8->w5C = n;
    for (i = 0; i < 16; i++) {
        k = D_009EB7C8[i + (D_003998A0[D_01C09BF8->w0] * 16)];
        if (k != 0xFFFF) {
            (((u8 *)D_01C09BF8) + (n * 16))[D_01C09BF8->n + 0x524] = i;
            D_01C09BF8->k[D_01C09BF8->n++] = k;
        }
    }
    func_00203E40(D_009EB7C8[D_003998A0[D_01C09BF8->w0] * 16]);
    memcpy(D_01C09BF8->pal, D_009BF240[n], 0x400);
}
