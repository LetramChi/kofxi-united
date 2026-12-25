/* 0x348000-0x348FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 n;
    s8 name[0x20];
    s8 pad[8];
} B_348250;
typedef struct {
    s8 a[0x20];
    s8 b[0x40];
} R_348250;
typedef struct {
    s8 name[0x20];
    s8 what[16];
} B_3485E0;
typedef struct {
    s32 a;
    s32 b;
    s8 c[8];
} B_348740;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} N_312490;
typedef struct {
    s32 on;
    s32 b;
    s8 name[32];
} R_348830;

extern R_348250 *D_003D4060;
extern R_348830 *D_003D4068;
extern s16 D_01DFBE90;
extern s32 D_009BD9C0;
extern s32 D_01DDEAB8;
extern s32 D_01DE4378;
extern s32 D_01DEDD80;
extern s32 D_01DEDD88;
extern s32 D_01DEDD90;
extern s32 D_01DEDDC0;
extern s8 D_003D5930[];
extern s8 D_003D5BF0[];
extern s8 D_003D5F60[];
extern s8 D_003D61F0[];
extern s8 D_003D6290[];
extern s8 D_003D6330[];
extern s8 D_003D6380[];
extern s8 D_003D63B0[];
extern s8 D_003D63E0[];
extern s8 D_003D6420[];
extern s8 D_003D6440[];
extern s8 D_004050C0[];
extern s8 D_00405200[];
extern s8 D_009E9510[];
extern s8 D_009E9550[];
extern s8 D_01DEDDA0[];
extern s8 game_mode;
extern u8 D_009E94A0;
extern u8 D_01DFBEA8;
extern u8 D_01DFBEA9;
extern u8 D_01DFBEAA;
extern u8 D_01DFBEAB;

extern s32 func_0014E3F0(s32, s32);
extern s32 func_001A4610(s32);
extern s32 func_001A4910();
extern s32 func_002099E0(s8 *, s32);
extern s32 func_0020A460();
extern s32 func_0020E310(s8 *, s8 *);
extern s32 func_0020E4C0(u8, s8 *, s8 *);
extern s32 func_0020E790(s8 *, s8 *, s32);
extern s32 func_0020E800(u8, s8 *, s8 *, s32);
extern s32 func_0020E910(s32, s8 *, s8 *);
extern s32 func_00343460(s8 *);
extern s8 *strcpy(s8 *, s8 *);
extern u16 func_001A3420(u8, s32, s32);
extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void func_00156350(s32, s32);
extern void func_0020D6C0(s8 *, s8 *);
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_003433F0();
extern void func_00346490();
extern void func_00347010();
extern void func_00347260(void (*)(void));
extern void func_003474F0();
extern void func_00347DD0(void);
extern void func_00348020(void);
extern void func_00348250(void);
extern void func_003485E0(void);
extern void func_00348650(void);
extern void func_00348680(void);
extern void func_003486D0(void);
extern void func_00348740(void);
extern void func_003487C0(void);
extern void func_00348830(void);
extern void func_00348AF0(void);
extern void func_00348BB0(void);
extern void func_00348D40(void);
extern void func_00348D80(void);
extern void func_00348DF0();
extern void func_0034B300(void);
extern void task_set_next(s8 *);

/* 0x348020 */
void func_00348020(void) {
    s32 temp_s0;

    temp_s0 = func_001A3420(3U, 0, 0) & 0xFFFF;
    if (temp_s0 & 0xA0) {
        func_0014E3F0(0x125, 0);
        D_01DE4378 = !D_01DE4378;
    }
    if (temp_s0 & 0x2000) {
        if (D_01DE4378 == 0) {
            func_0014E3F0(0x126, 0);
            func_00156350((s32)func_00347010, (s32)func_00346490);
        } else {
            func_0014E3F0(0x13E, 0);
            task_set_next((s8 *)func_003474F0);
        }
    }
}

/* 0x348250 */
void func_00348250(void) {
    B_348250 b;
    D_009E94A0 = 0;
    memset(&b, 0, 0x24);
    memcpy(D_01DEDDA0, D_003D4060[D_01DE4378].a, 0x20);
    memcpy(D_009E9550, D_003D4060[D_01DE4378].b, 0x20);
    func_0020D6C0(D_009E9510, D_009E9550);
    b.n = D_01DE4378 + 1;
    strcpy(b.name, D_009E9550);
    func_0020FE58(D_01DDEAB8, 0x4220, &b, 0x24);
    func_00347260(func_00347DD0);
}

