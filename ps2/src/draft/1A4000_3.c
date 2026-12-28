/* 0x1A4000-0x1A4FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 *name;
    s8 p[20];
    s64 at;
} F_1A4370;
typedef struct N_1A4B80 {
    struct N_1A4B80 *prev;
    struct N_1A4B80 *next;
    s32 ptr;
    s32 st;
    u32 size;
} N_1A4B80;
typedef struct {
    s32 on;
    N_1A4B80 *p;
} H_1A4B80;

extern F_1A4370 g_disc_files[];
extern N_1A4B80 *g_heap_first;
extern s32 D_009EB7C8;
extern s32 D_009EB7D0;
extern s32 D_009EB7E8;
extern s32 D_009EB7F0;
extern s32 D_01C09BF0;
extern s8 D_003E6860[];
extern s8 D_003E69A0[];

extern N_1A4B80 *heap_node_new(void);
extern s32 disc_file_read_unpack(s32, s32, s32);
extern s32 disc_file_place(s8 *);
extern s32 sprintf(s8 *, s8 *, ...);
extern s32 strcmp(s8 *, s8 *);
extern s32 syMalloc(u32);
extern void character_setting_files_load(void);

/* 0x1A4370 */
s32 disc_file_place(s8 *n) {
    s8 b[256];
    s32 i;
    F_1A4370 *f;
    sprintf(b, D_003E6860, n);
    for (i = 0, f = g_disc_files; i < 0x398; i++, f++) {
        if (strcmp(b, (*f).name) == 0) {
            return (*f).at << 11;
        }
    }
    return 0;
}

/* 0x1A4950 */
void character_setting_files_load(void) {
    disc_file_read_unpack((s32)D_003E69A0, D_009EB7F0, 0x300000);
    D_009EB7E8 = D_009EB7F0 + FIELD(D_009EB7F0, s32, 4);
    D_009EB7D0 = D_009EB7F0 + FIELD(D_009EB7F0, s32, 8);
    D_01C09BF0 = D_009EB7F0 + FIELD(D_009EB7F0, s32, 0xC);
    D_009EB7C8 = D_009EB7F0 + FIELD(D_009EB7F0, s32, 0x10);
}

/* 0x1A4B80 */
s32 syMalloc(u32 n) {
    N_1A4B80 *r = 0;
    N_1A4B80 *q;
    N_1A4B80 *p = g_heap_first;
    if (n & 0x3F) {
        n = (n + 0x40) & ~0x3F;
    }
    while (p) {
        if (p->st == 1 && p->size >= n) {
            r = p;
            break;
        }
        p = p->next;
    }
    if (r == 0) {
        return 0;
    }
    r->st = 2;
    if (n < r->size) {
        q = heap_node_new();
        q->st = 1;
        q->size = r->size - n;
        q->ptr = r->ptr + n;
        q->next = r->next;
        q->prev = r;
        r->size = n;
        if (r->next) {
            r->next->prev = q;
        }
        r->next = q;
    }
    return r->ptr;
}
