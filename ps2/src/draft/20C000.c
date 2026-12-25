/* 0x20C000-0x20CFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
} QW_20C040;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
    u64 d[2];
    s64 s[2];
} QW_207F10;
typedef struct {
    u16 x;
    u16 y;
} POS_204890;

extern POS_204890 D_0039A870[];
extern QW_207F10 *D_01C0A458;
extern QW_207F10 *D_01C0A480;
extern QW_20C040 *D_01C0A490;
extern s32 *D_01C0A468;
extern s32 *D_01C0A478;
extern s32 D_0039A850[];
extern s32 D_0039A860[];
extern s32 D_009BE688;
extern s32 D_01C0A498;
extern s8 *D_009EB7E8;
extern s8 *D_01C0A460;
extern s8 *D_01C0A470;
extern s8 D_01C0A390[];
extern s8 D_01C0A3F0[];
extern s8 D_01CCF500[];
extern s8 D_01CCF900[];
extern u16 D_009E94B0;
extern u16 D_009E94D0;
extern u16 D_009E9510;
extern u16 D_009E9530;
extern u8 D_009E9490;
extern u8 D_01C0A450[];
extern volatile u8 D_009CB280;

extern void func_00101150(s32, s32);
extern void func_001014C8(void *, s16, s32, s32, s32, s32, s32, s32);
extern void func_001017F0(void *, void *);
extern void func_00102810(s32, void *);
extern void func_0010CEE0(s32);
extern void func_0020BBD0(s32, s32, s32);
extern void func_0020BE50(s32, s32, s32);
extern void func_0020C040(void);
extern void func_0020C0F0(void);
extern void func_0020C110(s8 *);
extern void func_0020C180(s8 *);
extern void func_0020C2E0(s8 *);
extern void func_0020C440(s32, s32);
extern void func_0020C600(s32);
extern void func_0020C760(s32, s32, u16);
extern void func_0020CB50(s32, s32, u16 *);
extern void func_0020CC40(void);
extern void func_0020CD00(void);
extern void func_0020CDE0(u8);

/* 0x20C040 */
void func_0020C040(void) {
    D_01C0A490->q = 0;
    D_01C0A490->w[0] = (D_01C0A498 * 10) + 0x10000000;
    (&D_01C0A490[(D_01C0A498 * 10) + 1])->q = 0;
    (&D_01C0A490[(D_01C0A498 * 10) + 1])->w[0] = 0x70000000;
    func_0010CEE0(0);
    func_00102810(D_009BE688, D_01C0A490);
    while ((*((volatile s32 *)0x1000A000)) & 0x100) {
    }
    func_0020C0F0();
}

/* 0x20C180 */
void func_0020C180(s8 *p) {
    s8 t[0x60];
    s8 *q;
    s32 i, j;
    D_01C0A498 = 0;
    func_0020C110(p);
    q = p + 0x400;
    func_0020C0F0();
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 15; j++) {
            func_00101150(0, 0);
            func_001014C8(t, D_01C0A498 * 8 + 0x3480, 4, 0x13, 0, 0, 0x20, 0x20);
            func_0010CEE0(0);
            func_001017F0(t, q);
            q += 0x400;
            func_00101150(0, 0);
            func_0020BBD0(i * 32, j * 32, D_01C0A498);
            D_01C0A498++;
            if (D_01C0A498 == 32) {
                func_0020C040();
                D_01C0A498 = 0;
            }
        }
    }
    if (D_01C0A498) {
        func_0020C040();
        D_01C0A498 = 0;
    }
}

/* 0x20C2E0 */
void func_0020C2E0(s8 *p) {
    s8 t[0x60];
    s8 *q;
    s32 i, j;
    D_01C0A498 = 0;
    func_0020C110(p);
    q = p + 0x400;
    func_0020C0F0();
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 14; j++) {
            func_00101150(0, 0);
            func_001014C8(t, D_01C0A498 * 8 + 0x3480, 4, 0x13, 0, 0, 0x20, 0x20);
            func_0010CEE0(0);
            func_001017F0(t, q);
            q += 0x400;
            func_00101150(0, 0);
            func_0020BE50(i * 32, j * 32, D_01C0A498);
            D_01C0A498++;
            if (D_01C0A498 == 32) {
                func_0020C040();
                D_01C0A498 = 0;
            }
        }
    }
    if (D_01C0A498) {
        func_0020C040();
        D_01C0A498 = 0;
    }
}

