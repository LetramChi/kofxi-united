/* 0x340000-0x340FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
} R_302AE0;

extern R_302AE0 D_003D3C38;
extern R_302AE0 D_003D3C44;
extern R_302AE0 D_003D3C50;
extern R_302AE0 D_003D3C5C;
extern s32 D_003D3EE8[];
extern s32 D_01DDE7E8;
extern s32 D_01DDEA64;
extern s32 D_01DDEA68;
extern s32 D_01DDEA74;
extern s32 D_01DDEA78;
extern u8 D_01DDE818;

extern s32 func_0032FD40(void);
extern void func_00301600(s32);
extern void func_00301AE0(s32, s32);
extern void func_00302AE0(R_302AE0 *, s32, s32);
extern void func_00302E50(R_302AE0 *, s32, s32, s32, s32, s32);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00340E10(void);
extern void func_003417F0(s32);
extern void func_00341CC0(void);

/* 0x340E10 */
void func_00340E10(void) {
    if (D_01DDE818 == 0) {
        D_01DDE818++;
        func_00301AE0(0, 1);
        func_00301600(4);
        func_00302EA0(0, -16, -1, 0x280, 0x1E0, 0, 0, 16, 16, (u8)D_01DDE7E8, 0, 0);
    } else if (D_01DDE818 == 1) {
        func_003417F0(D_01DDEA68 + D_01DDEA64 * D_003D3EE8[D_01DDEA78]);
        D_01DDE7E8 = 0xFF;
        D_01DDE818++;
        func_0032FD40();
    } else {
        func_00341CC0();
        if (D_01DDEA74) {
            func_00302E50(&D_003D3C5C, 0, 0x17C, 0x280, 0x40, 0xA0);
            func_00302AE0(&D_003D3C38, 0, 0x17C);
            func_00302AE0(&D_003D3C44, 0xC0, 0x17C);
            func_00302AE0(&D_003D3C50, 0x1C0, 0x17C);
        }
        if (D_01DDE818 == 2 && func_0032FD40()) {
            D_01DDE818 = 3;
        }
    }
}
