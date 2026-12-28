/* 0x1A4000-0x1A4FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 *n;
    s32 b;
    s32 lsn;
    s8 q[12];
    s32 cnt;
    s32 c;
} F_1A40D0;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} M_1A3DB0;
typedef struct {
    s8 p[12];
    s32 on;
    s32 q;
} E_1A49D0;
typedef struct N_1A4DB0 {
    struct N_1A4DB0 *prev;
    struct N_1A4DB0 *next;
    s32 ptr;
    s32 st;
    u32 size;
} N_1A4DB0;
typedef struct {
    s32 on;
    N_1A4DB0 *p;
} H_1A4DB0;

extern E_1A49D0 D_009EB900[];
extern F_1A40D0 g_disc_files[];
extern N_1A4DB0 *g_heap_first;
extern s32 D_0036E100;
extern s8 *D_009EB7C0;
extern s8 *g_message_picture;
extern s8 *D_009EB7E0;
extern s8 *D_009EB7E8;
extern s8 *D_009EB7F0;
extern s8 *g_colorset;
extern s8 *D_01C0A468;
extern s8 *D_01C0A478;
extern s8 *g_text_packet;
extern s8 *g_tile_packet;
extern s8 D_003E6870[];
extern s8 D_003E6880[];
extern s8 D_003E68A0[];
extern s8 D_003E6948[];
extern s8 D_0125F080[];
extern s8 D_01C0A090[];
extern s8 D_01C0A210[];
extern s8 D_01CCF500[];
extern u8 D_003E6860[];

extern E_1A49D0 *heap_node_new(void);
extern s32 sceCdRead(s32, s32, void *, M_1A3DB0 *);
extern s32 sceCdGetError(void);
extern s32 disc_file_read_unpack(s32, s32, s32);
extern s32 disc_file_read_checked(s32, u8 *, s32);
extern s32 unpack(u8 *, u8 *);
extern s32 unpack_part(u8 *, u8 *, s32, u8 *);
extern s32 sprintf(s8 *, s8 *, ...);
extern s32 syMalloc(u32);
extern u16 printf(s8 *, ...);
extern u32 strcmp(s8 *, s8 *);
extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void sceGsSetDefLoadImage(void *, s16, s32, s32, s32, s32, s32, s32);
extern void sceCdSync(s32);
extern void sceCdDiskReady(s32);
extern void menu_texture_packets_make(void);
extern void screen_memory_layout(s32);
extern void online_names_font_load(void);
extern void heap_move_down(s8 *, s8 *, u32);
extern void menu_layer_lists_reset(void);
extern void card_buffer_set(void);
extern void syCalloc(s32, s32);
extern void syFree(s32);

/* 0x1A40D0 */
s32 disc_file_read_checked(s32 id, u8 *d, s32 n) {
    s8 nm[0x10C];
    s8 *p;
    s8 c;
    s32 w5465;
    M_1A3DB0 m;
    u8 *e;
    sprintf(nm, D_003E6860, id);
    for (p = nm; !(c = *p); ++p) {
        if (c == '/') {
            *p = 0x5C;
        }
    }
    printf(D_003E6870, nm);
    m.a = 0x1E;
    m.c = 0;
    m.b = 1;
    for (w5465 = 0; w5465 < 920; w5465++) {
        if (!strcmp(nm, g_disc_files[w5465].n)) {
            goto found;
        }
    }
    printf(D_003E6880, nm);
    *((s32 *)1) = 1;
    return 0;
found:
    printf(D_003E68A0);
    e = (n + d) - (g_disc_files[(s32)w5465].cnt * 2048);
    do {
        sceCdDiskReady(0);
        while (sceCdRead((u32)g_disc_files[w5465].lsn, g_disc_files[w5465].cnt, e, &m) == 0) {
        }
        sceCdSync(0);
    } while (sceCdGetError());
    return unpack(e + 4, d);
}

/* 0x1A43F0 */
s32 unpack(u8 *s, u8 *d) {
    s32 v = 0;
    u8 *q;
    u8 n;
    u8 c;
    while (1) {
        c = *s;
        if ((c & 0xC0) == 0xC0) {
            n = c & 0x3F;
            if (n == 0) {
                return v;
            }
            if (n == 1) {
                *d = s[1];
                v++;
                s += 2;
                d++;
            } else {
                q = d - s[1];
                s += 2;
                while (n--) {
                    *d = *q;
                    v++;
                    q++;
                    d++;
                }
            }
        } else {
            *d = c;
            s++;
            d++;
            v++;
        }
    }
}

