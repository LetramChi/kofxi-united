/* 0x208000-0x208FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s8 b[12];
    s32 c;
    s8 d[0x4E];
    u8 e;
    u8 e2;
    u8 f;
    u8 g[3];
    u8 h;
    s8 i[0x487];
    u8 j;
} G_208290;

extern G_208290 *D_01C09BF8;
extern s8 D_003EF820[];
extern u8 D_01DDE818;

extern s8 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern void func_00155A10(void);
extern void func_001A4610(s32);
extern void func_001A4950(void);
extern void func_00207750(void);
extern void func_00207CA0(void);
extern void func_00208100(void);
extern void func_00208290(s32);
extern void func_002083A0(s32);
extern void task_set(void (*)(s32));

/* 0x208290 */
void func_00208290(s32 t) {
    func_00155A10();
    if (D_01DDE818 == 0) {
        func_001A4610(1);
        func_001A4950();
    }
    func_00155A10();
    D_01C09BF8->a = 0;
    D_01C09BF8->h = 0;
    D_01C09BF8->e = 0;
    D_01C09BF8->f = 0;
    D_01C09BF8->c = 0;
    D_01C09BF8->j = 0;
    D_01DDE818 = 0;
    func_00155B50(func_00207CA0, D_003EF820, 1, 0, t);
    func_00155B50(func_00208100, D_003EF820, 0, 0, t);
    func_00155B50(func_00207750, D_003EF820, 0, 0, t);
    task_set(func_002083A0);
    func_002083A0(0);
}
