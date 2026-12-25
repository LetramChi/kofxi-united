/* 0x311000-0x311FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 *D_01D50990;
extern s32 D_01D4D920;
extern s32 D_01D4D948;
extern s8 *D_01D4D950;
extern s8 D_01D4D970[];

extern void func_0010CEE0(s32);
extern void func_00311AE0(void);
extern void func_00311C00(s32, s32, u16, u16, u16);
extern void func_00311E90(void);
extern void func_00311EB0(void);
extern void func_00311F50(u8, u8);

/* 0x311E90 */
void func_00311E90(void) {
    D_01D4D950 = D_01D4D970;
}

/* 0x311F50 */
void func_00311F50(u8 a, u8 b) {
    s32 x = 12, y = 16;
    u16 *s;
    func_0010CEE0(0);
    s = (u16 *)((s8 *)D_01D50990 + D_01D50990[b + a * D_01D4D920]);
    D_01D4D948 = 0;
    func_00311AE0();
    func_00311E90();
    while (*s != 0xFFFF) {
        if (*s == 0xFFFE) {
            x = 12;
            y += 24;
        } else if (*s == 0xFFFD) {
            x += 24;
        } else {
            func_00311C00(x, y, *s / 100, *s % 10 * 24, *s % 100 / 10 * 24);
            D_01D4D948++;
            if (D_01D4D948 == 64) {
                func_00311EB0();
                D_01D4D948 = 0;
            }
            x += 24;
        }
        s++;
    }
    func_00311EB0();
}
