/* 0x341000-0x341FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
    u64 d[2];
    s64 s[2];
} QW_207F10;
typedef struct {
    s32 A60;
    s32 A64;
    s32 A68;
    s32 A6C;
    s32 A70;
    s32 A74;
    s32 A78;
    s32 A7C;
    s32 pad[5];
    f32 z;
    f32 x;
    f32 y;
    u32 a;
    u32 b;
    u32 w;
    u32 h;
} VW_3414A0;
typedef struct {
    s32 a[4];
} Z_3417F0;
typedef struct {
    s8 id;
    s8 st;
    s16 x;
    s16 y;
    s8 q[2];
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
} W_331CA0;
typedef struct {
    s8 a[16];
    W_331CA0 *w;
} K_331CA0;

extern QW_207F10 *g_gallery_packet_at;
extern VW_3414A0 g_gallery_view;
extern Z_3417F0 *volatile D_01DDEA58;
extern s16 D_009BEA22;
extern s16 D_009BEA2C;
extern s16 D_009BEA2E;
extern s16 pads[];
extern s32 g_menu_fade;
extern s32 D_01DDE900;
extern s32 D_01DDEA90;
extern s32 D_01DDEAA0;
extern s32 D_01DDEAA4;
extern s32 D_01DDEAA8;
extern s32 D_01DDEAAC;
extern s8 D_00404F08[];
extern u32 D_003D3EE8[];
extern u32 D_003D3EF8[];
extern u8 g_menu_step;
extern u8 g_menu_which;

extern K_331CA0 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern s32 gallery_number_unlocked(s32);
extern void sound_play(s32, s32);
extern void menu_background_task(void);
extern void gallery_picture_list(void);
extern void gallery_picture_fit(void);
extern void gallery_tile_draw(s32, s32, s32);
extern void gallery_tile_place_draw(u32, u32);
extern void gallery_picture_load(s32);
extern void gallery_picture_open(s32);
extern void gallery_picture_move(void);
extern void gallery_demo_back(void);
extern void task_set(void (*)(void));

/* 0x3411B0 */
void gallery_tile_draw(s32 x, s32 y, s32 n) {
    g_gallery_packet_at[0].d[0] = (((u64)0x10000000) << 32) | 4;
    g_gallery_packet_at[0].d[1] = 0xE;
    g_gallery_packet_at[1].d[0] = 0;
    g_gallery_packet_at[1].d[1] = 0x3F;
    g_gallery_packet_at[2].d[0] = (((((D_01DDE900 * 512) + 0x3480) | (((u64)4) << 14)) | (0 << 20)) | (7 << 26)) |
                         ((((u64)7) << 30) | (((u64)0x2000000D) << 32));
    g_gallery_packet_at[2].d[1] = 6;
    g_gallery_packet_at[3].d[0] = 0x60;
    g_gallery_packet_at[3].d[1] = 0x14;
    g_gallery_packet_at[4].d[0] = 5;
    g_gallery_packet_at[4].d[1] = 8;
    g_gallery_packet_at[5].d[0] = (((u64)0x60AB4000) << 32) | 0x8001;
    g_gallery_packet_at[5].d[1] = 0x413413;
    g_gallery_packet_at += 6;
    g_gallery_packet_at->w[0] = 0;
    g_gallery_packet_at->w[1] = 0;
    g_gallery_packet_at->w[2] = 0;
    g_gallery_packet_at->w[3] = 0;
    g_gallery_packet_at++;
    g_gallery_packet_at->w[0] = 0xFF;
    g_gallery_packet_at->w[1] = 0x80;
    g_gallery_packet_at->w[2] = 0x80;
    g_gallery_packet_at->w[3] = 0x80;
    g_gallery_packet_at++;
    g_gallery_packet_at->w[0] = x * 16;
    g_gallery_packet_at->w[1] = y * 16;
    g_gallery_packet_at->w[2] = 0x100;
    g_gallery_packet_at->w[3] = 0;
    g_gallery_packet_at++;
    g_gallery_packet_at->w[0] = 0x800;
    g_gallery_packet_at->w[1] = 0x800;
    g_gallery_packet_at->w[2] = 0;
    g_gallery_packet_at->w[3] = 0;
    g_gallery_packet_at++;
    g_gallery_packet_at->w[0] = 0xFF;
    g_gallery_packet_at->w[1] = 0x80;
    g_gallery_packet_at->w[2] = 0x80;
    g_gallery_packet_at->w[3] = 0x80;
    g_gallery_packet_at++;
    g_gallery_packet_at->w[0] = (x + n) * 16;
    g_gallery_packet_at->w[1] = (y + n) * 16;
    g_gallery_packet_at->w[2] = 0x100;
    g_gallery_packet_at->w[3] = 0;
    g_gallery_packet_at++;
}

/* 0x3414A0 */
void gallery_tile_place_draw(u32 a, u32 b) {
    s32 n, w, h;
    n = 128.0f * g_gallery_view.z;
    w = (s32)(2048.0f - (f32)(g_gallery_view.w / 2) * g_gallery_view.z);
    h = (s32)(2048.0f - (f32)(g_gallery_view.h / 2) * g_gallery_view.z);
    {
        s32 x = w, y = h;
        x += g_gallery_view.x + (u32)(a * n);
        y += g_gallery_view.y + (u32)(b * n);
        if (x + n < 0x400) {
            n = 0;
        }
        gallery_tile_draw(x, y, n);
    }
}

