/* 0x18E000-0x18EFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    void *p;
    s8 a[0x94];
} C_18EA60;

extern C_18EA60 D_009BBDC8[];
extern s8 g_character_slot[];
extern u8 g_character_load_slot[];
extern u8 g_character_slot_next;

extern s16 character_slot_free_find(void);
extern s32 character_file_load_now(s32);
extern s32 preloaded_find(s32);
extern void *heap_block_size(s32);
extern void *file_part(u16, s32);
extern void *syMalloc(s32);
extern void character_sections_find(s32, u8);
extern void disc_file_read(void *, void *);
extern void character_file_name(void *, s32);
extern void preloaded_forget(s32);

/* 0x18EA60 */
s32 character_file_load_now(s32 n) {
    s8 b[0x40];
    u16 w77;
    u8 w9646 = character_slot_free_find();
    s32 r;
    if (((u8 *)g_character_slot)[(u16)n] != 0xFF) {
        return 1;
    }
    g_character_load_slot[(u16)n] = w9646;
    w77 = n;
    character_file_name(b, w77);
    if (w77 == 0x30) {
        D_009BBDC8[w9646].p = file_part(5, 12);
    } else if (w77 == 0x31) {
        D_009BBDC8[w9646].p = file_part(5, 13);
    } else if (w77 == 0x28) {
        (*(w9646 + D_009BBDC8)).p = file_part(5, 11);
    } else if ((r = preloaded_find((u16)n)) != 0) {
        u16 t8980;
        D_009BBDC8[w9646].p = heap_block_size(r);
        preloaded_forget(t8980 = (n = n));
    } else {
        D_009BBDC8[w9646].p = syMalloc(0x183800);
        disc_file_read(b, D_009BBDC8[w9646].p);
    }
    character_sections_find(n, w9646);
    ((u8 *)g_character_slot)[(u16)n] = w9646;
    g_character_slot_next += 1;
    return 1;
}