/* 0x20C440 */
void func_0020C440(s32 k, s32 n) {
    s8 *p;
    if (n == 0) {
        return;
    }
    n--;
    p = (s8 *)((u32)D_009EB7E8 + 0x4B400u + n * 0x20400);
    func_001014C8(D_01C0A390, D_0039A860[k], 1, 0, 0, 0, 16, 16);
    func_0010CEE0(0);
    func_001017F0(D_01C0A390, p);
    func_00101150(0, 0);
    func_001014C8(D_01C0A3F0, D_0039A850[k], 4, 0x13, 0, 0, 0x100, 0x200);
    func_0010CEE0(0);
    func_001017F0(D_01C0A3F0, p + 0x400);
    func_00101150(0, 0);
}

/* 0x20C600 */
void func_0020C600(s32 side) {
    s32 i;
    for (i = 0; D_01C0A450[i]; i++) {
        func_0020C440(i, D_01C0A450[i]);
    }
    if (side == 0) {
        i = D_01C0A470 - D_01C0A478;
        *((s128_1A0F90 *)D_01C0A478) = 0;
        i = i / 16;
        *D_01C0A478 = i + 0x0FFFFFFF;
        *((s128_1A0F90 *)((i * 16) + ((s8 *)D_01C0A478))) = 0;
        *((s32 *)(((s8 *)D_01C0A478) + (i * 16))) = 0x70000000;
        func_0010CEE0(0);
        func_00102810(D_009BE688, D_01C0A478);
    } else {
        i = D_01C0A460 - D_01C0A468;
        *((s128_1A0F90 *)D_01C0A468) = 0;
        i = i / 16;
        *D_01C0A468 = i + 0x0FFFFFFF;
        *((s128_1A0F90 *)(((s8 *)D_01C0A468) + (i * 16))) = 0;
        *((s32 *)(((s8 *)D_01C0A468) + (i * 16))) = 0x70000000;
        func_0010CEE0(0);
        func_00102810(D_009BE688, D_01C0A468);
    }
}

