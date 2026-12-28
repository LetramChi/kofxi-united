/* 0x307000-0x307FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 b0;
    s8 p0[0xF];
    s8 p[0x14];
    s32 f;
    s8 q0[8];
    s8 m30[0x90];
    f32 rx[3];
    s8 q1[0x14];
    s8 vE0[0x10];
    f32 r[3];
    s8 q2[4];
    s8 v100[0x10];
    u32 k110;
    s32 k114;
    s32 k118;
    u32 n;
    s32 k120;
    s32 k124;
    s32 k128;
    s8 q3[0x14];
    s32 k140[3];
    s8 q4[4];
    s32 k150;
    s8 q5[4];
    s32 k158;
    s8 q6[0x20];
    s32 k17C;
    s32 k180;
    s32 k184;
} M_307C60;
typedef struct N_307C60 {
    struct N_307C60 *prev;
    struct N_307C60 *next;
    struct N_307C60 *child;
    struct N_307C60 *up;
    M_307C60 *m;
    s8 q[0xC];
    s8 mx[0x40];
    s8 m60[0x50];
    s32 kB0;
    s32 kB4;
    s32 kB8;
    s32 kBC;
} N_307C60;
typedef struct N_307F20 {
    struct N_307F20 *prev;
    struct N_307F20 *next;
    u8 *p;
} N_307F20;
typedef struct {
    u8 b0;
    s8 q[0x4B];
    s32 k4C;
    s32 k50;
} A_307FC0;
typedef struct AN_307FC0 {
    struct AN_307FC0 *prev;
    struct AN_307FC0 *next;
    A_307FC0 *a;
} AN_307FC0;

extern AN_307FC0 *D_01D347A8;
extern AN_307FC0 D_01D35990[];
extern N_307C60 *g_scene3d_lists;
extern N_307C60 g_scene3d_nodes[];
extern N_307F20 *D_01D347A4;
extern N_307F20 D_01D36280[];
extern s16 g_full_picture_tiles;
extern s32 g_dma_gif;
extern s8 *g_picture_packet_at;
extern s8 D_004035C8[];
extern s8 D_009BE690[];
extern s8 D_700000D0[];
extern u32 D_01D21E00;
extern u32 D_01D21E20;
extern u8 g_pause_side;
extern u8 D_01D11D48;
extern u8 game_mode;
extern void *g_full_picture;

extern s32 sceGsSwapDBuffDc(void *, s32);
extern s32 sceGsSyncPath(s32, s32);
extern s32 pause_function_set(s32 (*)());
extern s32 command_list_character(u8);
extern s32 command_list_run();
extern s32 command_list_set(s32, s32);
extern s32 pause_shade_start();
extern s32 printf(s8 *, ...);
extern void *syMalloc(s32);
extern void sceGsSyncV(s32);
extern void sceDmaSync(s32, void *, s32);
extern void ps2_FlushCache(s32);
extern void screen_position_apply(void);
extern void command_list_open(void);
extern void command_list_open_from_pause(void);
extern void full_picture_begin(void);
extern void full_picture_draw(void);
extern void full_picture_fade_set(s32);
extern void scene3d_objects_read(s32 *);
extern void scene3d_materials_read(u8 **);
extern void scene3d_skins_read(s32 *);
extern void logo_load(s32);
extern void logos_show(void);
#ifdef KOFXI_PORT
extern int port_skips(void);
#endif
extern void syFree(void *);

/* 0x3070A0 */
void command_list_open(void) {
    u8 var_a0;

    pause_shade_start();
    if (game_mode == 0xE) {
        var_a0 = 0;
    } else {
        var_a0 = g_pause_side;
    }
    command_list_set(command_list_character(var_a0), 0xFF);
    pause_function_set(command_list_run);
    command_list_run();
}

/* 0x307110 */
void command_list_open_from_pause(void) {
    u8 var_a0;

    if (game_mode == 0xE) {
        var_a0 = 0;
    } else {
        var_a0 = g_pause_side;
    }
    command_list_set(command_list_character(var_a0), 0xFF);
    pause_function_set(command_list_run);
    command_list_run();
}

/* 0x307610 */
void full_picture_begin(void) {
    g_picture_packet_at = D_700000D0;
    g_full_picture_tiles = 0;
}

/* 0x307800 */
void full_picture_fade_set(s32 n) {
    D_01D11D48 = 0x80;
    if (n < 0x20) {
        D_01D11D48 = (u8)n << 2;
    } else if (n >= 0xC0) {
        D_01D11D48 = 0;
    } else if (n >= 0xA0) {
        D_01D11D48 = (u8)(0xC0 - n) << 2;
    }
}

