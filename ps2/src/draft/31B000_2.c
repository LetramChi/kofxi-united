/* 0x31B000-0x31BFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 col;
    s32 k18;
} V_31B310;
typedef struct {
    s32 k0;
    u32 d[1];
} M_31B310;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 col;
} E_314180;
typedef struct {
    u8 *pal;
    u8 *px;
    s32 type;
    s32 slot;
    V_31B310 v[4];
    s8 q[0x90];
    u32 z;
    void (*fn)(void);
} S_31B310;
typedef struct {
    u32 n;
    E_314180 e[4];
    s8 q[0xCC];
    u32 z;
    void (*fn)(void);
} G_31B310;

extern S_31B310 g_draws[];
extern s32 g_draws_count;

extern void *memcpy(void *, void *, u32);
extern void polygon_2d_draw(void);
extern void stage_quad_add(V_31B310 *, s32, M_31B310 *, s32);
extern void stage_quad_draw_4bit(void);
extern void stage_quad_draw_8bit(void);

/* 0x31B310 */
void stage_quad_add(V_31B310 *v, s32 mode, M_31B310 *m, s32 n) {
    S_31B310 *e;
    G_31B310 *g;
    u32 type;
    u32 w;
    if (v[0].x < -320.0f && v[3].x < -320.0f) {
        return;
    }
    if (v[0].x > 320.0f && v[3].x > 320.0f) {
        return;
    }
    if (v[0].y < -324.0f && v[3].y < -324.0f) {
        return;
    }
    if (v[0].y > 324.0f && v[3].y > 324.0f) {
        return;
    }
    if (g_draws_count >= 400) {
        *(s32 *)1 = 1;
    }
    e = &g_draws[g_draws_count++];
    e->z = (u32)(1000.0f * v->z) + 0x80000000;
    if (mode == 0) {
        w = m->d[0];
        e->pal = (u8 *)m;
        e->pal += w & 0xFFFFFF;
        e->slot = n & 1 ? 2 : 0;
        w = m->d[n];
        type = w >> 24;
        e->px = (u8 *)m;
        e->px += w & 0xFFFFFF;
        e->type = type;
        memcpy(e->v, v, 0x70);
        e->fn = stage_quad_draw_4bit;
        if (type > 1) {
            e->fn = stage_quad_draw_8bit;
        }
    } else {
        g = (G_31B310 *)e;
        g->fn = polygon_2d_draw;
        g->n = 4;
        g->e[0].x = 320.0f + v[0].x;
        g->e[0].y = 240.0f + v[0].y;
        g->e[0].z = v[0].z;
        g->e[0].col = v[0].col;
        g->e[1].x = 320.0f + v[1].x;
        g->e[1].y = 240.0f + v[1].y;
        g->e[1].z = v[1].z;
        g->e[1].col = v[1].col;
        g->e[2].x = 320.0f + v[2].x;
        g->e[2].y = 240.0f + v[2].y;
        g->e[2].z = v[2].z;
        g->e[2].col = v[2].col;
        g->e[3].x = 320.0f + v[3].x;
        g->e[3].y = 240.0f + v[3].y;
        g->e[3].z = v[3].z;
        g->e[3].col = v[3].col;
    }
}
