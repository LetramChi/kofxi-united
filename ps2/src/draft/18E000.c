/* 0x18E000-0x18EFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern u8 g_character_slot[];

extern s32 file_read(s32);
extern s32 disc_file_read(s32, s32);
extern s32 disc_file_place();
extern s32 syMalloc(s32);
extern u8 character_slot_free_find(void);

/* 0x18E750 */
s32 file_read(s32 arg0) {
    s32 temp_v0;

    temp_v0 = syMalloc(disc_file_place());
    disc_file_read(arg0, temp_v0);
    return temp_v0;
}

/* 0x18E7A0 */
u8 character_slot_free_find(void) {
    u8 n;
    s32 i;
    s32 ok;
    for (n = 0; n < 32; n++) {
        u8 *p;
        ok = 1;
        p = g_character_slot;
        for (i = 0; i < 128; i++) {
            if (*p++ == n) {
                ok = 0;
            }
        }
        if (ok) {
            return n;
        }
    }
    return 0xFF;
}