/* 0x20C760 */
void func_0020C760(s32 x, s32 y, u16 n) {
    u64 f;
    s32 u;
    s32 v;
    if (n < 272) {
        u = n % 16;
        v = (n / 16) + 4;
    } else if (n < 288) {
        u = n % 16;
        v = 0x1F;
    } else {
        u = n % 16;
        v = 0x15;
    }
    D_01C0A480[0].d[0] = (((u64)0x10000000) << 32) | 4;
    D_01C0A480[0].d[1] = 0xE;
    D_01C0A480[1].d[0] = 0;
    D_01C0A480[1].d[1] = 0x3F;
    D_01C0A480[2].d[0] = (((u64)0x2007D006) << 32) | 0x61313480;
    D_01C0A480[2].d[1] = 6;
    f = (D_009CB280) ? (1) : (0);
    D_01C0A480[3].d[0] = (f << 5) | (f << 6);
    D_01C0A480[3].d[1] = 0x14;
    D_01C0A480[4].d[0] = 5;
    D_01C0A480[4].d[1] = 8;
    D_01C0A480[5].d[0] = (((u64)0x60AB4000) << 32) | 0x8001;
    D_01C0A480[5].d[1] = 0x413413;
    D_01C0A480 += 6;
    D_01C0A480[0].w[0] = ((u * 16) * 16) + 8;
    D_01C0A480[0].w[1] = ((v * 16) * 16) + 8;
    D_01C0A480[0].w[2] = 0;
    D_01C0A480[0].w[3] = 0;
    D_01C0A480 += 1;
    D_01C0A480[0].w[0] = 0x80;
    D_01C0A480[0].w[1] = 0x80;
    D_01C0A480[0].w[2] = 0x80;
    D_01C0A480[0].w[3] = 0x80;
    D_01C0A480 += 1;
    D_01C0A480[0].w[0] = (x * 16) + 0x6C00;
    D_01C0A480[0].w[1] = (D_009CB280) ? (((((((s32)((y * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                                      : ((y * 16) + 0x7100);
    D_01C0A480[0].w[2] = -1;
    D_01C0A480[0].w[3] = 0;
    D_01C0A480 += 1;
    D_01C0A480[0].w[0] = ((u * 16) + 16) * 16;
    D_01C0A480[0].w[1] = ((v * 16) + 16) * 16;
    D_01C0A480[0].w[2] = 0;
    D_01C0A480[0].w[3] = 0;
    D_01C0A480 += 1;
    D_01C0A480[0].w[0] = 0x80;
    D_01C0A480[0].w[1] = 0x80;
    D_01C0A480[0].w[2] = 0x80;
    D_01C0A480[0].w[3] = 0x80;
    D_01C0A480 += 1;
    D_01C0A480[0].w[0] = ((x + 16) * 16) + 0x6C00;
    D_01C0A480[0].w[1] = (D_009CB280)
                             ? (((((((s32)(((y + 16) * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                             : (((y + 16) * 16) + 0x7100);
    D_01C0A480[0].w[2] = -1;
    D_01C0A480[0].w[3] = 0;
    D_01C0A480 += 1;
}

/* 0x20CC40 */
void func_0020CC40(void) {
    func_001014C8(D_01C0A390, 0x3E80, 1, 0, 0, 0, 16, 16);
    func_0010CEE0(0);
    func_001017F0(D_01C0A390, D_01CCF500);
    func_00101150(0, 0);
    func_001014C8(D_01C0A3F0, 0x3480, 4, 0x13, 0, 0, 0x100, 0x200);
    func_0010CEE0(0);
    func_001017F0(D_01C0A3F0, D_01CCF900);
    func_00101150(0, 0);
}

/* 0x20CD00 */
void func_0020CD00(void) {
    func_0020CC40();
    if (D_009E9490 == 0) {
        func_0020CB50(0x50, 0x14, &D_009E9510);
        func_0020CB50(0xE0, 0x14, &D_009E94D0);
        func_0020CB50(0x176, 0x14, &D_009E9530);
        func_0020CB50(0x206, 0x14, &D_009E94B0);
        return;
    }
    func_0020CB50(0x176, 0x14, &D_009E9510);
    func_0020CB50(0x206, 0x14, &D_009E94D0);
    func_0020CB50(0x50, 0x14, &D_009E9530);
    func_0020CB50(0xE0, 0x14, &D_009E94B0);
}

/* 0x20CDE0 */
void func_0020CDE0(u8 sel) {
    u64 f;
    s32 x;
    s32 y;
    s32 u;
    s32 v;
    s32 w;
    s32 h;
    if (!sel) {
        x = D_0039A870[0].x;
        y = D_0039A870[0].y;
        u = 0;
        v = 0;
        w = 0x58;
        h = 0x20;
    } else {
        x = D_0039A870[1].x;
        y = D_0039A870[1].y;
        u = 0;
        v = 0x20;
        w = 0x58;
        h = 0x20;
    }
    D_01C0A458[0].d[0] = (((u64)0x10000000) << 32) | 4;
    D_01C0A458[0].d[1] = 0xE;
    D_01C0A458[1].d[0] = 0;
    D_01C0A458[1].d[1] = 0x3F;
    D_01C0A458[2].d[0] = (((u64)0x2007D00D) << 32) | 0xDD313480;
    D_01C0A458[2].d[1] = 6;
    f = (D_009CB280) ? (1) : (0);
    D_01C0A458[3].d[0] = (f << 5) | (f << 6);
    D_01C0A458[3].d[1] = 0x14;
    D_01C0A458[4].d[0] = 5;
    D_01C0A458[4].d[1] = 8;
    D_01C0A458[5].d[0] = (((u64)0x40AB4000) << 32) | 0x8001;
    D_01C0A458[5].d[1] = 0x5353;
    D_01C0A458[6].w[0] = u * 16;
    D_01C0A458[6].w[1] = v * 16;
    D_01C0A458[6].w[2] = 0;
    D_01C0A458[6].w[3] = 0;
    D_01C0A458[7].w[0] = (x * 16) + 0x6C00;
    D_01C0A458[7].w[1] = (y * 16) + 0x7200;
    D_01C0A458[7].w[2] = -0x57CD;
    D_01C0A458[7].w[3] = 0;
    D_01C0A458[8].w[0] = (u + w) * 16;
    D_01C0A458[8].w[1] = (v + h) * 16;
    D_01C0A458[8].w[2] = 0;
    D_01C0A458[8].w[3] = 0;
    D_01C0A458[9].w[0] = ((x + w) * 16) + 0x6C00;
    D_01C0A458[9].w[1] = ((y + h) * 16) + 0x7200;
    D_01C0A458[9].w[2] = -0x57CD;
    D_01C0A458[9].w[3] = 0;
    D_01C0A458 += 10;
}