/* 0x3485E0 */
void func_003485E0(void) {
    B_3485E0 b;
    memset(&b, 0, 0x28);
    memcpy(b.name, D_01DEDDA0, 0x20);
    strcpy(b.what, D_00405200);
    func_0020FE58(D_01DDEAB8, 0x3010, &b, 0x28);
    func_00347260(func_00348650);
}

/* 0x348650 */
void func_00348650(void) {
    D_01DEDD88 = D_01DEDDC0;
    D_01DEDD90 = 0;
    task_set_next((s8 *)func_00348680);
}

/* 0x348680 */
void func_00348680(void) {
    s8 b[0x20];
    memcpy(b, D_01DEDDA0, 0x20);
    func_0020FE58(D_01DDEAB8, 0x3520, b, 0x20);
    func_00347260(func_003486D0);
}

/* 0x348740 */
void func_00348740(void) {
    B_348740 b;
    memset(&b, 0, 16);
    b.a = D_01DEDD88;
    b.b = 0;
    strcpy(b.c, D_004050C0);
    D_01DEDD80 = D_01DEDD88;
    func_0020FE58(D_01DDEAB8, 0x3130, &b, 16);
    func_00347260(func_003487C0);
}

/* 0x3487C0 */
void func_003487C0(void) {
    N_312490 b;
    memset(&b, 0, 16);
    b.c = 0;
    b.a = D_01DEDD80;
    b.b = 2;
    b.d = 6;
    func_0020FE58(D_01DDEAB8, 0x3120, &b, 16);
    func_00347260(func_00348830);
}

/* 0x348AF0 */
void func_00348AF0(void) {
    B_348740 b;
    memset(&b, 0, 16);
    b.a = D_003D4068[D_01DEDD90].b;
    b.b = D_01DEDD80;
    strcpy(b.c, D_004050C0);
    D_01DEDD80 = D_003D4068[D_01DEDD90].b;
    func_0020FE58(D_01DDEAB8, 0x3130, &b, 16);
    func_00347260(func_0034B300);
}

/* 0x348BB0 */
void func_00348BB0(void) {
    func_0020A460();
    if ((u32)(D_01DFBEA9 - 1) < 2U) {
        func_0020E910(D_01DE4378, D_003D5930, D_003D61F0);
        func_0020E310(D_003D5930, D_003D5BF0);
        func_0020E4C0(D_01DFBEA8, D_003D5930, D_003D6330);
        func_0020E4C0(D_01DFBEA9, D_003D5930, D_003D6380);
        func_0020E4C0(D_01DFBEAA, D_003D5930, D_003D63B0);
        func_0020E4C0(D_01DFBEAB, D_003D5930, D_003D63E0);
    } else {
        func_0020E910(D_01DE4378, D_003D5930, D_003D6290);
        func_0020E310(D_003D5930, D_003D5F60);
        func_0020E4C0(D_01DFBEA8, D_003D5930, D_003D6330);
        func_0020E4C0(D_01DFBEA9, D_003D5930, D_003D6380);
    }
    if (D_01DE4378 == 1) {
        func_0020E790(D_003D5930, D_003D6420, 0x5A);
        func_0020E800(D_01DFBEA8, D_003D5930, D_003D6440, 0x5A);
    }
}

/* 0x348D40 */
void func_00348D40(void) {
    func_002099E0((s8 *)func_00348BB0, 1);
    D_01DFBE90 = 0;
    D_01DE4378 = 0;
    func_00343460((s8 *)func_00348DF0);
}

/* 0x348D80 */
void func_00348D80(void) {
    func_001A4610(0);
    func_001A4910();
    D_009BD9C0 = 0;
    game_mode = 0xC;
    func_002099E0((s8 *)func_003433F0, 0);
    func_002099E0((s8 *)func_00348BB0, 1);
    D_01DFBE90 = 0;
    func_00343460((s8 *)func_00348DF0);
}
