/* 0x353000-0x353FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[6];
    u8 won;
    u8 hits;
    u8 c8;
    u8 c9;
    s8 b[10];
    s16 wins;
    s8 c[6];
    s16 h1C;
    s16 h1E;
    s16 h20;
    s16 h22;
    s16 h24;
    s16 h26;
    s8 d[0x220];
} T_353500;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
} R_302AE0;
typedef struct {
    u8 id;
    s8 st;
    s16 x;
    s16 y;
    s8 p[14];
    s32 cnt;
} W_3532A0;
typedef struct {
    s8 a[16];
    W_3532A0 *w;
} K_3532A0;

extern R_302AE0 D_003D97B4;
extern R_302AE0 D_003D97C0;
extern T_353500 teams[];
extern f32 D_01DFBF28;
extern s16 D_01DFBF02;
extern s32 g_round_flags;
extern s32 g_curtain_height;
extern s32 g_menu_fade;
extern s32 D_01DFBED4;
extern s32 g_challenge_events;
extern s32 D_01DFBEE0;
extern s32 g_challenge_rules;
extern s32 D_01DFBEE8;
extern s32 D_01DFBEEC;
extern s32 D_01DFBEF0;
extern s32 g_challenge_count;
extern s32 D_01DFBEF8;
extern s8 D_00405580[];
extern s8 g_challenge;
extern s8 D_01DFBF15;
extern s8 D_01DFBF16;
extern u8 (*D_003D9870[])(void);
extern u8 (*D_01DFBF20)(void);
extern u8 D_009BDB78;
extern u8 D_009BDB79;
extern u8 D_009BDB7A;
extern u8 D_009BDDC0;
extern u8 D_009BDDC1;
extern u8 D_009BDDC2;
extern u8 g_player_side;
extern u8 g_menu_flags;
extern u8 D_01DFBED1;
extern u8 g_challenge_step;
extern u8 D_01DFBED8;
extern u8 D_01DFBED9;
extern u8 D_01DFBEDA;
extern u8 D_01DFBEDB;
extern u8 D_01DFBF04;
extern u8 D_01DFBF05;
extern u8 D_01DFBF06;
extern u8 D_01DFBF07;
extern u8 D_01DFBF08;
extern u8 D_01DFBF09;
extern u8 D_01DFBF14;

extern u16 pads_pressed(s32, s32, s32);
extern void *task_start(void (*)(void), void *, s32, s32, s32);
extern void task_end(void *);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_quad_add_turned(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8, s32, s32, s32);
extern void challenge_menu_state_clear(void);
extern void challenge_state_retry(void);
extern void challenge_state_retry_all(void);
extern void challenge_result_task(K_3532A0 *);
extern void challenge_result_next(void);

/* 0x353500 */
void challenge_state_retry(void) {
    s32 i;
    s8 b;
    s8 a;
    g_challenge_step = 0;
    D_01DFBED8 = 0;
    D_01DFBED9 = 0;
    D_01DFBED4 = 0;
    D_01DFBEDA = 0;
    g_challenge_events = 0;
    D_01DFBEE0 = 0;
    g_challenge_rules = 0;
    D_01DFBEE8 = 0;
    D_01DFBEEC = 0;
    D_01DFBEF0 = 0;
    g_challenge_count = 0;
    D_01DFBEF8 = 0;
    D_01DFBF02 = 0;
    D_01DFBEDB = 0;
    D_01DFBF14 = 0;
    D_009BDB78 = D_01DFBF04;
    D_009BDDC0 = D_01DFBF07;
    D_009BDB79 = D_01DFBF05;
    D_009BDDC1 = D_01DFBF08;
    D_009BDB7A = D_01DFBF06;
    D_009BDDC2 = D_01DFBF09;
    for (i = 0; i < 2; i++) {
        teams[i].wins = 0;
        teams[i].won = 0xFF;
        teams[i].hits = 0;
        teams[i].c8 = 0;
        teams[i].c9 = 0;
        teams[i].h1C = 0;
        teams[i].h1E = 0;
        teams[i].h20 = 0;
        teams[i].h22 = 0;
        teams[i].h24 = 0;
        teams[i].h26 = 0;
    }
    a = D_01DFBF15;
    b = D_01DFBF16;
    D_01DFBF20 = D_003D9870[g_challenge];
    D_01DFBF20();
    D_01DFBF15 = a;
    D_01DFBF16 = b;
    challenge_menu_state_clear();
}

