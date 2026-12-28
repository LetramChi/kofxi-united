/* 0x32D000-0x32DFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_preloaded_files[];
extern u8 g_preloaded_characters[];

extern s32 preloaded_find(u8);
extern s32 preloaded_free_count(void);

/* 0x32D2A0 */
s32 preloaded_find(u8 c) {
    s32 i;
    if (c == 0xFF) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (g_preloaded_characters[i] == c) {
            return g_preloaded_files[i];
        }
    }
    return 0;
}

/* 0x32D390 */
s32 preloaded_free_count(void) {
    s32 n = 0;
    s32 i;
    for (i = 0; i < 3; i++) {
        if (g_preloaded_characters[i] == 0xFF) {
            n++;
        }
    }
    return n;
}
