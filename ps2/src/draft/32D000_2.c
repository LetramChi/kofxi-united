/* 0x32D000-0x32DFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
} E_32DEE0;

extern E_32DEE0 *D_01DA4790;
extern s32 D_01DCF368;
extern s8 D_003D1820[];
extern s8 D_009E9700;
extern s8 D_01DCF3C0[];
extern s8 D_01DDE760[];
extern u8 D_0092F35B;
extern u8 D_009E9708;

extern s32 func_0032CF90(s32, s32);
extern s32 func_0032D170(void);
extern void func_00101150(s32, s32);
extern void func_001014C8(void *, s16, s32, s32, s32, s32, s32, s32);
extern void func_001017F0(void *, void *);
extern void func_0010CEE0(s32);
extern void func_0032C890(s32, s32);
extern void func_0032D220(void);
extern void func_0032DEE0(u16, u16, E_32DEE0 *, s8 *);
extern void syFree(s32);

/* 0x32D170 */
s32 func_0032D170(void) {
    s32 temp_v0;

    temp_v0 = func_0032CF90((s32)(D_003D1820 + (D_0092F35B * 0x14)), 0x400000);
    D_01DCF368 = temp_v0;
    func_0032C890(5, temp_v0);
    return 1;
}

/* 0x32D220 */
void func_0032D220(void) {
    s32 temp_a0;
    s32 var_s2;
    s32 *var_s1;
    u8 *var_s0;

    var_s2 = 0;
    var_s1 = &D_009E9708;
    var_s0 = &D_009E9700;
    do {
        temp_a0 = *var_s1;
        if (temp_a0 != 0) {
            syFree(temp_a0);
        }
        *var_s0 = 0xFF;
        var_s2 += 1;
        *var_s1 = 0;
        var_s1 += 1;
        var_s0 += 1;
    } while (var_s2 < 3);
}

/* 0x32DEE0 */
void func_0032DEE0(u16 u, u16 v, E_32DEE0 *p, s8 *b) {
    s8 *s;
    u16 x, y, h, n;
    if (p == D_01DA4790) {
        return;
    }
    if (p->a && p->b == 0) {
        n = p->a;
        p++;
        s = b + n * 64 / 2;
        func_001014C8(D_01DDE760, 0x3480, 8, 0x14, 0, 0, (s16)(u * 8), (s16)(v * 8));
        func_0010CEE0(0);
        func_001017F0(D_01DDE760, s);
        func_00101150(0, 0);
    } else {
        func_001014C8(D_01DDE760, 0x3480, 8, 0x14, 0, 0, (s16)(u * 8 + 8), (s16)(v * 8 + 8));
        func_0010CEE0(0);
        func_001017F0(D_01DDE760, D_01DCF3C0);
        func_00101150(0, 0);
        for (; p->a;) {
            h = p->b;
            {
                u16 n = p->a;
                y = p->c;
                x = p->d;
                p++;
                s = b + (n << 6) / 2;
            }
            func_001014C8(D_01DDE760, 0x3480, 8, 0x14, (s16)(y * 8), (s16)(x * 8), 8, (s16)(h * 8));
            func_0010CEE0(0);
            func_001017F0(D_01DDE760, s);
            func_00101150(0, 0);
        }
    }
    D_01DA4790 = p;
}