/* 0x3536A0 */
void challenge_state_retry_all(void) {
    s32 i;
    s8 a;
    s8 b;
    D_01DFBED1 = 0;
    g_challenge_step = 0;
    D_01DFBED8 = 0;
    D_01DFBED9 = 0;
    D_01DFBED4 = 0;
    D_01DFBEDA = 0;
    g_challenge_events = 0;
    D_01DFBEE0 = 0;
    g_challenge_rules = 0;
    D_01DFBEE8 = 0;
    D_01DFBEEC = 0;
    D_01DFBEF0 = 0;
    g_challenge_count = 0;
    D_01DFBEF8 = 0;
    D_01DFBF02 = 0;
    D_01DFBEDB = 0;
    D_01DFBF14 = 0;
    D_009BDB78 = D_01DFBF04;
    D_009BDDC0 = D_01DFBF07;
    D_009BDB79 = D_01DFBF05;
    D_009BDDC1 = D_01DFBF08;
    D_009BDB7A = D_01DFBF06;
    D_009BDDC2 = D_01DFBF09;
    for (i = 0; i < 2; i++) {
        teams[i].wins = 0;
        teams[i].won = 0xFF;
        teams[i].hits = 0;
        teams[i].c8 = 0;
        teams[i].c9 = 0;
        teams[i].h1C = 0;
        teams[i].h1E = 0;
        teams[i].h20 = 0;
        teams[i].h22 = 0;
        teams[i].h24 = 0;
        teams[i].h26 = 0;
    }
    a = D_01DFBF15;
    b = D_01DFBF16;
    D_01DFBF20 = D_003D9870[g_challenge];
    D_01DFBF20();
    if (b >= a) {
        if (b > 0) {
            b--;
        }
    } else if (a > 0) {
        a--;
    }
    D_01DFBF15 = a;
    D_01DFBF16 = b;
    challenge_menu_state_clear();
}

/* 0x353890 */
void challenge_result_task(K_3532A0 *t) {
    R_302AE0 *r;
    s32 h;
    s32 v;
    s32 x;
    s32 y;
    W_3532A0 *w;
    if (g_menu_flags & 8) {
        task_end(t);
        return;
    }
    w = t->w;
    switch (w->st) {
    case 0:
        menu_quad_add(0, 0xE0 - g_curtain_height / 2, -0x57E1, 0x280, g_curtain_height, 0, 0, 0x20, 0x20, 0xA0, 0, 0x41);
        g_curtain_height += 3;
        if (g_curtain_height > 0x80) {
            w->st++;
        }
        break;
    case 1:
        menu_quad_add(0, 0xA0, -0x57E1, 0x280, 0x80, 0, 0, 0x20, 0x20, 0xA0, 0, 0x41);
        w->cnt++;
        if (w->cnt > 300 || pads_pressed(g_player_side, 0, 0x2000)) {
            if ((g_round_flags & 0x100) == 0 && (g_round_flags & 0x10000) == 0) {
                challenge_menu_state_clear();
                g_curtain_height = 0;
                task_start(challenge_result_next, D_00405580, 0, 0, 0);
            }
            w->st++;
        }
        break;
    case 2:
        menu_quad_add(0, 0xA0, -0x57E1, 0x280, 0x80, 0, 0, 0x20, 0x20, 0xA0, 0, 0x41);
        break;
    }
    if (D_01DFBEDB & 1) {
        r = (R_302AE0 *)(s32)&D_003D97B4;
    } else {
        r = (R_302AE0 *)(s32)&D_003D97C0;
    }
    if (D_01DFBF28 > 1.0f) {
        D_01DFBF28 = D_01DFBF28 - 0.05f;
    } else {
        D_01DFBF28 = 1.0f;
    }
    h = 128.0 * D_01DFBF28;
    v = 512.0 * D_01DFBF28;
    x = 0x140 - h / 2;
    y = 0xF0 - v / 2;
    menu_quad_add_turned(x, y - 16, -0x57CD, h, v, r->x, r->y, r->w, r->h, g_menu_fade, 0, r->z, 0x5A);
    g_menu_fade += 8;
    if (g_menu_fade > 0xFF) {
        g_menu_fade = 0xFF;
    }
}
