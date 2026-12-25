/* 0x343000-0x343FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_003663C0;
extern s32 D_003663C8;
extern s32 D_003D40A8;
extern s32 D_01DDFE40;
extern s32 D_01DDFE48;
extern s32 D_01DE4348;
extern s32 D_01DFBE9C;
extern s32 D_01DFBEA0;
extern s32 next_task;
extern s8 D_004050B8[];
extern s8 D_009BD9A8;
extern s8 D_009E9480;
extern s8 D_01DE4380;
extern u16 D_009BEA22;
extern u8 D_01DDFE25;

extern s32 func_00154700();
extern s32 func_00155A10();
extern s32 func_00156350(s8 *, s32);
extern s32 func_00163C50();
extern s32 func_001717D0();
extern s32 func_001738A0();
extern s32 func_00175EB0();
extern s32 func_001762F0();
extern s32 func_0018D430();
extern s32 func_00193D60();
extern s32 func_00197F80();
extern s32 func_001A4330();
extern s32 func_001A4B00();
extern s32 func_0020A3A0();
extern s32 func_0020A3C0();
extern s32 func_00221A58(s32);
extern s32 func_00260808(s8 *, s32, u16 *, s32 *);
extern s32 func_00303640();
extern s32 func_00303670();
extern s32 func_003036C0();
extern s32 func_003036E0();
extern s32 func_0030D4F0();
extern s32 func_0032C7D0();
extern s32 func_00343020(u8 *, u8 *);
extern s32 func_003430A0(void);
extern s32 func_00343180(void);
extern s32 task_set_next(s32);
extern s8 *memset(s8 *, s32, s32);
extern void func_00343000(void);
extern void func_00343080(void);
extern void func_003431D0(void);
extern void func_00343330(void);
extern void func_003433F0(void);
extern void func_00343420(void);
extern void func_00343460(s32);
extern void func_00343540(void);
extern void func_00343580(s32);
extern void func_00343700(s32, s32);
extern void func_00343FF0(void);

/* 0x343000 */
void func_00343000(void) {
    D_009E9480 = !((D_009BEA22 & 0x2000));
}

/* 0x343020 */
s32 func_00343020(u8 *a, u8 *b) {
    s32 i;
    for (i = 0; i < 32; i++) {
        if (*a++ != *b++) {
            return 1;
        }
        if (*a == 0 && *b == 0) {
            return 0;
        }
    }
    return 0;
}

/* 0x343080 */
void func_00343080(void) {
    memset(&D_01DE4380, 0, 0x9A00);
}

/* 0x3430A0 */
s32 func_003430A0(void) {
    u16 sp1E;
    s32 sp18;

    sp18 = 2;
    func_00260808(D_004050B8, 6, &sp1E, &sp18);
    if ((sp1E & 1) && (sp1E & 2)) {
        return 1;
    }
    return 0;
}

/* 0x343180 */
s32 func_00343180(void) {
    if ((D_01DDFE25 != 0xFF) && (func_00221A58(D_003D40A8) != 4)) {
        return 1;
    }
    return 0;
}

/* 0x3431D0 */
void func_003431D0(void) {
    D_01DDFE40 = 0;
    D_01DDFE48 = 0;
}

/* 0x343330 */
void func_00343330(void) {
    func_00303670();
    func_00154700();
    func_001762F0();
    func_00175EB0();
    func_0018D430();
    func_00155A10();
    func_00193D60();
    func_001738A0();
    func_001717D0();
    func_00163C50();
    func_00197F80();
    func_001A4330();
    D_009BD9A8 = 0;
    D_003663C0 = -1;
    D_003663C8 = -1;
    func_00303640();
    func_003036C0();
    func_003036E0();
    func_001A4B00();
    func_0032C7D0();
}

/* 0x3433F0 */
void func_003433F0(void) {
    func_0030D4F0();
    func_0020A3A0();
}

/* 0x343420 */
void func_00343420(void) {
    s32 temp_a0;

    temp_a0 = D_01DE4348 - 1;
    D_01DE4348 = temp_a0;
    if (temp_a0 <= 0) {
        task_set_next(next_task);
    }
}

/* 0x343460 */
void func_00343460(s32 arg0) {
    D_01DE4348 = 0x28;
    func_00156350((s8 *)func_00343420, arg0);
}

/* 0x343540 */
void func_00343540(void) {
    s32 temp_a0;

    temp_a0 = D_01DE4348 - 1;
    D_01DE4348 = temp_a0;
    if (temp_a0 < -0x27) {
        task_set_next(next_task);
    }
}

/* 0x343580 */
void func_00343580(s32 arg0) {
    D_01DE4348 = 0;
    func_00156350((s8 *)func_00343540, arg0);
}

/* 0x343700 */
void func_00343700(s32 arg0, s32 arg1) {
    D_01DFBE9C = arg0;
    D_01DFBEA0 = arg1;
}

/* 0x343FF0 */
void func_00343FF0(void) {
    func_0020A3C0();
}
