/* 0x343000-0x343FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s8 p[0x44];
    s8 name[0x8C];
    s32 v;
    s8 q[0x29C];
} B_3437A0;
typedef struct {
    s32 a;
    s8 b[8];
    s32 v;
    s32 q;
    s8 c[0x40];
} B_343880;

extern s32 D_003D40B0;
extern s32 D_009BD9C0;
extern s32 D_01DDEAB8;
extern s32 D_01DE4348;
extern s32 D_01DEDD90;
extern s32 D_01DEDDC0;
extern s8 D_004050C0[];
extern s8 D_004050D0[];
extern s8 D_009E9550[];
extern u8 D_009E9488;
extern u8 D_009E9490;
extern u8 D_009E94F0;
extern u8 D_009E94F8;
extern u8 D_01DE4308;
extern u8 D_01DFBEA8;
extern u8 D_01DFBEA9;
extern u8 D_01DFBEAA;

extern s32 func_0010F948(s8 *, ...);
extern s8 *strcpy(s8 *, s8 *);
extern void *memset(void *, s32, u32);
extern void func_00156350(s32, s32);
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_00343480();
extern void func_00343510(s32);
extern void func_003435A0();
extern void func_00343630(s32);
extern void func_00343650();
extern void func_003436E0(s32);
extern void func_003437A0(void);
extern void func_00343880(void);

/* 0x343510 */
void func_00343510(s32 arg0) {
    D_01DE4348 = 0x28;
    D_009BD9C0 = 0x3F800000;
    func_00156350((s32)func_00343480, arg0);
}

/* 0x343630 */
void func_00343630(s32 arg0) {
    D_01DE4348 = 0;
    D_009BD9C0 = 0;
    func_00156350((s32)func_003435A0, arg0);
}

/* 0x3436E0 */
void func_003436E0(s32 arg0) {
    D_01DE4348 = 0;
    D_009BD9C0 = 0;
    func_00156350((s32)func_00343650, arg0);
}

/* 0x3437A0 */
void func_003437A0(void) {
    B_3437A0 b;
    s32 v;
    u8 k = D_01DEDD90 == 0 ? D_009E94F0 : D_009E94F8;
    memset(&b, 0, 0x37C);
    v = 0;
    v += D_01DFBEAA;
    v <<= 8;
    v += k;
    v <<= 8;
    v += D_01DFBEA9;
    v <<= 8;
    v += D_01DFBEA8;
    b.a = 1;
    b.b = 0;
    b.c = 0;
    D_01DE4308 = D_01DFBEA8;
    b.v = v;
    strcpy(b.name, D_009E9550);
    func_0020FE58(D_01DDEAB8, 0x1110, &b, 0x37C);
}

/* 0x343880 */
void func_00343880(void) {
    B_343880 b;
    u32 v;
    s32 k = D_01DEDD90 == 0 ? D_009E94F0 : D_009E94F8;
    v = 0;
    v += (u8)k;
    v <<= 8;
    v += D_01DFBEA9;
    v <<= 8;
    v += D_01DFBEA8;
    D_003D40B0 = D_01DEDDC0;
    memset(&b, 0, 0x54);
    b.a = D_003D40B0;
    strcpy(b.b, D_004050C0);
    b.v = v;
    strcpy(b.c, D_004050C0);
    D_009E9490 = 0;
    D_009E9488 = 1;
    func_0010F948(D_004050D0);
    func_0020FE58(D_01DDEAB8, 0x1120, &b, 0x54);
}
