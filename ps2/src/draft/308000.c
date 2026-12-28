/* 0x308000-0x308FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[0x24];
    s32 n;
    s32 b;
    s32 o2C;
    s32 o30;
    s32 o34;
} H_3080A0;
typedef struct N_3080A0 {
    struct N_3080A0 *prev;
    struct N_3080A0 *next;
    u8 *p;
    s32 a;
    s32 n;
} N_3080A0;
typedef struct N_3081C0 {
    struct N_3081C0 *prev;
    struct N_3081C0 *next;
    u8 *p;
    s32 a;
    s32 n;
} N_3081C0;
typedef struct N_308270 {
    struct N_308270 *prev;
    struct N_308270 *next;
    u8 *p;
    s32 a;
    s32 n;
} N_308270;
typedef struct N_3083A0 {
    struct N_3083A0 *prev;
    struct N_3083A0 *next;
    u8 *p;
} N_3083A0;
typedef struct N_308480 {
    struct N_308480 *prev;
    struct N_308480 *next;
    u8 *p;
    s32 a;
} N_308480;
typedef struct N_308670 {
    s32 a;
    struct N_308670 *next;
    s8 *name;
} N_308670;
typedef struct N_3087D0 {
    s8 p[12];
    struct N_3087D0 *next;
} N_3087D0;
typedef struct N_308800 {
    s32 a;
    struct N_308800 *next;
    s8 *name;
} N_308800;
typedef struct {
    s32 p[3];
    s32 id;
} O_308860;
typedef struct N_308860 {
    s32 a;
    struct N_308860 *next;
    O_308860 *o;
} N_308860;
typedef struct {
    s8 p[20];
    N_308860 *first;
} L_308860;
typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
    u64 d[2];
} QW_1A7D60;
typedef struct {
    s8 p0[0x60];
    s32 h;
} TX_308B70;
typedef struct {
    s8 p0[0x11C];
    u32 n;
    s8 p120[4];
    u16 *vi;
    u16 *ti;
    s8 p12C[0x24];
    QW_1A7D60 *v;
    s8 p154[4];
    QW_1A7D60 *t;
    s8 p15C[0x20];
    TX_308B70 *tx;
} MD_308B70;
typedef struct {
    s8 p0[0x10];
    MD_308B70 *m;
    s8 p14[0xA0];
    QW_1A7D60 *a;
    QW_1A7D60 *b;
    s8 pBC[4];
} IT_308B70;

extern IT_308B70 g_scene3d_nodes[];
extern N_3080A0 *D_01D347AC;
extern N_3080A0 D_01D351C0[];
extern N_3081C0 *D_01D347B0;
extern N_3081C0 D_01D34F40[];
extern N_308270 *D_01D347B4;
extern N_308270 D_01D34CC0[];
extern N_3083A0 *D_01D347B8;
extern N_3083A0 D_01D349C0[];
extern N_308480 *D_01D347BC;
extern N_308480 D_01D347C0[];
extern QW_1A7D60 *D_01D31E58;
extern s8 D_004035E0[];
extern s8 D_01D339A0[];
extern u8 *D_01D33A20[];
extern u8 *g_scene3d_palettes[];
extern u8 *g_scene3d_textures[];
extern u8 *g_scene3d_texture_kinds;

extern N_3087D0 *scene3d_node_last(N_3087D0 *);
extern N_308800 *scene3d_name_find(N_308800 *, s8 *);
extern N_308860 *scene3d_id_find(L_308860 *, s32);
extern s32 printf(s8 *, ...);
extern s32 strcmp(s8 *, s8 *);
extern s8 *scene3d_material_find(N_308670 *, s8 *);
extern s8 *scene3d_node_find(s8 *, s32);
extern void *memset(void *, s32, u32);
extern void sceVu0CopyVector(void *, void *);
extern void scene3d_motions_read(u8 **);
extern void scene3d_uv_motions_read(u8 **);
extern void scene3d_scrolled_textures_read(u8 **);
extern void scene3d_color_motions_read(u8 **);
extern void scene3d_events_read(u8 **);
extern void scene3d_textures_read(u8 **);
extern void scene3d_object_find(s8 **, s32);
extern void scene3d_packets_make(void);

/* 0x3080A0 */
void scene3d_motions_read(u8 **pp) {
    u8 *s = *pp;
    u32 n = 0;
    N_3080A0 *c;
    while ((u32)s & 15) {
        s++;
    }
    if (*s) {
        c = D_01D351C0;
        D_01D347AC = c;
        D_01D351C0[0].p = s;
        ((H_3080A0 *)s)->o2C = (s32)(s + ((H_3080A0 *)s)->o2C);
        s += ((H_3080A0 *)D_01D351C0[0].p)->n * 0x60 + 0x30;
    }
    while (*s) {
        c->next = &D_01D351C0[n + 1];
        D_01D351C0[n + 1].prev = c;
        n++;
        c = c->next;
        c->next = 0;
        c->p = s;
        ((H_3080A0 *)s)->o2C = (s32)(s + ((H_3080A0 *)s)->o2C);
        s += ((H_3080A0 *)c->p)->n * 0x60 + 0x30;
    }
    if (n >= 100) {
        *(s32 *)1 = 1;
    }
    *pp = s + 4;
}

