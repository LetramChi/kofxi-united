/* 0x203000-0x203FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 *D_01C09BF8;
extern s8 D_003EF788[];
extern s8 D_009BF240;

extern s32 syMalloc(u32);
extern s64 func_001A3DB0(s32, s32);
extern s8 *memcpy(s8 *, s8 *, s32);
extern void func_0015ED70(s8 *);
extern void func_00203C50(void);
extern void func_00203CB0(void);
extern void func_00203D20(void);
extern void func_00203DA0(void);
extern void func_00203E40(s16);
extern void func_00204120(void);
extern void syFree(s32);

/* 0x203C50 */
void func_00203C50(void) {
    s32 temp_v0;

    temp_v0 = syMalloc(0xC800U);
    func_001A3DB0((s32)D_003EF788, temp_v0);
    memcpy(&D_009BF240, (s8 *)temp_v0, 0xC000);
    syFree(temp_v0);
}

/* 0x203CB0 */
void func_00203CB0(void) {
    FIELD(D_01C09BF8, s16, 0x824) = 0;
    FIELD(D_01C09BF8, s16, 0x826) = 0;
    FIELD(D_01C09BF8, s8, 0x854) = 1;
    FIELD(D_01C09BF8, s8, 0x855) = 1;
    FIELD(D_01C09BF8, s32, 0x864) = 0;
    FIELD(D_01C09BF8, s32, 0x868) = 0;
    FIELD(D_01C09BF8, s16, 0x860) = 0;
    FIELD(D_01C09BF8, s16, 0x862) = 0;
}

/* 0x203D20 */
void func_00203D20(void) {
    FIELD(D_01C09BF8, u8, 0xADD) = 0xFF;
    FIELD(D_01C09BF8, u8, 0xB05) = 0xFF;
    FIELD(D_01C09BF8, u8, 0xB2D) = 0xFF;
    FIELD(D_01C09BF8, u8, 0xADC) = 0xFF;
    FIELD(D_01C09BF8, u8, 0xB04) = 0xFF;
    FIELD(D_01C09BF8, u8, 0xB2C) = 0xFF;
    FIELD(D_01C09BF8, s8, 0xAD9) = 0;
    FIELD(D_01C09BF8, s8, 0xB01) = 0;
    FIELD(D_01C09BF8, s8, 0xB29) = 0;
}

/* 0x203DA0 */
void func_00203DA0(void) {
    func_00203CB0();
    func_00203D20();
    FIELD(D_01C09BF8, s8, 0xAD0) = 1;
    FIELD(D_01C09BF8, s8, 0xAF8) = 1;
    FIELD(D_01C09BF8, s8, 0xB20) = 1;
    FIELD(D_01C09BF8, s32, 0x900) = 0x100;
    FIELD(D_01C09BF8, s8, 0x8B0) = 2;
    FIELD(D_01C09BF8, s32, 0x8B4) = 0x40000000;
    FIELD(D_01C09BF8, s32, 0x8B8) = 0x40000000;
    FIELD(D_01C09BF8, s32, 0xA94) = 8;
}

/* 0x203E40 */
void func_00203E40(s16 arg0) {
    func_0015ED70(D_01C09BF8 + 0xA8C);
    func_00203DA0();
    FIELD(D_01C09BF8, s16, 0xA98) = arg0;
    FIELD(D_01C09BF8, s32, 0x30) = 0;
    func_00204120();
}
