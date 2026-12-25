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

extern QW_207F10 *D_01DDEA38;
extern VW_3414A0 D_01DDEA60;
extern Z_3417F0 *volatile D_01DDEA58;
extern s16 D_009BEA22;
extern s16 D_009BEA2C;
extern s16 D_009BEA2E;
extern s16 pads[];
extern s32 D_01DDE7E8;
extern s32 D_01DDE900;
extern s32 D_01DDEA90;
extern s32 D_01DDEAA0;
extern s32 D_01DDEAA4;
extern s32 D_01DDEAA8;
extern s32 D_01DDEAAC;
extern s8 D_00404F08[];
extern u32 D_003D3EE8[];
extern u32 D_003D3EF8[];
extern u8 D_01DDE818;
extern u8 D_01DDE820;

extern K_331CA0 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern s32 func_003416C0(s32);
extern void func_0014E3F0(s32, s32);
extern void func_00331180(void);
extern void func_0033EA40(void);
extern void func_003410B0(void);
extern void func_003411B0(s32, s32, s32);
extern void func_003414A0(u32, u32);
extern void func_00341720(s32);
extern void func_003417F0(s32);
extern void func_00341CC0(void);
extern void func_00342680(void);
extern void task_set(void (*)(void));

/* 0x3411B0 */
void func_003411B0(s32 x, s32 y, s32 n) {
    D_01DDEA38[0].d[0] = (((u64)0x10000000) << 32) | 4;
    D_01DDEA38[0].d[1] = 0xE;
    D_01DDEA38[1].d[0] = 0;
    D_01DDEA38[1].d[1] = 0x3F;
    D_01DDEA38[2].d[0] = (((((D_01DDE900 * 512) + 0x3480) | (((u64)4) << 14)) | (0 << 20)) | (7 << 26)) |
                         ((((u64)7) << 30) | (((u64)0x2000000D) << 32));
    D_01DDEA38[2].d[1] = 6;
    D_01DDEA38[3].d[0] = 0x60;
    D_01DDEA38[3].d[1] = 0x14;
    D_01DDEA38[4].d[0] = 5;
    D_01DDEA38[4].d[1] = 8;
    D_01DDEA38[5].d[0] = (((u64)0x60AB4000) << 32) | 0x8001;
    D_01DDEA38[5].d[1] = 0x413413;
    D_01DDEA38 += 6;
    D_01DDEA38->w[0] = 0;
    D_01DDEA38->w[1] = 0;
    D_01DDEA38->w[2] = 0;
    D_01DDEA38->w[3] = 0;
    D_01DDEA38++;
    D_01DDEA38->w[0] = 0xFF;
    D_01DDEA38->w[1] = 0x80;
    D_01DDEA38->w[2] = 0x80;
    D_01DDEA38->w[3] = 0x80;
    D_01DDEA38++;
    D_01DDEA38->w[0] = x * 16;
    D_01DDEA38->w[1] = y * 16;
    D_01DDEA38->w[2] = 0x100;
    D_01DDEA38->w[3] = 0;
    D_01DDEA38++;
    D_01DDEA38->w[0] = 0x800;
    D_01DDEA38->w[1] = 0x800;
    D_01DDEA38->w[2] = 0;
    D_01DDEA38->w[3] = 0;
    D_01DDEA38++;
    D_01DDEA38->w[0] = 0xFF;
    D_01DDEA38->w[1] = 0x80;
    D_01DDEA38->w[2] = 0x80;
    D_01DDEA38->w[3] = 0x80;
    D_01DDEA38++;
    D_01DDEA38->w[0] = (x + n) * 16;
    D_01DDEA38->w[1] = (y + n) * 16;
    D_01DDEA38->w[2] = 0x100;
    D_01DDEA38->w[3] = 0;
    D_01DDEA38++;
}

/* 0x3414A0 */
void func_003414A0(u32 a, u32 b) {
    s32 n, w, h;
    n = 128.0f * D_01DDEA60.z;
    w = (s32)(2048.0f - (f32)(D_01DDEA60.w / 2) * D_01DDEA60.z);
    h = (s32)(2048.0f - (f32)(D_01DDEA60.h / 2) * D_01DDEA60.z);
    {
        s32 x = w, y = h;
        x += D_01DDEA60.x + (u32)(a * n);
        y += D_01DDEA60.y + (u32)(b * n);
        if (x + n < 0x400) {
            n = 0;
        }
        func_003411B0(x, y, n);
    }
}

/* 0x3417F0 */
void func_003417F0(s32 arg0) {
    func_00341720(arg0);
    {
        Z_3417F0 *p = D_01DDEA58;
        D_01DDEA90 = arg0;
        D_01DDEAA0 = p->a[0];
        D_01DDEAA4 = p->a[1];
        D_01DDEAA8 = p->a[2];
        D_01DDEAAC = p->a[3];
    }
    func_003410B0();
}

