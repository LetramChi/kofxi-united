/* 0x130000-0x130FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 k;
    u8 z;
} BB_130B80;

extern BB_130B80 D_0092F364;
extern s32 D_009BDA10;
extern u8 D_0092F338;
extern u8 D_0092F35A;
extern u8 D_0092F35B;
extern u8 D_0092F35C;
extern u8 D_0092F35D;
extern u8 D_009BD9F8;
extern u8 D_009BDA08;
extern u8 D_009BDA98;
extern u8 D_009BDAA0;
extern u8 D_009CB270;
extern u8 D_009CB273;
extern u8 D_009CB274;
extern u8 D_009E9780;

extern s32 func_00342E60(void);
extern void func_00130840(s32);
extern void func_00130980(s32);
extern void func_00130B80(s32);
extern void func_00130E30(void);
extern void func_001507E0(void);
extern void func_00155DA0(void (*)(void), s32);
extern void func_001A0530(s32);
extern void func_001A0CC0(void);
extern void func_001A0D40(void);
extern void njSetBackColor(s32, s32, s32);

/* 0x130B80 */
void func_00130B80(s32 k) {
    func_001A0D40();
    func_001A0CC0();
    D_009BDA98 = 0;
    D_009BDAA0 = 2;
    D_0092F338 = 0;
    D_009BDA08 = 0;
    D_009BD9F8 = 0;
    D_009BDA10 = 0;
    D_0092F364.k |= 4;
    switch (D_009E9780) {
    case 0:
    case 1:
        D_0092F35A = 0;
        D_0092F35B = D_009CB270;
        D_0092F35C = D_009CB273;
        break;
    case 8:
        D_0092F35A = 0;
        D_0092F35B = D_009CB270;
        D_0092F35C = D_009CB273;
        break;
    case 2:
    case 3:
        D_0092F35A = 1;
        D_0092F35B = D_009CB270;
        D_0092F35D = D_009CB274;
        D_0092F35C = D_009CB273;
        break;
    case 4:
    case 5:
        D_0092F35A = 2;
        D_0092F35B = D_009CB270;
        D_0092F35C = D_009CB273;
        break;
    case 6:
    case 14:
        D_0092F364.k &= ~4;
        D_0092F35A = 3;
        D_0092F35B = D_009CB270;
        D_0092F35C = 0;
        break;
    case 13:
        switch (func_00342E60()) {
        case 0:
        case 1:
            D_0092F35A = 0;
            D_0092F35B = 1;
            D_0092F35C = 1;
            break;
        case 2:
            D_0092F35A = 0;
            D_0092F35B = 0;
            D_0092F35C = 1;
            break;
        case 3:
            D_0092F35A = 2;
            D_0092F35B = 0;
            D_0092F35C = 1;
            break;
        case 4:
            D_0092F35A = 1;
            D_0092F35B = 0;
            D_0092F35D = 1;
            D_0092F35C = 1;
            break;
        }
        break;
    }
    func_001507E0();
    func_00130980(0);
    func_00130840(1);
    njSetBackColor(0, 0, 0);
    func_001A0530(0x300);
    func_00155DA0(func_00130E30, k);
}
