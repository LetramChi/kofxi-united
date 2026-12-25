/* 0x335000-0x335FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
    s8 p[3];
} R_330D40;
typedef struct {
    s8 id;
    s8 st;
    s16 x;
    s16 y;
    s8 q[2];
    u32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
} W_3356C0;
typedef struct {
    s8 a[16];
    W_3356C0 *w;
} K_3356C0;
typedef struct {
    u16 a;
    u16 b;
    u16 c;
    s8 n[6];
    s32 v;
} L_3356C0;
typedef struct {
    u16 a;
    u16 b;
    u16 c;
    s8 n[4];
    u16 v;
} S_3356C0;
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
} W_3303D0;
typedef struct {
    s8 a[16];
    W_3303D0 *w;
} K_3303D0;

extern L_3356C0 D_0092ED50[];
extern L_3356C0 D_0092EDF0[];
extern L_3356C0 D_0092EE90[];
extern R_330D40 D_003D2290[];
extern R_330D40 D_003D22E4;
extern R_330D40 D_003D22F0;
extern R_330D40 D_003D22FC;
extern S_3356C0 D_0092EC50[];
extern S_3356C0 D_0092ECD0[];
extern s32 D_01DDE7C8;
extern s32 D_01DDE7D0;
extern s32 D_01DDE808;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404648[];
extern s8 D_009CB288;
extern u8 D_003D2630[];
extern u8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 D_01DDE820;

extern K_3303D0 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern s32 func_001A3420(s32, s32, s32);
extern s8 func_00336520(s8, s32);
extern s8 func_003367C0(s8, s32);
extern void func_0014E3F0(s32, s32);
extern void func_00156350(void (*)(void), void (*)(void));
extern void func_002FEC10(void);
extern void func_002FF1F0(void);
extern void func_00302AE0(R_330D40 *, s32, s32);
extern void func_00302C50(R_330D40 *, s32, s32, s32);
extern void func_00302E00(R_330D40 *, s32, s32, u32, s32);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032FCD0(void);
extern void func_0032FF70(void (*)(void), s8, s8, s16, s32, s32);
extern void func_00330010(void (*)(void), s8, s8, s16, s32, s32);
extern void func_00330220(void *);
extern void func_00331760(void);
extern void func_003356C0(K_3356C0 *);
extern void func_00335B20(s32, s32, s8 *);
extern void func_00335BF0(s32, s32, s32);
extern void func_00335D40(s32, s32, s32);
extern void func_00335D70(void);
extern void func_003361D0(void);
extern void func_003363A0(void);
extern void task_set(void (*)(void));

static int double_seen_3356C0(double x) {
    return x < 0;
}

/* 0x3356C0 */
void func_003356C0(K_3356C0 *t) {
    s32 x;
    s32 y;
    s32 x2;
    s32 n;
    s32 i;
    R_330D40 *b;
    func_00330220(t);
    x = t->w->x;
    b = D_003D2290;
    y = t->w->y;
    switch (t->w->id) {
    case 0:
        if (9 == D_01DDE820) {
            func_00302AE0(b, x, y);
            func_00302AE0(&b[2], x + 0x88, y);
        } else {
            i = D_01DDE820 - 8;
            func_00302AE0(b + D_003D2630[i], x, y);
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        n = (i = t->w->id - 1);
        if (!(n >= 5)) {
            func_00302AE0(b + 14, x, y);
            func_00302E00(&b[14], x + 0x20, y, 0xE0, 0x40);
            func_00302AE0(b + 15, x + 0x100, y);
        } else {
            func_00302AE0(b + 13, x, y);
            func_00302E00(&b[14], x + 0x20, y, 0xE0, 0x40);
            func_00302AE0(&b[14], x + 0x100, y);
        }
        x2 = x + 0x88;
        func_00302AE0(&b[n + 0x41], x2, y + 0x10);
        switch (D_01DDE820) {
        case 8: {
            L_3356C0 *p = D_0092EE90 + n;
            func_00335D40(x, y, p->a);
            func_00335D40(x + 0x28, y, p->b);
            func_00335D40(x + 0x50, y, p->c);
            func_00335B20(x + 0xD8, y + 0x10, p->n);
            func_00335BF0(x + 0x88, y + 0x20, p->v);
        } break;
        case 10: {
            L_3356C0 *p;
            p = n + D_0092EDF0;
            func_00335D40(x, y, p->a);
            func_00335D40(x + 0x28, y, p->b);
            func_00335D40(x + 0x50, y, p->c);
            func_00335B20(x + 0xD8, y + 0x10, p->n);
            func_00335BF0(x + 0x88, y + 0x20, p->v);
        } break;
        case 9: {
            S_3356C0 *p;
            p = D_0092ECD0 + n;
            func_00335D40(x, y, p->a);
            func_00335D40(x + 0x28, y, p->b);
            func_00335D40(x + 0x50, y, p->c);
            func_00335B20(x + 0xD8, y + 0x10, p->n);
            func_00302AE0(b + 75, x2, y + 0x22);
            func_00335BF0(x + 0x88, y + 0x20, p->v);
        } break;
        case 11: {
            L_3356C0 *p = D_0092ED50 + n;
            func_00335D40(x + 0x50, y, p->a);
            func_00335B20(x + 0xD8, y + 0x10, p->n);
            func_00335BF0(x + 0x88, y + 0x20, p->v);
        } break;
        case 12: {
            S_3356C0 *p;
            p = &n[D_0092EC50];
            func_00335D40(x + 0x50, y, p->a);
            func_00335B20(x + 0xD8, y + 0x10, p->n);
            func_00302AE0(b + 75, x2, y + 0x22);
            func_00335BF0(x + 0x88, y + 0x20, p->v);
        } break;
        }
        break;
    case 11:
        func_00302AE0(&b[16], x, y);
        func_00302C50(&D_003D22E4, x, y, -0x57D7);
        func_00302EA0(x + 0x20, y - 16, -0x57D7, 0x40, 0x20, ((R_330D40 *)(s32)&D_003D22F0)->x,
                      ((R_330D40 *)(s32)&D_003D22F0)->y, ((R_330D40 *)(s32)&D_003D22F0)->w,
                      ((R_330D40 *)(s32)&D_003D22F0)->h, 0xFF, 0, 3);
        func_00302C50(&D_003D22FC, x + 0x60, y, -0x57D7);
        break;
    }
}

/* 0x335D70 */
void func_00335D70(void) {
    s16 e;
    switch (D_01DDE818) {
    case 100:
        func_0032FCD0();
        D_01DDE818 = 1;
        break;
    case 0:
        func_0032FCD0();
        D_01DDE808 = 0;
        D_01DDE818++;
        break;
    case 1:
        if ((D_01DDE7D0 & 3) == 0 && D_01DDE7C8 < 6) {
            switch (D_01DDE7C8) {
            case 0:
                func_0032FF70(func_003361D0, 1, D_01DDE7C8, 0x280, 0x40, 0x160);
                D_01DDE7C8++;
                break;
            case 1:
            case 2:
            case 3:
                func_0032FF70(func_003361D0, 0, D_01DDE7C8, -0x200, (D_01DDE7C8 - 1) * 32 + 0xB0, 0x140);
                D_01DDE7C8++;
                break;
            case 4:
                func_00330010(func_003361D0, 0, D_01DDE7C8, -0x200, 0x180, 0xC0);
                D_01DDE7C8++;
                break;
            case 5:
                func_0032FF70(func_003361D0, 1, 5, 0x280, 0x190, 0x1E0);
                D_01DDE7C8++;
                break;
            }
        }
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            D_01DDE818++;
            D_01DDE810 = 0;
            func_00155B50(func_003363A0, D_00404648, 0, 0, 0);
        }
        D_01DDE7D0++;
        break;
    case 2:
        e = func_001A3420(2, 0, 0);
        D_01DDE808 = func_00336520(D_01DDE808, 4);
        if (D_01DDE808 == 2) {
            D_009CB288 = func_003367C0(D_009CB288, 2);
        }
        if (e & 0x2000) {
            switch (D_01DDE808) {
            case 0:
                func_0014E3F0(0x126, 0);
                D_01DDE818 = 4;
                break;
            case 1:
                func_0014E3F0(0x126, 0);
                D_01DDE818 = 5;
                break;
            case 3:
                func_0014E3F0(0x126, 0);
                D_01DDE818 = 3;
                break;
            }
        } else if (e & 1) {
            D_009CB288 = 0;
            func_0014E3F0(0x126, 0);
        } else if (e & 0x4000) {
            func_0014E3F0(0x13E, 0);
            D_01DDE818 = 3;
        }
        break;
    case 3:
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            task_set(func_00331760);
            D_01DDE820 = 1;
            D_01DDE818 = 0;
            main_menu_row = 6;
            main_menu_column = 0;
        }
        break;
    case 4:
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            func_00156350(func_002FEC10, func_00335D70);
            D_01DDE818 = 100;
        }
        break;
    case 5:
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            func_00156350(func_002FF1F0, func_00335D70);
            D_01DDE818 = 100;
        }
        break;
    }
}
