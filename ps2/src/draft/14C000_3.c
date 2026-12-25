/* 0x14C000-0x14CFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 on;
    s8 a[3];
    void *h;
    s8 b[0x38];
    s8 buf[0x4140];
} Q_14C2E0;

extern Q_14C2E0 D_00415DC0[];
extern s32 D_0035E070;
extern s32 D_0035E080[];
extern s32 D_00415D90;
extern s8 D_003DCEF0[];
extern s8 D_0081C2C0[];
extern s8 D_0087EB00[];
extern s8 D_00886CC0[];
extern s8 D_008FE500[];
extern s8 D_0092E700[];
extern u8 D_00415D18;
extern u8 D_00415D88;
extern u8 D_00415D98;
extern u8 D_009CB26A;
extern void *D_0087EAE0;
extern void *D_008FE4C0;

extern s32 func_001AF940(s32);
extern void *func_001B87B8(s32, void *, s32);
extern void func_001010B8(s32);
extern void func_00102000(void (*)(void));
extern void func_00119130(void);
extern void func_00119288(s32, ...);
extern void func_0014A9C0(void);
extern void func_0014AC40(void);
extern void func_0014ADF0(s32, void *);
extern void func_0014C130(void);
extern void func_0014C2E0(void);
extern void func_001AEF20(s32, void *, s32, void *);
extern void func_001B3658(void (*)(void), s32);
extern void func_001B3670(s32);
extern void func_001B3FA8(void);
extern void func_001B40F0(void);
extern void func_001B7F40(s32);
extern void func_001B85C8(s32);
extern void func_001B9D68(void *, s32, s32);
extern void func_001BA088(void *, s32);
extern void func_001BA638(void *, s32);

/* 0x14C2E0 */
void func_0014C2E0(void) {
    typedef struct {
        s32 a;
        s32 b;
        s16 c;
        s16 d;
        s32 e;
        s32 f;
    } B;
    B b;
    u16 i;
    Q_14C2E0 *p;
    if (D_0035E070 == 0x19720515) {
        return;
    }
    func_001B85C8(0);
    func_001B3670(0);
    func_00102000(func_0014AC40);
    func_00119130();
    func_001B3658(func_0014A9C0, 0);
    func_00119288(1, 0x8010, 0x980, 0);
    func_00119288(1, 0x8010, 0xA80, 0);
    func_00119288(1, 0x8010, 0x981, 0);
    func_00119288(1, 0x8010, 0xA81, 0);
    b.b = 7;
    b.c = 0;
    b.d = 0;
    b.e = 10;
    b.f = 300;
    func_00119288(1, 0x8070, 3, 1);
    func_00119288(1, 0x8130, 1, &b);
    func_00119288(1, 0x8150, 1, 1, 7);
    func_00119288(1, 0x80F0, 1, 1);
    for (i = 0; i < 30; i++) {
        func_001B3FA8();
        func_001B40F0();
        func_001010B8(0);
    }
    func_00119288(1, 0x8010, 0xB81, 0x3FFF);
    func_00119288(1, 0x8010, 0xC81, 0x3FFF);
    func_00119288(1, 0x8030, 0x1901, 0xFFFFFF);
    func_00119288(1, 0x8030, 0x1B01, 0xFFFFFF);
    func_00119288(1, 0x8010, 0x800, 0xCCC);
    func_00119288(1, 0x8010, 0x801, 0xCFC);
    func_001AEF20(0, D_003DCEF0, 0, D_0092E700);
    while (1) {
        if (func_001AF940(0) == 3) {
            break;
        }
        func_001B3FA8();
    }
    D_00415D88 = D_009CB26A & 7;
    D_00415D90 = D_0035E080[D_00415D88];
    func_001B7F40(-1);
    D_008FE4C0 = func_001B87B8(2, D_008FE500, 0x301E4);
    func_001B9D68(D_008FE4C0, 0, -0x80);
    func_001B9D68(D_008FE4C0, 1, -0x80);
    func_001BA638(D_008FE4C0, 0x4B);
    func_001BA088(D_008FE4C0, D_00415D90);
    D_0087EAE0 = func_001B87B8(2, D_0087EB00, 0x81C0);
    func_001B9D68(D_0087EAE0, 0, -0x80);
    func_001B9D68(D_0087EAE0, 1, -0x80);
    for (i = 0; i < 14; i++) {
        p = &D_00415DC0[i];
        p->h = func_001B87B8(1, p->buf, 0x4100);
        p->on = 0;
    }
    func_0014ADF0(3, D_00886CC0);
    func_0014ADF0(7, D_0081C2C0);
    D_00415D98 = 0xFF;
    func_0014C130();
    func_00119288(1, 0x8010, 0x980, 0x3FFF);
    func_00119288(1, 0x8010, 0xA80, 0x3FFF);
    func_00119288(1, 0x8010, 0x981, 0x3FFF);
    func_00119288(1, 0x8010, 0xA81, 0x3FFF);
    D_0035E070 = 0x19720515;
    D_00415D18 = 0;
}