/* 0x1A44B0 */
s32 unpack_part(u8 *s, u8 *d, s32 len, u8 *st) {
    u8 n = *st;
    u8 *q;
    u8 *d0 = d;
    u8 *e = s + len;
    u8 c;
    while (s < e) {
        if (n) {
            if (n == 1) {
                n = 0;
                *d = *s;
                s++;
                d++;
            } else {
                q = d - *s;
                s++;
                while (n--) {
                    *d = *q;
                    q++;
                    d++;
                }
                n = 0;
            }
        } else {
            c = *s;
            if ((c & 0xC0) == 0xC0) {
                n = c & 0x3F;
                s++;
                if (n == 0) {
                    *st = n;
                    return d - d0;
                }
            } else {
                *d = c;
                s++;
                d++;
            }
        }
    }
    *st = n;
    return -(d - d0);
}

/* 0x1A45A0 */
void menu_texture_packets_make(void) {
    menu_layer_lists_reset();
    sceGsSetDefLoadImage(D_01C0A210, 0x3480, 4, 0x13, 0, 0, 0x100, 0x200);
    sceGsSetDefLoadImage(D_01C0A090, 0x3E80, 1, 0, 0, 0, 16, 16);
}

/* 0x1A4610 */
void screen_memory_layout(s32 k) {
    D_0036E100 = k;
    switch (k) {
    case 0:
    case 2:
        D_009EB7E8 = D_0125F080;
        g_message_picture = D_009EB7E8 + 0x300000;
        D_01C0A478 = g_message_picture + 0x200000;
        D_01C0A468 = D_01C0A478 + 0x80000;
        g_text_packet = D_01C0A468 + 0x80000;
        g_tile_packet = g_text_packet + 0x100000;
        D_009EB7C0 = g_tile_packet + 0x100000;
        card_buffer_set();
        break;
    case 1:
        g_tile_packet = D_0125F080;
        g_text_packet = g_tile_packet + 0xA0200;
        g_colorset = g_text_packet + 0xA0200;
        D_009EB7F0 = g_colorset + 0x10000;
        D_009EB7E0 = D_009EB7F0 + 0x300000;
        menu_texture_packets_make();
        memset(g_colorset, 0, 0xE30);
        break;
    }
}

/* 0x1A48A0 */
void online_names_font_load(void) {
    disc_file_read_unpack((s32)D_003E6948, (s32)D_01CCF500, 0x42000);
}

/* 0x1A49D0 */
E_1A49D0 *heap_node_new(void) {
    s32 i;
    E_1A49D0 *e = D_009EB900;
    for (i = 0; i < 400; i++, e++) {
        if (e->on == 0) {
            return e;
        }
    }
    *(s32 *)1 = 1;
}

/* 0x1A4A10 */
void heap_move_down(s8 *d, s8 *s, u32 n) {
    u32 k, left;
    s8 *a, *b;
    if (d < s) {
        memcpy(d, s, n);
    } else if (s + n < d) {
        memcpy(d, s, n);
    } else {
        k = d - s;
        left = n;
        if (k) {
            a = s + n - k;
            b = d + n - k;
            while (left >= k) {
                memcpy(b, a, k);
                left -= k;
                a -= k;
                b -= k;
            }
            if (left) {
                memcpy(d, s, left);
            }
        }
    }
}

/* 0x1A4DA0 */
void syCalloc(s32 arg0, s32 arg1) {
    syMalloc(arg0 * arg1);
}

/* 0x1A4DB0 */
void syFree(s32 a) {
    N_1A4DB0 *p, *l, *r;
    for (p = g_heap_first; p; p = p->next) {
        if (p->ptr == a) {
            p->st = 1;
            l = p->prev;
            r = p->next;
            if (l && l->st == 1) {
                l->size += p->size;
                l->next = p->next;
                if (r) {
                    r->prev = l;
                }
                p->st = 0;
                p = l;
            }
            if (r && r->st == 1) {
                p->size += r->size;
                p->next = r->next;
                if (r->next) {
                    r->next->prev = p;
                }
                r->st = 0;
            }
            return;
        }
    }
}
