/* 0x302000-0x302FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef struct {
    s32 x[4];
    s32 y[4];
    s32 w;
    s32 h;
    s32 u;
    s32 v;
    s32 uw;
    s32 vh;
    s32 z;
    u8 a;
    u8 b;
    u8 c;
    u8 d;
    s32 e;
} Q_303260_302280;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
} R_302AE0;
typedef struct {
    int x[4];
    int y[4];
    int w;
    int h;
    int a;
    int b;
    int c;
    int d;
    int z;
    unsigned char r;
    unsigned char g;
    unsigned char m;
    char k;
    int e;
} Q_302F50;

extern Q_302F50 D_01CB0D00[];
extern int D_01CB0C68;
extern s128_1A0F90 D_01CC2490;
extern s128_1A0F90 D_01CC25C0;
extern s32 D_009BE688;
extern s8 *D_01CB0CA0;
extern s8 *D_01CB0CB0[];
extern s8 *D_01CB0CD8;
extern s8 *D_01CB0CE0[];
extern s8 D_01CC1DC0[];
extern s8 D_01CC1E20[];
extern s8 D_01CC1E80[][0x60];
extern s8 D_01CC2180[][0x60];
extern s8 D_01DDE910[];
extern s8 D_01DDE970[];

extern float func_003128D0(int);
extern float func_00312900(int);
extern void func_00101150(s32, s32);
extern void func_001017F0(void *, void *);
extern void func_00102810(s32, s32);
extern void func_0010CEE0(s32);
extern void func_003021D0(void);
extern void func_00302280(Q_303260_302280 *);
extern void func_00302330(s32);
extern void func_00302B40(R_302AE0 *, s32, s32, s32, s32, s32, s32);
extern void func_00302C50(R_302AE0 *, s32, s32, s32);
extern void func_00302CB0(R_302AE0 *, s32, s32, s32, s32);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00302F50(int, int, int, unsigned int, unsigned int, int, int, int, int, unsigned char, int,
                          unsigned char, int);

static int double_seen_302F50(double x) {
    return x < 0;
}

/* 0x3021D0 */
void func_003021D0(void) {
    func_0010CEE0(0);
    func_001017F0(D_01CC1E20, D_01CB0CA0);
    func_00101150(0, 0);
    func_001017F0(D_01CC1DC0, D_01CB0CD8);
    func_00101150(0, 0);
    D_01CC2490 = 0;
    *((s32 *)(&D_01CC2490)) = 0x10000012;
    D_01CC25C0 = 0;
    *((s32 *)(&D_01CC25C0)) = 0x70000000;
    func_0010CEE0(0);
    func_00102810(D_009BE688, (s32)(&D_01CC2490));
}

/* 0x302280 */
void func_00302280(Q_303260_302280 *arg0) {
    s32 temp_a1;
    func_0010CEE0(0);
    func_001017F0(D_01DDE910, (void *)arg0->e);
    func_00101150(0, 0);
    temp_a1 = arg0->e + 0x400;
    arg0->e += 0x400;
    func_001017F0(D_01DDE970, (void *)temp_a1);
    func_00101150(0, 0);
    D_01CC2490 = 0;
    *((s32 *)(&D_01CC2490)) = 0x10000012;
    D_01CC25C0 = 0;
    *((s32 *)(&D_01CC25C0)) = 0x70000000;
    func_0010CEE0(0);
    func_00102810(D_009BE688, (s32)(&D_01CC2490));
}

/* 0x302330 */
void func_00302330(s32 arg0) {
    func_0010CEE0(0);
    func_001017F0(D_01CC2180[arg0], D_01CB0CB0[arg0]);
    func_00101150(0, 0);
    func_001017F0(D_01CC1E80[arg0], D_01CB0CE0[arg0]);
    func_00101150(0, 0);
    D_01CC2490 = 0;
    *((s32 *)(&D_01CC2490)) = 0x10000012;
    D_01CC25C0 = 0;
    *((s32 *)(&D_01CC25C0)) = 0x70000000;
    func_0010CEE0(0);
    func_00102810(D_009BE688, (s32)(&D_01CC2490));
}

/* 0x302B40 */
void func_00302B40(R_302AE0 *r, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    func_00302EA0(b, c - 16, d, e, f, r->x, r->y, r->w, r->h, g, 0, r->z);
}

/* 0x302C50 */
void func_00302C50(R_302AE0 *r, s32 b, s32 c, s32 d) {
    func_00302EA0(b, c - 16, d, r->w, r->h, r->x, r->y, r->w, r->h, 255, 0, r->z);
}

/* 0x302CB0 */
void func_00302CB0(R_302AE0 *r, s32 b, s32 c, s32 d, s32 e) {
    func_00302EA0(b, c - 16, d, r->w, r->h, r->x, r->y, r->w, r->h, e, 0, r->z);
}

/* 0x302F50 */
void func_00302F50(int x, int y, int z, unsigned int w, unsigned int h, int a, int b, int c, int d, unsigned char m,
                   int e, unsigned char r, int ang) {
    Q_302F50 *q = D_01CB0D00 + D_01CB0C68;
    int i;
    int cx;
    unsigned int cy;
    float s;
    float n;
    cx = x;
    cy = y;
    q->x[1] = cx;
    q->x[0] = q->x[1];
    q->x[2] = (q->x[3] = x + w);
    q->y[0] = (q->y[2] = cy);
    q->y[1] = (q->y[3] = y + h);
    cx = x + (w / 2);
    cy = y + (h / 2);
    s = func_003128D0(ang);
    n = func_00312900(ang);
    for (i = 0; i < 4; i++) {
        int px;
        int py;
        q->x[i] -= cx;
        q->y[i] -= cy;
        px = q->x[i];
        py = q->y[i];
        q->x[i] = ((px * n) - (py * s)) + 0.5;
        q->y[i] = ((px * s) + (py * n)) + 0.5;
        q->x[i] += (unsigned int)cx;
        q->y[i] += cy;
    }
    q->w = w;
    q->h = h;
    q->a = a;
    q->b = b;
    q->c = c;
    q->d = d;
    D_01CB0C68++;
    q->z = z;
    q->r = (q->g = r);
    q->e = e;
    q->m = m;
}