/* 0x307870 */
void logos_show(void) {
    s32 i, n;
    D_01D11D48 = 0x80;
    g_full_picture = syMalloc(0x140000);
#ifdef KOFXI_PORT                       /* the PC port: SNK's alone, the last one, and a button takes it away */
    for (i = 4; i < 5; i++) {
#else
    for (i = 0; i < 5; i++) {
#endif
        logo_load(i);
        for (n = 0; n < 0xC2; n++) {
#ifdef KOFXI_PORT
            if (n < 0xA0 && port_skips()) {
                n = n < 0x20 ? 0xC0 - n : 0xA0;     /* it goes out from the light it has */
            }
#endif
            sceGsSyncV(0);
            screen_position_apply();
            ps2_FlushCache(0);
            ps2_FlushCache(0);
            sceGsSyncPath(0, 0);
            if (sceGsSwapDBuffDc(D_009BE690, n)) {
                printf(D_004035C8);
            }
            sceGsSyncPath(0, 0);
            full_picture_fade_set(n);
            full_picture_draw();
            sceDmaSync(g_dma_gif, 0, 0);
            if (sceGsSyncPath(0, 0)) {
                while (1) {
                }
            }
        }
    }
    syFree(g_full_picture);
}

/* 0x307C60 */
void scene3d_objects_read(s32 *p) {
    N_307C60 *c = g_scene3d_nodes;
    u8 *s = (u8 *)*p;
    u32 cnt = 1;
    N_307C60 *n;
    M_307C60 *m;
    u32 i;
    if (*s != 0xFF) {
        g_scene3d_lists = g_scene3d_nodes;
    }
    while (*s != 0xFF) {
        if (*s == 1) {
            n = &g_scene3d_nodes[cnt];
            cnt++;
            c->child = n;
            n->up = c;
            c = c->child;
        }
        if (*s == 2) {
            n = &g_scene3d_nodes[cnt];
            cnt++;
            c->next = n;
            n->prev = c;
            n->up = c->up;
            c = c->next;
        }
        if (*s == 0) {
            if (c->prev) {
                c = c->prev;
            } else if (c->up) {
                c = c->up;
            }
        }
        s++;
    }
    g_scene3d_nodes[cnt].m = 0;
    s++;
    while ((s32)s & 0xF) {
        s++;
    }
    if (cnt >= 0x1D6) {
        *(s32 *)1 = 1;
    }
    D_01D21E00 = cnt;
    D_01D21E20 = 0;
    m = (M_307C60 *)s;
    if (m->b0) {
        c = g_scene3d_nodes;
        do {
            c->m = m;
            c++;
            if (m->k114) {
                m->k114 = (s32)((u8 *)m + m->k114);
            }
            if (m->k118) {
                m->k118 = (s32)((u8 *)m + m->k118);
            }
            if (m->k120) {
                m->k120 = (s32)((u8 *)m + m->k120);
            }
            if (m->k124) {
                m->k124 = (s32)((u8 *)m + m->k124);
            }
            if (m->k128) {
                m->k128 = (s32)((u8 *)m + m->k128);
            }
            for (i = 0; i < 3; i++) {
                if (m->k140[i]) {
                    m->k140[i] = (s32)((u8 *)m + m->k140[i]);
                }
            }
            if (m->k150) {
                m->k150 = (s32)((u8 *)m + m->k150);
            }
            if (m->k158) {
                m->k158 = (s32)((u8 *)m + m->k158);
            }
            if (m->k180) {
                m->k180 = (s32)((u8 *)m + m->k180);
            }
            if (m->k110 > 0x1000) {
                *(s32 *)1 = 1;
            }
            D_01D21E20 += m->n;
            m = (M_307C60 *)((s32)m + m->k184);
        } while (m->b0);
    }
    *p = (s32)m + 4;
}

/* 0x307F20 */
void scene3d_materials_read(u8 **pp) {
    u8 *s = *pp;
    u32 n = 0;
    N_307F20 *c;
    if (*s) {
        c = D_01D36280;
        D_01D347A4 = c;
        D_01D36280[0].p = s;
        s += 0x64;
    }
    while (*s) {
        c->next = &D_01D36280[n + 1];
        D_01D36280[n + 1].prev = c;
        n++;
        c = c->next;
        c->p = s;
        s += 0x64;
    }
    if (n >= 0x1D6) {
        *(s32 *)1 = 1;
    }
    *pp = s + 4;
}

/* 0x307FC0 */
void scene3d_skins_read(s32 *p) {
    A_307FC0 *s;
    s32 cnt;
    AN_307FC0 *c;
    s = (A_307FC0 *)*p;
    cnt = 0;
    if (s->b0) {
        D_01D347A8 = c = &D_01D35990[0];
        D_01D35990[0].a = s;
        s->k50 = (s32)((u8 *)s + s->k50);
        s = (A_307FC0 *)((s32)s + (D_01D35990[0].a->k4C * 8 + 0x54));
    }
    while (s->b0) {
        c->next = &D_01D35990[cnt + 1];
        D_01D35990[cnt + 1].prev = c;
        cnt++;
        c = c->next;
        c->next = 0;
        c->a = s;
        s->k50 = (s32)((u8 *)s + s->k50);
        s = (A_307FC0 *)((s32)s + (c->a->k4C * 8 + 0x54));
    }
    if ((u32)cnt >= 0xBE) {
        *(s32 *)1 = 1;
    }
    *p = (s32)s + 4;
}
