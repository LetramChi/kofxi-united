/* 0x321000-0x321FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 chr;
} M_321410;

extern s32 func_00321410(M_321410 *, s32);
extern void func_0012ED00(M_321410 *, u8);
extern void func_00163150(s32, s32);
extern void func_0018EA60(s32);

/* 0x321410 */
s32 func_00321410(M_321410 *m, s32 at) {
    u8 c;
    if (m->chr == 0xFF) {
        m->chr = 0;
    }
    c = m->chr;
    func_0018EA60(c);
    func_0012ED00(m, at);
    func_00163150(c, 0);
    func_00163150(c, 1);
    return 0;
}
