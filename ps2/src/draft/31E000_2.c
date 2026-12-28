/* 0x31E000-0x31EFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct E_31E590 {
    s8 p[0x110];
    u32 z;
    void (*f)(struct E_31E590 *);
} E_31E590;
typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef struct {
    u16 x;
    u16 y;
    u16 c;
} P_31EB30;
typedef s8 *va_list_31EF60;
typedef struct {
    u16 x;
    u16 y;
    u16 g;
} GL_31EF60;

extern E_31E590 *D_01DA47B0[];
extern E_31E590 g_draws[];
extern GL_31EF60 D_01DA42C0[];
extern s32 *g_font_packet_at;
extern s32 *g_packet_at;
extern s32 g_dma_gif;
extern s32 g_draws_count;
extern s32 D_01DA29E8;
extern s32 D_01DA2A10;
extern s32 D_01DA2A90;
extern s32 D_01DA4780;
extern s32 D_01DA4790;
extern s32 D_01DA4794;
extern s32 D_01DA4798;
extern s32 D_01DA479C;
extern s32 D_01DA47A0;
extern s32 D_700000C0[];
extern s32 D_700000D0[];
extern s32 D_70000160[];
extern u32 D_01DA2A00[];
extern u8 g_paused;
extern volatile u8 g_options_display;

extern s32 vsprintf(s8 *, s8 *, va_list_31EF60);
extern u16 fixed_font_symbol(u16);
extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void draw_list_sort_and_draw(void);
extern void back_color_draw(void);
extern void fixed_font_letter_draw(P_31EB30 *);
extern void fixed_font_queue(s32, s32, s8 *, ...);

/* 0x31E590 */
void draw_list_sort_and_draw(void) {
    s32 i, n, moved;
    E_31E590 *e;
    if (g_paused == 0) {
        D_01DA29E8 = g_draws_count;
    } else {
        g_draws_count = D_01DA29E8;
    }
    if (g_draws_count == 0) {
        return;
    }
    for (i = 0; i < g_draws_count; i++) {
        D_01DA47B0[i] = &g_draws[i];
    }
    n = g_draws_count;
    if (n > 1) {
        n--;

        do {
            moved = 0;
            for (i = 0; i < n; i++) {
                if (D_01DA47B0[i]->z > D_01DA47B0[i + 1]->z) {
                    e = D_01DA47B0[i];
                    D_01DA47B0[i] = D_01DA47B0[i + 1];
                    moved = 1;
                    D_01DA47B0[i + 1] = e;
                }
            }
        } while (moved);
    }
    D_01DA47A0 = 0;
    D_01DA479C = 0;
    D_01DA4798 = 0;
    D_01DA4794 = 0;
    D_01DA4790 = 0;
    D_01DA4780 = 0;
    for (i = 0; i < g_draws_count; i++) {
        D_01DA47B0[i]->f(D_01DA47B0[i]);
    }
    g_draws_count = 0;
}

/* 0x31E820 */
void back_color_draw(void) {
    s32 i;
    u32 c;
    s32 r;
    s32 g;
    s32 b;
    s32 x;
    s32 y;
    g_packet_at = D_700000D0;
    ((u64 *)g_packet_at)[0] = (u64)0x8001 | (u64)0x80264000 << 32;
    ((u64 *)g_packet_at)[1] = 0x51515151;
    g_packet_at += 4;
    for (i = 0; i < 4; i++) {
        c = D_01DA2A00[i];
        r = (s32)(c & 0xFF0000) >> 16;
        g = (s32)(c & 0xFF00) >> 8;
        b = c & 0xFF;
        x = i & 1 ? 640 : 0;
        y = i > 1 ? 448 : 0;
        g_packet_at[0] = r;
        g_packet_at[1] = g;
        g_packet_at[2] = b;
        g_packet_at[3] = 0x80;
        g_packet_at += 4;
        g_packet_at[0] = x * 16 + 0x6C00;
        g_packet_at[1] = y * 16 + 0x7200;
        g_packet_at[2] = 0;
        g_packet_at[3] = 0;
        g_packet_at += 4;
    }
    *(s128_1A0F90 *)D_700000C0 = 0;
    D_700000C0[0] = 0x10000009;
    *(s128_1A0F90 *)D_70000160 = 0;
    D_70000160[0] = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, D_700000C0);
    while (*(volatile s32 *)0x1000A000 & 0x100)
        ;
}

