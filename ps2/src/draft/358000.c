/* 0x358000-0x358FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 q[16];
    s32 *w;
} TK_358030;

extern s8 D_00405640[];
extern s8 D_00405658[];
extern s8 D_009BA220;
extern u16 D_009E9718;
extern u16 save_unlock_mask;
extern void *D_01D11DB8;

extern TK_358030 *func_00155B50(void (*)(TK_358030 *), s8 *, s32, s32, s32);
extern s32 func_001A3DB0(s8 *, void *);
extern s32 sprintf(s8 *, s8 *, ...);
extern void *syMalloc(s32);
extern void func_00155A10(void);
extern void func_00155DA0(void (*)(TK_358030 *), s32);
extern void func_00358030(s32);
extern void func_003581E0(TK_358030 *);
extern void func_00358350(TK_358030 *);

/* 0x358030 */
void func_00358030(s32 arg) {
    u16 i;
    s8 name[0x40];
    func_00155A10();
    D_01D11DB8 = syMalloc(0x140000);
    for (i = 0; i < 16; i++) {
        if (D_009E9718 & (1 << i)) {
            D_009E9718 &= (1 << i) ^ 0xFFFF;
            if (i < 14) {
                save_unlock_mask |= 1 << i;
            }
            break;
        }
    }
    sprintf(name, D_00405640, i);
    func_001A3DB0(name, D_01D11DB8);
    *func_00155B50(func_00358350, D_00405658, 2, 4, 0)->w = 0;
    D_009BA220 = 0;
    func_00155DA0(func_003581E0, arg);
}
