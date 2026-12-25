/* 0x18E000-0x18EFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    void *p;
    s8 a[0x94];
} C_18EA60;

extern C_18EA60 D_009BBDC8[];
extern s8 D_009BBCC0[];
extern u8 D_009BBC40[];
extern u8 D_009BBD40;

extern s16 func_0018E7A0(void);
extern s32 func_0018EA60(s32);
extern s32 func_0032D2A0(s32);
extern void *func_001A4E80(s32);
extern void *func_0032C8B0(u16, s32);
extern void *syMalloc(s32);
extern void func_0018EC60(s32, u8);
extern void func_001A3DB0(void *, void *);
extern void func_0032D010(void *, s32);
extern void func_0032D300(s32);

/* 0x18EA60 */
s32 func_0018EA60(s32 n) {
    s8 b[0x40];
    u16 w77;
    u8 w9646 = func_0018E7A0();
    s32 r;
    if (((u8 *)D_009BBCC0)[(u16)n] != 0xFF) {
        return 1;
    }
    D_009BBC40[(u16)n] = w9646;
    w77 = n;
    func_0032D010(b, w77);
    if (w77 == 0x30) {
        D_009BBDC8[w9646].p = func_0032C8B0(5, 12);
    } else if (w77 == 0x31) {
        D_009BBDC8[w9646].p = func_0032C8B0(5, 13);
    } else if (w77 == 0x28) {
        (*(w9646 + D_009BBDC8)).p = func_0032C8B0(5, 11);
    } else if ((r = func_0032D2A0((u16)n)) != 0) {
        u16 t8980;
        D_009BBDC8[w9646].p = func_001A4E80(r);
        func_0032D300(t8980 = (n = n));
    } else {
        D_009BBDC8[w9646].p = syMalloc(0x183800);
        func_001A3DB0(b, D_009BBDC8[w9646].p);
    }
    func_0018EC60(n, w9646);
    ((u8 *)D_009BBCC0)[(u16)n] = w9646;
    D_009BBD40 += 1;
    return 1;
}
