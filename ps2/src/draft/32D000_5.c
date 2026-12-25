/* 0x32D000-0x32DFFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 chr;
    u8 c[2];
    u8 d;
    u8 e[3];
    u8 f[24];
} M_13B460;
typedef struct {
    s8 q[0x14C];
    M_13B460 m[7];
    s8 r[0x1C];
} T_13B460;

extern T_13B460 D_009BDB50[];
extern s32 D_009BD430[];
extern s32 D_009E9708[];
extern u8 D_00415D28;
extern u8 D_009E9700[];
extern u8 D_01DCF360;

extern s32 func_00198080(s32, s32);
extern s32 func_001A4C80(s32);
extern s32 func_0032D2A0(s32);
extern s32 func_0032D390(void);
extern s32 func_0032D3D0(void);
extern void func_00197FF0(void);
extern void func_00198200(void *, s32 *, s32 *);
extern void func_0032D010(void *, s32);
extern void func_0032D410(void);

/* 0x32D410 */
void func_0032D410(void) {
    s32 i;
    s32 *p;
    u8 c;
    s8 b[0x100];
    switch (D_01DCF360) {
    case 0:
        if (D_00415D28) {
            break;
        }
        D_01DCF360++;
    case 1:
        if (func_0032D390() == 0) {
            D_01DCF360 = 0xFF;
            break;
        }
        c = D_009BDB50[1].m[2].d;
        if (c == 0xFF) {
            D_01DCF360 += 2;
            break;
        }
        if (func_0032D2A0(c)) {
            D_01DCF360 += 2;
            break;
        }
        if ((s8)func_00198080(0, 0) == -1) {
            func_0032D010(b, c);
            i = func_0032D3D0();
            D_009E9708[i] = func_001A4C80(0x183800);
            D_009E9700[i] = c;
            func_00198200(b, D_009BD430, &D_009E9708[i]);
            D_01DCF360++;
        }
        break;
    case 2:
        if ((s8)func_00198080(0, 0) == -2) {
            break;
        }
        func_00197FF0();
        D_01DCF360++;
    case 3:
        if (func_0032D390() == 0) {
            D_01DCF360 = 0xFF;
            break;
        }
        c = D_009BDB50[1].m[1].d;
        if (c == 0xFF) {
            D_01DCF360 += 2;
            break;
        }
        if (func_0032D2A0(c)) {
            D_01DCF360 += 2;
            break;
        }
        if ((s8)func_00198080(0, 0) == -1) {
            func_0032D010(b, c);
            i = func_0032D3D0();
            D_009E9708[i] = func_001A4C80(0x183800);
            D_009E9700[i] = c;
            func_00198200(b, D_009BD430, &D_009E9708[i]);
            D_01DCF360++;
        }
        break;
    case 4:
        if ((s8)func_00198080(0, 0) == -2) {
            break;
        }
        func_00197FF0();
        D_01DCF360++;
    case 5:
        if (func_0032D390() == 0) {
            D_01DCF360 = 0xFF;
            break;
        }
        c = D_009BDB50[1].m[0].d;
        if (c == 0xFF) {
            D_01DCF360 += 2;
            break;
        }
        if (func_0032D2A0(c)) {
            D_01DCF360 += 2;
            break;
        }
        if ((s8)func_00198080(0, 0) == -1) {
            func_0032D010(b, c);
            i = func_0032D3D0();
            D_009E9708[i] = func_001A4C80(0x183800);
            D_009E9700[i] = c;
            func_00198200(b, D_009BD430, &D_009E9708[i]);
            D_01DCF360++;
        }
        break;
    case 6:
        if ((s8)func_00198080(0, 0) == -2) {
            break;
        }
        func_00197FF0();
        D_01DCF360++;
    case 7:
        if (func_0032D390() == 0) {
            D_01DCF360 = 0xFF;
            break;
        }
        c = D_009BDB50[0].m[2].d;
        if (c == 0xFF) {
            D_01DCF360 += 2;
            break;
        }
        if (func_0032D2A0(c)) {
            D_01DCF360 += 2;
            break;
        }
        if ((s8)func_00198080(0, 0) == -1) {
            func_0032D010(b, c);
            i = func_0032D3D0();
            D_009E9708[i] = func_001A4C80(0x183800);
            D_009E9700[i] = c;
            func_00198200(b, D_009BD430, &D_009E9708[i]);
            D_01DCF360++;
        }
        break;
    case 8:
        if ((s8)func_00198080(0, 0) == -2) {
            break;
        }
        func_00197FF0();
        D_01DCF360++;
    case 9:
        if (func_0032D390() == 0) {
            D_01DCF360 = 0xFF;
            break;
        }
        c = D_009BDB50[0].m[1].d;
        if (c == 0xFF) {
            D_01DCF360 += 2;
            break;
        }
        if (func_0032D2A0(c)) {
            D_01DCF360 += 2;
            break;
        }
        if ((s8)func_00198080(0, 0) == -1) {
            func_0032D010(b, c);
            i = func_0032D3D0();
            D_009E9708[i] = func_001A4C80(0x183800);
            D_009E9700[i] = c;
            func_00198200(b, D_009BD430, &D_009E9708[i]);
            D_01DCF360++;
        }
        break;
    case 10:
        if ((s8)func_00198080(0, 0) == -2) {
            break;
        }
        func_00197FF0();
        D_01DCF360++;
    case 11:
        if (func_0032D390() == 0) {
            D_01DCF360 = 0xFF;
            break;
        }
        c = D_009BDB50[0].m[0].d;
        if (c == 0xFF) {
            D_01DCF360 += 2;
            break;
        }
        if (func_0032D2A0(c)) {
            D_01DCF360 += 2;
            break;
        }
        if ((s8)func_00198080(0, 0) == -1) {
            func_0032D010(b, c);
            i = func_0032D3D0();
            D_009E9708[i] = func_001A4C80(0x183800);
            D_009E9700[i] = c;
            func_00198200(b, D_009BD430, &D_009E9708[i]);
            D_01DCF360++;
        }
        break;
    case 12:
        if ((s8)func_00198080(0, 0) == -2) {
            break;
        }
        func_00197FF0();
    case 13:
        D_01DCF360 = 0xFF;
        break;
    case 255:
        break;
    }
}
