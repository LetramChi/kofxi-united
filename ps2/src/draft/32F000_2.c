/* 0x32F000-0x32FFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 x;
    s32 y;
    s8 q[4];
    u16 w;
    u16 h;
    s8 *pal;
    s16 al;
    s8 q2[2];
    void *t;
    s8 *img;
    s8 q3[0x3A];
    u8 b5A;
    s8 q4[5];
    s32 k60;
    u32 k64;
    f32 sx;
    f32 sy;
    u8 fl;
} O_32F4B0;
typedef struct {
    s8 a;
    s8 b;
    s16 x;
    s16 y;
    s8 p[6];
    s32 c;
    s32 q;
    s32 v;
    s32 to;
    s32 d;
    s8 r[12];
    s32 last;
} W_32FF70;
typedef struct {
    s8 p[16];
    W_32FF70 *w;
} K_32FF70;

extern s32 D_01DA4794;
extern s32 D_01DA4798;
extern s32 D_01DA479C;
extern s32 D_01DA47A0;
extern s32 D_01DDE7E8;
extern s8 D_00404648[];
extern u8 D_009CB281;
extern u8 D_01DDE810;
extern u8 D_01DDE818;

extern K_32FF70 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern void func_00155CA0(void *);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032DC80(void *, u32);
extern void func_0032DEE0(u16, u16, void *, void *);
extern void func_0032E0F0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032E360(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032E5E0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032EA10(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032EE30(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032F250(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032F4B0(O_32F4B0 *);
extern void func_0032F6E0(O_32F4B0 *);
extern void func_0032FA80(O_32F4B0 *);
extern void func_0032FDC0(void *);
extern void func_0032FF70(void (*f)(void), s8, s8, s16, s16, s32);

/* 0x32F4B0 */
void func_0032F4B0(O_32F4B0 *o) {
    s32 w, h, x, y, x1, y1, u0, u1, v0, v1, a;
    x = o->x;
    y = o->y;
#ifdef KOFXI_PORT
    y += 16;    /* the console draws them 16 lines up, as it cuts 16 lines from the bottom of the picture; here it is whole, as the arcade's */
#endif
    w = o->w * 8;
    h = o->h * 8;
    x1 = x + o->sx * w;
    y1 = y + o->sy * h;
    if (o->fl & 2) {
        u0 = w * 16 - 8;
        u1 = 0;
    } else {
        u0 = 8;
        u1 = w * 16;
    }
    if (o->fl & 1) {
        v0 = h * 16 - 8;
        v1 = 0;
    } else {
        v0 = 8;
        v1 = h * 16;
    }
    a = (o->al + 1) >> 1;
    if (o->k60 == 0x2000) {
        if (a >= 0x80) {
            switch (D_009CB281) {
            case 0:
                func_0032E0F0(x, y, x1, y1, u0, v0, u1, v1, 0x80, 0x80, 0x80, a);
                break;
            case 1:
                func_0032E360(x, y, x1, y1, u0, v0, u1, v1, 0x80, 0x80, 0x80, a);
                break;
            case 2:
                func_0032E5E0(x, y, x1, y1, u0, v0, u1, v1, 0x80, 0x80, 0x80, a);
                break;
            case 3:
                func_0032EA10(x, y, x1, y1, u0, v0, u1, v1, 0x80, 0x80, 0x80, a);
                break;
            case 4:
                func_0032EE30(x, y, x1, y1, u0, v0, u1, v1, 0x80, 0x80, 0x80, a);
                break;
            case 5:
                func_0032F250(x, y, x1, y1, u0, v0, u1, v1, 0x80, 0x80, 0x80, a);
                break;
            }
        } else {
            func_0032E0F0(x, y, x1, y1, u0, v0, u1, v1, 0x80, 0x80, 0x80, a);
        }
    } else {
        func_0032F250(x, y, x1, y1, u0, v0, u1, v1, 0x80, 0x80, 0x80, a);
    }
}

/* 0x32FA80 */
void func_0032FA80(O_32F4B0 *o) {
    D_01DA47A0 = 0;
    D_01DA479C = 0;
    D_01DA4798 = 0;
    D_01DA4794 = 0;
    func_0032DC80(o->pal, 0);
    func_0032DEE0(o->w, o->h, o->t, o->img);
    func_0032F6E0(o);
}

/* 0x32FDC0 */
void func_0032FDC0(void *t) {
    if (D_01DDE818 == 0) {
        func_00155CA0(t);
        return;
    }
    D_01DDE7E8 += 8;
    if (D_01DDE7E8 > 0xFF) {
        D_01DDE7E8 = 0xFF;
        func_00155CA0(t);
        D_01DDE810 |= 4;
    }
    func_00302EA0(0, -16, -1, 0x280, 0x1E0, 0, 0, 16, 16, (u8)D_01DDE7E8, 0, 0);
}

/* 0x32FF70 */
void func_0032FF70(void (*f)(void), s8 a, s8 b, s16 x, s16 y, s32 to) {
    W_32FF70 *w = func_00155B50(f, D_00404648, 0, 0x34, 0)->w;
    w->c = a;
    w->d = a;
    w->a = b;
    w->x = x;
    w->y = y;
    w->b = 0;
    w->v = 0x30;
    w->to = to;
    w->last = 0;
}