/* 0x3081C0 */
void scene3d_uv_motions_read(u8 **pp) {
    u8 *s = *pp;
    u32 n = 0;
    N_3081C0 *c;
    if (*s) {
        c = D_01D34F40;
        D_01D347B0 = c;
        D_01D34F40[0].p = s;
        s += 0x3C;
    }
    while (*s) {
        c->next = &D_01D34F40[n + 1];
        (D_01D34F40 + n)[1].prev = c;
        n++;
        if (n >= 0x20) {
            *(s32 *)1 = 1;
        }
        c = c->next;
        c->next = 0;
        c->p = s;
        s += 0x3C;
    }

    *pp = s + 4;
}

/* 0x308270 */
void scene3d_scrolled_textures_read(u8 **pp) {
    u8 *s = *pp;
    u32 n = 0;
    N_308270 *c;
    memset(D_01D339A0, 0, 0x80);
    while ((u32)s & 15) {
        s++;
    }
    if (*s) {
        c = D_01D34CC0;
        D_01D347B4 = c;
        D_01D34CC0[0].p = s;
        D_01D34CC0[0].n = 0;
        s += 0x10010;
    }
    while (*s) {
        c->next = &D_01D34CC0[n + 1];
        (D_01D34CC0 + n)[1].prev = c;
        n++;
        if (n >= 0x20) {
            *(s32 *)1 = 1;
        }
        c = c->next;
        c->next = 0;
        c->p = s;
        c->n = n;
        s += 0x10010;
    }
    *pp = s + 4;
}

/* 0x3083A0 */
void scene3d_color_motions_read(u8 **pp) {
    u8 *s = *pp;
    u32 n = 0;
    N_3083A0 *c;
    if (*s) {
        c = D_01D349C0;
        D_01D347B8 = c;
        D_01D349C0[0].p = s;
        ((H_3080A0 *)s)->o2C = (s32)(s + ((H_3080A0 *)s)->o2C);
        ((H_3080A0 *)s)->o30 = (s32)(s + ((H_3080A0 *)s)->o30);
        s += ((H_3080A0 *)s)->o34;
    }
    while (*s) {
        c->next = &D_01D349C0[n + 1];
        D_01D349C0[n + 1].prev = c;
        n++;
        if (n >= 0x40) {
            *(s32 *)1 = 1;
        }
        c = c->next;
        c->next = 0;
        c->p = s;
        ((H_3080A0 *)s)->o2C = (s32)(s + ((H_3080A0 *)s)->o2C);
        ((H_3080A0 *)s)->o30 = (s32)(s + ((H_3080A0 *)s)->o30);
        s += ((H_3080A0 *)s)->o34;
    }
    *pp = s + 4;
}

/* 0x308480 */
void scene3d_events_read(u8 **pp) {
    u8 *s = *pp;
    u32 n = 0;
    N_308480 *c;
    if (*s) {
        c = D_01D347C0;
        D_01D347BC = c;
        D_01D347C0[0].p = s;
        s += 0x2C;
    }
    while (*s) {
        c->next = &D_01D347C0[n + 1];
        (D_01D347C0 + n)[1].prev = c;
        n++;
        if (n >= 0x20) {
            *(s32 *)1 = 1;
        }
        c = c->next;
        c->next = 0;
        c->p = s;
        s += 0x2C;
    }

    *pp = s + 4;
}

/* 0x308520 */
void scene3d_textures_read(u8 **pp) {
    u32 i;
    u8 *t;
    u8 *s = *pp;
    u8 *u;
    while (((u32)s) & 15) {
        s++;
    }
    g_scene3d_texture_kinds = s;
    s += 0x20;
    for (i = 0, t = g_scene3d_texture_kinds; i < 32; i++) {
        if (*t) {
            g_scene3d_palettes[i] = s;
            if ((*t) == 8) {
                s += 0x400;
            } else {
                s += 0x40;
            }
            D_01D33A20[i] = s;
            if ((*t) == 8) {
                s += 0x400;
            } else {
                s += 0x40;
            }
        } else {
            g_scene3d_palettes[i] = 0;
        }
        t++;
    }
    for (i = 0, u = g_scene3d_texture_kinds; i < 32; i++) {
        if (*u) {
            g_scene3d_textures[i] = s;
            if ((*u) == 8) {
                s += 0x10000;
            } else {
                s += 0x8000;
            }
        } else {
            g_scene3d_textures[i] = 0;
        }
        u++;
    }
    *pp = s;
}

/* 0x308670 */
s8 *scene3d_material_find(N_308670 *l, s8 *o) {
    N_308670 *n;
    for (n = l->next; n; n = n->next) {
        if (strcmp(n->name, o + 0x15C) == 0) {
            return n->name;
        }
    }
    return 0;
}

/* 0x3087C0 */
void scene3d_object_find(s8 **arg0, s32 arg1) {
    scene3d_node_find(*arg0, arg1);
}

