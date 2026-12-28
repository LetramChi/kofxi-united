/* 0x342000-0x342FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a[40];
    u8 b[34];
} S_342940;

extern S_342940 save_gallery;

extern s32 gallery_complete(void);

/* 0x342940 */
s32 gallery_complete(void) {
    s32 i;
    for (i = 0; i < 40; i++) {
        if (save_gallery.a[i] != 0xFF) {
            return 0;
        }
    }
    for (i = 0; i < 34; i++) {
        if (save_gallery.b[i] != 0xFF) {
            return 0;
        }
    }
    return 1;
}