/* 0x3417F0 */
void gallery_picture_open(s32 arg0) {
    gallery_picture_load(arg0);
    {
        Z_3417F0 *p = D_01DDEA58;
        D_01DDEA90 = arg0;
        D_01DDEAA0 = p->a[0];
        D_01DDEAA4 = p->a[1];
        D_01DDEAA8 = p->a[2];
        D_01DDEAAC = p->a[3];
    }
    gallery_picture_fit();
}

/* 0x341CC0 */
void gallery_picture_move(void) {
    s32 a = (s16)(pads[0] | D_009BEA2C);
    s32 b = (s16)(D_009BEA22 | D_009BEA2E);
    s16 c;
    W_331CA0 *w;
    s32 n, d, n0;
    if (a & 0x80) {
        g_gallery_view.x += 2.0f;
        if (a & 0x800) {
            g_gallery_view.x += 4.0f;
        }
    }
    if (a & 0x20) {
        g_gallery_view.x -= 2.0f;
        if (a & 0x800) {
            g_gallery_view.x -= 4.0f;
        }
    }
    if (a & 0x40) {
        g_gallery_view.y -= 2.0f;
        if (a & 0x800) {
            g_gallery_view.y -= 4.0f;
        }
    }
    if (a & 0x10) {
        g_gallery_view.y += 2.0f;
        if (a & 0x800) {
            g_gallery_view.y += 4.0f;
        }
    }
    if (a & 0x8000) {
        g_gallery_view.z -= 0.05f;
        if (g_gallery_view.z < 0.25f) {
            g_gallery_view.z = 0.25f;
        }
    }
    if (g_menu_step > 2) {
        if (a & 0x1000) {
            g_gallery_view.z += 0.05f;
            if (!(g_gallery_view.z <= 2.0f)) {
                g_gallery_view.z = 2.0f;
            }
        }
        if (!(g_gallery_view.x < 320.0f + g_gallery_view.w / 2.0f * g_gallery_view.z)) {
            g_gallery_view.x = 320.0f + g_gallery_view.w / 2.0f * g_gallery_view.z;
        }
        if (g_gallery_view.x < -(320.0f + g_gallery_view.w / 2.0f * g_gallery_view.z)) {
            g_gallery_view.x = -(320.0f + g_gallery_view.w / 2.0f * g_gallery_view.z);
        }
        if (g_gallery_view.y < -(224.0f + g_gallery_view.h / 2.0f * g_gallery_view.z)) {
            g_gallery_view.y = -(224.0f + g_gallery_view.h / 2.0f * g_gallery_view.z);
        }
        if (g_gallery_view.y > 224.0f + g_gallery_view.h / 2.0f * g_gallery_view.z) {
            g_gallery_view.y = 224.0f + g_gallery_view.h / 2.0f * g_gallery_view.z;
        }
        c = b;
        if (c & 0x2000) {
            sound_play(0x126, 0);
            gallery_picture_fit();
        }
        if (c & 0x4000) {
            sound_play(0x13E, 0);
            g_gallery_view.A70 = 3;
            D_009BEA22 = 0;
            D_009BEA2E = 0;
            if (g_gallery_view.A78 == 2) {
                gallery_demo_back();
            } else {
                task_set(gallery_picture_list);
                g_menu_step = 0;
                g_menu_fade = 0xFF;
                g_gallery_view.A60 = 1;
                g_menu_which = g_gallery_view.A78 + 15;
                w = task_start(menu_background_task, D_00404F08, 0, 0x34, 0)->w;
                w->v8 = g_gallery_view.A78;
                w->v10 = 0x5A;
                w->vC = 1;
                w->v10 = 0;
                w->v14 = 0;
            }
        } else if (c & 0x300) {
            if (g_gallery_view.A78 == 2) {
                n0 = g_gallery_view.A68 + g_gallery_view.A64 * D_003D3EE8[g_gallery_view.A78];
                n = n0;
                if (c & 0x200) {
                    d = 1;
                } else if (c & 0x100) {
                    d = -1;
                }
                do {
                    n += d;
                    if (n < 16) {
                        n = D_003D3EF8[g_gallery_view.A78] - 1;
                    } else if (n >= D_003D3EF8[g_gallery_view.A78]) {
                        n = 16;
                    }
                } while (!gallery_number_unlocked(n));
                if (n0 != n) {
                    g_gallery_view.A64 = n / D_003D3EE8[g_gallery_view.A78];
                    g_gallery_view.A68 = n % D_003D3EE8[g_gallery_view.A78];
                    g_menu_step = 0;
                }
            } else {
                n0 = g_gallery_view.A68 + g_gallery_view.A64 * D_003D3EE8[g_gallery_view.A78];
                n = n0;
                do {
                    if (c & 0x200) {
                        n++;
                    } else if (c & 0x100) {
                        n--;
                    }
                    if (n < 0) {
                        n = D_003D3EF8[g_gallery_view.A78] - 1;
                    } else if (n >= D_003D3EF8[g_gallery_view.A78]) {
                        n = 0;
                    }
                } while (!gallery_number_unlocked(n));
                if (n0 != n) {
                    g_gallery_view.A64 = n / D_003D3EE8[g_gallery_view.A78];
                    g_gallery_view.A68 = n % D_003D3EE8[g_gallery_view.A78];
                    g_menu_step = 0;
                }
            }
        } else if (c & 8) {
            g_gallery_view.A74 = !g_gallery_view.A74;
        }
    }
}
