/* 0x301000-0x301FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
    u64 d[2];
    s64 s[2];
} QW_207F10;

extern QW_207F10 *D_01C0A458;
extern s32 *D_01C0A490;
extern s32 D_009EB7D8;
extern s32 D_01CB0C30;
extern s8 *D_01CB0C80;
extern s8 *D_01CB0C88;
extern s8 *D_01CB0C90;
extern s8 *D_01CB0C98;
extern s8 *D_01CB0CA0;
extern s8 *D_01CB0CB0[];
extern s8 *D_01CB0CD0;
extern s8 *D_01CB0CD8;
extern s8 *D_01CB0CE0[];
extern s8 *D_01CC2480;
extern s8 D_00E2D880[];
extern s8 D_01CB0C70[];
extern s8 D_01CC1D00[];
extern s8 D_01CC1D60[];
extern s8 D_01CC1DC0[];
extern s8 D_01CC1E20[];
extern s8 D_01CC1E80[][0x60];
extern s8 D_01CC2180[][0x60];
extern s8 D_01CC24A0[];
extern s8 D_01CCF500[];
extern u32 D_009BE688;
extern u32 D_01CB0C58;

extern s32 func_00301110(s32);
extern s32 func_003015B0(u8 *, u8 *, s32);
extern void func_001014C8(void *, s16, s32, s32, s32, s32, s32, s32);
extern void func_00102810(s32, void *);
extern void func_0010CEE0(s32);
extern void func_0020C0F0(void);
extern void func_00301130(s32, s32, s32);
extern void func_003012F0(void);
extern void func_00301600(u8);
extern void func_00301890(void);
extern void func_00301AC0(void);
extern void func_00301FD0(void);
extern void func_00302020(void);

/* 0x301110 */
s32 func_00301110(s32 arg0) {
    return D_009EB7D8 + *(s32 *)(D_009EB7D8 + ((arg0 & 0xFFFF) * 4));
}

/* 0x301130 */
void func_00301130(s32 x, s32 y, s32 n) {
    D_01C0A458[0].d[0] = (((u64)0x10000000) << 32) | 4;
    D_01C0A458[0].d[1] = 0xE;
    D_01C0A458[1].d[0] = 0;
    D_01C0A458[1].d[1] = 0x3F;
    D_01C0A458[2].d[0] = ((u32)((n * 8) + 0x3480)) | ((((u64)0x2007D00D) << 32) | 0x55310000);
    D_01C0A458[2].d[1] = 6;
    D_01C0A458[3].d[0] = 0;
    D_01C0A458[3].d[1] = 0x14;
    D_01C0A458[4].d[0] = 5;
    D_01C0A458[4].d[1] = 8;
    D_01C0A458[5].d[0] = (((u64)0x40AB4000) << 32) | 0x8001;
    D_01C0A458[5].d[1] = 0x5353;
    D_01C0A458[6].w[0] = 0;
    D_01C0A458[6].w[1] = 0;
    D_01C0A458[6].w[2] = 0;
    D_01C0A458[6].w[3] = 0;
    D_01C0A458[7].w[0] = (x * 16) + 0x6C00;
    D_01C0A458[7].w[1] = (y * 16) + 0x7200;
    D_01C0A458[7].w[2] = -0x57CD;
    D_01C0A458[7].w[3] = 0;
    D_01C0A458[8].w[0] = 0x200;
    D_01C0A458[8].w[1] = 0x200;
    D_01C0A458[8].w[2] = 0;
    D_01C0A458[8].w[3] = 0;
    D_01C0A458[9].w[0] = ((x + 32) * 16) + 0x6C00;
    D_01C0A458[9].w[1] = ((y + 32) * 16) + 0x7200;
    D_01C0A458[9].w[2] = -0x57CD;
    D_01C0A458[9].w[3] = 0;
    D_01C0A458 += 10;
}

