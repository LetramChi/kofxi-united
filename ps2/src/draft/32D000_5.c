/* 0x32D000-0x32DFFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 chr;
    u8 c[2];
    u8 d;
    u8 e[3];
    u8 f[24];
} M_13B460;
typedef struct {
    s8 q[0x14C];
    M_13B460 m[7];
    s8 r[0x1C];
} T_13B460;

extern T_13B460 teams[];
extern s32 g_file_slots[];
extern s32 g_preloaded_files[];
extern u8 g_voice_read_step;
extern u8 g_preloaded_characters[];
extern u8 g_preload_step;

extern s32 file_slots_status(s32, s32);
extern s32 heap_alloc_from_top(s32);
extern s32 preloaded_find(s32);
extern s32 preloaded_free_count(void);
extern s32 preloaded_free_slot(void);
extern void file_slots_clear(void);
extern void file_load_into(void *, s32 *, s32 *);
extern void character_file_name(void *, s32);
extern void preload_members_step(void);

/* 0x32D410 */
void preload_members_step(void) {
    s32 i;
    s32 *p;
    u8 c;
    s8 b[0x100];
    switch (g_preload_step) {
    case 0:
        if (g_voice_read_step) {
            break;
        }
        g_preload_step++;
    case 1:
        if (preloaded_free_count() == 0) {
            g_preload_step = 0xFF;
            break;
        }
        c = teams[1].m[2].d;
        if (c == 0xFF) {
            g_preload_step += 2;
            break;
        }
        if (preloaded_find(c)) {
            g_preload_step += 2;
            break;
        }
        if ((s8)file_slots_status(0, 0) == -1) {
            character_file_name(b, c);
            i = preloaded_free_slot();
            g_preloaded_files[i] = heap_alloc_from_top(0x183800);
            g_preloaded_characters[i] = c;
            file_load_into(b, g_file_slots, &g_preloaded_files[i]);
            g_preload_step++;
        }
        break;
    case 2:
        if ((s8)file_slots_status(0, 0) == -2) {
            break;
        }
        file_slots_clear();
        g_preload_step++;
    case 3:
        if (preloaded_free_count() == 0) {
            g_preload_step = 0xFF;
            break;
        }
        c = teams[1].m[1].d;
        if (c == 0xFF) {
            g_preload_step += 2;
            break;
        }
        if (preloaded_find(c)) {
            g_preload_step += 2;
            break;
        }
        if ((s8)file_slots_status(0, 0) == -1) {
            character_file_name(b, c);
            i = preloaded_free_slot();
            g_preloaded_files[i] = heap_alloc_from_top(0x183800);
            g_preloaded_characters[i] = c;
            file_load_into(b, g_file_slots, &g_preloaded_files[i]);
            g_preload_step++;
        }
        break;
    case 4:
        if ((s8)file_slots_status(0, 0) == -2) {
            break;
        }
        file_slots_clear();
        g_preload_step++;
    case 5:
        if (preloaded_free_count() == 0) {
            g_preload_step = 0xFF;
            break;
        }
        c = teams[1].m[0].d;
        if (c == 0xFF) {
            g_preload_step += 2;
            break;
        }
        if (preloaded_find(c)) {
            g_preload_step += 2;
            break;
        }
        if ((s8)file_slots_status(0, 0) == -1) {
            character_file_name(b, c);
            i = preloaded_free_slot();
            g_preloaded_files[i] = heap_alloc_from_top(0x183800);
            g_preloaded_characters[i] = c;
            file_load_into(b, g_file_slots, &g_preloaded_files[i]);
            g_preload_step++;
        }
        break;
    case 6:
        if ((s8)file_slots_status(0, 0) == -2) {
            break;
        }
        file_slots_clear();
        g_preload_step++;
    case 7:
        if (preloaded_free_count() == 0) {
            g_preload_step = 0xFF;
            break;
        }
        c = teams[0].m[2].d;
        if (c == 0xFF) {
            g_preload_step += 2;
            break;
        }
        if (preloaded_find(c)) {
            g_preload_step += 2;
            break;
        }
        if ((s8)file_slots_status(0, 0) == -1) {
            character_file_name(b, c);
            i = preloaded_free_slot();
            g_preloaded_files[i] = heap_alloc_from_top(0x183800);
            g_preloaded_characters[i] = c;
            file_load_into(b, g_file_slots, &g_preloaded_files[i]);
            g_preload_step++;
        }
        break;
    case 8:
        if ((s8)file_slots_status(0, 0) == -2) {
            break;
        }
        file_slots_clear();
        g_preload_step++;
    case 9:
        if (preloaded_free_count() == 0) {
            g_preload_step = 0xFF;
            break;
        }
        c = teams[0].m[1].d;
        if (c == 0xFF) {
            g_preload_step += 2;
            break;
        }
        if (preloaded_find(c)) {
            g_preload_step += 2;
            break;
        }
        if ((s8)file_slots_status(0, 0) == -1) {
            character_file_name(b, c);
            i = preloaded_free_slot();
            g_preloaded_files[i] = heap_alloc_from_top(0x183800);
            g_preloaded_characters[i] = c;
            file_load_into(b, g_file_slots, &g_preloaded_files[i]);
            g_preload_step++;
        }
        break;
    case 10:
        if ((s8)file_slots_status(0, 0) == -2) {
            break;
        }
        file_slots_clear();
        g_preload_step++;
    case 11:
        if (preloaded_free_count() == 0) {
            g_preload_step = 0xFF;
            break;
        }
        c = teams[0].m[0].d;
        if (c == 0xFF) {
            g_preload_step += 2;
            break;
        }
        if (preloaded_find(c)) {
            g_preload_step += 2;
            break;
        }
        if ((s8)file_slots_status(0, 0) == -1) {
            character_file_name(b, c);
            i = preloaded_free_slot();
            g_preloaded_files[i] = heap_alloc_from_top(0x183800);
            g_preloaded_characters[i] = c;
            file_load_into(b, g_file_slots, &g_preloaded_files[i]);
            g_preload_step++;
        }
        break;
    case 12:
        if ((s8)file_slots_status(0, 0) == -2) {
            break;
        }
        file_slots_clear();
    case 13:
        g_preload_step = 0xFF;
        break;
    case 255:
        break;
    }
}