/* 0x31EB30 */
void fixed_font_letter_draw(P_31EB30 *p) {
    s32 x;
    s32 y;
    s32 u;
    s32 v;
    s32 c;
    x = p->x;
    y = p->y;
    c = p->c;
    u = (c & 0xF) * 16;
    v = c & 0xF0;
    ((u64 *)g_font_packet_at)[0] = (u64)4 | (u64)0x10000000 << 32;
    ((u64 *)g_font_packet_at)[1] = 0xE;
    ((u64 *)g_font_packet_at)[2] = 0;
    ((u64 *)g_font_packet_at)[3] = 0x3F;
    ((u64 *)g_font_packet_at)[4] = (u64)0x3EA0 | (u64)8 << 14 | (u64)0x14 << 20 | (u64)8 << 26 | (u64)8 << 30 | (u64)1 << 34 |
                             (u64)0 << 35 | (u64)0x3F20 << 37 | (u64)2 << 51 | (u64)0 << 55 | (u64)0 << 56 |
                             (u64)1 << 61;
    ((u64 *)g_font_packet_at)[5] = 6;
    ((u64 *)g_font_packet_at)[6] = 0;
    ((u64 *)g_font_packet_at)[7] = 0x14;
    ((u64 *)g_font_packet_at)[8] = 5;
    ((u64 *)g_font_packet_at)[9] = 8;
    ((u64 *)g_font_packet_at)[10] = (u64)0x8001 | (u64)0x60AB4000 << 32;
    ((u64 *)g_font_packet_at)[11] = 0x513513;
    g_font_packet_at += 24;
    g_font_packet_at[0] = u * 16 + 8;
    g_font_packet_at[1] = v * 16 + 8;
    g_font_packet_at[2] = 0;
    g_font_packet_at[3] = 0;
    g_font_packet_at += 4;
    g_font_packet_at[0] = 0x80;
    g_font_packet_at[1] = 0x80;
    g_font_packet_at[2] = 0x80;
    g_font_packet_at[3] = 0x80;
    g_font_packet_at += 4;
    g_font_packet_at[0] = x * 16 + 0x6C00;
    g_font_packet_at[1] =
        g_options_display ? (((s32)((u32)(y * 16) + 0x7000) - 0x8000) * 448 / 480 + 0x8000) & ~0xF : y * 16 + 0x7000;
    g_font_packet_at[2] = 0;
    g_font_packet_at[3] = 0;
    g_font_packet_at += 4;
    g_font_packet_at[0] = (u + 16) * 16;
    g_font_packet_at[1] = (v + 16) * 16;
    g_font_packet_at[2] = 0;
    g_font_packet_at[3] = 0;
    g_font_packet_at += 4;
    g_font_packet_at[0] = 0x80;
    g_font_packet_at[1] = 0x80;
    g_font_packet_at[2] = 0x80;
    g_font_packet_at[3] = 0x80;
    g_font_packet_at += 4;
    g_font_packet_at[0] = (x + 16) * 16 + 0x6C00;
    g_font_packet_at[1] = g_options_display ? (((s32)((u32)((y + 16) * 16) + 0x7000) - 0x8000) * 448 / 480 + 0x8000) & ~0xF
                               : (y + 16) * 16 + 0x7000;
    g_font_packet_at[2] = 0;
    g_font_packet_at[3] = 0;
    g_font_packet_at += 4;
    D_01DA2A90++;
}

/* 0x31EF60 */
void fixed_font_queue(s32 x, s32 y, s8 *f, ...) {
    s8 buf[0x100];
    va_list_31EF60 ap;
    u16 c;
    s8 *p;
    (ap = (va_list_31EF60)__builtin_next_arg(f) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8));
    vsprintf(buf, f, ap);
    for (x = (u16)(x * 16), p = buf; *p; x = (u16)(x + 16), D_01DA2A10++) {
        if (D_01DA2A10 >= 32) {
            *((s32 *)1) = 1;
        }
        c = *(p++);
        if ((c >= 'a') && (c <= 'z')) {
            c -= 0x20;
        }
        c = fixed_font_symbol(c);
        (*(D_01DA42C0 + D_01DA2A10)).x = x;
        (*(D_01DA2A10 + D_01DA42C0)).y = ((u16)y) * 16;
        (*(D_01DA2A10 + D_01DA42C0)).g = c;
    }
}