/* 0x3012F0 */
void func_003012F0(void) {
    *((s128_1A0F90 *)D_01C0A490) = 0;
    D_01C0A490[0] = (D_01CB0C30 * 10) + 0x10000000;
    *((s128_1A0F90 *)(&4 [(s32 *)(((u8 *)(((s32)D_01CB0C30) * 160)) + ((s32)D_01C0A490))])) = 0;
    4 [(s32 *)((D_01CB0C30 * 160) + ((s32)D_01C0A490))] = 0x70000000;
    func_0010CEE0(0);
    func_00102810(D_009BE688, D_01C0A490);
    while ((*((volatile s32 *)0x1000A000)) & 0x100) {
    }

    func_0020C0F0();
}

/* 0x3015B0 */
s32 func_003015B0(u8 *a, u8 *b, s32 n) {
    while (n--) {
        if (*a++ != *b++) {
            return 1;
        }
    }
    return 0;
}

/* 0x301600 */
void func_00301600(u8 n) {
    s8 *p;
    u32 i;
    i = 0;
    func_001014C8(D_01CC2180[0], 0x3480, 4, 0x13, 0, 0, 0x100, 0x200);
    func_001014C8(D_01CC1E80[0], 0x3E80, 1, 0, 0, 0, 16, 16);
    p = (s8 *)(s32)D_00E2D880;
    D_01CB0CE0[0] = p;
    D_01CB0CB0[0] = p + 0x400;
    D_01CB0C58 = n;
    p = D_01CB0C80;
    for (i = 1; i < D_01CB0C58; i++) {
        func_001014C8(D_01CC2180[i], i * 512 + 0x3480, 4, 0x13, 0, 0, 0x100, 0x200);
        func_001014C8(D_01CC1E80[i], i * 4 + 0x3E80, 1, 0, 0, 0, 16, 16);
        D_01CB0CE0[i] = p;
        D_01CB0CB0[i] = p + 0x400;
        p += 0x20400;
    }
    func_001014C8(D_01CC1E20, 0x3480, 10, 0x13, 0, 0, 0x280, 0x1E0);
    func_001014C8(D_01CC1DC0, 0x3E80, 1, 0, 0, 0, 16, 16);
    D_01CB0CD8 = D_01CB0C90;
    D_01CB0CA0 = D_01CB0CD8 + 0x400;
    func_001014C8(D_01CC1D60, 0x3480, 10, 0x13, 0, 0, 0x280, 0x1E0);
    func_001014C8(D_01CC1D00, 0x3E80, 1, 0, 0, 0, 16, 16);
    D_01CB0CD0 = D_01CB0C88;
    D_01CB0C98 = D_01CB0CD0 + 0x400;
    func_00301AC0();
    func_00302020();
}

/* 0x301890 */
void func_00301890(void) {
    u32 i;
    s8 *p;
    D_01CB0C58 = 2;
    p = D_01CCF500;
    D_01CB0C80 = p;
    for (i = 0; i < D_01CB0C58; i++) {
        func_001014C8(D_01CC2180[i], i * 512 + 0x3480, 4, 0x13, 0, 0, 0x100, 0x200);
        func_001014C8(D_01CC1E80[i], i * 4 + 0x3E80, 1, 0, 0, 0, 16, 16);
        D_01CB0CE0[i] = p;
        D_01CB0CB0[i] = p + 0x400;
        p += 0x20400;
    }
    func_00301AC0();
    func_00302020();
}

/* 0x301AC0 */
void func_00301AC0(void) {
    D_01CC2480 = D_01CC24A0;
}

/* 0x301FD0 */
void func_00301FD0(void) {
    s32 var_a2;
    s8 *var_a1;

    var_a2 = 0;
    var_a1 = D_01CB0C70;
    do {
        FIELD(var_a1, u8, 0) = 0xFF;
        var_a2 += 6;
        FIELD(var_a1, u8, 1) = 0xFF;
        FIELD(var_a1, u8, 2) = 0xFF;
        FIELD(var_a1, u8, 3) = 0xFF;
        FIELD(var_a1, u8, 4) = 0xFF;
        FIELD(var_a1, u8, 5) = 0xFF;
        var_a1 += 6;
    } while (var_a2 < 7);
    *(u8 *)(D_01CB0C70 + var_a2) = 0xFF;
}
