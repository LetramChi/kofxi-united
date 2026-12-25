/* 0x1A1000-0x1A1FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u64 FBP : 9;
    u64 r : 55;
} FR_1A0F90;

extern FR_1A0F90 D_009BE6C8;
extern FR_1A0F90 D_009BE6F0;
extern FR_1A0F90 D_009BE700;
extern FR_1A0F90 D_009BE7F0;
extern s32 D_009BDA28;
extern s32 D_009BDA70;
extern s32 D_009BE470;
extern s32 D_009BE490;
extern s32 D_009BE498;
extern s32 D_009BE680;
extern s32 D_009BE688;
extern s8 D_003DF380[];
extern s8 D_003DF3B8[];
extern s8 D_003DF3C8[];
extern s8 D_003DF3D8[];
extern s8 D_003DF3E0[];
extern s8 D_003DF3E8[];
extern s8 D_003DF3F0[];
extern s8 D_009BE690[];
extern u64 D_009BE790;
extern u64 D_009BE880;

extern s32 func_001003D0();
extern s32 func_00101058(void *, s32);
extern s32 func_001010B8(s32);
extern s32 func_001024E0(s32);
extern s32 func_00102508(s32);
extern s32 func_00102BE8();
extern s32 func_00103068();
extern s32 func_001A1AB0(void);
extern s32 func_001A1C70();
extern s32 func_001A2D00(void);
extern s32 printf(s8 *, ...);
extern s32 strcmp(s8 *, s8 *);
extern s32 syTmrGetCount(void);
extern void func_00100230(s32, s32, s32, s32);
extern void func_00100DC0(void *, s32, s32, s32, s32, s32, s32);
extern void func_00101150(s32, s32);
extern void func_0010CEE0(s32);
extern void func_0011CA10(s32 *);
extern void func_00128EE0(s32);
extern void func_0014C2E0(void);
extern void func_001A0F90(void);
extern void func_001A10A0(s16);
extern void func_001A11F0(s16);
extern void func_001A1550(void);
extern void func_001A1600(s32, s8 **);
extern void func_001A1D10(void);
extern void func_001A1D50(void);
extern void func_001A1F40(void);
extern void func_001A21D0(void);
extern void func_001A4B00(void);
extern void func_001A5908(s32);
extern void func_001A77F0(void);
extern void func_001A7B70(void);
extern void func_00203C50(void);
extern void func_0020EBB0(void);
extern void func_00300780(void);
extern void func_00303440(void);
extern void func_0030D500(void);
extern void func_00311A40(void);
extern void func_003122B0(void);
extern void func_0031E590(void);
extern void func_0031E820(void);
extern void func_0031EEB0(void);
extern void func_0031F390(void);
extern void func_0032C790(void);
extern void func_003431F0(void);
extern void func_00343980(void);
extern void gs_set_mode(void);
extern void iop_load_modules(void);
extern void main_loop_tail(s32);
extern void mc_init(void);
extern void progressive_check(void);

/* 0x1A1600 */
void func_001A1600(s32 argc, s8 **argv) {
    s32 t[2];
    s32 i;
    printf(D_003DF3B8);
    func_001A0F90();
    func_0011CA10(t);
    func_00128EE0(t[0] / 256);
    func_001A5908(2);
    *((volatile s32 *)0x10000010) = 0x83;
    *((volatile s32 *)0x10000000) = 0;
    printf(D_003DF3C8);
    for (i = 0; i < argc; i++) {
        printf(D_003DF3D8, i, argv[i]);
    }
    D_009BE470 = 0;
    if (argc > 1) {
        if (strcmp(argv[1], D_003DF3E0) == 0) {
            D_009BE470 = 1;
        }
        if (!strcmp(argv[1], D_003DF3E8)) {
            D_009BE470 = 2;
        }
    }
    func_001A1D10();
    iop_load_modules();
    D_009BE688 = func_001024E0(2);
    func_00100230(0, 1, 2, 0);
    func_00100DC0(D_009BE690, 0, 640, 448, 1, 0x30, 1);
    D_009BE6C8.FBP = 0x8C;
    D_009BE6F0.FBP = 0x8C;
    D_009BE700.FBP = 0x118;
    D_009BE7F0.FBP = 0x118;
    D_009BE880 = (D_009BE790 = ((((0 << 8) | 0) | (0 << 16)) | (((u64)0x80) << 24)) | (((u64)0x3F800000) << 32));
    func_001A4B00();
    func_001A77F0();
    func_001A1F40();
    D_009BE680 = 0;
    func_001A1550();
    func_0014C2E0();
    while (func_001010B8(0) == 0)
        ;
    if (D_009BE470) {
        if (strcmp(argv[2], D_003DF3F0) == 0) {
            gs_set_mode();
        }
    } else {
        while (func_001A2D00()) {
            func_001010B8(0);
            func_0010CEE0(0);
            func_00101150(0, 0);
        }
    }
    func_001A7B70();
    progressive_check();
    D_009BDA28 = syTmrGetCount();
    D_009BE680 = 0;
    func_003431F0();
    func_00203C50();
    mc_init();
    func_00311A40();
    func_0032C790();
    while (func_001010B8(0) == 0)
        ;
    for (;; *((volatile s32 *)0x10000000)) {
        do {
            func_001A21D0();
            func_00343980();
        } while (func_001A1AB0());
        D_009BDA70++;
        D_009BDA28 = syTmrGetCount();
        func_0031F390();
        while (D_009BE498) {
            func_001010B8(0);
            func_001A21D0();
            D_009BE498--;
        }
        func_001010B8(0);
        func_001A1D50();
        func_0010CEE0(0);
        func_0010CEE0(0);
        func_00101150(0, 0);
        if (func_00101058(D_009BE690, D_009BE680)) {
            printf(D_003DF380);
        }
        func_00101150(0, 0);
        func_0031E820();
        func_001A11F0(D_009BE680 & 1);
        func_0030D500();
        func_001A10A0(D_009BE680 & 1);
        func_0031E590();
        func_0031EEB0();
        func_0020EBB0();
        func_00303440();
        func_00300780();
        func_003122B0();
        main_loop_tail(D_009BE680 & 1);
        D_009BE680++;
        D_009BE490 ^= 1;
    }
}

/* 0x1A1D10 */
void func_001A1D10(void) {
    func_00103068();
    func_00102BE8();
    func_001003D0();
    func_00102508(1);
    func_001A1C70();
}
