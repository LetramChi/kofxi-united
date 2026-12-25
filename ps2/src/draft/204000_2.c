/* 0x204000-0x204FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 *D_01C09BF8;

extern s32 func_0015EF80(s8 *, s32);
extern s32 func_001614A0(s8 *, s8 *, u8);
extern s32 func_00204050();
extern s32 func_0020B8E0(s32, s32, s32);
extern s32 func_0020B9B0(s32, s32, s32, s32);
extern void *memset(void *, s32, u32);
extern void func_00204120(void);
extern void func_002041A0(void);
extern void func_002041D0(s32);
extern void func_00204480(s32, s32, void *);
extern void func_00204B00(s32, s32, u8, void *);
extern void func_00205210(void);

/* 0x204120 */
void func_00204120(void) {
    s32 temp_v1;

    func_00204050();
    if (FIELD(D_01C09BF8, s32, 0x30) == 0) {
        func_0015EF80(D_01C09BF8 + 0x824, 0);
        func_001614A0(D_01C09BF8 + 0x824, D_01C09BF8 + 0xA8C, FIELD(D_01C09BF8, u8, 0x8B0));
        temp_v1 = FIELD(D_01C09BF8, u16, 0xA9A) & 0xC000;
        if ((temp_v1 != 0) && (temp_v1 & 0x8000)) {
            FIELD(D_01C09BF8, s32, 0xA94) = 8;
        }
    }
}

/* 0x2041A0 */
void func_002041A0(void) {
    FIELD(D_01C09BF8, s32, 4) = 0;
    func_00205210();
    func_002041D0(0);
}

/* 0x2041D0 */
void func_002041D0(s32 arg0) {
    struct {
        u8 v;
    } sp3C;
    u8 var_v1;
    u32 temp_s0;
    u8 temp_s1;
    switch (arg0) {
    case 0:
        memset(D_01C09BF8 + 0x4F1, 0, 8U);
        *(D_01C09BF8 + 0x4F0) = 0U;
        *(D_01C09BF8 + 0x4F1) = 1;
        D_01C09BF8[0x4F2] = 2;
        D_01C09BF8[0x4F8] = 0xA;
        *((u8 *)(((s8 *)D_01C09BF8) + 0x4F6)) = sp3C.v;
        return;
    case 1:
        temp_s1 = D_01C09BF8[0x4F5];
        temp_s0 = *((u8 *)(D_01C09BF8 + 0x4F6));
        memset(D_01C09BF8 + 0x4F1, 0, 8U);
        *(D_01C09BF8 + 0x4F1) = 1;
        *((s8 *)(D_01C09BF8 + 0x4F2)) = 2;
        D_01C09BF8[0x4F3] = 4;
        *((s8 *)(D_01C09BF8 + 0x4F4)) = 3;
        D_01C09BF8[0x4F5] = (var_v1 = ((*((u8 *)(D_01C09BF8 + 0x4F0))) == 3) ? (temp_s1 & 0xFF) : (5));
        temp_s1 = ((*((u8 *)(D_01C09BF8 + 0x4F0))) == 3) ? (temp_s0 & 0xFF) : (6);
        *((u8 *)(D_01C09BF8 + 0x4F6)) = temp_s1;
        D_01C09BF8[0x4F7] = (!(*((s32 *)(D_01C09BF8 + 0x18)))) ? (9) : (0xB);
        *((s8 *)(D_01C09BF8 + 0x4F8)) = 0xA;
        D_01C09BF8[0x4F0] = 1U;
        return;
    case 2:
        memset(D_01C09BF8 + 0x4F1, 0, 8U);
        D_01C09BF8[0x4F0] = 2U;
        D_01C09BF8[0x4F1] = 1;
        *(D_01C09BF8 + 0x4F2) = 2;
        D_01C09BF8[0x4F8] = 0xA;
        *((u8 *)(D_01C09BF8 + 0x4F5)) = 8U;
        return;
    case 3:
        temp_s1 = *((u8 *)(D_01C09BF8 + 0x4F5));
        var_v1 = D_01C09BF8[0x4F6];
        memset(D_01C09BF8 + 0x4F1, 0, 8U);
        *((u8 *)(D_01C09BF8 + 0x4F0)) = 3U;
        D_01C09BF8[0x4F3] = 4;
        *(D_01C09BF8 + 0x4F4) = 3;
        D_01C09BF8[0x4F5] = temp_s1;
        D_01C09BF8[0x4F6] = var_v1;
        return;
    }
}

/* 0x204480 */
void func_00204480(s32 arg0, s32 arg1, void *arg2) {
    func_0020B8E0(arg0, arg1 + 0x10, (s32)arg2);
}

/* 0x204B00 */
void func_00204B00(s32 arg0, s32 arg1, u8 arg2, void *arg3) {
    func_0020B9B0(arg0, arg1 + 0x10, arg2 & 0xFF, (s32)arg3);
}
