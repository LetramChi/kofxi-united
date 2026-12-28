/* 0x20A000-0x20AFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 k[4];
    s32 code;
    s32 z[3];
} ERR_209B70;
typedef struct {
    s8 a[15];
    s8 b[9];
    s8 c[164];
    s32 n;
} USER_209B70;
typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
    u64 d[2];
    s64 s[2];
} QW_207F10;

extern QW_207F10 *D_01C0A460;
extern QW_207F10 *D_01C0A470;
extern s32 D_0039A850[];
extern s32 D_0039A860[];
extern s32 D_003D4300;
extern s32 D_01C0A070;
extern s32 D_01C0A078;
extern s32 D_01C0A4A0[];
extern s32 D_01C0A4A8[];
extern s32 D_01C0A4B0[];
extern s8 D_003D4200[];
extern s8 D_003EF8C0[];
extern s8 D_003EF910[];
extern s8 D_003EF930[];
extern s8 D_01C0A020[];
extern s8 D_01C0A040[];
extern u8 D_01C0A450[];
extern volatile u8 g_options_display;

extern s32 menu_texture_page_slot(u8);
extern s32 func_0021EE90(void);
extern void *strcpy(void *, void *);
extern void network_error_show(s32, s32, void *);
extern void network_logout_poll(void);
extern void network_logout_end(void);
extern void menu_sprite_transition(s32, s32, s32, s32 *, s32 *, s32 *);
extern void menu_text_transition_set(s32, s32);
extern void menu_sprite_piece_draw(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0021EF78(void);
extern void func_0021F018(void *);
extern void func_0021F2C8(void *);
extern void func_00225F58(s8 *, s32, s32, s8 *, ...);
extern void task_set_next(void *);

/* 0x20A220 */
void network_logout_poll(void) {
    ERR_209B70 err;
    USER_209B70 u;
    s32 r = func_0021EE90();
    if (r == 1) {
        func_0021F018(&err);
        network_error_show(0xB, err.code, &err);
        func_0021EF78();
    } else if (r == 0x32) {
        func_0021F2C8(&u);
        func_00225F58(D_003EF910, 0x1A5, 5, D_003EF930, u.a, u.b, u.c, u.n);
        strcpy(D_003D4200, u.c);
        D_003D4300 = u.n;
        strcpy(D_01C0A040, u.a);
        strcpy(D_01C0A020, u.b);
        task_set_next(network_logout_end);
    } else if (r) {
        func_00225F58(D_003EF910, 0x1B2, 5, D_003EF8C0, r);
    }
}

/* 0x20A660 */
void menu_text_transition_set(s32 a, s32 b) {
    menu_sprite_transition(a, b, 0x80, D_01C0A4A8, D_01C0A4A0, D_01C0A4B0);
}

/* 0x20A680 */
s32 menu_texture_page_slot(u8 c) {
    s32 i;
    u8 *p;
    u8 d;
    for (i = 0, p = D_01C0A450; *p; i++, p++) {
        if (*p == c) {
            return i;
        }
    }
    if (i >= 4) {
        i = 0;
    }
    D_01C0A450[i] = c;
    return i;
}

/* 0x20A6F0 */
void menu_sprite_piece_draw(s32 x, s32 y, s32 w, s32 h, s32 c, s32 page, s32 u, s32 v, s32 uw, s32 vh, s32 side) {
    QW_207F10 *p;
    s32 k = menu_texture_page_slot(page);
    u64 f;
    p = (side == 0) ? (D_01C0A470) : (D_01C0A460);
    p[0].d[0] = (((u64)0x10000000) << 32) | 4;
    p[0].d[1] = 0xE;
    p[1].d[0] = 0;
    p[1].d[1] = 0x3F;
    p[2].d[0] = (((((((((((u64)D_0039A850[k]) | (4 << 14)) | (0x13 << 20)) | (8 << 26)) |
                      ((((u64)9) << 30) | (((u64)1) << 34))) |
                     (0 << 35)) |
                    (((u64)D_0039A860[k]) << 37)) |
                   (0 << 51)) |
                  (0 << 56)) |
                 (0 << 55)) |
                (((u64)1) << 61);
    p[2].d[1] = 6;
    f = (g_options_display) ? (1) : (0);
    p[3].d[0] = (f << 5) | (((u64)f) << 6);
    p[3].d[1] = 0x14;
    p[4].d[0] = 5;
    p[4].d[1] = 8;
    p[5].d[0] = (((u64)0x60AB4000) << 32) | 0x8001;
    p[5].d[1] = 0x413413;
    p[6].w[0] = (u * 16) + 8;
    p[6].w[1] = (v * 16) + 8;
    p[6].w[2] = 0;
    p[6].w[3] = 0;
    p[7].w[0] = 0x80;
    p[7].w[1] = 0x80;
    p[7].w[2] = 0x80;
    p[7].w[3] = c;
    p[8].w[0] = (x * 16) + 0x6C00;
    p[8].w[1] = (g_options_display) ? (((((((s32)((y * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                             : ((y * 16) + 0x7100);
    p[8].w[2] = -0x57CD;
    p[8].w[3] = 0;
    p[9].w[0] = (u + uw) * 16;
    p[9].w[1] = (v + vh) * 16;
    p[9].w[2] = 0;
    p[9].w[3] = 0;
    p[10].w[0] = 0x80;
    p[10].w[1] = 0x80;
    p[10].w[2] = 0x80;
    p[10].w[3] = c;
    p[11].w[0] = ((x + w) * 16) + 0x6C00;
    p[11].w[1] = (g_options_display) ? (((((((s32)(((y + h) * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                              : (((y + h) * 16) + 0x7100);
    p[11].w[2] = -0x57CD;
    p[11].w[3] = 0;
    if (side == 0) {
        D_01C0A070++;
        D_01C0A470 = p + 12;
    } else {
        D_01C0A078++;
        D_01C0A460 = p + 12;
    }
}
