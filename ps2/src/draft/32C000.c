/* 0x32C000-0x32CFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 k0;
    s8 name[0x20];
    s32 *p24;
    s32 *p28;
    u8 b2C;
    s32 k30;
    s32 k34;
    u16 h38;
    s32 k3C;
    s32 k40;
    s32 k44;
    s8 k48;
} F_32C930;
typedef struct {
    s8 a[16];
    F_32C930 *w;
} K_32C930;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} M_1A3DB0;

extern s32 g_palette_file;
extern s32 g_reaction_table;
extern s32 g_reaction_scripts;
extern s32 g_throw_scripts;
extern s32 D_009BBBF0;
extern s32 D_009BBBF8;
extern s32 g_motions;
extern s32 g_file_packed;
extern s32 g_file_unpacked;
extern s32 D_01DCF380;
extern s32 D_01DCF384;
extern s32 D_01DCF388;
extern s32 D_01DCF38C;
extern s32 D_01DCF390;
extern s32 D_01DCF394;
extern s8 D_00404590[];
extern s8 D_004045B0[];
extern s8 D_004045D0[];
extern s8 g_voice_read_step;
extern u32 g_file_handles_open;

extern s32 sceCdSync(s32);
extern s32 sceCdDiskReady(s32);
extern s32 sceCdRead(s32, s32, s32, M_1A3DB0 *);
extern s32 sceCdGetError(void);
extern s32 character_slots_clear();
extern s32 sound_tables_clear(s32);
extern s32 file_list_clear();
extern s32 disc_file_read_unpack(s32, s32, s32);
extern s32 disc_file_find(s8 *, s32 *, s32 *, s32 *);
extern s32 unpack_part(s32, s32, s32, s8 *);
extern s32 heap_alloc_from_top(s32);
extern s32 file_load_unpacked(s32, s32);
extern s32 preloaded_clear();
extern s32 printf(s8 *, ...);
extern s32 syMalloc(s32);
extern void task_end(K_32C930 *);
extern void object_set_function(void (*)(K_32C930 *), K_32C930 *);
extern void heap_block_shrink(s32, s32);
extern void file_slots_clear_all(void);
extern void files_forget_all(void);
extern void file_read_wait(K_32C930 *);
extern void file_unpack_step(K_32C930 *);
extern void file_read_wait_unpack(K_32C930 *);
extern void file_read_begin_unpack(K_32C930 *);
extern void syFree(s32);

/* 0x32C790 */
void file_slots_clear_all(void) {
    D_01DCF380 = 0;
    D_01DCF384 = 0;
    D_01DCF388 = 0;
    D_01DCF38C = 0;
    D_01DCF390 = 0;
    D_01DCF394 = 0;
}

/* 0x32C7D0 */
void files_forget_all(void) {
    D_01DCF380 = 0;
    D_01DCF384 = 0;
    D_01DCF388 = 0;
    D_01DCF38C = 0;
    D_01DCF390 = 0;
    D_01DCF394 = 0;
    g_reaction_table = 0;
    g_throw_scripts = 0;
    g_reaction_scripts = 0;
    D_009BBBF8 = 0;
    D_009BBBF0 = 0;
    g_motions = 0;
    g_palette_file = 0;
    character_slots_clear();
    g_file_packed = 0;
    g_file_unpacked = 0;
    g_voice_read_step = 0;
    preloaded_clear();
    file_list_clear();
    sound_tables_clear(0);
    sound_tables_clear(1);
    sound_tables_clear(2);
}

/* 0x32C930 */
void file_read_wait(K_32C930 *t) {
    F_32C930 *w = t->w;
    s32 a, b, c;
    M_1A3DB0 m;
    w->h38++;
    if (sceCdSync(1) == 0) {
        if (sceCdGetError()) {
            printf(D_00404590, w->name);
            disc_file_find(w->name, &a, &b, &c);
            m.c = 0;
            m.a = 30;
            m.b = 1;
            while (sceCdRead(a, c, *w->p24, &m) == 0)
                ;
        } else {
            if (w->p28) {
                *w->p28 = w->k30;
            }
            task_end(t);
            if (g_file_handles_open) {
                g_file_handles_open--;
            }
            printf(D_004045B0, w->name, w->h38);
        }
    }
}

/* 0x32CBA0 */
void file_unpack_step(K_32C930 *t) {
    F_32C930 *w = t->w;
    s32 r;
    w->h38++;
    r = unpack_part(w->k40, w->k44, 0x40000, &w->k48);
    if (r < 0) {
        r = -r;
        w->k40 += 0x40000;
        w->k44 += r;
    } else {
        if (w->p28) {
            *w->p28 = w->k30;
        }
        printf(D_004045D0, w->name, w->h38);
        syFree(w->k3C);
        task_end(t);
    }
}

/* 0x32CDD0 */
void file_read_begin_unpack(K_32C930 *t) {
    F_32C930 *w;
    s32 a, b, c;
    M_1A3DB0 m;
    if (g_file_handles_open) {
        return;
    }
    if (sceCdDiskReady(1) == 6) {
        return;
    }
    w = t->w;
    if (disc_file_find(w->name, &a, &b, &c) < 0) {
        *(s32 *)1 = 1;
    }
    w->k30 = c;
    w->k34 = 0;
    switch (w->b2C) {
    case 0:
        if (*w->p24) {
            syFree(*w->p24);
            *w->p24 = 0;
        }
        if ((w->k3C = heap_alloc_from_top(0x180000)) == 0) {
            return;
        }
        break;
    case 1:
        if ((w->k3C = heap_alloc_from_top(0x180000)) == 0) {
            return;
        }
        break;
    }
    g_file_handles_open++;
    m.c = 0;
    m.a = 30;
    m.b = 1;
    w->h38 = 0;
    while (sceCdRead(a, c, w->k3C, &m) == 0)
        ;
    object_set_function(file_read_wait_unpack, t);
}

/* 0x32CF10 */
s32 file_load_unpacked(s32 a, s32 n) {
    s32 at = syMalloc(n);
    if (at == 0) {
        *(s32 *)1 = 1;
    }
    heap_block_shrink(at, disc_file_read_unpack(a, at, n));
    return at;
}
