/* 0x321000-0x321FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 chr;
} M_321410;

extern s32 member_files_load_now(M_321410 *, s32);
extern void member_palette_load_other(M_321410 *, u8);
extern void helper_file_load(s32, s32);
extern void character_file_load_now(s32);

/* 0x321410 */
s32 member_files_load_now(M_321410 *m, s32 at) {
    u8 c;
    if (m->chr == 0xFF) {
        m->chr = 0;
    }
    c = m->chr;
    character_file_load_now(c);
    member_palette_load_other(m, at);
    helper_file_load(c, 0);
    helper_file_load(c, 1);
    return 0;
}