/* 0x341CC0 */
void func_00341CC0(void) {
    s32 a = (s16)(pads[0] | D_009BEA2C);
    s32 b = (s16)(D_009BEA22 | D_009BEA2E);
    s16 c;
    W_331CA0 *w;
    s32 n, d, n0;
    if (a & 0x80) {
        D_01DDEA60.x += 2.0f;
        if (a & 0x800) {
            D_01DDEA60.x += 4.0f;
        }
    }
    if (a & 0x20) {
        D_01DDEA60.x -= 2.0f;
        if (a & 0x800) {
            D_01DDEA60.x -= 4.0f;
        }
    }
    if (a & 0x40) {
        D_01DDEA60.y -= 2.0f;
        if (a & 0x800) {
            D_01DDEA60.y -= 4.0f;
        }
    }
    if (a & 0x10) {
        D_01DDEA60.y += 2.0f;
        if (a & 0x800) {
            D_01DDEA60.y += 4.0f;
        }
    }
    if (a & 0x8000) {
        D_01DDEA60.z -= 0.05f;
        if (D_01DDEA60.z < 0.25f) {
            D_01DDEA60.z = 0.25f;
        }
    }
    if (D_01DDE818 > 2) {
        if (a & 0x1000) {
            D_01DDEA60.z += 0.05f;
            if (!(D_01DDEA60.z <= 2.0f)) {
                D_01DDEA60.z = 2.0f;
            }
        }
        if (!(D_01DDEA60.x < 320.0f + D_01DDEA60.w / 2.0f * D_01DDEA60.z)) {
            D_01DDEA60.x = 320.0f + D_01DDEA60.w / 2.0f * D_01DDEA60.z;
        }
        if (D_01DDEA60.x < -(320.0f + D_01DDEA60.w / 2.0f * D_01DDEA60.z)) {
            D_01DDEA60.x = -(320.0f + D_01DDEA60.w / 2.0f * D_01DDEA60.z);
        }
        if (D_01DDEA60.y < -(224.0f + D_01DDEA60.h / 2.0f * D_01DDEA60.z)) {
            D_01DDEA60.y = -(224.0f + D_01DDEA60.h / 2.0f * D_01DDEA60.z);
        }
        if (D_01DDEA60.y > 224.0f + D_01DDEA60.h / 2.0f * D_01DDEA60.z) {
            D_01DDEA60.y = 224.0f + D_01DDEA60.h / 2.0f * D_01DDEA60.z;
        }
        c = b;
        if (c & 0x2000) {
            func_0014E3F0(0x126, 0);
            func_003410B0();
        }
        if (c & 0x4000) {
            func_0014E3F0(0x13E, 0);
            D_01DDEA60.A70 = 3;
            D_009BEA22 = 0;
            D_009BEA2E = 0;
            if (D_01DDEA60.A78 == 2) {
                func_00342680();
            } else {
                task_set(func_0033EA40);
                D_01DDE818 = 0;
                D_01DDE7E8 = 0xFF;
                D_01DDEA60.A60 = 1;
                D_01DDE820 = D_01DDEA60.A78 + 15;
                w = func_00155B50(func_00331180, D_00404F08, 0, 0x34, 0)->w;
                w->v8 = D_01DDEA60.A78;
                w->v10 = 0x5A;
                w->vC = 1;
                w->v10 = 0;
                w->v14 = 0;
            }
        } else if (c & 0x300) {
            if (D_01DDEA60.A78 == 2) {
                n0 = D_01DDEA60.A68 + D_01DDEA60.A64 * D_003D3EE8[D_01DDEA60.A78];
                n = n0;
                if (c & 0x200) {
                    d = 1;
                } else if (c & 0x100) {
                    d = -1;
                }
                do {
                    n += d;
                    if (n < 16) {
                        n = D_003D3EF8[D_01DDEA60.A78] - 1;
                    } else if (n >= D_003D3EF8[D_01DDEA60.A78]) {
                        n = 16;
                    }
                } while (!func_003416C0(n));
                if (n0 != n) {
                    D_01DDEA60.A64 = n / D_003D3EE8[D_01DDEA60.A78];
                    D_01DDEA60.A68 = n % D_003D3EE8[D_01DDEA60.A78];
                    D_01DDE818 = 0;
                }
            } else {
                n0 = D_01DDEA60.A68 + D_01DDEA60.A64 * D_003D3EE8[D_01DDEA60.A78];
                n = n0;
                do {
                    if (c & 0x200) {
                        n++;
                    } else if (c & 0x100) {
                        n--;
                    }
                    if (n < 0) {
                        n = D_003D3EF8[D_01DDEA60.A78] - 1;
                    } else if (n >= D_003D3EF8[D_01DDEA60.A78]) {
                        n = 0;
                    }
                } while (!func_003416C0(n));
                if (n0 != n) {
                    D_01DDEA60.A64 = n / D_003D3EE8[D_01DDEA60.A78];
                    D_01DDEA60.A68 = n % D_003D3EE8[D_01DDEA60.A78];
                    D_01DDE818 = 0;
                }
            }
        } else if (c & 8) {
            D_01DDEA60.A74 = !D_01DDEA60.A74;
        }
    }
}