/* 0x3087D0 */
N_3087D0 *scene3d_node_last(N_3087D0 *n) {
    while (n->next) {
        n = n->next;
    }
    return n;
}

/* 0x308800 */
N_308800 *scene3d_name_find(N_308800 *l, s8 *s) {
    N_308800 *n;
    for (n = l->next; n; n = n->next) {
        if (strcmp(n->name, s) == 0) {
            return n;
        }
    }
    return 0;
}

/* 0x308860 */
N_308860 *scene3d_id_find(L_308860 *l, s32 id) {
    N_308860 *n;
    for (n = l->first; n; n = n->next) {
        if (n->o->id == id) {
            return n;
        }
    }
    return 0;
}

/* 0x308B70 */
void scene3d_packets_make(void) {
    u32 h;
    TX_308B70 *x;
    u32 i;
    f32 one[4];
    IT_308B70 *it;
    u16 *vi;
    MD_308B70 *m;
    u32 c;
    u16 *ti;
    QW_1A7D60 *p;
    u32 a;
    one[0] = 0;
    one[1] = 0;
    one[2] = 0;
    one[3] = 0;
    p = D_01D31E58;
    for (it = g_scene3d_nodes; it->m; it++) {
        it->a = p;
        m = it->m;
        p++;
        x = m->tx;
        if (x && (x->h != (-1))) {
            p[0].d[0] = 4 | (((u64)0x10000000) << 32);
            p[0].d[1] = 0xE;
            p[1].d[0] = 0;
            p[1].d[1] = 0x3F;
            h = x->h;
            if (h < 7) {
                a = (((h << 16) / 4) / 64) + 0x3480;
            } else {
                a = 0x3B80;
            }
            c = (h < 7) ? ((((h << 10) / 4) / 64) + 0x3E80) : (0x3E9C);
            if (m->t) {
                if (g_scene3d_texture_kinds[h] == 8) {
                    p[2].d[0] = ((((u64)a) | (((u64)0x21310000) | (((u64)6) << 32))) | (((u64)c) << 37)) |
                                (((u64)0x20000000) << 32);
                } else {
                    p[2].d[0] = ((((u64)a) | (((u64)0x21410000) | (((u64)6) << 32))) | (((u64)c) << 37)) |
                                (((u64)0x20000000) << 32);
                }
            } else {
                if (g_scene3d_texture_kinds[h] == 8) {
                    p[2].d[0] = ((((u64)a) | (((u64)0x21310000) | (((u64)14) << 32))) | (((u64)c) << 37)) |
                                (((u64)0x20000000) << 32);
                } else {
                    p[2].d[0] = ((((u64)a) | (((u64)0x21410000) | (((u64)14) << 32))) | (((u64)c) << 37)) |
                                (((u64)0x20000000) << 32);
                }
            }
            p[2].d[1] = 6;
            p[3].d[0] = 0;
            p[3].d[1] = 0x14;
            p[4].d[0] = 5;
            p[4].d[1] = 8;
            p += 5;
        }
        if (m->t) {
            p->d[0] = ((u64)m->n) | (((u64)0x8000) | (((u64)0x90ADC000) << 32));
            p->d[1] = ((u64)0x13513513) | (((u64)5) << 32);
            p++;
            it->b = p;
            vi = m->vi;
            ti = m->ti;
            if (!vi) {
                m->n = 0;
            } else {
                for (i = 0; i < m->n; i++) {
                    sceVu0CopyVector(p++, &m->v[*(vi++)]);
                    sceVu0CopyVector(p++, &m->t[*(ti++)]);
                    sceVu0CopyVector(p++, one);
                    sceVu0CopyVector(p++, &m->v[*(vi++)]);
                    sceVu0CopyVector(p++, &m->t[*(ti++)]);
                    sceVu0CopyVector(p++, one);
                    sceVu0CopyVector(p++, &m->v[*(vi++)]);
                    sceVu0CopyVector(p++, &m->t[*(ti++)]);
                    sceVu0CopyVector(p++, one);
                }
            }
        } else {
            p->d[0] = ((u64)m->n) | (((u64)0x8000) | (((u64)0x60A9C000) << 32));
            p->d[1] = 0x535353;
            p++;
            it->b = p;
            vi = m->vi;
            if (!vi) {
                m->n = 0;
            } else {
                for (i = 0; i < m->n; i++) {
                    sceVu0CopyVector(p++, &m->v[*(vi++)]);
                    sceVu0CopyVector(p++, one);
                    sceVu0CopyVector(p++, &m->v[*(vi++)]);
                    sceVu0CopyVector(p++, one);
                    sceVu0CopyVector(p++, &m->v[*(vi++)]);
                    sceVu0CopyVector(p++, one);
                }
            }
        }
        it->a->q = 0;
        it->a->w[0] = (((u32)(((s32)p) - ((s32)(it->a + 1)))) / 16) + 0x10000000;
        p->q = 0;
        p->w[0] = 0x70000000;
        p++;
    }
    if (((s32)p) > (((s32)D_01D31E58) + 0x180000)) {
        *((s32 *)1) = 1;
    }
    printf(D_004035E0, ((s32)p) - ((s32)D_01D31E58));
}
